# Changelog

All notable changes to TerraFlux are documented here.

## [2.4.1] - 2025-03-18

### Fixed
- Window cache eviction could double-free LRU nodes under sustained streaming.
- TFX2 header CRC verification used an incorrect byte range.
- String table loader miscomputed section-relative offsets.

### Changed
- Seed generator places section payloads after the full directory including footer.

## [2.4.0] - 2024-11-02

### Added
- `tf_recover_attempt` footer rebuild path for truncated uploads.
- Spatial index queries (`tf_index_query_bbox` internal).

## [2.3.0] - 2024-06-14

### Added
- Derived rate cache populated during streaming.
- Plugin notifications for serialization events.

## [2.2.0] - 2023-09-30

### Added
- TFX1 migration helper `tf_compat_migrate_v1`.

## [2.0.0] - 2021-04-12

### Added
- TFX2 container with section directory and footer XOR.
- Session API replacing legacy single-shot decode entry points.

## [1.2.0] - 2019-08-21

### Added
- Initial TFX1 reader for AgriSense FM-220 logger exports.
