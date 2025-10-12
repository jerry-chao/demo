# Mock Device API Contract

**Feature**: 001-app-ios-android
**Date**: 2025-10-12
**Phase**: 1 - Design & Contracts

## Overview

This document defines the simulated REST API contract for mock WiFi devices. Since physical hardware is unavailable, the MockDeviceService simulates HTTP-like communication patterns that mirror real smart home device APIs.

---

## Base URL (Simulated)

```
http://192.168.1.{device-id}/api/v1
```

**Note**: These URLs are simulated in memory. The MockDeviceService does not make actual HTTP requests.

---

## Authentication (Simulated)

**Method**: None for mock devices

**Future Real Devices**: Bearer token or API key in Authorization header
```
Authorization: Bearer {device_token}
```

---

## Endpoints

### 1. GET /devices/discover

**Purpose**: Discover available devices on local network (simulates mDNS/UPnP)

**Request**:
```http
GET /devices/discover HTTP/1.1
Host: mock-api
Content-Type: application/json
```

**Query Parameters**:
| Parameter | Type | Required | Description |
|-----------|------|----------|-------------|
| timeout | int | No | Discovery timeout in seconds (default: 5) |

**Response (200 OK)**:
```json
{
  "devices": [
    {
      "id": "550e8400-e29b-41d4-a716-446655440001",
      "name": "Living Room Speaker",
      "type": "speaker",
      "ipAddress": "192.168.1.101",
      "firmwareVersion": "1.2.0",
      "capabilities": ["power", "volume", "mute"]
    },
    {
      "id": "550e8400-e29b-41d4-a716-446655440002",
      "name": "Kitchen Lamp",
      "type": "lamp",
      "ipAddress": "192.168.1.103",
      "firmwareVersion": "2.0.1",
      "capabilities": ["power", "brightness", "color"]
    }
  ],
  "discoveredAt": "2025-10-12T14:30:00Z"
}
```

**Error Responses**:
- `408 Request Timeout`: Discovery exceeded timeout period
- `503 Service Unavailable`: WiFi network unavailable

**Simulated Latency**: 2000ms (2 seconds)

---

### 2. POST /devices/{deviceId}/connect

**Purpose**: Establish connection to a specific device

**Request**:
```http
POST /devices/550e8400-e29b-41d4-a716-446655440001/connect HTTP/1.1
Host: 192.168.1.101
Content-Type: application/json
```

**Request Body**: (Optional)
```json
{
  "timeout": 5
}
```

**Response (200 OK)**:
```json
{
  "deviceId": "550e8400-e29b-41d4-a716-446655440001",
  "connected": true,
  "connectionTime": "2025-10-12T14:31:00Z"
}
```

**Error Responses**:
- `404 Not Found`: Device ID does not exist
- `408 Request Timeout`: Device did not respond
- `503 Service Unavailable`: Device offline or unreachable

**Simulated Latency**: 1000ms (1 second)

---

### 3. GET /devices/{deviceId}/status

**Purpose**: Get current device state

**Request**:
```http
GET /devices/550e8400-e29b-41d4-a716-446655440001/status HTTP/1.1
Host: 192.168.1.101
```

**Response (200 OK) - Speaker**:
```json
{
  "id": "550e8400-e29b-41d4-a716-446655440001",
  "name": "Living Room Speaker",
  "type": "speaker",
  "ipAddress": "192.168.1.101",
  "isOnline": true,
  "isPoweredOn": true,
  "lastSeen": "2025-10-12T14:35:00Z",
  "firmwareVersion": "1.2.0",
  "volume": 65,
  "isMuted": false
}
```

**Response (200 OK) - Lamp**:
```json
{
  "id": "550e8400-e29b-41d4-a716-446655440002",
  "name": "Kitchen Lamp",
  "type": "lamp",
  "ipAddress": "192.168.1.103",
  "isOnline": true,
  "isPoweredOn": true,
  "lastSeen": "2025-10-12T14:35:00Z",
  "firmwareVersion": "2.0.1",
  "brightness": 80,
  "color": "#FFF3E0",
  "presets": [
    {"name": "Warm White", "color": "#FFF3E0", "isDefault": true}
  ]
}
```

