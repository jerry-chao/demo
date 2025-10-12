# Tasks: Smart Home WiFi Device Control App

**Input**: Design documents from `/specs/001-app-ios-android/`
**Prerequisites**: plan.md, spec.md, research.md, data-model.md, contracts/

**Tests**: This feature includes comprehensive testing as specified in the constitution (widget tests, integration tests, unit tests).

**Organization**: Tasks are grouped by user story to enable independent implementation and testing of each story.

## Format: `[ID] [P?] [Story] Description`
- **[P]**: Can run in parallel (different files, no dependencies)
- **[Story]**: Which user story this task belongs to (e.g., US1, US2, US3)
- Include exact file paths in descriptions

## Path Conventions
- Flutter Mobile project structure
- Code: `lib/` (models, services, UI, platform)
- Tests: `test/` (widget, integration, unit)
- Native code: `ios/` and `android/` for platform-specific implementations

---

## Phase 1: Setup (Shared Infrastructure)

**Purpose**: Project initialization and Flutter environment setup

- [ ] T001 Update pubspec.yaml with dependencies: provider, shared_preferences, flutter_colorpicker
- [ ] T002 [P] Create directory structure in lib/: models/, services/, ui/screens/, ui/widgets/, ui/theme/, platform/
- [ ] T003 [P] Create test directory structure: test/widget/, test/integration/, test/unit/
- [ ] T004 Configure analysis_options.yaml with Flutter lints and code style rules
- [ ] T005 Run flutter pub get to install all dependencies
- [ ] T006 Create lib/ui/theme/app_theme.dart with Material 3 theme configuration
- [ ] T007 Create lib/ui/theme/colors.dart with app color constants

**Checkpoint**: Basic Flutter project structure ready

---

## Phase 2: Foundational (Blocking Prerequisites)

**Purpose**: Core models and services that ALL user stories depend on

**  CRITICAL**: No user story work can begin until this phase is complete

### Core Data Models

- [ ] T008 [P] Create lib/models/device.dart with abstract Device base class, DeviceType enum, and JSON serialization
- [ ] T009 [P] Create lib/models/speaker.dart extending Device with volume and isMuted properties
- [ ] T010 [P] Create lib/models/lamp.dart extending Device with brightness and color properties
- [ ] T011 [P] Create lib/models/color_preset.dart with preset model and default factory presets
- [ ] T012 [P] Create lib/models/connection_state.dart with ConnectionState class and ConnectionStatus enum
- [ ] T013 [P] Create lib/models/device_command.dart with DeviceCommand class and CommandType enum
- [ ] T014 [P] Create lib/models/user_preferences.dart with app preferences model and defaults

### Core Services (Abstract Interfaces)

- [ ] T015 Create lib/services/device_service.dart with abstract DeviceService interface (discoverDevices, connectDevice, sendCommand, observeDeviceState methods)
- [ ] T016 [P] Create lib/services/storage_service.dart with StorageService class using shared_preferences for device list persistence
- [ ] T017 [P] Create lib/services/device_service_config.dart with timeout and retry configuration

### Mock Device Implementation

- [ ] T018 Create lib/services/mock_device_service.dart implementing DeviceService interface with 4 simulated devices (2 speakers, 2 lamps)
- [ ] T019 Add mock latency simulation (2s discovery, 1s connection, 200-500ms commands) to MockDeviceService
- [ ] T020 Add mock error simulation (5% random failure rate) to MockDeviceService
- [ ] T021 Implement StreamController-based state observation in MockDeviceService

### State Management Setup

- [ ] T022 Create lib/providers/device_provider.dart with ChangeNotifier for device list management
- [ ] T023 Update lib/main.dart to wrap app with ChangeNotifierProvider(DeviceProvider)
- [ ] T024 Configure main.dart to inject MockDeviceService into DeviceProvider

**Checkpoint**: Foundation ready - all models, services, and state management configured. User story implementation can now begin in parallel.

