cmake_minimum_required(VERSION 3.16)

add_executable(tf_test_harness tf_test_harness.c)
target_link_libraries(tf_test_harness PRIVATE terraflux)

add_test(NAME harness_parse COMMAND tf_test_harness ${CMAKE_SOURCE_DIR}/corpus/shared/minimal_v2.tfx)
add_test(NAME harness_legacy COMMAND tf_test_harness ${CMAKE_SOURCE_DIR}/corpus/shared/legacy_v1.tfx)

add_executable(test_format test_format.c)
target_link_libraries(test_format PRIVATE terraflux)
add_test(NAME format_reject COMMAND test_format)

add_executable(test_session test_session.c)
target_link_libraries(test_session PRIVATE terraflux)
add_test(NAME session_lifecycle COMMAND test_session ${CMAKE_SOURCE_DIR}/corpus/shared/minimal_v2.tfx)

add_executable(test_stream test_stream.c)
target_link_libraries(test_stream PRIVATE terraflux)
add_test(NAME stream_iterate COMMAND test_stream ${CMAKE_SOURCE_DIR}/corpus/shared/multi_window_v2.tfx)

add_executable(test_index test_index.c)
target_link_libraries(test_index PRIVATE terraflux)
add_test(NAME index_query COMMAND test_index ${CMAKE_SOURCE_DIR}/corpus/shared/minimal_v2.tfx)

add_executable(test_serialize test_serialize.c)
target_link_libraries(test_serialize PRIVATE terraflux)
add_test(NAME serialize_roundtrip COMMAND test_serialize ${CMAKE_SOURCE_DIR}/corpus/shared/minimal_v2.tfx)

add_executable(test_validate test_validate.c)
target_link_libraries(test_validate PRIVATE terraflux)
add_test(NAME validate_structure COMMAND test_validate ${CMAKE_SOURCE_DIR}/corpus/shared/minimal_v2.tfx)

add_executable(test_cache test_cache.c)
target_link_libraries(test_cache PRIVATE terraflux)
add_test(NAME cache_warm COMMAND test_cache ${CMAKE_SOURCE_DIR}/corpus/shared/multi_window_v2.tfx)

add_executable(test_compat test_compat.c)
target_link_libraries(test_compat PRIVATE terraflux)
add_test(NAME compat_v1 COMMAND test_compat ${CMAKE_SOURCE_DIR}/corpus/shared/legacy_v1.tfx)
