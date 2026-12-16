/**
 * @file    mh2030b_rcc.h
 * @brief   RCC peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_RCC_H
#define MH2030B_RCC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Parameter validation macros */
#define RCC_SYSCLK_SRC_VALID(x)                                                    \
    (((x) == RCC_SYSCLK_SRC_HSI) || ((x) == RCC_SYSCLK_SRC_HSE) ||                 \
     ((x) == RCC_SYSCLK_SRC_PLL))
#define RCC_PLL_SRC_VALID(x)                                                       \
    (((x) == RCC_PLL_SRC_HSI_DIV2) || ((x) == RCC_PLL_SRC_HSI) ||                  \
     ((x) == RCC_PLL_SRC_HSE))
#define RCC_PLL_MUL_VALID(x)    (((x) >= 2U) && ((x) <= 32U))
#define RCC_PREDIV_VALID(x)     (((x) >= 1U) && ((x) <= 16U))
#define RCC_HCLK_DIV_VALID(x)                                                      \
    (((x) == RCC_HCLK_DIV1) || ((x) == RCC_HCLK_DIV2) || ((x) == RCC_HCLK_DIV4) || \
     ((x) == RCC_HCLK_DIV8) || ((x) == RCC_HCLK_DIV16) || ((x) == RCC_HCLK_DIV64) || \
     ((x) == RCC_HCLK_DIV128) || ((x) == RCC_HCLK_DIV256) || ((x) == RCC_HCLK_DIV512))
#define RCC_PCLK_DIV_VALID(x)                                                      \
    (((x) == RCC_PCLK_DIV1) || ((x) == RCC_PCLK_DIV2) || ((x) == RCC_PCLK_DIV4) || \
     ((x) == RCC_PCLK_DIV8) || ((x) == RCC_PCLK_DIV16))
#define RCC_RTC_SRC_VALID(x)                                                       \
    (((x) == RCC_RTC_SRC_NONE) || ((x) == RCC_RTC_SRC_LSE) ||                      \
     ((x) == RCC_RTC_SRC_LSI) || ((x) == RCC_RTC_SRC_HSE_DIV32))
#define RCC_MCO_SRC_VALID(x)                                                       \
    (((x) == RCC_MCO_SRC_NONE) || ((x) == RCC_MCO_SRC_HSI14) ||                    \
     ((x) == RCC_MCO_SRC_LSI) || ((x) == RCC_MCO_SRC_LSE) ||                       \
     ((x) == RCC_MCO_SRC_SYSCLK) || ((x) == RCC_MCO_SRC_HSI) ||                    \
     ((x) == RCC_MCO_SRC_HSE) || ((x) == RCC_MCO_SRC_PLL_DIV2) ||                  \
     ((x) == RCC_MCO_SRC_PLL))
#define RCC_MCO_DIV_VALID(x)                                                       \
    (((x) == RCC_MCO_DIV1) || ((x) == RCC_MCO_DIV2) || ((x) == RCC_MCO_DIV4) ||    \
     ((x) == RCC_MCO_DIV8) || ((x) == RCC_MCO_DIV16) || ((x) == RCC_MCO_DIV32) ||  \
     ((x) == RCC_MCO_DIV64) || ((x) == RCC_MCO_DIV128))
#define RCC_USART1_CLK_VALID(x)                                                    \
    (((x) == RCC_USART1_CLK_PCLK) || ((x) == RCC_USART1_CLK_SYSCLK) ||             \
     ((x) == RCC_USART1_CLK_LSE) || ((x) == RCC_USART1_CLK_HSI))
#define RCC_I2C1_CLK_VALID(x)                                                      \
    (((x) == RCC_I2C1_CLK_HSI) || ((x) == RCC_I2C1_CLK_SYSCLK))