---

## Phase 3: User Story 1 - Device Discovery and Connection (Priority: P1) <¯ MVP

**Goal**: Users can discover mock WiFi devices, pair them, and see them in a device list. Devices auto-reconnect on app relaunch.

**Independent Test**: Launch app, tap "Discover Devices", see 4 mock devices appear, tap one to pair it, verify it appears in device list, restart app and verify device is still there.

### Unit Tests for US1

- [ ] T025 [P] [US1] Create test/unit/device_model_test.dart testing Device, Speaker, and Lamp JSON serialization
- [ ] T026 [P] [US1] Create test/unit/storage_service_test.dart testing device persistence to shared_preferences
- [ ] T027 [P] [US1] Create test/unit/mock_device_service_test.dart testing discovery and connection methods

### Integration Tests for US1

- [ ] T028 [US1] Create test/integration/device_discovery_test.dart testing full discovery and pairing flow

### UI Implementation for US1

- [ ] T029 [US1] Create lib/ui/screens/splash_screen.dart with app initialization and device auto-reconnection logic
- [ ] T030 [US1] Create lib/ui/widgets/device_card.dart showing device name, type icon, connection status, and power state
- [ ] T031 [US1] Create lib/ui/widgets/connection_status.dart indicator widget (colored dot with status text)
- [ ] T032 [US1] Create lib/ui/screens/device_list_screen.dart displaying paired devices using ListView.builder with DeviceCard widgets
- [ ] T033 [US1] Add "Discover Devices" FloatingActionButton to device_list_screen.dart navigating to DiscoveryScreen
- [ ] T034 [US1] Create lib/ui/screens/discovery_screen.dart with device discovery UI, loading indicator, and grouped device list (speakers/lamps)
- [ ] T035 [US1] Implement device pairing logic in discovery_screen.dart: select device ’ show pairing dialog ’ add to paired list ’ save to storage
- [ ] T036 [US1] Add empty state UI to device_list_screen.dart when no devices paired (icon + "No devices" message + "Discover" button)
- [ ] T037 [US1] Implement device list refresh on returning from discovery screen
- [ ] T038 [US1] Add device removal feature: long-press DeviceCard ’ show delete dialog ’ remove from list and storage

### Widget Tests for US1

- [ ] T039 [P] [US1] Create test/widget/device_list_test.dart testing DeviceListScreen with empty state and populated state
- [ ] T040 [P] [US1] Create test/widget/discovery_screen_test.dart testing device discovery and pairing interactions
- [ ] T041 [P] [US1] Create test/widget/device_card_test.dart testing DeviceCard display and interactions

**Checkpoint**: User Story 1 complete - can discover, pair, list, and remove devices. Auto-reconnection works. This is the MVP!

---

## Phase 4: User Story 2 - Speaker Power and Volume Control (Priority: P2)

**Goal**: Users can turn speakers on/off and adjust volume with a slider. UI reflects current state and handles network latency.

**Independent Test**: From device list, tap a speaker device ’ see speaker control screen ’ toggle power ’ adjust volume slider ’ verify changes reflected in UI and device state.

### Unit Tests for US2

- [ ] T042 [P] [US2] Add speaker power/volume command tests to test/unit/mock_device_service_test.dart
- [ ] T043 [P] [US2] Create test/unit/speaker_validation_test.dart testing volume range validation (0-100) and mute logic

### Integration Tests for US2

- [ ] T044 [US2] Create test/integration/speaker_control_test.dart testing power toggle and volume adjustment flow

### UI Implementation for US2

