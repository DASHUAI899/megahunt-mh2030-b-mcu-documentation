/**
 * @file    main.c
 * @brief   GPIO remap test for PF2 (NRST) and PF3 (BOOT0).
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

#include <stdio.h>
#include "bsp_delay.h"
#include "bsp_log.h"
#include "mh2030b.h"

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);
static void test_gpio_config(gpio_reg_t *gpio, gpio_mode_t mode, uint32_t pin);

static uint8_t get_cmd(void)
{
    if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
        return (uint8_t)usart_data_recv(USART1);
    }
    return 0U;
}

static void print_menu(void)
{
    bsp_log_info("/*********************************************************/\n");
    bsp_log_info("1: PF2(NRST) Out Test\n");
    bsp_log_info("2: PF2(NRST) In Test\n");
    bsp_log_info("3: PF3(BOOT0) Out Test\n");
    bsp_log_info("4: PF3(BOOT0) In Test\n");
    bsp_log_info("c: Config NRST -> PF2, BOOT0 -> PF3\n");
    bsp_log_info("d: Config PF2 -> NRST, PF3 -> BOOT0\n");
    bsp_log_info("r: Show List\n");
    bsp_log_info("/*********************************************************/\n");
}

int main(void)
{
    rcc_clocks_t clocks;
    uint8_t      cmd;

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("GPIO IOTest PF2(NRST) PF3(BOOT0)\n");
    bsp_log_info("Addr:0x1FFFF810, Value:0x%lx\n",
                 (unsigned long)(*(volatile uint32_t *)0x1FFFF810UL));
    print_menu();

    while (1) {
        cmd = get_cmd();
        switch (cmd) {
        case '1':
            bsp_log_info("1: PF2(NRST) Out Test\n");
            test_gpio_config(GPIOF, GPIO_MODE_OUTPUT, GPIO_PIN_2);
            while (1) {
                gpio_pin_set(GPIOF, GPIO_PIN_2);
                delay_us(500UL);
                gpio_pin_reset(GPIOF, GPIO_PIN_2);
                delay_us(500UL);
            }
        case '2':
            bsp_log_info("2: PF2(NRST) In Test\n");
            test_gpio_config(GPIOF, GPIO_MODE_INPUT, GPIO_PIN_2);
            break;
        case '3':
            bsp_log_info("3: PF3(BOOT0) Out Test\n");
            test_gpio_config(GPIOF, GPIO_MODE_OUTPUT, GPIO_PIN_3);
            while (1) {
                gpio_pin_set(GPIOF, GPIO_PIN_3);
                delay_us(500UL);
                gpio_pin_reset(GPIOF, GPIO_PIN_3);
                delay_us(500UL);
            }
        case '4':
            bsp_log_info("4: PF3(BOOT0) In Test\n");
            test_gpio_config(GPIOF, GPIO_MODE_INPUT, GPIO_PIN_3);
            break;
        case 'c':
            bsp_log_info("Config NRST -> PF2, BOOT0 -> PF3\n");
            flash_unlock();
            flash_ob_unlock();
            flash_ob_erase();
            flash_ob_user1_config(FLASH_OB_BOOT0_NORMP, FLASH_OB_RST_NORMP);
            flash_ob_launch();
            break;
        case 'd':
            bsp_log_info("Config PF2 -> NRST, PF3 -> BOOT0\n");
            flash_unlock();
            flash_ob_unlock();
            flash_ob_erase();
            flash_ob_user1_config(FLASH_OB_BOOT0_RMP, FLASH_OB_RST_RMP);
            flash_ob_launch();
            break;
        case 'r':
            print_menu();
            break;
        default:
            break;
        }
    }
}

