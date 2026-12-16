/**
 * @file    mh2030b_spi.c
 * @brief   SPI and I2S peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_spi.h"
#include "mh2030b_rcc.h"

#define SPI_DS_DEFAULT_8BIT     (7UL)
#define SPI_DATA_BITS_BYTE_MAX  (8U)
#define I2S_MCLK_DIV            (256UL)
#define I2S_FRAME_BITS_16       (32UL)
#define I2S_ROUND_SCALE         (10UL)
#define I2S_ROUND_HALF          (5UL)
#define I2S_DIV_MIN             (2UL)
#define I2S_DIV_MAX             (0xFFUL)

void spi_deinit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    if (spi == SPI1) {
        rcc_apb2_reset_enable(RCC_APB2_SPI1);
        rcc_apb2_reset_disable(RCC_APB2_SPI1);
    } else if (spi == SPI2) {
        rcc_apb1_reset_enable(RCC_APB1_SPI2);
        rcc_apb1_reset_disable(RCC_APB1_SPI2);
    }
}

void spi_cfg_default(spi_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->direction = SPI_DIR_2LINES_FULL_DUPLEX;
    cfg->mode      = SPI_MODE_SLAVE;
    cfg->data_bits = 8U;
    cfg->cpol      = SPI_CPOL_LOW;
    cfg->cpha      = SPI_CPHA_1EDGE;
    cfg->nss       = SPI_NSS_HARD;
    cfg->prescaler = SPI_PRESCALER_2;
    cfg->first_bit = SPI_FIRSTBIT_MSB;
    cfg->crc_poly  = 7U;
}

void spi_init(spi_reg_t *spi, const spi_cfg_t *cfg)
{
    uint32_t cr1 = 0UL;
    uint32_t ds;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);
    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(SPI_DIR_VALID(cfg->direction));
    MH_ASSERT(SPI_MODE_VALID(cfg->mode));
    MH_ASSERT(SPI_DATA_BITS_VALID(cfg->data_bits));
    MH_ASSERT(SPI_CPOL_VALID(cfg->cpol));
    MH_ASSERT(SPI_CPHA_VALID(cfg->cpha));
    MH_ASSERT(SPI_NSS_VALID(cfg->nss));
    MH_ASSERT(SPI_PRESCALER_VALID(cfg->prescaler));
    MH_ASSERT(SPI_FIRSTBIT_VALID(cfg->first_bit));

    MH_REG_CLR(spi->cr1, SPI_CR1_SPE_MASK);
    MH_REG_CLR(spi->i2scfgr, SPI_I2SCFGR_I2SMOD_MASK);

    if (cfg->direction == SPI_DIR_2LINES_RXONLY) {
        cr1 |= SPI_CR1_RXONLY_MASK;
    } else if (cfg->direction == SPI_DIR_1LINE_RX) {
        cr1 |= SPI_CR1_BIDIMODE_MASK;
    } else if (cfg->direction == SPI_DIR_1LINE_TX) {
        cr1 |= SPI_CR1_BIDIMODE_MASK | SPI_CR1_BIDIOE_MASK;
    }

    if (cfg->mode == SPI_MODE_MASTER) {
        cr1 |= SPI_CR1_MSTR_MASK | SPI_CR1_SSI_MASK;
    }
    if (cfg->cpol == SPI_CPOL_HIGH) {
        cr1 |= SPI_CR1_CPOL_MASK;
    }
    if (cfg->cpha == SPI_CPHA_2EDGE) {
        cr1 |= SPI_CR1_CPHA_MASK;
    }
    if (cfg->nss == SPI_NSS_SOFT) {
        cr1 |= SPI_CR1_SSM_MASK;
    }
    if (cfg->first_bit == SPI_FIRSTBIT_LSB) {
        cr1 |= SPI_CR1_LSBFIRST_MASK;
    }
    cr1 |= MH_FIELD_PREP(SPI_CR1_BR_MASK, SPI_CR1_BR_POS, cfg->prescaler);

    spi->cr1 = cr1;

    ds = SPI_DATA_BITS_VALID(cfg->data_bits) ? (uint32_t)(cfg->data_bits - 1U) : SPI_DS_DEFAULT_8BIT;
    MH_REG_MOD(spi->cr2, SPI_CR2_DS_MASK | SPI_CR2_FRXTH_MASK,
               MH_FIELD_PREP(SPI_CR2_DS_MASK, SPI_CR2_DS_POS, ds) |
               ((cfg->data_bits <= SPI_DATA_BITS_BYTE_MAX) ? SPI_CR2_FRXTH_MASK : 0UL));

    spi->crcpr = (uint32_t)cfg->crc_poly;
}

void spi_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_SET(spi->cr1, SPI_CR1_SPE_MASK);
}

void spi_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_CLR(spi->cr1, SPI_CR1_SPE_MASK);
}

void spi_rx_fifo_threshold_set(spi_reg_t *spi, spi_rx_fifo_th_t threshold)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_RX_FIFO_TH_VALID(threshold));

    if (threshold == SPI_RX_FIFO_QUARTER) {
        MH_REG_SET(spi->cr2, SPI_CR2_FRXTH_MASK);
    } else {
        MH_REG_CLR(spi->cr2, SPI_CR2_FRXTH_MASK);
    }
}

void spi_nss_internal_set(spi_reg_t *spi, bool high)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));

    if (high) {
        MH_REG_SET(spi->cr1, SPI_CR1_SSI_MASK);
    } else {
        MH_REG_CLR(spi->cr1, SPI_CR1_SSI_MASK);
    }
}

void spi_data_send8(spi_reg_t *spi, uint8_t data)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    *(__IO uint8_t *)&spi->dr = data;
}

uint8_t spi_data_recv8(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return *(__I uint8_t *)&spi->dr;
}

void spi_data_send16(spi_reg_t *spi, uint16_t data)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    *(__IO uint16_t *)&spi->dr = data;
}

uint16_t spi_data_recv16(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return *(__I uint16_t *)&spi->dr;
}

void spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((dma_mask & ~SPI_DMA_ALL_MASK) == 0UL);
    MH_REG_SET(spi->cr2, dma_mask & SPI_DMA_ALL_MASK);
}

void spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((dma_mask & ~SPI_DMA_ALL_MASK) == 0UL);
    MH_REG_CLR(spi->cr2, dma_mask & SPI_DMA_ALL_MASK);
}

void spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((it_mask & ~SPI_IT_ALL_MASK) == 0UL);
    MH_REG_SET(spi->cr2, it_mask & SPI_IT_ALL_MASK);
}

void spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((it_mask & ~SPI_IT_ALL_MASK) == 0UL);
    MH_REG_CLR(spi->cr2, it_mask & SPI_IT_ALL_MASK);
}

bool spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((flag & ~SPI_FLAG_ALL_MASK) == 0UL);
    return (spi->sr & flag) != 0UL;
}

void i2s_cfg_default(i2s_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);
    if (cfg == NULL) {
        return;
    }

    cfg->mode       = I2S_MODE_SLAVE_TX;
    cfg->standard   = I2S_STD_PHILIPS;
    cfg->data_fmt   = I2S_FMT_16B;
    cfg->mclk_out   = false;
    cfg->audio_freq = 44100UL;
    cfg->cpol       = SPI_CPOL_LOW;
}

void i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg)
{
    rcc_clocks_t clocks;
    uint32_t     i2scfgr    = SPI_I2SCFGR_I2SMOD_MASK;
    uint32_t     packet_len = 1UL;
    uint32_t     i2sdiv     = I2S_DIV_MIN;
    uint32_t     i2sodd     = 0UL;
    uint32_t     tmp;

    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(cfg != NULL);
    if ((spi == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(I2S_MODE_VALID(cfg->mode));
    MH_ASSERT(I2S_STD_VALID(cfg->standard));
    MH_ASSERT(I2S_FMT_VALID(cfg->data_fmt));
    MH_ASSERT(SPI_CPOL_VALID(cfg->cpol));

    spi->i2scfgr &= ~SPI_I2SCFGR_CLEAR_MASK;
    spi->i2spr    = SPI_I2SPR_RESET_VAL;

    i2scfgr |= MH_FIELD_PREP(SPI_I2SCFGR_I2SCFG_MASK, SPI_I2SCFGR_I2SCFG_POS, cfg->mode);
    if (cfg->standard == I2S_STD_PCM_LONG) {
        i2scfgr |= SPI_I2SCFGR_I2SSTD_PCM | SPI_I2SCFGR_PCMSYNC_MASK;
    } else {
        i2scfgr |= MH_FIELD_PREP(SPI_I2SCFGR_I2SSTD_MASK, SPI_I2SCFGR_I2SSTD_POS, cfg->standard);
    }

    switch (cfg->data_fmt) {
    case I2S_FMT_16B_EXTENDED:
        i2scfgr |= SPI_I2SCFGR_CHLEN_MASK;
        packet_len = 2UL;
        break;
    case I2S_FMT_24B:
        i2scfgr |= SPI_I2SCFGR_DATLEN_24B | SPI_I2SCFGR_CHLEN_MASK;
        packet_len = 2UL;
        break;
    case I2S_FMT_32B:
        i2scfgr |= SPI_I2SCFGR_DATLEN_32B | SPI_I2SCFGR_CHLEN_MASK;
        packet_len = 2UL;
        break;
    default:
        packet_len = 1UL;
        break;
    }

    if (cfg->cpol == SPI_CPOL_HIGH) {
        i2scfgr |= SPI_I2SCFGR_CKPOL_MASK;
    }

    if (cfg->audio_freq > 0UL) {
        rcc_clocks_get(&clocks);
        if (cfg->mclk_out) {
            tmp = (((clocks.sysclk / I2S_MCLK_DIV) * I2S_ROUND_SCALE) / cfg->audio_freq) +
                  I2S_ROUND_HALF;
        } else {
            tmp = (((clocks.sysclk / (I2S_FRAME_BITS_16 * packet_len)) * I2S_ROUND_SCALE) /
                   cfg->audio_freq) + I2S_ROUND_HALF;
        }
        tmp    = tmp / I2S_ROUND_SCALE;
        i2sodd = tmp & 1UL;
        i2sdiv = (tmp - i2sodd) / 2UL;
        if ((i2sdiv < I2S_DIV_MIN) || (i2sdiv > I2S_DIV_MAX)) {
            i2sdiv = I2S_DIV_MIN;
            i2sodd = 0UL;
        }
    }

    spi->i2spr   = (i2sdiv & SPI_I2SPR_I2SDIV_MASK) |
                   ((i2sodd != 0UL) ? SPI_I2SPR_ODD_MASK : 0UL) |
                   (cfg->mclk_out ? SPI_I2SPR_MCKOE_MASK : 0UL);
    spi->i2scfgr = i2scfgr;
}

void i2s_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_SET(spi->i2scfgr, SPI_I2SCFGR_I2SE_MASK);
}

void i2s_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_CLR(spi->i2scfgr, SPI_I2SCFGR_I2SE_MASK);
}

void spi_ssoe_enable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_SET(spi->cr2, SPI_CR2_SSOE_MASK);
}

void spi_ssoe_disable(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_CLR(spi->cr2, SPI_CR2_SSOE_MASK);
}

bool spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t flags)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((flags & ~SPI_IT_ALL_MASK) == 0UL);

    const uint32_t enabled = spi->cr2 & flags;
    const uint32_t pending = spi->sr;
    return (((enabled & SPI_IT_RXNE) != 0UL) && ((pending & SPI_FLAG_RXNE) != 0UL)) ||
           (((enabled & SPI_IT_TXE) != 0UL) && ((pending & SPI_FLAG_TXE) != 0UL)) ||
           (((enabled & SPI_IT_ERR) != 0UL) &&
            ((pending & (SPI_FLAG_UDR | SPI_FLAG_CRCERR | SPI_FLAG_MODF | SPI_FLAG_OVR | SPI_FLAG_FRE)) != 0UL));
}

void spi_data_bits_set(spi_reg_t *spi, uint8_t bits)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT(SPI_DATA_BITS_VALID(bits));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL);
    if (SPI_DATA_BITS_VALID(bits) && ((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL)) {
        MH_REG_MOD(spi->cr2, SPI_CR2_DS_MASK | SPI_CR2_FRXTH_MASK,
                   MH_FIELD_PREP(SPI_CR2_DS_MASK, SPI_CR2_DS_POS, bits - 1U) |
                   ((bits <= SPI_DATA_BITS_BYTE_MAX) ? SPI_CR2_FRXTH_MASK : 0UL));
    }
}

void spi_single_wire_direction_set(spi_reg_t *spi, spi_single_wire_dir_t direction)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_BIDIMODE_MASK) != 0UL);
    MH_ASSERT((direction == SPI_SINGLE_WIRE_RX) || (direction == SPI_SINGLE_WIRE_TX));
    MH_REG_MOD(spi->cr1, SPI_CR1_BIDIOE_MASK,
               direction == SPI_SINGLE_WIRE_TX ? SPI_CR1_BIDIOE_MASK : 0UL);
}

void spi_dma_last_transfer_set(spi_reg_t *spi, spi_dma_odd_mask_t odd_mask)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((odd_mask & ~(SPI_DMA_ODD_RX | SPI_DMA_ODD_TX)) == 0UL);
    MH_REG_MOD(spi->cr2, SPI_DMA_ODD_RX | SPI_DMA_ODD_TX,
               odd_mask & (SPI_DMA_ODD_RX | SPI_DMA_ODD_TX));
}

spi_fifo_level_t spi_rx_fifo_level_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (spi_fifo_level_t)MH_FIELD_GET(SPI_SR_FRLVL_MASK, SPI_SR_FRLVL_POS, spi->sr);
}

spi_fifo_level_t spi_tx_fifo_level_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (spi_fifo_level_t)MH_FIELD_GET(SPI_SR_FTLVL_MASK, SPI_SR_FTLVL_POS, spi->sr);
}

void spi_ti_mode_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi) && ((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL));
    MH_REG_MOD(spi->cr2, SPI_CR2_FRF_MASK, enable ? SPI_CR2_FRF_MASK : 0UL);
}

void spi_nss_pulse_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi) && ((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL));
    MH_REG_MOD(spi->cr2, SPI_CR2_NSSP_MASK, enable ? SPI_CR2_NSSP_MASK : 0UL);
}

void spi_crc_enable_set(spi_reg_t *spi, bool enable)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi) && ((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL));
    MH_REG_MOD(spi->cr1, SPI_CR1_CRCEN_MASK, enable ? SPI_CR1_CRCEN_MASK : 0UL);
}

void spi_crc_length_set(spi_reg_t *spi, spi_crc_length_t length)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_ASSERT((spi->cr1 & SPI_CR1_SPE_MASK) == 0UL);
    MH_ASSERT((length == SPI_CRC_8BIT) || (length == SPI_CRC_16BIT));
    MH_REG_MOD(spi->cr1, SPI_CR1_CRCL_MASK, length == SPI_CRC_16BIT ? SPI_CR1_CRCL_MASK : 0UL);
}

void spi_crc_transmit(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    MH_REG_SET(spi->cr1, SPI_CR1_CRCNEXT_MASK);
}

void spi_crc_error_clear(spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    spi->sr = (uint16_t)~SPI_SR_CRCERR_MASK;
}

uint16_t spi_crc_rx_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (uint16_t)spi->rxcrcr;
}

uint16_t spi_crc_tx_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (uint16_t)spi->txcrcr;
}

uint16_t spi_crc_polynomial_get(const spi_reg_t *spi)
{
    MH_ASSERT(SPI_INSTANCE_VALID(spi));
    return (uint16_t)spi->crcpr;
}
