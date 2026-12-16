/**
 * @file    mh2030b_usart.h
 * @brief   USART peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_USART_H
#define MH2030B_USART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define USART_INSTANCE_VALID(x) (((x) == USART1) || ((x) == USART2))

/* USART transfer direction bitmasks */
#define USART_MODE_RX          USART_CR1_RE_MASK
#define USART_MODE_TX          USART_CR1_TE_MASK
#define USART_MODE_TX_RX       (USART_CR1_RE_MASK | USART_CR1_TE_MASK)

/** @brief Bitwise OR of USART_MODE_* constants. */
typedef uint32_t usart_mode_mask_t;

#define USART_MODE_ALL_MASK    USART_MODE_TX_RX

/* USART DMA request bitmasks */
#define USART_DMA_RX           USART_CR3_DMAR_MASK
#define USART_DMA_TX           USART_CR3_DMAT_MASK

/** @brief Bitwise OR of USART_DMA_* constants. */
typedef uint32_t usart_dma_mask_t;

#define USART_DMA_ALL_MASK     (USART_DMA_RX | USART_DMA_TX)

/* USART status flags (ISR bits) */
#define USART_FLAG_PE          USART_ISR_PE_MASK
#define USART_FLAG_FE          USART_ISR_FE_MASK
#define USART_FLAG_NF          USART_ISR_NF_MASK
#define USART_FLAG_ORE         USART_ISR_ORE_MASK
#define USART_FLAG_IDLE        USART_ISR_IDLE_MASK
#define USART_FLAG_RXNE        USART_ISR_RXNE_MASK
#define USART_FLAG_TC          USART_ISR_TC_MASK
#define USART_FLAG_TXE         USART_ISR_TXE_MASK
#define USART_FLAG_LBD         USART_ISR_LBDF_MASK
#define USART_FLAG_CTSIF       USART_ISR_CTSIF_MASK
#define USART_FLAG_CTS         USART_ISR_CTS_MASK
#define USART_FLAG_RTOF        USART_ISR_RTOF_MASK
#define USART_FLAG_EOB         USART_ISR_EOBF_MASK
#define USART_FLAG_ABRE        USART_ISR_ABRE_MASK
#define USART_FLAG_ABRF        USART_ISR_ABRF_MASK
#define USART_FLAG_WUF         USART_ISR_WUF_MASK
#define USART_FLAG_BUSY        USART_ISR_BUSY_MASK
#define USART_FLAG_CMF         USART_ISR_CMF_MASK
#define USART_FLAG_SBK         USART_ISR_SBKF_MASK
#define USART_FLAG_RWU         USART_ISR_RWU_MASK
#define USART_FLAG_TEACK       USART_ISR_TEACK_MASK
#define USART_FLAG_REACK       USART_ISR_REACK_MASK

/** @brief Bitwise OR of USART_FLAG_* constants. */
typedef uint32_t usart_flag_mask_t;

#define USART_FLAG_ALL_MASK \
    (USART_FLAG_PE | USART_FLAG_FE | USART_FLAG_NF | USART_FLAG_ORE | USART_FLAG_IDLE | \
     USART_FLAG_RXNE | USART_FLAG_TC | USART_FLAG_TXE | USART_FLAG_LBD | USART_FLAG_CTSIF | \
     USART_FLAG_CTS | USART_FLAG_RTOF | USART_FLAG_EOB | USART_FLAG_ABRE | USART_FLAG_ABRF | \
     USART_FLAG_WUF | USART_FLAG_BUSY | USART_FLAG_CMF | USART_FLAG_SBK | USART_FLAG_RWU | \
     USART_FLAG_TEACK | USART_FLAG_REACK)

#define USART_FLAG_CLEAR_MASK \
    (USART_FLAG_PE | USART_FLAG_FE | USART_FLAG_NF | USART_FLAG_ORE | USART_FLAG_IDLE | \
     USART_FLAG_TC | USART_FLAG_LBD | USART_FLAG_CTSIF | USART_FLAG_RTOF | USART_FLAG_EOB | \
     USART_FLAG_CMF | USART_FLAG_WUF)

