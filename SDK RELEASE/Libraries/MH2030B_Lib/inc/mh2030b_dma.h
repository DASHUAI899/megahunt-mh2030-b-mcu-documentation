/**
 * @file    mh2030b_dma.h
 * @brief   DMA peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_DMA_H
#define MH2030B_DMA_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

#define DMA_INSTANCE_VALID(x) ((x) == DMA1)
#define DMA_CHANNEL_VALID(x) \
    (((x) == DMA1_CH1) || ((x) == DMA1_CH2) || ((x) == DMA1_CH3) || ((x) == DMA1_CH4) || \
     ((x) == DMA1_CH5))
#define DMA_CH_IDX_VALID(x)   (((x) >= 1U) && ((x) <= 5U))
#define DMA_REQ_CODE_VALID(x) ((uint32_t)(x) <= 0x0FU)

/* Unshifted request codes for dma_remap_set() (channel-specific routing table). */
#define DMA_REMAP_DEFAULT                0U
#define DMA_REMAP_ADC_CH1                1U
#define DMA_REMAP_ADC_CH2                1U
#define DMA_REMAP_DAC_CH1_CH3            1U
#define DMA_REMAP_TIM7_UP_CH4            1U
#define DMA_REMAP_DAC_CH2_CH4            1U
#define DMA_REMAP_I2C1_TX_CH2            2U
#define DMA_REMAP_I2C1_RX_CH3            2U
#define DMA_REMAP_I2C2_TX_CH4            2U
#define DMA_REMAP_I2C2_RX_CH5            2U
#define DMA_REMAP_SPI1_RX_CH2            3U
#define DMA_REMAP_SPI1_TX_CH3            3U
#define DMA_REMAP_SPI2_RX_CH4            3U
#define DMA_REMAP_SPI2_TX_CH5            3U
#define DMA_REMAP_TIM1_CH1_CH2           4U
#define DMA_REMAP_TIM1_CH2_CH3           4U
#define DMA_REMAP_TIM1_CH3_CH5           4U
#define DMA_REMAP_TIM3_CH1_TRIG_CH4      6U
#define DMA_REMAP_TIM17_CH1_UP_CH1_CH2   7U
#define DMA_REMAP_TIM16_CH1_UP_CH3_CH4   7U
#define DMA_REMAP_USART1                 8U
#define DMA_REMAP_USART2                 9U
#define DMA_REMAP_USART3                 10U
#define DMA_REMAP_USART4                 11U
#define DMA_REMAP_USART5                 12U
#define DMA_REMAP_USART6                 13U

/* DMA channel interrupt enable bitmasks (CCR bits) */
#define DMA_IT_TC            DMA_CCR_TCIE_MASK
#define DMA_IT_HT            DMA_CCR_HTIE_MASK
#define DMA_IT_TE            DMA_CCR_TEIE_MASK

/** @brief Bitwise OR of DMA_IT_* constants. */
typedef uint32_t dma_it_mask_t;

#define DMA_IT_ALL_MASK      (DMA_IT_TC | DMA_IT_HT | DMA_IT_TE)

/* DMA1 status flags (ISR / IFCR bitmasks) */
#define DMA1_FLAG_GL1        MH_BIT(0U)
#define DMA1_FLAG_TC1        MH_BIT(1U)
#define DMA1_FLAG_HT1        MH_BIT(2U)
#define DMA1_FLAG_TE1        MH_BIT(3U)
#define DMA1_FLAG_GL2        MH_BIT(4U)
#define DMA1_FLAG_TC2        MH_BIT(5U)
#define DMA1_FLAG_HT2        MH_BIT(6U)
#define DMA1_FLAG_TE2        MH_BIT(7U)
#define DMA1_FLAG_GL3        MH_BIT(8U)
#define DMA1_FLAG_TC3        MH_BIT(9U)
#define DMA1_FLAG_HT3        MH_BIT(10U)
#define DMA1_FLAG_TE3        MH_BIT(11U)
#define DMA1_FLAG_GL4        MH_BIT(12U)
#define DMA1_FLAG_TC4        MH_BIT(13U)
#define DMA1_FLAG_HT4        MH_BIT(14U)
#define DMA1_FLAG_TE4        MH_BIT(15U)
#define DMA1_FLAG_GL5        MH_BIT(16U)
#define DMA1_FLAG_TC5        MH_BIT(17U)
#define DMA1_FLAG_HT5        MH_BIT(18U)
#define DMA1_FLAG_TE5        MH_BIT(19U)

/** @brief Bitwise OR of DMA1_FLAG_* constants. */
typedef uint32_t dma_flag_mask_t;

#define DMA1_FLAG_ALL_MASK   (0x000FFFFFUL)

/**
 * @brief DMA transfer direction.
 */
typedef enum {
    DMA_DIR_PERIPH_TO_MEM = 0U,
    DMA_DIR_MEM_TO_PERIPH = 1U,
    DMA_DIR_MEM_TO_MEM    = 2U
} dma_dir_t;

#define DMA_DIR_VALID(x) \
    (((x) == DMA_DIR_PERIPH_TO_MEM) || ((x) == DMA_DIR_MEM_TO_PERIPH) || ((x) == DMA_DIR_MEM_TO_MEM))