#define RCC_FLAG_VALID(x)                                                          \
    (((x) == RCC_FLAG_HSIRDY) || ((x) == RCC_FLAG_HSERDY) ||                       \
     ((x) == RCC_FLAG_PLLRDY) || ((x) == RCC_FLAG_LSERDY) ||                       \
     ((x) == RCC_FLAG_LSIRDY) || ((x) == RCC_FLAG_HSI14RDY) ||                     \
     ((x) == RCC_FLAG_OBLRST) || ((x) == RCC_FLAG_PINRST) ||                       \
     ((x) == RCC_FLAG_PORRST) || ((x) == RCC_FLAG_SFTRST) ||                       \
     ((x) == RCC_FLAG_IWDGRST) || ((x) == RCC_FLAG_WWDGRST) ||                     \
     ((x) == RCC_FLAG_LPWRRST) || ((x) == RCC_FLAG_V18PWRRST))

/* AHB peripheral clock enable / reset bitmasks (combinable with '|') */
#define RCC_AHB_DMA1          MH_BIT(0U)
#define RCC_AHB_SRAM          MH_BIT(2U)
#define RCC_AHB_FLITF         MH_BIT(4U)
#define RCC_AHB_CRC           MH_BIT(6U)
#define RCC_AHB_GPIOA         MH_BIT(17U)
#define RCC_AHB_GPIOB         MH_BIT(18U)
#define RCC_AHB_GPIOC         MH_BIT(19U)
#define RCC_AHB_GPIOD         MH_BIT(20U)
#define RCC_AHB_GPIOF         MH_BIT(22U)
typedef uint32_t rcc_ahb_periph_mask_t;

/* APB2 peripheral clock enable / reset bitmasks (combinable with '|') */
#define RCC_APB2_SYSCFG       MH_BIT(0U)
#define RCC_APB2_ADC1         MH_BIT(9U)
#define RCC_APB2_TIM1         MH_BIT(11U)
#define RCC_APB2_SPI1         MH_BIT(12U)
#define RCC_APB2_USART1       MH_BIT(14U)
#define RCC_APB2_TIM16        MH_BIT(17U)
#define RCC_APB2_TIM17        MH_BIT(18U)
#define RCC_APB2_DBGMCU       MH_BIT(22U)
typedef uint32_t rcc_apb2_periph_mask_t;

/* APB1 peripheral clock enable / reset bitmasks (combinable with '|') */
#define RCC_APB1_TIM3         MH_BIT(1U)
#define RCC_APB1_TIM14        MH_BIT(8U)
#define RCC_APB1_WWDG         MH_BIT(11U)
#define RCC_APB1_SPI2         MH_BIT(14U)
#define RCC_APB1_USART2       MH_BIT(17U)
#define RCC_APB1_I2C1         MH_BIT(21U)
#define RCC_APB1_I2C2         MH_BIT(22U)
#define RCC_APB1_PWR          MH_BIT(28U)
typedef uint32_t rcc_apb1_periph_mask_t;

/* RCC status flags (single-bit masks) */
#define RCC_FLAG_HSIRDY       MH_BIT(0U)
#define RCC_FLAG_HSERDY       MH_BIT(1U)
#define RCC_FLAG_PLLRDY       MH_BIT(2U)
#define RCC_FLAG_LSERDY       MH_BIT(3U)
#define RCC_FLAG_LSIRDY       MH_BIT(4U)
#define RCC_FLAG_HSI14RDY     MH_BIT(5U)
#define RCC_FLAG_OBLRST       MH_BIT(6U)
#define RCC_FLAG_PINRST       MH_BIT(7U)
#define RCC_FLAG_PORRST       MH_BIT(8U)
#define RCC_FLAG_SFTRST       MH_BIT(9U)
#define RCC_FLAG_IWDGRST      MH_BIT(10U)
#define RCC_FLAG_WWDGRST      MH_BIT(11U)
#define RCC_FLAG_LPWRRST      MH_BIT(12U)
#define RCC_FLAG_V18PWRRST    MH_BIT(13U)
typedef uint32_t rcc_flag_t;

/**
 * @brief System clock source selection.
 */
