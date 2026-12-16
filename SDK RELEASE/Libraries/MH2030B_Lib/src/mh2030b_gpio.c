/**
 * @file    mh2030b_gpio.c
 * @brief   GPIO peripheral driver implementation for MH2030B series MCUs.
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

#include "mh2030b_gpio.h"
#include "mh2030b_rcc.h"

#define GPIO_AFR_PIN_SHIFT    (3U)
#define GPIO_AFR_PIN_MASK     (0x7U)
#define GPIO_BSRR_RESET_SHIFT (16U)

void gpio_deinit(gpio_reg_t *gpio)
{
    rcc_ahb_periph_mask_t mask = 0UL;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (gpio == GPIOA) {
        mask = RCC_AHB_GPIOA;
    } else if (gpio == GPIOB) {
        mask = RCC_AHB_GPIOB;
    } else if (gpio == GPIOC) {
        mask = RCC_AHB_GPIOC;
    } else if (gpio == GPIOD) {
        mask = RCC_AHB_GPIOD;
    } else if (gpio == GPIOF) {
        mask = RCC_AHB_GPIOF;
    } else {
        return;
    }

    rcc_ahb_reset_enable(mask);
    rcc_ahb_reset_disable(mask);
}

void gpio_cfg_default(gpio_cfg_t *cfg)
{
    MH_ASSERT(cfg != NULL);

    if (cfg == NULL) {
        return;
    }

    cfg->pins  = GPIO_PIN_ALL;
    cfg->mode  = GPIO_MODE_INPUT;
    cfg->otype = GPIO_OTYPE_PP;
    cfg->speed = GPIO_SPEED_LOW;
    cfg->pull  = GPIO_PULL_NONE;
}

void gpio_init(gpio_reg_t *gpio, const gpio_cfg_t *cfg)
{
    uint32_t pos;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(cfg != NULL);

    if ((gpio == NULL) || (cfg == NULL)) {
        return;
    }

    MH_ASSERT(GPIO_MODE_VALID(cfg->mode));
    MH_ASSERT(GPIO_OTYPE_VALID(cfg->otype));
    MH_ASSERT(GPIO_SPEED_VALID(cfg->speed));
    MH_ASSERT(GPIO_PULL_VALID(cfg->pull));

    for (pos = 0U; pos < GPIO_PIN_COUNT; pos++) {
        uint32_t pin_mask = MH_BIT(pos);
        uint32_t shift;
        uint32_t field_mask;

        if ((cfg->pins & pin_mask) == 0UL) {
            continue;
        }

        shift      = pos * GPIO_FIELD_2BIT_WIDTH;
        field_mask = GPIO_FIELD_2BIT_MASK << shift;

        if ((cfg->mode == GPIO_MODE_OUTPUT) || (cfg->mode == GPIO_MODE_AF)) {
            MH_REG_MOD(gpio->ospeedr, field_mask, MH_FIELD_PREP(field_mask, shift, cfg->speed));
            MH_REG_MOD(gpio->otyper, pin_mask, MH_FIELD_PREP(pin_mask, pos, cfg->otype));
        }

        MH_REG_MOD(gpio->moder, field_mask, MH_FIELD_PREP(field_mask, shift, cfg->mode));
        MH_REG_MOD(gpio->pupdr, field_mask, MH_FIELD_PREP(field_mask, shift, cfg->pull));
    }
}

void gpio_af_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_af_t af)
{
    uint32_t pos;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_AF_VALID(af));

    if (gpio == NULL) {
        return;
    }

    for (pos = 0U; pos < GPIO_PIN_COUNT; pos++) {
        if ((pins & MH_BIT(pos)) != 0UL) {
            uint32_t reg_idx    = pos >> GPIO_AFR_PIN_SHIFT;
            uint32_t shift      = (pos & GPIO_AFR_PIN_MASK) * GPIO_AF_FIELD_WIDTH;
            uint32_t field_mask = GPIO_AF_FIELD_MASK << shift;
            MH_REG_MOD(gpio->afr[reg_idx], field_mask, MH_FIELD_PREP(field_mask, shift, af));
        }
    }
}

void gpio_drive_strength_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_drive_t drive)
{
    uint32_t pos;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));
    MH_ASSERT(GPIO_DRIVE_VALID(drive));

    if (gpio == NULL) {
        return;
    }

    for (pos = 0U; pos < GPIO_PIN_COUNT; pos++) {
        if ((pins & MH_BIT(pos)) != 0UL) {
            uint32_t shift      = pos * GPIO_FIELD_2BIT_WIDTH;
            uint32_t field_mask = GPIO_FIELD_2BIT_MASK << shift;
            MH_REG_MOD(gpio->ds, field_mask, MH_FIELD_PREP(field_mask, shift, drive));
        }
    }
}

void gpio_pin_lock(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t tmp;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (gpio == NULL) {
        return;
    }

    tmp        = GPIO_LCKR_LCKK_MASK | (pins & GPIO_PIN_ALL_MASK);
    gpio->lckr = tmp;
    gpio->lckr = pins & GPIO_PIN_ALL_MASK;
    gpio->lckr = tmp;
    tmp        = gpio->lckr;
    (void)tmp;
}

void gpio_pin_set(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->bsrr = pins & GPIO_PIN_ALL_MASK;
}

void gpio_pin_reset(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->brr = pins & GPIO_PIN_ALL_MASK;
}

void gpio_pin_toggle(gpio_reg_t *gpio, gpio_pin_mask_t pins)
{
    uint32_t odr;
    uint32_t mask = pins & GPIO_PIN_ALL_MASK;

    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    odr        = gpio->odr;
    gpio->bsrr = ((odr & mask) << GPIO_BSRR_RESET_SHIFT) | (~odr & mask);
}

void gpio_pin_write(gpio_reg_t *gpio, gpio_pin_mask_t pins, bool level)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    if (level) {
        gpio->bsrr = pins & GPIO_PIN_ALL_MASK;
    } else {
        gpio->brr = pins & GPIO_PIN_ALL_MASK;
    }
}

bool gpio_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (gpio->idr & pin) != 0UL;
}

bool gpio_pin_output_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (gpio->odr & pin) != 0UL;
}

uint16_t gpio_port_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (uint16_t)(gpio->idr & GPIO_PIN_ALL_MASK);
}

uint16_t gpio_port_output_read(const gpio_reg_t *gpio)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    return (uint16_t)(gpio->odr & GPIO_PIN_ALL_MASK);
}

void gpio_port_write(gpio_reg_t *gpio, uint16_t value)
{
    MH_ASSERT(GPIO_INSTANCE_VALID(gpio));

    gpio->odr = (uint32_t)value;
}
