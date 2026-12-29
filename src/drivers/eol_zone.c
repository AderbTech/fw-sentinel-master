/**
 * @file eol_zone.c
 * @brief SH008 8-zone EOL ADC classifier.
 */
#include "sentinel/drivers/eol_zone.h"

#include <string.h>

void eol_zone_init(eol_zone_bank_t *bank)
{
    uint8_t i;
    if (bank == NULL) {
        return;
    }
    memset(bank, 0, sizeof(*bank));
    bank->thr.short_mv = 500u;
    bank->thr.alarm_mv = 1500u;
    bank->thr.normal_mv = 2650u;
    bank->debounce_ms = 300u;
    for (i = 0; i < EOL_ZONE_COUNT; i++) {
        bank->ch[i].state = EOL_ZONE_OPEN;
        bank->ch[i].pending = EOL_ZONE_OPEN;
    }
}

void eol_zone_set_thresholds(eol_zone_bank_t *bank, const eol_zone_thresholds_t *thr)
{
    if (bank == NULL || thr == NULL) {
        return;
    }
    bank->thr = *thr;
}

void eol_zone_set_debounce(eol_zone_bank_t *bank, uint32_t debounce_ms)
{
    if (bank == NULL) {
        return;
    }
    bank->debounce_ms = debounce_ms;
}

eol_zone_state_t eol_zone_classify(const eol_zone_thresholds_t *thr, uint16_t mv)
{
    if (thr == NULL) {
        return EOL_ZONE_OPEN;
    }
    if (mv < thr->short_mv) {
        return EOL_ZONE_SHORT;
    }
    if (mv < thr->alarm_mv) {
        return EOL_ZONE_ALARM;
    }
    if (mv < thr->normal_mv) {
        return EOL_ZONE_NORMAL;
    }
    return EOL_ZONE_OPEN;
}

eol_zone_state_t eol_zone_update(eol_zone_bank_t *bank, uint8_t idx,
                                 uint16_t mv, uint32_t now_ms)
{
    eol_zone_state_t cls;
    eol_zone_channel_t *ch;

    if (bank == NULL || idx >= EOL_ZONE_COUNT) {
        return EOL_ZONE_OPEN;
    }
    ch = &bank->ch[idx];
    ch->last_mv = mv;
    cls = eol_zone_classify(&bank->thr, mv);

    if (cls != ch->pending) {
        ch->pending = cls;
        ch->pending_since_ms = now_ms;
    } else if ((now_ms - ch->pending_since_ms) >= bank->debounce_ms) {
        ch->state = ch->pending;
    }
    return ch->state;
}

uint8_t eol_zone_alarm_mask(const eol_zone_bank_t *bank)
{
    uint8_t mask = 0;
    uint8_t i;
    if (bank == NULL) {
        return 0;
    }
    for (i = 0; i < EOL_ZONE_COUNT; i++) {
        if (bank->ch[i].state == EOL_ZONE_ALARM) {
            mask = (uint8_t)(mask | (uint8_t)(1u << i));
        }
    }
    return mask;
}

bool eol_zone_any_supervision_fault(const eol_zone_bank_t *bank)
{
    uint8_t i;
    if (bank == NULL) {
        return false;
    }
    for (i = 0; i < EOL_ZONE_COUNT; i++) {
        if (bank->ch[i].state == EOL_ZONE_SHORT
            || bank->ch[i].state == EOL_ZONE_OPEN) {
            return true;
        }
    }
    return false;
}
