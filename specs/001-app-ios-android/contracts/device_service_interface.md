# Device Service Interface Contract

**Feature**: 001-app-ios-android
**Date**: 2025-10-12
**Phase**: 1 - Design & Contracts

## Overview

This document defines the Dart interface contract for device services. This abstraction allows the app to work with both mock devices (development/testing) and real WiFi devices (future hardware integration) through a common interface.

---

## DeviceService Interface

**Purpose**: Abstract interface for device discovery, connection, and control operations

```dart
/// Abstract interface for WiFi device services.
/// Implementations: MockDeviceService (current), RealDeviceService (future)
abstract class DeviceService {
  /// Discovers WiFi devices on the local network.
  ///
  /// Returns a list of discovered devices within the timeout period.
  /// Throws [TimeoutException] if discovery exceeds timeout.
  /// Throws [NetworkException] if WiFi is unavailable.
  ///
  /// [timeout]: Maximum time to wait for discovery (default: 5 seconds)
  Future<List<Device>> discoverDevices({Duration timeout = const Duration(seconds: 5)});

  /// Connects to a specific device by ID.
  ///
  /// Returns true if connection successful, false otherwise.
  /// Throws [DeviceNotFoundException] if device ID is invalid.
  /// Throws [ConnectionException] if connection fails after retries.
  ///
  /// [deviceId]: Unique identifier of the device to connect
  Future<bool> connectDevice(String deviceId);

  /// Disconnects from a specific device.
  ///
  /// Returns true if disconnect successful, false if already disconnected.
  ///
  /// [deviceId]: Unique identifier of the device to disconnect
  Future<bool> disconnectDevice(String deviceId);

  /// Sends a control command to a device.
  ///
  /// Returns the updated device state after command execution.
  /// Throws [DeviceOfflineException] if device is not connected.
  /// Throws [InvalidCommandException] if command is invalid for device type.
  /// Throws [TimeoutException] if device does not respond within timeout.
  ///
  /// [deviceId]: Target device identifier
  /// [command]: Command to execute (see DeviceCommand model)
  Future<Device> sendCommand(String deviceId, DeviceCommand command);

  /// Gets the current state of a device.
  ///
  /// Returns the device's current state (power, volume, brightness, etc.).
  /// Throws [DeviceNotFoundException] if device ID is invalid.
  ///
  /// [deviceId]: Unique identifier of the device
  Future<Device> getDeviceState(String deviceId);

  /// Streams real-time device state updates.
  ///
  /// Emits device state whenever it changes (user control, physical button, etc.).
  /// Stream closes when device is disconnected.
  ///
  /// [deviceId]: Unique identifier of the device to observe
  Stream<Device> observeDeviceState(String deviceId);

  /// Streams connection status for a device.
  ///
  /// Emits ConnectionState whenever connection status changes.
  /// Useful for showing connection indicators in UI.
  ///
  /// [deviceId]: Unique identifier of the device to monitor
  Stream<ConnectionState> observeConnectionState(String deviceId);

  /// Checks if a device is currently connected.
  ///
  /// Returns true if device is connected and reachable, false otherwise.
  ///
  /// [deviceId]: Unique identifier of the device
  Future<bool> isDeviceConnected(String deviceId);
}
```

---

## Custom Exceptions

```dart
/// Base exception for device service errors
abstract class DeviceServiceException implements Exception {
  final String message;
  final String? deviceId;

  DeviceServiceException(this.message, [this.deviceId]);

  @override
  String toString() => deviceId != null
      ? 'DeviceServiceException: $message (Device: $deviceId)'
      : 'DeviceServiceException: $message';
}

/// Thrown when device discovery or connection times out
class TimeoutException extends DeviceServiceException {
  TimeoutException(String message, [String? deviceId]) : super(message, deviceId);
}

/// Thrown when WiFi network is unavailable
class NetworkException extends DeviceServiceException {
  NetworkException(String message) : super(message);
}

/// Thrown when device ID does not match any known device
class DeviceNotFoundException extends DeviceServiceException {
  DeviceNotFoundException(String deviceId)
      : super('Device not found', deviceId);
}

/// Thrown when connection to device fails
class ConnectionException extends DeviceServiceException {
  final int retryCount;

  ConnectionException(String message, String deviceId, this.retryCount)
      : super(message, deviceId);
}

/// Thrown when attempting to control a disconnected device
class DeviceOfflineException extends DeviceServiceException {
  DeviceOfflineException(String deviceId)
      : super('Device is offline', deviceId);
}

/// Thrown when command is invalid for device type or format
class InvalidCommandException extends DeviceServiceException {
  final DeviceCommand command;

  InvalidCommandException(String message, this.command, String deviceId)
      : super(message, deviceId);
}
```

