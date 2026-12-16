/**
 * @file    mh2030b_rtc.c
 * @brief   RTC peripheral driver implementation for MH2030B series MCUs.
 *
 * Copyright (c) 2026 Megahunt Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 */

#include "mh2030b_rtc.h"

#define RTC_TIMEOUT              (0x00020000UL)
#define RTC_BCD_NIBBLE_SHIFT     (4U)
#define RTC_BCD_NIBBLE_MASK      (0x0FU)
#define RTC_BCD_RADIX            (10U)
#define RTC_DEFAULT_ASYNCH_DIV   (0x7FU)
#define RTC_DEFAULT_SYNCH_DIV    (0x00FFU)

static uint8_t bin_to_bcd(uint8_t val)
{
    return (uint8_t)(((val / RTC_BCD_RADIX) << RTC_BCD_NIBBLE_SHIFT) | (val % RTC_BCD_RADIX));
}

static uint8_t bcd_to_bin(uint8_t val)
{
    return (uint8_t)((((val >> RTC_BCD_NIBBLE_SHIFT) & RTC_BCD_NIBBLE_MASK) * RTC_BCD_RADIX) +
                     (val & RTC_BCD_NIBBLE_MASK));
}

static mh_status_t rtc_isr_wait(uint32_t mask, uint32_t expected)
{
    uint32_t timeout = RTC_TIMEOUT;

    while ((RTC->isr & mask) != expected) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    return MH_OK;
}

void rtc_write_protect_disable(void)
{
    RTC->wpr = RTC_WPR_KEY1;
    RTC->wpr = RTC_WPR_KEY2;
}

void rtc_write_protect_enable(void)
{
    RTC->wpr = RTC_WPR_LOCK_KEY;
}

mh_status_t rtc_init_mode_enter(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    if ((RTC->isr & RTC_ISR_INITF_MASK) == 0UL) {
        RTC->isr = RTC_ISR_INIT_ENTER_VAL;
        while ((RTC->isr & RTC_ISR_INITF_MASK) == 0UL) {
            if (timeout == 0UL) {
                return MH_ERR_TIMEOUT;
            }
            timeout--;
        }
    }
    return MH_OK;
}

void rtc_init_mode_exit(void)
{
    MH_REG_CLR(RTC->isr, RTC_ISR_INIT_MASK);
}

mh_status_t rtc_synchro_wait(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    RTC->isr &= RTC_ISR_RSF_CLEAR_MASK;
    while ((RTC->isr & RTC_ISR_RSF_MASK) == 0UL) {
        if (timeout == 0UL) {
            rtc_write_protect_enable();
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    rtc_write_protect_enable();
    return MH_OK;
}

void rtc_cfg_default(rtc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->hour_fmt      = RTC_HOUR_FMT_24;
    cfg->asynch_prediv = RTC_DEFAULT_ASYNCH_DIV;
    cfg->synch_prediv  = RTC_DEFAULT_SYNCH_DIV;
}

mh_status_t rtc_init(const rtc_cfg_t *cfg)
{
    mh_status_t status;

    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return MH_ERR_PARAM;
    }

    MH_ASSERT(RTC_HOUR_FMT_VALID(cfg->hour_fmt));
    MH_ASSERT(RTC_ASYNCH_PREDIV_VALID(cfg->asynch_prediv));
    MH_ASSERT(RTC_SYNCH_PREDIV_VALID(cfg->synch_prediv));

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        if (cfg->hour_fmt == RTC_HOUR_FMT_12) {
            MH_REG_SET(RTC->cr, RTC_CR_FMT_MASK);
        } else {
            MH_REG_CLR(RTC->cr, RTC_CR_FMT_MASK);
        }

        RTC->prer = MH_FIELD_PREP(RTC_PRER_PREDIV_S_MASK, RTC_PRER_PREDIV_S_POS,
                                  cfg->synch_prediv) |
                    MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS,
                                  cfg->asynch_prediv);
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();
    return status;
}