/* USART interrupt enable/status bitmasks (single-bit masks) */
#define USART_IT_PE            MH_BIT(0U)
#define USART_IT_TXE           MH_BIT(1U)
#define USART_IT_TC            MH_BIT(2U)
#define USART_IT_RXNE          MH_BIT(3U)
#define USART_IT_IDLE          MH_BIT(4U)
#define USART_IT_CTS           MH_BIT(5U)
#define USART_IT_ERR           MH_BIT(6U)
#define USART_IT_RTO           MH_BIT(7U)
#define USART_IT_CM            MH_BIT(8U)
#define USART_IT_WUF           MH_BIT(9U)
#define USART_IT_LBD           MH_BIT(10U)
#define USART_IT_EOB           MH_BIT(11U)

/** @brief Bitwise OR of USART_IT_* constants. */
typedef uint32_t usart_it_mask_t;

#define USART_IT_ALL_MASK \
    (USART_IT_PE | USART_IT_TXE | USART_IT_TC | USART_IT_RXNE | USART_IT_IDLE | \
     USART_IT_CTS | USART_IT_ERR | USART_IT_RTO | USART_IT_CM | USART_IT_WUF | \
     USART_IT_LBD | USART_IT_EOB)

/**
 * @brief USART word length selection.
 */
typedef enum {
    USART_WORD_LEN_8B = 0U,
    USART_WORD_LEN_9B = 1U,
    USART_WORD_LEN_7B = 2U
} usart_word_len_t;

#define USART_WORD_LEN_VALID(x) \
    (((x) == USART_WORD_LEN_8B) || ((x) == USART_WORD_LEN_9B) || ((x) == USART_WORD_LEN_7B))

/**
 * @brief USART stop bits selection.
 */
typedef enum {
    USART_STOP_BITS_1   = 0U,
    USART_STOP_BITS_0_5 = 1U,
    USART_STOP_BITS_2   = 2U,
    USART_STOP_BITS_1_5 = 3U
} usart_stop_bits_t;

#define USART_STOP_BITS_VALID(x) \
    (((x) == USART_STOP_BITS_1) || ((x) == USART_STOP_BITS_0_5) || \
     ((x) == USART_STOP_BITS_2) || ((x) == USART_STOP_BITS_1_5))

/**
 * @brief USART parity selection.
 */
typedef enum {
    USART_PARITY_NONE = 0U,
    USART_PARITY_EVEN = 1U,
    USART_PARITY_ODD  = 2U
} usart_parity_t;

#define USART_PARITY_VALID(x) \
    (((x) == USART_PARITY_NONE) || ((x) == USART_PARITY_EVEN) || ((x) == USART_PARITY_ODD))

/**
 * @brief USART hardware flow control selection.
 */
typedef enum {
    USART_FLOWCTRL_NONE    = 0U,
    USART_FLOWCTRL_RTS     = 1U,
    USART_FLOWCTRL_CTS     = 2U,
    USART_FLOWCTRL_RTS_CTS = 3U
} usart_flowctrl_t;

#define USART_FLOWCTRL_VALID(x) ((uint32_t)(x) <= (uint32_t)USART_FLOWCTRL_RTS_CTS)

/**
 * @brief USART configuration structure.
 */
typedef struct {
    uint32_t          baudrate;  /*!< Communication baud rate in bps */
    usart_word_len_t   word_len;  /*!< Data frame bit width */
    usart_stop_bits_t  stop_bits; /*!< Number of stop bits */
    usart_parity_t    parity;    /*!< Parity mode */
    usart_mode_mask_t mode;      /*!< Bitmask of USART_MODE_RX / USART_MODE_TX */
    usart_flowctrl_t  flow_ctrl; /*!< Hardware flow control selection */
} usart_cfg_t;