---

## Implementation: MockDeviceService

**Purpose**: In-memory mock implementation for development and testing

**Key Features**:
- Simulates 4 virtual devices (2 speakers, 2 lamps)
- Artificial delays (100-500ms) to simulate network latency
- 5% random failure rate for error testing
- State persistence in memory (not stored to disk)

**Example Usage**:
```dart
final deviceService = MockDeviceService();

// Discover devices
List<Device> devices = await deviceService.discoverDevices();
print('Found ${devices.length} devices');

// Connect to first device
await deviceService.connectDevice(devices[0].id);

// Send volume command (speaker)
if (devices[0] is Speaker) {
  final command = DeviceCommand(
    deviceId: devices[0].id,
    type: CommandType.setVolume,
    parameters: {'volume': 75},
    timestamp: DateTime.now(),
  );
  final updatedDevice = await deviceService.sendCommand(devices[0].id, command);
  print('Volume set to ${(updatedDevice as Speaker).volume}');
}

// Observe state changes
deviceService.observeDeviceState(devices[0].id).listen((device) {
  print('Device state updated: ${device.isPoweredOn}');
});
```

---

## Implementation: RealDeviceService (Future)

**Purpose**: Actual WiFi device communication (when hardware available)

**Key Features**:
- mDNS/UPnP device discovery
- HTTP REST API communication with devices
- TLS encryption for security
- Platform channels for native WiFi APIs (iOS/Android)

**Example Structure**:
```dart
class RealDeviceService implements DeviceService {
  final HttpClient _httpClient;
  final WifiDiscoveryChannel _wifiChannel;

  RealDeviceService({
    required HttpClient httpClient,
    required WifiDiscoveryChannel wifiChannel,
  })  : _httpClient = httpClient,
        _wifiChannel = wifiChannel;

  @override
  Future<List<Device>> discoverDevices({Duration timeout = const Duration(seconds: 5)}) async {
    // Call platform channel for native WiFi discovery
    final deviceData = await _wifiChannel.invokeMethod('discoverDevices');
    return deviceData.map((json) => Device.fromJson(json)).toList();
  }

  @override
  Future<Device> sendCommand(String deviceId, DeviceCommand command) async {
    // Send HTTP POST to device IP
    final device = await getDeviceState(deviceId);
    final response = await _httpClient.post(
      Uri.parse('https://${device.ipAddress}/control'),
      body: jsonEncode(command.toJson()),
    ).timeout(Duration(seconds: 3));

    if (response.statusCode == 200) {
      return Device.fromJson(jsonDecode(response.body));
    } else {
      throw ConnectionException('Command failed', deviceId, 0);
    }
  }

  // ... other methods
}
```

---

## Service Configuration

```dart
/// Configuration for DeviceService behavior
class DeviceServiceConfig {
  /// Default timeout for device discovery (seconds)
  final int discoveryTimeout;

  /// Default timeout for command execution (seconds)
  final int commandTimeout;

  /// Maximum retry attempts for failed operations
  final int maxRetries;

  /// Initial delay between retries (milliseconds)
  final int retryDelayMs;

  /// Enable exponential backoff for retries
  final bool exponentialBackoff;

  /// Simulate network latency in mock service (milliseconds)
  final int mockLatencyMs;

  /// Simulate random failures in mock service (0.0-1.0)
  final double mockFailureRate;

  const DeviceServiceConfig({
    this.discoveryTimeout = 5,
    this.commandTimeout = 3,
    this.maxRetries = 3,
    this.retryDelayMs = 500,
    this.exponentialBackoff = true,
    this.mockLatencyMs = 300,
    this.mockFailureRate = 0.05,
  });

  /// Default configuration for production
  static const DeviceServiceConfig production = DeviceServiceConfig(
    mockLatencyMs: 0,
    mockFailureRate: 0.0,
  );

  /// Configuration for testing with faster timeouts
  static const DeviceServiceConfig testing = DeviceServiceConfig(
    discoveryTimeout: 2,
    commandTimeout: 1,
    maxRetries: 1,
    mockLatencyMs: 50,
    mockFailureRate: 0.1,
  );
}
```