mh_status_t rtc_time_set(const rtc_time_t *time)
{
    mh_status_t status;
    uint32_t    tr;

    MH_ASSERT(time != NULL);
    if (time == NULL) {
        return MH_ERR_PARAM;
    }

    MH_ASSERT(RTC_AMPM_VALID(time->ampm));
    MH_ASSERT(time->hours <= 23U);
    MH_ASSERT(time->minutes <= 59U);
    MH_ASSERT(time->seconds <= 59U);

    tr = MH_FIELD_PREP(RTC_TR_HOUR_MASK, RTC_TR_HOUR_POS, bin_to_bcd(time->hours)) |
         MH_FIELD_PREP(RTC_TR_MIN_MASK, RTC_TR_MIN_POS, bin_to_bcd(time->minutes)) |
         MH_FIELD_PREP(RTC_TR_SEC_MASK, RTC_TR_SU_POS, bin_to_bcd(time->seconds)) |
         ((time->ampm == RTC_PM) ? RTC_TR_PM_MASK : 0UL);

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        RTC->tr = tr & RTC_TR_RESERVED_MASK;
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();

    if (status == MH_OK) {
        status = rtc_synchro_wait();
    }
    return status;
}

void rtc_time_get(rtc_time_t *time)
{
    uint32_t tr;
    uint32_t dr_dummy;

    MH_ASSERT(time != NULL);
    if (time == NULL) {
        return;
    }

    tr       = RTC->tr & RTC_TR_RESERVED_MASK;
    dr_dummy = RTC->dr;
    (void)dr_dummy;

    time->hours   = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_HOUR_MASK, RTC_TR_HOUR_POS, tr));
    time->minutes = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_MIN_MASK, RTC_TR_MIN_POS, tr));
    time->seconds = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_SEC_MASK, RTC_TR_SU_POS, tr));
    time->ampm    = ((tr & RTC_TR_PM_MASK) != 0UL) ? RTC_PM : RTC_AM;
}

mh_status_t rtc_date_set(const rtc_date_t *date)
{
    mh_status_t status;
    uint32_t    dr;

    MH_ASSERT(date != NULL);
    if (date == NULL) {
        return MH_ERR_PARAM;
    }

    MH_ASSERT((date->weekday >= 1U) && (date->weekday <= 7U));
    MH_ASSERT((date->month >= 1U) && (date->month <= 12U));
    MH_ASSERT((date->day >= 1U) && (date->day <= 31U));
    MH_ASSERT(date->year <= 99U);

    dr = MH_FIELD_PREP(RTC_DR_YEAR_MASK, RTC_DR_YEAR_POS, bin_to_bcd(date->year)) |
         MH_FIELD_PREP(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, date->weekday) |
         MH_FIELD_PREP(RTC_DR_MONTH_MASK, RTC_DR_MONTH_POS, bin_to_bcd(date->month)) |
         MH_FIELD_PREP(RTC_DR_DAY_MASK, RTC_DR_DAY_POS, bin_to_bcd(date->day));

    rtc_write_protect_disable();
    status = rtc_init_mode_enter();
    if (status == MH_OK) {
        RTC->dr = dr & RTC_DR_RESERVED_MASK;
        rtc_init_mode_exit();
    }
    rtc_write_protect_enable();

    if (status == MH_OK) {
        status = rtc_synchro_wait();
    }
    return status;
}

void rtc_date_get(rtc_date_t *date)
{
    uint32_t dr;

    MH_ASSERT(date != NULL);
    if (date == NULL) {
        return;
    }

    dr            = RTC->dr & RTC_DR_RESERVED_MASK;
    date->year    = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_YEAR_MASK, RTC_DR_YEAR_POS, dr));
    date->weekday = (uint8_t)MH_FIELD_GET(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, dr);
    date->month   = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_MONTH_MASK, RTC_DR_MONTH_POS, dr));
    date->day     = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_DAY_MASK, RTC_DR_DAY_POS, dr));
}

