# Host CTest suite for sentinel_common

set(TEST_VECTORS_DIR "${CMAKE_SOURCE_DIR}/test_vectors")

add_library(sentinel_test_support STATIC
  mock_bus.c
  json_vectors.c
)
target_include_directories(sentinel_test_support PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/include
)
target_compile_definitions(sentinel_test_support PUBLIC
  SENTINEL_TEST_VECTORS_DIR="${TEST_VECTORS_DIR}"
)
target_link_libraries(sentinel_test_support PUBLIC sentinel_common)
target_link_libraries(sentinel_test_support PUBLIC m) # libm for ics43434

function(sentinel_add_test name src)
  add_executable(${name} ${src})
  target_link_libraries(${name} PRIVATE sentinel_test_support sentinel_common m)
  target_compile_definitions(${name} PRIVATE
    SENTINEL_TEST_VECTORS_DIR="${TEST_VECTORS_DIR}"
  )
  add_test(NAME ${name} COMMAND ${name})
endfunction()

sentinel_add_test(test_combus_crc       test_combus_crc.c)
sentinel_add_test(test_combus_frame     test_combus_frame.c)
sentinel_add_test(test_combus_loopback  test_combus_loopback.c)
sentinel_add_test(test_combus_vectors   test_combus_vectors.c)
sentinel_add_test(test_combus_telemetry test_combus_telemetry.c)
sentinel_add_test(test_node_types       test_node_types.c)
sentinel_add_test(test_drivers          test_drivers.c)
