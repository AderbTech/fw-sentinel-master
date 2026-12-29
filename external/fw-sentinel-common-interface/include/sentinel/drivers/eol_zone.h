/**
 * @file eol_zone.h
 * @brief 8-zone single/double-EOL ADC classifier (SH008).
 *
 * Thresholds (Proposed, SEN-HW-008): 0.5 / 1.5 / 2.65 V on 3.3 V rail.
 * States: NORMAL, ALARM, SHORT, OPEN.
 */
#ifndef SENTINEL_DRIVERS_EOL_ZONE_H
#define SENTINEL_DRIVERS_EOL_ZONE_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Number of DEOL channels on SH008. */
#define EOL_ZONE_COUNT        8u

/** Classified zone state after debounce. */
typedef enum eol_zone_state {
    EOL_ZONE_NORMAL = 0,
    EOL_ZONE_ALARM  = 1,
    EOL_ZONE_SHORT  = 2,
    EOL_ZONE_OPEN   = 3
} eol_zone_state_t;

/** Millivolt thresholds on a 3.3 V ADC rail (SEN-HW-008 Proposed). */
typedef struct eol_zone_thresholds {
    uint16_t short_mv;    /**< Below → SHORT (default 500). */
    uint16_t alarm_mv;    /**< Below → ALARM (default 1500). */
    uint16_t normal_mv;   /**< Below → NORMAL (default 2650); above → OPEN. */
} eol_zone_thresholds_t;

typedef struct eol_zone_channel {
    eol_zone_state_t state;
    eol_zone_state_t pending;
    uint32_t         pending_since_ms;
    uint16_t         last_mv;
} eol_zone_channel_t;

typedef struct eol_zone_bank {
    eol_zone_thresholds_t thr;
    uint32_t              debounce_ms;  /* default 300 */
    eol_zone_channel_t    ch[EOL_ZONE_COUNT];
} eol_zone_bank_t;

void eol_zone_init(eol_zone_bank_t *bank);
void eol_zone_set_thresholds(eol_zone_bank_t *bank, const eol_zone_thresholds_t * thr);
void eol_zone_set_debounce(eol_zone_bank_t *bank, uint32_t debounce_ms);

/**
 * Classify one raw millivolt sample for zone @p idx at time @p now_ms.
 * Applies debounce before committing state.
 */
eol_zone_state_t eol_zone_update(eol_zone_bank_t *bank, uint8_t idx,
                                 uint16_t mv, uint32_t now_ms);

/** Classify without debounce (immediate). */
eol_zone_state_t eol_zone_classify(const eol_zone_thresholds_t *thr, uint16_t mv);

/** Pack ALARM bits into a zone byte (bit n = zone n in ALARM). */
uint8_t eol_zone_alarm_mask(const eol_zone_bank_t *bank);

/** True if any zone is SHORT or OPEN (supervision fault). */
bool eol_zone_any_supervision_fault(const eol_zone_bank_t *bank);

#ifdef __cplusplus
}
#endif

#endif /* SENTINEL_DRIVERS_EOL_ZONE_H */
