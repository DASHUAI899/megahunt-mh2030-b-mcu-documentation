/**
 * @file    mh2030b_iwdg.h
 * @brief   IWDG peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_IWDG_H
#define MH2030B_IWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* IWDG status flags */
#define IWDG_FLAG_PVU  IWDG_SR_PVU_MASK
#define IWDG_FLAG_RVU  IWDG_SR_RVU_MASK
#define IWDG_FLAG_WVU  IWDG_SR_WVU_MASK

/** @brief Bitwise OR of IWDG_FLAG_* constants. */
typedef uint32_t iwdg_flag_mask_t;

#define IWDG_FLAG_ALL_MASK (IWDG_FLAG_PVU | IWDG_FLAG_RVU | IWDG_FLAG_WVU)

#define IWDG_RELOAD_VALID(x) ((x) <= IWDG_RLR_RL_MASK)
#define IWDG_WINDOW_VALID(x) ((x) <= IWDG_WINR_WIN_MASK)

/**
 * @brief IWDG prescaler divider selection.
 */
typedef enum {
    IWDG_PRESCALER_4   = 0U,
    IWDG_PRESCALER_8   = 1U,
    IWDG_PRESCALER_16  = 2U,
    IWDG_PRESCALER_32  = 3U,
    IWDG_PRESCALER_64  = 4U,
    IWDG_PRESCALER_128 = 5U,
    IWDG_PRESCALER_256 = 6U
} iwdg_prescaler_t;

#define IWDG_PRESCALER_VALID(x) ((uint32_t)(x) <= (uint32_t)IWDG_PRESCALER_256)

/**
 * @brief Enable write access to IWDG_PR, IWDG_RLR, and IWDG_WINR.
 */
void iwdg_write_access_enable(void);

/**
 * @brief Disable write access to IWDG configuration registers.
 */
void iwdg_write_access_disable(void);

/**
 * @brief Set the IWDG clock prescaler divider.
 * @param prescaler  Prescaler value (IWDG_PRESCALER_4..256).
 */
void iwdg_prescaler_set(iwdg_prescaler_t prescaler);

/**
 * @brief Set the 12-bit IWDG reload value.
 * @param reload  Reload value (0..0x0FFF).
 */
void iwdg_reload_set(uint16_t reload);

/**
 * @brief Set the 12-bit IWDG window value.
 * @param window  Window compare value (0..0x0FFF).
 */
void iwdg_window_set(uint16_t window);

/**
 * @brief Reload the IWDG counter with the value in IWDG_RLR.
 */
void iwdg_reload(void);

/**
 * @brief Start the Independent Watchdog (IWDG).
 */
void iwdg_enable(void);

/**
 * @brief Check whether an IWDG register update flag is set.
 * @param flag  IWDG_FLAG_* flag to test.
 * @retval true   Update is in progress.
 * @retval false  Register is ready.
 */
bool iwdg_flag_get(iwdg_flag_mask_t flag);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_IWDG_H */
