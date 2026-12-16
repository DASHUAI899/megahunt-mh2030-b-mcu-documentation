/**
 * @file    mh2030b_comp.c
 * @brief   COMP peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_comp.h"

void comp_deinit(void)
{
    COMP->csr  = 0UL;
    COMP->ctrl = 0UL;
}

void comp_cfg_default(comp_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->inm        = COMP_INM_1_16_VREFINT;
    cfg->inp        = COMP_INP_IO0;
    cfg->output     = COMP_OUT_NONE;
    cfg->polarity   = COMP_POL_NON_INVERTED;
    cfg->hysteresis = COMP_HYST_NONE;
    cfg->mode       = COMP_MODE_ULTRA_LOW_POWER;
}

void comp_init(comp_id_t id, const comp_cfg_t *cfg)
{
    uint32_t csr_shift;
    uint32_t ctrl_shift;
    uint32_t csr_val;

    MH_ASSERT(COMP_ID_VALID(id));
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    MH_ASSERT(COMP_INM_VALID(cfg->inm));
    MH_ASSERT(COMP_INP_VALID(cfg->inp));
    MH_ASSERT(COMP_OUT_VALID(cfg->output));
    MH_ASSERT(COMP_POL_VALID(cfg->polarity));
    MH_ASSERT(COMP_HYST_VALID(cfg->hysteresis));
    MH_ASSERT(COMP_MODE_VALID(cfg->mode));

    csr_shift  = (id == COMP_ID_2) ? COMP_CSR_COMP2_SHIFT : 0U;
    ctrl_shift = (id == COMP_ID_2) ? COMP_CTRL_COMP2_INM_POS : COMP_CTRL_COMP1_INM_POS;

    csr_val = MH_FIELD_PREP(COMP_CSR_MODE_MASK, COMP_CSR_MODE_POS, cfg->mode) |
              MH_FIELD_PREP(COMP_CSR_INP_MASK, COMP_CSR_INP_POS, cfg->inp) |
              MH_FIELD_PREP(COMP_CSR_OUTSEL_MASK, COMP_CSR_OUTSEL_POS, cfg->output) |
              MH_FIELD_PREP(COMP_CSR_POL_MASK, COMP_CSR_POL_POS, cfg->polarity) |
              MH_FIELD_PREP(COMP_CSR_HYST_MASK, COMP_CSR_HYST_POS, cfg->hysteresis);

    MH_REG_MOD(COMP->csr, (COMP_CSR_CFG_MASK << csr_shift), (csr_val << csr_shift));
    MH_REG_MOD(COMP->ctrl, (COMP_CTRL_INM_FIELD_MASK << ctrl_shift),
               (((uint32_t)cfg->inm & COMP_CTRL_INM_FIELD_MASK) << ctrl_shift));
}

void comp_enable(comp_id_t id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(id));
    mask = (id == COMP_ID_2) ? COMP_CSR_COMP2EN_MASK : COMP_CSR_COMP1EN_MASK;
    MH_REG_SET(COMP->csr, mask);
}

void comp_disable(comp_id_t id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(id));
    mask = (id == COMP_ID_2) ? COMP_CSR_COMP2EN_MASK : COMP_CSR_COMP1EN_MASK;
    MH_REG_CLR(COMP->csr, mask);
}

bool comp_output_get(comp_id_t id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(id));
    mask = (id == COMP_ID_2) ? COMP_CSR_COMP2OUT_MASK : COMP_CSR_COMP1OUT_MASK;
    return (COMP->csr & mask) != 0UL;
}

void comp_lock(comp_id_t id)
{
    uint32_t mask;

    MH_ASSERT(COMP_ID_VALID(id));
    mask = (id == COMP_ID_2) ? COMP_CSR_COMP2LOCK_MASK : COMP_CSR_COMP1LOCK_MASK;
    MH_REG_SET(COMP->csr, mask);
}

void comp_vref_mode_set(bool enable)
{
    if (enable) {
        MH_REG_SET(COMP->csr, COMP_CSR_COMP1SW1_MASK);
    } else {
        MH_REG_CLR(COMP->csr, COMP_CSR_COMP1SW1_MASK);
    }
}

void comp_window_enable(void)
{
    MH_REG_SET(COMP->csr, COMP_CSR_WNDWEN_MASK);
}

void comp_window_disable(void)
{
    MH_REG_CLR(COMP->csr, COMP_CSR_WNDWEN_MASK);
}

void comp_filter_config(comp_id_t comp_id, comp_filter_mode_t mode, comp_filter_clk_t clk)
{
    MH_ASSERT(COMP_ID_VALID(comp_id));
    MH_ASSERT((uint32_t)mode <= 3UL);
    MH_ASSERT((uint32_t)clk <= 7UL);

    if (comp_id == COMP_ID_1) {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_FLTM1_MASK | COMP_CTRL_FLTC1_MASK,
                   MH_FIELD_PREP(COMP_CTRL_FLTM1_MASK, COMP_CTRL_FLTM1_POS, mode) |
                   MH_FIELD_PREP(COMP_CTRL_FLTC1_MASK, COMP_CTRL_FLTC1_POS, clk));
    } else if (comp_id == COMP_ID_2) {
        MH_REG_MOD(COMP->ctrl, COMP_CTRL_FLTM2_MASK | COMP_CTRL_FLTC2_MASK,
                   MH_FIELD_PREP(COMP_CTRL_FLTM2_MASK, COMP_CTRL_FLTM2_POS, mode) |
                   MH_FIELD_PREP(COMP_CTRL_FLTC2_MASK, COMP_CTRL_FLTC2_POS, clk));
    }
}