mh_status_t rtc_wakeup_enable(void)
{
    rtc_write_protect_disable();
    MH_REG_SET(RTC->cr, RTC_CR_WUTE_MASK);
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_wakeup_disable(void)
{
    uint32_t timeout = RTC_TIMEOUT;

    rtc_write_protect_disable();
    MH_REG_CLR(RTC->cr, RTC_CR_WUTE_MASK);
    while ((RTC->isr & RTC_ISR_WUTWF_MASK) == 0UL) {
        if (timeout == 0UL) {
            rtc_write_protect_enable();
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }
    rtc_write_protect_enable();
    return MH_OK;
}

void rtc_backup_write(uint8_t reg_idx, uint32_t data)
{
    MH_ASSERT(RTC_BKP_IDX_VALID(reg_idx));
    if (RTC_BKP_IDX_VALID(reg_idx)) {
        RTC->bkpr[reg_idx] = data;
    }
}

uint32_t rtc_backup_read(uint8_t reg_idx)
{
    MH_ASSERT(RTC_BKP_IDX_VALID(reg_idx));
    if (RTC_BKP_IDX_VALID(reg_idx)) {
        return RTC->bkpr[reg_idx];
    }
    return 0UL;
}

void rtc_it_enable(rtc_it_mask_t it_mask)
{
    uint32_t cr_bits;

    MH_ASSERT((it_mask & ~RTC_IT_ALL_MASK) == 0UL);
    cr_bits = it_mask & (RTC_IT_ALRA | RTC_IT_WUT | RTC_IT_TS);
    rtc_write_protect_disable();
    if (cr_bits != 0UL) {
        MH_REG_SET(RTC->cr, cr_bits);
    }
    if ((it_mask & RTC_IT_TAMPER) != 0UL) {
        MH_REG_SET(RTC->tafcr, RTC_TAFCR_TAMPIE_MASK);
    }
    rtc_write_protect_enable();
}

void rtc_it_disable(rtc_it_mask_t it_mask)
{
    uint32_t cr_bits;

    MH_ASSERT((it_mask & ~RTC_IT_ALL_MASK) == 0UL);
    cr_bits = it_mask & (RTC_IT_ALRA | RTC_IT_WUT | RTC_IT_TS);
    rtc_write_protect_disable();
    if (cr_bits != 0UL) {
        MH_REG_CLR(RTC->cr, cr_bits);
    }
    if ((it_mask & RTC_IT_TAMPER) != 0UL) {
        MH_REG_CLR(RTC->tafcr, RTC_TAFCR_TAMPIE_MASK);
    }
    rtc_write_protect_enable();
}

bool rtc_flag_get(rtc_flag_mask_t flag)
{
    MH_ASSERT((flag & ~RTC_FLAG_ALL_MASK) == 0UL);
    return (RTC->isr & flag) != 0UL;
}

void rtc_flag_clear(rtc_flag_mask_t flags)
{
    MH_ASSERT((flags & ~RTC_FLAG_ALL_MASK) == 0UL);
    RTC->isr = (~((flags | RTC_ISR_INIT_MASK) & RTC_ISR_FLAG_CLEAR_MASK)) |
               (RTC->isr & RTC_ISR_INIT_MASK);
}

void rtc_alarm_cfg_default(rtc_alarm_cfg_t *alarm)
{
    MH_ASSERT(alarm != NULL);
    if (alarm != NULL) {
        *alarm = (rtc_alarm_cfg_t){{0U, 0U, 0U, RTC_AM}, RTC_ALARM_MASK_ALL, false, 1U};
        if ((RTC->cr & RTC_CR_FMT_MASK) != 0UL) {
            alarm->time.hours = 12U;
        }
    }
}

mh_status_t rtc_alarm_set(const rtc_alarm_cfg_t *alarm)
{
    MH_ASSERT(alarm != NULL);
    if (alarm == NULL) {
        return MH_ERR_PARAM;
    }

    const bool twelve_hours = (RTC->cr & RTC_CR_FMT_MASK) != 0UL;
    const uint8_t min_hour = twelve_hours ? 1U : 0U;
    const uint8_t max_hour = twelve_hours ? 12U : 23U;
    const uint8_t max_day = alarm->weekday_sel ? 7U : 31U;
    if ((alarm->time.hours < min_hour) || (alarm->time.hours > max_hour) ||
        (alarm->time.minutes > 59U) || (alarm->time.seconds > 59U) ||
        !RTC_AMPM_VALID(alarm->time.ampm) || ((alarm->mask & ~RTC_ALARM_MASK_ALL) != 0UL) ||
        (alarm->date_weekday < 1U) || (alarm->date_weekday > max_day)) {
        return MH_ERR_PARAM;
    }
    if ((RTC->cr & RTC_CR_ALRAE_MASK) != 0UL) {
        return MH_ERR_BUSY;
    }

    const mh_status_t status = rtc_isr_wait(RTC_ISR_ALRAWF_MASK, RTC_ISR_ALRAWF_MASK);
    if (status == MH_OK) {
        rtc_write_protect_disable();
        RTC->alrmar = alarm->mask |
                      MH_FIELD_PREP(RTC_TR_SEC_MASK, RTC_TR_SU_POS, bin_to_bcd(alarm->time.seconds)) |
                      MH_FIELD_PREP(RTC_TR_MIN_MASK, RTC_TR_MIN_POS, bin_to_bcd(alarm->time.minutes)) |
                      MH_FIELD_PREP(RTC_TR_HOUR_MASK, RTC_TR_HOUR_POS, bin_to_bcd(alarm->time.hours)) |
                      MH_FIELD_PREP(RTC_ALRMAR_DATE_MASK, RTC_ALRMAR_DATE_POS, bin_to_bcd(alarm->date_weekday)) |
                      ((twelve_hours && (alarm->time.ampm == RTC_PM)) ? RTC_TR_PM_MASK : 0UL) |
                      (alarm->weekday_sel ? RTC_ALRMAR_WDSEL_MASK : 0UL);
        rtc_write_protect_enable();
    }
    return status;
}

void rtc_alarm_get(rtc_alarm_cfg_t *alarm)
{
    MH_ASSERT(alarm != NULL);
    if (alarm == NULL) {
        return;
    }

    const uint32_t value = RTC->alrmar;
    alarm->time.hours = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_HOUR_MASK, RTC_TR_HOUR_POS, value));
    alarm->time.minutes = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_MIN_MASK, RTC_TR_MIN_POS, value));
    alarm->time.seconds = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_SEC_MASK, RTC_TR_SU_POS, value));
    alarm->time.ampm = (value & RTC_TR_PM_MASK) != 0UL ? RTC_PM : RTC_AM;
    alarm->date_weekday = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_ALRMAR_DATE_MASK, RTC_ALRMAR_DATE_POS, value));
    alarm->weekday_sel = (value & RTC_ALRMAR_WDSEL_MASK) != 0UL;
    alarm->mask = value & RTC_ALARM_MASK_ALL;
}

