/**
 * @file    mh2030b_spi.h
 * @brief   SPI and I2S peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_SPI_H
#define MH2030B_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define SPI_INSTANCE_VALID(x)  (((x) == SPI1) || ((x) == SPI2))
#define SPI_DATA_BITS_VALID(x) (((x) >= 4U) && ((x) <= 16U))

/* SPI DMA requests */
#define SPI_DMA_RX           SPI_CR2_RXDMAEN_MASK
#define SPI_DMA_TX           SPI_CR2_TXDMAEN_MASK

/** @brief Bitwise OR of SPI_DMA_* constants. */
typedef uint32_t spi_dma_mask_t;

#define SPI_DMA_ALL_MASK     (SPI_DMA_RX | SPI_DMA_TX)

/* SPI status flags */
#define SPI_FLAG_RXNE        SPI_SR_RXNE_MASK
#define SPI_FLAG_TXE         SPI_SR_TXE_MASK
#define SPI_FLAG_CHSIDE      SPI_SR_CHSIDE_MASK
#define SPI_FLAG_UDR         SPI_SR_UDR_MASK
#define SPI_FLAG_CRCERR      SPI_SR_CRCERR_MASK
#define SPI_FLAG_MODF        SPI_SR_MODF_MASK
#define SPI_FLAG_OVR         SPI_SR_OVR_MASK
#define SPI_FLAG_BSY         SPI_SR_BSY_MASK
#define SPI_FLAG_FRE         SPI_SR_FRE_MASK

/** @brief Bitwise OR of SPI_FLAG_* constants. */
typedef uint32_t spi_flag_mask_t;

#define SPI_FLAG_ALL_MASK \
    (SPI_FLAG_RXNE | SPI_FLAG_TXE | SPI_FLAG_CHSIDE | SPI_FLAG_UDR | SPI_FLAG_CRCERR | \
     SPI_FLAG_MODF | SPI_FLAG_OVR | SPI_FLAG_BSY | SPI_FLAG_FRE)

/* SPI interrupt sources */
#define SPI_IT_ERR           SPI_CR2_ERRIE_MASK
#define SPI_IT_RXNE          SPI_CR2_RXNEIE_MASK
#define SPI_IT_TXE           SPI_CR2_TXEIE_MASK

/** @brief Bitwise OR of SPI_IT_* constants. */
typedef uint32_t spi_it_mask_t;

#define SPI_IT_ALL_MASK      (SPI_IT_ERR | SPI_IT_RXNE | SPI_IT_TXE)

/**
 * @brief SPI operating direction.
 */
typedef enum {
    SPI_DIR_2LINES_FULL_DUPLEX = 0U,
    SPI_DIR_2LINES_RXONLY      = 1U,
    SPI_DIR_1LINE_RX           = 2U,
    SPI_DIR_1LINE_TX           = 3U
} spi_dir_t;

#define SPI_DIR_VALID(x) ((uint32_t)(x) <= (uint32_t)SPI_DIR_1LINE_TX)

/**
 * @brief SPI role selection.
 */
typedef enum {
    SPI_MODE_SLAVE  = 0U,
    SPI_MODE_MASTER = 1U
} spi_mode_t;

#define SPI_MODE_VALID(x) (((x) == SPI_MODE_SLAVE) || ((x) == SPI_MODE_MASTER))

/**
 * @brief SPI clock polarity.
 */
typedef enum {
    SPI_CPOL_LOW  = 0U,
    SPI_CPOL_HIGH = 1U
} spi_cpol_t;

#define SPI_CPOL_VALID(x) (((x) == SPI_CPOL_LOW) || ((x) == SPI_CPOL_HIGH))

/**
 * @brief SPI clock phase.
 */
typedef enum {
    SPI_CPHA_1EDGE = 0U,
    SPI_CPHA_2EDGE = 1U
} spi_cpha_t;

#define SPI_CPHA_VALID(x) (((x) == SPI_CPHA_1EDGE) || ((x) == SPI_CPHA_2EDGE))

/**
 * @brief SPI NSS management mode.
 */