---

## Integration with State Management

**Provider Setup**:
```dart
void main() {
  final deviceService = MockDeviceService(
    config: DeviceServiceConfig.testing,
  );

  runApp(
    MultiProvider(
      providers: [
        Provider<DeviceService>.value(value: deviceService),
        ChangeNotifierProvider(
          create: (context) => DeviceProvider(
            deviceService: context.read<DeviceService>(),
          ),
        ),
      ],
      child: MyApp(),
    ),
  );
}
```

**Usage in Widget**:
```dart
class DeviceListScreen extends StatelessWidget {
  @override
  Widget build(BuildContext context) {
    final deviceService = context.read<DeviceService>();

    return FutureBuilder<List<Device>>(
      future: deviceService.discoverDevices(),
      builder: (context, snapshot) {
        if (snapshot.connectionState == ConnectionState.waiting) {
          return CircularProgressIndicator();
        }
        if (snapshot.hasError) {
          return Text('Error: ${snapshot.error}');
        }
        return ListView.builder(
          itemCount: snapshot.data!.length,
          itemBuilder: (context, index) {
            return DeviceCard(device: snapshot.data![index]);
          },
        );
      },
    );
  }
}
```

---

## Testing Support

**Mock Service for Testing**:
```dart
class FakeDeviceService extends Fake implements DeviceService {
  final List<Device> _mockDevices = [];
  final Map<String, Device> _deviceStates = {};

  @override
  Future<List<Device>> discoverDevices({Duration timeout = const Duration(seconds: 5)}) async {
    return _mockDevices;
  }

  @override
  Future<Device> sendCommand(String deviceId, DeviceCommand command) async {
    final device = _deviceStates[deviceId];
    if (device == null) throw DeviceNotFoundException(deviceId);

    // Apply command to device state
    final updatedDevice = _applyCommand(device, command);
    _deviceStates[deviceId] = updatedDevice;
    return updatedDevice;
  }

  // Test helper methods
  void addMockDevice(Device device) {
    _mockDevices.add(device);
    _deviceStates[device.id] = device;
  }

  Device _applyCommand(Device device, DeviceCommand command) {
    // Simulate command application
    // ... implementation
  }
}
```

**Example Test**:
```dart
void main() {
  group('DeviceService', () {
    late FakeDeviceService deviceService;

    setUp(() {
      deviceService = FakeDeviceService();
      deviceService.addMockDevice(Speaker(
        id: 'test-speaker-1',
        name: 'Test Speaker',
        volume: 50,
        // ... other properties
      ));
    });

    test('discoverDevices returns mock devices', () async {
      final devices = await deviceService.discoverDevices();
      expect(devices, hasLength(1));
      expect(devices[0].name, 'Test Speaker');
    });

    test('sendCommand updates device state', () async {
      final command = DeviceCommand(
        deviceId: 'test-speaker-1',
        type: CommandType.setVolume,
        parameters: {'volume': 75},
        timestamp: DateTime.now(),
      );

      final updatedDevice = await deviceService.sendCommand('test-speaker-1', command);
      expect((updatedDevice as Speaker).volume, 75);
    });
  });
}
```

---

## Summary

This interface contract provides:
- **Clear method signatures** with comprehensive documentation
- **Exception hierarchy** for precise error handling
- **Mock implementation** for development without hardware
- **Future-proof design** for real device integration
- **Testing support** with fake implementations
- **Configuration options** for different environments

The `DeviceService` interface is the core abstraction that enables the entire app to work with mock devices today and real devices tomorrow, without changing UI or business logic code.
