/**
 * @file    mh2030b_adc.h
 * @brief   ADC peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_ADC_H
#define MH2030B_ADC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define ADC_INSTANCE_VALID(x) ((x) == ADC1)

/* ADC channel bitmasks */
#define ADC_CH_0            MH_BIT(0U)
#define ADC_CH_1            MH_BIT(1U)
#define ADC_CH_2            MH_BIT(2U)
#define ADC_CH_3            MH_BIT(3U)
#define ADC_CH_4            MH_BIT(4U)
#define ADC_CH_5            MH_BIT(5U)
#define ADC_CH_6            MH_BIT(6U)
#define ADC_CH_7            MH_BIT(7U)
#define ADC_CH_8            MH_BIT(8U)
#define ADC_CH_9            MH_BIT(9U)
#define ADC_CH_10           MH_BIT(10U)
#define ADC_CH_11           MH_BIT(11U)
#define ADC_CH_12           MH_BIT(12U)
#define ADC_CH_13           MH_BIT(13U)
#define ADC_CH_14           MH_BIT(14U)
#define ADC_CH_15           MH_BIT(15U)
#define ADC_CH_TEMPSENSOR   MH_BIT(16U)
#define ADC_CH_VREFINT      MH_BIT(17U)
#define ADC_CH_VBAT         MH_BIT(18U)

/** @brief Bitwise OR of ADC_CH_* constants. */
typedef uint32_t adc_ch_mask_t;

#define ADC_CH_ALL_MASK     (0x0007FFFFUL)

/* ADC status flags (ISR bits) */
#define ADC_FLAG_ADRDY      ADC_ISR_ADRDY_MASK
#define ADC_FLAG_EOSMP      ADC_ISR_EOSMP_MASK
#define ADC_FLAG_EOC        ADC_ISR_EOC_MASK
#define ADC_FLAG_EOSEQ      ADC_ISR_EOSEQ_MASK
#define ADC_FLAG_OVR        ADC_ISR_OVR_MASK
#define ADC_FLAG_AWD        ADC_ISR_AWD_MASK

/** @brief Bitwise OR of ADC_FLAG_* constants. */
typedef uint32_t adc_flag_mask_t;

#define ADC_FLAG_ALL_MASK \
    (ADC_FLAG_ADRDY | ADC_FLAG_EOSMP | ADC_FLAG_EOC | ADC_FLAG_EOSEQ | ADC_FLAG_OVR | ADC_FLAG_AWD)

/* ADC control states read from CR, independent of ISR flags */
#define ADC_CTRL_ENABLED           ADC_CR_ADEN_MASK
#define ADC_CTRL_DISABLE_PENDING   ADC_CR_ADDIS_MASK
#define ADC_CTRL_CONVERSION_ACTIVE ADC_CR_ADSTART_MASK
#define ADC_CTRL_STOP_PENDING      ADC_CR_ADSTP_MASK
#define ADC_CTRL_CALIBRATING       ADC_CR_ADCAL_MASK

/** @brief Bitwise OR of ADC_CTRL_* constants. */
typedef uint32_t adc_control_mask_t;

#define ADC_CTRL_ALL (ADC_CTRL_ENABLED | ADC_CTRL_DISABLE_PENDING | ADC_CTRL_CONVERSION_ACTIVE | \
                      ADC_CTRL_STOP_PENDING | ADC_CTRL_CALIBRATING)
#define ADC_CONTROL_MASK_VALID(x) (((x) != 0UL) && (((x) & ~ADC_CTRL_ALL) == 0UL))

/* ADC interrupt bitmasks (IER bits) */
#define ADC_IT_ADRDY        ADC_ISR_ADRDY_MASK
#define ADC_IT_EOSMP        ADC_ISR_EOSMP_MASK
#define ADC_IT_EOC          ADC_ISR_EOC_MASK
#define ADC_IT_EOSEQ        ADC_ISR_EOSEQ_MASK
#define ADC_IT_OVR          ADC_ISR_OVR_MASK
#define ADC_IT_AWD          ADC_ISR_AWD_MASK

/** @brief Bitwise OR of ADC_IT_* constants. */
typedef uint32_t adc_it_mask_t;