/**
 * @brief Reset a USART peripheral via RCC.
 * @param usart  USART instance (USART1 or USART2).
 */
void usart_deinit(usart_reg_t *usart);

/**
 * @brief Fill a usart_cfg_t structure with default 115200-8N1 TX/RX settings.
 * @param cfg  Pointer to USART configuration structure.
 */
void usart_cfg_default(usart_cfg_t *cfg);

/**
 * @brief Initialize a USART peripheral with the specified configuration.
 * @param usart  USART instance (USART1 or USART2).
 * @param cfg    Pointer to USART configuration structure.
 */
void usart_init(usart_reg_t *usart, const usart_cfg_t *cfg);

/**
 * @brief Enable a USART peripheral.
 * @param usart  USART instance (USART1 or USART2).
 */
void usart_enable(usart_reg_t *usart);

/**
 * @brief Disable a USART peripheral.
 * @param usart  USART instance (USART1 or USART2).
 */
void usart_disable(usart_reg_t *usart);

/**
 * @brief Configure the USART baud rate register (BRR) from the active clock.
 * @param usart     USART instance (USART1 or USART2).
 * @param baudrate  Desired baud rate in bps (must be > 0).
 */
void usart_baudrate_set(usart_reg_t *usart, uint32_t baudrate);

/**
 * @brief Write a data frame to the USART transmit data register (TDR).
 * @param usart  USART instance (USART1 or USART2).
 * @param data   Data word (7/8/9 bits) to transmit.
 */
void usart_data_send(usart_reg_t *usart, uint16_t data);

/**
 * @brief Read a received data frame from the USART receive data register (RDR).
 * @param usart  USART instance (USART1 or USART2).
 * @retval Received 9-bit masked data word.
 */
uint16_t usart_data_recv(const usart_reg_t *usart);

/**
 * @brief Enable USART DMA request lines.
 * @param usart     USART instance (USART1 or USART2).
 * @param dma_mask  Bitmask of USART_DMA_RX / USART_DMA_TX.
 */
void usart_dma_enable(usart_reg_t *usart, usart_dma_mask_t dma_mask);

/**
 * @brief Disable USART DMA request lines.
 * @param usart     USART instance (USART1 or USART2).
 * @param dma_mask  Bitmask of USART_DMA_RX / USART_DMA_TX.
 */
void usart_dma_disable(usart_reg_t *usart, usart_dma_mask_t dma_mask);

/**
 * @brief Check whether a USART status flag in ISR is set.
 * @param usart  USART instance (USART1 or USART2).
 * @param flag   USART_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool usart_flag_get(const usart_reg_t *usart, usart_flag_mask_t flag);

/**
 * @brief Clear USART status flags via the ICR register.
 * @param usart  USART instance (USART1 or USART2).
 * @param flags  Bitmask of software-clearable flags from USART_FLAG_CLEAR_MASK.
 */
void usart_flag_clear(usart_reg_t *usart, usart_flag_mask_t flags);

/**
 * @brief Enable one or more USART interrupt sources.
 * @param usart    USART instance (USART1 or USART2).
 * @param it_mask  Bitmask of USART_IT_* sources to enable.
 */
void usart_it_enable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief Disable one or more USART interrupt sources.
 * @param usart    USART instance (USART1 or USART2).
 * @param it_mask  Bitmask of USART_IT_* sources to disable.
 */
void usart_it_disable(usart_reg_t *usart, usart_it_mask_t it_mask);

/**
 * @brief Check whether a USART interrupt source is both enabled and pending.
 * @param usart    USART instance (USART1 or USART2).
 * @param it_mask  USART_IT_* source to test.
 * @retval true   Interrupt is enabled and pending.
 * @retval false  Interrupt is not active.
 */
bool usart_it_flag_get(const usart_reg_t *usart, usart_it_mask_t it_mask);

/** @brief Enable swap pins. */
void usart_swap_pins_enable(usart_reg_t *usart);

/** @brief Disable swap pins. */
void usart_swap_pins_disable(usart_reg_t *usart);