typedef enum {
    RCC_SYSCLK_SRC_HSI = 0U, /*!< Internal 8 MHz RC oscillator */
    RCC_SYSCLK_SRC_HSE = 1U, /*!< External high-speed oscillator */
    RCC_SYSCLK_SRC_PLL = 2U  /*!< Phase-locked loop output */
} rcc_sysclk_src_t;

/**
 * @brief PLL input clock source selection.
 */
typedef enum {
    RCC_PLL_SRC_HSI_DIV2 = 0U, /*!< HSI divided by 2 */
    RCC_PLL_SRC_HSI      = 1U, /*!< HSI directly */
    RCC_PLL_SRC_HSE      = 2U  /*!< HSE divided by PREDIV */
} rcc_pll_src_t;

/**
 * @brief AHB (HCLK) prescaler selection.
 */
typedef enum {
    RCC_HCLK_DIV1   = 0x0U,
    RCC_HCLK_DIV2   = 0x8U,
    RCC_HCLK_DIV4   = 0x9U,
    RCC_HCLK_DIV8   = 0xAU,
    RCC_HCLK_DIV16  = 0xBU,
    RCC_HCLK_DIV64  = 0xCU,
    RCC_HCLK_DIV128 = 0xDU,
    RCC_HCLK_DIV256 = 0xEU,
    RCC_HCLK_DIV512 = 0xFU
} rcc_hclk_div_t;

/**
 * @brief APB (PCLK) prescaler selection.
 */
typedef enum {
    RCC_PCLK_DIV1  = 0x0U,
    RCC_PCLK_DIV2  = 0x4U,
    RCC_PCLK_DIV4  = 0x5U,
    RCC_PCLK_DIV8  = 0x6U,
    RCC_PCLK_DIV16 = 0x7U
} rcc_pclk_div_t;

/**
 * @brief RTC clock source selection.
 */
typedef enum {
    RCC_RTC_SRC_NONE      = 0U,
    RCC_RTC_SRC_LSE       = 1U,
    RCC_RTC_SRC_LSI       = 2U,
    RCC_RTC_SRC_HSE_DIV32 = 3U
} rcc_rtc_src_t;

/**
 * @brief MCO output clock source selection.
 */
typedef enum {
    RCC_MCO_SRC_NONE     = 0U,
    RCC_MCO_SRC_HSI14    = 1U,
    RCC_MCO_SRC_LSI      = 2U,
    RCC_MCO_SRC_LSE      = 3U,
    RCC_MCO_SRC_SYSCLK   = 4U,
    RCC_MCO_SRC_HSI      = 5U,
    RCC_MCO_SRC_HSE      = 6U,
    RCC_MCO_SRC_PLL_DIV2 = 7U,
    RCC_MCO_SRC_PLL      = 8U
} rcc_mco_src_t;

/**
 * @brief MCO output prescaler selection.
 */
typedef enum {
    RCC_MCO_DIV1   = 0U,
    RCC_MCO_DIV2   = 1U,
    RCC_MCO_DIV4   = 2U,
    RCC_MCO_DIV8   = 3U,
    RCC_MCO_DIV16  = 4U,
    RCC_MCO_DIV32  = 5U,
    RCC_MCO_DIV64  = 6U,
    RCC_MCO_DIV128 = 7U
} rcc_mco_div_t;

/**
 * @brief USART1 clock source selection.
 */
typedef enum {
    RCC_USART1_CLK_PCLK   = 0U,
    RCC_USART1_CLK_SYSCLK = 1U,
    RCC_USART1_CLK_LSE    = 2U,
    RCC_USART1_CLK_HSI    = 3U
} rcc_usart1_clk_t;

/**
 * @brief I2C1 clock source selection.
 */
typedef enum {
    RCC_I2C1_CLK_HSI    = 0U,
    RCC_I2C1_CLK_SYSCLK = 1U
} rcc_i2c1_clk_t;

/**
 * @brief Active clock frequencies structure (Hz).
 */
