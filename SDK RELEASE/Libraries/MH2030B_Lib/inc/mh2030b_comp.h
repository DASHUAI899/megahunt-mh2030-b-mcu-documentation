/**
 * @file    mh2030b_comp.h
 * @brief   COMP peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_COMP_H
#define MH2030B_COMP_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/**
 * @brief Comparator instance selection.
 */
typedef enum {
    COMP_ID_1 = 0U,
    COMP_ID_2 = 1U
} comp_id_t;

#define COMP_ID_VALID(x) (((x) == COMP_ID_1) || ((x) == COMP_ID_2))

/**
 * @brief Comparator inverting input selection (encoded in COMP_CTRL[27:24] / [31:28]).
 */
typedef enum {
    COMP_INM_1_16_VREFINT  = 0U,
    COMP_INM_2_16_VREFINT  = 1U,
    COMP_INM_3_16_VREFINT  = 2U,
    COMP_INM_4_16_VREFINT  = 3U,
    COMP_INM_5_16_VREFINT  = 4U,
    COMP_INM_6_16_VREFINT  = 5U,
    COMP_INM_7_16_VREFINT  = 6U,
    COMP_INM_8_16_VREFINT  = 7U,
    COMP_INM_9_16_VREFINT  = 8U,
    COMP_INM_10_16_VREFINT = 9U,
    COMP_INM_11_16_VREFINT = 10U,
    COMP_INM_12_16_VREFINT = 11U,
    COMP_INM_IO0           = 12U, /*!< COMP1: PA0, COMP2: PA2 */
    COMP_INM_VREFINT       = 13U,
    COMP_INM_IO1           = 14U, /*!< COMP1: PA4, COMP2: PA5 */
    COMP_INM_IO2           = 15U  /*!< COMP1: PB1, COMP2: PB15 */
} comp_inm_t;

#define COMP_INM_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_INM_IO2)

/**
 * @brief Comparator non-inverting input selection (encoded in COMP_CSR[5:4] / [21:20]).
 */
typedef enum {
    COMP_INP_IO0 = 0U, /*!< COMP1: PA1, COMP2: PA3 */
    COMP_INP_IO1 = 1U, /*!< COMP1: PA3, COMP2: PA6 */
    COMP_INP_IO2 = 2U, /*!< COMP1: PA5, COMP2: PA7 */
    COMP_INP_IO3 = 3U  /*!< COMP1: PB0, COMP2: PB2 */
} comp_inp_t;

#define COMP_INP_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_INP_IO3)

/**
 * @brief Comparator output redirection.
 */
typedef enum {
    COMP_OUT_NONE        = 0U,
    COMP_OUT_TIM1_BKIN   = 1U,
    COMP_OUT_TIM1_IC1    = 2U,
    COMP_OUT_TIM1_OCREF  = 3U,
    COMP_OUT_TIM3_IC1    = 6U,
    COMP_OUT_TIM3_OCREF  = 7U
} comp_out_t;

#define COMP_OUT_VALID(x) \
    (((x) == COMP_OUT_NONE) || ((x) == COMP_OUT_TIM1_BKIN) || ((x) == COMP_OUT_TIM1_IC1) || \
     ((x) == COMP_OUT_TIM1_OCREF) || ((x) == COMP_OUT_TIM3_IC1) || ((x) == COMP_OUT_TIM3_OCREF))

/**
 * @brief Comparator output polarity.
 */
typedef enum {
    COMP_POL_NON_INVERTED = 0U,
    COMP_POL_INVERTED     = 1U
} comp_pol_t;

#define COMP_POL_VALID(x) (((x) == COMP_POL_NON_INVERTED) || ((x) == COMP_POL_INVERTED))

/**
 * @brief Comparator hysteresis level.
 */
typedef enum {
    COMP_HYST_NONE   = 0U,
    COMP_HYST_LOW    = 1U,
    COMP_HYST_MEDIUM = 2U,
    COMP_HYST_HIGH   = 3U
} comp_hyst_t;

#define COMP_HYST_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_HYST_HIGH)

/**
 * @brief Comparator power/speed mode.
 */
typedef enum {
    COMP_MODE_HIGH_SPEED     = 0U,
    COMP_MODE_MEDIUM_SPEED   = 1U,
    COMP_MODE_LOW_POWER      = 2U,
    COMP_MODE_ULTRA_LOW_POWER = 3U
} comp_mode_t;

#define COMP_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)COMP_MODE_ULTRA_LOW_POWER)

/**
 * @brief Comparator configuration structure.
 */
typedef struct {
    comp_inm_t  inm;        /*!< Inverting input selection */
    comp_inp_t  inp;        /*!< Non-inverting input selection */
    comp_out_t  output;     /*!< Output timer redirection */
    comp_pol_t  polarity;   /*!< Output polarity */
    comp_hyst_t hysteresis; /*!< Input hysteresis level */
    comp_mode_t mode;       /*!< Speed/power mode */
} comp_cfg_t;

/**
 * @brief Reset COMP registers to their default values.
 */
void comp_deinit(void);

/**
 * @brief Fill a comp_cfg_t structure with default values.
 * @param cfg  Pointer to comparator configuration structure.
 */
void comp_cfg_default(comp_cfg_t *cfg);

/**
 * @brief Configure a comparator instance.
 * @param id   Comparator identifier (COMP_ID_1 or COMP_ID_2).
 * @param cfg  Pointer to comparator configuration structure.
 */
void comp_init(comp_id_t id, const comp_cfg_t *cfg);

/**
 * @brief Enable a comparator instance.
 * @param id  Comparator identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_enable(comp_id_t id);

/**
 * @brief Disable a comparator instance.
 * @param id  Comparator identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_disable(comp_id_t id);

/**
 * @brief Read the current logic output level of a comparator.
 * @param id  Comparator identifier (COMP_ID_1 or COMP_ID_2).
 * @retval true   Comparator output is high.
 * @retval false  Comparator output is low.
 */
bool comp_output_get(comp_id_t id);

/**
 * @brief Lock the configuration bits of a comparator until the next system reset.
 * @param id  Comparator identifier (COMP_ID_1 or COMP_ID_2).
 */
void comp_lock(comp_id_t id);

/**
 * @brief Enable or disable the COMP1 switch 1 (VREF bridge) control bit.
 * @param enable  true to close switch, false to open switch.
 */
void comp_vref_mode_set(bool enable);

/** @brief Enable window. */
void comp_window_enable(void);

/** @brief Disable window. */
void comp_window_disable(void);

typedef enum {
    COMP_FILTER_OFF  = 0U,
    COMP_FILTER_LOW  = 1U,
    COMP_FILTER_HIGH = 2U,
    COMP_FILTER_BOTH = 3U
} comp_filter_mode_t;

typedef enum {
    COMP_FILTER_CLK_0   = 0U,
    COMP_FILTER_CLK_2   = 1U,
    COMP_FILTER_CLK_4   = 2U,
    COMP_FILTER_CLK_8   = 3U,
    COMP_FILTER_CLK_16  = 4U,
    COMP_FILTER_CLK_32  = 5U,
    COMP_FILTER_CLK_64  = 6U,
    COMP_FILTER_CLK_128 = 7U
} comp_filter_clk_t;

/** @brief Configure pulse filtering for the selected comparator. */
void comp_filter_config(comp_id_t comp_id, comp_filter_mode_t mode, comp_filter_clk_t clk);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_COMP_H */
