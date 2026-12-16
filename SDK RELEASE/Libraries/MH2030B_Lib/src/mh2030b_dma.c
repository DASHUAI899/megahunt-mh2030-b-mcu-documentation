/**
 * @file    mh2030b_dma.c
 * @brief   DMA peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_dma.h"

void dma_deinit(dma_ch_reg_t *ch)
{
    uint32_t clear_mask = 0UL;

    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    if (ch == NULL) {
        return;
    }

    MH_REG_CLR(ch->ccr, DMA_CCR_EN_MASK);
    ch->ccr   = 0UL;
    ch->cndtr = 0UL;
    ch->cpar  = 0UL;
    ch->cmar  = 0UL;

    if (ch == DMA1_CH1) {
        clear_mask = DMA1_FLAG_GL1 | DMA1_FLAG_TC1 | DMA1_FLAG_HT1 | DMA1_FLAG_TE1;
    } else if (ch == DMA1_CH2) {
        clear_mask = DMA1_FLAG_GL2 | DMA1_FLAG_TC2 | DMA1_FLAG_HT2 | DMA1_FLAG_TE2;
    } else if (ch == DMA1_CH3) {
        clear_mask = DMA1_FLAG_GL3 | DMA1_FLAG_TC3 | DMA1_FLAG_HT3 | DMA1_FLAG_TE3;
    } else if (ch == DMA1_CH4) {
        clear_mask = DMA1_FLAG_GL4 | DMA1_FLAG_TC4 | DMA1_FLAG_HT4 | DMA1_FLAG_TE4;
    } else if (ch == DMA1_CH5) {
        clear_mask = DMA1_FLAG_GL5 | DMA1_FLAG_TC5 | DMA1_FLAG_HT5 | DMA1_FLAG_TE5;
    }

    if (clear_mask != 0UL) {
        DMA1->ifcr = clear_mask;
    }
}

void dma_cfg_default(dma_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->periph_addr = 0UL;
    cfg->mem_addr    = 0UL;
    cfg->dir         = DMA_DIR_PERIPH_TO_MEM;
    cfg->count       = 0UL;
    cfg->periph_inc  = false;
    cfg->mem_inc     = false;
    cfg->periph_size = DMA_WIDTH_8BIT;
    cfg->mem_size    = DMA_WIDTH_8BIT;
    cfg->circular    = false;
    cfg->priority    = DMA_PRIO_LOW;
}

void dma_init(dma_ch_reg_t *ch, const dma_cfg_t *cfg)
{
    uint32_t ccr;

    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT(cfg != NULL);
    if ((ch == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(DMA_DIR_VALID(cfg->dir));
    MH_ASSERT(DMA_WIDTH_VALID(cfg->periph_size));
    MH_ASSERT(DMA_WIDTH_VALID(cfg->mem_size));
    MH_ASSERT(DMA_PRIO_VALID(cfg->priority));
    MH_ASSERT(cfg->count <= DMA_CNDTR_NDT_MASK);

    ccr = ch->ccr & (DMA_CCR_EN_MASK | DMA_CCR_TCIE_MASK | DMA_CCR_HTIE_MASK | DMA_CCR_TEIE_MASK);

    if (cfg->dir == DMA_DIR_MEM_TO_PERIPH) {
        ccr |= DMA_CCR_DIR_MASK;
    } else if (cfg->dir == DMA_DIR_MEM_TO_MEM) {
        ccr |= DMA_CCR_MEM2MEM_MASK;
    }

    if (cfg->circular) {
        ccr |= DMA_CCR_CIRC_MASK;
    }
    if (cfg->periph_inc) {
        ccr |= DMA_CCR_PINC_MASK;
    }
    if (cfg->mem_inc) {
        ccr |= DMA_CCR_MINC_MASK;
    }

    ccr |= MH_FIELD_PREP(DMA_CCR_PSIZE_MASK, DMA_CCR_PSIZE_POS, cfg->periph_size);
    ccr |= MH_FIELD_PREP(DMA_CCR_MSIZE_MASK, DMA_CCR_MSIZE_POS, cfg->mem_size);
    ccr |= MH_FIELD_PREP(DMA_CCR_PL_MASK, DMA_CCR_PL_POS, cfg->priority);

    ch->ccr   = ccr;
    ch->cndtr = cfg->count;
    ch->cpar  = cfg->periph_addr;
    ch->cmar  = cfg->mem_addr;
}

void dma_enable(dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_REG_SET(ch->ccr, DMA_CCR_EN_MASK);
}

void dma_disable(dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_REG_CLR(ch->ccr, DMA_CCR_EN_MASK);
}

void dma_count_set(dma_ch_reg_t *ch, uint16_t count)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    ch->cndtr = (uint32_t)count;
}

uint16_t dma_count_get(const dma_ch_reg_t *ch)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    return (uint16_t)(ch->cndtr & DMA_CNDTR_NDT_MASK);
}

static bool dma_remap_code_valid(uint8_t ch_idx, uint8_t req_code)
{
    static const uint16_t s_ch_valid_mask[5] = {
        /* CH1: 0, 1, 7, 8..13 */
        0x3F83U,
        /* CH2: 0, 1, 2, 3, 4, 7, 8..13 */
        0x3F9FU,
        /* CH3: 0, 1, 2, 3, 4, 7, 8..13 */
        0x3F9FU,
        /* CH4: 0, 1, 2, 3, 6, 7, 8..13 */
        0x3FCFU,
        /* CH5: 0, 2, 3, 4, 8..13 */
        0x3F1DU
    };

    if (!DMA_CH_IDX_VALID(ch_idx) || !DMA_REQ_CODE_VALID(req_code)) {
        return false;
    }

    return (s_ch_valid_mask[ch_idx - 1U] & (uint16_t)(1U << req_code)) != 0U;
}