static void test_gpio_config(gpio_reg_t *gpio, gpio_mode_t mode, uint32_t pin)
{
    gpio_cfg_t cfg;
    exti_cfg_t exti;

    rcc_ahb_clock_enable(RCC_AHB_GPIOF);

    if (mode == GPIO_MODE_INPUT) {
        rcc_apb2_clock_enable(RCC_APB2_SYSCFG);
        if (pin == GPIO_PIN_2) {
            syscfg_exti_line_config(SYSCFG_EXTI_PORT_F, 2U);
            nvic_irq_enable(EXTI2_3_IRQn, 0U);
            exti_cfg_default(&exti);
            exti.lines   = EXTI_LINE_2;
            exti.mode    = EXTI_MODE_INTERRUPT;
            exti.trigger = EXTI_TRIG_FALLING;
            exti.enable  = true;
            exti_init(&exti);
        } else if (pin == GPIO_PIN_3) {
            syscfg_exti_line_config(SYSCFG_EXTI_PORT_F, 3U);
            nvic_irq_enable(EXTI2_3_IRQn, 0U);
            exti_cfg_default(&exti);
            exti.lines   = EXTI_LINE_3;
            exti.mode    = EXTI_MODE_INTERRUPT;
            exti.trigger = EXTI_TRIG_FALLING;
            exti.enable  = true;
            exti_init(&exti);
        }
    }

    gpio_cfg_default(&cfg);
    cfg.pins  = pin;
    cfg.mode  = mode;
    cfg.otype = GPIO_OTYPE_PP;
    cfg.speed = GPIO_SPEED_HIGH;
    cfg.pull  = GPIO_PULL_NONE;
    gpio_init(gpio, &cfg);
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hsi_enable();
    rcc_flag_wait(RCC_FLAG_HSIRDY, true);

    rcc_pll_disable();
    rcc_pll_config(RCC_PLL_SRC_HSI_DIV2, 18U);
    rcc_pll_enable();
    rcc_flag_wait(RCC_FLAG_PLLRDY, true);

    rcc_sysclk_source_set(RCC_SYSCLK_SRC_PLL);
    rcc_hclk_prescaler_set(RCC_HCLK_DIV1);
    rcc_pclk_prescaler_set(RCC_PCLK_DIV1);
}

static void uart_config(uint32_t baud)
{
    gpio_cfg_t  gpio;
    usart_cfg_t usart;

    rcc_apb2_clock_enable(RCC_APB2_USART1);
    rcc_ahb_clock_enable(RCC_AHB_GPIOA);

    gpio_af_set(GPIOA, GPIO_PIN_9 | GPIO_PIN_10, GPIO_AF_1);

    gpio_cfg_default(&gpio);
    gpio.pins  = GPIO_PIN_9;
    gpio.mode  = GPIO_MODE_AF;
    gpio.otype = GPIO_OTYPE_PP;
    gpio.speed = GPIO_SPEED_HIGH;
    gpio.pull  = GPIO_PULL_NONE;
    gpio_init(GPIOA, &gpio);

    gpio.pins = GPIO_PIN_10;
    gpio.pull = GPIO_PULL_UP;
    gpio_init(GPIOA, &gpio);

    usart_cfg_default(&usart);
    usart.baudrate = baud;
    usart_init(USART1, &usart);
    usart_enable(USART1);
}

void EXTI2_3_IRQHandler(void)
{
    if (exti_it_flag_get(EXTI_LINE_2)) {
        delay_ms(10U);
        bsp_log_info("PF2 edge detected\n");
        exti_flag_clear(EXTI_LINE_2);
    }
    if (exti_it_flag_get(EXTI_LINE_3)) {
        delay_ms(10U);
        bsp_log_info("PF3 edge detected\n");
        exti_flag_clear(EXTI_LINE_3);
    }
}

static int ser_put_char(int ch)
{
    while (!usart_flag_get(USART1, USART_FLAG_TC)) {
    }
    usart_data_send(USART1, (uint8_t)ch);
    return ch;
}

int fputc(int c, FILE *f)
{
    (void)f;
    if (c == '\n') {
        ser_put_char('\r');
    }
    return ser_put_char(c);
}
