/**
 * @file    mh2030b_gpio.h
 * @brief   GPIO peripheral driver interface for MH2030B series MCUs.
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

#ifndef MH2030B_GPIO_H
#define MH2030B_GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "mh2030b.h"

/* Parameter validation macros */
#define GPIO_INSTANCE_VALID(x)                                                \
    (((x) == GPIOA) || ((x) == GPIOB) || ((x) == GPIOC) || ((x) == GPIOD) ||  \
     ((x) == GPIOF))
#define GPIO_MODE_VALID(x)                                                    \
    (((x) == GPIO_MODE_INPUT) || ((x) == GPIO_MODE_OUTPUT) ||                 \
     ((x) == GPIO_MODE_AF) || ((x) == GPIO_MODE_ANALOG))
#define GPIO_OTYPE_VALID(x)    (((x) == GPIO_OTYPE_PP) || ((x) == GPIO_OTYPE_OD))
#define GPIO_SPEED_VALID(x)                                                   \
    (((x) == GPIO_SPEED_LOW) || ((x) == GPIO_SPEED_MEDIUM) ||                 \
     ((x) == GPIO_SPEED_HIGH))
#define GPIO_PULL_VALID(x)                                                    \
    (((x) == GPIO_PULL_NONE) || ((x) == GPIO_PULL_UP) || ((x) == GPIO_PULL_DOWN))
#define GPIO_DRIVE_VALID(x)                                                   \
    (((x) == GPIO_DRIVE_LEVEL_0) || ((x) == GPIO_DRIVE_LEVEL_1) ||              \
     ((x) == GPIO_DRIVE_LEVEL_2) || ((x) == GPIO_DRIVE_LEVEL_3))
#define GPIO_AF_VALID(x)                                                      \
    (((x) == GPIO_AF_0) || ((x) == GPIO_AF_1) || ((x) == GPIO_AF_2) ||        \
     ((x) == GPIO_AF_3) || ((x) == GPIO_AF_4) || ((x) == GPIO_AF_5) ||        \
     ((x) == GPIO_AF_6) || ((x) == GPIO_AF_7) || ((x) == GPIO_AF_8) ||        \
     ((x) == GPIO_AF_9) || ((x) == GPIO_AF_10))

/* GPIO pin bitmasks (combinable with '|') */
#define GPIO_PIN_0    MH_BIT(0U)
#define GPIO_PIN_1    MH_BIT(1U)
#define GPIO_PIN_2    MH_BIT(2U)
#define GPIO_PIN_3    MH_BIT(3U)
#define GPIO_PIN_4    MH_BIT(4U)
#define GPIO_PIN_5    MH_BIT(5U)
#define GPIO_PIN_6    MH_BIT(6U)
#define GPIO_PIN_7    MH_BIT(7U)
#define GPIO_PIN_8    MH_BIT(8U)
#define GPIO_PIN_9    MH_BIT(9U)
#define GPIO_PIN_10   MH_BIT(10U)
#define GPIO_PIN_11   MH_BIT(11U)
#define GPIO_PIN_12   MH_BIT(12U)
#define GPIO_PIN_13   MH_BIT(13U)
#define GPIO_PIN_14   MH_BIT(14U)
#define GPIO_PIN_15   MH_BIT(15U)
#define GPIO_PIN_ALL  (0x0000FFFFUL)
typedef uint32_t gpio_pin_mask_t;

/**
 * @brief GPIO alternate function selection (AF0..AF10).
 */
typedef enum {
    GPIO_AF_0  = 0U,  /*!< Alternate function 0 */
    GPIO_AF_1  = 1U,  /*!< Alternate function 1 */
    GPIO_AF_2  = 2U,  /*!< Alternate function 2 */
    GPIO_AF_3  = 3U,  /*!< Alternate function 3 */
    GPIO_AF_4  = 4U,  /*!< Alternate function 4 */
    GPIO_AF_5  = 5U,  /*!< Alternate function 5 */
    GPIO_AF_6  = 6U,  /*!< Alternate function 6 */
    GPIO_AF_7  = 7U,  /*!< Alternate function 7 */
    GPIO_AF_8  = 8U,  /*!< Alternate function 8 */
    GPIO_AF_9  = 9U,  /*!< Alternate function 9 */
    GPIO_AF_10 = 10U  /*!< Alternate function 10 */
} gpio_af_t;

/**
 * @brief GPIO pin mode selection.
 */
typedef enum {
    GPIO_MODE_INPUT  = 0x00U, /*!< Digital input */
    GPIO_MODE_OUTPUT = 0x01U, /*!< General-purpose output */
    GPIO_MODE_AF     = 0x02U, /*!< Alternate function */
    GPIO_MODE_ANALOG = 0x03U  /*!< Analog mode */
} gpio_mode_t;

/**
 * @brief GPIO output type selection.
 */
typedef enum {
    GPIO_OTYPE_PP = 0x00U, /*!< Push-pull output */
    GPIO_OTYPE_OD = 0x01U  /*!< Open-drain output */
} gpio_otype_t;

