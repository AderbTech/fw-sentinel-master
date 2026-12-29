/**
 * @file sentinel.h
 * @brief Umbrella header for fw-sentinel-common-interface.
 *
 * Includes COMBUS Rev 0.9, the SH001–SH015 product/node portfolio, and all
 * portable driver cores. Prefer finer-grained includes in firmware images that
 * enable only a subset of Kconfig drivers.
 */
#ifndef SENTINEL_SENTINEL_H
#define SENTINEL_SENTINEL_H

#include "sentinel/combus_types.h"
#include "sentinel/combus_crc.h"
#include "sentinel/combus_frame.h"
#include "sentinel/combus_codec.h"
#include "sentinel/combus_telemetry.h"
#include "sentinel/combus_master.h"
#include "sentinel/combus_slave.h"
#include "sentinel/product.h"
#include "sentinel/nodes.h"
#include "sentinel/sentinel_node_types.h"

#include "sentinel/drivers/bus_ops.h"
#include "sentinel/drivers/aht20.h"
#include "sentinel/drivers/ens160.h"
#include "sentinel/drivers/spl07.h"
#include "sentinel/drivers/veml7700.h"
#include "sentinel/drivers/ics43434.h"
#include "sentinel/drivers/st7735.h"
#include "sentinel/drivers/eol_zone.h"
#include "sentinel/drivers/rs485_transport.h"
#include "sentinel/drivers/status_led.h"

#endif /* SENTINEL_SENTINEL_H */
