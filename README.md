# TerraFlux Archive Library

TerraFlux is a C library for reading, indexing, streaming, validating, and exporting
**TFX** field telemetry archives produced by precision agriculture equipment:
variable-rate applicators, soil sensor networks, yield monitors, and RTK guidance
loggers.

The library targets integrators building farm management tooling, offline field
analytics pipelines, and OEM data ingestion services.

## Features

- TFX2 container format with section directory and cross-section references
- Legacy TFX1 compatibility and in-memory migration to TFX2 layout
- Session-oriented API with reopen, reset, and borrowed-buffer modes
- Time-series window streaming with LRU payload and derived-rate caches
- Temporal/spatial index construction and channel-aware queries
- Structural, reference, and semantic validation passes
- Truncation recovery and footer rebuild helpers
- Plugin observer callbacks for pipeline instrumentation

## Building

Requirements: CMake 3.16+, C99 compiler.

```sh
cmake -B build -DTERRAFLUX_BUILD_TESTS=ON -DTERRAFLUX_BUILD_EXAMPLES=ON
cmake --build build
ctest --test-dir build
```

Sanitizer build:

```sh
cmake -B build-asan -DTERRAFLUX_ENABLE_SANITIZERS=ON
cmake --build build-asan
```

Fuzz targets (requires Clang libFuzzer, typically on Linux CI):

```sh
cmake -B build-fuzz -DTERRAFLUX_BUILD_FUZZ=ON -DTERRAFLUX_ENABLE_SANITIZERS=ON \
  -DCMAKE_C_FLAGS="-fsanitize=fuzzer,address,undefined"
cmake --build build-fuzz
```

## Quick start

```c
#include <terraflux/terraflux.h>

tf_config cfg;
tf_session *sess = NULL;

tf_config_init(&cfg);
cfg.build_index_on_open = 1;
tf_session_create(&cfg, &sess);
tf_session_open_memory(sess, data, len);

tf_field_info field;
tf_metadata_field_info(sess, &field);

tf_session_destroy(sess);
```

See `examples/` and `docs/` for additional usage patterns.

## Repository layout

| Path | Purpose |
|------|---------|
| `include/terraflux/` | Public headers |
| `src/` | Library implementation |
| `tests/` | Unit tests |
| `fuzz/` | libFuzzer harnesses |
| `examples/` | Sample programs |
| `corpus/` | Seed archives for fuzzing |
| `tools/` | Seed and developer utilities |
| `docs/` | Format spec and developer guides |

## Version

Current release: **2.4.1** (TFX2 format revision 0x0204).

## License

MIT — see [LICENSE](LICENSE).