typedef struct {
    uint32_t sysclk;    /*!< System clock frequency (Hz) */
    uint32_t hclk;      /*!< AHB clock frequency (Hz) */
    uint32_t pclk;      /*!< APB clock frequency (Hz) */
    uint32_t adcclk;    /*!< ADC clock frequency (Hz) */
    uint32_t i2c1clk;   /*!< I2C1 clock frequency (Hz) */
    uint32_t usart1clk; /*!< USART1 clock frequency (Hz) */
} rcc_clocks_t;

/**
 * @brief  Reset RCC clock configuration registers to their default state.
 */
void rcc_deinit(void);

/**
 * @brief  Enable the internal high-speed oscillator (HSI).
 */
void rcc_hsi_enable(void);

/**
 * @brief  Disable the internal high-speed oscillator (HSI).
 */
void rcc_hsi_disable(void);

/**
 * @brief  Enable the internal 14 MHz ADC oscillator (HSI14).
 */
void rcc_hsi14_enable(void);

/**
 * @brief  Disable the internal 14 MHz ADC oscillator (HSI14).
 */
void rcc_hsi14_disable(void);

/**
 * @brief  Enable the external high-speed crystal oscillator (HSE).
 */
void rcc_hse_enable(void);

/**
 * @brief  Disable the external high-speed oscillator (HSE).
 */
void rcc_hse_disable(void);

/**
 * @brief  Enable HSE in external clock bypass mode.
 */
void rcc_hse_bypass_enable(void);

/**
 * @brief  Enable the internal low-speed oscillator (LSI).
 */
void rcc_lsi_enable(void);

/**
 * @brief  Disable the internal low-speed oscillator (LSI).
 */
void rcc_lsi_disable(void);

/**
 * @brief  Enable the external low-speed crystal oscillator (LSE).
 */
void rcc_lse_enable(void);

/**
 * @brief  Disable the external low-speed oscillator (LSE).
 */
void rcc_lse_disable(void);

/**
 * @brief  Enable LSE in external clock bypass mode.
 */
void rcc_lse_bypass_enable(void);

/**
 * @brief  Configure the HSE PREDIV divider before PLL input.
 * @param  div  Division factor (1..16).
 */
void rcc_prediv_set(uint8_t div);

/**
 * @brief  Configure the PLL clock source and multiplication factor.
 * @param  source  PLL input source (rcc_pll_src_t).
 * @param  mul     Multiplication factor (2..32).
 */
void rcc_pll_config(rcc_pll_src_t source, uint8_t mul);

/**
 * @brief  Enable the main PLL.
 */
void rcc_pll_enable(void);

/**
 * @brief  Disable the main PLL.
 */
void rcc_pll_disable(void);

/**
 * @brief  Switch the system clock (SYSCLK) source and wait until active.
 * @param  source  Target system clock source (rcc_sysclk_src_t).
 */
void rcc_sysclk_source_set(rcc_sysclk_src_t source);

/**
 * @brief  Get the currently active system clock source.
 * @retval Active rcc_sysclk_src_t value.
 */
rcc_sysclk_src_t rcc_sysclk_source_get(void);

/**
 * @brief  Configure the AHB (HCLK) clock prescaler.
 * @param  div  AHB divider (rcc_hclk_div_t).
 */
void rcc_hclk_prescaler_set(rcc_hclk_div_t div);

/**
 * @brief  Configure the APB (PCLK) clock prescaler.
 * @param  div  APB divider (rcc_pclk_div_t).
 */
void rcc_pclk_prescaler_set(rcc_pclk_div_t div);

/**
 * @brief  Select the USART1 kernel clock source.
 * @param  source  USART1 clock source (rcc_usart1_clk_t).
 */
void rcc_usart1_clock_source_set(rcc_usart1_clk_t source);

/**
 * @brief  Select the I2C1 kernel clock source.
 * @param  source  I2C1 clock source (rcc_i2c1_clk_t).
 */
