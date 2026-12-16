/**
 * @file    mh2030b_i2c.h
 * @brief   I2C peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_I2C_H
#define MH2030B_I2C_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define I2C_INSTANCE_VALID(x) (((x) == I2C1) || ((x) == I2C2))
#define I2C_DNF_VALID(x)      ((x) <= 15U)

/* I2C status flags (ISR bits) */
#define I2C_FLAG_TXE          I2C_ISR_TXE_MASK
#define I2C_FLAG_TXIS         I2C_ISR_TXIS_MASK
#define I2C_FLAG_RXNE         I2C_ISR_RXNE_MASK
#define I2C_FLAG_ADDR         I2C_ISR_ADDR_MASK
#define I2C_FLAG_NACKF        I2C_ISR_NACKF_MASK
#define I2C_FLAG_STOPF        I2C_ISR_STOPF_MASK
#define I2C_FLAG_TC           I2C_ISR_TC_MASK
#define I2C_FLAG_TCR          I2C_ISR_TCR_MASK
#define I2C_FLAG_BERR         I2C_ISR_BERR_MASK
#define I2C_FLAG_ARLO         I2C_ISR_ARLO_MASK
#define I2C_FLAG_OVR          I2C_ISR_OVR_MASK
#define I2C_FLAG_PECERR       I2C_ISR_PECERR_MASK
#define I2C_FLAG_TIMEOUT      I2C_ISR_TIMEOUT_MASK
#define I2C_FLAG_ALERT        I2C_ISR_ALERT_MASK
#define I2C_FLAG_BUSY         I2C_ISR_BUSY_MASK

/** @brief Bitwise OR of I2C_FLAG_* constants. */
typedef uint32_t i2c_flag_mask_t;

#define I2C_FLAG_ALL_MASK \
    (I2C_FLAG_TXE | I2C_FLAG_TXIS | I2C_FLAG_RXNE | I2C_FLAG_ADDR | I2C_FLAG_NACKF | \
     I2C_FLAG_STOPF | I2C_FLAG_TC | I2C_FLAG_TCR | I2C_FLAG_BERR | I2C_FLAG_ARLO | \
     I2C_FLAG_OVR | I2C_FLAG_PECERR | I2C_FLAG_TIMEOUT | I2C_FLAG_ALERT | I2C_FLAG_BUSY)

/* I2C interrupt enable bitmasks (CR1 bits) */
#define I2C_IT_TXI            I2C_CR1_TXIE_MASK
#define I2C_IT_RXI            I2C_CR1_RXIE_MASK
#define I2C_IT_ADDRI          I2C_CR1_ADDRIE_MASK
#define I2C_IT_NACKI          I2C_CR1_NACKIE_MASK
#define I2C_IT_STOPI          I2C_CR1_STOPIE_MASK
#define I2C_IT_TCI            I2C_CR1_TCIE_MASK
#define I2C_IT_ERRI           I2C_CR1_ERRIE_MASK

/** @brief Bitwise OR of I2C_IT_* constants. */
typedef uint32_t i2c_it_mask_t;

#define I2C_IT_ALL_MASK \
    (I2C_IT_TXI | I2C_IT_RXI | I2C_IT_ADDRI | I2C_IT_NACKI | I2C_IT_STOPI | I2C_IT_TCI | \
     I2C_IT_ERRI)

/* I2C DMA request bitmasks */
#define I2C_DMA_TX            I2C_CR1_TXDMAEN_MASK
#define I2C_DMA_RX            I2C_CR1_RXDMAEN_MASK

/** @brief Bitwise OR of I2C_DMA_* constants. */
typedef uint32_t i2c_dma_mask_t;

#define I2C_DMA_ALL_MASK      (I2C_DMA_TX | I2C_DMA_RX)

/**
 * @brief I2C operating mode.
 */
typedef enum {
    I2C_MODE_I2C         = 0U,
    I2C_MODE_SMBUS_DEVICE   = 1U,
    I2C_MODE_SMBUS_HOST  = 2U
} i2c_mode_t;

#define I2C_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)I2C_MODE_SMBUS_HOST)

/**
 * @brief I2C own address width.
 */
typedef enum {
    I2C_ADDR_7BIT  = 0U,
    I2C_ADDR_10BIT = 1U
} i2c_addr_mode_t;

