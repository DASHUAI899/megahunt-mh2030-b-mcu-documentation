/**
 * @file    mh2030b_crc.h
 * @brief   CRC peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_CRC_H
#define MH2030B_CRC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/**
 * @brief CRC polynomial width.
 */
typedef enum {
    CRC_POLY_SIZE_32 = 0U,
    CRC_POLY_SIZE_16 = 1U,
    CRC_POLY_SIZE_8  = 2U,
    CRC_POLY_SIZE_7  = 3U
} crc_poly_size_t;

#define CRC_POLY_SIZE_VALID(x)                                                                     \
    (((x) == CRC_POLY_SIZE_32) || ((x) == CRC_POLY_SIZE_16) || ((x) == CRC_POLY_SIZE_8) ||         \
     ((x) == CRC_POLY_SIZE_7))

/**
 * @brief CRC input data bit-reversal mode.
 */
typedef enum {
    CRC_REV_IN_NONE     = 0U,
    CRC_REV_IN_BYTE     = 1U,
    CRC_REV_IN_HALFWORD = 2U,
    CRC_REV_IN_WORD     = 3U
} crc_rev_in_t;

#define CRC_REV_IN_VALID(x)                                                                        \
    (((x) == CRC_REV_IN_NONE) || ((x) == CRC_REV_IN_BYTE) || ((x) == CRC_REV_IN_HALFWORD) ||       \
     ((x) == CRC_REV_IN_WORD))

/**
 * @brief Reset CRC registers to their default reset values.
 */
void crc_deinit(void);

/**
 * @brief Reset the CRC calculation unit and reload the initial value.
 */
void crc_reset(void);

/**
 * @brief Select the CRC polynomial width.
 * @param size  Polynomial width (32-bit, 16-bit, 8-bit, or 7-bit).
 */
void crc_poly_size_set(crc_poly_size_t size);

/**
 * @brief Set the programmable CRC polynomial value.
 * @param poly  Polynomial coefficients.
 */
void crc_poly_set(uint32_t poly);

/**
 * @brief Set the initial CRC value loaded on reset.
 * @param init_val  Initial CRC seed value.
 */
void crc_init_value_set(uint32_t init_val);

/**
 * @brief Configure bit-reversal on input data.
 * @param mode  Input bit-reversal granularity (CRC_REV_IN_*).
 */
void crc_reverse_input_set(crc_rev_in_t mode);

/**
 * @brief Enable bit-reversal on the CRC output register.
 */
void crc_reverse_output_enable(void);

/**
 * @brief Disable bit-reversal on the CRC output register.
 */
void crc_reverse_output_disable(void);

/**
 * @brief Feed a 32-bit word into the CRC unit and return the updated CRC.
 * @param data  32-bit input word.
 * @retval Updated CRC value.
 */
uint32_t crc_calc_word(uint32_t data);

/**
 * @brief Feed a 16-bit half-word into the CRC unit and return the updated CRC.
 * @param data  16-bit input half-word.
 * @retval Updated CRC value.
 */
uint32_t crc_calc_halfword(uint16_t data);

/**
 * @brief Feed an 8-bit byte into the CRC unit and return the updated CRC.
 * @param data  8-bit input byte.
 * @retval Updated CRC value.
 */
uint32_t crc_calc_byte(uint8_t data);

/**
 * @brief Compute the CRC over a buffer of 32-bit words.
 * @param buf  Pointer to array of 32-bit words.
 * @param len  Number of 32-bit words in @p buf.
 * @retval Resulting CRC value.
 */
uint32_t crc_calc_block(const uint32_t *buf, uint32_t len);

/**
 * @brief Read the current CRC register value without feeding new data.
 * @retval Current CRC value.
 */
uint32_t crc_value_get(void);

/**
 * @brief Write the 8-bit independent data register (IDR).
 * @param value  Byte to store in CRC_IDR.
 */
void crc_idr_set(uint8_t value);

/**
 * @brief Read the 8-bit independent data register (IDR).
 * @retval Value stored in CRC_IDR.
 */
uint8_t crc_idr_get(void);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_CRC_H */
