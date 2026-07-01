# Developer guide

## Coding conventions

- C99, no compiler extensions required.
- Public symbols are prefixed with `tf_`.
- Internal headers live beside modules (`src/<module>/`) and must not be included by
  external code.
- Errors return `tf_status`; output pointers are validated at API boundaries.

## Adding a section type

1. Extend `tf_section_kind` in `tf_format.h`.
2. Add loader in `src/format/` and hook it inside `tf_parser.c`.
3. Document layout in `docs/format-spec.md`.
4. Extend `tools/mktfx_seed.py` and regenerate `corpus/`.
5. Add tests under `tests/` for round-trip or rejection behavior.

## Debugging parse failures

Enable trace logging:

```c
tf_config cfg;
tf_config_init(&cfg);
cfg.trace_level = 2;
```

Diagnostic messages are written to stderr via `tf_diag_*`.

## Sanitizer workflow

```sh
cmake -B build-asan -DTERRAFLUX_ENABLE_SANITIZERS=ON
cmake --build build-asan
ASAN_OPTIONS=detect_leaks=1 ctest --test-dir build-asan
```

## Release checklist

- Bump `TF_VERSION_*` in `tf_version.h`.
- Update `CHANGELOG.md`.
- Regenerate corpus seeds.
- Run unit tests and at least one fuzz harness smoke test.
