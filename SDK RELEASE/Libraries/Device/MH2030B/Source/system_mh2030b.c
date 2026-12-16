/**
 * @file    system_mh2030b.c
 * @brief   CMSIS Cortex-M0 system initialization implementation for MH2030B series MCUs.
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

#include "mh2030b.h"

static const uint8_t s_ahb_presc_shift[16] = {
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U, 6U, 7U, 8U, 9U
};

uint32_t SystemCoreClock = 48000000UL;

void SystemInit(void)
{
    /* Enable HSI and restore default clock tree state */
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

void SystemCoreClockUpdate(void)
{
    uint32_t sws = MH_FIELD_GET(RCC_CFGR_SWS_MASK, RCC_CFGR_SWS_POS, RCC->cfgr);
    uint32_t hpre_idx;

    switch (sws) {
    case RCC_CFGR_SWS_HSI:
        SystemCoreClock = HSI_VALUE;
        break;
    case RCC_CFGR_SWS_HSE:
        SystemCoreClock = HSE_VALUE;
        break;
    case RCC_CFGR_SWS_PLL:
    {
        uint32_t pll_raw = MH_FIELD_GET(RCC_CFGR_PLLMUL_MASK, RCC_CFGR_PLLMUL_POS, RCC->cfgr);
        uint32_t pll_mul = ((pll_raw & RCC_CFGR_PLLMUL_HIGH_BIT) != 0UL) ? (pll_raw + 1UL)
                                                                          : (pll_raw + 2UL);
        uint32_t pll_src = RCC->cfgr & RCC_CFGR_PLLSRC_MASK;

        if (pll_src == RCC_CFGR_PLLSRC_HSI_DIV2) {
            SystemCoreClock = (HSI_VALUE >> 1U) * pll_mul;
        } else if (pll_src == RCC_CFGR_PLLSRC_HSI) {
            SystemCoreClock = HSI_VALUE * pll_mul;
        } else {
            uint32_t prediv = MH_FIELD_GET(RCC_CFGR2_PREDIV_MASK, RCC_CFGR2_PREDIV_POS, RCC->cfgr2) + 1UL;
            SystemCoreClock = (HSE_VALUE / prediv) * pll_mul;
        }
        break;
    }
    default:
        SystemCoreClock = HSI_VALUE;
        break;
    }

    hpre_idx = MH_FIELD_GET(RCC_CFGR_HPRE_MASK, RCC_CFGR_HPRE_POS, RCC->cfgr);
    SystemCoreClock >>= s_ahb_presc_shift[hpre_idx];
}
