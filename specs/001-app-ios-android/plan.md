# Implementation Plan: Smart Home WiFi Device Control App

**Branch**: `001-app-ios-android` | **Date**: 2025-10-12 | **Spec**: [spec.md](./spec.md)
**Input**: Feature specification from `/specs/001-app-ios-android/spec.md`

**Note**: This plan focuses on APP-ONLY functionality. Hardware integration will use mock devices for testing since physical WiFi devices are not available.

## Summary

Cross-platform Flutter mobile application (iOS + Android) enabling users to discover, connect to, and control WiFi-enabled smart home devices (speakers and lamps). The app provides intuitive interfaces for device management, speaker volume control, and lamp brightness/color customization. Since physical hardware is unavailable, implementation will include mock device services for full UI and workflow testing.

## Technical Context

**Language/Version**: Dart 3.x with Flutter 3.x framework
**Primary Dependencies**:
- Flutter SDK (cross-platform UI framework)
- provider or riverpod (state management) - NEEDS CLARIFICATION
- shared_preferences (local storage for device pairing data)
- flutter_secure_storage (secure credential storage)
- network_info_plus (WiFi network information)
- mockito or mocktail (testing mocks)

**Storage**:
- Local: shared_preferences for device list and user preferences
- Secure: flutter_secure_storage for device credentials and tokens
- No remote database (local network only)

**Testing**:
- flutter_test (widget and unit tests)
- integration_test (end-to-end flows)
- Mock WiFi device service for automated testing

**Target Platform**:
- iOS 13.0+ (iPhone and iPad)
- Android 8.0+ (API level 26+)
- Physical device testing required for platform-specific features

**Project Type**: Mobile (Flutter cross-platform)

**Performance Goals**:
- App launch to interactive: < 2 seconds
- Device discovery completion: < 5 seconds on local network
- Command execution visual feedback: < 100ms
- Command completion: < 500ms (simulated, hardware TBD)
- Smooth 60 FPS UI animations

**Constraints**:
- Same local WiFi network required (no cloud/remote access)
- Offline mode: view paired devices, attempt reconnection
- Memory: < 150MB RAM usage with 20 devices
- Battery: background operations minimized
- No hardware available: mock device protocol for testing

**Scale/Scope**:
- Support up to 20 simultaneous device connections
- 8-10 screens (splash, device list, discovery, device controls for speaker/lamp, settings)
- ~5,000-8,000 lines of Dart code estimated
- Single household use (no multi-user/tenant architecture)

## Constitution Check

*GATE: Must pass before Phase 0 research. Re-check after Phase 1 design.*

**Cross-Platform First**: ✅
- [x] Feature works identically on iOS and Android (Flutter provides unified codebase)
- [x] Platform-specific code isolated to platform channels (WiFi discovery, secure storage)
- [x] Tested on both platforms (manual testing plan included in Phase 1)

**Hardware Connectivity Reliability**: ⚠ (Acceptable - Mock implementation)
- [x] Connection state tracking implemented (device status enum: connected/disconnected/discovering)
- [x] Error handling with retry logic (exponential backoff for failed connections)
- [x] Timeout values documented (discovery: 5s, command: 5s, reconnect: 3s)
- Note: Physical hardware unavailable; mock service simulates network delays and errors

**Security and Privacy**: ⚠ (Deferred to Phase 1)
- [ ] Network communication encrypted (HTTPS/TLS) - NEEDS CLARIFICATION: Mock protocol initially, real protocol TBD
- [x] Credentials use secure storage (flutter_secure_storage with Keychain/Keystore)
- [x] No sensitive data in logs (logging wrapper excludes device credentials and tokens)

**User Experience Standards**: ✅
- [x] Network operations run asynchronously (FutureBuilder and Stream for all device operations)
- [x] Loading states under 100ms (immediate UI feedback with CircularProgressIndicator)
- [x] Navigation requires max 3 taps (home → device list → device control)
- [x] Accessibility support (VoiceOver/TalkBack) - Semantic widgets for all interactive elements

