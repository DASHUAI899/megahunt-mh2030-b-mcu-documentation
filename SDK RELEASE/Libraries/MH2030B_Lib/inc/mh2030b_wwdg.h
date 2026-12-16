/**
 * @file    mh2030b_wwdg.h
 * @brief   WWDG peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_WWDG_H
#define MH2030B_WWDG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define WWDG_WINDOW_VALID(x)  (((x) >= 0x40U) && ((x) <= 0x7FU))
#define WWDG_COUNTER_VALID(x) (((x) >= 0x40U) && ((x) <= 0x7FU))

/**
 * @brief WWDG clock prescaler selection.
 */
typedef enum {
    WWDG_PRESCALER_1 = 0U,
    WWDG_PRESCALER_2 = 1U,
    WWDG_PRESCALER_4 = 2U,
    WWDG_PRESCALER_8 = 3U
} wwdg_prescaler_t;

#define WWDG_PRESCALER_VALID(x) ((uint32_t)(x) <= (uint32_t)WWDG_PRESCALER_8)

/**
 * @brief Reset WWDG peripheral registers via RCC.
 */
void wwdg_deinit(void);

/**
 * @brief Configure the WWDG timer base prescaler.
 * @param prescaler  Prescaler divider (WWDG_PRESCALER_1..8).
 */
void wwdg_prescaler_set(wwdg_prescaler_t prescaler);

/**
 * @brief Set the WWDG refresh window upper threshold.
 * @param window  7-bit window value (0x40..0x7F).
 */
void wwdg_window_set(uint8_t window);

/**
 * @brief Enable the Early Wakeup Interrupt (EWI).
 */
void wwdg_it_enable(void);

/**
 * @brief Reload the WWDG 7-bit down-counter.
 * @param counter  Counter value (0x40..0x7F).
 */
void wwdg_counter_set(uint8_t counter);

/**
 * @brief Enable WWDG and load the initial counter value.
 * @param counter  Initial counter value (0x40..0x7F).
 */
void wwdg_enable(uint8_t counter);

/**
 * @brief Check whether the Early Wakeup Interrupt flag (EWIF) is set.
 * @retval true   EWIF is set.
 * @retval false  EWIF is clear.
 */
bool wwdg_flag_get(void);

/**
 * @brief Clear the Early Wakeup Interrupt flag (EWIF).
 */
void wwdg_flag_clear(void);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_WWDG_H */