- [ ] T045 [US2] Create lib/ui/widgets/volume_slider.dart custom slider with volume icons and percentage label
- [ ] T046 [US2] Create lib/ui/screens/speaker_control_screen.dart with power button, volume slider, and mute toggle
- [ ] T047 [US2] Implement power toggle in speaker_control_screen.dart: tap power button ’ send setPower command ’ show loading indicator ’ update UI
- [ ] T048 [US2] Implement volume adjustment in speaker_control_screen.dart: drag slider ’ debounce (200ms) ’ send setVolume command ’ update UI
- [ ] T049 [US2] Implement mute toggle in speaker_control_screen.dart: tap mute button ’ send setMute command ’ update UI with mute icon
- [ ] T050 [US2] Add volume boundary handling: show tooltip at 0% (muted) and 100% (max volume)
- [ ] T051 [US2] Add network latency UI: show CircularProgressIndicator overlay during command execution
- [ ] T052 [US2] Add error handling: display SnackBar with error message if command fails, allow retry
- [ ] T053 [US2] Update lib/ui/widgets/device_card.dart to show current volume percentage for speaker devices
- [ ] T054 [US2] Add navigation from device_list_screen.dart: tap speaker DeviceCard ’ navigate to SpeakerControlScreen

### Widget Tests for US2

- [ ] T055 [P] [US2] Create test/widget/speaker_control_test.dart testing power toggle, volume slider interaction, and mute button
- [ ] T056 [P] [US2] Create test/widget/volume_slider_test.dart testing slider drag and volume updates

**Checkpoint**: User Story 2 complete - speakers can be fully controlled (power, volume, mute). Independent of lamp functionality.

---

## Phase 5: User Story 3 - Lamp Power and Brightness Control (Priority: P2)

**Goal**: Users can turn lamps on/off and adjust brightness. Brightness 0 turns lamp off, brightness >0 turns lamp on.

**Independent Test**: From device list, tap a lamp device ’ see lamp control screen ’ toggle power ’ adjust brightness slider ’ verify lamp turns on/off based on brightness level.

### Unit Tests for US3

- [ ] T057 [P] [US3] Add lamp power/brightness command tests to test/unit/mock_device_service_test.dart
- [ ] T058 [P] [US3] Create test/unit/lamp_validation_test.dart testing brightness range validation (0-100) and power-brightness coupling

### Integration Tests for US3

- [ ] T059 [US3] Create test/integration/lamp_brightness_test.dart testing power toggle and brightness adjustment flow

### UI Implementation for US3

- [ ] T060 [US3] Create lib/ui/widgets/brightness_slider.dart custom slider with brightness icons and percentage label
- [ ] T061 [US3] Create lib/ui/screens/lamp_control_screen.dart with power button and brightness slider
- [ ] T062 [US3] Implement power toggle in lamp_control_screen.dart: tap power button ’ send setPower command ’ update UI
- [ ] T063 [US3] Implement brightness adjustment in lamp_control_screen.dart: drag slider ’ debounce (200ms) ’ send setBrightness command ’ auto-power on if brightness >0, auto-power off if brightness=0
- [ ] T064 [US3] Add brightness boundary handling: show tooltip at 0% (off) and 100% (max brightness)
- [ ] T065 [US3] Add network latency UI: show loading indicator during command execution
- [ ] T066 [US3] Add error handling: display SnackBar with error message if command fails
- [ ] T067 [US3] Update lib/ui/widgets/device_card.dart to show current brightness percentage for lamp devices
- [ ] T068 [US3] Add navigation from device_list_screen.dart: tap lamp DeviceCard ’ navigate to LampControlScreen

### Widget Tests for US3

- [ ] T069 [P] [US3] Create test/widget/lamp_control_test.dart testing power toggle and brightness slider interaction
- [ ] T070 [P] [US3] Create test/widget/brightness_slider_test.dart testing slider drag and brightness updates

**Checkpoint**: User Story 3 complete - lamps can be controlled (power, brightness). Independent of speaker and color functionality.

---

## Phase 6: User Story 4 - Lamp Color Control (Priority: P3)

**Goal**: Users can change lamp color using a color picker with RGB spectrum. Color presets (warm white, cool white, etc.) are available. Users can save custom presets.

**Independent Test**: From lamp control screen ’ select color from picker ’ verify lamp changes color ’ save custom preset ’ select preset later ’ verify color applied instantly.