typedef enum {
    SPI_NSS_HARD = 0U,
    SPI_NSS_SOFT = 1U
} spi_nss_t;

#define SPI_NSS_VALID(x) (((x) == SPI_NSS_HARD) || ((x) == SPI_NSS_SOFT))

/**
 * @brief SPI baud rate prescaler.
 */
typedef enum {
    SPI_PRESCALER_2   = 0U,
    SPI_PRESCALER_4   = 1U,
    SPI_PRESCALER_8   = 2U,
    SPI_PRESCALER_16  = 3U,
    SPI_PRESCALER_32  = 4U,
    SPI_PRESCALER_64  = 5U,
    SPI_PRESCALER_128 = 6U,
    SPI_PRESCALER_256 = 7U
} spi_prescaler_t;

#define SPI_PRESCALER_VALID(x) ((uint32_t)(x) <= (uint32_t)SPI_PRESCALER_256)

/**
 * @brief SPI bit transmission order.
 */
typedef enum {
    SPI_FIRSTBIT_MSB = 0U,
    SPI_FIRSTBIT_LSB = 1U
} spi_firstbit_t;

#define SPI_FIRSTBIT_VALID(x) (((x) == SPI_FIRSTBIT_MSB) || ((x) == SPI_FIRSTBIT_LSB))

/**
 * @brief SPI RX FIFO threshold.
 */
typedef enum {
    SPI_RX_FIFO_HALF    = 0U, /*!< RXNE set when FIFO >= 16-bit */
    SPI_RX_FIFO_QUARTER = 1U  /*!< RXNE set when FIFO >= 8-bit */
} spi_rx_fifo_th_t;

#define SPI_RX_FIFO_TH_VALID(x) (((x) == SPI_RX_FIFO_HALF) || ((x) == SPI_RX_FIFO_QUARTER))

/**
 * @brief SPI configuration structure.
 */
typedef struct {
    spi_dir_t       direction; /*!< Data line direction */
    spi_mode_t      mode;      /*!< Master or slave role */
    uint8_t         data_bits; /*!< Data frame width: 4..16 bits */
    spi_cpol_t      cpol;      /*!< Clock polarity */
    spi_cpha_t      cpha;      /*!< Clock phase */
    spi_nss_t       nss;       /*!< Hardware or software NSS management */
    spi_prescaler_t prescaler; /*!< Baud rate clock divider */
    spi_firstbit_t  first_bit; /*!< MSB or LSB first */
    uint16_t        crc_poly;  /*!< CRC polynomial value */
} spi_cfg_t;

/**
 * @brief I2S operating mode.
 */
typedef enum {
    I2S_MODE_SLAVE_TX  = 0U,
    I2S_MODE_SLAVE_RX  = 1U,
    I2S_MODE_MASTER_TX = 2U,
    I2S_MODE_MASTER_RX = 3U
} i2s_mode_t;

#define I2S_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)I2S_MODE_MASTER_RX)

/**
 * @brief I2S audio protocol standard.
 */
typedef enum {
    I2S_STD_PHILIPS   = 0U,
    I2S_STD_MSB       = 1U,
    I2S_STD_LSB       = 2U,
    I2S_STD_PCM_SHORT = 3U,
    I2S_STD_PCM_LONG  = 4U
} i2s_std_t;

#define I2S_STD_VALID(x) ((uint32_t)(x) <= (uint32_t)I2S_STD_PCM_LONG)

/**
 * @brief I2S data format.
 */
typedef enum {
    I2S_FMT_16B          = 0U,
    I2S_FMT_16B_EXTENDED = 1U,
    I2S_FMT_24B          = 2U,
    I2S_FMT_32B          = 3U
} i2s_fmt_t;

#define I2S_FMT_VALID(x) ((uint32_t)(x) <= (uint32_t)I2S_FMT_32B)

/**
 * @brief I2S configuration structure.
 */
typedef struct {
    i2s_mode_t mode;       /*!< Master/slave TX/RX mode */
    i2s_std_t  standard;   /*!< I2S audio standard */
    i2s_fmt_t  data_fmt;   /*!< Data and channel bit length */
    bool       mclk_out;   /*!< Enable master clock output */
    uint32_t   audio_freq; /*!< Audio sampling frequency in Hz */
    spi_cpol_t cpol;       /*!< Steady-state clock polarity */
} i2s_cfg_t;