**Testing Discipline**: ✅
- [x] Widget tests for UI flows (device list, discovery screen, control screens)
- [x] Integration tests for WiFi operations (mock device service integration)
- [x] Manual testing on physical devices planned (iOS iPhone 13+, Android Pixel/Samsung)

**Gate Status**: ⚠ CONDITIONAL PASS
- Security clarification deferred to research phase (mock vs. real protocol)
- Hardware reliability acknowledged as mock-based for this iteration

## Project Structure

### Documentation (this feature)

```
specs/[###-feature]/
├── plan.md              # This file (/speckit.plan command output)
├── research.md          # Phase 0 output (/speckit.plan command)
├── data-model.md        # Phase 1 output (/speckit.plan command)
├── quickstart.md        # Phase 1 output (/speckit.plan command)
├── contracts/           # Phase 1 output (/speckit.plan command)
└── tasks.md             # Phase 2 output (/speckit.tasks command - NOT created by /speckit.plan)
```

### Source Code (repository root)

```
lib/
├── models/              # Data models
│   ├── device.dart      # Base device model with common properties
│   ├── speaker.dart     # Speaker-specific model (extends device)
│   ├── lamp.dart        # Lamp-specific model (extends device)
│   ├── color_preset.dart # Color preset for lamps
│   └── connection_state.dart # Connection state enum and metadata
│
├── services/            # Business logic and external communication
│   ├── device_discovery_service.dart  # WiFi device discovery
│   ├── device_control_service.dart    # Send commands to devices
│   ├── mock_device_service.dart       # Mock WiFi devices for testing
│   ├── storage_service.dart           # Local persistence (shared_prefs)
│   └── secure_storage_service.dart    # Secure credentials storage
│
├── ui/                  # User interface
│   ├── screens/
│   │   ├── splash_screen.dart          # App initialization
│   │   ├── device_list_screen.dart     # Main device list
│   │   ├── discovery_screen.dart       # Device discovery/pairing
│   │   ├── speaker_control_screen.dart # Speaker controls
│   │   ├── lamp_control_screen.dart    # Lamp controls
│   │   └── settings_screen.dart        # App settings
│   │
│   ├── widgets/
│   │   ├── device_card.dart            # Device list item
│   │   ├── volume_slider.dart          # Custom volume control
│   │   ├── brightness_slider.dart      # Custom brightness control
│   │   ├── color_picker.dart           # Color selection widget
│   │   └── connection_status.dart      # Connection indicator
│   │
│   └── theme/
│       ├── app_theme.dart              # Material theme configuration
│       └── colors.dart                 # Color constants
│
├── platform/            # Platform-specific implementations
│   ├── ios/
│   │   └── wifi_discovery_ios.dart    # iOS WiFi discovery via platform channel
│   └── android/
│       └── wifi_discovery_android.dart # Android WiFi discovery via platform channel
│
└── main.dart            # App entry point

test/
├── widget/              # Widget tests
│   ├── device_list_test.dart
│   ├── speaker_control_test.dart
│   └── lamp_control_test.dart
│
├── integration/         # Integration tests
│   ├── device_discovery_test.dart
│   ├── device_control_flow_test.dart
│   └── offline_mode_test.dart
│
└── unit/               # Unit tests
    ├── device_model_test.dart
    ├── storage_service_test.dart
    └── mock_device_service_test.dart

ios/                     # iOS native code
└── Runner/
    └── WifiDiscoveryPlugin.swift  # Platform channel for iOS WiFi APIs

android/                 # Android native code
└── app/src/main/kotlin/
    └── WifiDiscoveryPlugin.kt     # Platform channel for Android WiFi APIs
```

**Structure Decision**: Flutter mobile project (Option 3 from template). This structure separates concerns clearly: models hold data, services manage business logic and external communication, UI contains all visual components, and platform-specific code is isolated for native WiFi discovery APIs. The mock device service enables full app testing without physical hardware.

## Complexity Tracking

*Fill ONLY if Constitution Check has violations that must be justified*

| Violation | Why Needed | Simpler Alternative Rejected Because |
|-----------|------------|-------------------------------------|
| [e.g., 4th project] | [current need] | [why 3 projects insufficient] |
| [e.g., Repository pattern] | [specific problem] | [why direct DB access insufficient] |
