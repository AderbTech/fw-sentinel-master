/**
 * @file nodes.h
 * @brief Umbrella for Sentinel per-node data types (SH001–SH014).
 *
 * Pulls in @ref product.h, DEC-59 common header helpers, every `nodes/sh0xx.h`,
 * and the tagged-union dispatcher in @c nodes/telemetry.h.
 */
#ifndef SENTINEL_NODES_H
#define SENTINEL_NODES_H

#include "sentinel/product.h"
#include "sentinel/nodes/common.h"
#include "sentinel/nodes/sh001.h"
#include "sentinel/nodes/sh002.h"
#include "sentinel/nodes/sh003.h"
#include "sentinel/nodes/sh004.h"
#include "sentinel/nodes/sh005.h"
#include "sentinel/nodes/sh006.h"
#include "sentinel/nodes/sh007.h"
#include "sentinel/nodes/sh008.h"
#include "sentinel/nodes/sh009.h"
#include "sentinel/nodes/sh010.h"
#include "sentinel/nodes/sh011.h"
#include "sentinel/nodes/sh012.h"
#include "sentinel/nodes/sh013.h"
#include "sentinel/nodes/sh014.h"
#include "sentinel/nodes/telemetry.h"

#endif /* SENTINEL_NODES_H */
