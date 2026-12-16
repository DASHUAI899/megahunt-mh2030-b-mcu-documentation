/**
 * @file    mh2030b_tim.c
 * @brief   TIM peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_tim.h"
#include "mh2030b_rcc.h"

#define TIM1_DMA_BURST_REG_MASK  (0x0003FFFFUL)
#define TIM3_DMA_BURST_REG_MASK  (0x0001EFFFUL)
#define TIM16_DMA_BURST_REG_MASK (0x00023F7BUL)

static bool tim_channel_supported(const tim_reg_t *tim, tim_channel_t channel, bool complementary)
{
    if (complementary) {
        return ((tim == TIM1) && ((uint32_t)channel <= (uint32_t)TIM_CH_3)) ||
               (((tim == TIM16) || (tim == TIM17)) && (channel == TIM_CH_1));
    }
    return (TIM_SYNC_INSTANCE(tim) && TIM_CH_VALID(channel)) ||
           (((tim == TIM14) || (tim == TIM16) || (tim == TIM17)) && (channel == TIM_CH_1));
}

static bool tim_dma_burst_supported(const tim_reg_t *tim, tim_dma_base_t base, uint8_t count)
{
    uint32_t reg_mask = 0UL;
    uint32_t span;

    if (!TIM_DMA_BURST_VALID(base, count)) {
        return false;
    }

    if (tim == TIM1) {
        reg_mask = TIM1_DMA_BURST_REG_MASK;
    } else if (tim == TIM3) {
        reg_mask = TIM3_DMA_BURST_REG_MASK;
    } else if ((tim == TIM16) || (tim == TIM17)) {
        reg_mask = TIM16_DMA_BURST_REG_MASK;
    } else {
        return false;
    }

    span = ((1UL << (uint32_t)count) - 1UL) << (uint32_t)base;
    return (span & ~reg_mask) == 0UL;
}

void tim_deinit(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));

    if (tim == TIM1) {
        rcc_apb2_reset_enable(RCC_APB2_TIM1);
        rcc_apb2_reset_disable(RCC_APB2_TIM1);
    } else if (tim == TIM3) {
        rcc_apb1_reset_enable(RCC_APB1_TIM3);
        rcc_apb1_reset_disable(RCC_APB1_TIM3);
    } else if (tim == TIM14) {
        rcc_apb1_reset_enable(RCC_APB1_TIM14);
        rcc_apb1_reset_disable(RCC_APB1_TIM14);
    } else if (tim == TIM16) {
        rcc_apb2_reset_enable(RCC_APB2_TIM16);
        rcc_apb2_reset_disable(RCC_APB2_TIM16);
    } else if (tim == TIM17) {
        rcc_apb2_reset_enable(RCC_APB2_TIM17);
        rcc_apb2_reset_disable(RCC_APB2_TIM17);
    }
}

void tim_base_cfg_default(tim_base_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->prescaler   = 0U;
    cfg->mode        = TIM_COUNT_UP;
    cfg->period      = 0xFFFFUL;
    cfg->clock_div   = TIM_CKD_DIV1;
    cfg->rep_counter = 0U;
}

void tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg)
{
    uint32_t cr1;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(cfg != NULL);
    if ((tim == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_COUNT_MODE_VALID(cfg->mode));
    MH_ASSERT(TIM_CKD_VALID(cfg->clock_div));

    cr1 = tim->cr1 & ~(TIM_CR1_DIR_MASK | TIM_CR1_CMS_MASK | TIM_CR1_CKD_MASK);

    if (cfg->mode == TIM_COUNT_DOWN) {
        cr1 |= TIM_CR1_DIR_MASK;
    } else if (cfg->mode == TIM_COUNT_CENTER_DOWN) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 1UL);
    } else if (cfg->mode == TIM_COUNT_CENTER_UP) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 2UL);
    } else if (cfg->mode == TIM_COUNT_CENTER_UPDOWN) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 3UL);
    }

    cr1 |= MH_FIELD_PREP(TIM_CR1_CKD_MASK, TIM_CR1_CKD_POS, cfg->clock_div);

    tim->cr1 = cr1;
    tim->arr = cfg->period;
    tim->psc = (uint32_t)cfg->prescaler;

    if (TIM_BREAK_INSTANCE(tim)) {
        tim->rcr = (uint32_t)cfg->rep_counter;
    }

    tim->egr = TIM_EGR_UG_MASK;
}

void tim_oc_cfg_default(tim_oc_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->mode            = TIM_OC_TIMING;
    cfg->output_enable   = false;
    cfg->output_n_enable = false;
    cfg->pulse           = 0UL;
    cfg->polarity        = TIM_POL_HIGH;
    cfg->n_polarity      = TIM_POL_HIGH;
    cfg->idle_state      = false;
    cfg->n_idle_state    = false;
}

void tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint32_t ccer_bits = 0UL;
    uint32_t ccmr_shift;
    uint32_t ocm_val;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    MH_ASSERT(cfg != NULL);
    if (!tim_channel_supported(tim, ch, false) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_OC_MODE_VALID(cfg->mode));
    MH_ASSERT(TIM_POL_VALID(cfg->polarity));
    MH_ASSERT(TIM_POL_VALID(cfg->n_polarity));
    if (cfg->output_n_enable) {
        const bool supported = tim_channel_supported(tim, ch, true);
        MH_ASSERT(supported);
        if (!supported) {
            return;
        }
    }

    ccer_shift = (uint32_t)ch * TIM_CCER_CH_STRIDE;
    MH_REG_CLR(tim->ccer, (TIM_CCER_CH_MASK << ccer_shift));

    ccmr_shift = ((uint32_t)ch & 1U) * TIM_CCMR_CH_STRIDE;
    ocm_val    = MH_FIELD_PREP(TIM_CCMR_OCM_MASK, TIM_CCMR_OCM_POS, cfg->mode);
    if (ch <= TIM_CH_2) {
        MH_REG_MOD(tim->ccmr1, (TIM_CCMR_OC_CLEAR_MASK << ccmr_shift), (ocm_val << ccmr_shift));
    } else {
        MH_REG_MOD(tim->ccmr2, (TIM_CCMR_OC_CLEAR_MASK << ccmr_shift), (ocm_val << ccmr_shift));
    }

    if (cfg->output_enable) {
        ccer_bits |= TIM_CCER_CCE_MASK;
    }
    if (cfg->polarity == TIM_POL_LOW) {
        ccer_bits |= TIM_CCER_CCP_MASK;
    }
    if (tim_channel_supported(tim, ch, true)) {
        if (cfg->output_n_enable) {
            ccer_bits |= TIM_CCER_CCNE_MASK;
        }
        if (cfg->n_polarity == TIM_POL_LOW) {
            ccer_bits |= TIM_CCER_CCNP_MASK;
        }
    }
    MH_REG_SET(tim->ccer, ccer_bits << ccer_shift);

    if (TIM_BREAK_INSTANCE(tim)) {
        uint32_t ois_pos = TIM_CR2_OIS1_POS + ((uint32_t)ch * TIM_CR2_OIS_STRIDE);
        MH_REG_MOD(tim->cr2, MH_BIT(ois_pos), cfg->idle_state ? MH_BIT(ois_pos) : 0UL);
        if ((ch == TIM_CH_1) || ((tim == TIM1) && (ch <= TIM_CH_3))) {
            MH_REG_MOD(tim->cr2, MH_BIT(ois_pos + 1U),
                       cfg->n_idle_state ? MH_BIT(ois_pos + 1U) : 0UL);
        }
    }

    tim_ccr_set(tim, ch, cfg->pulse);
}

static void tim_oc_preload_config(tim_reg_t *tim, tim_channel_t ch, bool enable)
{
    uint32_t shift;
    uint32_t mask;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    if (!tim_channel_supported(tim, ch, false)) {
        return;
    }

    shift = (((uint32_t)ch & 1U) * TIM_CCMR_CH_STRIDE) + TIM_CCMR_OCPE_POS;
    mask  = MH_BIT(shift);

    if (ch <= TIM_CH_2) {
        MH_REG_MOD(tim->ccmr1, mask, enable ? mask : 0UL);
    } else {
        MH_REG_MOD(tim->ccmr2, mask, enable ? mask : 0UL);
    }
}

void tim_ic_cfg_default(tim_ic_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->polarity  = TIM_IC_POL_RISING;
    cfg->selection = TIM_IC_SEL_DIRECT;
    cfg->prescaler = TIM_IC_PSC_DIV1;
    cfg->filter    = 0U;
}

void tim_ic_init(tim_reg_t *tim, tim_channel_t ch, const tim_ic_cfg_t *cfg)
{
    uint32_t ccer_shift;
    uint32_t ccmr_shift;
    uint32_t ccmr_val;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    MH_ASSERT(cfg != NULL);
    if (!tim_channel_supported(tim, ch, false) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(TIM_IC_POL_VALID(cfg->polarity));
    MH_ASSERT(TIM_IC_SEL_VALID(cfg->selection));
    MH_ASSERT(TIM_IC_PSC_VALID(cfg->prescaler));
    MH_ASSERT(TIM_IC_FILTER_VALID(cfg->filter));

    ccer_shift = (uint32_t)ch * TIM_CCER_CH_STRIDE;
    MH_REG_CLR(tim->ccer, (TIM_CCER_CCE_MASK << ccer_shift));

    ccmr_shift = ((uint32_t)ch & 1U) * TIM_CCMR_CH_STRIDE;
    ccmr_val   = ((uint32_t)cfg->selection & TIM_CCMR_CCS_MASK) |
                 MH_FIELD_PREP(TIM_CCMR_ICPSC_MASK, TIM_CCMR_ICPSC_POS, cfg->prescaler) |
                 MH_FIELD_PREP(TIM_CCMR_ICF_MASK, TIM_CCMR_ICF_POS, cfg->filter);

    if (ch <= TIM_CH_2) {
        MH_REG_MOD(tim->ccmr1, (TIM_CCMR_IC_CLEAR_MASK << ccmr_shift), (ccmr_val << ccmr_shift));
    } else {
        MH_REG_MOD(tim->ccmr2, (TIM_CCMR_IC_CLEAR_MASK << ccmr_shift), (ccmr_val << ccmr_shift));
    }

    tim_ic_polarity_set(tim, ch, cfg->polarity);
    MH_REG_SET(tim->ccer, (TIM_CCER_CCE_MASK << ccer_shift));
}

void tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_pol_t pol)
{
    uint32_t shift;
    uint32_t bits = 0UL;

    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    MH_ASSERT(TIM_IC_POL_VALID(pol));
    if (!tim_channel_supported(tim, ch, false)) {
        return;
    }

    shift = (uint32_t)ch * TIM_CCER_CH_STRIDE;
    if (pol == TIM_IC_POL_FALLING) {
        bits = TIM_CCER_CCP_MASK;
    } else if (pol == TIM_IC_POL_BOTH) {
        bits = TIM_CCER_IC_POL_MASK;
    }

    MH_REG_MOD(tim->ccer, (TIM_CCER_IC_POL_MASK << shift), (bits << shift));
}

void tim_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_SET(tim->cr1, TIM_CR1_CEN_MASK);
}

void tim_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_CLR(tim->cr1, TIM_CR1_CEN_MASK);
}

void tim_pwm_output_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    if (!TIM_BREAK_INSTANCE(tim)) {
        return;
    }
    MH_REG_SET(tim->bdtr, TIM_BDTR_MOE_MASK);
}

void tim_pwm_output_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    if (!TIM_BREAK_INSTANCE(tim)) {
        return;
    }
    MH_REG_CLR(tim->bdtr, TIM_BDTR_MOE_MASK);
}

void tim_counter_set(tim_reg_t *tim, uint32_t value)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->cnt = value;
}

uint32_t tim_counter_get(const tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return tim->cnt;
}

void tim_ccr_set(tim_reg_t *tim, tim_channel_t ch, uint32_t value)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    if (!tim_channel_supported(tim, ch, false)) {
        return;
    }

    switch (ch) {
    case TIM_CH_1:
        tim->ccr1 = value;
        break;
    case TIM_CH_2:
        tim->ccr2 = value;
        break;
    case TIM_CH_3:
        tim->ccr3 = value;
        break;
    case TIM_CH_4:
        tim->ccr4 = value;
        break;
    default:
        break;
    }
}

uint32_t tim_ccr_get(const tim_reg_t *tim, tim_channel_t ch)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_channel_supported(tim, ch, false));
    if (!tim_channel_supported(tim, ch, false)) {
        return 0UL;
    }

    switch (ch) {
    case TIM_CH_1:
        return tim->ccr1;
    case TIM_CH_2:
        return tim->ccr2;
    case TIM_CH_3:
        return tim->ccr3;
    case TIM_CH_4:
        return tim->ccr4;
    default:
        return 0UL;
    }
}

void tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((it_mask & ~TIM_IT_ALL_MASK) == 0UL);
    MH_REG_SET(tim->dier, it_mask);
}

void tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((it_mask & ~TIM_IT_ALL_MASK) == 0UL);
    MH_REG_CLR(tim->dier, it_mask);
}

bool tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((flag & ~TIM_FLAG_ALL_MASK) == 0UL);
    return (tim->sr & flag) != 0UL;
}

void tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((flags & ~TIM_FLAG_ALL_MASK) == 0UL);
    tim->sr = ~flags;
}

bool tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_mask)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((it_mask & ~TIM_IT_ALL_MASK) == 0UL);
    return ((tim->sr & it_mask) != 0UL) && ((tim->dier & it_mask) != 0UL);
}

void tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_flags)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((it_flags & ~TIM_IT_ALL_MASK) == 0UL);
    tim->sr = ~it_flags;
}

void tim_arr_preload_enable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_SET(tim->cr1, TIM_CR1_ARPE_MASK);
}

void tim_arr_preload_disable(tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_CLR(tim->cr1, TIM_CR1_ARPE_MASK);
}

void tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch)
{
    tim_oc_preload_config(tim, ch, true);
}

void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t ch)
{
    tim_oc_preload_config(tim, ch, false);
}

void tim_autoreload_set(tim_reg_t *tim, uint32_t period)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->arr = period;
}

void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    tim->psc = prescaler;
    if (immediate) {
        tim->egr = TIM_EGR_UG_MASK;
    }
}

uint16_t tim_prescaler_get(const tim_reg_t *tim)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    return (uint16_t)tim->psc;
}

void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((events & ~(TIM_EVENT_UPDATE | TIM_EVENT_CC1 | TIM_EVENT_CC2 | TIM_EVENT_CC3 |
                          TIM_EVENT_CC4 | TIM_EVENT_COM | TIM_EVENT_TRIGGER | TIM_EVENT_BREAK)) == 0UL);
    tim->egr = events;
}

void tim_trigger_output_set(tim_reg_t *tim, tim_trgo_t source)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((uint32_t)source <= TIM_TRGO_OC4REF);
    MH_REG_MOD(tim->cr2, TIM_CR2_MMS_MASK, MH_FIELD_PREP(TIM_CR2_MMS_MASK, TIM_CR2_MMS_POS, source));
}

void tim_remap_set(tim_reg_t *tim, tim14_remap_t remap)
{
    MH_ASSERT(tim == TIM14);
    MH_ASSERT((uint32_t)remap <= TIM14_REMAP_MCO);
    if ((tim == TIM14) && ((uint32_t)remap <= TIM14_REMAP_MCO)) {
        MH_REG_MOD(tim->or, TIM14_OR_TI1_RMP_MASK, (uint32_t)remap);
    }
}

void tim_slave_config(tim_reg_t *tim, tim_slave_mode_t mode, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(((uint32_t)mode <= TIM_SMCR_SMS_MASK) &&
              ((uint32_t)trigger <= (TIM_SMCR_TS_MASK >> TIM_SMCR_TS_POS)));
    if (TIM_SYNC_INSTANCE(tim)) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK | TIM_SMCR_TS_MASK,
                   ((uint32_t)mode & TIM_SMCR_SMS_MASK) |
                   MH_FIELD_PREP(TIM_SMCR_TS_MASK, TIM_SMCR_TS_POS, trigger));
    }
}

void tim_master_slave_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_REG_MOD(tim->smcr, TIM_SMCR_MSM_MASK, enable ? TIM_SMCR_MSM_MASK : 0UL);
}

void tim_one_pulse_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim) && (tim != TIM14));
    MH_REG_MOD(tim->cr1, TIM_CR1_OPM_MASK, enable ? TIM_CR1_OPM_MASK : 0UL);
}

void tim_hall_sensor_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_REG_MOD(tim->cr2, TIM_CR2_TI1S_MASK, enable ? TIM_CR2_TI1S_MASK : 0UL);
}

void tim_etr_config(tim_reg_t *tim, tim_etr_psc_t prescaler, tim_polarity_t polarity,
                    uint8_t filter, bool external_clock_mode2)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((uint32_t)prescaler <= (TIM_SMCR_ETPS_MASK >> TIM_SMCR_ETPS_POS));
    MH_ASSERT(TIM_POL_VALID(polarity));
    MH_ASSERT(TIM_IC_FILTER_VALID(filter));
    if (TIM_SYNC_INSTANCE(tim)) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_ETPS_MASK | TIM_SMCR_ETF_MASK | TIM_SMCR_ETP_MASK | TIM_SMCR_ECE_MASK,
                   MH_FIELD_PREP(TIM_SMCR_ETPS_MASK, TIM_SMCR_ETPS_POS, prescaler) |
                   MH_FIELD_PREP(TIM_SMCR_ETF_MASK, TIM_SMCR_ETF_POS, filter) |
                   (polarity == TIM_POL_LOW ? TIM_SMCR_ETP_MASK : 0UL) |
                   (external_clock_mode2 ? TIM_SMCR_ECE_MASK : 0UL));
    }
}

void tim_pwm_input_config(tim_reg_t *tim, tim_channel_t channel, const tim_ic_cfg_t *input)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((channel == TIM_CH_1) || (channel == TIM_CH_2));
    MH_ASSERT(input != NULL);
    if (!TIM_SYNC_INSTANCE(tim) || ((channel != TIM_CH_1) && (channel != TIM_CH_2)) ||
        (input == NULL)) {
        return;
    }
    MH_ASSERT((input->polarity == TIM_IC_POL_RISING) || (input->polarity == TIM_IC_POL_FALLING));
    if ((input->polarity != TIM_IC_POL_RISING) && (input->polarity != TIM_IC_POL_FALLING)) {
        return;
    }

    tim_ic_cfg_t capture = *input;
    capture.selection = TIM_IC_SEL_DIRECT;
    tim_ic_init(tim, channel, &capture);
    capture.selection = TIM_IC_SEL_INDIRECT;
    capture.polarity = input->polarity == TIM_IC_POL_RISING ? TIM_IC_POL_FALLING : TIM_IC_POL_RISING;
    tim_ic_init(tim, channel == TIM_CH_1 ? TIM_CH_2 : TIM_CH_1, &capture);
}

void tim_encoder_config(tim_reg_t *tim, tim_slave_mode_t mode,
                        tim_ic_polarity_t channel1, tim_ic_polarity_t channel2)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((mode >= TIM_SLAVE_ENCODER_TI1) && (mode <= TIM_SLAVE_ENCODER_BOTH));
    MH_ASSERT((channel1 == TIM_IC_POL_RISING) || (channel1 == TIM_IC_POL_FALLING));
    MH_ASSERT((channel2 == TIM_IC_POL_RISING) || (channel2 == TIM_IC_POL_FALLING));
    if (!TIM_SYNC_INSTANCE(tim) || (mode < TIM_SLAVE_ENCODER_TI1) || (mode > TIM_SLAVE_ENCODER_BOTH) ||
        ((channel1 != TIM_IC_POL_RISING) && (channel1 != TIM_IC_POL_FALLING)) ||
        ((channel2 != TIM_IC_POL_RISING) && (channel2 != TIM_IC_POL_FALLING))) {
        return;
    }

    tim_ic_cfg_t input;
    tim_ic_cfg_default(&input);
    input.polarity = channel1;
    tim_ic_init(tim, TIM_CH_1, &input);
    input.polarity = channel2;
    tim_ic_init(tim, TIM_CH_2, &input);
    MH_REG_MOD(tim->smcr, TIM_SMCR_SMS_MASK | TIM_SMCR_ECE_MASK, (uint32_t)mode);
}

void tim_channel_enable_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                        bool enable)
{
    MH_ASSERT(tim_channel_supported(tim, channel, complementary));
    if (tim_channel_supported(tim, channel, complementary)) {
        const uint32_t mask = (complementary ? TIM_CCER_CCNE_MASK : TIM_CCER_CCE_MASK) <<
                              ((uint32_t)channel * TIM_CCER_CH_STRIDE);
        MH_REG_MOD(tim->ccer, mask, (enable) ? mask : 0UL);
    }
}

void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                        tim_polarity_t polarity)
{
    MH_ASSERT(tim_channel_supported(tim, channel, complementary));
    MH_ASSERT(TIM_POL_VALID(polarity));
    if (tim_channel_supported(tim, channel, complementary)) {
        const uint32_t mask = (complementary ? TIM_CCER_CCNP_MASK : TIM_CCER_CCP_MASK) <<
                              ((uint32_t)channel * TIM_CCER_CH_STRIDE);
        MH_REG_MOD(tim->ccer, mask, (polarity == TIM_POL_LOW) ? mask : 0UL);
    }
}

static void tim_ccmr_field_mod(tim_reg_t *tim, tim_channel_t channel, uint32_t mask, uint32_t value)
{
    uint32_t shift = ((uint32_t)channel & 1U) * TIM_CCMR_CH_STRIDE;

    if (channel <= TIM_CH_2) {
        MH_REG_MOD(tim->ccmr1, mask << shift, value << shift);
    } else {
        MH_REG_MOD(tim->ccmr2, mask << shift, value << shift);
    }
}

void tim_dma_request_set(tim_reg_t *tim, tim_dma_mask_t requests, bool enable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT((requests != 0UL) && ((requests & ~TIM_DMA_ALL_MASK) == 0UL));
    MH_REG_MOD(tim->dier, requests, enable ? requests : 0UL);
}

void tim_cc_dma_on_update_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    if (TIM_BREAK_INSTANCE(tim)) {
        MH_REG_MOD(tim->cr2, TIM_CR2_CCDS_MASK, enable ? TIM_CR2_CCDS_MASK : 0UL);
    }
}

void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(tim_dma_burst_supported(tim, base, count));
    if (tim_dma_burst_supported(tim, base, count)) {
        tim->dcr = MH_FIELD_PREP(TIM_DCR_DBA_MASK, TIM_DCR_DBA_POS, base) |
                   MH_FIELD_PREP(TIM_DCR_DBL_MASK, TIM_DCR_DBL_POS, (uint32_t)(count - 1U));
    }
}

void tim_break_cfg_default(tim_break_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->dead_time        = 0U;
    cfg->lock             = TIM_BREAK_LOCK_OFF;
    cfg->off_state_idle   = false;
    cfg->off_state_run    = false;
    cfg->break_enable     = false;
    cfg->break_polarity   = TIM_POL_LOW;
    cfg->automatic_output = false;
}

mh_status_t tim_break_config(tim_reg_t *tim, const tim_break_cfg_t *cfg)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    MH_ASSERT(cfg != NULL);
    if (!TIM_BREAK_INSTANCE(tim) || (cfg == NULL) || !TIM_BREAK_LOCK_VALID(cfg->lock) ||
        !TIM_POL_VALID(cfg->break_polarity)) {
        return MH_ERR_PARAM;
    }
    if ((tim->bdtr & (TIM_BDTR_MOE_MASK | TIM_BDTR_LOCK_MASK)) != 0UL) {
        return MH_ERR_BUSY;
    }

    tim->bdtr = ((uint32_t)cfg->dead_time & TIM_BDTR_DTG_MASK) |
                MH_FIELD_PREP(TIM_BDTR_LOCK_MASK, TIM_BDTR_LOCK_POS, cfg->lock) |
                (cfg->off_state_idle ? TIM_BDTR_OSSI_MASK : 0UL) |
                (cfg->off_state_run ? TIM_BDTR_OSSR_MASK : 0UL) |
                (cfg->break_enable ? TIM_BDTR_BKE_MASK : 0UL) |
                ((cfg->break_polarity == TIM_POL_HIGH) ? TIM_BDTR_BKP_MASK : 0UL) |
                (cfg->automatic_output ? TIM_BDTR_AOE_MASK : 0UL);
    return MH_OK;
}

void tim_internal_clock_select(tim_reg_t *tim)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    if (TIM_SYNC_INSTANCE(tim)) {
        MH_REG_CLR(tim->smcr, TIM_SMCR_SMS_MASK | TIM_SMCR_ECE_MASK);
    }
}

void tim_cc_control_preload_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    if (TIM_BREAK_INSTANCE(tim)) {
        MH_REG_MOD(tim->cr2, TIM_CR2_CCPC_MASK, enable ? TIM_CR2_CCPC_MASK : 0UL);
    }
}

void tim_commutation_on_trigger_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_BREAK_INSTANCE(tim));
    if (TIM_BREAK_INSTANCE(tim)) {
        MH_REG_MOD(tim->cr2, TIM_CR2_CCUS_MASK, enable ? TIM_CR2_CCUS_MASK : 0UL);
    }
}

void tim_oc_clear_source_set(tim_reg_t *tim, bool enable)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    if (TIM_SYNC_INSTANCE(tim)) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_OCCS_MASK, enable ? TIM_SMCR_OCCS_MASK : 0UL);
    }
}

void tim_oc_fast_set(tim_reg_t *tim, tim_channel_t channel, bool enable)
{
    MH_ASSERT(tim_channel_supported(tim, channel, false));
    if (tim_channel_supported(tim, channel, false)) {
        tim_ccmr_field_mod(tim, channel, TIM_CCMR_OCFE_MASK, enable ? TIM_CCMR_OCFE_MASK : 0UL);
    }
}

void tim_oc_clear_set(tim_reg_t *tim, tim_channel_t channel, bool enable)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(tim_channel_supported(tim, channel, false));
    if (TIM_SYNC_INSTANCE(tim) && tim_channel_supported(tim, channel, false)) {
        tim_ccmr_field_mod(tim, channel, TIM_CCMR_OCCE_MASK, enable ? TIM_CCMR_OCCE_MASK : 0UL);
    }
}

void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t channel, tim_oc_mode_t mode)
{
    MH_ASSERT(tim_channel_supported(tim, channel, false));
    MH_ASSERT(TIM_OC_MODE_VALID(mode));
    if (tim_channel_supported(tim, channel, false)) {
        tim_ccmr_field_mod(tim, channel, TIM_CCMR_OCM_MASK,
                           MH_FIELD_PREP(TIM_CCMR_OCM_MASK, TIM_CCMR_OCM_POS, mode));
    }
}

void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t channel, tim_ic_psc_t prescaler)
{
    MH_ASSERT(tim_channel_supported(tim, channel, false));
    MH_ASSERT(TIM_IC_PSC_VALID(prescaler));
    if (tim_channel_supported(tim, channel, false)) {
        tim_ccmr_field_mod(tim, channel, TIM_CCMR_ICPSC_MASK,
                           MH_FIELD_PREP(TIM_CCMR_ICPSC_MASK, TIM_CCMR_ICPSC_POS, prescaler));
    }
}

void tim_trigger_input_set(tim_reg_t *tim, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT((uint32_t)trigger <= (TIM_SMCR_TS_MASK >> TIM_SMCR_TS_POS));
    if (TIM_SYNC_INSTANCE(tim)) {
        MH_REG_MOD(tim->smcr, TIM_SMCR_TS_MASK,
                   MH_FIELD_PREP(TIM_SMCR_TS_MASK, TIM_SMCR_TS_POS, trigger));
    }
}

void tim_external_input_clock_config(tim_reg_t *tim, tim_trigger_t source,
                                     tim_channel_t channel, const tim_ic_cfg_t *input)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(input != NULL);
    if ((input == NULL) || !TIM_SYNC_INSTANCE(tim) ||
        ((source != TIM_TRIGGER_TI1_EDGE) && (source != TIM_TRIGGER_TI1) &&
         (source != TIM_TRIGGER_TI2)) ||
        (channel != ((source == TIM_TRIGGER_TI2) ? TIM_CH_2 : TIM_CH_1)) ||
        (input->selection != TIM_IC_SEL_DIRECT)) {
        return;
    }

    tim_ic_init(tim, channel, input);
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, source);
}

void tim_count_mode_set(tim_reg_t *tim, tim_count_mode_t mode)
{
    uint32_t cr1;

    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(TIM_COUNT_MODE_VALID(mode));

    cr1 = tim->cr1 & ~(TIM_CR1_DIR_MASK | TIM_CR1_CMS_MASK);
    if (mode == TIM_COUNT_DOWN) {
        cr1 |= TIM_CR1_DIR_MASK;
    } else if (mode == TIM_COUNT_CENTER_DOWN) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 1UL);
    } else if (mode == TIM_COUNT_CENTER_UP) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 2UL);
    } else if (mode == TIM_COUNT_CENTER_UPDOWN) {
        cr1 |= MH_FIELD_PREP(TIM_CR1_CMS_MASK, TIM_CR1_CMS_POS, 3UL);
    }
    tim->cr1 = cr1;
}

void tim_update_disable_set(tim_reg_t *tim, bool disable)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_REG_MOD(tim->cr1, TIM_CR1_UDIS_MASK, disable ? TIM_CR1_UDIS_MASK : 0UL);
}

void tim_update_request_set(tim_reg_t *tim, tim_update_src_t source)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_UPDATE_SRC_VALID(source));
    MH_REG_MOD(tim->cr1, TIM_CR1_URS_MASK,
               (source == TIM_UPDATE_SRC_REGULAR) ? TIM_CR1_URS_MASK : 0UL);
}

void tim_clock_division_set(tim_reg_t *tim, tim_ckd_t ckd)
{
    MH_ASSERT(TIM_INSTANCE_VALID(tim));
    MH_ASSERT(TIM_CKD_VALID(ckd));
    MH_REG_MOD(tim->cr1, TIM_CR1_CKD_MASK,
               MH_FIELD_PREP(TIM_CR1_CKD_MASK, TIM_CR1_CKD_POS, ckd));
}

void tim_etr_clock_mode1_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    tim_etr_config(tim, prescaler, polarity, filter, false);
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, TIM_TRIGGER_ETR);
}

void tim_etr_clock_mode2_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    tim_etr_config(tim, prescaler, polarity, filter, true);
}

void tim_itrx_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger)
{
    MH_ASSERT(TIM_SYNC_INSTANCE(tim));
    MH_ASSERT(TIM_INTERNAL_TRIGGER_VALID(trigger));
    tim_slave_config(tim, TIM_SLAVE_EXTERNAL_CLOCK, trigger);
}
