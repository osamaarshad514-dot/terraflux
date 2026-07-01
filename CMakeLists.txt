cmake_minimum_required(VERSION 3.16)
project(terraflux VERSION 2.4.1 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(TERRAFLUX_BUILD_TESTS "Build unit tests" ON)
option(TERRAFLUX_BUILD_EXAMPLES "Build example programs" ON)
option(TERRAFLUX_BUILD_FUZZ "Build fuzz targets" OFF)
option(TERRAFLUX_ENABLE_SANITIZERS "Enable ASan/UBSan for dev builds" OFF)

if(TERRAFLUX_ENABLE_SANITIZERS)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

set(TERRAFLUX_PUBLIC_HEADERS
    include/terraflux/terraflux.h
    include/terraflux/tf_errors.h
    include/terraflux/tf_version.h
    include/terraflux/tf_config.h
    include/terraflux/tf_session.h
    include/terraflux/tf_format.h
    include/terraflux/tf_stream.h
    include/terraflux/tf_index.h
    include/terraflux/tf_cache.h
    include/terraflux/tf_serialize.h
    include/terraflux/tf_validate.h
    include/terraflux/tf_recover.h
    include/terraflux/tf_compat.h
    include/terraflux/tf_metadata.h
    include/terraflux/tf_plugin.h
)

set(TERRAFLUX_SOURCES
    src/core/tf_alloc.c
    src/core/tf_config.c
    src/core/tf_diag.c
    src/core/tf_endian.c
    src/core/tf_errors.c
    src/core/tf_version.c
    src/io/tf_bufio.c
    src/io/tf_memio.c
    src/io/tf_slice.c
    src/format/tf_format_probe.c
    src/format/tf_header.c
    src/format/tf_section.c
    src/format/tf_strtab.c
    src/format/tf_parser.c
    src/format/tf_footer.c
    src/format/tf_chandef.c
    src/format/tf_window.c
    src/format/tf_track.c
    src/format/tf_presc.c
    src/format/tf_meta.c
    src/format/tf_manifest.c
    src/stream/tf_cursor.c
    src/stream/tf_window_iter.c
    src/stream/tf_track_iter.c
    src/index/tf_time_index.c
    src/index/tf_spatial_index.c
    src/index/tf_channel_index.c
    src/index/tf_index_builder.c
    src/cache/tf_lru.c
    src/cache/tf_window_cache.c
    src/cache/tf_derived_cache.c
    src/cache/tf_cache_api.c
    src/serialize/tf_writer.c
    src/serialize/tf_snapshot.c
    src/serialize/tf_export.c
    src/validate/tf_struct_check.c
    src/validate/tf_ref_check.c
    src/validate/tf_semantic.c
    src/recover/tf_truncate.c
    src/recover/tf_rebuild.c
    src/recover/tf_repair.c
    src/compat/tf_v1_reader.c
    src/compat/tf_v1_migrate.c
    src/compat/tf_legacy_names.c
    src/metadata/tf_field_query.c
    src/metadata/tf_channel_query.c
    src/metadata/tf_stats.c
    src/plugin/tf_observer.c
    src/plugin/tf_notify.c
    src/session/tf_session.c
    src/session/tf_reopen.c
    src/session/tf_attach.c
    src/util/tf_crc32.c
    src/util/tf_hash.c
    src/util/tf_time.c
    src/util/tf_coord.c
    src/util/tf_log.c
)

add_library(terraflux STATIC ${TERRAFLUX_SOURCES})
target_include_directories(terraflux
    PUBLIC  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    PRIVATE ${CMAKE_SOURCE_DIR}/src
            ${CMAKE_SOURCE_DIR}/src/core
            ${CMAKE_SOURCE_DIR}/src/io
            ${CMAKE_SOURCE_DIR}/src/format
            ${CMAKE_SOURCE_DIR}/src/stream
            ${CMAKE_SOURCE_DIR}/src/index
            ${CMAKE_SOURCE_DIR}/src/cache
            ${CMAKE_SOURCE_DIR}/src/serialize
            ${CMAKE_SOURCE_DIR}/src/validate
            ${CMAKE_SOURCE_DIR}/src/recover
            ${CMAKE_SOURCE_DIR}/src/compat
            ${CMAKE_SOURCE_DIR}/src/metadata
            ${CMAKE_SOURCE_DIR}/src/plugin
            ${CMAKE_SOURCE_DIR}/src/session
            ${CMAKE_SOURCE_DIR}/src/util
)
target_link_libraries(terraflux PRIVATE m)
target_compile_definitions(terraflux PRIVATE TERRAFLUX_BUILDING)

if(TERRAFLUX_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(TERRAFLUX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(TERRAFLUX_BUILD_FUZZ)
    add_subdirectory(fuzz)
endif()

install(TARGETS terraflux ARCHIVE DESTINATION lib)
install(FILES ${TERRAFLUX_PUBLIC_HEADERS} DESTINATION include/terraflux)