/**
 * @brief Reset an SPI/I2S peripheral via RCC.
 * @param spi  SPI instance (SPI1 or SPI2).
 */
void spi_deinit(spi_reg_t *spi);

/**
 * @brief Fill an spi_cfg_t structure with default 8-bit slave values.
 * @param cfg  Pointer to SPI configuration structure.
 */
void spi_cfg_default(spi_cfg_t *cfg);

/**
 * @brief Initialize an SPI peripheral with the specified configuration.
 * @param spi  SPI instance (SPI1 or SPI2).
 * @param cfg  Pointer to SPI configuration structure.
 */
void spi_init(spi_reg_t *spi, const spi_cfg_t *cfg);

/**
 * @brief Enable an SPI peripheral.
 * @param spi  SPI instance (SPI1 or SPI2).
 */
void spi_enable(spi_reg_t *spi);

/**
 * @brief Disable an SPI peripheral.
 * @param spi  SPI instance (SPI1 or SPI2).
 */
void spi_disable(spi_reg_t *spi);

/**
 * @brief Set the RX FIFO threshold that triggers RXNE.
 * @param spi        SPI instance (SPI1 or SPI2).
 * @param threshold  SPI_RX_FIFO_HALF (16-bit) or SPI_RX_FIFO_QUARTER (8-bit).
 */
void spi_rx_fifo_threshold_set(spi_reg_t *spi, spi_rx_fifo_th_t threshold);

/**
 * @brief Drive the internal software slave select (SSI) bit.
 * @param spi   SPI instance (SPI1 or SPI2).
 * @param high  true to set SSI high, false to clear SSI low.
 */
void spi_nss_internal_set(spi_reg_t *spi, bool high);

/**
 * @brief Write an 8-bit byte to the SPI data register.
 * @param spi   SPI instance (SPI1 or SPI2).
 * @param data  Byte to transmit.
 */
void spi_data_send8(spi_reg_t *spi, uint8_t data);

/**
 * @brief Read an 8-bit byte from the SPI data register.
 * @param spi  SPI instance (SPI1 or SPI2).
 * @retval Received byte.
 */
uint8_t spi_data_recv8(const spi_reg_t *spi);

/**
 * @brief Write a 16-bit half-word to the SPI data register.
 * @param spi   SPI instance (SPI1 or SPI2).
 * @param data  Half-word to transmit.
 */
void spi_data_send16(spi_reg_t *spi, uint16_t data);

/**
 * @brief Read a 16-bit half-word from the SPI data register.
 * @param spi  SPI instance (SPI1 or SPI2).
 * @retval Received half-word.
 */
uint16_t spi_data_recv16(const spi_reg_t *spi);

/**
 * @brief Enable SPI DMA request lines.
 * @param spi       SPI instance (SPI1 or SPI2).
 * @param dma_mask  Bitmask of SPI_DMA_RX / SPI_DMA_TX.
 */
void spi_dma_enable(spi_reg_t *spi, spi_dma_mask_t dma_mask);

/**
 * @brief Disable SPI DMA request lines.
 * @param spi       SPI instance (SPI1 or SPI2).
 * @param dma_mask  Bitmask of SPI_DMA_RX / SPI_DMA_TX.
 */
void spi_dma_disable(spi_reg_t *spi, spi_dma_mask_t dma_mask);

/**
 * @brief Enable SPI interrupt sources.
 * @param spi      SPI instance (SPI1 or SPI2).
 * @param it_mask  Bitmask of SPI_IT_* sources to enable.
 */
void spi_it_enable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief Disable SPI interrupt sources.
 * @param spi      SPI instance (SPI1 or SPI2).
 * @param it_mask  Bitmask of SPI_IT_* sources to disable.
 */
void spi_it_disable(spi_reg_t *spi, spi_it_mask_t it_mask);

/**
 * @brief Check whether an SPI status flag is set.
 * @param spi   SPI instance (SPI1 or SPI2).
 * @param flag  SPI_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool spi_flag_get(const spi_reg_t *spi, spi_flag_mask_t flag);

/* I2S interface */

