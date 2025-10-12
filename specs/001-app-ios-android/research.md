# Research & Technology Decisions

**Feature**: Smart Home WiFi Device Control App
**Date**: 2025-10-12
**Status**: Completed

## Overview

This document captures the research findings and technology decisions for the smart home control app. Since physical WiFi hardware is not available, the research focuses on app-only functionality with mock device simulation.

---

## 1. Flutter State Management

### Decision: Provider Pattern

**Rationale**:
- Official recommendation from Flutter team
- Simple mental model: ChangeNotifier + Consumer
- Excellent testing support with ProviderContainer
- Low learning curve for team
- Sufficient for app complexity (no complex async state machines needed)

**Alternatives Considered**:

| Solution | Pros | Cons | Why Rejected |
|----------|------|------|--------------|
| Riverpod | More type-safe, better testing isolation | Steeper learning curve, more boilerplate | Overkill for current scope |
| BLoC | Structured event/state pattern | Verbose, requires streams knowledge | Unnecessary complexity for simple CRUD |
| GetX | All-in-one solution | Less community trust, magic behavior | Non-standard approach |

**Implementation Pattern**:
```dart
class DeviceProvider extends ChangeNotifier {
  List<Device> _devices = [];

  List<Device> get devices => _devices;

  Future<void> addDevice(Device device) async {
    _devices.add(device);
    notifyListeners();
    await _storageService.saveDevices(_devices);
  }
}
```

---

## 2. Mock Device Simulation Strategy

### Decision: In-Memory Mock Simulator Service

**Rationale**:
- Simulates device behavior without network calls
- Fast development iteration without hardware dependency
- Easy to swap with real device service later (same interface)
- Supports testing all UI flows and error scenarios

**Architecture**:

```dart
abstract class DeviceSimulator {
  Future<List<Device>> discoverDevices();
  Future<void> connectDevice(String deviceId);
  Future<void> sendCommand(String deviceId, DeviceCommand command);
  Stream<DeviceState> observeDeviceState(String deviceId);
}

class MockDeviceSimulator implements DeviceSimulator {
  // Simulates 4 virtual devices (2 speakers, 2 lamps)
  // Adds artificial delay (100-500ms) to simulate network
  // Supports state changes and error injection for testing
}

class RealDeviceService implements DeviceSimulator {
  // Future: connects to actual WiFi hardware
  // Same interface allows drop-in replacement
}
```

**Mock Devices**:
1. **Living Room Speaker** (default 50% volume, off)
2. **Bedroom Speaker** (default 30% volume, off)
3. **Kitchen Lamp** (default warm white, 80% brightness, off)
4. **Office Lamp** (default cool white, 100% brightness, off)

**Simulated Behaviors**:
- Discovery: Returns all 4 devices after 2-second delay
- Connection: Succeeds after 1-second delay
- Commands: Execute with 200-500ms delay
- State updates: Broadcast via Stream after command execution
- Errors: 5% random failure rate to test error handling

---

## 3. Local Storage Solution

### Decision: shared_preferences Package

**Rationale**:
- Simple key-value storage (perfect for device list and settings)
- Native platform support (NSUserDefaults on iOS, SharedPreferences on Android)
- JSON serialization for Device objects
- No database setup overhead
- Sufficient for <100 devices (well within our 20-device target)

**Alternatives Considered**:

| Solution | Pros | Cons | Why Rejected |
|----------|------|------|--------------|
| Hive | Faster, typed boxes | More setup, larger package | Premature optimization |
| SQLite | Relational queries, migrations | Overkill for simple list | Too complex for needs |
| File System | Full control | Manual serialization, no platform integration | More error-prone |

**Data Model**:
```dart
// Store as JSON array under key "paired_devices"
SharedPreferences prefs = await SharedPreferences.getInstance();
String devicesJson = jsonEncode(devices.map((d) => d.toJson()).toList());
await prefs.setString('paired_devices', devicesJson);
```

---

## 4. Color Picker UI Component

### Decision: flutter_colorpicker Package + Custom Presets

**Rationale**:
- Popular package (>1M downloads, actively maintained)
- Multiple picker styles (wheel, slider, block)
- RGB support (full 16M colors)
- Customizable to add preset color buttons
- Material Design integration

**Implementation Approach**:

**Color Model**: RGB with full spectrum (16 million colors)
- Provides maximum flexibility for users
- Industry standard for smart lighting
- Easy to persist as hex string (#RRGGBB)

**UI Layout**:
```
[Preset Colors Row]
🔴 🟢 🔵 🟡 🟣 🟠 ⚪ 🔘

[Color Wheel Picker]
   (interactive)

[RGB Sliders]
R: ————●———— 255
G: ————●———— 128
B: ————●———— 64

[Save Preset] [Apply]
```

**Preset Colors**:
- Warm White (#FFF3E0)
- Cool White (#E3F2FD)
- Red (#F44336)
- Green (#4CAF50)
- Blue (#2196F3)
- Purple (#9C27B0)
- Yellow (#FFEB3B)
- Orange (#FF9800)

**Code Example**:
```dart
ColorPicker(
  pickerColor: currentColor,
  onColorChanged: (color) {
    setState(() => currentColor = color);
  },
  pickerAreaHeightPercent: 0.8,
)
```

---

## 5. Network Timeout & Retry Patterns

### Decision: Dart async with Timeout + Exponential Backoff

**Rationale**:
- Built-in Future.timeout() for simple timeout handling
- Custom retry logic with exponential backoff
- Clear error messages for timeout scenarios

**Timeout Values**:
- Device discovery: 5 seconds
- Device connection: 5 seconds
- Command execution: 3 seconds
- State synchronization: 2 seconds

**Retry Pattern**:
```dart
Future<T> executeWithRetry<T>({
  required Future<T> Function() operation,
  int maxRetries = 3,
  Duration initialDelay = const Duration(milliseconds: 500),
}) async {
  int attempt = 0;
  while (true) {
    try {
      return await operation().timeout(Duration(seconds: 5));
    } catch (e) {
      attempt++;
      if (attempt >= maxRetries) rethrow;

      // Exponential backoff: 500ms, 1s, 2s
      await Future.delayed(initialDelay * (1 << (attempt - 1)));
    }
  }
}
```

**Error Handling Strategy**:
- Catch TimeoutException → Show "Device not responding" message
- Catch SocketException → Show "Check WiFi connection" message
- Catch FormatException → Show "Device returned invalid data" message
- Generic Exception → Show "Unexpected error" + log details

---

## 6. Cross-Platform UI Consistency

### Decision: Material Design with Platform-Adaptive Widgets

**Rationale**:
- Single Material theme works well on both platforms
- Use adaptive widgets for critical platform differences
- Consistent branding and UX across platforms
- Reduces development time vs dual-theme approach

**Platform-Specific Adaptations**:

| Component | iOS | Android | Implementation |
|-----------|-----|---------|----------------|
| Navigation | Bottom tabs | Bottom tabs | Same |
| Dialogs | Cupertino style | Material style | `showAdaptiveDialog()` |
| Switches | Cupertino switch | Material switch | `Switch.adaptive()` |
| Loading | Cupertino spinner | Circular progress | `CircularProgressIndicator.adaptive()` |
| Date/Time | iOS picker | Material picker | `showDatePicker()` with platform check |

**Theme Configuration**:
```dart
ThemeData(
  primarySwatch: Colors.blue,
  brightness: Brightness.light,
  visualDensity: VisualDensity.adaptivePlatformDensity,
  useMaterial3: true,
)
```

**Accessibility**:
- Semantics widgets for screen readers
- Minimum touch target size: 48x48 dp
- Color contrast ratio >= 4.5:1
- Font scaling support (up to 200%)

---

## Migration Path to Real Hardware

### Phase 1: Current (Mock Devices)
- All development and testing with `MockDeviceSimulator`
- UI/UX finalization without hardware dependency
- Integration tests using mock

### Phase 2: Hardware Integration (Future)
- Implement `RealDeviceService` class
- Research specific WiFi protocols (mDNS, UPnP, or vendor SDK)
- Add network permissions and configuration
- Platform channels for native WiFi APIs if needed

### Swap Strategy:
```dart
// In main.dart, choose simulator based on environment
final DeviceSimulator simulator = kReleaseMode && hasRealHardware
    ? RealDeviceService()
    : MockDeviceSimulator();

// Inject via Provider
ChangeNotifierProvider(
  create: (_) => DeviceProvider(simulator: simulator),
  child: MyApp(),
)
```

**Interface Contract**:
- Both implementations follow `DeviceSimulator` interface
- Same method signatures and return types
- Same error handling patterns
- UI code remains unchanged

---

## Performance Considerations

### App Launch Optimization
- Lazy-load device list from storage
- Defer mock device initialization to first discovery
- Minimize widget rebuilds with `const` constructors

### Memory Management
- Dispose StreamControllers in mock simulator
- Cancel timers on screen disposal
- Use `ListView.builder` for device list (lazy loading)

### UI Responsiveness
- All device operations async with loading indicators
- Debounce slider inputs (200ms) to avoid excessive updates
- Use `RepaintBoundary` for complex color picker

---

## Dependencies Summary

**Required Packages** (`pubspec.yaml`):
```yaml
dependencies:
  flutter:
    sdk: flutter
  provider: ^6.1.1            # State management
  shared_preferences: ^2.2.2  # Local storage
  flutter_colorpicker: ^1.0.3 # Color picker UI

dev_dependencies:
  flutter_test:
    sdk: flutter
  mockito: ^5.4.4             # Testing mocks
  build_runner: ^2.4.7        # Code generation for mocks
```

**Optional Future Packages**:
- `network_info_plus`: Get WiFi network info (for real devices)
- `flutter_secure_storage`: Secure credential storage (for device authentication)
- `connectivity_plus`: Monitor network connectivity changes

---

## Conclusion

All technology decisions prioritize:
1. **Rapid development**: Simple, well-documented tools
2. **Testing**: Easy to mock and test without hardware
3. **Future-proof**: Clear migration path to real devices
4. **Cross-platform**: Consistent experience on iOS and Android

The chosen stack (Flutter + Provider + shared_preferences + mock simulator) allows full app development and testing without physical hardware, while maintaining a clean architecture for future hardware integration.
