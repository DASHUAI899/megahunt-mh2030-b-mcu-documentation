/**
 * @file    mh2030b_rcc.c
 * @brief   RCC peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_rcc.h"

#define RCC_PLL_MUL_MIN      (2U)
#define RCC_PLL_MUL_LOW_MAX  (16U)
#define RCC_PLL_MUL_MAX      (32U)

static const uint8_t s_ahb_presc_table[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

static const uint8_t s_apb_presc_table[8] = {
    0U, 0U, 0U, 0U, 1U, 2U, 3U, 4U
};

void rcc_deinit(void)
{
    MH_REG_SET(RCC->cr, RCC_CR_HSION_MASK);
    RCC->cfgr &= RCC_CFGR_RESET_KEEP_MASK;
    MH_REG_CLR(RCC->cr, RCC_CR_HSEON_MASK | RCC_CR_CSSON_MASK | RCC_CR_PLLON_MASK);
    MH_REG_CLR(RCC->cr, RCC_CR_HSEBYP_MASK);
    MH_REG_CLR(RCC->cfgr, RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLXTPRE_MASK | RCC_CFGR_PLLMUL_MASK);
    MH_REG_CLR(RCC->cfgr2, RCC_CFGR2_PREDIV_MASK);
    RCC->cfgr3 &= RCC_CFGR3_RESET_KEEP_MASK;
    MH_REG_CLR(RCC->cr2, RCC_CR2_HSI14ON_MASK);
    RCC->cir = 0x00000000UL;
}

void rcc_hsi_enable(void)
{
    MH_REG_SET(RCC->cr, RCC_CR_HSION_MASK);
}

void rcc_hsi_disable(void)
{
    MH_REG_CLR(RCC->cr, RCC_CR_HSION_MASK);
}

void rcc_hsi14_enable(void)
{
    MH_REG_SET(RCC->cr2, RCC_CR2_HSI14ON_MASK);
}

void rcc_hsi14_disable(void)
{
    MH_REG_CLR(RCC->cr2, RCC_CR2_HSI14ON_MASK);
}

void rcc_hse_enable(void)
{
    MH_REG_CLR(RCC->cr, RCC_CR_HSEBYP_MASK);
    MH_REG_SET(RCC->cr, RCC_CR_HSEON_MASK);
}

void rcc_hse_disable(void)
{
    MH_REG_CLR(RCC->cr, RCC_CR_HSEON_MASK | RCC_CR_HSEBYP_MASK);
}

void rcc_hse_bypass_enable(void)
{
    MH_REG_SET(RCC->cr, RCC_CR_HSEBYP_MASK | RCC_CR_HSEON_MASK);
}

void rcc_lsi_enable(void)
{
    MH_REG_SET(RCC->csr, RCC_CSR_LSION_MASK);
}

void rcc_lsi_disable(void)
{
    MH_REG_CLR(RCC->csr, RCC_CSR_LSION_MASK);
}

void rcc_lse_enable(void)
{
    MH_REG_CLR(RCC->bdcr, RCC_BDCR_LSEBYP_MASK);
    MH_REG_SET(RCC->bdcr, RCC_BDCR_LSEON_MASK);
}

void rcc_lse_disable(void)
{
    MH_REG_CLR(RCC->bdcr, RCC_BDCR_LSEON_MASK | RCC_BDCR_LSEBYP_MASK);
}

void rcc_lse_bypass_enable(void)
{
    MH_REG_SET(RCC->bdcr, RCC_BDCR_LSEBYP_MASK | RCC_BDCR_LSEON_MASK);
}

void rcc_prediv_set(uint8_t div)
{
    uint32_t enc;

    MH_ASSERT(RCC_PREDIV_VALID(div));

    enc = RCC_PREDIV_VALID(div) ? (uint32_t)(div - 1U) : 0UL;
    MH_REG_MOD(RCC->cfgr2, RCC_CFGR2_PREDIV_MASK,
               MH_FIELD_PREP(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, enc));
}

void rcc_pll_config(rcc_pll_src_t source, uint8_t mul)
{
    uint32_t mul_enc;
    uint32_t src_bits;

    MH_ASSERT(RCC_PLL_SRC_VALID(source));
    MH_ASSERT(RCC_PLL_MUL_VALID(mul));

    if (mul < RCC_PLL_MUL_MIN) {
        mul = RCC_PLL_MUL_MIN;
    } else if (mul > RCC_PLL_MUL_MAX) {
        mul = RCC_PLL_MUL_MAX;
    }

    mul_enc  = (mul <= RCC_PLL_MUL_LOW_MAX) ? (uint32_t)(mul - 2U) : (uint32_t)(mul - 1U);
    src_bits = MH_FIELD_PREP(RCC_CFGR_PLLSRC_MASK, RCC_CFGR_PLLSRC_POS, source);

    MH_REG_MOD(RCC->cfgr,
               RCC_CFGR_PLLSRC_MASK | RCC_CFGR_PLLXTPRE_MASK | RCC_CFGR_PLLMUL_MASK,
               src_bits | MH_FIELD_PREP(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, mul_enc));
}

void rcc_pll_enable(void)
{
    MH_REG_SET(RCC->cr, RCC_CR_PLLON_MASK);
}

void rcc_pll_disable(void)
{
    MH_REG_CLR(RCC->cr, RCC_CR_PLLON_MASK);
}

void rcc_sysclk_source_set(rcc_sysclk_src_t source)
{
    MH_ASSERT(RCC_SYSCLK_SRC_VALID(source));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_SW_MASK,
               MH_FIELD_PREP(RCC_CFGR_SW_MASK, RCC_CFGR_SW_POS, source));
    while (MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr) != (uint32_t)source) {
    }
}

rcc_sysclk_src_t rcc_sysclk_source_get(void)
{
    return (rcc_sysclk_src_t)MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
}

void rcc_hclk_prescaler_set(rcc_hclk_div_t div)
{
    MH_ASSERT(RCC_HCLK_DIV_VALID(div));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_HPRE_MASK,
               MH_FIELD_PREP(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, div));
}

void rcc_pclk_prescaler_set(rcc_pclk_div_t div)
{
    MH_ASSERT(RCC_PCLK_DIV_VALID(div));

    MH_REG_MOD(RCC->cfgr, RCC_CFGR_PPRE_MASK,
               MH_FIELD_PREP(RCC_CFGR_PPRE_MASK, RCC_CFGR_PPRE_POS, div));
}

void rcc_usart1_clock_source_set(rcc_usart1_clk_t source)
{
    MH_ASSERT(RCC_USART1_CLK_VALID(source));

    MH_REG_MOD(RCC->cfgr3, RCC_CFGR3_USART1SW_MASK,
               MH_FIELD_PREP(RCC_CFGR3_USART1SW_MASK, RCC_CFGR3_USART1SW_POS, source));
}

void rcc_i2c1_clock_source_set(rcc_i2c1_clk_t source)
{
    MH_ASSERT(RCC_I2C1_CLK_VALID(source));

    if (source == RCC_I2C1_CLK_SYSCLK) {
        MH_REG_SET(RCC->cfgr3, RCC_CFGR3_I2C1SW_MASK);
    } else {
        MH_REG_CLR(RCC->cfgr3, RCC_CFGR3_I2C1SW_MASK);
    }
}

void rcc_mco_config(rcc_mco_src_t source, rcc_mco_div_t div)
{
    uint32_t mco_sel;
    uint32_t pllnodiv;

    MH_ASSERT(RCC_MCO_SRC_VALID(source));
    MH_ASSERT(RCC_MCO_DIV_VALID(div));

    if (source == RCC_MCO_SRC_PLL) {
        mco_sel  = (uint32_t)RCC_MCO_SRC_PLL_DIV2;
        pllnodiv = RCC_CFGR_PLLNODIV_MASK;
    } else {
        mco_sel  = (uint32_t)source;
        pllnodiv = 0UL;
    }

    MH_REG_MOD(RCC->cfgr,
               RCC_CFGR_MCO_MASK | RCC_CFGR_MCOPRE_MASK | RCC_CFGR_PLLNODIV_MASK,
               MH_FIELD_PREP(RCC_CFGR_MCO_MASK, RCC_CFGR_MCO_POS, mco_sel) |
               MH_FIELD_PREP(RCC_CFGR_MCOPRE_MASK, RCC_CFGR_MCOPRE_POS, div) |
               pllnodiv);
}

void rcc_rtc_clock_source_set(rcc_rtc_src_t source)
{
    MH_ASSERT(RCC_RTC_SRC_VALID(source));

    MH_REG_MOD(RCC->bdcr, RCC_BDCR_RTCSEL_MASK,
               MH_FIELD_PREP(RCC_BDCR_RTCSEL_MASK, RCC_BDCR_RTCSEL_POS, source));
}

void rcc_rtc_clock_enable(void)
{
    MH_REG_SET(RCC->bdcr, RCC_BDCR_RTCEN_MASK);
}

void rcc_rtc_clock_disable(void)
{
    MH_REG_CLR(RCC->bdcr, RCC_BDCR_RTCEN_MASK);
}

void rcc_backup_reset_enable(void)
{
    MH_REG_SET(RCC->bdcr, RCC_BDCR_BDRST_MASK);
}

void rcc_backup_reset_disable(void)
{
    MH_REG_CLR(RCC->bdcr, RCC_BDCR_BDRST_MASK);
}

void rcc_ahb_clock_enable(rcc_ahb_periph_mask_t periph)
{
    MH_REG_SET(RCC->ahbenr, periph);
}

void rcc_ahb_clock_disable(rcc_ahb_periph_mask_t periph)
{
    MH_REG_CLR(RCC->ahbenr, periph);
}

void rcc_apb1_clock_enable(rcc_apb1_periph_mask_t periph)
{
    MH_REG_SET(RCC->apb1enr, periph);
}

void rcc_apb1_clock_disable(rcc_apb1_periph_mask_t periph)
{
    MH_REG_CLR(RCC->apb1enr, periph);
}

void rcc_apb2_clock_enable(rcc_apb2_periph_mask_t periph)
{
    MH_REG_SET(RCC->apb2enr, periph);
}

void rcc_apb2_clock_disable(rcc_apb2_periph_mask_t periph)
{
    MH_REG_CLR(RCC->apb2enr, periph);
}

void rcc_ahb_reset_enable(rcc_ahb_periph_mask_t periph)
{
    MH_REG_SET(RCC->ahbrstr, periph);
}

void rcc_ahb_reset_disable(rcc_ahb_periph_mask_t periph)
{
    MH_REG_CLR(RCC->ahbrstr, periph);
}

void rcc_apb1_reset_enable(rcc_apb1_periph_mask_t periph)
{
    MH_REG_SET(RCC->apb1rstr, periph);
}

void rcc_apb1_reset_disable(rcc_apb1_periph_mask_t periph)
{
    MH_REG_CLR(RCC->apb1rstr, periph);
}

void rcc_apb2_reset_enable(rcc_apb2_periph_mask_t periph)
{
    MH_REG_SET(RCC->apb2rstr, periph);
}

void rcc_apb2_reset_disable(rcc_apb2_periph_mask_t periph)
{
    MH_REG_CLR(RCC->apb2rstr, periph);
}

bool rcc_flag_get(rcc_flag_t flag)
{
    MH_ASSERT(RCC_FLAG_VALID(flag));

    if ((flag & RCC_FLAG_HSIRDY) != 0UL) {
        return (RCC->cr & RCC_CR_HSIRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_HSERDY) != 0UL) {
        return (RCC->cr & RCC_CR_HSERDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PLLRDY) != 0UL) {
        return (RCC->cr & RCC_CR_PLLRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LSERDY) != 0UL) {
        return (RCC->bdcr & RCC_BDCR_LSERDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LSIRDY) != 0UL) {
        return (RCC->csr & RCC_CSR_LSIRDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_HSI14RDY) != 0UL) {
        return (RCC->cr2 & RCC_CR2_HSI14RDY_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_OBLRST) != 0UL) {
        return (RCC->csr & RCC_CSR_OBLRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PINRST) != 0UL) {
        return (RCC->csr & RCC_CSR_PINRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_PORRST) != 0UL) {
        return (RCC->csr & RCC_CSR_PORRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_SFTRST) != 0UL) {
        return (RCC->csr & RCC_CSR_SFTRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_IWDGRST) != 0UL) {
        return (RCC->csr & RCC_CSR_IWDGRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_WWDGRST) != 0UL) {
        return (RCC->csr & RCC_CSR_WWDGRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_LPWRRST) != 0UL) {
        return (RCC->csr & RCC_CSR_LPWRRSTF_MASK) != 0UL;
    }
    if ((flag & RCC_FLAG_V18PWRRST) != 0UL) {
        return (RCC->csr & RCC_CSR_V18PWRRSTF_MASK) != 0UL;
    }
    return false;
}

void rcc_flag_wait(rcc_flag_t flag, bool state)
{
    MH_ASSERT(RCC_FLAG_VALID(flag));

    while (rcc_flag_get(flag) != state) {
    }
}

void rcc_reset_flags_clear(void)
{
    MH_REG_SET(RCC->csr, RCC_CSR_RMVF_MASK);
}

void rcc_clocks_get(rcc_clocks_t *clocks)
{
    uint32_t sws;
    uint32_t hpre_idx;
    uint32_t ppre_idx;
    uint32_t usart1_sw;

    MH_ASSERT(clocks != NULL);

    if (clocks == NULL) {
        return;
    }

    sws = MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
    switch (sws) {
    case RCC_CFGR_SWS_HSI:
        clocks->sysclk = HSI_VALUE;
        break;
    case RCC_CFGR_SWS_HSE:
        clocks->sysclk = HSE_VALUE;
        break;
    case RCC_CFGR_SWS_PLL:
    {
        uint32_t pll_raw = MH_FIELD_GET(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, RCC->cfgr);
        uint32_t pll_mul = ((pll_raw & RCC_CFGR_PLLMUL_HIGH_BIT) != 0UL) ? (pll_raw + 1UL)
                                                                          : (pll_raw + 2UL);
        uint32_t pll_src = RCC->cfgr & RCC_CFGR_PLLSRC_MASK;

        if (pll_src == RCC_CFGR_PLLSRC_HSI_DIV2) {
            clocks->sysclk = (HSI_VALUE >> 1U) * pll_mul;
        } else if (pll_src == RCC_CFGR_PLLSRC_HSI) {
            clocks->sysclk = HSI_VALUE * pll_mul;
        } else {
            uint32_t prediv = MH_FIELD_GET(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, RCC->cfgr2) + 1UL;
            clocks->sysclk  = (HSE_VALUE / prediv) * pll_mul;
        }
        break;
    }
    default:
        clocks->sysclk = HSI_VALUE;
        break;
    }

    hpre_idx     = MH_FIELD_GET(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, RCC->cfgr);
    clocks->hclk = clocks->sysclk >> s_ahb_presc_table[hpre_idx];

    ppre_idx     = MH_FIELD_GET(RCC_CFGR_PPRE_MASK, RCC_CFGR_PPRE_POS, RCC->cfgr);
    clocks->pclk = clocks->hclk >> s_apb_presc_table[ppre_idx];

    if ((RCC->cfgr3 & RCC_CFGR3_ADCSW_MASK) == 0UL) {
        clocks->adcclk = HSI14_VALUE;
    } else if ((RCC->apb2enr & RCC_APB2_ADC1) != 0UL) {
        uint32_t mode = MH_FIELD_GET(ADC_CFGR2_CKMODE_MASK, ADC_CFGR2_CKMODE_POS, ADC1->cfgr2);
        clocks->adcclk = clocks->pclk >> mode;
    } else {
        clocks->adcclk = clocks->pclk >> (((RCC->cfgr & RCC_CFGR_ADCPRE_MASK) == 0UL) ? 1U : 2U);
    }

    clocks->i2c1clk = ((RCC->cfgr3 & RCC_CFGR3_I2C1SW_MASK) != 0UL) ? clocks->sysclk : HSI_VALUE;

    usart1_sw = MH_FIELD_GET(RCC_CFGR3_USART1SW_MASK, RCC_CFGR3_USART1SW_POS, RCC->cfgr3);
    switch (usart1_sw) {
    case RCC_USART1_CLK_SYSCLK:
        clocks->usart1clk = clocks->sysclk;
        break;
    case RCC_USART1_CLK_LSE:
        clocks->usart1clk = LSE_VALUE;
        break;
    case RCC_USART1_CLK_HSI:
        clocks->usart1clk = HSI_VALUE;
        break;
    default:
        clocks->usart1clk = clocks->pclk;
        break;
    }
}

void rcc_hsi14_adc_request_enable(void)
{
    MH_REG_CLR(RCC->cr2, RCC_CR2_HSI14DIS_MASK);
}

void rcc_hsi14_adc_request_disable(void)
{
    MH_REG_SET(RCC->cr2, RCC_CR2_HSI14DIS_MASK);
}

void rcc_clock_security_set(bool enable)
{
    MH_REG_MOD(RCC->cr, RCC_CR_CSSON_MASK, enable ? RCC_CR_CSSON_MASK : 0UL);
}

void rcc_it_enable_set(rcc_it_mask_t interrupts, bool enable)
{
    MH_ASSERT(RCC_IT_READY_VALID(interrupts));
    const uint32_t mask = (interrupts & RCC_IT_READY_MASK) << RCC_CIR_READY_IE_POS;
    const uint32_t enables = RCC->cir & (RCC_IT_READY_MASK << RCC_CIR_READY_IE_POS);
    RCC->cir = enable ? (enables | mask) : (enables & ~mask);
}

bool rcc_it_flag_get(rcc_it_mask_t interrupts)
{
    MH_ASSERT(RCC_IT_MASK_VALID(interrupts));
    return (RCC->cir & interrupts) != 0UL;
}

void rcc_it_flag_clear(rcc_it_mask_t interrupts)
{
    MH_ASSERT(RCC_IT_MASK_VALID(interrupts));
    const uint32_t enables = RCC->cir & (RCC_IT_READY_MASK << RCC_CIR_READY_IE_POS);
    RCC->cir = enables | ((interrupts & (RCC_IT_READY_MASK | RCC_IT_CSS)) << RCC_CIR_CLEAR_POS);
}

void rcc_adc_clock_config(rcc_adc_clk_t clock)
{
    MH_ASSERT((uint32_t)clock <= RCC_ADC_CLK_PCLK_DIV8);
    MH_ASSERT((RCC->apb2enr & RCC_APB2_ADC1) != 0UL);
    MH_ASSERT((ADC1->cr & ADC_CR_ADEN_MASK) == 0UL);
    if (((uint32_t)clock <= RCC_ADC_CLK_PCLK_DIV8) &&
        ((RCC->apb2enr & RCC_APB2_ADC1) != 0UL) && ((ADC1->cr & ADC_CR_ADEN_MASK) == 0UL)) {
        MH_REG_MOD(RCC->cfgr3, RCC_CFGR3_ADCSW_MASK,
                   clock == RCC_ADC_CLK_HSI14 ? 0UL : RCC_CFGR3_ADCSW_MASK);
        MH_REG_MOD(ADC1->cfgr2, ADC_CFGR2_CKMODE_MASK,
                   MH_FIELD_PREP(ADC_CFGR2_CKMODE_MASK, ADC_CFGR2_CKMODE_POS, clock));
    }
}

void rcc_hsi_trim_set(uint8_t trim)
{
    MH_ASSERT(trim <= (RCC_CR_HSITRIM_MASK >> RCC_CR_HSITRIM_POS));
    MH_REG_MOD(RCC->cr, RCC_CR_HSITRIM_MASK, MH_FIELD_PREP(RCC_CR_HSITRIM_MASK, RCC_CR_HSITRIM_POS, trim));
}

void rcc_hsi14_trim_set(uint8_t trim)
{
    MH_ASSERT(trim <= (RCC_CR2_HSI14TRIM_MASK >> RCC_CR2_HSI14TRIM_POS));
    MH_REG_MOD(RCC->cr2, RCC_CR2_HSI14TRIM_MASK, MH_FIELD_PREP(RCC_CR2_HSI14TRIM_MASK, RCC_CR2_HSI14TRIM_POS, trim));
}

void rcc_lse_drive_set(rcc_lse_drive_t drive)
{
    MH_ASSERT((uint32_t)drive <= (RCC_BDCR_LSEDRV_MASK >> RCC_BDCR_LSEDRV_POS));
    MH_ASSERT((RCC->bdcr & RCC_BDCR_LSEON_MASK) == 0UL);
    if ((RCC->bdcr & RCC_BDCR_LSEON_MASK) == 0UL) {
        MH_REG_MOD(RCC->bdcr, RCC_BDCR_LSEDRV_MASK,
                   MH_FIELD_PREP(RCC_BDCR_LSEDRV_MASK, RCC_BDCR_LSEDRV_POS, drive));
    }
}

#ifndef RCC_HSE_STARTUP_TIMEOUT
#define RCC_HSE_STARTUP_TIMEOUT (0x5000UL)
#endif

mh_status_t rcc_hse_startup_wait(void)
{
    uint32_t counter = 0UL;

    while ((!rcc_flag_get(RCC_FLAG_HSERDY)) && (counter < RCC_HSE_STARTUP_TIMEOUT)) {
        counter++;
    }

    return rcc_flag_get(RCC_FLAG_HSERDY) ? MH_OK : MH_ERR_TIMEOUT;
}
