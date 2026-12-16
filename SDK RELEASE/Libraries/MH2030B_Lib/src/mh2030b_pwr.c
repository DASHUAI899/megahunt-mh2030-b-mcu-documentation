/**
 * @file    mh2030b_pwr.c
 * @brief   PWR peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_pwr.h"
#include "mh2030b_rcc.h"

void pwr_deinit(void)
{
    rcc_apb1_reset_enable(RCC_APB1_PWR);
    rcc_apb1_reset_disable(RCC_APB1_PWR);
}

void pwr_backup_access_enable(void)
{
    MH_REG_SET(PWR->cr, PWR_CR_DBP_MASK);
}

void pwr_backup_access_disable(void)
{
    MH_REG_CLR(PWR->cr, PWR_CR_DBP_MASK);
}

void pwr_pvd_level_set(pwr_pvd_level_t level)
{
    MH_ASSERT(PWR_PVD_LEVEL_VALID(level));
    MH_REG_MOD(PWR->cr, PWR_CR_PLS_MASK, MH_FIELD_PREP(PWR_CR_PLS_MASK, PWR_CR_PLS_POS, level));
}

void pwr_pvd_enable(void)
{
    MH_REG_SET(PWR->cr, PWR_CR_PVDE_MASK);
}

void pwr_pvd_disable(void)
{
    MH_REG_CLR(PWR->cr, PWR_CR_PVDE_MASK);
}

void pwr_wakeup_pin_enable(pwr_wakeup_pin_mask_t pin_mask)
{
    MH_ASSERT((pin_mask & ~PWR_WAKEUP_PIN_ALL_MASK) == 0UL);
    MH_REG_SET(PWR->csr, pin_mask);
}

void pwr_wakeup_pin_disable(pwr_wakeup_pin_mask_t pin_mask)
{
    MH_ASSERT((pin_mask & ~PWR_WAKEUP_PIN_ALL_MASK) == 0UL);
    MH_REG_CLR(PWR->csr, pin_mask);
}

void pwr_sleep_mode_enter(pwr_entry_t entry)
{
    MH_ASSERT(PWR_ENTRY_VALID(entry));

    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
    if (entry == PWR_ENTRY_WFI) {
        __WFI();
    } else {
        __SEV();
        __WFE();
        __WFE();
    }
}

void pwr_stop_mode_enter(pwr_regulator_t regulator, pwr_entry_t entry)
{
    uint32_t cr;

    MH_ASSERT(PWR_REGULATOR_VALID(regulator));
    MH_ASSERT(PWR_ENTRY_VALID(entry));

    cr = PWR->cr & ~(PWR_CR_PDDS_MASK | PWR_CR_LPDS_MASK);
    if (regulator == PWR_REGULATOR_LOWPOWER) {
        cr |= PWR_CR_LPDS_MASK;
    }
    PWR->cr = cr;

    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    if (entry == PWR_ENTRY_WFI) {
        __WFI();
    } else {
        __SEV();
        __WFE();
        __WFE();
    }
    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
}

void pwr_standby_mode_enter(void)
{
    MH_REG_SET(PWR->cr, PWR_CR_CWUF_MASK | PWR_CR_PDDS_MASK);
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    __WFI();
}

bool pwr_flag_get(pwr_flag_mask_t flag)
{
    MH_ASSERT((flag & ~PWR_FLAG_ALL_MASK) == 0UL);
    return (PWR->csr & flag) != 0UL;
}

void pwr_flag_clear(pwr_flag_mask_t flag)
{
    MH_ASSERT((flag & ~PWR_FLAG_CLEAR_ALL_MASK) == 0UL);
    if ((flag & PWR_FLAG_WU) != 0UL) {
        MH_REG_SET(PWR->cr, PWR_CR_CWUF_MASK);
    }
    if ((flag & PWR_FLAG_SB) != 0UL) {
        MH_REG_SET(PWR->cr, PWR_CR_CSBF_MASK);
    }
}