/**
 * @brief Fill an i2s_cfg_t structure with default 44.1 kHz Philips 16-bit settings.
 * @param cfg  Pointer to I2S configuration structure.
 */
void i2s_cfg_default(i2s_cfg_t *cfg);

/**
 * @brief Initialize an SPI peripheral in I2S audio mode.
 * @param spi  SPI/I2S instance (SPI1 or SPI2).
 * @param cfg  Pointer to I2S configuration structure.
 */
void i2s_init(spi_reg_t *spi, const i2s_cfg_t *cfg);

/**
 * @brief Enable the I2S peripheral.
 * @param spi  SPI/I2S instance (SPI1 or SPI2).
 */
void i2s_enable(spi_reg_t *spi);

/**
 * @brief Disable the I2S peripheral.
 * @param spi  SPI/I2S instance (SPI1 or SPI2).
 */
void i2s_disable(spi_reg_t *spi);

/** @brief Enable ssoe. */
void spi_ssoe_enable(spi_reg_t *spi);

/** @brief Disable ssoe. */
void spi_ssoe_disable(spi_reg_t *spi);

typedef enum {
    SPI_SINGLE_WIRE_RX = 0U,
    SPI_SINGLE_WIRE_TX = 1U
} spi_single_wire_dir_t;

typedef enum {
    SPI_FIFO_EMPTY = 0U,
    SPI_FIFO_QUARTER = 1U,
    SPI_FIFO_HALF = 2U,
    SPI_FIFO_FULL = 3U
} spi_fifo_level_t;

typedef enum {
    SPI_CRC_8BIT = 0U,
    SPI_CRC_16BIT = 1U
} spi_crc_length_t;

#define SPI_DMA_ODD_RX SPI_CR2_LDMA_RX_MASK
#define SPI_DMA_ODD_TX SPI_CR2_LDMA_TX_MASK
typedef uint32_t spi_dma_odd_mask_t;

/** @brief Read the selected enabled SPI/I2S interrupt status. */
bool spi_it_flag_get(const spi_reg_t *spi, spi_it_mask_t flags);

/** @brief Set frame size and matching RX threshold while SPI is disabled. */
void spi_data_bits_set(spi_reg_t *spi, uint8_t bits);

/** @brief Set the direction of an already configured single-wire SPI. */
void spi_single_wire_direction_set(spi_reg_t *spi, spi_single_wire_dir_t direction);

/** @brief Select odd final DMA frame counts for the specified directions. */
void spi_dma_last_transfer_set(spi_reg_t *spi, spi_dma_odd_mask_t odd_mask);

/** @brief Read the RX FIFO fill level. */
spi_fifo_level_t spi_rx_fifo_level_get(const spi_reg_t *spi);

/** @brief Read the TX FIFO fill level. */
spi_fifo_level_t spi_tx_fifo_level_get(const spi_reg_t *spi);

/** @brief Configure ti mode while SPI is disabled. */
void spi_ti_mode_set(spi_reg_t *spi, bool enable);

/** @brief Configure nss pulse while SPI is disabled. */
void spi_nss_pulse_set(spi_reg_t *spi, bool enable);

/** @brief Configure crc enable while SPI is disabled. */
void spi_crc_enable_set(spi_reg_t *spi, bool enable);

/** @brief Set the CRC length while SPI is disabled. */
void spi_crc_length_set(spi_reg_t *spi, spi_crc_length_t length);

/** @brief Request CRC transmission after the current data frame. */
void spi_crc_transmit(spi_reg_t *spi);

/** @brief Clear the SPI CRC error flag. */
void spi_crc_error_clear(spi_reg_t *spi);

/** @brief Read the CRC rx. */
uint16_t spi_crc_rx_get(const spi_reg_t *spi);

/** @brief Read the CRC tx. */
uint16_t spi_crc_tx_get(const spi_reg_t *spi);

/** @brief Read the CRC polynomial. */
uint16_t spi_crc_polynomial_get(const spi_reg_t *spi);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_SPI_H */