#define ADC_IT_ALL_MASK \
    (ADC_IT_ADRDY | ADC_IT_EOSMP | ADC_IT_EOC | ADC_IT_EOSEQ | ADC_IT_OVR | ADC_IT_AWD)

/**
 * @brief ADC conversion resolution.
 */
typedef enum {
    ADC_RES_12BIT = 0U,
    ADC_RES_10BIT = 1U,
    ADC_RES_8BIT  = 2U,
    ADC_RES_6BIT  = 3U
} adc_res_t;

#define ADC_RES_VALID(x) ((uint32_t)(x) <= (uint32_t)ADC_RES_6BIT)

/**
 * @brief ADC data alignment.
 */
typedef enum {
    ADC_ALIGN_RIGHT = 0U,
    ADC_ALIGN_LEFT  = 1U
} adc_align_t;

#define ADC_ALIGN_VALID(x) (((x) == ADC_ALIGN_RIGHT) || ((x) == ADC_ALIGN_LEFT))

/**
 * @brief ADC external trigger edge.
 */
typedef enum {
    ADC_TRIG_EDGE_NONE           = 0U,
    ADC_TRIG_EDGE_RISING         = 1U,
    ADC_TRIG_EDGE_FALLING        = 2U,
    ADC_TRIG_EDGE_RISING_FALLING = 3U
} adc_trig_edge_t;

#define ADC_TRIG_EDGE_VALID(x) ((uint32_t)(x) <= (uint32_t)ADC_TRIG_EDGE_RISING_FALLING)

/**
 * @brief ADC external trigger source.
 */
typedef enum {
    ADC_TRIG_SRC_TRG0 = 0U, /*!< TIM1_TRGO */
    ADC_TRIG_SRC_TRG1 = 1U, /*!< TIM1_CC4 */
    ADC_TRIG_SRC_TRG3 = 3U  /*!< TIM3_TRGO */
} adc_trig_src_t;

#define ADC_TRIG_SRC_VALID(x) \
    (((x) == ADC_TRIG_SRC_TRG0) || ((x) == ADC_TRIG_SRC_TRG1) || ((x) == ADC_TRIG_SRC_TRG3))

/**
 * @brief ADC channel scan direction.
 */
typedef enum {
    ADC_SCAN_UPWARD   = 0U,
    ADC_SCAN_BACKWARD = 1U
} adc_scan_dir_t;

#define ADC_SCAN_DIR_VALID(x) (((x) == ADC_SCAN_UPWARD) || ((x) == ADC_SCAN_BACKWARD))

/**
 * @brief ADC clock mode (CFGR2.CKMODE).
 */
typedef enum {
    ADC_CLK_ADCCLK    = 0U, /*!< Asynchronous HSI14 clock */
    ADC_CLK_PCLK_DIV2 = 1U, /*!< Synchronous PCLK / 2 */
    ADC_CLK_PCLK_DIV4 = 2U, /*!< Synchronous PCLK / 4 */
    ADC_CLK_PCLK_DIV8 = 3U  /*!< Synchronous PCLK / 8 */
} adc_clk_mode_t;

#define ADC_CLK_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)ADC_CLK_PCLK_DIV8)

/**
 * @brief ADC sampling time selection (in ADC clock cycles).
 */
typedef enum {
    ADC_SAMPLE_1_5   = 0U,
    ADC_SAMPLE_7_5   = 1U,
    ADC_SAMPLE_13_5  = 2U,
    ADC_SAMPLE_28_5  = 3U,
    ADC_SAMPLE_41_5  = 4U,
    ADC_SAMPLE_55_5  = 5U,
    ADC_SAMPLE_71_5  = 6U,
    ADC_SAMPLE_239_5 = 7U
} adc_sample_time_t;

#define ADC_SAMPLE_TIME_VALID(x) ((uint32_t)(x) <= (uint32_t)ADC_SAMPLE_239_5)

/**
 * @brief ADC DMA request mode.
 */
typedef enum {
    ADC_DMA_ONE_SHOT = 0U,
    ADC_DMA_CIRCULAR = 1U
} adc_dma_mode_t;

