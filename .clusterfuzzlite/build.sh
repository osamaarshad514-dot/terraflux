#!/bin/bash -eu

# ClusterFuzzLite build script for terraflux

if [ -z "${OUT:-}" ]; then
    echo "OUT environment variable not set" >&2
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"

cd "$ROOT_DIR"

export CC="${CC:-clang}"
export CXX="${CXX:-clang++}"
export CFLAGS="${CFLAGS:-} -O1 -gline-tables-only -DFUZZING_BUILD_MODE_UNSAFE_FOR_PRODUCTION"
export CXXFLAGS="${CXXFLAGS:-$CFLAGS}"
export LIB_FUZZING_ENGINE="${LIB_FUZZING_ENGINE:--fsanitize=fuzzer}"

cmake -B build-fuzz -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DTERRAFLUX_BUILD_FUZZ=ON \
    -DTERRAFLUX_BUILD_TESTS=OFF \
    -DTERRAFLUX_BUILD_EXAMPLES=OFF \
    -DTERRAFLUX_ENABLE_SANITIZERS=ON

cmake --build build-fuzz --parallel "$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

for fuzzer in tf_session_fuzzer tf_stream_fuzzer tf_serialize_fuzzer \
              tf_recover_fuzzer tf_legacy_fuzzer; do
    cp "build-fuzz/fuzz/${fuzzer}" "${OUT}/"
done

# Install seed corpora alongside fuzzers
if [ -d corpus ]; then
    for fuzzer in tf_session_fuzzer tf_stream_fuzzer tf_serialize_fuzzer \
                  tf_recover_fuzzer tf_legacy_fuzzer; do
        dest="${OUT}/${fuzzer}_seed_corpus.zip"
        if command -v zip >/dev/null 2>&1; then
            (cd corpus && zip -r "$dest" shared "${fuzzer#tf_}" 2>/dev/null || zip -r "$dest" shared) || true
        fi
    done
fi

echo "Built fuzz targets into ${OUT}"
