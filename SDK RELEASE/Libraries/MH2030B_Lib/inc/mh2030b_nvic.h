/**
 * @file    mh2030b_nvic.h
 * @brief   NVIC and SysTick helper driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_NVIC_H
#define MH2030B_NVIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Parameter validation macros */
#define NVIC_PRIORITY_VALID(x)   ((x) <= 3U)
#define NVIC_LP_MASK_VALID(x)    (((x) & ~(NVIC_LP_SEVONPEND | NVIC_LP_SLEEPDEEP | NVIC_LP_SLEEPONEXIT)) == 0UL)
#define SYSTICK_CLK_SRC_VALID(x) (((x) == SYSTICK_CLK_HCLK_DIV8) || ((x) == SYSTICK_CLK_HCLK))

/**
 * @brief SysTick clock source selection.
 */
typedef enum {
    SYSTICK_CLK_HCLK_DIV8 = 0U, /*!< AHB clock divided by 8 */
    SYSTICK_CLK_HCLK      = 1U  /*!< Processor AHB clock */
} systick_clk_src_t;

/* Cortex-M0 low-power system control flags (combinable with '|') */
#define NVIC_LP_SEVONPEND   (SCB_SCR_SEVONPEND_Msk)
#define NVIC_LP_SLEEPDEEP   (SCB_SCR_SLEEPDEEP_Msk)
#define NVIC_LP_SLEEPONEXIT (SCB_SCR_SLEEPONEXIT_Msk)
typedef uint32_t nvic_lp_mask_t;

/**
 * @brief  Configure priority (0..3) and enable the specified peripheral interrupt.
 * @param  irqn      Peripheral interrupt number.
 * @param  priority  Interrupt priority level (0 = highest, 3 = lowest).
 */
void nvic_irq_enable(IRQn_Type irqn, uint8_t priority);

/**
 * @brief  Disable the specified peripheral interrupt.
 * @param  irqn  Peripheral interrupt number.
 */
void nvic_irq_disable(IRQn_Type irqn);

/**
 * @brief  Enable or disable Cortex-M0 low-power control flags in SCB->SCR.
 * @param  lp_mask  Bitmask of NVIC_LP_* flags (nvic_lp_mask_t).
 * @param  enable   true to set, false to clear.
 */
void nvic_lowpower_config(nvic_lp_mask_t lp_mask, bool enable);

/**
 * @brief  Configure the SysTick timer clock source.
 * @param  source  Clock source selection (SYSTICK_CLK_HCLK_DIV8 or SYSTICK_CLK_HCLK).
 */
void systick_clock_source_set(systick_clk_src_t source);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_NVIC_H */
