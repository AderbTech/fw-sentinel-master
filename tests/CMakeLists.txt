cmake_minimum_required(VERSION 3.20)
project(sentinel_master_host_tests C)

enable_testing()

set(SENTINEL_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SENTINEL_WERROR ON CACHE BOOL "" FORCE)

set(COMMON_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../external/fw-sentinel-common-interface)

add_subdirectory(${COMMON_ROOT} ${CMAKE_CURRENT_BINARY_DIR}/sentinel_common)

set(VECTORS_DIR ${COMMON_ROOT}/test_vectors)

# Golden wire vectors from the shared library
add_executable(test_combus_vectors
	${COMMON_ROOT}/test/host/test_combus_vectors.c
	${COMMON_ROOT}/test/host/json_vectors.c
)
target_link_libraries(test_combus_vectors PRIVATE sentinel_combus)
target_include_directories(test_combus_vectors PRIVATE
	${COMMON_ROOT}/test/host
	${COMMON_ROOT}/include
)
target_compile_definitions(test_combus_vectors PRIVATE
	SENTINEL_TEST_VECTORS_DIR="${VECTORS_DIR}"
)
target_compile_features(test_combus_vectors PRIVATE c_std_11)
add_test(NAME test_combus_vectors COMMAND test_combus_vectors)

# Thin local shim tests (direct UID enrol, poll cursor)
add_executable(test_app_master_shim test_app_master_shim.c
	../src/app_master.c
)
target_link_libraries(test_app_master_shim PRIVATE sentinel_combus)
target_include_directories(test_app_master_shim PRIVATE
	../src
	${COMMON_ROOT}/include
)
target_compile_features(test_app_master_shim PRIVATE c_std_11)
target_compile_options(test_app_master_shim PRIVATE -Wall -Wextra -Wpedantic -Werror)
add_test(NAME test_app_master_shim COMMAND test_app_master_shim)