/** @brief Enable stop mode. */
void usart_stop_mode_enable(usart_reg_t *usart);

/** @brief Disable stop mode. */
void usart_stop_mode_disable(usart_reg_t *usart);

/** @brief Enable overrun. */
void usart_overrun_enable(usart_reg_t *usart);

/** @brief Disable overrun. */
void usart_overrun_disable(usart_reg_t *usart);

#define USART_INV_RX          USART_CR2_RXINV_MASK
#define USART_INV_TX          USART_CR2_TXINV_MASK
typedef uint32_t usart_inv_pin_mask_t;

typedef enum {
    USART_WAKEUP_ADDR = 0U,
    USART_WAKEUP_START = 2U,
    USART_WAKEUP_RXNE = 3U
} usart_wakeup_src_t;

/** @brief Enable inversion on the selected pins. */
void usart_pin_invert_enable(usart_reg_t *usart, usart_inv_pin_mask_t pins);

/** @brief Disable inversion on the selected pins. */
void usart_pin_invert_disable(usart_reg_t *usart, usart_inv_pin_mask_t pins);

/** @brief Select the USART1 STOP mode wakeup source while USART is disabled. */
void usart_stop_wakeup_source_set(usart_reg_t *usart, usart_wakeup_src_t source);

typedef enum {
    USART_DE_ACTIVE_HIGH = 0U,
    USART_DE_ACTIVE_LOW = 1U
} usart_de_polarity_t;

typedef enum {
    USART_AUTO_BAUD_START_BIT = 0U,
    USART_AUTO_BAUD_FALLING_EDGE = 1U,
    USART_AUTO_BAUD_FRAME_7F = 2U,
    USART_AUTO_BAUD_FRAME_55 = 3U
} usart_auto_baud_mode_t;

typedef enum {
    USART_LIN_BREAK_10_BITS = 0U,
    USART_LIN_BREAK_11_BITS = 1U
} usart_lin_break_t;

/** @brief Configure receiver timeout enable. */
void usart_receiver_timeout_enable_set(usart_reg_t *usart, bool enable);

/** @brief Configure half duplex. */
void usart_half_duplex_set(usart_reg_t *usart, bool enable);

/** @brief Configure smartcard enable. */
void usart_smartcard_enable_set(usart_reg_t *usart, bool enable);

/** @brief Configure smartcard nack. */
void usart_smartcard_nack_set(usart_reg_t *usart, bool enable);

/** @brief Set the receiver timeout length in bit periods. */
void usart_receiver_timeout_set(usart_reg_t *usart, uint32_t timeout);

/** @brief Configure hardware driver control for an RS485 transceiver while USART is disabled. */
void usart_rs485_de_config(usart_reg_t *usart, bool enable, usart_de_polarity_t polarity,
                          uint8_t assert_time, uint8_t deassert_time);

/** @brief Select hardware auto-baud detection mode while USART is disabled. */
void usart_auto_baud_config(usart_reg_t *usart, bool enable, usart_auto_baud_mode_t mode);

/** @brief Configure the synchronous clock while USART is disabled. */
void usart_sync_clock_config(usart_reg_t *usart, bool enable, bool idle_high,
                             bool second_edge, bool last_bit_clock);

/** @brief Configure LIN mode and break detection length while USART is disabled. */
void usart_lin_config(usart_reg_t *usart, bool enable, usart_lin_break_t length);

/** @brief Configure IrDA mode while USART is disabled. */
void usart_irda_config(usart_reg_t *usart, bool enable, bool low_power);

/** @brief Set the Smartcard guard time, retry count, and block length while USART is disabled. */
void usart_smartcard_timing_config(usart_reg_t *usart, uint8_t guard_time,
                                   uint8_t retry_count, uint8_t block_length);

typedef uint32_t usart_direction_mask_t;
#define USART_DIRECTION_VALID(x) (((x) & ~USART_MODE_TX_RX) == 0UL)

