/**
 * @file    mh2030b_pwr.h
 * @brief   PWR peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_PWR_H
#define MH2030B_PWR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Wakeup pins */
#define PWR_WAKEUP_PIN_1        PWR_CSR_EWUP1_MASK
#define PWR_WAKEUP_PIN_4        PWR_CSR_EWUP4_MASK
#define PWR_WAKEUP_PIN_6        PWR_CSR_EWUP6_MASK
#define PWR_WAKEUP_PIN_7        PWR_CSR_EWUP7_MASK
#define PWR_WAKEUP_PIN_8        PWR_CSR_EWUP8_MASK

/** @brief Bitwise OR of PWR_WAKEUP_PIN* constants. */
typedef uint32_t pwr_wakeup_pin_mask_t;

#define PWR_WAKEUP_PIN_ALL_MASK \
    (PWR_WAKEUP_PIN_1 | PWR_WAKEUP_PIN_4 | PWR_WAKEUP_PIN_6 | PWR_WAKEUP_PIN_7 | PWR_WAKEUP_PIN_8)

/* Power status flags */
#define PWR_FLAG_WU            PWR_CSR_WUF_MASK
#define PWR_FLAG_SB            PWR_CSR_SBF_MASK
#define PWR_FLAG_PVDO          PWR_CSR_PVDO_MASK
#define PWR_FLAG_VREFINTRDY    PWR_CSR_VREFINTRDYF_MASK

/** @brief Bitwise OR of PWR_FLAG_* constants. */
typedef uint32_t pwr_flag_mask_t;

#define PWR_FLAG_ALL_MASK       (PWR_FLAG_WU | PWR_FLAG_SB | PWR_FLAG_PVDO | PWR_FLAG_VREFINTRDY)
#define PWR_FLAG_CLEAR_ALL_MASK (PWR_FLAG_WU | PWR_FLAG_SB)

/**
 * @brief PVD threshold level selection.
 */
typedef enum {
    PWR_PVD_LEVEL_0 = 0U,
    PWR_PVD_LEVEL_1 = 1U,
    PWR_PVD_LEVEL_2 = 2U,
    PWR_PVD_LEVEL_3 = 3U,
    PWR_PVD_LEVEL_4 = 4U,
    PWR_PVD_LEVEL_5 = 5U,
    PWR_PVD_LEVEL_6 = 6U,
    PWR_PVD_LEVEL_7 = 7U
} pwr_pvd_level_t;

#define PWR_PVD_LEVEL_VALID(x) ((uint32_t)(x) <= (uint32_t)PWR_PVD_LEVEL_7)

/**
 * @brief Stop mode voltage regulator state.
 */
typedef enum {
    PWR_REGULATOR_ON       = 0U,
    PWR_REGULATOR_LOWPOWER = 1U
} pwr_regulator_t;

#define PWR_REGULATOR_VALID(x) (((x) == PWR_REGULATOR_ON) || ((x) == PWR_REGULATOR_LOWPOWER))

/**
 * @brief Low-power entry instruction selection.
 */
typedef enum {
    PWR_ENTRY_WFI = 0U,
    PWR_ENTRY_WFE = 1U
} pwr_entry_t;

#define PWR_ENTRY_VALID(x) (((x) == PWR_ENTRY_WFI) || ((x) == PWR_ENTRY_WFE))

/**
 * @brief Reset the PWR peripheral registers to their default values.
 */
void pwr_deinit(void);

/**
 * @brief Enable write access to the RTC and backup domain registers.
 */
void pwr_backup_access_enable(void);

/**
 * @brief Disable write access to the RTC and backup domain registers.
 */
void pwr_backup_access_disable(void);

/**
 * @brief Configure the Programmable Voltage Detector (PVD) threshold level.
 * @param level  PVD threshold level (PWR_PVD_LEVEL_0..PWR_PVD_LEVEL_7).
 */
void pwr_pvd_level_set(pwr_pvd_level_t level);

/**
 * @brief Enable the Programmable Voltage Detector (PVD).
 */
void pwr_pvd_enable(void);

/**
 * @brief Disable the Programmable Voltage Detector (PVD).
 */
void pwr_pvd_disable(void);

/**
 * @brief Enable one or more Standby wakeup pins.
 * @param pin_mask  Bitmask of PWR_WAKEUP_PIN* pins to enable.
 */
void pwr_wakeup_pin_enable(pwr_wakeup_pin_mask_t pin_mask);

/**
 * @brief Disable one or more Standby wakeup pins.
 * @param pin_mask  Bitmask of PWR_WAKEUP_PIN* pins to disable.
 */
void pwr_wakeup_pin_disable(pwr_wakeup_pin_mask_t pin_mask);

/**
 * @brief Enter Cortex-M0 Sleep mode.
 * @param entry  Entry instruction (PWR_ENTRY_WFI or PWR_ENTRY_WFE).
 */
void pwr_sleep_mode_enter(pwr_entry_t entry);

/**
 * @brief Enter Stop low-power mode.
 * @param regulator  Voltage regulator mode during Stop.
 * @param entry      Entry instruction (PWR_ENTRY_WFI or PWR_ENTRY_WFE).
 */
void pwr_stop_mode_enter(pwr_regulator_t regulator, pwr_entry_t entry);

/**
 * @brief Enter Standby low-power mode (clears WUF and executes WFI).
 */
void pwr_standby_mode_enter(void);

/**
 * @brief Read a PWR status flag.
 * @param flag  PWR_FLAG_* flag to inspect.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool pwr_flag_get(pwr_flag_mask_t flag);

/**
 * @brief Clear PWR wakeup and/or standby status flags.
 * @param flag  Bitmask of PWR_FLAG_WU / PWR_FLAG_SB to clear.
 */
void pwr_flag_clear(pwr_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_PWR_H */
