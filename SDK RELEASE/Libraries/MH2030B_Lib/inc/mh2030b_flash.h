/**
 * @file    mh2030b_flash.h
 * @brief   FLASH peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_FLASH_H
#define MH2030B_FLASH_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Flash unlock keys */
#define FLASH_KEY1              (0x45670123UL)
#define FLASH_KEY2              (0xCDEF89ABUL)
#define FLASH_OPT_KEY1          (0x45670123UL)
#define FLASH_OPT_KEY2          (0xCDEF89ABUL)

/* Flash status flags */
#define FLASH_FLAG_BSY          FLASH_SR_BSY_MASK
#define FLASH_FLAG_PGERR        FLASH_SR_PGERR_MASK
#define FLASH_FLAG_WRPRTERR     FLASH_SR_WRPRTERR_MASK
#define FLASH_FLAG_EOP          FLASH_SR_EOP_MASK

/** @brief Bitwise OR of FLASH_FLAG_* constants. */
typedef uint32_t flash_flag_mask_t;

#define FLASH_FLAG_ALL_MASK \
    (FLASH_FLAG_BSY | FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR | FLASH_FLAG_EOP)
#define FLASH_FLAG_CLEAR_ALL_MASK (FLASH_FLAG_PGERR | FLASH_FLAG_WRPRTERR | FLASH_FLAG_EOP)

/* Flash interrupt sources */
#define FLASH_IT_EOP            FLASH_CR_EOPIE_MASK
#define FLASH_IT_ERR            FLASH_CR_ERRIE_MASK

/** @brief Bitwise OR of FLASH_IT_* constants. */
typedef uint32_t flash_it_mask_t;

#define FLASH_IT_ALL_MASK       (FLASH_IT_EOP | FLASH_IT_ERR)

typedef uint32_t flash_ob_wrp_mask_t;

/* Option byte RDP levels */
#define FLASH_OB_RDP_LEVEL_0    (0xAAU)
#define FLASH_OB_RDP_LEVEL_1    (0xBBU)
#define FLASH_OB_RDP_LEVEL_2    (0xCCU)

#define FLASH_OB_RDP_VALID(x) \
    (((x) == FLASH_OB_RDP_LEVEL_0) || ((x) == FLASH_OB_RDP_LEVEL_1) || ((x) == FLASH_OB_RDP_LEVEL_2))

/* Option byte USER1 remap flags (PF2=NRST, PF3=BOOT0) */
#define FLASH_OB_BOOT0_NORMP    (0x00U)
#define FLASH_OB_BOOT0_RMP      (0x02U)
#define FLASH_OB_RST_NORMP      (0x00U)
#define FLASH_OB_RST_RMP        (0x01U)

#define FLASH_OB_BOOT0_VALID(x) (((x) == FLASH_OB_BOOT0_NORMP) || ((x) == FLASH_OB_BOOT0_RMP))
#define FLASH_OB_RST_VALID(x)   (((x) == FLASH_OB_RST_NORMP) || ((x) == FLASH_OB_RST_RMP))

/**
 * @brief Flash read latency selection.
 */
typedef enum {
    FLASH_LATENCY_0WS = 0U,
    FLASH_LATENCY_1WS = 1U,
    FLASH_LATENCY_2WS = 2U
} flash_latency_t;

#define FLASH_LATENCY_VALID(x) \
    (((x) == FLASH_LATENCY_0WS) || ((x) == FLASH_LATENCY_1WS) || ((x) == FLASH_LATENCY_2WS))

/**
 * @brief Set Flash read wait-state latency.
 * @param latency  Number of wait states (FLASH_LATENCY_0WS..2WS).
 */
void flash_latency_set(flash_latency_t latency);

/**
 * @brief Enable the Flash prefetch buffer.
 */
void flash_prefetch_enable(void);

/**
 * @brief Disable the Flash prefetch buffer.
 */
void flash_prefetch_disable(void);

/**
 * @brief Query whether the Flash prefetch buffer is currently active.
 * @retval true   Prefetch buffer is enabled.
 * @retval false  Prefetch buffer is disabled.
 */
bool flash_prefetch_status_get(void);

/**
 * @brief Unlock the Flash program/erase control register.
 */
void flash_unlock(void);

/**
 * @brief Lock the Flash program/erase control register.
 */
void flash_lock(void);

/**
 * @brief Unlock the Flash option bytes for programming/erasing.
 */
void flash_ob_unlock(void);

/**
 * @brief Lock the Flash option bytes.
 */
void flash_ob_lock(void);

/**
 * @brief Trigger an option byte reload (causes a system reset).
 */
void flash_ob_launch(void);

/**
 * @brief Wait until the current Flash operation completes or times out.
 * @param timeout  Loop iteration timeout counter.
 * @retval MH_OK           Operation completed without error.
 * @retval MH_ERR_TIMEOUT  Timed out while BSY remained set.
 * @retval MH_ERR_HW       Programming or write-protection error detected.
 */
mh_status_t flash_wait_last_op(uint32_t timeout);