mh_status_t rtc_alarm_enable(void)
{
    rtc_write_protect_disable();
    MH_REG_SET(RTC->cr, RTC_CR_ALRAE_MASK);
    rtc_write_protect_enable();
    return MH_OK;
}

mh_status_t rtc_alarm_disable(void)
{
    rtc_write_protect_disable();
    MH_REG_CLR(RTC->cr, RTC_CR_ALRAE_MASK);
    rtc_write_protect_enable();
    return rtc_isr_wait(RTC_ISR_ALRAWF_MASK, RTC_ISR_ALRAWF_MASK);
}

mh_status_t rtc_alarm_subsecond_config(uint16_t subsecond, uint8_t compare_bits)
{
    if ((subsecond > RTC_ALRMASSR_SS_MASK) ||
        (compare_bits > (RTC_ALRMASSR_MASKSS_MASK >> RTC_ALRMASSR_MASKSS_POS))) {
        return MH_ERR_PARAM;
    }
    if ((RTC->cr & RTC_CR_ALRAE_MASK) != 0UL) {
        return MH_ERR_BUSY;
    }

    const mh_status_t status = rtc_isr_wait(RTC_ISR_ALRAWF_MASK, RTC_ISR_ALRAWF_MASK);
    if (status == MH_OK) {
        rtc_write_protect_disable();
        RTC->alrmassr = subsecond |
                       MH_FIELD_PREP(RTC_ALRMASSR_MASKSS_MASK, RTC_ALRMASSR_MASKSS_POS, compare_bits);
        rtc_write_protect_enable();
    }
    return status;
}