### Unit Tests for US4

- [ ] T071 [P] [US4] Add lamp color command tests to test/unit/mock_device_service_test.dart
- [ ] T072 [P] [US4] Create test/unit/color_preset_test.dart testing preset creation, validation, and default presets

### Integration Tests for US4

- [ ] T073 [US4] Create test/integration/lamp_color_test.dart testing color picker selection and preset functionality

### UI Implementation for US4

- [ ] T074 [US4] Create lib/ui/widgets/color_picker.dart wrapping flutter_colorpicker with preset color buttons row
- [ ] T075 [US4] Add default color preset buttons to color_picker.dart (Warm White, Cool White, Red, Green, Blue, Purple, Yellow, Orange)
- [ ] T076 [US4] Add color picker to lamp_control_screen.dart below brightness slider
- [ ] T077 [US4] Implement color selection in lamp_control_screen.dart: select color ’ send setColor command ’ update UI with new color indicator
- [ ] T078 [US4] Implement preset selection in lamp_control_screen.dart: tap preset button ’ immediately send setColor command ’ update UI
- [ ] T079 [US4] Add "Save Preset" button in lamp_control_screen.dart: tap ’ show dialog for preset name ’ validate name (1-30 chars) ’ save to ColorPreset list ’ persist to storage
- [ ] T080 [US4] Add custom preset management: display user presets with delete button (default presets cannot be deleted)
- [ ] T081 [US4] Add color indicator to lamp_control_screen.dart showing current lamp color as a colored circle
- [ ] T082 [US4] Update lib/ui/widgets/device_card.dart to show current lamp color as small colored dot

### Widget Tests for US4

- [ ] T083 [P] [US4] Add color picker interaction tests to test/widget/lamp_control_test.dart
- [ ] T084 [P] [US4] Create test/widget/color_picker_test.dart testing preset selection and custom color picking

**Checkpoint**: User Story 4 complete - lamps have full color control with presets. Works independently but enhances US3.

---

## Phase 7: User Story 5 - Multi-Device Management (Priority: P3)

**Goal**: Users with multiple devices can view and control all devices from a single interface. Device list shows all devices with independent status. One offline device doesn't affect others.

**Independent Test**: Pair multiple devices (2 speakers, 2 lamps) ’ verify all appear in device list ’ control each independently ’ simulate one device going offline ’ verify others remain controllable.

### Unit Tests for US5

- [ ] T085 [P] [US5] Add multi-device state management tests to test/unit/device_provider_test.dart
- [ ] T086 [P] [US5] Add connection state stream tests for multiple devices to test/unit/mock_device_service_test.dart

### Integration Tests for US5

- [ ] T087 [US5] Create test/integration/multi_device_test.dart testing concurrent control of multiple devices and offline device handling

### UI Implementation for US5

- [ ] T088 [US5] Update device_list_screen.dart to group devices by type with section headers ("Speakers", "Lamps")
- [ ] T089 [US5] Add device filtering to device_list_screen.dart: toggle to show/hide offline devices (based on UserPreferences)
- [ ] T090 [US5] Enhance lib/ui/widgets/connection_status.dart with reconnection progress indicator
- [ ] T091 [US5] Implement connection monitoring: subscribe to observeConnectionState streams for all paired devices in DeviceProvider
- [ ] T092 [US5] Add automatic reconnection logic to DeviceProvider: when device goes offline, attempt reconnection with exponential backoff (3 retries: 1s, 2s, 4s)
- [ ] T093 [US5] Update device_list_screen.dart to show "Retry Connection" button for offline devices
- [ ] T094 [US5] Add device online/offline notification: show SnackBar when device connection state changes
- [ ] T095 [US5] Implement concurrent device control: ensure multiple devices can receive commands simultaneously without blocking
- [ ] T096 [US5] Add device list sorting options: by name, by type, by connection status (in SettingsScreen)