/**
 * @brief Erase one Flash memory page.
 * @param page_addr  Start address of the Flash page to erase.
 * @retval MH_OK           Erase succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_page_erase(uint32_t page_addr);

/**
 * @brief Erase all main Flash memory pages.
 * @retval MH_OK           Mass erase succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_mass_erase(void);

/**
 * @brief Program a 16-bit half-word into Flash memory.
 * @param addr  Half-word aligned Flash destination address.
 * @param data  16-bit value to program.
 * @retval MH_OK           Programming succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_halfword_program(uint32_t addr, uint16_t data);

/**
 * @brief Program a 32-bit word into Flash memory as two consecutive half-words.
 * @param addr  Word aligned Flash destination address.
 * @param data  32-bit value to program.
 * @retval MH_OK           Programming succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_word_program(uint32_t addr, uint32_t data);

/**
 * @brief Erase option bytes while preserving the current RDP level.
 * @retval MH_OK           Erase succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_ob_erase(void);

/**
 * @brief Configure the Flash read-out protection (RDP) level.
 * @param rdp_level  One of FLASH_OB_RDP_LEVEL_0..2.
 * @retval MH_OK           Programming succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_ob_rdp_config(uint8_t rdp_level);

/**
 * @brief Configure option byte USER1 pin remapping (PF2/NRST and PF3/BOOT0).
 * @param boot0_rmp  FLASH_OB_BOOT0_NORMP or FLASH_OB_BOOT0_RMP.
 * @param rst_rmp    FLASH_OB_RST_NORMP or FLASH_OB_RST_RMP.
 * @retval MH_OK           Programming succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_ob_user1_config(uint8_t boot0_rmp, uint8_t rst_rmp);

/**
 * @brief Enable write protection on the specified Flash page groups.
 * @param pages_mask  Bitmask of Flash write-protection sectors (bits [15:0]).
 * @retval MH_OK           Programming succeeded.
 * @retval MH_ERR_TIMEOUT  Operation timed out.
 * @retval MH_ERR_HW       Hardware error flag set.
 */
mh_status_t flash_ob_wrp_enable(flash_ob_wrp_mask_t pages_mask);

/**
 * @brief Enable Flash interrupt sources.
 * @param it_mask  Bitmask of FLASH_IT_* sources to enable.
 */
void flash_it_enable(flash_it_mask_t it_mask);

/**
 * @brief Disable Flash interrupt sources.
 * @param it_mask  Bitmask of FLASH_IT_* sources to disable.
 */
void flash_it_disable(flash_it_mask_t it_mask);

/**
 * @brief Read a Flash status flag.
 * @param flag  FLASH_FLAG_* flag to test.
 * @retval true   Flag is set.
 * @retval false  Flag is clear.
 */
bool flash_flag_get(flash_flag_mask_t flag);

/**
 * @brief Clear Flash status flags.
 * @param flags  Bitmask of FLASH_FLAG_* flags to clear.
 */
void flash_flag_clear(flash_flag_mask_t flags);

typedef enum {
    FLASH_OP_READY,
    FLASH_OP_BUSY,
    FLASH_OP_WRITE_PROTECTED,
    FLASH_OP_PROGRAM_ERROR
} flash_op_status_t;

typedef uint8_t flash_ob_user_mask_t;
#define FLASH_OB_USER_WATCHDOG_SOFTWARE MH_BIT(0U)
#define FLASH_OB_USER_NO_STOP_RESET     MH_BIT(1U)
#define FLASH_OB_USER_NO_STANDBY_RESET  MH_BIT(2U)
#define FLASH_OB_USER_NBOOT1            MH_BIT(4U)
#define FLASH_OB_USER_VDDA_MONITOR      MH_BIT(5U)
#define FLASH_OB_USER_SRAM_PARITY_OFF   MH_BIT(6U)
#define FLASH_OB_USER_VALID_MASK (FLASH_OB_USER_WATCHDOG_SOFTWARE | FLASH_OB_USER_NO_STOP_RESET | \
                                  FLASH_OB_USER_NO_STANDBY_RESET | FLASH_OB_USER_NBOOT1 | \
                                  FLASH_OB_USER_VDDA_MONITOR | FLASH_OB_USER_SRAM_PARITY_OFF)
#define FLASH_OB_USER_VALID(x) (((x) & ~FLASH_OB_USER_VALID_MASK) == 0U)

#define FLASH_OB_DATA0_ADDR (OB_BASE + 0x04UL)
#define FLASH_OB_DATA1_ADDR (OB_BASE + 0x06UL)

/** @brief Read Flash status without waiting or clearing flags. */
flash_op_status_t flash_status_get(void);

/** @brief Read the active USER option bits loaded into OBR. */
uint8_t flash_ob_user_get(void);

/** @brief Read the active WRP option bits (zero denotes protection). */
uint32_t flash_ob_wrp_get(void);

/** @brief Return whether either read protection level is active. */
bool flash_ob_rdp_get(void);

/** @brief Program an erased user data option byte after unlocking option bytes. */
mh_status_t flash_ob_data_program(uint32_t addr, uint8_t data);

/** @brief Program the complete USER byte after option byte unlock and erase. */
mh_status_t flash_ob_user_write(flash_ob_user_mask_t flags);

/** @brief Program USER including watchdog and low-power reset policy after unlock and erase. */
mh_status_t flash_ob_user_config(bool watchdog_software, bool no_stop_reset, bool no_standby_reset);

/** @brief Program the raw nBOOT1 option bit after option byte unlock and erase. */
mh_status_t flash_ob_boot_config(bool nboot1);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_FLASH_H */