uint16_t rtc_alarm_subsecond_get(void)
{
    return (uint16_t)(RTC->alrmassr & RTC_ALRMASSR_SS_MASK);
}

uint16_t rtc_subsecond_get(void)
{
    const uint16_t value = (uint16_t)RTC->ssr;
    (void)RTC->dr;
    return value;
}

uint16_t rtc_wakeup_counter_get(void)
{
    return (uint16_t)(RTC->wutr & RTC_WUTR_RELOAD_MASK);
}

mh_status_t rtc_wakeup_config(rtc_wut_clk_t clk_src, uint16_t counter)
{
    MH_ASSERT(RTC_WUT_CLK_VALID(clk_src));
    if (!RTC_WUT_CLK_VALID(clk_src)) {
        return MH_ERR_PARAM;
    }

    const uint32_t enabled = RTC->cr & RTC_CR_WUTE_MASK;
    rtc_write_protect_disable();
    MH_REG_CLR(RTC->cr, RTC_CR_WUTE_MASK);
    const mh_status_t status = rtc_isr_wait(RTC_ISR_WUTWF_MASK, RTC_ISR_WUTWF_MASK);
    if (status == MH_OK) {
        MH_REG_MOD(RTC->cr, RTC_CR_WUCKSEL_MASK,
                   MH_FIELD_PREP(RTC_CR_WUCKSEL_MASK, RTC_CR_WUCKSEL_POS, clk_src));
        RTC->wutr = counter;
    }
    MH_REG_SET(RTC->cr, enabled);
    rtc_write_protect_enable();
    return status;
}

bool rtc_it_flag_get(rtc_it_mask_t interrupts)
{
    uint32_t cr_mask;
    uint32_t enabled;

    MH_ASSERT((interrupts & ~RTC_IT_ALL_MASK) == 0UL);
    cr_mask = interrupts & (RTC_IT_ALRA | RTC_IT_WUT | RTC_IT_TS);
    enabled = RTC->cr & cr_mask;
    return ((RTC->isr & (enabled >> RTC_IT_ISR_SHIFT)) != 0UL) ||
           (((interrupts & RTC_IT_TAMPER) != 0UL) && ((RTC->tafcr & RTC_TAFCR_TAMPIE_MASK) != 0UL) &&
            ((RTC->isr & (RTC_FLAG_TAMP1F | RTC_FLAG_TAMP2F)) != 0UL));
}

void rtc_it_flag_clear(rtc_it_mask_t it_flags)
{
    rtc_flag_mask_t flags = 0UL;

    MH_ASSERT((it_flags & ~RTC_IT_ALL_MASK) == 0UL);
    if ((it_flags & RTC_IT_ALRA) != 0UL) {
        flags |= RTC_FLAG_ALRAF;
    }
    if ((it_flags & RTC_IT_WUT) != 0UL) {
        flags |= RTC_FLAG_WUTF;
    }
    if ((it_flags & RTC_IT_TS) != 0UL) {
        flags |= RTC_FLAG_TSF;
    }
    if ((it_flags & RTC_IT_TAMPER) != 0UL) {
        flags |= (RTC_FLAG_TAMP1F | RTC_FLAG_TAMP2F);
    }
    if (flags != 0UL) {
        rtc_flag_clear(flags);
    }
}

void rtc_time_default(rtc_time_t *time)
{
    MH_ASSERT(time != NULL);
    if (time == NULL) {
        return;
    }

    time->hours   = 0U;
    time->minutes = 0U;
    time->seconds = 0U;
    time->ampm    = RTC_AM;
}

void rtc_date_default(rtc_date_t *date)
{
    MH_ASSERT(date != NULL);
    if (date == NULL) {
        return;
    }

    date->weekday = 1U;
    date->month   = 1U;
    date->day     = 1U;
    date->year    = 0U;
}