### Widget Tests for US5

- [ ] T097 [P] [US5] Add multi-device list tests to test/widget/device_list_test.dart
- [ ] T098 [P] [US5] Add offline device handling tests to test/widget/device_list_test.dart

**Checkpoint**: User Story 5 complete - multi-device management fully functional. All devices can be controlled independently with proper offline handling.

---

## Phase 8: User Settings and Polish

**Purpose**: User preferences, settings screen, and cross-cutting concerns

### Settings Screen

- [ ] T099 Create lib/ui/screens/settings_screen.dart with Material design settings list
- [ ] T100 Add dark mode toggle to settings_screen.dart (updates UserPreferences.isDarkMode, rebuilds app with dark theme)
- [ ] T101 Add "Show Offline Devices" toggle to settings_screen.dart (updates UserPreferences.showOfflineDevices)
- [ ] T102 Add "Discovery Timeout" slider (3-10 seconds) to settings_screen.dart
- [ ] T103 Add "About" section to settings_screen.dart showing app version and GitHub link
- [ ] T104 Add "Clear All Devices" button to settings_screen.dart with confirmation dialog
- [ ] T105 Add navigation to settings_screen.dart from device_list_screen.dart app bar

### Polish and Cross-Cutting

- [ ] T106 [P] Add semantic labels to all interactive widgets for accessibility (VoiceOver/TalkBack support)
- [ ] T107 [P] Ensure all touch targets are minimum 48x48dp per Material Design guidelines
- [ ] T108 [P] Add loading states with minimum 100ms delay before showing indicators (avoid flashing)
- [ ] T109 [P] Implement proper StreamController disposal in MockDeviceService and DeviceProvider
- [ ] T110 Add app-wide error boundary: wrap MaterialApp with error handler showing user-friendly error screen
- [ ] T111 Optimize device list performance: use ListView.builder with const constructors
- [ ] T112 Add debouncing to all sliders (200ms) to prevent excessive command sending
- [ ] T113 Implement proper back button handling: confirm before exiting discovery screen if pairing in progress
- [ ] T114 Add hero animations for device cards navigating to control screens
- [ ] T115 [P] Run flutter analyze and fix all warnings and errors
- [ ] T116 [P] Run dart format on all Dart files
- [ ] T117 [P] Add code comments and documentation to all public APIs
- [ ] T118 Update README.md with project setup, architecture overview, and running instructions
- [ ] T119 Validate all acceptance scenarios from spec.md manually on iOS and Android

### Integration Tests for Polish

- [ ] T120 [P] Create test/integration/offline_mode_test.dart testing app behavior when WiFi unavailable
- [ ] T121 [P] Add edge case tests to test/integration/device_control_flow_test.dart (boundary values, rapid commands, etc.)

**Checkpoint**: All polish tasks complete - app is production-ready with excellent UX, accessibility, and error handling.

---

## Dependencies & Execution Order

### Phase Dependencies

- **Setup (Phase 1)**: No dependencies - can start immediately
- **Foundational (Phase 2)**: Depends on Setup completion - BLOCKS all user stories
- **User Story 1 (Phase 3)**: Depends on Foundational phase - MVP, highest priority
- **User Story 2 (Phase 4)**: Depends on Foundational phase - Can start in parallel with US3, US4, US5 after foundation
- **User Story 3 (Phase 5)**: Depends on Foundational phase - Can start in parallel with US2, US4, US5 after foundation
- **User Story 4 (Phase 6)**: Depends on US3 completion (extends lamp control screen) - Should complete US3 first
- **User Story 5 (Phase 7)**: Depends on US1, US2, US3 completion (needs multiple device types working) - Complete earlier stories first
- **Polish (Phase 8)**: Depends on all desired user stories being complete

### User Story Dependencies