/**
 * @brief GPIO output speed selection.
 */
typedef enum {
    GPIO_SPEED_LOW    = 0x00U, /*!< Low speed (2 MHz) */
    GPIO_SPEED_MEDIUM = 0x01U, /*!< Medium speed (10 MHz) */
    GPIO_SPEED_HIGH   = 0x03U  /*!< High speed (50 MHz) */
} gpio_speed_t;

/**
 * @brief GPIO pull-up/pull-down selection.
 */
typedef enum {
    GPIO_PULL_NONE = 0x00U, /*!< No pull resistor */
    GPIO_PULL_UP   = 0x01U, /*!< Internal pull-up */
    GPIO_PULL_DOWN = 0x02U  /*!< Internal pull-down */
} gpio_pull_t;

/**
 * @brief GPIO pin drive strength selection (MH2030B DS register).
 */
typedef enum {
    GPIO_DRIVE_LEVEL_0 = 0x00U, /*!< Drive strength level 0 */
    GPIO_DRIVE_LEVEL_1 = 0x01U, /*!< Drive strength level 1 */
    GPIO_DRIVE_LEVEL_2 = 0x02U, /*!< Drive strength level 2 */
    GPIO_DRIVE_LEVEL_3 = 0x03U  /*!< Drive strength level 3 */
} gpio_drive_t;

/**
 * @brief GPIO pin configuration structure.
 */
typedef struct {
    gpio_pin_mask_t pins;  /*!< Bitmask of GPIO_PIN_0 .. GPIO_PIN_15 */
    gpio_mode_t     mode;  /*!< Pin operating mode */
    gpio_otype_t    otype; /*!< Output type (push-pull / open-drain) */
    gpio_speed_t    speed; /*!< Output slew rate */
    gpio_pull_t     pull;  /*!< Pull-up / pull-down resistor */
} gpio_cfg_t;

/**
 * @brief  Reset the specified GPIO port registers to their default values.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 */
void gpio_deinit(gpio_reg_t *gpio);

/**
 * @brief  Populate a gpio_cfg_t structure with safe default values.
 * @param  cfg  Pointer to the configuration structure.
 */
void gpio_cfg_default(gpio_cfg_t *cfg);

/**
 * @brief  Configure one or more pins on the specified GPIO port.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  cfg   Pointer to the configuration structure.
 */
void gpio_init(gpio_reg_t *gpio, const gpio_cfg_t *cfg);

/**
 * @brief  Configure alternate function mapping for one or more pins.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins  Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 * @param  af    Alternate function selection (gpio_af_t: GPIO_AF_0 .. GPIO_AF_10).
 */
void gpio_af_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_af_t af);

/**
 * @brief  Configure drive strength level for one or more pins.
 * @param  gpio   Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins   Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 * @param  drive  Drive strength level (gpio_drive_t).
 */
void gpio_drive_strength_set(gpio_reg_t *gpio, gpio_pin_mask_t pins, gpio_drive_t drive);

/**
 * @brief  Lock the configuration of one or more GPIO pins until next MCU reset.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins  Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 */
void gpio_pin_lock(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Drive selected GPIO output pin(s) high atomically.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins  Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 */
void gpio_pin_set(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Drive selected GPIO output pin(s) low atomically.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins  Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 */
void gpio_pin_reset(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Toggle the output state of selected GPIO pin(s).
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins  Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 */
void gpio_pin_toggle(gpio_reg_t *gpio, gpio_pin_mask_t pins);

/**
 * @brief  Set or reset selected GPIO output pin(s) according to level.
 * @param  gpio   Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pins   Pin bitmask (gpio_pin_mask_t: GPIO_PIN_0 .. GPIO_PIN_15).
 * @param  level  Output level (true = high, false = low).
 */
void gpio_pin_write(gpio_reg_t *gpio, gpio_pin_mask_t pins, bool level);

/**
 * @brief  Read the digital input state of a GPIO pin.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pin   Single GPIO pin bitmask (gpio_pin_mask_t).
 * @retval true if high, false if low.
 */
bool gpio_pin_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin);

/**
 * @brief  Read the output data latch state of a GPIO pin.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  pin   Single GPIO pin bitmask (gpio_pin_mask_t).
 * @retval true if output latch is high, false if low.
 */
bool gpio_pin_output_read(const gpio_reg_t *gpio, gpio_pin_mask_t pin);

/**
 * @brief  Read the entire 16-bit input data register of a GPIO port.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @retval 16-bit input port value.
 */
uint16_t gpio_port_read(const gpio_reg_t *gpio);

/**
 * @brief  Read the entire 16-bit output data register of a GPIO port.
 * @param  gpio  Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @retval 16-bit output port value.
 */
uint16_t gpio_port_output_read(const gpio_reg_t *gpio);

/**
 * @brief  Write the entire 16-bit output data register of a GPIO port.
 * @param  gpio   Pointer to the GPIO register block (see GPIO_INSTANCE_VALID).
 * @param  value  16-bit output port value.
 */
void gpio_port_write(gpio_reg_t *gpio, uint16_t value);

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_GPIO_H */
