/**
 * @file    main.c
 * @brief   PCROP (Proprietary Code Read-Out Protection) test example.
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

#define TEST_CODE_NUMBER (1024U)

typedef struct {
    uint8_t (*pcrop_config)(uint8_t block, uint8_t state, uint32_t saddr, uint32_t eaddr);
} mh_rom_func_t;

#define MH_INTERLIB ((const mh_rom_func_t *)(0x1FFFD81CUL))

static void rcc_clk_config(void);
static void uart_config(uint32_t baud);

#if defined(__CC_ARM)
#pragma arm section code = ".ARM.__at_0x8008000"
#endif
static uint32_t func_test_add(uint32_t a, uint32_t b)
{
    return a + b;
}
#if defined(__CC_ARM)
#pragma arm section
#endif

#if defined(__CC_ARM)
#pragma arm section code = ".ARM.__at_0x8008100"
#endif
static uint32_t func_test_sub(uint32_t a, uint32_t b)
{
    return a - b;
}
#if defined(__CC_ARM)
#pragma arm section
#endif

static void print_menu(void)
{
    bsp_log_info("/*********************************************************/\n");
    bsp_log_info("1: Read Addr 0x8008000 (1KByte)\n");
    bsp_log_info("2: Execute Addr 0x8008000 ~ 0x8008400 Function\n");
    bsp_log_info("3: Enable PCROP (Addr 0x8008000 ~ 0x8008400)\n");
    bsp_log_info("4: Disable PCROP (Addr 0x8008000 ~ 0x8008400)\n");
    bsp_log_info("r: Show List\n");
    bsp_log_info("/*********************************************************/\n");
}

static uint8_t get_cmd(void)
{
    if (usart_flag_get(USART1, USART_FLAG_RXNE)) {
        return (uint8_t)usart_data_recv(USART1);
    }
    return 0U;
}

int main(void)
{
    rcc_clocks_t clocks;
    uint8_t      cmd;
    uint8_t      state;
    uint32_t     i;

    rcc_clk_config();
    delay_init();
    uart_config(115200UL);
    rcc_clocks_get(&clocks);

    bsp_log_info("\n");
    bsp_log_info("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n",
                 (float)clocks.sysclk / 1000000.0f,
                 (float)clocks.hclk / 1000000.0f,
                 (float)clocks.pclk / 1000000.0f);

    bsp_log_info("PCROP Test. Protect Test Addr 0x8008000, Size 1KByte.\n");
    print_menu();

    while (1) {
        cmd = get_cmd();
        switch (cmd) {
        case '1':
            for (i = 0UL; i < (TEST_CODE_NUMBER / 4UL); i++) {
                uint32_t addr = 0x08008000UL + (i * 4UL);
                bsp_log_info("Addr: 0x%lx, Value: 0x%lx\n",
                             (unsigned long)addr,
                             (unsigned long)(*(volatile uint32_t *)addr));
            }
            break;
        case '2':
            bsp_log_info("func_test_add -> %lu\n", (unsigned long)func_test_add(500UL, 100UL));
            bsp_log_info("func_test_sub -> %lu\n", (unsigned long)func_test_sub(400UL, 100UL));
            break;
        case '3':
            bsp_log_info("Enable PCROP, Addr 0x8008000 ~ 0x8008400\n");
            state = MH_INTERLIB->pcrop_config(1U, 0xA5U, 0x08008000UL, 0x08008400UL);
            if (state != 0U) {
                bsp_log_err("state = 0x%x\n", state);
                while (1) {
                }
            }
            break;
        case '4':
            bsp_log_info("Disable PCROP, Addr 0x8008000 ~ 0x8008400\n");
            state = MH_INTERLIB->pcrop_config(1U, 0x00U, 0x08008000UL, 0x08008400UL);
            if (state != 0U) {
                bsp_log_err("state = 0x%x\n", state);
                while (1) {
                }
            }
            break;
        case 'r':
            print_menu();
            break;
        default:
            break;
        }
    }
}

static void rcc_clk_config(void)
{
    rcc_deinit();
    rcc_hse_enable();
    rcc_flag_wait(RCC_FLAG_HSERDY, true);

    rcc_pll_disable();
    rcc_pll_config(RCC_PLL_SRC_HSE, 9U);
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
