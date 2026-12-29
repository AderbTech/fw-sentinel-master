# Copyright (c) 2026 AderbTech
# SPDX-License-Identifier: MIT
#
# Dual-mode build:
#   - When ZEPHYR_BASE is defined → Zephyr out-of-tree module (zephyr_library)
#   - Otherwise → standalone C11 CMake library for bare-metal / host tests

cmake_minimum_required(VERSION 3.20)

set(SENTINEL_COMMON_ROOT ${CMAKE_CURRENT_SOURCE_DIR})

set(SENTINEL_COMBUS_SOURCES
  src/combus/combus_crc.c
  src/combus/combus_frame.c
  src/combus/combus_codec.c
  src/combus/combus_master.c
  src/combus/combus_slave.c
  src/combus/combus_telemetry.c
  src/nodes/product.c
  src/nodes/node_encode.c
  src/nodes/telemetry_dispatch.c
)

set(SENTINEL_DRIVER_SOURCES
  src/drivers/aht20.c
  src/drivers/ens160.c
  src/drivers/spl07.c
  src/drivers/veml7700.c
  src/drivers/ics43434.c
  src/drivers/st7735.c
  src/drivers/eol_zone.c
  src/drivers/rs485_transport.c
  src/drivers/status_led.c
)

if(DEFINED ZEPHYR_BASE)
  # ---------------------------------------------------------------------------
  # Zephyr out-of-tree module mode
  # ---------------------------------------------------------------------------
  zephyr_include_directories(include)

  if(CONFIG_SENTINEL_COMMON)
    zephyr_library_named(sentinel_common)
    zephyr_library_sources(zephyr/adapters/zephyr_bus.c)
    zephyr_include_directories(zephyr/adapters)

    if(CONFIG_SENTINEL_COMBUS)
      # Core always needed for frame/CRC/codec/nodes; master/slave are gated.
      zephyr_library_sources(
        src/combus/combus_crc.c
        src/combus/combus_frame.c
        src/combus/combus_codec.c
        src/combus/combus_telemetry.c
        src/nodes/product.c
        src/nodes/node_encode.c
        src/nodes/telemetry_dispatch.c
      )
      if(CONFIG_SENTINEL_COMBUS_MASTER)
        zephyr_library_sources(src/combus/combus_master.c)
      endif()
      if(CONFIG_SENTINEL_COMBUS_SLAVE)
        zephyr_library_sources(src/combus/combus_slave.c)
      endif()
    endif()

    if(CONFIG_SENTINEL_DRV_AHT20)
      zephyr_library_sources(src/drivers/aht20.c)
      zephyr_library_sources(zephyr/adapters/aht20_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_ENS160)
      zephyr_library_sources(src/drivers/ens160.c)
      zephyr_library_sources(zephyr/adapters/ens160_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_SPL07)
      zephyr_library_sources(src/drivers/spl07.c)
      zephyr_library_sources(zephyr/adapters/spl07_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_VEML7700)
      zephyr_library_sources(src/drivers/veml7700.c)
      zephyr_library_sources(zephyr/adapters/veml7700_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_ICS43434)
      zephyr_library_sources(src/drivers/ics43434.c)
      zephyr_library_sources(zephyr/adapters/ics43434_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_ST7735)
      zephyr_library_sources(src/drivers/st7735.c)
      zephyr_library_sources(zephyr/adapters/st7735_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_EOL_ZONE)
      zephyr_library_sources(src/drivers/eol_zone.c)
    endif()
    if(CONFIG_SENTINEL_DRV_RS485)
      zephyr_library_sources(src/drivers/rs485_transport.c)
      zephyr_library_sources(zephyr/adapters/rs485_zephyr.c)
    endif()
    if(CONFIG_SENTINEL_DRV_STATUS_LED)
      zephyr_library_sources(src/drivers/status_led.c)
      zephyr_library_sources(zephyr/adapters/status_led_zephyr.c)
    endif()
  endif()

else()
  # ---------------------------------------------------------------------------
  # Standalone C11 library (bare-metal STM32U375 / host unit tests)
  # ---------------------------------------------------------------------------
  project(sentinel_common
    VERSION 0.9.0
    LANGUAGES C
  )

  if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(_sentinel_top_level ON)
  else()
    set(_sentinel_top_level OFF)
  endif()
  option(SENTINEL_BUILD_TESTS "Build host CTest suite" ${_sentinel_top_level})
  option(SENTINEL_WERROR "Treat warnings as errors" ON)

  set(CMAKE_C_STANDARD 11)
  set(CMAKE_C_STANDARD_REQUIRED ON)
  set(CMAKE_C_EXTENSIONS OFF)

  add_compile_options(-Wall -Wextra -Wpedantic)
  if(SENTINEL_WERROR)
    add_compile_options(-Werror)
  endif()

  # --- combus ---
  add_library(sentinel_combus STATIC ${SENTINEL_COMBUS_SOURCES})
  target_include_directories(sentinel_combus
    PUBLIC
      $<BUILD_INTERFACE:${SENTINEL_COMMON_ROOT}/include>
      $<INSTALL_INTERFACE:include>
  )

  # --- drivers ---
  add_library(sentinel_drivers STATIC ${SENTINEL_DRIVER_SOURCES})
  target_include_directories(sentinel_drivers
    PUBLIC
      $<BUILD_INTERFACE:${SENTINEL_COMMON_ROOT}/include>
      $<INSTALL_INTERFACE:include>
  )

  # --- umbrella ---
  add_library(sentinel_common INTERFACE)
  target_link_libraries(sentinel_common INTERFACE sentinel_combus sentinel_drivers)
  target_include_directories(sentinel_common
    INTERFACE
      $<BUILD_INTERFACE:${SENTINEL_COMMON_ROOT}/include>
      $<INSTALL_INTERFACE:include>
  )

  add_library(AderbTech::sentinel_common ALIAS sentinel_common)
  add_library(AderbTech::sentinel_combus ALIAS sentinel_combus)
  add_library(AderbTech::sentinel_drivers ALIAS sentinel_drivers)

  if(SENTINEL_BUILD_TESTS)
    enable_testing()
    add_subdirectory(test/host)
  endif()

  include(GNUInstallDirs)
  install(TARGETS sentinel_combus sentinel_drivers
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  )
  install(DIRECTORY include/sentinel
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  )
  install(FILES test_vectors/combus_v09.json
    DESTINATION ${CMAKE_INSTALL_DATADIR}/sentinel
  )
endif()
