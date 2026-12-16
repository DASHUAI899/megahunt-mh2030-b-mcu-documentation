/**
 * @file    mh2030b_exti.c
 * @brief   EXTI peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_exti.h"

void exti_deinit(void)
{
    EXTI->imr  = EXTI_IMR_RESET_VAL;
    EXTI->emr  = 0UL;
    EXTI->rtsr = 0UL;
    EXTI->ftsr = 0UL;
    EXTI->pr   = EXTI_PR_CLEAR_ALL_MASK;
}

void exti_cfg_default(exti_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->lines   = 0UL;
    cfg->mode    = EXTI_MODE_INTERRUPT;
    cfg->trigger = EXTI_TRIG_FALLING;
    cfg->enable  = false;
}

void exti_init(const exti_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT((cfg->lines & ~EXTI_LINE_ALL_MASK) == 0UL);
    MH_ASSERT(EXTI_MODE_VALID(cfg->mode));
    MH_ASSERT(EXTI_TRIG_VALID(cfg->trigger));

    MH_REG_CLR(EXTI->imr, cfg->lines);
    MH_REG_CLR(EXTI->emr, cfg->lines);
    const exti_line_mask_t edge_lines = cfg->lines & EXTI_PROGRAMMABLE_LINE_MASK;
    MH_REG_CLR(EXTI->rtsr, edge_lines);
    MH_REG_CLR(EXTI->ftsr, edge_lines);

    if (cfg->enable) {
        if (cfg->mode == EXTI_MODE_INTERRUPT) {
            MH_REG_SET(EXTI->imr, cfg->lines);
        } else {
            MH_REG_SET(EXTI->emr, cfg->lines);
        }

        if (cfg->trigger == EXTI_TRIG_RISING) {
            MH_REG_SET(EXTI->rtsr, edge_lines);
        } else if (cfg->trigger == EXTI_TRIG_FALLING) {
            MH_REG_SET(EXTI->ftsr, edge_lines);
        } else {
            MH_REG_SET(EXTI->rtsr, edge_lines);
            MH_REG_SET(EXTI->ftsr, edge_lines);
        }
    }
}

void exti_sw_trigger(exti_line_mask_t lines)
{
    MH_ASSERT((lines & ~EXTI_LINE_ALL_MASK) == 0UL);
    MH_REG_SET(EXTI->swier, lines & EXTI_LINE_ALL_MASK);
}

bool exti_flag_get(exti_line_mask_t line)
{
    MH_ASSERT((line & ~EXTI_LINE_ALL_MASK) == 0UL);
    return (EXTI->pr & line & EXTI_LINE_ALL_MASK) != 0UL;
}

void exti_flag_clear(exti_line_mask_t lines)
{
    MH_ASSERT((lines & ~EXTI_LINE_ALL_MASK) == 0UL);
    EXTI->pr = lines & EXTI_LINE_ALL_MASK;
}

bool exti_it_flag_get(exti_line_mask_t line)
{
    MH_ASSERT((line & ~EXTI_LINE_ALL_MASK) == 0UL);
    return ((EXTI->pr & line & EXTI_LINE_ALL_MASK) != 0UL) && ((EXTI->imr & line) != 0UL);
}

void exti_it_flag_clear(exti_line_mask_t lines)
{
    MH_ASSERT((lines & ~EXTI_LINE_ALL_MASK) == 0UL);
    EXTI->pr = lines & EXTI_LINE_ALL_MASK;
}
