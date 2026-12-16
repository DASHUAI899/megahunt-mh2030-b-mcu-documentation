/**
 * @file    mh2030b_tim.h
 * @brief   TIM peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_TIM_H
#define MH2030B_TIM_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define TIM_INSTANCE_VALID(x) \
    (((x) == TIM1) || ((x) == TIM3) || ((x) == TIM14) || ((x) == TIM16) || ((x) == TIM17))
#define TIM_IC_FILTER_VALID(x) ((x) <= 0x0FU)

/* TIM interrupt enable bitmasks (DIER bits) */
#define TIM_IT_UPDATE    MH_BIT(0U)
#define TIM_IT_CC1       MH_BIT(1U)
#define TIM_IT_CC2       MH_BIT(2U)
#define TIM_IT_CC3       MH_BIT(3U)
#define TIM_IT_CC4       MH_BIT(4U)
#define TIM_IT_COM       MH_BIT(5U)
#define TIM_IT_TRIGGER   MH_BIT(6U)
#define TIM_IT_BREAK     MH_BIT(7U)

/** @brief Bitwise OR of TIM_IT_* constants. */
typedef uint32_t tim_it_mask_t;

#define TIM_IT_ALL_MASK \
    (TIM_IT_UPDATE | TIM_IT_CC1 | TIM_IT_CC2 | TIM_IT_CC3 | TIM_IT_CC4 | TIM_IT_COM | \
     TIM_IT_TRIGGER | TIM_IT_BREAK)

/* TIM status flag bitmasks (SR bits) */
#define TIM_FLAG_UPDATE  MH_BIT(0U)
#define TIM_FLAG_CC1     MH_BIT(1U)
#define TIM_FLAG_CC2     MH_BIT(2U)
#define TIM_FLAG_CC3     MH_BIT(3U)
#define TIM_FLAG_CC4     MH_BIT(4U)
#define TIM_FLAG_COM     MH_BIT(5U)
#define TIM_FLAG_TRIGGER MH_BIT(6U)
#define TIM_FLAG_BREAK   MH_BIT(7U)
#define TIM_FLAG_CC1OF   MH_BIT(9U)
#define TIM_FLAG_CC2OF   MH_BIT(10U)
#define TIM_FLAG_CC3OF   MH_BIT(11U)
#define TIM_FLAG_CC4OF   MH_BIT(12U)

/** @brief Bitwise OR of TIM_FLAG_* constants. */
typedef uint32_t tim_flag_mask_t;

#define TIM_FLAG_ALL_MASK \
    (TIM_FLAG_UPDATE | TIM_FLAG_CC1 | TIM_FLAG_CC2 | TIM_FLAG_CC3 | TIM_FLAG_CC4 | \
     TIM_FLAG_COM | TIM_FLAG_TRIGGER | TIM_FLAG_BREAK | TIM_FLAG_CC1OF | TIM_FLAG_CC2OF | \
     TIM_FLAG_CC3OF | TIM_FLAG_CC4OF)

/* TIM DMA request bitmasks */
#define TIM_DMA_UPDATE   MH_BIT(8U)
#define TIM_DMA_CC1      MH_BIT(9U)
#define TIM_DMA_CC2      MH_BIT(10U)
#define TIM_DMA_CC3      MH_BIT(11U)
#define TIM_DMA_CC4      MH_BIT(12U)
#define TIM_DMA_COM      MH_BIT(13U)
#define TIM_DMA_TRIGGER  MH_BIT(14U)

/** @brief Bitwise OR of TIM_DMA_* constants. */
typedef uint32_t tim_dma_mask_t;

#define TIM_DMA_ALL_MASK \
    (TIM_DMA_UPDATE | TIM_DMA_CC1 | TIM_DMA_CC2 | TIM_DMA_CC3 | TIM_DMA_CC4 | \
     TIM_DMA_COM | TIM_DMA_TRIGGER)

/**
 * @brief TIM channel identifier.
 */
typedef enum {
    TIM_CH_1 = 0U,
    TIM_CH_2 = 1U,
    TIM_CH_3 = 2U,
    TIM_CH_4 = 3U
} tim_channel_t;

#define TIM_CH_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_CH_4)

/**
 * @brief TIM counter direction and alignment mode.
 */