- **US1 (Device Discovery)**: No dependencies on other stories - pure foundation work
- **US2 (Speaker Control)**: No dependencies on other stories - can start after foundation
- **US3 (Lamp Brightness)**: No dependencies on other stories - can start after foundation
- **US4 (Lamp Color)**: Depends on US3 (adds color to existing lamp control screen)
- **US5 (Multi-Device)**: Depends on US1, US2, US3 (needs working device types to manage multiple)

### Within Each User Story

- Unit tests before integration tests before implementation (TDD approach)
- Models before services (T008-T014 block T015-T021)
- Services before UI (T015-T024 block T029-T041)
- Core widgets before screens (e.g., T030 DeviceCard before T032 DeviceListScreen)
- Implementation before widget tests (but tests written first to fail, then pass)

### Parallel Opportunities

**Within Setup (Phase 1)**:
- T002 directory structure + T003 test structure can run together
- T006 app_theme + T007 colors can run together

**Within Foundational (Phase 2)**:
- All models (T008-T014) can run in parallel - 7 tasks together
- T016 StorageService + T017 Config can run parallel to T015 interface
- All unit tests (T025-T027) can run in parallel

**Within US1 (Phase 3)**:
- All unit tests (T025-T027) can run together
- T030 DeviceCard + T031 ConnectionStatus can run parallel
- All widget tests (T039-T041) can run together at end

**Within US2 (Phase 4)**:
- T042 service tests + T043 validation tests can run parallel
- T045 VolumeSlider + T053 DeviceCard update can run parallel
- T055 + T056 widget tests can run together

**Within US3 (Phase 5)**:
- T057 service tests + T058 validation tests can run parallel
- T060 BrightnessSlider + T067 DeviceCard update can run parallel
- T069 + T070 widget tests can run together

**Within US4 (Phase 6)**:
- T071 service tests + T072 preset tests can run parallel
- T083 + T084 widget tests can run together

**Within US5 (Phase 7)**:
- T085 provider tests + T086 stream tests can run parallel
- T088 grouping + T089 filtering + T090 status indicator can run parallel
- T097 + T098 widget tests can run together

**Within Polish (Phase 8)**:
- T106, T107, T108, T109 (accessibility and optimization) can all run parallel
- T115, T116, T117 (code quality) can run together
- T120 + T121 integration tests can run parallel

**Cross-Story Parallel Work** (if team capacity allows):
After Foundational phase (T024) completes:
- US2 (Speaker) + US3 (Lamp Brightness) can be developed in parallel by different developers
- Once US3 completes, US4 (Lamp Color) can start while US2 finishes

---

## Parallel Example: Foundational Phase

```bash
# Launch all model creation tasks together:
Task T008: "Create lib/models/device.dart"
Task T009: "Create lib/models/speaker.dart"
Task T010: "Create lib/models/lamp.dart"
Task T011: "Create lib/models/color_preset.dart"
Task T012: "Create lib/models/connection_state.dart"
Task T013: "Create lib/models/device_command.dart"
Task T014: "Create lib/models/user_preferences.dart"

# Then launch service interface + storage together:
Task T015: "Create lib/services/device_service.dart"
Task T016: "Create lib/services/storage_service.dart"
Task T017: "Create lib/services/device_service_config.dart"
```

## Parallel Example: User Story 1

```bash
# Launch all US1 unit tests together:
Task T025: "test/unit/device_model_test.dart"
Task T026: "test/unit/storage_service_test.dart"
Task T027: "test/unit/mock_device_service_test.dart"

# Launch parallel widget creation:
Task T030: "Create lib/ui/widgets/device_card.dart"
Task T031: "Create lib/ui/widgets/connection_status.dart"

# Launch all US1 widget tests together at end:
Task T039: "test/widget/device_list_test.dart"
Task T040: "test/widget/discovery_screen_test.dart"
Task T041: "test/widget/device_card_test.dart"
```

---

## Implementation Strategy

### MVP First (User Story 1 Only) - RECOMMENDED

