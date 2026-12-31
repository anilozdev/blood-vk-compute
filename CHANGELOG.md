# Changelog

## v0.1.0 (unreleased)

### Added

- Phase 9 hardening deliverables: fault-injection tests, one-hour soak test,
  `std.Unsafe` audit, quickstart, troubleshooting guide, compatibility table,
  and this changelog.
- Gate 9 runner and negative controls.

### Changed

- Documented all `std.Unsafe` use sites and their invariants.

### Known deferred items

- Teardown `SIGABRT` on an intentional skip-destroy leak remains documented and
  deferred; it is not reproducible in normal creation-failure paths.