typedef enum {
    TIM_COUNT_UP            = 0U,
    TIM_COUNT_DOWN          = 1U,
    TIM_COUNT_CENTER_DOWN   = 2U,
    TIM_COUNT_CENTER_UP     = 3U,
    TIM_COUNT_CENTER_UPDOWN = 4U
} tim_count_mode_t;

#define TIM_COUNT_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_COUNT_CENTER_UPDOWN)

/**
 * @brief TIM clock division for dead-time and digital filters.
 */
typedef enum {
    TIM_CKD_DIV1 = 0U,
    TIM_CKD_DIV2 = 1U,
    TIM_CKD_DIV4 = 2U
} tim_ckd_t;

#define TIM_CKD_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_CKD_DIV4)

/**
 * @brief TIM output compare mode.
 */
typedef enum {
    TIM_OC_TIMING         = 0U,
    TIM_OC_ACTIVE         = 1U,
    TIM_OC_INACTIVE       = 2U,
    TIM_OC_TOGGLE         = 3U,
    TIM_OC_FORCE_INACTIVE = 4U,
    TIM_OC_FORCE_ACTIVE   = 5U,
    TIM_OC_PWM1           = 6U,
    TIM_OC_PWM2           = 7U
} tim_oc_mode_t;

#define TIM_OC_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_OC_PWM2)

/**
 * @brief TIM output polarity.
 */
typedef enum {
    TIM_POL_HIGH = 0U,
    TIM_POL_LOW  = 1U
} tim_pol_t;

#define TIM_POL_VALID(x) (((x) == TIM_POL_HIGH) || ((x) == TIM_POL_LOW))

/**
 * @brief TIM input capture polarity.
 */
typedef enum {
    TIM_IC_POL_RISING  = 0U,
    TIM_IC_POL_FALLING = 1U,
    TIM_IC_POL_BOTH    = 2U
} tim_ic_pol_t;

#define TIM_IC_POL_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_IC_POL_BOTH)

/**
 * @brief TIM input capture selection.
 */
typedef enum {
    TIM_IC_SEL_DIRECT   = 1U,
    TIM_IC_SEL_INDIRECT = 2U,
    TIM_IC_SEL_TRC      = 3U
} tim_ic_sel_t;

#define TIM_IC_SEL_VALID(x) \
    (((x) == TIM_IC_SEL_DIRECT) || ((x) == TIM_IC_SEL_INDIRECT) || ((x) == TIM_IC_SEL_TRC))

/**
 * @brief TIM input capture prescaler.
 */
typedef enum {
    TIM_IC_PSC_DIV1 = 0U,
    TIM_IC_PSC_DIV2 = 1U,
    TIM_IC_PSC_DIV4 = 2U,
    TIM_IC_PSC_DIV8 = 3U
} tim_ic_psc_t;

#define TIM_IC_PSC_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_IC_PSC_DIV8)

/**
 * @brief TIM time-base configuration structure.
 */
typedef struct {
    uint16_t       prescaler;   /*!< Counter clock prescaler (PSC) */
    tim_count_mode_t mode;        /*!< Counter direction / center-aligned mode */
    uint32_t       period;      /*!< Auto-reload period value (ARR) */
    tim_ckd_t      clock_div;   /*!< Dead-time / filter clock division */
    uint8_t        rep_counter; /*!< Repetition counter (TIM1/TIM16/TIM17) */
} tim_base_cfg_t;

/**
 * @brief TIM output compare / PWM configuration structure.
 */
typedef struct {
    tim_oc_mode_t mode;            /*!< Output compare / PWM mode */
    bool          output_enable;   /*!< Enable main channel output */
    bool          output_n_enable; /*!< Enable complementary output (TIM1: CH1..CH3; TIM16/TIM17: CH1) */
    uint32_t      pulse;           /*!< Initial compare value (CCR) */
    tim_pol_t     polarity;        /*!< Main output polarity */
    tim_pol_t     n_polarity;      /*!< Complementary output polarity */
    bool          idle_state;      /*!< Main output idle state (MOE = 0) */
    bool          n_idle_state;    /*!< Complementary output idle state */
} tim_oc_cfg_t;

/**
 * @brief TIM input capture configuration structure.
 */
typedef struct {
    tim_ic_pol_t polarity;  /*!< Active capture edge */
    tim_ic_sel_t selection; /*!< Input channel mapping */
    tim_ic_psc_t prescaler; /*!< Capture event prescaler */
    uint8_t      filter;    /*!< Digital input filter (0..15) */
} tim_ic_cfg_t;

