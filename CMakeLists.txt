# Sentinel Master — Zephyr RTOS bench-test firmware (FW-001)
# SPDX-License-Identifier: MIT

cmake_minimum_required(VERSION 3.20.0)

# Out-of-tree Guition JC-ESP32P4-M3-DEV board definition
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

# Vendored shared library (git subtree) — private repo, no CI fetch needed
list(APPEND ZEPHYR_EXTRA_MODULES
	${CMAKE_CURRENT_SOURCE_DIR}/external/fw-sentinel-common-interface
)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(sentinel_master LANGUAGES C)

target_sources(app PRIVATE
	src/main.c
	src/bus_transport.c
	src/sim_nodes.c
	src/app_master.c
	src/poll_loop.c
	src/shell_cli.c
)

target_include_directories(app PRIVATE src)
