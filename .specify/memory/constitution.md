<!--
Sync Impact Report:
Version change: none → 1.0.0
Added sections:
  - All core principles (new constitution)
  - Cross-Platform Architecture
  - WiFi Hardware Integration
  - User Experience Standards
  - Governance
Templates requiring updates:
  ✅ plan-template.md (aligned with mobile architecture)
  ✅ spec-template.md (aligned with user journey requirements)
  ✅ tasks-template.md (aligned with mobile project structure)
Follow-up TODOs: None
-->

# WiFi Device Controller Constitution

## Core Principles

### I. Cross-Platform First

Every feature MUST work identically on iOS and Android unless platform-specific behavior is explicitly required and documented. The codebase uses Flutter for unified cross-platform development.

**Rationale**: Ensures consistent user experience across platforms and reduces maintenance overhead.

**Rules**:
- Shared business logic written in Dart
- Platform-specific code isolated using platform channels
- UI components use Material Design with iOS adaptations where appropriate
- All features tested on both iOS and Android before completion

### II. Hardware Connectivity Reliability

WiFi device connections MUST be robust, with proper error handling, retry mechanisms, and clear user feedback throughout the connection lifecycle.

**Rationale**: Hardware communication is inherently unreliable; graceful degradation and clear status communication are essential for user trust.

**Rules**:
- Connection state explicitly tracked and displayed to users
- Network errors caught and presented with actionable recovery steps
- Timeout values documented and configurable
- Offline mode supported where feasible with local caching
- Connection retry logic with exponential backoff

### III. Security and Privacy

All communication with WiFi devices MUST be encrypted. User credentials and device configuration MUST be stored securely using platform-native secure storage.

**Rationale**: WiFi hardware control often involves sensitive operations; security cannot be compromised.

**Rules**:
- Use HTTPS/TLS for all network communication
- Credentials stored using iOS Keychain and Android Keystore
- Device discovery limited to local network scope
- No sensitive data in logs or analytics
- User consent required before any device control operation

### IV. User Experience Standards

The app MUST provide immediate visual feedback for all user actions and maintain responsiveness even during network operations.

**Rationale**: Users interacting with physical hardware expect instantaneous feedback; perceived latency destroys trust.

**Rules**:
- All network operations run asynchronously off the UI thread
- Loading states displayed within 100ms of user action
- Operations timeout with clear error messages (no silent failures)
- Navigation intuitive with max 3 taps to any device control
- Accessibility standards met for both platforms (VoiceOver, TalkBack)

### V. Testing Discipline

Widget tests MUST cover all UI flows. Integration tests MUST verify WiFi connection and device control workflows. Platform-specific behavior MUST be validated on real devices.

**Rationale**: Cross-platform development and hardware integration introduce multiple failure modes; comprehensive testing is non-negotiable.

**Rules**:
- Widget tests for all screens and user interactions
- Integration tests for device discovery, connection, and control operations
- Mock WiFi devices for automated testing
- Manual testing on physical iOS and Android devices before release
- Test coverage minimum 80% for business logic

## Cross-Platform Architecture

**Platform Structure**: Flutter mobile app (iOS + Android)

**Code Organization**:
- `lib/models/` - Data models (devices, commands, connection states)
- `lib/services/` - WiFi communication, device management, storage
- `lib/ui/` - Screens, widgets, navigation
- `lib/platform/` - Platform-specific implementations (iOS/Android native code)

**Platform Channels**: Used only for:
- Native WiFi discovery APIs
- Secure credential storage (Keychain/Keystore)
- Background connection monitoring
- Platform-specific permissions

## WiFi Hardware Integration

**Discovery Protocol**: Document the WiFi device discovery mechanism (mDNS, SSDP, custom protocol, etc.) in spec.md for each feature.

**Command Protocol**: All device control commands MUST have:
- Documented request/response format
- Timeout specification (recommended: 5-10 seconds)
- Error codes and meanings
- Retry policy

**Connection Management**:
- Device state persisted locally for reconnection
- Connection health monitoring with heartbeat
- Graceful handling of device unavailability
- User notification for connection state changes

## User Experience Standards

**Onboarding**: First-time users MUST be guided through:
- Network permissions explanation
- WiFi device discovery process
- Device pairing workflow
- Basic control operations demo

**Error Handling**: All error messages MUST:
- Explain what happened in plain language
- Suggest specific remediation steps
- Provide a "Try Again" action where applicable
- Include support contact for unrecoverable errors

**Performance Targets**:
- App launch to interactive: < 2 seconds
- Device discovery complete: < 5 seconds on local network
- Command execution acknowledged: < 500ms (visual feedback)
- Command completion: < 5 seconds (or progress indicator)

## Governance

**Constitution Authority**: This constitution governs all development decisions. Any deviation MUST be explicitly justified in plan.md under "Complexity Tracking".

**Amendment Process**:
- Amendments require update to this file via `/speckit.constitution`
- Version bumped according to semantic versioning
- Dependent templates (plan, spec, tasks) reviewed and updated
- Changes communicated to all project contributors

**Compliance Verification**:
- All PRs MUST include Constitution Check section in plan.md
- Constitution violations flagged during code review
- Principles referenced in spec.md acceptance criteria

**Version**: 1.0.0 | **Ratified**: 2025-10-12 | **Last Amended**: 2025-10-12
