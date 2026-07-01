cmake_minimum_required(VERSION 3.16)

add_executable(tf_dump tf_dump.c)
target_link_libraries(tf_dump PRIVATE terraflux)

add_executable(tf_stream_demo tf_stream_demo.c)
target_link_libraries(tf_stream_demo PRIVATE terraflux)

add_executable(tf_export_demo tf_export_demo.c)
target_link_libraries(tf_export_demo PRIVATE terraflux)