/**
 * @brief Reset a timer peripheral via RCC.
 * @param tim  Timer instance (TIM1, TIM3, TIM14, TIM16, or TIM17).
 */
void tim_deinit(tim_reg_t *tim);

/**
 * @brief Fill a tim_base_cfg_t structure with default values.
 * @param cfg  Pointer to time-base configuration structure.
 */
void tim_base_cfg_default(tim_base_cfg_t *cfg);

/**
 * @brief Initialize the timer time-base unit and generate an update event.
 * @param tim  Timer instance.
 * @param cfg  Pointer to time-base configuration structure.
 */
void tim_base_init(tim_reg_t *tim, const tim_base_cfg_t *cfg);

/**
 * @brief Fill a tim_oc_cfg_t structure with default values.
 * @param cfg  Pointer to output compare configuration structure.
 */
void tim_oc_cfg_default(tim_oc_cfg_t *cfg);

/**
 * @brief Configure an output compare / PWM channel.
 * @param tim  Timer instance.
 * @param ch   Channel identifier (TIM_CH_1..TIM_CH_4).
 * @param cfg  Pointer to output compare configuration structure.
 */
void tim_oc_init(tim_reg_t *tim, tim_channel_t ch, const tim_oc_cfg_t *cfg);

/**
 * @brief Fill a tim_ic_cfg_t structure with default values.
 * @param cfg  Pointer to input capture configuration structure.
 */
void tim_ic_cfg_default(tim_ic_cfg_t *cfg);

/**
 * @brief Configure an input capture channel and enable capture.
 * @param tim  Timer instance.
 * @param ch   Channel identifier (TIM_CH_1..TIM_CH_4).
 * @param cfg  Pointer to input capture configuration structure.
 */
void tim_ic_init(tim_reg_t *tim, tim_channel_t ch, const tim_ic_cfg_t *cfg);

/**
 * @brief Update the active edge polarity for an input capture channel.
 * @param tim  Timer instance.
 * @param ch   Channel identifier (TIM_CH_1..TIM_CH_4).
 * @param pol  Rising, falling, or both edges.
 */
void tim_ic_polarity_set(tim_reg_t *tim, tim_channel_t ch, tim_ic_pol_t pol);

/**
 * @brief Start the timer counter (CEN = 1).
 * @param tim  Timer instance.
 */
void tim_enable(tim_reg_t *tim);

/**
 * @brief Stop the timer counter (CEN = 0).
 * @param tim  Timer instance.
 */
void tim_disable(tim_reg_t *tim);

/**
 * @brief Enable main output (MOE = 1) on advanced timers.
 * @param tim  Timer instance (TIM1, TIM16, or TIM17).
 */
void tim_pwm_output_enable(tim_reg_t *tim);

/**
 * @brief Disable main output (MOE = 0) on advanced timers.
 * @param tim  Timer instance (TIM1, TIM16, or TIM17).
 */
void tim_pwm_output_disable(tim_reg_t *tim);

/**
 * @brief Set the timer counter register (CNT).
 * @param tim    Timer instance.
 * @param value  New counter value.
 */
void tim_counter_set(tim_reg_t *tim, uint32_t value);

/**
 * @brief Read the current timer counter value (CNT).
 * @param tim  Timer instance.
 * @retval Current counter value.
 */
uint32_t tim_counter_get(const tim_reg_t *tim);

/**
 * @brief Update the capture/compare register (CCR) for a channel.
 * @param tim    Timer instance.
 * @param ch     Channel identifier (TIM_CH_1..TIM_CH_4).
 * @param value  New compare value.
 */
void tim_ccr_set(tim_reg_t *tim, tim_channel_t ch, uint32_t value);

/**
 * @brief Read the captured timer value (CCR) for a channel.
 * @param tim  Timer instance.
 * @param ch   Channel identifier (TIM_CH_1..TIM_CH_4).
 * @retval Captured counter value, or 0 if the channel is not supported by the instance.
 */
uint32_t tim_ccr_get(const tim_reg_t *tim, tim_channel_t ch);

/**
 * @brief Enable timer interrupt sources.
 * @param tim      Timer instance.
 * @param it_mask  Bitmask of TIM_IT_* sources to enable.
 */
void tim_it_enable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief Disable timer interrupt sources.
 * @param tim      Timer instance.
 * @param it_mask  Bitmask of TIM_IT_* sources to disable.
 */
