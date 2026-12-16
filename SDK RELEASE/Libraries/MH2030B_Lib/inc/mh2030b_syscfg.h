/**
 * @file    mh2030b_syscfg.h
 * @brief   SYSCFG peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_SYSCFG_H
#define MH2030B_SYSCFG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Parameter validation macros */
#define SYSCFG_REMAP_VALID(x)                                                   \
    (((x) == SYSCFG_REMAP_FLASH) || ((x) == SYSCFG_REMAP_SYSMEM) ||             \
     ((x) == SYSCFG_REMAP_SRAM))
#define SYSCFG_EXTI_PORT_VALID(x)                                               \
    (((x) == SYSCFG_EXTI_PORT_A) || ((x) == SYSCFG_EXTI_PORT_B) ||              \
     ((x) == SYSCFG_EXTI_PORT_C) || ((x) == SYSCFG_EXTI_PORT_D) ||              \
     ((x) == SYSCFG_EXTI_PORT_F))
#define SYSCFG_EXTI_PIN_VALID(x) ((x) < 16U)

/**
 * @brief Memory remap target at address 0x00000000.
 */
typedef enum {
    SYSCFG_REMAP_FLASH  = 0U, /*!< Main Flash mapped at 0x00000000 */
    SYSCFG_REMAP_SYSMEM = 1U, /*!< System Flash mapped at 0x00000000 */
    SYSCFG_REMAP_SRAM   = 3U  /*!< Embedded SRAM mapped at 0x00000000 */
} syscfg_remap_t;

/**
 * @brief GPIO port index for EXTI line routing.
 */
typedef enum {
    SYSCFG_EXTI_PORT_A = 0U, /*!< GPIOA */
    SYSCFG_EXTI_PORT_B = 1U, /*!< GPIOB */
    SYSCFG_EXTI_PORT_C = 2U, /*!< GPIOC */
    SYSCFG_EXTI_PORT_D = 3U, /*!< GPIOD */
    SYSCFG_EXTI_PORT_F = 5U  /*!< GPIOF */
} syscfg_exti_port_t;

/* SYSCFG_CFGR1 DMA remap bitmasks (combinable with '|') */
#define SYSCFG_DMA_REMAP_ADC       MH_BIT(8U)
#define SYSCFG_DMA_REMAP_USART1TX  MH_BIT(9U)
#define SYSCFG_DMA_REMAP_USART1RX  MH_BIT(10U)
#define SYSCFG_DMA_REMAP_TIM16     MH_BIT(11U)
#define SYSCFG_DMA_REMAP_TIM17     MH_BIT(12U)
typedef uint32_t syscfg_dma_remap_mask_t;

/* SYSCFG_CFGR1 I2C fast-mode-plus bitmasks (combinable with '|') */
#define SYSCFG_I2C_FMP_PB6         MH_BIT(16U)
#define SYSCFG_I2C_FMP_PB7         MH_BIT(17U)
#define SYSCFG_I2C_FMP_PB8         MH_BIT(18U)
#define SYSCFG_I2C_FMP_PB9         MH_BIT(19U)
#define SYSCFG_I2C_FMP_I2C1        MH_BIT(20U)
#define SYSCFG_I2C_FMP_PA9         MH_BIT(22U)
#define SYSCFG_I2C_FMP_PA10        MH_BIT(23U)
typedef uint32_t syscfg_i2c_fmp_mask_t;

/* SYSCFG_CFGR2 lock and SRAM parity flags */
#define SYSCFG_BREAK_LOCKUP        MH_BIT(0U)
#define SYSCFG_BREAK_SRAM_PARITY   MH_BIT(1U)
#define SYSCFG_BREAK_PVD           MH_BIT(2U)
typedef uint32_t syscfg_break_mask_t;

#define SYSCFG_FLAG_SRAM_PE        MH_BIT(8U)
typedef uint32_t syscfg_flag_mask_t;

/**
 * @brief  Reset SYSCFG registers (preserving memory remap mode) and clear SRAM PE flag.
 */
void syscfg_deinit(void);

/**
 * @brief  Select the memory region mapped at address 0x00000000.
 * @param  remap  Target memory remap mode (syscfg_remap_t).
 */
void syscfg_memory_remap_set(syscfg_remap_t remap);

/**
 * @brief  Route a GPIO port pin to the corresponding EXTI line (0..15).
 * @param  port     GPIO port selection (syscfg_exti_port_t).
 * @param  pin_num  Pin index (0..15).
 */
void syscfg_exti_line_config(syscfg_exti_port_t port, uint8_t pin_num);

/**
 * @brief  Connect fault source(s) to TIM1/TIM16/TIM17 break inputs (write-once lock).
 * @param  break_mask  Bitmask of SYSCFG_BREAK_* (syscfg_break_mask_t).
 */
void syscfg_break_enable(syscfg_break_mask_t break_mask);

/**
 * @brief  Check whether the specified SYSCFG_CFGR2 status flag is set.
 * @param  flag  Status flag mask (syscfg_flag_mask_t: SYSCFG_FLAG_SRAM_PE).
 * @retval true if set, false otherwise.
 */
bool syscfg_flag_get(syscfg_flag_mask_t flag);

/**
 * @brief  Clear the specified SYSCFG_CFGR2 status flag.
 * @param  flag  Status flag mask (syscfg_flag_mask_t: SYSCFG_FLAG_SRAM_PE).
 */
void syscfg_flag_clear(syscfg_flag_mask_t flag);

/** @brief Enable dma remap. */
void syscfg_dma_remap_enable(syscfg_dma_remap_mask_t remap);

/** @brief Disable dma remap. */
void syscfg_dma_remap_disable(syscfg_dma_remap_mask_t remap);

/** @brief Enable i2c fmp. */
void syscfg_i2c_fmp_enable(syscfg_i2c_fmp_mask_t pins);

/** @brief Disable i2c fmp. */
void syscfg_i2c_fmp_disable(syscfg_i2c_fmp_mask_t pins);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_SYSCFG_H */