#define I2C_ADDR_MODE_VALID(x) (((x) == I2C_ADDR_7BIT) || ((x) == I2C_ADDR_10BIT))

/**
 * @brief I2C transfer end mode.
 */
typedef enum {
    I2C_END_SOFT   = 0U,
    I2C_END_AUTO   = 1U,
    I2C_END_RELOAD = 2U
} i2c_end_mode_t;

#define I2C_END_MODE_VALID(x) ((uint32_t)(x) <= (uint32_t)I2C_END_RELOAD)

/**
 * @brief I2C start/stop request action.
 */
typedef enum {
    I2C_REQ_NONE        = 0U,
    I2C_REQ_START_WRITE = 1U,
    I2C_REQ_START_READ  = 2U,
    I2C_REQ_STOP        = 3U
} i2c_req_t;

#define I2C_REQ_VALID(x) ((uint32_t)(x) <= (uint32_t)I2C_REQ_STOP)

/**
 * @brief I2C configuration structure.
 */
typedef struct {
    uint32_t        timing;         /*!< Value for I2C_TIMINGR */
    bool            analog_filter;  /*!< Enable analog noise filter */
    uint8_t         digital_filter; /*!< Digital noise filter (0..15) */
    i2c_mode_t      mode;           /*!< I2C or SMBus mode */
    uint16_t        own_addr1;      /*!< Primary own slave address */
    i2c_addr_mode_t addr_mode;      /*!< 7-bit or 10-bit addressing */
    bool            ack_enable;     /*!< Enable ACK on address/data reception */
} i2c_cfg_t;

/**
 * @brief Reset an I2C peripheral via RCC.
 * @param i2c  I2C instance (I2C1 or I2C2).
 */
void i2c_deinit(i2c_reg_t *i2c);

/**
 * @brief Fill an i2c_cfg_t structure with default values.
 * @param cfg  Pointer to I2C configuration structure.
 */
void i2c_cfg_default(i2c_cfg_t *cfg);

/**
 * @brief Initialize an I2C peripheral with the specified configuration.
 * @param i2c  I2C instance (I2C1 or I2C2).
 * @param cfg  Pointer to I2C configuration structure.
 */
void i2c_init(i2c_reg_t *i2c, const i2c_cfg_t *cfg);

/**
 * @brief Enable an I2C peripheral.
 * @param i2c  I2C instance (I2C1 or I2C2).
 */
void i2c_enable(i2c_reg_t *i2c);

/**
 * @brief Disable an I2C peripheral.
 * @param i2c  I2C instance (I2C1 or I2C2).
 */
void i2c_disable(i2c_reg_t *i2c);

/**
 * @brief Configure an I2C master transfer (slave address, length, end mode, and start/stop).
 * @param i2c       I2C instance (I2C1 or I2C2).
 * @param addr      Target slave address (shifted for 7-bit mode or raw 10-bit).
 * @param nbytes    Number of bytes to transfer (0..255).
 * @param end_mode  Software end, automatic STOP, or reload mode.
 * @param req       START/STOP condition request.
 */
void i2c_transfer_config(i2c_reg_t *i2c, uint16_t addr, uint8_t nbytes,
                         i2c_end_mode_t end_mode, i2c_req_t req);

/**
 * @brief Issue a START or repeated-START condition on the I2C bus.
 * @param i2c  I2C instance (I2C1 or I2C2).
 */
void i2c_start_generate(i2c_reg_t *i2c);

/**
 * @brief Write a byte to the I2C transmit data register (TXDR).
 * @param i2c   I2C instance (I2C1 or I2C2).
 * @param data  Byte to transmit.
 */
void i2c_data_send(i2c_reg_t *i2c, uint8_t data);

/**
 * @brief Read a received byte from the I2C receive data register (RXDR).
 * @param i2c  I2C instance (I2C1 or I2C2).
 * @retval Received byte.
 */
uint8_t i2c_data_recv(const i2c_reg_t *i2c);

/**
 * @brief Enable I2C DMA request lines.
 * @param i2c       I2C instance (I2C1 or I2C2).
 * @param dma_mask  Bitmask of I2C_DMA_TX / I2C_DMA_RX.
 */
void i2c_dma_enable(i2c_reg_t *i2c, i2c_dma_mask_t dma_mask);