void dma_remap_set(dma_reg_t *dma, uint8_t ch_idx, uint8_t req_code)
{
    uint32_t shift;

    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_CH_IDX_VALID(ch_idx));
    MH_ASSERT(dma_remap_code_valid(ch_idx, req_code));
    if (!DMA_INSTANCE_VALID(dma) || !dma_remap_code_valid(ch_idx, req_code)) {
        return;
    }

    shift = (uint32_t)(ch_idx - 1U) * DMA_RMPCR_FIELD_WIDTH;
    MH_REG_MOD(dma->rmpcr, (DMA_RMPCR_FIELD_MASK << shift),
               (((uint32_t)req_code & DMA_RMPCR_FIELD_MASK) << shift));
}

void dma_it_enable(dma_ch_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT((it_mask & ~DMA_IT_ALL_MASK) == 0UL);
    MH_REG_SET(ch->ccr, it_mask);
}

void dma_it_disable(dma_ch_reg_t *ch, dma_it_mask_t it_mask)
{
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT((it_mask & ~DMA_IT_ALL_MASK) == 0UL);
    MH_REG_CLR(ch->ccr, it_mask);
}

bool dma_flag_get(const dma_reg_t *dma, dma_flag_mask_t flag)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT((flag & ~DMA1_FLAG_ALL_MASK) == 0UL);
    return (dma->isr & flag) != 0UL;
}

void dma_flag_clear(dma_reg_t *dma, dma_flag_mask_t flags)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT((flags & ~DMA1_FLAG_ALL_MASK) == 0UL);
    dma->ifcr = flags;
}

bool dma_it_flag_get(const dma_reg_t *dma, const dma_ch_reg_t *ch, dma_flag_mask_t it_flag)
{
    uint32_t shift;
    uint32_t ch_isr;
    uint32_t ch_ccr;
    uint32_t enabled_mask = 0UL;

    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT(DMA_CHANNEL_VALID(ch));
    MH_ASSERT((it_flag & ~DMA1_FLAG_ALL_MASK) == 0UL);

    if (ch == DMA1_CH1) {
        shift = 0U;
    } else if (ch == DMA1_CH2) {
        shift = 4U;
    } else if (ch == DMA1_CH3) {
        shift = 8U;
    } else if (ch == DMA1_CH4) {
        shift = 12U;
    } else if (ch == DMA1_CH5) {
        shift = 16U;
    } else {
        return false;
    }

    ch_isr = (dma->isr & it_flag) >> shift;
    ch_ccr = ch->ccr;

    if ((ch_ccr & DMA_CCR_TCIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_TC1 | DMA1_FLAG_GL1);
    }
    if ((ch_ccr & DMA_CCR_HTIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_HT1 | DMA1_FLAG_GL1);
    }
    if ((ch_ccr & DMA_CCR_TEIE_MASK) != 0UL) {
        enabled_mask |= (DMA1_FLAG_TE1 | DMA1_FLAG_GL1);
    }

    return (ch_isr & enabled_mask) != 0UL;
}

void dma_it_flag_clear(dma_reg_t *dma, dma_flag_mask_t it_flags)
{
    MH_ASSERT(DMA_INSTANCE_VALID(dma));
    MH_ASSERT((it_flags & ~DMA1_FLAG_ALL_MASK) == 0UL);
    dma->ifcr = it_flags;
}