void tim_it_disable(tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief Check whether a timer status flag in SR is set.
 * @param tim   Timer instance.
 * @param flag  TIM_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool tim_flag_get(const tim_reg_t *tim, tim_flag_mask_t flag);

/**
 * @brief Clear one or more timer status flags in SR.
 * @param tim    Timer instance.
 * @param flags  Bitmask of TIM_FLAG_* flags to clear.
 */
void tim_flag_clear(tim_reg_t *tim, tim_flag_mask_t flags);

/**
 * @brief Check whether a timer interrupt is both enabled and pending.
 * @param tim      Timer instance.
 * @param it_mask  TIM_IT_* interrupt to test.
 * @retval true   Interrupt is enabled and pending.
 * @retval false  Interrupt is not active.
 */
bool tim_it_flag_get(const tim_reg_t *tim, tim_it_mask_t it_mask);

/**
 * @brief Clear pending status flags for timer interrupt sources.
 * @param tim       Timer instance.
 * @param it_flags  Bitmask of TIM_IT_* flags to clear.
 */
void tim_it_flag_clear(tim_reg_t *tim, tim_it_mask_t it_flags);

/** @brief Enable arr preload. */
void tim_arr_preload_enable(tim_reg_t *tim);

/** @brief Disable arr preload. */
void tim_arr_preload_disable(tim_reg_t *tim);

/** @brief Enable oc preload. */
void tim_oc_preload_enable(tim_reg_t *tim, tim_channel_t ch);

/** @brief Disable oc preload. */
void tim_oc_preload_disable(tim_reg_t *tim, tim_channel_t ch);

typedef enum {
    TIM14_REMAP_GPIO   = 0x0000U,
    TIM14_REMAP_RTCCLK = 0x0001U,
    TIM14_REMAP_HSE32  = 0x0002U,
    TIM14_REMAP_MCO    = 0x0003U
} tim14_remap_t;

typedef enum {
    TIM_TRGO_RESET = 0U, TIM_TRGO_ENABLE, TIM_TRGO_UPDATE, TIM_TRGO_COMPARE_PULSE,
    TIM_TRGO_OC1REF, TIM_TRGO_OC2REF, TIM_TRGO_OC3REF, TIM_TRGO_OC4REF
} tim_trgo_t;

#define TIM_EVENT_UPDATE  TIM_EGR_UG_MASK
#define TIM_EVENT_CC1     MH_BIT(1U)
#define TIM_EVENT_CC2     MH_BIT(2U)
#define TIM_EVENT_CC3     MH_BIT(3U)
#define TIM_EVENT_CC4     MH_BIT(4U)
#define TIM_EVENT_COM     MH_BIT(5U)
#define TIM_EVENT_TRIGGER MH_BIT(6U)
#define TIM_EVENT_BREAK   MH_BIT(7U)
typedef uint32_t tim_event_mask_t;

/** @brief Set the counter auto-reload value. */
void tim_autoreload_set(tim_reg_t *tim, uint32_t period);

/** @brief Set the counter prescaler and optionally generate an update immediately. */
void tim_prescaler_set(tim_reg_t *tim, uint16_t prescaler, bool immediate);

/** @brief Read the programmed counter prescaler. */
uint16_t tim_prescaler_get(const tim_reg_t *tim);

/** @brief Generate selected software events on a timer that supports those events. */
void tim_event_generate(tim_reg_t *tim, tim_event_mask_t events);

/** @brief Select the TIM1 or TIM3 trigger output source. */
void tim_trigger_output_set(tim_reg_t *tim, tim_trgo_t source);

/** @brief Select the TIM14 channel 1 input source. */
void tim_remap_set(tim_reg_t *tim, tim14_remap_t remap);

typedef enum {
    TIM_TRIGGER_ITR0 = 0U, TIM_TRIGGER_ITR1, TIM_TRIGGER_ITR2, TIM_TRIGGER_ITR3,
    TIM_TRIGGER_TI1_EDGE, TIM_TRIGGER_TI1, TIM_TRIGGER_TI2, TIM_TRIGGER_ETR
} tim_trigger_t;

typedef enum {
    TIM_SLAVE_DISABLED = 0U, TIM_SLAVE_ENCODER_TI1, TIM_SLAVE_ENCODER_TI2, TIM_SLAVE_ENCODER_BOTH,
    TIM_SLAVE_RESET, TIM_SLAVE_GATED, TIM_SLAVE_TRIGGER, TIM_SLAVE_EXTERNAL_CLOCK
} tim_slave_mode_t;

typedef enum {
    TIM_ETR_PSC_DIV1 = 0U, TIM_ETR_PSC_DIV2, TIM_ETR_PSC_DIV4, TIM_ETR_PSC_DIV8
} tim_etr_psc_t;

typedef tim_pol_t tim_polarity_t;
typedef tim_ic_pol_t tim_ic_polarity_t;

/** @brief Select the slave mode and trigger input on TIM1 or TIM3. */
void tim_slave_config(tim_reg_t *tim, tim_slave_mode_t mode, tim_trigger_t trigger);

/** @brief Configure master/slave trigger synchronization on TIM1 or TIM3. */
void tim_master_slave_set(tim_reg_t *tim, bool enable);

/** @brief Configure one-pulse mode on supported timers (all except TIM14). */
void tim_one_pulse_set(tim_reg_t *tim, bool enable);

/** @brief Connect the XOR of inputs 1, 2 and 3 to TI1 on TIM1 or TIM3. */
void tim_hall_sensor_set(tim_reg_t *tim, bool enable);

/** @brief Configure the external trigger filter, polarity, prescaler and clock mode 2. */
void tim_etr_config(tim_reg_t *tim, tim_etr_psc_t prescaler, tim_polarity_t polarity,
                    uint8_t filter, bool external_clock_mode2);

/** @brief Configure paired direct and indirect inputs for PWM capture using channel 1 or 2. */
void tim_pwm_input_config(tim_reg_t *tim, tim_channel_t channel, const tim_ic_cfg_t *input);

/** @brief Configure TIM1 or TIM3 for quadrature encoder inputs on channels 1 and 2. */
void tim_encoder_config(tim_reg_t *tim, tim_slave_mode_t mode,
                        tim_ic_polarity_t channel1, tim_ic_polarity_t channel2);

/** @brief Enable or disable the selected output channel. */
void tim_channel_enable_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                        bool enable);