/**
 * @brief Disable I2C DMA request lines.
 * @param i2c       I2C instance (I2C1 or I2C2).
 * @param dma_mask  Bitmask of I2C_DMA_TX / I2C_DMA_RX.
 */
void i2c_dma_disable(i2c_reg_t *i2c, i2c_dma_mask_t dma_mask);

/**
 * @brief Enable I2C interrupt sources.
 * @param i2c      I2C instance (I2C1 or I2C2).
 * @param it_mask  Bitmask of I2C_IT_* sources to enable.
 */
void i2c_it_enable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief Disable I2C interrupt sources.
 * @param i2c      I2C instance (I2C1 or I2C2).
 * @param it_mask  Bitmask of I2C_IT_* sources to disable.
 */
void i2c_it_disable(i2c_reg_t *i2c, i2c_it_mask_t it_mask);

/**
 * @brief Check whether an I2C status flag in ISR is set.
 * @param i2c   I2C instance (I2C1 or I2C2).
 * @param flag  I2C_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool i2c_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flag);

/**
 * @brief Clear I2C status flags via the ICR register.
 * @param i2c    I2C instance (I2C1 or I2C2).
 * @param flags  Bitmask of clearable I2C_FLAG_* flags.
 */
void i2c_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t flags);

/** @brief Configure clock stretch. */
void i2c_clock_stretch_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure stop wakeup. */
void i2c_stop_wakeup_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure general call. */
void i2c_general_call_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure slave byte control. */
void i2c_slave_byte_control_set(i2c_reg_t *i2c, bool enable);

/** @brief Select the short header for a 10-bit repeated-start read. */
void i2c_ten_bit_read_header_only_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure acknowledge. */
void i2c_acknowledge_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure own address2 enable. */
void i2c_own_address2_enable_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure smbus alert. */
void i2c_smbus_alert_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure pec calculation. */
void i2c_pec_calculation_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure pec request. */
void i2c_pec_request_set(i2c_reg_t *i2c, bool enable);

typedef enum {
    I2C_ADDRESS2_COMPARE_ALL = 0U,
    I2C_ADDRESS2_IGNORE_1 = 1U,
    I2C_ADDRESS2_IGNORE_2 = 2U,
    I2C_ADDRESS2_IGNORE_3 = 3U,
    I2C_ADDRESS2_IGNORE_4 = 4U,
    I2C_ADDRESS2_IGNORE_5 = 5U,
    I2C_ADDRESS2_IGNORE_6 = 6U,
    I2C_ADDRESS2_IGNORE_7 = 7U
} i2c_address2_mask_t;

typedef enum {
    I2C_DIRECTION_WRITE = 0U,
    I2C_DIRECTION_READ = 1U
} i2c_direction_t;

#define I2C_DIRECTION_VALID(x) (((x) == I2C_DIRECTION_WRITE) || ((x) == I2C_DIRECTION_READ))

/** @brief Configure the disabled secondary own address using an unshifted 7-bit address. */
void i2c_own_address2_config(i2c_reg_t *i2c, uint8_t addr, i2c_address2_mask_t mask);

/** @brief Set the master addressing mode when no START request is pending. */
void i2c_addressing_mode_set(i2c_reg_t *i2c, i2c_addr_mode_t mode);

/** @brief Read the unshifted matched address code. */
uint8_t i2c_matched_address_get(const i2c_reg_t *i2c);

/** @brief Read the transfer direction reported at a slave address match. */
i2c_direction_t i2c_matched_direction_get(const i2c_reg_t *i2c);

#define I2C_IRQ_ERROR_FLAGS (I2C_FLAG_BERR | I2C_FLAG_ARLO | I2C_FLAG_OVR | I2C_FLAG_PECERR | \
                             I2C_FLAG_TIMEOUT | I2C_FLAG_ALERT)
#define I2C_IRQ_DIRECT_FLAGS (I2C_FLAG_TXIS | I2C_FLAG_RXNE | I2C_FLAG_ADDR | I2C_FLAG_NACKF | \
                              I2C_FLAG_STOPF | I2C_FLAG_TC)
