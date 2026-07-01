# TerraFlux architecture

TerraFlux is organized as a layered C library that evolved from an earlier TFX1-only
reader (circa 2019) into the current session-centric TFX2 stack.

## Layer overview

```
  examples / fuzz harnesses / integrator apps
              |
  +----------- public API (include/terraflux/)
  |
  v
  session ---- stream ---- index ---- metadata
     |           |          |
     +-- cache --+          |
     |                      |
  format <----- validate ---+
     |
  io / core / util
```

## Session lifecycle

1. `tf_session_create` allocates configuration, scratch buffer, window/derived caches.
2. `tf_session_open_memory` probes magic, parses header + section directory, loads sections.
3. Optional index build attaches a `tf_index` owned by the archive until close.
4. Stream cursors borrow archive payload views; cache may copy window bytes on miss.
5. `tf_session_reopen` evicts caches and re-parses the same backing buffer.
6. `tf_session_close` notifies plugins, frees archive sections, drops caches.

## Format pipeline

The parser reads the fixed 48-byte TFX2 header, validates header CRC over the first 24 bytes
of the post-magic body, then walks the section directory. Each section loader receives a
slice bounded by `(offset, length)`:

| Section | Role |
|---------|------|
| STRT | String table for cross-section symbolic references |
| FMAN | Field manifest (operator, crop, area) |
| CHAN | Sensor channel definitions and calibration |
| WINS | Time windows + embedded payload blob |
| TRAK | RTK track segments referenced by windows |
| PRSC | Prescription zone polygons (optional) |
| META | Key/value metadata blocks |
| FOOT | XOR footer checksum over section CRCs |

Legacy TFX1 archives use a shorter header and omit the footer section. The compat module
rewrites the header and preserves trailing bytes for migration workflows.

## Caching model

Two LRU structures coexist:

- **Window cache** — owns copies of window payload slices keyed by `window_id`.
- **Derived cache** — owns float arrays of calibrated sample rates computed during streaming.

Eviction runs during insert when capacity is exceeded. Stream cursors must treat derived
views as valid only until the next `tf_stream_next` call.

## Ownership rules

| Object | Owner | Notes |
|--------|-------|-------|
| Archive backing buffer | Session/archive | Copied unless `borrow=1` |
| String table strings | Loaded sections | Freed on archive teardown |
| Window payload views | Archive blob or cache copy | Borrowed in `tf_window_view` |
| Derived rate arrays | Derived cache | Borrowed in `tf_window_view` |
| Serialized output | Caller | Freed via `tf_serialize_free_buffer` |
| Recovery buffer | Caller | Freed via `tf_recover_result_free` |

## Evolution notes

- v1.x used `tf_legacy_open_v1` naming; retained as macro alias in `tf_compat.h`.
- `tf_config_set_defaults_v1` preserves older integrator defaults (smaller cache, eager index).
- Spatial index queries were added in 2.3; time index remains primary for streaming.
