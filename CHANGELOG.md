# Changelog

All notable changes to this repository are listed here. Versions follow [Semantic Versioning](https://semver.org/).
Entries under **Breaking** need source changes in code that used the affected API; any of them calls for a major
version bump (a minor bump before 1.0).

## [Unreleased]

### Breaking

- A `Log()` hook with the wrong parameters is a compile error. It was taken for a missing hook and never called. A
  port with such a member under a hook's name must correct its signature or rename it.

### Added

- CANopen client driver, first version: NMT master, SDO client (expedited and segmented, with the node's abort
  codes), heartbeat and node-guarding consumer, EMCY queue, SYNC producer, TPDO and RPDO with PDO configuration in
  the profile's order, store and restore parameters, and CiA 402 drive helpers, over a classic CAN frame port
  (`CanInterface`: `Send`, `Receive`, `NowUs`). Not verified on hardware.
- Host example, ESP32 TWAI example, and tests against an independent model of the bus, its nodes and a drive.
- Declares its hardware level in `driver.yml` (`hardware.level: H0`, host model only) and in the README badge; nothing
  in this driver is verified on a chip.

### Changed

- The ESP32 examples build with espidf-tools v1.1.0, which takes ESP-IDF v5.5.7 (Mbed TLS 3.6.8 security fixes) instead
  of the moving `release/v5.5`; the CI container has the same commit.
- **plan-driver skill: the driver stands on its own.** The plan no longer surveys kb-core or proposes
  concepts to it; section 5 lists what the driver asks of its own port and board instead.
- Takes driver-template #45: `tools/preflight.sh --container` also runs the ESP32 example builds and the MISRA scan, and
  the host tests accept the GCC 10 floor.
- Builds and passes its tests with the declared compiler floor, GCC 10 and Clang 13 (`language.compilers`), as the
  weekly floor job checks.
- The `_u8`, `_u16` and `_u32` literal operators are `constexpr` instead of `consteval` on Clang 13 (Clang 13 leaves a
  consteval call in a template member unevaluated and then fails to link); a literal that does not fit is still a
  compile error where it is a constant expression, and traps where it is not. Other compilers are unchanged.

### Fixed

- Drive waits are pinned to `drive_timeout_us` by tests on a slow node; `DriveResetFault()` uses one clock for both
  waits and leaves the controlword at 0x0000; `ReadRawSdo()`/`WriteRawSdo()` drain stale replies first; a boot-up
  frame during a guard request is no longer taken as the guard reply.