void rcc_i2c1_clock_source_set(rcc_i2c1_clk_t source);

/**
 * @brief  Configure the MCO clock output source and prescaler.
 * @param  source  MCO source (rcc_mco_src_t).
 * @param  div     MCO prescaler (rcc_mco_div_t).
 */
void rcc_mco_config(rcc_mco_src_t source, rcc_mco_div_t div);

/**
 * @brief  Select the RTC clock source in the backup domain.
 * @param  source  RTC clock source (rcc_rtc_src_t).
 */
void rcc_rtc_clock_source_set(rcc_rtc_src_t source);

/**
 * @brief  Enable the RTC clock.
 */
void rcc_rtc_clock_enable(void);

/**
 * @brief  Disable the RTC clock.
 */
void rcc_rtc_clock_disable(void);

/**
 * @brief  Assert the backup domain software reset.
 */
void rcc_backup_reset_enable(void);

/**
 * @brief  Release the backup domain software reset.
 */
void rcc_backup_reset_disable(void);

/**
 * @brief  Enable clock(s) for AHB peripheral(s).
 * @param  periph  Bitmask of RCC_AHB_* (rcc_ahb_periph_mask_t).
 */
void rcc_ahb_clock_enable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Disable clock(s) for AHB peripheral(s).
 * @param  periph  Bitmask of RCC_AHB_* (rcc_ahb_periph_mask_t).
 */
void rcc_ahb_clock_disable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Enable clock(s) for APB1 peripheral(s).
 * @param  periph  Bitmask of RCC_APB1_* (rcc_apb1_periph_mask_t).
 */
void rcc_apb1_clock_enable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Disable clock(s) for APB1 peripheral(s).
 * @param  periph  Bitmask of RCC_APB1_* (rcc_apb1_periph_mask_t).
 */
void rcc_apb1_clock_disable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Enable clock(s) for APB2 peripheral(s).
 * @param  periph  Bitmask of RCC_APB2_* (rcc_apb2_periph_mask_t).
 */
void rcc_apb2_clock_enable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Disable clock(s) for APB2 peripheral(s).
 * @param  periph  Bitmask of RCC_APB2_* (rcc_apb2_periph_mask_t).
 */
void rcc_apb2_clock_disable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Assert reset for AHB peripheral(s).
 * @param  periph  Bitmask of RCC_AHB_* (rcc_ahb_periph_mask_t).
 */
void rcc_ahb_reset_enable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Release reset for AHB peripheral(s).
 * @param  periph  Bitmask of RCC_AHB_* (rcc_ahb_periph_mask_t).
 */
void rcc_ahb_reset_disable(rcc_ahb_periph_mask_t periph);

/**
 * @brief  Assert reset for APB1 peripheral(s).
 * @param  periph  Bitmask of RCC_APB1_* (rcc_apb1_periph_mask_t).
 */
void rcc_apb1_reset_enable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Release reset for APB1 peripheral(s).
 * @param  periph  Bitmask of RCC_APB1_* (rcc_apb1_periph_mask_t).
 */
void rcc_apb1_reset_disable(rcc_apb1_periph_mask_t periph);

/**
 * @brief  Assert reset for APB2 peripheral(s).
 * @param  periph  Bitmask of RCC_APB2_* (rcc_apb2_periph_mask_t).
 */
void rcc_apb2_reset_enable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Release reset for APB2 peripheral(s).
 * @param  periph  Bitmask of RCC_APB2_* (rcc_apb2_periph_mask_t).
 */
void rcc_apb2_reset_disable(rcc_apb2_periph_mask_t periph);

/**
 * @brief  Query an RCC oscillator ready or reset status flag.
 * @param  flag  Single flag mask (rcc_flag_t: RCC_FLAG_*).
 * @retval true if set, false otherwise.
 */
bool rcc_flag_get(rcc_flag_t flag);