**Error Responses**:
- `404 Not Found`: Device ID does not exist
- `503 Service Unavailable`: Device offline

**Simulated Latency**: 200ms

---

### 4. POST /devices/{deviceId}/control

**Purpose**: Send control command to device

**Request**:
```http
POST /devices/550e8400-e29b-41d4-a716-446655440001/control HTTP/1.1
Host: 192.168.1.101
Content-Type: application/json
```

**Request Body - Set Power**:
```json
{
  "command": "setPower",
  "parameters": {
    "power": true
  }
}
```

**Request Body - Set Volume (Speaker)**:
```json
{
  "command": "setVolume",
  "parameters": {
    "volume": 75
  }
}
```

**Request Body - Set Mute (Speaker)**:
```json
{
  "command": "setMute",
  "parameters": {
    "muted": true
  }
}
```

**Request Body - Set Brightness (Lamp)**:
```json
{
  "command": "setBrightness",
  "parameters": {
    "brightness": 90
  }
}
```

**Request Body - Set Color (Lamp)**:
```json
{
  "command": "setColor",
  "parameters": {
    "color": "#2196F3"
  }
}
```

**Response (200 OK)**:
```json
{
  "success": true,
  "deviceId": "550e8400-e29b-41d4-a716-446655440001",
  "updatedState": {
    "isPoweredOn": true,
    "volume": 75,
    "isMuted": false
  },
  "executedAt": "2025-10-12T14:36:00Z"
}
```

**Error Responses**:
- `400 Bad Request`: Invalid command or parameters
- `404 Not Found`: Device ID does not exist
- `422 Unprocessable Entity`: Command not supported by device type (e.g., setVolume on lamp)
- `503 Service Unavailable`: Device offline

