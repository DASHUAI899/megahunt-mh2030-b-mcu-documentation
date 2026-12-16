/**
 * @file    mh2030b_dbgmcu.h
 * @brief   DBGMCU peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_DBGMCU_H
#define MH2030B_DBGMCU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* DBGMCU_CR low-power debug flags */
#define DBGMCU_STOP            MH_BIT(1U)
#define DBGMCU_STANDBY         MH_BIT(2U)

/** @brief Bitwise OR of DBGMCU_STOP / DBGMCU_STANDBY constants. */
typedef uint32_t dbgmcu_lp_mask_t;

#define DBGMCU_LP_ALL_MASK     (DBGMCU_STOP | DBGMCU_STANDBY)

/* DBGMCU_APB1FZ peripheral freeze flags */
#define DBGMCU_APB1_TIM3       MH_BIT(1U)
#define DBGMCU_APB1_TIM14      MH_BIT(8U)
#define DBGMCU_APB1_RTC        MH_BIT(10U)
#define DBGMCU_APB1_WWDG       MH_BIT(11U)
#define DBGMCU_APB1_IWDG       MH_BIT(12U)
#define DBGMCU_APB1_I2C1_SMBUS MH_BIT(21U)

/** @brief Bitwise OR of DBGMCU_APB1_* constants. */
typedef uint32_t dbgmcu_apb1_mask_t;

#define DBGMCU_APB1_ALL_MASK \
    (DBGMCU_APB1_TIM3 | DBGMCU_APB1_TIM14 | DBGMCU_APB1_RTC | DBGMCU_APB1_WWDG | \
     DBGMCU_APB1_IWDG | DBGMCU_APB1_I2C1_SMBUS)

/* DBGMCU_APB2FZ peripheral freeze flags */
#define DBGMCU_APB2_TIM1       MH_BIT(11U)
#define DBGMCU_APB2_TIM16      MH_BIT(17U)
#define DBGMCU_APB2_TIM17      MH_BIT(18U)

/** @brief Bitwise OR of DBGMCU_APB2_* constants. */
typedef uint32_t dbgmcu_apb2_mask_t;

#define DBGMCU_APB2_ALL_MASK   (DBGMCU_APB2_TIM1 | DBGMCU_APB2_TIM16 | DBGMCU_APB2_TIM17)

/**
 * @brief Read the silicon revision identifier from DBGMCU_IDCODE.
 * @retval Revision identifier field.
 */
uint32_t dbgmcu_rev_id_get(void);

/**
 * @brief Read the device identifier from DBGMCU_IDCODE.
 * @retval 12-bit device identifier field.
 */
uint32_t dbgmcu_dev_id_get(void);

/**
 * @brief Enable or disable debug operation during low-power modes.
 * @param lp_mask  Bitmask of DBGMCU_STOP / DBGMCU_STANDBY.
 * @param enable   true to enable debug in selected modes, false to disable.
 */
void dbgmcu_config(dbgmcu_lp_mask_t lp_mask, bool enable);

/**
 * @brief Freeze or unfreeze APB1 peripherals when the core is halted in debug.
 * @param periph_mask  Bitmask of DBGMCU_APB1_* peripherals.
 * @param enable       true to freeze on debug halt, false to keep running.
 */
void dbgmcu_apb1_freeze_config(dbgmcu_apb1_mask_t periph_mask, bool enable);

/**
 * @brief Freeze or unfreeze APB2 peripherals when the core is halted in debug.
 * @param periph_mask  Bitmask of DBGMCU_APB2_* peripherals.
 * @param enable       true to freeze on debug halt, false to keep running.
 */
void dbgmcu_apb2_freeze_config(dbgmcu_apb2_mask_t periph_mask, bool enable);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_DBGMCU_H */
