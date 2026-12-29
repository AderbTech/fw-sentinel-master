/**
 * @file sim_nodes.h
 * @brief Virtual COMBUS responders using the shared slave engine.
 */
#ifndef SENTINEL_SIM_NODES_H
#define SENTINEL_SIM_NODES_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void sim_nodes_init(void);
void sim_nodes_set_enabled(bool on);
bool sim_nodes_enabled(void);

/** Feed TX wire bytes into each virtual slave; queue reply bytes. */
void sim_nodes_on_wire_tx(const uint8_t *data, size_t len);

/** Non-blocking pop of one queued reply octet. Returns 0 if available. */
int sim_nodes_try_rx_byte(uint8_t *out);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_SIM_NODES_H */