/** @brief Set the polarity of the selected output channel. */
void tim_oc_polarity_set(tim_reg_t *tim, tim_channel_t channel, bool complementary,
                        tim_polarity_t polarity);

typedef enum {
    TIM_DMA_BASE_CR1 = 0U, TIM_DMA_BASE_CR2, TIM_DMA_BASE_SMCR, TIM_DMA_BASE_DIER,
    TIM_DMA_BASE_SR, TIM_DMA_BASE_EGR, TIM_DMA_BASE_CCMR1, TIM_DMA_BASE_CCMR2,
    TIM_DMA_BASE_CCER, TIM_DMA_BASE_CNT, TIM_DMA_BASE_PSC, TIM_DMA_BASE_ARR,
    TIM_DMA_BASE_RCR, TIM_DMA_BASE_CCR1, TIM_DMA_BASE_CCR2, TIM_DMA_BASE_CCR3,
    TIM_DMA_BASE_CCR4, TIM_DMA_BASE_BDTR
} tim_dma_base_t;

typedef enum {
    TIM_BREAK_LOCK_OFF = 0U, TIM_BREAK_LOCK_1, TIM_BREAK_LOCK_2, TIM_BREAK_LOCK_3
} tim_break_lock_t;

typedef struct {
    uint8_t          dead_time;        /*!< Encoded DTG value */
    tim_break_lock_t lock;             /*!< Register write-protection lock level */
    bool             off_state_idle;   /*!< Off-state selection for Idle mode */
    bool             off_state_run;    /*!< Off-state selection for Run mode */
    bool             break_enable;     /*!< Enable break input */
    tim_polarity_t   break_polarity;   /*!< Break input active polarity */
    bool             automatic_output; /*!< Automatic output enable */
} tim_break_cfg_t;

typedef enum {
    TIM_UPDATE_SRC_GLOBAL  = 0U, /*!< Counter overflow/underflow, UG bit, or slave controller */
    TIM_UPDATE_SRC_REGULAR = 1U  /*!< Counter overflow/underflow only */
} tim_update_src_t;