void rtc_wakeup_clock_set(rtc_wut_clk_t clk_src)
{
    MH_ASSERT(RTC_WUT_CLK_VALID(clk_src));
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->cr, RTC_CR_WUCKSEL_MASK,
               MH_FIELD_PREP(RTC_CR_WUCKSEL_MASK, RTC_CR_WUCKSEL_POS, clk_src));
    rtc_write_protect_enable();
}

void rtc_wakeup_counter_set(uint16_t counter)
{
    rtc_write_protect_disable();
    RTC->wutr = (uint32_t)counter;
    rtc_write_protect_enable();
}

void rtc_timestamp_config(rtc_edge_t edge, bool enable)
{
    MH_ASSERT(RTC_EDGE_VALID(edge));
    rtc_write_protect_disable();
    MH_REG_CLR(RTC->cr, RTC_CR_TSE_MASK);
    MH_REG_MOD(RTC->cr, RTC_CR_TSEDGE_MASK,
               (edge == RTC_EDGE_FALLING) ? RTC_CR_TSEDGE_MASK : 0UL);
    if (enable) {
        MH_REG_SET(RTC->cr, RTC_CR_TSE_MASK);
    }
    rtc_write_protect_enable();
}

void rtc_timestamp_get(rtc_timestamp_t *timestamp)
{
    uint32_t tr;
    uint32_t dr;

    MH_ASSERT(timestamp != NULL);
    if (timestamp == NULL) {
        return;
    }

    timestamp->subsecond    = rtc_timestamp_subsecond_get();
    tr                      = RTC->tstr & RTC_TR_RESERVED_MASK;
    dr                      = RTC->tsdr & RTC_DR_RESERVED_MASK;
    timestamp->time.hours   = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_HOUR_MASK, RTC_TR_HOUR_POS, tr));
    timestamp->time.minutes = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_MIN_MASK, RTC_TR_MIN_POS, tr));
    timestamp->time.seconds = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_TR_SEC_MASK, RTC_TR_SU_POS, tr));
    timestamp->time.ampm    = ((tr & RTC_TR_PM_MASK) != 0UL) ? RTC_PM : RTC_AM;
    timestamp->weekday      = (uint8_t)MH_FIELD_GET(RTC_DR_WDU_MASK, RTC_DR_WDU_POS, dr);
    timestamp->month        = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_MONTH_MASK, RTC_DR_MONTH_POS, dr));
    timestamp->day          = bcd_to_bin((uint8_t)MH_FIELD_GET(RTC_DR_DAY_MASK, RTC_DR_DAY_POS, dr));
}

uint16_t rtc_timestamp_subsecond_get(void)
{
    return (uint16_t)(RTC->tsssr & RTC_SSR_SS_MASK);
}

void rtc_tamper_enable_set(rtc_tamper_mask_t inputs, bool enable)
{
    MH_ASSERT(RTC_TAMPER_VALID(inputs));
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->tafcr, inputs, enable ? inputs : 0UL);
    rtc_write_protect_enable();
}

void rtc_tamper_trigger_set(rtc_tamper_mask_t inputs, bool falling_or_high)
{
    uint32_t mask;

    MH_ASSERT(RTC_TAMPER_VALID(inputs));
    MH_ASSERT((RTC->tafcr & inputs) == 0UL);
    mask = inputs << RTC_TAFCR_TAMP_TRIG_SHIFT;
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->tafcr, mask, falling_or_high ? mask : 0UL);
    rtc_write_protect_enable();
}