/**
 * @brief DMA data width.
 */
typedef enum {
    DMA_WIDTH_8BIT  = 0U,
    DMA_WIDTH_16BIT = 1U,
    DMA_WIDTH_32BIT = 2U
} dma_width_t;

#define DMA_WIDTH_VALID(x) \
    (((x) == DMA_WIDTH_8BIT) || ((x) == DMA_WIDTH_16BIT) || ((x) == DMA_WIDTH_32BIT))

/**
 * @brief DMA channel priority.
 */
typedef enum {
    DMA_PRIO_LOW       = 0U,
    DMA_PRIO_MEDIUM    = 1U,
    DMA_PRIO_HIGH      = 2U,
    DMA_PRIO_VERY_HIGH = 3U
} dma_prio_t;

#define DMA_PRIO_VALID(x) ((uint32_t)(x) <= (uint32_t)DMA_PRIO_VERY_HIGH)

/**
 * @brief DMA channel configuration structure.
 */
typedef struct {
    uint32_t    periph_addr; /*!< Peripheral base address */
    uint32_t    mem_addr;    /*!< Memory base address */
    dma_dir_t   dir;         /*!< Transfer direction */
    uint32_t    count;       /*!< Number of data items to transfer */
    bool        periph_inc;  /*!< Enable peripheral address increment */
    bool        mem_inc;     /*!< Enable memory address increment */
    dma_width_t periph_size; /*!< Peripheral data width */
    dma_width_t mem_size;    /*!< Memory data width */
    bool        circular;    /*!< Enable circular buffer mode */
    dma_prio_t  priority;    /*!< Channel priority */
} dma_cfg_t;

/**
 * @brief Reset a DMA channel to its default state and clear its status flags.
 * @param ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_deinit(dma_ch_reg_t *ch);

/**
 * @brief Fill a dma_cfg_t structure with default values.
 * @param cfg  Pointer to DMA channel configuration structure.
 */
void dma_cfg_default(dma_cfg_t *cfg);

/**
 * @brief Initialize a DMA channel with the specified configuration.
 * @param ch   DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param cfg  Pointer to DMA channel configuration structure.
 */
void dma_init(dma_ch_reg_t *ch, const dma_cfg_t *cfg);

/**
 * @brief Enable a DMA channel.
 * @param ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_enable(dma_ch_reg_t *ch);

/**
 * @brief Disable a DMA channel.
 * @param ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 */
void dma_disable(dma_ch_reg_t *ch);

/**
 * @brief Set the number of data items to transfer on a disabled DMA channel.
 * @param ch     DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param count  Number of data units to transfer (0..65535).
 */
void dma_count_set(dma_ch_reg_t *ch, uint16_t count);

/**
 * @brief Read the remaining number of data items in the current DMA transfer.
 * @param ch  DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @retval Remaining data count.
 */
uint16_t dma_count_get(const dma_ch_reg_t *ch);

/**
 * @brief Configure the peripheral request remap code for a DMA channel.
 * @param dma       DMA controller instance (DMA1).
 * @param ch_idx    1-based channel index (1..5).
 * @param req_code  4-bit hardware request remap code (0..15).
 */
void dma_remap_set(dma_reg_t *dma, uint8_t ch_idx, uint8_t req_code);

/**
 * @brief Enable interrupt sources for a DMA channel.
 * @param ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param it_mask  Bitmask of DMA_IT_* sources to enable.
 */
void dma_it_enable(dma_ch_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief Disable interrupt sources for a DMA channel.
 * @param ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param it_mask  Bitmask of DMA_IT_* sources to disable.
 */
void dma_it_disable(dma_ch_reg_t *ch, dma_it_mask_t it_mask);

/**
 * @brief Check whether a DMA controller status flag is set.
 * @param dma   DMA controller instance (DMA1).
 * @param flag  DMA1_FLAG_* flag to inspect.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool dma_flag_get(const dma_reg_t *dma, dma_flag_mask_t flag);

/**
 * @brief Clear one or more DMA controller status flags.
 * @param dma    DMA controller instance (DMA1).
 * @param flags  Bitmask of DMA1_FLAG_* flags to clear.
 */
void dma_flag_clear(dma_reg_t *dma, dma_flag_mask_t flags);

/**
 * @brief Check whether a DMA channel interrupt flag is both pending and enabled.
 * @param dma      DMA controller instance (DMA1).
 * @param ch       DMA channel instance (DMA1_CH1..DMA1_CH5).
 * @param it_flag  Bitmask of DMA1_FLAG_* flags for the specified channel.
 * @retval true   Interrupt is enabled and pending.
 * @retval false  Interrupt is not active.
 */
bool dma_it_flag_get(const dma_reg_t *dma, const dma_ch_reg_t *ch, dma_flag_mask_t it_flag);

/**
 * @brief Clear one or more DMA interrupt pending flags.
 * @param dma       DMA controller instance (DMA1).
 * @param it_flags  Bitmask of DMA1_FLAG_* flags to clear.
 */
void dma_it_flag_clear(dma_reg_t *dma, dma_flag_mask_t it_flags);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_DMA_H */