typedef enum {
    USART_MUTE_ON_IDLE    = 0U,
    USART_MUTE_ON_ADDRESS = 1U
} usart_mute_wakeup_t;

#define USART_MUTE_WAKEUP_VALID(x) (((x) == USART_MUTE_ON_IDLE) || ((x) == USART_MUTE_ON_ADDRESS))

typedef uint16_t usart_request_mask_t;
#define USART_REQUEST_AUTO_BAUD USART_RQR_ABRRQ_MASK
#define USART_REQUEST_BREAK     USART_RQR_SBKRQ_MASK
#define USART_REQUEST_MUTE      USART_RQR_MMRQ_MASK
#define USART_REQUEST_RX_FLUSH  USART_RQR_RXFRQ_MASK
#define USART_REQUEST_TX_FLUSH  USART_RQR_TXFRQ_MASK
#define USART_REQUESTS_VALID(x) (((x) != 0U) && (((x) & ~USART_RQR_REQUEST_MASK) == 0U))
#define USART_SMARTCARD_RETRY_VALID(x) ((x) <= (USART_CR3_SCARCNT_MASK >> USART_CR3_SCARCNT_POS))

/**
 * @brief USART synchronous clock initialization configuration structure.
 */
typedef struct {
    bool enable;         /*!< Enable synchronous clock output (CLKEN) */
    bool idle_high;      /*!< Clock polarity high when idle (CPOL) */
    bool second_edge;    /*!< Data capture on second clock edge (CPHA) */
    bool last_bit_clock; /*!< Output clock pulse for last data bit (LBCL) */
} usart_sync_clock_cfg_t;

/** @brief Clear pending status flags corresponding to the specified USART interrupts. */
void usart_it_flag_clear(usart_reg_t *usart, usart_it_mask_t it_flags);

/** @brief Enable or disable the selected transmitter and receiver directions. */
void usart_direction_set(usart_reg_t *usart, usart_direction_mask_t directions, bool enable);

/** @brief Select MSB-first data order while USART is disabled. */
void usart_msb_first_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable data inversion while USART is disabled. */
void usart_data_invert_set(usart_reg_t *usart, bool enable);

/** @brief Select whether reception errors stop DMA requests. */
void usart_dma_disable_on_rx_error_set(usart_reg_t *usart, bool enable);

/** @brief Enable or disable receiver mute mode. */
void usart_mute_mode_set(usart_reg_t *usart, bool enable);

/** @brief Configure multiprocessor address detection and the receiver mute wake-up source. */
void usart_mute_address_config(usart_reg_t *usart, uint8_t address, bool seven_bit,
                               usart_mute_wakeup_t wakeup);

/** @brief Issue one or more USART request commands using a single write to RQR. */
void usart_request(usart_reg_t *usart, usart_request_mask_t requests);

/** @brief Set the guard-time/prescaler register prescale value while USART is disabled. */
void usart_prescaler_set(usart_reg_t *usart, uint8_t prescaler);

/** @brief Enable 8x oversampling mode (CR1.OVER8) while USART is disabled. */
void usart_oversampling8_enable(usart_reg_t *usart);

/** @brief Disable 8x oversampling mode (restore 16x oversampling) while USART is disabled. */
void usart_oversampling8_disable(usart_reg_t *usart);

/** @brief Enable one-sample bit method (CR3.ONEBIT) while USART is disabled. */
void usart_onebit_enable(usart_reg_t *usart);

/** @brief Disable one-sample bit method (restore three-sample majority vote) while USART is disabled. */
void usart_onebit_disable(usart_reg_t *usart);

/** @brief Populate a usart_sync_clock_cfg_t structure with default values. */
void usart_sync_clock_cfg_default(usart_sync_clock_cfg_t *cfg);

/** @brief Initialize USART synchronous clock output according to cfg while USART is disabled. */
void usart_sync_clock_init(usart_reg_t *usart, const usart_sync_clock_cfg_t *cfg);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_USART_H */