void rtc_tamper_sampling_config(rtc_tamper_filter_t filter, rtc_tamper_sample_t sample,
                                rtc_tamper_precharge_t precharge, bool pullup)
{
    MH_ASSERT(RTC_TAMPER_FILTER_VALID(filter));
    MH_ASSERT(RTC_TAMPER_SAMPLE_VALID(sample));
    MH_ASSERT(RTC_TAMPER_PRECHARGE_VALID(precharge));
    MH_ASSERT((RTC->tafcr & RTC_TAMPER_ALL) == 0UL);

    rtc_write_protect_disable();
    MH_REG_MOD(RTC->tafcr,
               RTC_TAFCR_TAMPFLT_MASK | RTC_TAFCR_TAMPFREQ_MASK | RTC_TAFCR_TAMPPRCH_MASK |
                   RTC_TAFCR_TAMPPUDIS_MASK,
               MH_FIELD_PREP(RTC_TAFCR_TAMPFLT_MASK, RTC_TAFCR_TAMPFLT_POS, filter) |
                   MH_FIELD_PREP(RTC_TAFCR_TAMPFREQ_MASK, RTC_TAFCR_TAMPFREQ_POS, sample) |
                   MH_FIELD_PREP(RTC_TAFCR_TAMPPRCH_MASK, RTC_TAFCR_TAMPPRCH_POS, precharge) |
                   (pullup ? 0UL : RTC_TAFCR_TAMPPUDIS_MASK));
    rtc_write_protect_enable();
}

void rtc_tamper_timestamp_set(bool enable)
{
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->tafcr, RTC_TAFCR_TAMPTS_MASK, enable ? RTC_TAFCR_TAMPTS_MASK : 0UL);
    rtc_write_protect_enable();
}

mh_status_t rtc_deinit(void)
{
    rtc_write_protect_disable();
    MH_REG_CLR(RTC->cr, RTC_CR_ALRAE_MASK | RTC_CR_WUTE_MASK);
    const uint32_t writable = RTC_ISR_ALRAWF_MASK | RTC_ISR_WUTWF_MASK;
    mh_status_t status = rtc_isr_wait(writable | RTC_ISR_RECALPF_MASK, writable);
    if (status == MH_OK) {
        status = rtc_init_mode_enter();
        if (status == MH_OK) {
            RTC->tr = 0UL;
            RTC->dr = RTC_DR_RESET_VAL;
            RTC->cr = 0UL;
            RTC->prer = MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS, RTC_DEFAULT_ASYNCH_DIV) |
                        RTC_DEFAULT_SYNCH_DIV;
            RTC->wutr = RTC_WUTR_RELOAD_MASK;
            RTC->alrmar = 0UL;
            RTC->alrmassr = 0UL;
        }
        rtc_init_mode_exit();
        if (status == MH_OK) {
            RTC->calr = 0UL;
            rtc_flag_clear(RTC_FLAG_ALRAF | RTC_FLAG_WUTF);
        }
    }

    rtc_write_protect_enable();
    return status == MH_OK ? rtc_synchro_wait() : status;
}

void rtc_daylight_saving_adjust(bool add_hour, bool store)
{
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->cr, RTC_CR_ADD1H_MASK | RTC_CR_SUB1H_MASK | RTC_CR_BKP_MASK,
               (add_hour ? RTC_CR_ADD1H_MASK : RTC_CR_SUB1H_MASK) |
                   (store ? RTC_CR_BKP_MASK : 0UL));
    rtc_write_protect_enable();
}

bool rtc_daylight_saving_stored_get(void)
{
    return (RTC->cr & RTC_CR_BKP_MASK) != 0UL;
}

void rtc_output_config(rtc_output_t source, bool active_low, bool push_pull)
{
    MH_ASSERT(RTC_OUTPUT_VALID(source));
    if (RTC_OUTPUT_VALID(source)) {
        rtc_write_protect_disable();
        MH_REG_MOD(RTC->tafcr, RTC_TAFCR_ALARMOUTTYPE_MASK,
                   push_pull ? RTC_TAFCR_ALARMOUTTYPE_MASK : 0UL);
        MH_REG_MOD(RTC->cr, RTC_CR_OSEL_MASK | RTC_CR_POL_MASK | RTC_CR_COE_MASK,
                   MH_FIELD_PREP(RTC_CR_OSEL_MASK, RTC_CR_OSEL_POS, source) |
                       (active_low ? RTC_CR_POL_MASK : 0UL));
        rtc_write_protect_enable();
    }
}

