/**
 * @file    mh2030b_exti.h
 * @brief   EXTI peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_EXTI_H
#define MH2030B_EXTI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* EXTI line bitmasks */
#define EXTI_LINE_0   MH_BIT(0U)
#define EXTI_LINE_1   MH_BIT(1U)
#define EXTI_LINE_2   MH_BIT(2U)
#define EXTI_LINE_3   MH_BIT(3U)
#define EXTI_LINE_4   MH_BIT(4U)
#define EXTI_LINE_5   MH_BIT(5U)
#define EXTI_LINE_6   MH_BIT(6U)
#define EXTI_LINE_7   MH_BIT(7U)
#define EXTI_LINE_8   MH_BIT(8U)
#define EXTI_LINE_9   MH_BIT(9U)
#define EXTI_LINE_10  MH_BIT(10U)
#define EXTI_LINE_11  MH_BIT(11U)
#define EXTI_LINE_12  MH_BIT(12U)
#define EXTI_LINE_13  MH_BIT(13U)
#define EXTI_LINE_14  MH_BIT(14U)
#define EXTI_LINE_15  MH_BIT(15U)
#define EXTI_LINE_16  MH_BIT(16U) /*!< PVD output */
#define EXTI_LINE_17  MH_BIT(17U) /*!< RTC alarm */
#define EXTI_LINE_19  MH_BIT(19U) /*!< RTC tamper and timestamp */
#define EXTI_LINE_20  MH_BIT(20U) /*!< RTC wakeup timer */
#define EXTI_LINE_21  MH_BIT(21U) /*!< COMP1 output */
#define EXTI_LINE_22  MH_BIT(22U) /*!< COMP2 output */

#define EXTI_LINE_23  MH_BIT(23U) /*!< I2C1 STOP wakeup */
#define EXTI_LINE_25  MH_BIT(25U) /*!< USART1 STOP wakeup */

/** @brief Bitwise OR of EXTI_LINE_* constants. */
typedef uint32_t exti_line_mask_t;

#define EXTI_WAKEUP_LINE_MASK (EXTI_LINE_23 | EXTI_LINE_25)
#define EXTI_PROGRAMMABLE_LINE_MASK (0x007BFFFFUL)
#define EXTI_LINE_ALL_MASK (EXTI_PROGRAMMABLE_LINE_MASK | EXTI_WAKEUP_LINE_MASK)

/**
 * @brief EXTI output mode.
 */
typedef enum {
    EXTI_MODE_INTERRUPT = 0U,
    EXTI_MODE_EVENT     = 1U
} exti_mode_t;

#define EXTI_MODE_VALID(x) (((x) == EXTI_MODE_INTERRUPT) || ((x) == EXTI_MODE_EVENT))

/**
 * @brief EXTI trigger edge selection.
 */
typedef enum {
    EXTI_TRIG_RISING         = 0U,
    EXTI_TRIG_FALLING        = 1U,
    EXTI_TRIG_RISING_FALLING = 2U
} exti_trig_t;

#define EXTI_TRIG_VALID(x) \
    (((x) == EXTI_TRIG_RISING) || ((x) == EXTI_TRIG_FALLING) || ((x) == EXTI_TRIG_RISING_FALLING))

/**
 * @brief EXTI configuration structure.
 */
typedef struct {
    exti_line_mask_t lines;   /*!< Bitmask of EXTI_LINE_* including fixed STOP wakeup routes */
    exti_mode_t      mode;    /*!< Interrupt or event mode */
    exti_trig_t      trigger; /*!< Trigger edge */
    bool             enable;  /*!< Enable or disable the selected lines */
} exti_cfg_t;

/**
 * @brief Reset EXTI registers to their default reset values.
 */
void exti_deinit(void);

/**
 * @brief Fill an exti_cfg_t structure with default values.
 * @param cfg  Pointer to EXTI configuration structure.
 */
void exti_cfg_default(exti_cfg_t *cfg);

/**
 * @brief Configure EXTI lines according to the specified parameters.
 * @param cfg  Pointer to EXTI configuration structure.
 */
void exti_init(const exti_cfg_t *cfg);

/**
 * @brief Generate a software interrupt/event on the selected EXTI lines.
 * @param lines  Bitmask of EXTI lines (EXTI_LINE_ALL_MASK) to trigger.
 */
void exti_sw_trigger(exti_line_mask_t lines);

/**
 * @brief Check whether the specified EXTI line pending flag is set.
 * @param line  EXTI line bitmask (EXTI_LINE_ALL_MASK).
 * @retval true   Pending flag is set.
 * @retval false  Pending flag is clear.
 */
bool exti_flag_get(exti_line_mask_t line);

/**
 * @brief Clear pending flags for the specified EXTI lines.
 * @param lines  Bitmask of EXTI lines (EXTI_LINE_ALL_MASK) to clear.
 */
void exti_flag_clear(exti_line_mask_t lines);

/**
 * @brief Check whether the specified EXTI interrupt is both enabled and pending.
 * @param line  EXTI line bitmask (EXTI_LINE_ALL_MASK).
 * @retval true   Interrupt is enabled and pending.
 * @retval false  Interrupt is not active.
 */
bool exti_it_flag_get(exti_line_mask_t line);

/**
 * @brief Clear interrupt pending flag(s) for the selected EXTI lines.
 * @param lines  Bitmask of EXTI lines (EXTI_LINE_ALL_MASK) to clear.
 */
void exti_it_flag_clear(exti_line_mask_t lines);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_EXTI_H */
