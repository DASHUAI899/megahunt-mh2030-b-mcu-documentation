/**
 * @file    mh2030b_syscfg.c
 * @brief   SYSCFG peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_syscfg.h"

void syscfg_deinit(void)
{
    SYSCFG->cfgr1 &= SYSCFG_CFGR1_MEM_MODE_MASK;
    SYSCFG->exticr[0] = 0UL;
    SYSCFG->exticr[1] = 0UL;
    SYSCFG->exticr[2] = 0UL;
    SYSCFG->exticr[3] = 0UL;
    SYSCFG->cfgr2 |= SYSCFG_FLAG_SRAM_PE;
}

void syscfg_memory_remap_set(syscfg_remap_t remap)
{
    MH_ASSERT(SYSCFG_REMAP_VALID(remap));

    MH_REG_MOD(SYSCFG->cfgr1, SYSCFG_CFGR1_MEM_MODE_MASK,
               MH_FIELD_PREP(SYSCFG_CFGR1_MEM_MODE_MASK, SYSCFG_CFGR1_MEM_MODE_POS, remap));
}

void syscfg_exti_line_config(syscfg_exti_port_t port, uint8_t pin_num)
{
    uint32_t idx;
    uint32_t shift;
    uint32_t field_mask;

    MH_ASSERT(SYSCFG_EXTI_PORT_VALID(port));
    MH_ASSERT(SYSCFG_EXTI_PIN_VALID(pin_num));

    if (!SYSCFG_EXTI_PIN_VALID(pin_num)) {
        return;
    }

    idx        = (uint32_t)pin_num >> SYSCFG_EXTICR_REG_SHIFT;
    shift      = ((uint32_t)pin_num & SYSCFG_EXTICR_PIN_MASK) * SYSCFG_EXTICR_FIELD_WIDTH;
    field_mask = SYSCFG_EXTICR_FIELD_MASK << shift;
    MH_REG_MOD(SYSCFG->exticr[idx], field_mask, MH_FIELD_PREP(field_mask, shift, port));
}

void syscfg_break_enable(syscfg_break_mask_t break_mask)
{
    MH_REG_SET(SYSCFG->cfgr2, break_mask);
}

bool syscfg_flag_get(syscfg_flag_mask_t flag)
{
    return (SYSCFG->cfgr2 & flag) != 0UL;
}

void syscfg_flag_clear(syscfg_flag_mask_t flag)
{
    MH_REG_SET(SYSCFG->cfgr2, flag);
}

void syscfg_dma_remap_enable(syscfg_dma_remap_mask_t remap)
{
    MH_REG_SET(SYSCFG->cfgr1, remap);
}

void syscfg_dma_remap_disable(syscfg_dma_remap_mask_t remap)
{
    MH_REG_CLR(SYSCFG->cfgr1, remap);
}

void syscfg_i2c_fmp_enable(syscfg_i2c_fmp_mask_t pins)
{
    MH_REG_SET(SYSCFG->cfgr1, pins);
}

void syscfg_i2c_fmp_disable(syscfg_i2c_fmp_mask_t pins)
{
    MH_REG_CLR(SYSCFG->cfgr1, pins);
}
