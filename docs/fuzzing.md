# Fuzzing TerraFlux

TerraFlux ships libFuzzer harnesses under `fuzz/`. They are intended for long-running
robustness testing on CI infrastructure with Clang and libFuzzer available.

## Harnesses

| Target | Path exercised |
|--------|----------------|
| `tf_session_fuzzer` | Open → metadata → index → validate → cache warm → reopen |
| `tf_stream_fuzzer` | Open → cache warm → seek → repeated `tf_stream_next` loops |
| `tf_serialize_fuzzer` | Open → serialize summary/full → reopen serialized buffer |
| `tf_recover_fuzzer` | Open → validate → recover → reopen repaired buffer |
| `tf_legacy_fuzzer` | Detect TFX1 → open → migrate → serialize |

Each harness rejects trivial inputs (`size < 32` or `> 1 MiB`) but otherwise drives
production APIs with byte-derived configuration flags.

## Building

ClusterFuzzLite entry point:

```sh
export OUT=/path/to/artifacts
.clusterfuzzlite/build.sh
```

Manual build on Linux:

```sh
export CC=clang
export CXX=clang++
export LIB_FUZZING_ENGINE="-fsanitize=fuzzer"
cmake -B build-fuzz -DTERRAFLUX_BUILD_FUZZ=ON -DTERRAFLUX_ENABLE_SANITIZERS=ON
cmake --build build-fuzz
```

## Seed corpus

Regenerate seeds after format changes:

```sh
python3 tools/mktfx_seed.py corpus
```

Shared seeds live in `corpus/shared/`; per-target directories contain copies for
campaign triage.

## Local smoke test

```sh
./build-fuzz/fuzz/tf_session_fuzzer corpus/shared/minimal_v2.tfx -runs=1000
```

## Sanitizer configuration

`.clusterfuzzlite/project.yaml` enables AddressSanitizer and UndefinedBehaviorSanitizer.
Builds also pass `-DFUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION` as expected by OSS-Fuzz
compatible pipelines.