#define ADC_DMA_MODE_VALID(x) (((x) == ADC_DMA_ONE_SHOT) || ((x) == ADC_DMA_CIRCULAR))
#define ADC_WATCHDOG_CHANNEL_VALID(x) ((x) <= 18U)
#define ADC_WATCHDOG_THRESHOLDS_VALID(low, high) \
    (((low) <= (high)) && ((high) <= (ADC_TR_HT_MASK >> ADC_TR_HT_POS)))

/**
 * @brief ADC configuration structure.
 */
typedef struct {
    adc_res_t       resolution; /*!< Conversion resolution */
    bool            continuous; /*!< Enable continuous conversion mode */
    adc_trig_edge_t trig_edge;  /*!< External trigger edge polarity */
    adc_trig_src_t  trig_src;   /*!< External trigger source */
    adc_align_t     align;      /*!< Left or right data alignment */
    adc_scan_dir_t  scan_dir;   /*!< Channel scan direction */
} adc_cfg_t;

/**
 * @brief Reset the ADC peripheral via RCC.
 * @param adc  ADC instance (ADC1).
 */
void adc_deinit(adc_reg_t *adc);

/**
 * @brief Fill an adc_cfg_t structure with default 12-bit single-conversion values.
 * @param cfg  Pointer to ADC configuration structure.
 */
void adc_cfg_default(adc_cfg_t *cfg);

/**
 * @brief Initialize the ADC peripheral with the specified configuration.
 * @param adc  ADC instance (ADC1).
 * @param cfg  Pointer to ADC configuration structure.
 */
void adc_init(adc_reg_t *adc, const adc_cfg_t *cfg);

/**
 * @brief Select the ADC clock source and divider (CFGR2.CKMODE).
 * @param adc   ADC instance (ADC1).
 * @param mode  Clock mode (ADC_CLK_*).
 */
void adc_clock_mode_set(adc_reg_t *adc, adc_clk_mode_t mode);

/**
 * @brief Add channels to the ADC scan sequence and set their sampling time.
 * @param adc          ADC instance (ADC1).
 * @param ch_mask      Bitmask of ADC_CH_* channels to add.
 * @param sample_time  Sampling duration in ADC clock cycles.
 */
void adc_channel_config(adc_reg_t *adc, adc_ch_mask_t ch_mask, adc_sample_time_t sample_time);

/**
 * @brief Clear all channels from the ADC scan sequence (CHSELR = 0).
 * @param adc  ADC instance (ADC1).
 */
void adc_channel_clear(adc_reg_t *adc);

/**
 * @brief Run ADC self-calibration and return the calibration factor.
 * @param adc  ADC instance (ADC1).
 * @retval Hardware calibration factor read from ADC_DR, or 0 on failure.
 * @note Use adc_calibrate_checked() to distinguish a valid zero from failure.
 */
uint32_t adc_calibrate(adc_reg_t *adc);

/**
 * @brief Calibrate a disabled, idle ADC with a bounded wait.
 * @param adc     ADC instance (ADC1).
 * @param factor  Pointer to receive calibration factor on success.
 * @retval MH_OK, MH_ERR_PARAM, MH_ERR_BUSY, or MH_ERR_TIMEOUT.
 */
mh_status_t adc_calibrate_checked(adc_reg_t *adc, uint32_t *factor);

/**
 * @brief Test ADC control states in CR without reading ISR.
 * @param adc   ADC instance (ADC1).
 * @param mask  Bitmask of ADC_CTRL_* bits.
 * @retval true   Any requested state is active.
 * @retval false  None of the requested states are active.
 */
bool adc_control_state_get(const adc_reg_t *adc, adc_control_mask_t mask);

/**
 * @brief Enable the ADC peripheral (ADEN = 1).
 * @param adc  ADC instance (ADC1).
 */
void adc_enable(adc_reg_t *adc);

/**
 * @brief Disable the ADC peripheral (ADDIS = 1).
 * @param adc  ADC instance (ADC1).
 */
void adc_disable(adc_reg_t *adc);

/**
 * @brief Start an ADC conversion sequence (ADSTART = 1).
 * @param adc  ADC instance (ADC1).
 */
void adc_start(adc_reg_t *adc);

/**
 * @brief Stop an ongoing ADC conversion sequence (ADSTP = 1).
 * @param adc  ADC instance (ADC1).
 */
void adc_stop(adc_reg_t *adc);