/**
 * @brief  Poll an RCC status flag until it matches the expected state.
 * @param  flag   Single flag mask (rcc_flag_t: RCC_FLAG_*).
 * @param  state  Expected flag state (true = set, false = cleared).
 */
void rcc_flag_wait(rcc_flag_t flag, bool state);

/**
 * @brief  Clear all RCC reset reason flags.
 */
void rcc_reset_flags_clear(void);

/**
 * @brief  Compute and return active system and peripheral bus clock frequencies.
 * @param  clocks  Pointer to an rcc_clocks_t structure to populate.
 */
void rcc_clocks_get(rcc_clocks_t *clocks);

typedef uint32_t rcc_it_mask_t;
#define RCC_IT_LSI_READY   MH_BIT(0U)
#define RCC_IT_LSE_READY   MH_BIT(1U)
#define RCC_IT_HSI_READY   MH_BIT(2U)
#define RCC_IT_HSE_READY   MH_BIT(3U)
#define RCC_IT_PLL_READY   MH_BIT(4U)
#define RCC_IT_HSI14_READY MH_BIT(5U)
#define RCC_IT_CSS         MH_BIT(7U)
#define RCC_IT_READY_MASK  (RCC_IT_LSI_READY | RCC_IT_LSE_READY | RCC_IT_HSI_READY | \
                            RCC_IT_HSE_READY | RCC_IT_PLL_READY | RCC_IT_HSI14_READY)
#define RCC_IT_READY_VALID(x) (((x) != 0U) && (((x) & ~RCC_IT_READY_MASK) == 0U))
#define RCC_IT_MASK_VALID(x) (((x) != 0U) && (((x) & ~(RCC_IT_READY_MASK | RCC_IT_CSS)) == 0U))

typedef enum {
    RCC_ADC_CLK_HSI14 = 0U,
    RCC_ADC_CLK_PCLK_DIV2 = 1U,
    RCC_ADC_CLK_PCLK_DIV4 = 2U,
    RCC_ADC_CLK_PCLK_DIV8 = 3U
} rcc_adc_clk_t;

/** @brief Enable automatic ADC requests for HSI14. */
void rcc_hsi14_adc_request_enable(void);

/** @brief Disable automatic ADC requests for HSI14. */
void rcc_hsi14_adc_request_disable(void);

/** @brief Configure the HSE clock security system. */
void rcc_clock_security_set(bool enable);

/** @brief Enable or disable selected oscillator-ready interrupts. */
void rcc_it_enable_set(rcc_it_mask_t interrupts, bool enable);

/** @brief Read the selected oscillator-ready or clock security interrupt flags. */
bool rcc_it_flag_get(rcc_it_mask_t interrupts);

/** @brief Clear selected RCC interrupt flags without modifying interrupt enables. */
void rcc_it_flag_clear(rcc_it_mask_t interrupts);

/** @brief Configure the ADC source and divider with the ADC bus clock enabled and ADC disabled. */
void rcc_adc_clock_config(rcc_adc_clk_t clock);

/** @brief Set the HSI oscillator trim. */
void rcc_hsi_trim_set(uint8_t trim);

/** @brief Set the HSI14 oscillator trim. */
void rcc_hsi14_trim_set(uint8_t trim);

typedef enum {
    RCC_LSE_DRIVE_LOW = 0U,
    RCC_LSE_DRIVE_MEDIUM_LOW = 1U,
    RCC_LSE_DRIVE_MEDIUM_HIGH = 2U,
    RCC_LSE_DRIVE_HIGH = 3U
} rcc_lse_drive_t;

/** @brief Select LSE drive strength before startup. */
void rcc_lse_drive_set(rcc_lse_drive_t drive);

/**
 * @brief Wait for the HSE oscillator to become ready with a bounded timeout.
 * @retval MH_OK           HSE is ready.
 * @retval MH_ERR_TIMEOUT  Timed out before HSERDY asserted.
 */
mh_status_t rcc_hse_startup_wait(void);


#ifdef __cplusplus
}
#endif

#endif /* MH2030B_RCC_H */