1. Complete Phase 1: Setup (T001-T007) ’ ~30 minutes
2. Complete Phase 2: Foundational (T008-T024) ’ ~3-4 hours (CRITICAL blocking phase)
3. Complete Phase 3: User Story 1 (T025-T041) ’ ~4-5 hours
4. **STOP and VALIDATE**: Test US1 independently - can discover, pair, list, remove devices
5. Demo/deploy MVP if ready - 17 tasks, ~8-9 hours total

### Incremental Delivery (Recommended Approach)

1. **Sprint 1**: Setup + Foundational + US1 ’ MVP (can discover and manage devices)
2. **Sprint 2**: US2 (Speaker Control) ’ Add speaker functionality, deploy
3. **Sprint 3**: US3 (Lamp Brightness) ’ Add basic lamp functionality, deploy
4. **Sprint 4**: US4 (Lamp Color) ’ Enhance lamps with color, deploy
5. **Sprint 5**: US5 (Multi-Device) ’ Full multi-device support, deploy
6. **Sprint 6**: Polish ’ Production-ready

Each sprint delivers independently testable value.

### Parallel Team Strategy

With 2-3 developers after Foundational phase (T024) completes:

1. **Team completes together**: Setup (Phase 1) + Foundational (Phase 2) ’ Everyone aligned on foundation
2. **Parallel development** (after T024):
   - Developer A: User Story 1 (Device Discovery) - Priority 1
   - Developer B: User Story 2 (Speaker Control) - Can start immediately after foundation
   - Developer C: User Story 3 (Lamp Brightness) - Can start immediately after foundation
3. **Sequential dependencies**:
   - US4 (Lamp Color) starts after US3 completes (same screen)
   - US5 (Multi-Device) starts after US1/US2/US3 complete (needs all device types)
4. **Integration**: Merge stories incrementally, test independently before integration

---

## Task Summary

**Total Tasks**: 121 tasks across 8 phases

**Tasks by Phase**:
- Phase 1 (Setup): 7 tasks
- Phase 2 (Foundational): 17 tasks (BLOCKING)
- Phase 3 (US1 - Discovery): 17 tasks (MVP)
- Phase 4 (US2 - Speaker): 15 tasks
- Phase 5 (US3 - Lamp Brightness): 14 tasks
- Phase 6 (US4 - Lamp Color): 13 tasks
- Phase 7 (US5 - Multi-Device): 14 tasks
- Phase 8 (Polish): 24 tasks

**Tasks by User Story**:
- US1 (Device Discovery): 17 tasks ’ MVP
- US2 (Speaker Control): 15 tasks ’ Speaker functionality
- US3 (Lamp Brightness): 14 tasks ’ Basic lamp functionality
- US4 (Lamp Color): 13 tasks ’ Enhanced lamp functionality
- US5 (Multi-Device): 14 tasks ’ Full multi-device support
- Shared (Setup + Foundation): 24 tasks ’ Required infrastructure
- Polish: 24 tasks ’ Production readiness

**Parallel Opportunities Identified**: 45+ tasks can run in parallel (marked with [P])

**Independent Test Criteria**:
- US1: Can discover devices, pair them, see in list, auto-reconnect on relaunch
- US2: Can control speaker power and volume, see real-time updates
- US3: Can control lamp power and brightness, brightness 0=off
- US4: Can select lamp colors, save/use presets
- US5: Can manage multiple devices, offline handling works correctly

**Suggested MVP Scope**: Phase 1 + Phase 2 + Phase 3 (User Story 1 only) = 41 tasks

---

## Notes

- [P] tasks = different files, can execute simultaneously
- [Story] label maps task to specific user story for traceability
- Each user story should be independently completable and testable
- Tests written first (TDD approach) - they should fail before implementation
- Commit after each task or logical group
- Stop at any checkpoint to validate story independently
- Physical device testing on iOS and Android required before Phase 8 completion (T119)
- Mock devices simulate 4 devices: 2 speakers (Living Room, Bedroom), 2 lamps (Kitchen, Office)
