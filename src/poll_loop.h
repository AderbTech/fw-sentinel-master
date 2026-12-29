#ifndef SENTINEL_POLL_LOOP_H
#define SENTINEL_POLL_LOOP_H

#include "app_master.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void poll_loop_init(app_master_t *app);
void poll_loop_start(void);
void poll_loop_set_paused(bool paused);
bool poll_loop_is_paused(void);
app_master_t *poll_loop_app(void);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_POLL_LOOP_H */