**Validation Rules**:
- `setPower`: `power` must be boolean
- `setVolume`: `volume` must be integer 0-100, only for speakers
- `setMute`: `muted` must be boolean, only for speakers
- `setBrightness`: `brightness` must be integer 0-100, only for lamps
- `setColor`: `color` must be valid hex color (#RRGGBB), only for lamps

**Simulated Latency**: 200-500ms (random)

---

### 5. GET /devices/{deviceId}/stream (WebSocket Simulation)

**Purpose**: Real-time device state updates

**Note**: MockDeviceService uses Dart Streams, not actual WebSockets

**Simulated Stream Events**:
```json
{
  "event": "stateChanged",
  "deviceId": "550e8400-e29b-41d4-a716-446655440001",
  "changes": {
    "volume": 80
  },
  "timestamp": "2025-10-12T14:37:00Z"
}
```

```json
{
  "event": "connectionStatusChanged",
  "deviceId": "550e8400-e29b-41d4-a716-446655440001",
  "status": "connected",
  "timestamp": "2025-10-12T14:38:00Z"
}
```

**Connection States**:
- `disconnected`: Not connected
- `connecting`: Connection in progress
- `connected`: Successfully connected
- `reconnecting`: Attempting reconnection
- `error`: Connection error

---

### 6. POST /devices/{deviceId}/disconnect

**Purpose**: Disconnect from device

**Request**:
```http
POST /devices/550e8400-e29b-41d4-a716-446655440001/disconnect HTTP/1.1
Host: 192.168.1.101
```

**Response (200 OK)**:
```json
{
  "deviceId": "550e8400-e29b-41d4-a716-446655440001",
  "disconnected": true,
  "disconnectionTime": "2025-10-12T14:40:00Z"
}
```

**Simulated Latency**: 100ms

---

## Error Response Format

All error responses follow this structure:

```json
{
  "error": {
    "code": "DEVICE_NOT_FOUND",
    "message": "Device with ID 550e8400-e29b-41d4-a716-446655440999 not found",
    "timestamp": "2025-10-12T14:45:00Z"
  }
}
```

**Error Codes**:
| Code | HTTP Status | Description |
|------|-------------|-------------|
| `DISCOVERY_TIMEOUT` | 408 | Device discovery exceeded timeout |
| `CONNECTION_TIMEOUT` | 408 | Device connection attempt timed out |
| `DEVICE_NOT_FOUND` | 404 | Device ID does not exist |
| `DEVICE_OFFLINE` | 503 | Device is not reachable |
| `INVALID_COMMAND` | 400 | Command format is invalid |
| `UNSUPPORTED_COMMAND` | 422 | Command not supported by device type |
| `INVALID_PARAMETERS` | 400 | Command parameters are invalid |
| `NETWORK_UNAVAILABLE` | 503 | WiFi network is unavailable |

---

## MockDeviceService Implementation

### Simulated Devices

**Default Mock Devices** (generated on service initialization):

1. **Living Room Speaker**
   - ID: `mock-speaker-001`
   - IP: `192.168.1.101`
   - Volume: 50, Muted: false, Power: off

2. **Bedroom Speaker**
   - ID: `mock-speaker-002`
   - IP: `192.168.1.102`
   - Volume: 30, Muted: false, Power: off

3. **Kitchen Lamp**
   - ID: `mock-lamp-001`
   - IP: `192.168.1.103`
   - Brightness: 80, Color: #FFF3E0 (warm white), Power: off

4. **Office Lamp**
   - ID: `mock-lamp-002`
   - IP: `192.168.1.104`
   - Brightness: 100, Color: #E3F2FD (cool white), Power: off

### Simulated Behaviors

**Network Latency**:
- Discovery: 2000ms fixed delay
- Connection: 1000ms fixed delay
- Status query: 200ms fixed delay
- Control command: 200-500ms random delay

**Failure Simulation**:
- 5% random chance of command failure (returns 503 Service Unavailable)
- Configurable via `DeviceServiceConfig.mockFailureRate`

**State Persistence**:
- Device state stored in-memory (lost on app restart)
- State updates broadcast via StreamController to all observers

### Example Implementation Structure

```dart
class MockDeviceService implements DeviceService {
  final Map<String, Device> _devices = {};
  final Map<String, StreamController<Device>> _stateStreams = {};
  final Map<String, StreamController<ConnectionState>> _connectionStreams = {};
  final DeviceServiceConfig _config;
  final Random _random = Random();

  MockDeviceService({DeviceServiceConfig config = const DeviceServiceConfig()})
      : _config = config {
    _initializeMockDevices();
  }

  void _initializeMockDevices() {
    _devices['mock-speaker-001'] = Speaker(/* ... */);
    _devices['mock-speaker-002'] = Speaker(/* ... */);
    _devices['mock-lamp-001'] = Lamp(/* ... */);
    _devices['mock-lamp-002'] = Lamp(/* ... */);
  }

  @override
  Future<List<Device>> discoverDevices({Duration timeout = const Duration(seconds: 5)}) async {
    await _simulateLatency(Duration(milliseconds: 2000));
    if (_shouldSimulateFailure()) {
      throw NetworkException('Network unavailable');
    }
    return _devices.values.toList();
  }

  @override
  Future<Device> sendCommand(String deviceId, DeviceCommand command) async {
    await _simulateLatency(Duration(milliseconds: 200 + _random.nextInt(300)));

    if (_shouldSimulateFailure()) {
      throw ConnectionException('Command failed', deviceId, 0);
    }

    final device = _devices[deviceId];
    if (device == null) throw DeviceNotFoundException(deviceId);

    // Apply command and update state
    final updatedDevice = _applyCommand(device, command);
    _devices[deviceId] = updatedDevice;

    // Broadcast state change
    _stateStreams[deviceId]?.add(updatedDevice);

    return updatedDevice;
  }

  Future<void> _simulateLatency(Duration delay) async {
    if (_config.mockLatencyMs > 0) {
      await Future.delayed(Duration(milliseconds: _config.mockLatencyMs));
    } else {
      await Future.delayed(delay);
    }
  }

  bool _shouldSimulateFailure() {
    return _random.nextDouble() < _config.mockFailureRate;
  }

  Device _applyCommand(Device device, DeviceCommand command) {
    // Command application logic based on device type and command type
    // Returns new device instance with updated state
  }

  @override
  Stream<Device> observeDeviceState(String deviceId) {
    _stateStreams[deviceId] ??= StreamController<Device>.broadcast();
    return _stateStreams[deviceId]!.stream;
  }

  // ... other interface methods
}
```

---

## Testing the Mock API

**Integration Test Example**:
```dart
void main() {
  group('MockDeviceService API Contract', () {
    late MockDeviceService service;

    setUp(() {
      service = MockDeviceService(
        config: DeviceServiceConfig(
          mockLatencyMs: 50, // Fast for testing
          mockFailureRate: 0.0, // No random failures
        ),
      );
    });

    test('discover devices returns 4 mock devices', () async {
      final devices = await service.discoverDevices();
      expect(devices, hasLength(4));
      expect(devices.where((d) => d.type == DeviceType.speaker), hasLength(2));
      expect(devices.where((d) => d.type == DeviceType.lamp), hasLength(2));
    });

    test('set volume command updates speaker state', () async {
      final devices = await service.discoverDevices();
      final speaker = devices.firstWhere((d) => d is Speaker) as Speaker;

      final command = DeviceCommand(
        deviceId: speaker.id,
        type: CommandType.setVolume,
        parameters: {'volume': 85},
        timestamp: DateTime.now(),
      );

      final updated = await service.sendCommand(speaker.id, command) as Speaker;
      expect(updated.volume, 85);
    });

    test('set color command on speaker throws InvalidCommandException', () async {
      final devices = await service.discoverDevices();
      final speaker = devices.firstWhere((d) => d is Speaker) as Speaker;

      final command = DeviceCommand(
        deviceId: speaker.id,
        type: CommandType.setColor,
        parameters: {'color': '#FF0000'},
        timestamp: DateTime.now(),
      );

      expect(
        () => service.sendCommand(speaker.id, command),
        throwsA(isA<InvalidCommandException>()),
      );
    });

    test('state stream emits updates on command execution', () async {
      final devices = await service.discoverDevices();
      final lamp = devices.firstWhere((d) => d is Lamp) as Lamp;

      final stateStream = service.observeDeviceState(lamp.id);

      final command = DeviceCommand(
        deviceId: lamp.id,
        type: CommandType.setBrightness,
        parameters: {'brightness': 70},
        timestamp: DateTime.now(),
      );

      expectLater(
        stateStream,
        emits(predicate<Lamp>((l) => l.brightness == 70)),
      );

      await service.sendCommand(lamp.id, command);
    });
  });
}
```

---

## Migration to Real Device API

When physical WiFi hardware becomes available:

1. **Implement RealDeviceService** using actual HTTP client
2. **Replace mDNS simulation** with platform channel calls to native WiFi APIs
3. **Add TLS/HTTPS support** for secure communication
4. **Update endpoints** to match real device API specification
5. **Keep DeviceService interface unchanged** - UI code requires no changes

**Example Real API Call**:
```dart
Future<Device> sendCommand(String deviceId, DeviceCommand command) async {
  final device = _devices[deviceId];
  final response = await _httpClient.post(
    Uri.parse('https://${device.ipAddress}/api/v1/control'),
    headers: {'Authorization': 'Bearer ${device.token}'},
    body: jsonEncode({
      'command': command.type.name,
      'parameters': command.parameters,
    }),
  ).timeout(Duration(seconds: _config.commandTimeout));

  if (response.statusCode == 200) {
    return Device.fromJson(jsonDecode(response.body));
  } else {
    throw ConnectionException('Command failed', deviceId, 0);
  }
}
```

---

## Summary

This mock API contract provides:
- **RESTful endpoint design** mirroring real smart home APIs
- **Complete request/response documentation** with examples
- **Error handling specification** with standard HTTP codes
- **Simulated latency and failures** for realistic testing
- **Clear migration path** to real device integration

The MockDeviceService implements this contract in-memory, enabling full app development and testing without physical WiFi hardware.