void rtc_calibration_output_config(rtc_calibration_output_t frequency, bool enable)
{
    MH_ASSERT((frequency == RTC_CALIBRATION_OUTPUT_512HZ) || (frequency == RTC_CALIBRATION_OUTPUT_1HZ));
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->cr, RTC_CR_COSEL_MASK | RTC_CR_COE_MASK,
               (frequency == RTC_CALIBRATION_OUTPUT_1HZ ? RTC_CR_COSEL_MASK : 0UL) |
               (enable ? RTC_CR_COE_MASK : 0UL));
    rtc_write_protect_enable();
}

mh_status_t rtc_smooth_calibration_config(rtc_calibration_period_t period, bool add_pulses,
                                          uint16_t subtract_pulses)
{
    if (((uint32_t)period > RTC_CALIBRATION_PERIOD_8S) ||
        (subtract_pulses > RTC_CALR_CALM_MASK) ||
        ((subtract_pulses & ((1UL << (uint32_t)period) - 1UL)) != 0UL)) {
        return MH_ERR_PARAM;
    }
    if ((RTC->isr & RTC_ISR_INITF_MASK) != 0UL) {
        return MH_ERR_BUSY;
    }

    const mh_status_t status = rtc_isr_wait(RTC_ISR_RECALPF_MASK, 0UL);
    if (status == MH_OK) {
        const uint32_t window = period == RTC_CALIBRATION_PERIOD_16S ? RTC_CALR_CALW16_MASK :
                                (period == RTC_CALIBRATION_PERIOD_8S ? RTC_CALR_CALW8_MASK : 0UL);
        rtc_write_protect_disable();
        RTC->calr = window | (add_pulses ? RTC_CALR_CALP_MASK : 0UL) | subtract_pulses;
        rtc_write_protect_enable();
    }
    return status;
}

mh_status_t rtc_shift(bool add_second, uint16_t subtract_subseconds)
{
    if ((subtract_subseconds > RTC_SHIFTR_SUBFS_MASK) ||
        (subtract_subseconds > (RTC->prer & RTC_PRER_PREDIV_S_MASK))) {
        return MH_ERR_PARAM;
    }
    if (((RTC->cr & RTC_CR_REFCKON_MASK) != 0UL) || ((RTC->isr & RTC_ISR_INITF_MASK) != 0UL)) {
        return MH_ERR_BUSY;
    }

    mh_status_t status = rtc_isr_wait(RTC_ISR_SHPF_MASK, 0UL);
    if (status == MH_OK) {
        rtc_write_protect_disable();
        RTC->shiftr = (add_second ? RTC_SHIFTR_ADD1S_MASK : 0UL) | subtract_subseconds;
        rtc_write_protect_enable();
        if ((RTC->cr & RTC_CR_BYPSHAD_MASK) == 0UL) {
            status = rtc_isr_wait(RTC_ISR_RSF_MASK, RTC_ISR_RSF_MASK);
        }
    }
    return status;
}

mh_status_t rtc_shadow_bypass_set(bool enable)
{
    rtc_write_protect_disable();
    MH_REG_MOD(RTC->cr, RTC_CR_BYPSHAD_MASK, enable ? RTC_CR_BYPSHAD_MASK : 0UL);
    rtc_write_protect_enable();
    return enable ? MH_OK : rtc_synchro_wait();
}

mh_status_t rtc_reference_clock_set(bool enable)
{
    if (enable && (RTC->prer !=
        (MH_FIELD_PREP(RTC_PRER_PREDIV_A_MASK, RTC_PRER_PREDIV_A_POS, RTC_DEFAULT_ASYNCH_DIV) |
         RTC_DEFAULT_SYNCH_DIV))) {
        return MH_ERR_PARAM;
    }

    rtc_write_protect_disable();
    const mh_status_t status = rtc_init_mode_enter();
    if (status == MH_OK) {
        MH_REG_MOD(RTC->cr, RTC_CR_REFCKON_MASK, enable ? RTC_CR_REFCKON_MASK : 0UL);
    }
    rtc_init_mode_exit();
    rtc_write_protect_enable();
    return status;
}
