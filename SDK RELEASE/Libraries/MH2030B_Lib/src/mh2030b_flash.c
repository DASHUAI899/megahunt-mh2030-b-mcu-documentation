/**
 * @file    mh2030b_flash.c
 * @brief   FLASH peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_flash.h"

#define FLASH_ERASE_TIMEOUT          (0x000B0000UL)
#define FLASH_PROGRAM_TIMEOUT        (0x00002000UL)
#define FLASH_HALFWORD_MASK          (0xFFFFUL)
#define FLASH_HALFWORD_BITS          (16U)
#define FLASH_HALFWORD_SIZE          (2UL)
#define FLASH_OB_WRP_HIGH_SHIFT      (8U)
#define FLASH_OB_WRP_UNPROTECTED     (0xFFU)

static mh_status_t flash_ob_halfword_program(volatile uint16_t *option, uint8_t value)
{
    if ((FLASH->cr & FLASH_CR_OPTWRE_MASK) == 0UL) {
        return MH_ERR_HW;
    }

    mh_status_t status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTPG_MASK);
    *option = (uint16_t)value;
    status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTPG_MASK);
    return status;
}

void flash_latency_set(flash_latency_t latency)
{
    MH_ASSERT(FLASH_LATENCY_VALID(latency));
    MH_REG_MOD(FLASH->acr, FLASH_ACR_LATENCY_MASK,
               MH_FIELD_PREP(FLASH_ACR_LATENCY_MASK, FLASH_ACR_LATENCY_POS, latency));
}

void flash_prefetch_enable(void)
{
    MH_REG_SET(FLASH->acr, FLASH_ACR_PRFTBE_MASK);
}

void flash_prefetch_disable(void)
{
    MH_REG_CLR(FLASH->acr, FLASH_ACR_PRFTBE_MASK);
}

bool flash_prefetch_status_get(void)
{
    return (FLASH->acr & FLASH_ACR_PRFTBS_MASK) != 0UL;
}

void flash_unlock(void)
{
    if ((FLASH->cr & FLASH_CR_LOCK_MASK) != 0UL) {
        FLASH->keyr = FLASH_KEY1;
        FLASH->keyr = FLASH_KEY2;
    }
}

void flash_lock(void)
{
    MH_REG_SET(FLASH->cr, FLASH_CR_LOCK_MASK);
}

void flash_ob_unlock(void)
{
    if ((FLASH->cr & FLASH_CR_OPTWRE_MASK) == 0UL) {
        FLASH->optkeyr = FLASH_OPT_KEY1;
        FLASH->optkeyr = FLASH_OPT_KEY2;
    }
}

void flash_ob_lock(void)
{
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTWRE_MASK);
}

void flash_ob_launch(void)
{
    MH_REG_SET(FLASH->cr, FLASH_CR_OBL_LAUNCH_MASK);
}

mh_status_t flash_wait_last_op(uint32_t timeout)
{
    uint32_t sr;

    while (((sr = FLASH->sr) & FLASH_SR_BSY_MASK) != 0UL) {
        if (timeout == 0UL) {
            return MH_ERR_TIMEOUT;
        }
        timeout--;
    }

    if ((sr & (FLASH_SR_PGERR_MASK | FLASH_SR_WRPRTERR_MASK)) != 0UL) {
        return MH_ERR_HW;
    }
    return MH_OK;
}

mh_status_t flash_page_erase(uint32_t page_addr)
{
    mh_status_t status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_PER_MASK);
    FLASH->ar = page_addr;
    MH_REG_SET(FLASH->cr, FLASH_CR_STRT_MASK);

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_PER_MASK);
    return status;
}

mh_status_t flash_mass_erase(void)
{
    mh_status_t status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_MER_MASK);
    MH_REG_SET(FLASH->cr, FLASH_CR_STRT_MASK);

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_MER_MASK);
    return status;
}

mh_status_t flash_halfword_program(uint32_t addr, uint16_t data)
{
    mh_status_t status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_PG_MASK);
    *(__IO uint16_t *)addr = data;

    status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_PG_MASK);
    return status;
}

mh_status_t flash_word_program(uint32_t addr, uint32_t data)
{
    mh_status_t status = flash_halfword_program(addr, (uint16_t)(data & FLASH_HALFWORD_MASK));
    if (status != MH_OK) {
        return status;
    }
    return flash_halfword_program(addr + FLASH_HALFWORD_SIZE,
                                  (uint16_t)(data >> FLASH_HALFWORD_BITS));
}

mh_status_t flash_ob_erase(void)
{
    uint8_t     rdp = FLASH_OB_RDP_LEVEL_0;
    mh_status_t status;

    if ((FLASH->obr & FLASH_OBR_RDPRT1_MASK) != 0UL) {
        rdp = FLASH_OB_RDP_LEVEL_1;
    }

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTER_MASK);
    MH_REG_SET(FLASH->cr, FLASH_CR_STRT_MASK);

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTER_MASK);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTPG_MASK);
    OB->rdp = (uint16_t)rdp;
    status  = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTPG_MASK);
    return status;
}

mh_status_t flash_ob_rdp_config(uint8_t rdp_level)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_RDP_VALID(rdp_level));

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTER_MASK);
    MH_REG_SET(FLASH->cr, FLASH_CR_STRT_MASK);

    status = flash_wait_last_op(FLASH_ERASE_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTER_MASK);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTPG_MASK);
    OB->rdp = (uint16_t)rdp_level;
    status  = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTPG_MASK);
    return status;
}

mh_status_t flash_ob_user1_config(uint8_t boot0_rmp, uint8_t rst_rmp)
{
    mh_status_t status;

    MH_ASSERT(FLASH_OB_BOOT0_VALID(boot0_rmp));
    MH_ASSERT(FLASH_OB_RST_VALID(rst_rmp));

    status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTPG_MASK);
    OB->user1 = (uint16_t)((uint16_t)(boot0_rmp | rst_rmp) | FLASH_OB_USER1_RESERVED_MASK);
    status    = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTPG_MASK);
    return status;
}

mh_status_t flash_ob_wrp_enable(flash_ob_wrp_mask_t pages_mask)
{
    uint32_t    inv    = ~pages_mask;
    uint16_t    wrp0   = (uint16_t)(inv & FLASH_OB_WRP_BYTE_MASK);
    uint16_t    wrp1   = (uint16_t)((inv >> FLASH_OB_WRP_HIGH_SHIFT) & FLASH_OB_WRP_BYTE_MASK);
    mh_status_t status = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);

    if (status != MH_OK) {
        return status;
    }

    MH_REG_SET(FLASH->cr, FLASH_CR_OPTPG_MASK);
    if (wrp0 != FLASH_OB_WRP_UNPROTECTED) {
        OB->wrp0 = wrp0;
        status   = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    }
    if ((status == MH_OK) && (wrp1 != FLASH_OB_WRP_UNPROTECTED)) {
        OB->wrp1 = wrp1;
        status   = flash_wait_last_op(FLASH_PROGRAM_TIMEOUT);
    }
    MH_REG_CLR(FLASH->cr, FLASH_CR_OPTPG_MASK);
    return status;
}

void flash_it_enable(flash_it_mask_t it_mask)
{
    MH_ASSERT((it_mask & ~FLASH_IT_ALL_MASK) == 0UL);
    MH_REG_SET(FLASH->cr, it_mask);
}

void flash_it_disable(flash_it_mask_t it_mask)
{
    MH_ASSERT((it_mask & ~FLASH_IT_ALL_MASK) == 0UL);
    MH_REG_CLR(FLASH->cr, it_mask);
}

bool flash_flag_get(flash_flag_mask_t flag)
{
    MH_ASSERT((flag & ~FLASH_FLAG_ALL_MASK) == 0UL);
    return (FLASH->sr & flag) != 0UL;
}

void flash_flag_clear(flash_flag_mask_t flags)
{
    MH_ASSERT((flags & ~FLASH_FLAG_CLEAR_ALL_MASK) == 0UL);
    FLASH->sr = flags;
}

flash_op_status_t flash_status_get(void)
{
    const uint32_t status = FLASH->sr;
    if ((status & FLASH_SR_BSY_MASK) != 0UL) {
        return FLASH_OP_BUSY;
    }
    if ((status & FLASH_SR_WRPRTERR_MASK) != 0UL) {
        return FLASH_OP_WRITE_PROTECTED;
    }
    return (status & FLASH_SR_PGERR_MASK) != 0UL ? FLASH_OP_PROGRAM_ERROR : FLASH_OP_READY;
}

uint8_t flash_ob_user_get(void)
{
    return (uint8_t)MH_FIELD_GET(FLASH_OBR_USER_MASK, FLASH_OBR_USER_POS, FLASH->obr);
}

uint32_t flash_ob_wrp_get(void)
{
    return FLASH->wrpr;
}

bool flash_ob_rdp_get(void)
{
    return (FLASH->obr & (FLASH_OBR_RDPRT1_MASK | FLASH_OBR_RDPRT2_MASK)) != 0UL;
}

mh_status_t flash_ob_data_program(uint32_t addr, uint8_t data)
{
    MH_ASSERT((addr == FLASH_OB_DATA0_ADDR) || (addr == FLASH_OB_DATA1_ADDR));
    if ((addr != FLASH_OB_DATA0_ADDR) && (addr != FLASH_OB_DATA1_ADDR)) {
        return MH_ERR_PARAM;
    }
    return flash_ob_halfword_program((volatile uint16_t *)(uintptr_t)addr, data);
}

mh_status_t flash_ob_user_write(flash_ob_user_mask_t flags)
{
    MH_ASSERT(FLASH_OB_USER_VALID(flags));
    if (!FLASH_OB_USER_VALID(flags)) {
        return MH_ERR_PARAM;
    }
    return flash_ob_halfword_program(&OB->user, (uint8_t)(flags | (uint8_t)~FLASH_OB_USER_VALID_MASK));
}

mh_status_t flash_ob_user_config(bool watchdog_software, bool no_stop_reset, bool no_standby_reset)
{
    const uint8_t mask = FLASH_OB_USER_WATCHDOG_SOFTWARE | FLASH_OB_USER_NO_STOP_RESET |
                         FLASH_OB_USER_NO_STANDBY_RESET;
    const uint8_t flags = (uint8_t)(flash_ob_user_get() & FLASH_OB_USER_VALID_MASK & ~mask) |
                          (watchdog_software ? FLASH_OB_USER_WATCHDOG_SOFTWARE : 0U) |
                          (no_stop_reset ? FLASH_OB_USER_NO_STOP_RESET : 0U) |
                          (no_standby_reset ? FLASH_OB_USER_NO_STANDBY_RESET : 0U);
    return flash_ob_user_write(flags);
}

mh_status_t flash_ob_boot_config(bool nboot1)
{
    uint8_t flags = (uint8_t)(flash_ob_user_get() & FLASH_OB_USER_VALID_MASK & ~FLASH_OB_USER_NBOOT1);
    if (nboot1) {
        flags |= FLASH_OB_USER_NBOOT1;
    }
    return flash_ob_user_write(flags);
}