#define TIM_BREAK_INSTANCE(x) (((x) == TIM1) || ((x) == TIM16) || ((x) == TIM17))
#define TIM_SYNC_INSTANCE(x)  (((x) == TIM1) || ((x) == TIM3))
#define TIM_BREAK_LOCK_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_BREAK_LOCK_3)
#define TIM_DMA_BURST_VALID(base, count) \
    (((uint32_t)(base) <= (uint32_t)TIM_DMA_BASE_BDTR) && ((count) >= 1U) && \
     ((count) <= ((uint32_t)TIM_DMA_BASE_BDTR + 1U - (uint32_t)(base))))
#define TIM_UPDATE_SRC_VALID(x) \
    (((x) == TIM_UPDATE_SRC_GLOBAL) || ((x) == TIM_UPDATE_SRC_REGULAR))
#define TIM_INTERNAL_TRIGGER_VALID(x) ((uint32_t)(x) <= (uint32_t)TIM_TRIGGER_ITR3)

/** @brief Enable or disable the selected timer-side DMA requests. */
void tim_dma_request_set(tim_reg_t *tim, tim_dma_mask_t requests, bool enable);

/** @brief Select update events instead of capture/compare events for CC DMA requests. */
void tim_cc_dma_on_update_set(tim_reg_t *tim, bool enable);

/** @brief Select the first DMA burst register and number of transfers. */
void tim_dma_burst_config(tim_reg_t *tim, tim_dma_base_t base, uint8_t count);

/** @brief Load default break and dead-time configuration values. */
void tim_break_cfg_default(tim_break_cfg_t *cfg);

/** @brief Configure dead time and break behavior while main outputs are disabled. */
mh_status_t tim_break_config(tim_reg_t *tim, const tim_break_cfg_t *cfg);

/** @brief Use the internal timer clock and disable external clock mode 2. */
void tim_internal_clock_select(tim_reg_t *tim);

/** @brief Enable or disable buffered capture/compare control for complementary outputs. */
void tim_cc_control_preload_set(tim_reg_t *tim, bool enable);

/** @brief Allow a trigger input to generate a commutation event. */
void tim_commutation_on_trigger_set(tim_reg_t *tim, bool enable);

/** @brief Select the filtered ETR signal instead of the internal OC reference-clear input. */
void tim_oc_clear_source_set(tim_reg_t *tim, bool enable);

/** @brief Enable or disable fast output compare. */
void tim_oc_fast_set(tim_reg_t *tim, tim_channel_t channel, bool enable);

/** @brief Enable or disable the OC reference-clear input for a channel. */
void tim_oc_clear_set(tim_reg_t *tim, tim_channel_t channel, bool enable);

/** @brief Set or force the output-compare mode without changing compare data. */
void tim_oc_mode_set(tim_reg_t *tim, tim_channel_t channel, tim_oc_mode_t mode);

/** @brief Set the input capture prescale on an implemented channel. */
void tim_ic_prescaler_set(tim_reg_t *tim, tim_channel_t channel, tim_ic_psc_t prescaler);

/** @brief Select the trigger input without changing the slave mode. */
void tim_trigger_input_set(tim_reg_t *tim, tim_trigger_t trigger);

/** @brief Configure external clock mode 1 from TI1, the TI1 edge detector, or TI2. */
void tim_external_input_clock_config(tim_reg_t *tim, tim_trigger_t source,
                                     tim_channel_t channel, const tim_ic_cfg_t *input);

/** @brief Change the timer counting direction / center-aligned mode at runtime. */
void tim_count_mode_set(tim_reg_t *tim, tim_count_mode_t mode);

/** @brief Disable or re-enable timer update event generation (CR1.UDIS). */
void tim_update_disable_set(tim_reg_t *tim, bool disable);

/** @brief Select the timer update interrupt / DMA request source (CR1.URS). */
void tim_update_request_set(tim_reg_t *tim, tim_update_src_t source);

/** @brief Configure the timer dead-time and digital filter clock division (CR1.CKD). */
void tim_clock_division_set(tim_reg_t *tim, tim_ckd_t ckd);

/** @brief Configure External Clock Mode 1 using the ETR pin. */
void tim_etr_clock_mode1_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter);

/** @brief Configure External Clock Mode 2 using the ETR pin. */
void tim_etr_clock_mode2_config(tim_reg_t *tim, tim_etr_psc_t prescaler,
                                tim_polarity_t polarity, uint8_t filter);

/** @brief Configure an internal trigger (ITR0..ITR3) as external clock source. */
void tim_itrx_external_clock_config(tim_reg_t *tim, tim_trigger_t trigger);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_TIM_H */