#define I2C_FLAG_CLEAR_MASK (I2C_FLAG_ADDR | I2C_FLAG_NACKF | I2C_FLAG_STOPF | I2C_IRQ_ERROR_FLAGS)

/** @brief Return whether any selected I2C flag has its interrupt enabled. */
bool i2c_it_flag_get(const i2c_reg_t *i2c, i2c_flag_mask_t flags);

/** @brief Configure clock timeout. */
void i2c_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure idle clock timeout. */
void i2c_idle_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Configure extended clock timeout. */
void i2c_extended_clock_timeout_set(i2c_reg_t *i2c, bool enable);

/** @brief Set the timeout A reload with the timeout disabled. */
void i2c_timeout_a_set(i2c_reg_t *i2c, uint16_t value);

/** @brief Set the timeout B reload with the timeout disabled. */
void i2c_timeout_b_set(i2c_reg_t *i2c, uint16_t value);

/** @brief Read the SMBus packet error check value. */
uint8_t i2c_pec_get(const i2c_reg_t *i2c);

/** @brief Set the master target address in CR2 format. Shift a 7-bit address left by one bit. */
void i2c_target_address_set(i2c_reg_t *i2c, uint16_t address);

/** @brief Set the number of bytes in the current or next transfer segment. */
void i2c_transfer_count_set(i2c_reg_t *i2c, uint8_t count);

/** @brief Set the transfer completion mode without changing the target or length. */
void i2c_transfer_end_set(i2c_reg_t *i2c, i2c_end_mode_t mode);

/** @brief Set the direction before issuing a START request. */
void i2c_master_direction_set(i2c_reg_t *i2c, i2c_direction_t direction);

/** @brief Request STOP for the current master transfer. */
void i2c_stop_generate(i2c_reg_t *i2c);

/**
 * @brief I2C register offset identifiers for i2c_register_read().
 */
typedef enum {
    I2C_REG_CR1      = 0x00U, /*!< Control register 1 */
    I2C_REG_CR2      = 0x04U, /*!< Control register 2 */
    I2C_REG_OAR1     = 0x08U, /*!< Own address 1 register */
    I2C_REG_OAR2     = 0x0CU, /*!< Own address 2 register */
    I2C_REG_TIMINGR  = 0x10U, /*!< Timing register */
    I2C_REG_TIMEOUTR = 0x14U, /*!< Timeout register */
    I2C_REG_ISR      = 0x18U, /*!< Interrupt and status register */
    I2C_REG_ICR      = 0x1CU, /*!< Interrupt clear register */
    I2C_REG_PECR     = 0x20U, /*!< PEC register */
    I2C_REG_RXDR     = 0x24U, /*!< Receive data register */
    I2C_REG_TXDR     = 0x28U  /*!< Transmit data register */
} i2c_reg_offset_t;

#define I2C_REG_OFFSET_VALID(x)                                                                    \
    (((x) == I2C_REG_CR1) || ((x) == I2C_REG_CR2) || ((x) == I2C_REG_OAR1) ||                      \
     ((x) == I2C_REG_OAR2) || ((x) == I2C_REG_TIMINGR) || ((x) == I2C_REG_TIMEOUTR) ||             \
     ((x) == I2C_REG_ISR) || ((x) == I2C_REG_ICR) || ((x) == I2C_REG_PECR) ||                      \
     ((x) == I2C_REG_RXDR) || ((x) == I2C_REG_TXDR))

/**
 * @brief Perform an I2C software reset by toggling CR1.PE with a bus-delay read.
 * @param i2c  I2C instance (I2C1 or I2C2).
 */
void i2c_software_reset(i2c_reg_t *i2c);

/**
 * @brief Clear pending interrupt flags in I2C_ICR.
 * @param i2c       I2C instance (I2C1 or I2C2).
 * @param it_flags  Bitmask of clearable I2C_FLAG_* flags.
 */
void i2c_it_flag_clear(i2c_reg_t *i2c, i2c_flag_mask_t it_flags);

/**
 * @brief Read the specified I2C peripheral register by offset.
 * @param i2c  I2C instance (I2C1 or I2C2).
 * @param reg  Register offset identifier (i2c_reg_offset_t).
 * @retval 32-bit register value.
 */
uint32_t i2c_register_read(const i2c_reg_t *i2c, i2c_reg_offset_t reg);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_I2C_H */