/**
 * @brief Read the latest 16-bit conversion result from ADC_DR.
 * @param adc  ADC instance (ADC1).
 * @retval Conversion result.
 */
uint16_t adc_data_get(const adc_reg_t *adc);

/**
 * @brief Select the ADC DMA request mode without changing DMAEN.
 * @param adc   ADC instance (ADC1) with no conversion in progress.
 * @param mode  ADC_DMA_ONE_SHOT or ADC_DMA_CIRCULAR.
 * @retval MH_OK, MH_ERR_PARAM, or MH_ERR_BUSY if conversion is active.
 */
mh_status_t adc_dma_mode_set(adc_reg_t *adc, adc_dma_mode_t mode);

/**
 * @brief Enable ADC DMA transfer requests.
 * @param adc       ADC instance (ADC1).
 * @param circular  true for circular DMA mode, false for one-shot DMA mode.
 */
void adc_dma_enable(adc_reg_t *adc, bool circular);

/**
 * @brief Disable ADC DMA requests.
 * @param adc  ADC instance (ADC1).
 */
void adc_dma_disable(adc_reg_t *adc);

/**
 * @brief Enable the internal voltage reference (VREFINT) channel.
 */
void adc_vrefint_enable(void);

/**
 * @brief Disable the internal voltage reference (VREFINT) channel.
 */
void adc_vrefint_disable(void);

/**
 * @brief Enable or disable the VBAT measurement channel.
 * @param enable  true to enable, false to disable.
 */
void adc_vbat_set(bool enable);

/**
 * @brief Enable ADC interrupt sources.
 * @param adc      ADC instance (ADC1).
 * @param it_mask  Bitmask of ADC_IT_* sources to enable.
 */
void adc_it_enable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief Disable ADC interrupt sources.
 * @param adc      ADC instance (ADC1).
 * @param it_mask  Bitmask of ADC_IT_* sources to disable.
 */
void adc_it_disable(adc_reg_t *adc, adc_it_mask_t it_mask);

/**
 * @brief Check whether an ADC status flag in ISR is set.
 * @param adc   ADC instance (ADC1).
 * @param flag  ADC_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool adc_flag_get(const adc_reg_t *adc, adc_flag_mask_t flag);

/**
 * @brief Clear one or more ADC status flags in ISR.
 * @param adc    ADC instance (ADC1).
 * @param flags  Bitmask of ADC_FLAG_* flags to clear.
 */
void adc_flag_clear(adc_reg_t *adc, adc_flag_mask_t flags);

/** @brief Enable tempsensor. */
void adc_tempsensor_enable(void);

/** @brief Disable tempsensor. */
void adc_tempsensor_disable(void);

/** @brief Configure continuous. */
void adc_continuous_set(adc_reg_t *adc, bool enable);

/** @brief Configure auto power off. */
void adc_auto_power_off_set(adc_reg_t *adc, bool enable);

/** @brief Configure wait mode. */
void adc_wait_mode_set(adc_reg_t *adc, bool enable);

/** @brief Configure discontinuous. */
void adc_discontinuous_set(adc_reg_t *adc, bool enable);

/** @brief Configure overrun overwrite. */
void adc_overrun_overwrite_set(adc_reg_t *adc, bool enable);

/** @brief Configure watchdog enable. */
void adc_watchdog_enable_set(adc_reg_t *adc, bool enable);

/** @brief Configure watchdog single channel. */
void adc_watchdog_single_channel_set(adc_reg_t *adc, bool enable);

/** @brief Select the analog watchdog channel. */
void adc_watchdog_channel_set(adc_reg_t *adc, uint8_t channel);

/** @brief Set the low and high analog watchdog thresholds. */
void adc_watchdog_thresholds_set(adc_reg_t *adc, uint16_t low, uint16_t high);

/** @brief Return whether a selected and enabled ADC interrupt is pending. */
bool adc_it_flag_get(const adc_reg_t *adc, adc_it_mask_t flags);

/**
 * @brief Clear one or more ADC interrupt pending flags in ISR.
 * @param adc       ADC instance (ADC1).
 * @param it_flags  Bitmask of ADC_IT_* flags to clear.
 */
void adc_it_flag_clear(adc_reg_t *adc, adc_it_mask_t it_flags);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_ADC_H */
