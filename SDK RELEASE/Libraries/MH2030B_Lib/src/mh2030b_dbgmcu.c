/**
 * @file    mh2030b_dbgmcu.c
 * @brief   DBGMCU peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_dbgmcu.h"

uint32_t dbgmcu_rev_id_get(void)
{
    return MH_FIELD_GET(DBGMCU_IDCODE_REV_MASK, DBGMCU_IDCODE_REV_POS, DBGMCU->idcode);
}

uint32_t dbgmcu_dev_id_get(void)
{
    return MH_FIELD_GET(DBGMCU_IDCODE_DEV_MASK, DBGMCU_IDCODE_DEV_POS, DBGMCU->idcode);
}

void dbgmcu_config(dbgmcu_lp_mask_t lp_mask, bool enable)
{
    MH_ASSERT((lp_mask & ~DBGMCU_LP_ALL_MASK) == 0UL);
    if (enable) {
        MH_REG_SET(DBGMCU->cr, lp_mask);
    } else {
        MH_REG_CLR(DBGMCU->cr, lp_mask);
    }
}

void dbgmcu_apb1_freeze_config(dbgmcu_apb1_mask_t periph_mask, bool enable)
{
    MH_ASSERT((periph_mask & ~DBGMCU_APB1_ALL_MASK) == 0UL);
    if (enable) {
        MH_REG_SET(DBGMCU->apb1fz, periph_mask);
    } else {
        MH_REG_CLR(DBGMCU->apb1fz, periph_mask);
    }
}

void dbgmcu_apb2_freeze_config(dbgmcu_apb2_mask_t periph_mask, bool enable)
{
    MH_ASSERT((periph_mask & ~DBGMCU_APB2_ALL_MASK) == 0UL);
    if (enable) {
        MH_REG_SET(DBGMCU->apb2fz, periph_mask);
    } else {
        MH_REG_CLR(DBGMCU->apb2fz, periph_mask);
    }
}
