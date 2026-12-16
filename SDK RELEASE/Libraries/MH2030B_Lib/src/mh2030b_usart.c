/**
 * @file    mh2030b_usart.c
 * @brief   USART peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_usart.h"
#include "mh2030b_rcc.h"

void usart_deinit(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));

    if (usart == USART1) {
        rcc_apb2_reset_enable(RCC_APB2_USART1);
        rcc_apb2_reset_disable(RCC_APB2_USART1);
    } else if (usart == USART2) {
        rcc_apb1_reset_enable(RCC_APB1_USART2);
        rcc_apb1_reset_disable(RCC_APB1_USART2);
    }
}

void usart_cfg_default(usart_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->baudrate  = 115200UL;
    cfg->word_len  = USART_WORD_LEN_8B;
    cfg->stop_bits = USART_STOP_BITS_1;
    cfg->parity    = USART_PARITY_NONE;
    cfg->mode      = USART_MODE_TX_RX;
    cfg->flow_ctrl = USART_FLOWCTRL_NONE;
}

void usart_baudrate_set(usart_reg_t *usart, uint32_t baudrate)
{
    rcc_clocks_t clocks;
    uint32_t     clk;
    uint32_t     div;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(baudrate > 0UL);
    if ((usart == NULL) || (baudrate == 0UL)) {
        return;
    }

    rcc_clocks_get(&clocks);
    clk = (usart == USART1) ? clocks.usart1clk : clocks.pclk;

    if ((usart->cr1 & USART_CR1_OVER8_MASK) != 0UL) {
        div        = ((2UL * clk) + (baudrate / 2UL)) / baudrate;
        usart->brr = (div & USART_BRR_MANTISSA_MASK) | ((div & USART_BRR_FRAC_MASK) >> 1U);
    } else {
        usart->brr = (clk + (baudrate / 2UL)) / baudrate;
    }
}

void usart_init(usart_reg_t *usart, const usart_cfg_t *cfg)
{
    uint32_t cr1_bits = 0UL;
    uint32_t cr3_bits = 0UL;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(cfg != NULL);
    if ((usart == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(cfg->baudrate > 0UL);
    MH_ASSERT(USART_WORD_LEN_VALID(cfg->word_len));
    MH_ASSERT(USART_STOP_BITS_VALID(cfg->stop_bits));
    MH_ASSERT(USART_PARITY_VALID(cfg->parity));
    MH_ASSERT((cfg->mode & ~USART_MODE_ALL_MASK) == 0UL);
    MH_ASSERT(USART_FLOWCTRL_VALID(cfg->flow_ctrl));

    MH_REG_CLR(usart->cr1, USART_CR1_UE_MASK);

    MH_REG_MOD(usart->cr2, USART_CR2_STOP_MASK,
               MH_FIELD_PREP(USART_CR2_STOP_MASK, USART_CR2_STOP_POS, cfg->stop_bits));

    if (cfg->word_len == USART_WORD_LEN_9B) {
        cr1_bits |= USART_CR1_M0_MASK;
    } else if (cfg->word_len == USART_WORD_LEN_7B) {
        cr1_bits |= USART_CR1_M1_MASK;
    }

    if (cfg->parity == USART_PARITY_EVEN) {
        cr1_bits |= USART_CR1_PCE_MASK;
    } else if (cfg->parity == USART_PARITY_ODD) {
        cr1_bits |= USART_CR1_PCE_MASK | USART_CR1_PS_MASK;
    }

    cr1_bits |= (cfg->mode & USART_MODE_TX_RX);
    MH_REG_MOD(usart->cr1,
               USART_CR1_M0_MASK | USART_CR1_M1_MASK | USART_CR1_PCE_MASK |
               USART_CR1_PS_MASK | USART_CR1_TE_MASK | USART_CR1_RE_MASK,
               cr1_bits);

    if ((cfg->flow_ctrl == USART_FLOWCTRL_RTS) || (cfg->flow_ctrl == USART_FLOWCTRL_RTS_CTS)) {
        cr3_bits |= USART_CR3_RTSE_MASK;
    }
    if ((cfg->flow_ctrl == USART_FLOWCTRL_CTS) || (cfg->flow_ctrl == USART_FLOWCTRL_RTS_CTS)) {
        cr3_bits |= USART_CR3_CTSE_MASK;
    }
    MH_REG_MOD(usart->cr3, USART_CR3_RTSE_MASK | USART_CR3_CTSE_MASK, cr3_bits);

    usart_baudrate_set(usart, cfg->baudrate);
}

void usart_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_SET(usart->cr1, USART_CR1_UE_MASK);
}

void usart_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_CLR(usart->cr1, USART_CR1_UE_MASK);
}

void usart_data_send(usart_reg_t *usart, uint16_t data)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    usart->tdr = (uint32_t)data & USART_DATA_MASK;
}

uint16_t usart_data_recv(const usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    return (uint16_t)(usart->rdr & USART_DATA_MASK);
}

void usart_dma_enable(usart_reg_t *usart, usart_dma_mask_t dma_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((dma_mask & ~USART_DMA_ALL_MASK) == 0UL);
    MH_REG_SET(usart->cr3, dma_mask & USART_DMA_ALL_MASK);
}

void usart_dma_disable(usart_reg_t *usart, usart_dma_mask_t dma_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((dma_mask & ~USART_DMA_ALL_MASK) == 0UL);
    MH_REG_CLR(usart->cr3, dma_mask & USART_DMA_ALL_MASK);
}

bool usart_flag_get(const usart_reg_t *usart, usart_flag_mask_t flag)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((flag & ~USART_FLAG_ALL_MASK) == 0UL);
    return (usart->isr & flag) != 0UL;
}

void usart_flag_clear(usart_reg_t *usart, usart_flag_mask_t flags)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    const usart_flag_mask_t clearable = usart == USART1 ? USART_FLAG_CLEAR_MASK :
                                        (USART_FLAG_CLEAR_MASK & ~USART_FLAG_WUF);
    MH_ASSERT((flags & ~clearable) == 0UL);
    usart->icr = flags & clearable;
}

void usart_it_enable(usart_reg_t *usart, usart_it_mask_t it_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((it_mask & ~USART_IT_ALL_MASK) == 0UL);

    if ((it_mask & USART_IT_PE) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_PEIE_MASK);
    }
    if ((it_mask & USART_IT_TXE) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_TXEIE_MASK);
    }
    if ((it_mask & USART_IT_TC) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_TCIE_MASK);
    }
    if ((it_mask & USART_IT_RXNE) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_RXNEIE_MASK);
    }
    if ((it_mask & USART_IT_IDLE) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_IDLEIE_MASK);
    }
    if ((it_mask & USART_IT_RTO) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_RTOIE_MASK);
    }
    if ((it_mask & USART_IT_EOB) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_EOBIE_MASK);
    }
    if ((it_mask & USART_IT_CM) != 0UL) {
        MH_REG_SET(usart->cr1, USART_CR1_CMIE_MASK);
    }
    if ((it_mask & USART_IT_LBD) != 0UL) {
        MH_REG_SET(usart->cr2, USART_CR2_LBDIE_MASK);
    }
    if ((it_mask & USART_IT_CTS) != 0UL) {
        MH_REG_SET(usart->cr3, USART_CR3_CTSIE_MASK);
    }
    if ((it_mask & USART_IT_ERR) != 0UL) {
        MH_REG_SET(usart->cr3, USART_CR3_EIE_MASK);
    }
    if ((usart == USART1) && ((it_mask & USART_IT_WUF) != 0UL)) {
        MH_REG_SET(usart->cr3, USART_CR3_WUFIE_MASK);
    }
}

void usart_it_disable(usart_reg_t *usart, usart_it_mask_t it_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((it_mask & ~USART_IT_ALL_MASK) == 0UL);

    if ((it_mask & USART_IT_PE) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_PEIE_MASK);
    }
    if ((it_mask & USART_IT_TXE) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_TXEIE_MASK);
    }
    if ((it_mask & USART_IT_TC) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_TCIE_MASK);
    }
    if ((it_mask & USART_IT_RXNE) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_RXNEIE_MASK);
    }
    if ((it_mask & USART_IT_IDLE) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_IDLEIE_MASK);
    }
    if ((it_mask & USART_IT_RTO) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_RTOIE_MASK);
    }
    if ((it_mask & USART_IT_EOB) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_EOBIE_MASK);
    }
    if ((it_mask & USART_IT_CM) != 0UL) {
        MH_REG_CLR(usart->cr1, USART_CR1_CMIE_MASK);
    }
    if ((it_mask & USART_IT_LBD) != 0UL) {
        MH_REG_CLR(usart->cr2, USART_CR2_LBDIE_MASK);
    }
    if ((it_mask & USART_IT_CTS) != 0UL) {
        MH_REG_CLR(usart->cr3, USART_CR3_CTSIE_MASK);
    }
    if ((it_mask & USART_IT_ERR) != 0UL) {
        MH_REG_CLR(usart->cr3, USART_CR3_EIE_MASK);
    }
    if ((usart == USART1) && ((it_mask & USART_IT_WUF) != 0UL)) {
        MH_REG_CLR(usart->cr3, USART_CR3_WUFIE_MASK);
    }
}

bool usart_it_flag_get(const usart_reg_t *usart, usart_it_mask_t it_mask)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((it_mask & ~USART_IT_ALL_MASK) == 0UL);

    if (((it_mask & USART_IT_RXNE) != 0UL) &&
        ((usart->cr1 & USART_CR1_RXNEIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_RXNE_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_TXE) != 0UL) &&
        ((usart->cr1 & USART_CR1_TXEIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_TXE_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_TC) != 0UL) &&
        ((usart->cr1 & USART_CR1_TCIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_TC_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_IDLE) != 0UL) &&
        ((usart->cr1 & USART_CR1_IDLEIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_IDLE_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_PE) != 0UL) &&
        ((usart->cr1 & USART_CR1_PEIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_PE_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_CTS) != 0UL) &&
        ((usart->cr3 & USART_CR3_CTSIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_CTSIF_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_ERR) != 0UL) &&
        ((usart->cr3 & USART_CR3_EIE_MASK) != 0UL) &&
        ((usart->isr & (USART_ISR_FE_MASK | USART_ISR_NF_MASK | USART_ISR_ORE_MASK)) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_RTO) != 0UL) &&
        ((usart->cr1 & USART_CR1_RTOIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_RTOF_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_EOB) != 0UL) &&
        ((usart->cr1 & USART_CR1_EOBIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_EOBF_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_CM) != 0UL) &&
        ((usart->cr1 & USART_CR1_CMIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_CMF_MASK) != 0UL)) {
        return true;
    }
    if (((it_mask & USART_IT_LBD) != 0UL) &&
        ((usart->cr2 & USART_CR2_LBDIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_LBDF_MASK) != 0UL)) {
        return true;
    }
    if ((usart == USART1) && ((it_mask & USART_IT_WUF) != 0UL) &&
        ((usart->cr3 & USART_CR3_WUFIE_MASK) != 0UL) &&
        ((usart->isr & USART_ISR_WUF_MASK) != 0UL)) {
        return true;
    }
    return false;
}

void usart_swap_pins_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_SET(usart->cr2, USART_CR2_SWAP_MASK);
}

void usart_swap_pins_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_CLR(usart->cr2, USART_CR2_SWAP_MASK);
}

void usart_stop_mode_enable(usart_reg_t *usart)
{
    MH_ASSERT((usart == USART1));
    MH_REG_SET(usart->cr1, USART_CR1_UESM_MASK);
}

void usart_stop_mode_disable(usart_reg_t *usart)
{
    MH_ASSERT((usart == USART1));
    MH_REG_CLR(usart->cr1, USART_CR1_UESM_MASK);
}

void usart_overrun_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_CLR(usart->cr3, USART_CR3_OVRDIS_MASK);
}

void usart_overrun_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_SET(usart->cr3, USART_CR3_OVRDIS_MASK);
}

void usart_pin_invert_enable(usart_reg_t *usart, usart_inv_pin_mask_t pins)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((pins & ~(USART_INV_RX | USART_INV_TX)) == 0UL);
    MH_REG_SET(usart->cr2, pins);
}

void usart_pin_invert_disable(usart_reg_t *usart, usart_inv_pin_mask_t pins)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((pins & ~(USART_INV_RX | USART_INV_TX)) == 0UL);
    MH_REG_CLR(usart->cr2, pins);
}

void usart_stop_wakeup_source_set(usart_reg_t *usart, usart_wakeup_src_t source)
{
    MH_ASSERT(usart == USART1);
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT((source == USART_WAKEUP_ADDR) || (source == USART_WAKEUP_START) ||
              (source == USART_WAKEUP_RXNE));
    MH_REG_MOD(usart->cr3, USART_CR3_WUS_MASK,
               MH_FIELD_PREP(USART_CR3_WUS_MASK, USART_CR3_WUS_POS, source));
}

void usart_receiver_timeout_enable_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart) && ((usart->cr1 & USART_CR1_UE_MASK) == 0UL));
    MH_REG_MOD(usart->cr2, USART_CR2_RTOEN_MASK, enable ? USART_CR2_RTOEN_MASK : 0UL);
}

void usart_half_duplex_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart) && ((usart->cr1 & USART_CR1_UE_MASK) == 0UL));
    MH_REG_MOD(usart->cr3, USART_CR3_HDSEL_MASK, enable ? USART_CR3_HDSEL_MASK : 0UL);
}

void usart_smartcard_enable_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart) && ((usart->cr1 & USART_CR1_UE_MASK) == 0UL));
    MH_REG_MOD(usart->cr3, USART_CR3_SCEN_MASK, enable ? USART_CR3_SCEN_MASK : 0UL);
}

void usart_smartcard_nack_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart) && ((usart->cr1 & USART_CR1_UE_MASK) == 0UL));
    MH_REG_MOD(usart->cr3, USART_CR3_NACK_MASK, enable ? USART_CR3_NACK_MASK : 0UL);
}

void usart_receiver_timeout_set(usart_reg_t *usart, uint32_t timeout)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(timeout <= USART_RTOR_RTO_MASK);
    MH_REG_MOD(usart->rtor, USART_RTOR_RTO_MASK, timeout & USART_RTOR_RTO_MASK);
}

void usart_rs485_de_config(usart_reg_t *usart, bool enable, usart_de_polarity_t polarity,
                          uint8_t assert_time, uint8_t deassert_time)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT((polarity == USART_DE_ACTIVE_HIGH) || (polarity == USART_DE_ACTIVE_LOW));
    MH_ASSERT((assert_time <= (USART_CR1_DEAT_MASK >> USART_CR1_DEAT_POS)) &&
              (deassert_time <= (USART_CR1_DEDT_MASK >> USART_CR1_DEDT_POS)));
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->cr1, USART_CR1_DEAT_MASK | USART_CR1_DEDT_MASK,
                   MH_FIELD_PREP(USART_CR1_DEAT_MASK, USART_CR1_DEAT_POS, assert_time) |
                   MH_FIELD_PREP(USART_CR1_DEDT_MASK, USART_CR1_DEDT_POS, deassert_time));
        MH_REG_MOD(usart->cr3, USART_CR3_DEM_MASK | USART_CR3_DEP_MASK,
                   (enable ? USART_CR3_DEM_MASK : 0UL) |
                   (polarity == USART_DE_ACTIVE_LOW ? USART_CR3_DEP_MASK : 0UL));
    }
}

void usart_auto_baud_config(usart_reg_t *usart, bool enable, usart_auto_baud_mode_t mode)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT((uint32_t)mode <= (USART_CR2_ABRMOD_MASK >> USART_CR2_ABRMOD_POS));
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->cr2, USART_CR2_ABREN_MASK | USART_CR2_ABRMOD_MASK,
                   MH_FIELD_PREP(USART_CR2_ABRMOD_MASK, USART_CR2_ABRMOD_POS, mode) |
                   (enable ? USART_CR2_ABREN_MASK : 0UL));
    }
}

void usart_sync_clock_config(usart_reg_t *usart, bool enable, bool idle_high,
                             bool second_edge, bool last_bit_clock)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->cr2, USART_CR2_CLKEN_MASK | USART_CR2_CPOL_MASK |
                   USART_CR2_CPHA_MASK | USART_CR2_LBCL_MASK,
                   (enable ? USART_CR2_CLKEN_MASK : 0UL) |
                   (idle_high ? USART_CR2_CPOL_MASK : 0UL) |
                   (second_edge ? USART_CR2_CPHA_MASK : 0UL) |
                   (last_bit_clock ? USART_CR2_LBCL_MASK : 0UL));
    }
}

void usart_lin_config(usart_reg_t *usart, bool enable, usart_lin_break_t length)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT((length == USART_LIN_BREAK_10_BITS) || (length == USART_LIN_BREAK_11_BITS));
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->cr2, USART_CR2_LINEN_MASK | USART_CR2_LBDL_MASK,
                   (enable ? USART_CR2_LINEN_MASK : 0UL) |
                   (length == USART_LIN_BREAK_11_BITS ? USART_CR2_LBDL_MASK : 0UL));
    }
}

void usart_irda_config(usart_reg_t *usart, bool enable, bool low_power)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->cr3, USART_CR3_IREN_MASK | USART_CR3_IRLP_MASK,
                   (enable ? USART_CR3_IREN_MASK : 0UL) | (low_power ? USART_CR3_IRLP_MASK : 0UL));
    }
}

void usart_smartcard_timing_config(usart_reg_t *usart, uint8_t guard_time,
                                   uint8_t retry_count, uint8_t block_length)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT(USART_SMARTCARD_RETRY_VALID(retry_count));
    if ((usart->cr1 & USART_CR1_UE_MASK) == 0UL) {
        MH_REG_MOD(usart->gtpr, USART_GTPR_GT_MASK,
                   MH_FIELD_PREP(USART_GTPR_GT_MASK, USART_GTPR_GT_POS, guard_time));
        MH_REG_MOD(usart->cr3, USART_CR3_SCARCNT_MASK,
                   MH_FIELD_PREP(USART_CR3_SCARCNT_MASK, USART_CR3_SCARCNT_POS, retry_count));
        MH_REG_MOD(usart->rtor, USART_RTOR_BLEN_MASK,
                   MH_FIELD_PREP(USART_RTOR_BLEN_MASK, USART_RTOR_BLEN_POS, block_length));
    }
}

void usart_it_flag_clear(usart_reg_t *usart, usart_it_mask_t it_flags)
{
    uint32_t icr = 0UL;

    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((it_flags & ~USART_IT_ALL_MASK) == 0UL);

    if ((it_flags & USART_IT_IDLE) != 0UL) {
        icr |= USART_ISR_IDLE_MASK;
    }
    if ((it_flags & USART_IT_TC) != 0UL) {
        icr |= USART_ISR_TC_MASK;
    }
    if ((it_flags & USART_IT_PE) != 0UL) {
        icr |= USART_ISR_PE_MASK;
    }
    if ((it_flags & USART_IT_ERR) != 0UL) {
        icr |= (USART_ISR_FE_MASK | USART_ISR_NF_MASK | USART_ISR_ORE_MASK);
    }
    if ((it_flags & USART_IT_CTS) != 0UL) {
        icr |= USART_ISR_CTSIF_MASK;
    }
    if ((it_flags & USART_IT_CM) != 0UL) {
        icr |= USART_ISR_CMF_MASK;
    }
    if ((it_flags & USART_IT_RTO) != 0UL) {
        icr |= USART_ISR_RTOF_MASK;
    }
    if ((it_flags & USART_IT_EOB) != 0UL) {
        icr |= USART_ICR_EOBCF_MASK;
    }
    if ((it_flags & USART_IT_LBD) != 0UL) {
        icr |= USART_ICR_LBDCF_MASK;
    }
    if ((it_flags & USART_IT_WUF) != 0UL) {
        icr |= USART_ISR_WUF_MASK;
    }
    if (icr != 0UL) {
        usart->icr = icr;
    }
}

void usart_direction_set(usart_reg_t *usart, usart_direction_mask_t directions, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((directions != 0UL) && USART_DIRECTION_VALID(directions));
    MH_REG_MOD(usart->cr1, directions, enable ? directions : 0UL);
}

void usart_msb_first_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_MOD(usart->cr2, USART_CR2_MSBFIRST_MASK, enable ? USART_CR2_MSBFIRST_MASK : 0UL);
}

void usart_data_invert_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_MOD(usart->cr2, USART_CR2_DATAINV_MASK, enable ? USART_CR2_DATAINV_MASK : 0UL);
}

void usart_dma_disable_on_rx_error_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_MOD(usart->cr3, USART_CR3_DDRE_MASK, enable ? USART_CR3_DDRE_MASK : 0UL);
}

void usart_mute_mode_set(usart_reg_t *usart, bool enable)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_REG_MOD(usart->cr1, USART_CR1_MME_MASK, enable ? USART_CR1_MME_MASK : 0UL);
}

void usart_mute_address_config(usart_reg_t *usart, uint8_t address, bool seven_bit,
                               usart_mute_wakeup_t wakeup)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_ASSERT(USART_MUTE_WAKEUP_VALID(wakeup));
    MH_ASSERT(address <= (seven_bit ? 0x7FU : 0x0FU));
    MH_REG_MOD(usart->cr1, USART_CR1_WAKE_MASK,
               (wakeup == USART_MUTE_ON_ADDRESS) ? USART_CR1_WAKE_MASK : 0UL);
    MH_REG_MOD(usart->cr2, USART_CR2_ADD_MASK | USART_CR2_ADDM7_MASK,
               MH_FIELD_PREP(USART_CR2_ADD_MASK, USART_CR2_ADD_POS, address) |
                   (seven_bit ? USART_CR2_ADDM7_MASK : 0UL));
}

void usart_request(usart_reg_t *usart, usart_request_mask_t requests)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(USART_REQUESTS_VALID(requests));
    usart->rqr = (uint32_t)requests;
}

void usart_prescaler_set(usart_reg_t *usart, uint8_t prescaler)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_MOD(usart->gtpr, USART_GTPR_PSC_MASK, (uint32_t)prescaler);
}

void usart_oversampling8_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_SET(usart->cr1, USART_CR1_OVER8_MASK);
}

void usart_oversampling8_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_CLR(usart->cr1, USART_CR1_OVER8_MASK);
}

void usart_onebit_enable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_SET(usart->cr3, USART_CR3_ONEBIT_MASK);
}

void usart_onebit_disable(usart_reg_t *usart)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT((usart->cr1 & USART_CR1_UE_MASK) == 0UL);
    MH_REG_CLR(usart->cr3, USART_CR3_ONEBIT_MASK);
}

void usart_sync_clock_cfg_default(usart_sync_clock_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->enable         = false;
    cfg->idle_high      = false;
    cfg->second_edge    = false;
    cfg->last_bit_clock = false;
}

void usart_sync_clock_init(usart_reg_t *usart, const usart_sync_clock_cfg_t *cfg)
{
    MH_ASSERT(USART_INSTANCE_VALID(usart));
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    usart_sync_clock_config(usart, cfg->enable, cfg->idle_high, cfg->second_edge,
                            cfg->last_bit_clock);
}
