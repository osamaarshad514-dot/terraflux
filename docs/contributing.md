# Contributing

## Getting started

1. Fork / branch from `main`.
2. Build with tests enabled and ensure `ctest` passes.
3. Keep changes focused; unrelated formatting sweeps are discouraged.

## Pull request expectations

- Include tests when fixing bugs or adding parser-visible behavior.
- Update `docs/format-spec.md` if the TFX layout changes.
- Note user-visible API changes in `CHANGELOG.md` under `[Unreleased]`.

## Code review focus

- Ownership and cleanup on error paths in multi-stage parsers.
- Cross-section bounds checks when resolving string table indices.
- Cache eviction vs. borrowed view lifetimes in streaming code.

## Reporting issues

Include a minimal archive if possible (sanitized of farm-identifying data). Attach
`tf_validate_structure` output when reporting format disagreements between logger
firmware and library versions.

## Style

Match surrounding files. Prefer explicit cleanup labels over clever macros. Avoid
introducing new external dependencies — TerraFlux must build offline with CMake and
a system toolchain.
