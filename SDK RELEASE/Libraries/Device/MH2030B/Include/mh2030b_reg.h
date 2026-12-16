/**
 * @file    mh2030b_reg.h
 * @brief   Peripheral register map structures and bitfield definitions for MH2030B series MCUs.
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

#ifndef MH2030B_REG_H
#define MH2030B_REG_H

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================= */
/* FLASH & Option Bytes Register Blocks                                      */
/* ========================================================================= */

typedef struct {
    __IO uint32_t acr;      /*!< 0x00: Flash access control register */
    __IO uint32_t keyr;     /*!< 0x04: Flash key register */
    __IO uint32_t optkeyr;  /*!< 0x08: Flash option key register */
    __IO uint32_t sr;       /*!< 0x0C: Flash status register */
    __IO uint32_t cr;       /*!< 0x10: Flash control register */
    __IO uint32_t ar;       /*!< 0x14: Flash address register */
    uint32_t      reserved0;/*!< 0x18: Reserved */
    __IO uint32_t obr;      /*!< 0x1C: Option byte register */
    __IO uint32_t wrpr;     /*!< 0x20: Write protection register */
} flash_reg_t;

typedef struct {
    __IO uint16_t rdp;      /*!< 0x00: Read protection option byte */
    __IO uint16_t user;     /*!< 0x02: User option byte */
    __IO uint16_t data0;    /*!< 0x04: User data option byte 0 */
    __IO uint16_t data1;    /*!< 0x06: User data option byte 1 */
    __IO uint16_t wrp0;     /*!< 0x08: Write protection 0 */
    __IO uint16_t wrp1;     /*!< 0x0A: Write protection 1 */
    __IO uint16_t wrp2;     /*!< 0x0C: Write protection 2 */
    __IO uint16_t wrp3;     /*!< 0x0E: Write protection 3 */
    __IO uint16_t user1;    /*!< 0x10: Extended user option byte 1 */
} ob_reg_t;

#define FLASH                        ((flash_reg_t *)FLASH_REG_BASE)
#define OB                           ((ob_reg_t *)OB_BASE)

#define FLASH_ACR_LATENCY_POS        (0U)
#define FLASH_ACR_LATENCY_MASK       (0x7UL << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_LATENCY_0WS        (0x0UL << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_LATENCY_1WS        (0x1UL << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_LATENCY_2WS        (0x2UL << FLASH_ACR_LATENCY_POS)
#define FLASH_ACR_PRFTBE_MASK        MH_BIT(4U)
#define FLASH_ACR_PRFTBS_MASK        MH_BIT(5U)

#define FLASH_SR_BSY_MASK            MH_BIT(0U)
#define FLASH_SR_PGERR_MASK          MH_BIT(2U)
#define FLASH_SR_WRPRTERR_MASK       MH_BIT(4U)
#define FLASH_SR_EOP_MASK            MH_BIT(5U)

#define FLASH_CR_PG_MASK             MH_BIT(0U)
#define FLASH_CR_PER_MASK            MH_BIT(1U)
#define FLASH_CR_MER_MASK            MH_BIT(2U)
#define FLASH_CR_OPTPG_MASK          MH_BIT(4U)
#define FLASH_CR_OPTER_MASK          MH_BIT(5U)
#define FLASH_CR_STRT_MASK           MH_BIT(6U)
#define FLASH_CR_LOCK_MASK           MH_BIT(7U)
#define FLASH_CR_OPTWRE_MASK         MH_BIT(9U)
#define FLASH_CR_ERRIE_MASK          MH_BIT(10U)
#define FLASH_CR_EOPIE_MASK          MH_BIT(12U)
#define FLASH_CR_OBL_LAUNCH_MASK     MH_BIT(13U)

#define FLASH_OBR_OPTERR_MASK        MH_BIT(0U)
#define FLASH_OBR_RDPRT1_MASK        MH_BIT(1U)
#define FLASH_OBR_RDPRT2_MASK        MH_BIT(2U)
#define FLASH_OBR_USER_POS           (8U)
#define FLASH_OBR_USER_MASK          (0xFFUL << FLASH_OBR_USER_POS)

#define FLASH_OB_USER1_RESERVED_MASK (0xFCU)
#define FLASH_OB_WRP_BYTE_MASK       (0xFFUL)
#define FLASH_OB_WRP_BYTE_EMPTY      (0xFFU)
#define FLASH_OB_WRP1_SHIFT          (8U)
#define FLASH_HALFWORD_MASK          (0xFFFFUL)
#define FLASH_HALFWORD_SHIFT         (16U)

/* ========================================================================= */
/* RCC Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr;       /*!< 0x00: Clock control register */
    __IO uint32_t cfgr;     /*!< 0x04: Clock configuration register */
    __IO uint32_t cir;      /*!< 0x08: Clock interrupt register */
    __IO uint32_t apb2rstr; /*!< 0x0C: APB2 peripheral reset register */
    __IO uint32_t apb1rstr; /*!< 0x10: APB1 peripheral reset register */
    __IO uint32_t ahbenr;   /*!< 0x14: AHB peripheral clock enable register */
    __IO uint32_t apb2enr;  /*!< 0x18: APB2 peripheral clock enable register */
    __IO uint32_t apb1enr;  /*!< 0x1C: APB1 peripheral clock enable register */
    __IO uint32_t bdcr;     /*!< 0x20: RTC domain control register */
    __IO uint32_t csr;      /*!< 0x24: Control/status register */
    __IO uint32_t ahbrstr;  /*!< 0x28: AHB peripheral reset register */
    __IO uint32_t cfgr2;    /*!< 0x2C: Clock configuration register 2 */
    __IO uint32_t cfgr3;    /*!< 0x30: Clock configuration register 3 */
    __IO uint32_t cr2;      /*!< 0x34: Clock control register 2 */
} rcc_reg_t;

#define RCC                        ((rcc_reg_t *)RCC_BASE)

/* RCC_CR bits */
#define RCC_CR_HSION_MASK          MH_BIT(0U)
#define RCC_CR_HSIRDY_MASK         MH_BIT(1U)
#define RCC_CR_HSITRIM_POS         (3U)
#define RCC_CR_HSITRIM_MASK        (0x1FUL << RCC_CR_HSITRIM_POS)
#define RCC_CR_HSICAL_POS          (8U)
#define RCC_CR_HSICAL_MASK         (0xFFUL << RCC_CR_HSICAL_POS)
#define RCC_CR_HSEON_MASK          MH_BIT(16U)
#define RCC_CR_HSERDY_MASK         MH_BIT(17U)
#define RCC_CR_HSEBYP_MASK         MH_BIT(18U)
#define RCC_CR_CSSON_MASK          MH_BIT(19U)
#define RCC_CR_PLLON_MASK          MH_BIT(24U)
#define RCC_CR_PLLRDY_MASK         MH_BIT(25U)

/* RCC_CFGR bits */
#define RCC_CFGR_RESET_KEEP_MASK   (0x08FFB80CUL)
#define RCC_CFGR_SW_POS            (0U)
#define RCC_CFGR_SW_MASK           (0x3UL << RCC_CFGR_SW_POS)
#define RCC_CFGR_SWS_POS           (2U)
#define RCC_CFGR_SWS_MASK          (0x3UL << RCC_CFGR_SWS_POS)
#define RCC_CFGR_SWS_HSI           (0U)
#define RCC_CFGR_SWS_HSE           (1U)
#define RCC_CFGR_SWS_PLL           (2U)
#define RCC_CFGR_HPRE_POS          (4U)
#define RCC_CFGR_HPRE_MASK         (0xFUL << RCC_CFGR_HPRE_POS)
#define RCC_CFGR_PPRE_POS          (8U)
#define RCC_CFGR_PPRE_MASK         (0x7UL << RCC_CFGR_PPRE_POS)
#define RCC_CIR_READY_IE_POS       (8U)
#define RCC_CIR_CLEAR_POS          (16U)

#define RCC_CFGR_ADCPRE_MASK       MH_BIT(14U)
#define RCC_CFGR_PLLSRC_POS        (15U)
#define RCC_CFGR_PLLSRC_MASK       (0x3UL << RCC_CFGR_PLLSRC_POS)
#define RCC_CFGR_PLLSRC_HSI_DIV2   (0x0UL << RCC_CFGR_PLLSRC_POS)
#define RCC_CFGR_PLLSRC_HSI        (0x1UL << RCC_CFGR_PLLSRC_POS)
#define RCC_CFGR_PLLSRC_HSE        (0x2UL << RCC_CFGR_PLLSRC_POS)
#define RCC_CFGR_PLLXTPRE_MASK     MH_BIT(17U)
#define RCC_CFGR_PLLMUL_POS        (18U)
#define RCC_CFGR_PLLMUL_MASK       (0x1FUL << RCC_CFGR_PLLMUL_POS)
#define RCC_CFGR_PLLMUL_HIGH_BIT   (0x10UL)
#define RCC_CFGR_MCO_POS           (24U)
#define RCC_CFGR_MCO_MASK          (0x7UL << RCC_CFGR_MCO_POS)
#define RCC_CFGR_MCOPRE_POS        (28U)
#define RCC_CFGR_MCOPRE_MASK       (0x7UL << RCC_CFGR_MCOPRE_POS)
#define RCC_CFGR_PLLNODIV_MASK     MH_BIT(31U)

/* RCC_BDCR bits */
#define RCC_BDCR_LSEON_MASK        MH_BIT(0U)
#define RCC_BDCR_LSERDY_MASK       MH_BIT(1U)
#define RCC_BDCR_LSEBYP_MASK       MH_BIT(2U)
#define RCC_BDCR_LSEDRV_POS        (3U)
#define RCC_BDCR_LSEDRV_MASK       (0x3UL << RCC_BDCR_LSEDRV_POS)
#define RCC_BDCR_RTCSEL_POS        (8U)
#define RCC_BDCR_RTCSEL_MASK       (0x3UL << RCC_BDCR_RTCSEL_POS)
#define RCC_BDCR_RTCEN_MASK        MH_BIT(15U)
#define RCC_BDCR_BDRST_MASK        MH_BIT(16U)

/* RCC_CSR bits */
#define RCC_CSR_LSION_MASK         MH_BIT(0U)
#define RCC_CSR_LSIRDY_MASK        MH_BIT(1U)
#define RCC_CSR_V18PWRRSTF_MASK    MH_BIT(23U)
#define RCC_CSR_RMVF_MASK          MH_BIT(24U)
#define RCC_CSR_OBLRSTF_MASK       MH_BIT(25U)
#define RCC_CSR_PINRSTF_MASK       MH_BIT(26U)
#define RCC_CSR_PORRSTF_MASK       MH_BIT(27U)
#define RCC_CSR_SFTRSTF_MASK       MH_BIT(28U)
#define RCC_CSR_IWDGRSTF_MASK      MH_BIT(29U)
#define RCC_CSR_WWDGRSTF_MASK      MH_BIT(30U)
#define RCC_CSR_LPWRRSTF_MASK      MH_BIT(31U)

/* RCC_CFGR2 / CFGR3 / CR2 bits */
#define RCC_CFGR2_PREDIV_POS       (0U)
#define RCC_CFGR2_PREDIV_MASK      (0xFUL << RCC_CFGR2_PREDIV_POS)

#define RCC_CFGR3_USART1SW_POS     (0U)
#define RCC_CFGR3_USART1SW_MASK    (0x3UL << RCC_CFGR3_USART1SW_POS)
#define RCC_CFGR3_USART1SW_PCLK    (0U)
#define RCC_CFGR3_USART1SW_SYSCLK  (1U)
#define RCC_CFGR3_USART1SW_LSE     (2U)
#define RCC_CFGR3_USART1SW_HSI     (3U)
#define RCC_CFGR3_I2C1SW_MASK      MH_BIT(4U)
#define RCC_CFGR3_ADCSW_MASK       MH_BIT(8U)
#define RCC_CFGR3_RESET_KEEP_MASK \
    (~(RCC_CFGR3_USART1SW_MASK | RCC_CFGR3_I2C1SW_MASK | RCC_CFGR3_ADCSW_MASK))

#define RCC_CR2_HSI14ON_MASK       MH_BIT(0U)
#define RCC_CR2_HSI14RDY_MASK      MH_BIT(1U)
#define RCC_CR2_HSI14DIS_MASK      MH_BIT(2U)
#define RCC_CR2_HSI14TRIM_POS      (3U)
#define RCC_CR2_HSI14TRIM_MASK     (0x1FUL << RCC_CR2_HSI14TRIM_POS)

/* ========================================================================= */
/* PWR Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr;   /*!< 0x00: Power control register */
    __IO uint32_t csr;  /*!< 0x04: Power control/status register */
} pwr_reg_t;

#define PWR                        ((pwr_reg_t *)PWR_BASE)

#define PWR_CR_LPDS_MASK           MH_BIT(0U)
#define PWR_CR_PDDS_MASK           MH_BIT(1U)
#define PWR_CR_CWUF_MASK           MH_BIT(2U)
#define PWR_CR_CSBF_MASK           MH_BIT(3U)
#define PWR_CR_PVDE_MASK           MH_BIT(4U)
#define PWR_CR_PLS_POS             (5U)
#define PWR_CR_PLS_MASK            (0x7UL << PWR_CR_PLS_POS)
#define PWR_CR_DBP_MASK            MH_BIT(8U)

#define PWR_CSR_WUF_MASK           MH_BIT(0U)
#define PWR_CSR_SBF_MASK           MH_BIT(1U)
#define PWR_CSR_PVDO_MASK          MH_BIT(2U)
#define PWR_CSR_VREFINTRDYF_MASK   MH_BIT(3U)
#define PWR_CSR_EWUP1_MASK         MH_BIT(8U)
#define PWR_CSR_EWUP4_MASK         MH_BIT(11U)
#define PWR_CSR_EWUP6_MASK         MH_BIT(13U)
#define PWR_CSR_EWUP7_MASK         MH_BIT(14U)
#define PWR_CSR_EWUP8_MASK         MH_BIT(15U)

/* ========================================================================= */
/* SYSCFG Register Block                                                     */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cfgr1;     /*!< 0x00: SYSCFG configuration register 1 */
    uint32_t      reserved0; /*!< 0x04: Reserved */
    __IO uint32_t exticr[4]; /*!< 0x08-0x14: External interrupt configuration registers */
    __IO uint32_t cfgr2;     /*!< 0x18: SYSCFG configuration register 2 */
} syscfg_reg_t;

#define SYSCFG                     ((syscfg_reg_t *)SYSCFG_BASE)

#define SYSCFG_CFGR1_MEM_MODE_POS  (0U)
#define SYSCFG_CFGR1_MEM_MODE_MASK (0x3UL << SYSCFG_CFGR1_MEM_MODE_POS)
#define SYSCFG_EXTICR_REG_SHIFT    (2U)
#define SYSCFG_EXTICR_PIN_MASK     (0x3U)
#define SYSCFG_EXTICR_FIELD_WIDTH  (4U)
#define SYSCFG_EXTICR_FIELD_MASK   (0xFUL)

/* ========================================================================= */
/* EXTI Register Block                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t imr;   /*!< 0x00: Interrupt mask register */
    __IO uint32_t emr;   /*!< 0x04: Event mask register */
    __IO uint32_t rtsr;  /*!< 0x08: Rising trigger selection register */
    __IO uint32_t ftsr;  /*!< 0x0C: Falling trigger selection register */
    __IO uint32_t swier; /*!< 0x10: Software interrupt event register */
    __IO uint32_t pr;    /*!< 0x14: Pending register */
} exti_reg_t;

#define EXTI                       ((exti_reg_t *)EXTI_BASE)
#define EXTI_IMR_RESET_VAL         (0x0F940000UL)
#define EXTI_PR_CLEAR_ALL_MASK     (0x02FBFFFFUL)

/* ========================================================================= */
/* GPIO Register Block                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t moder;       /*!< 0x00: Port mode register */
    __IO uint32_t otyper;      /*!< 0x04: Port output type register */
    __IO uint32_t ospeedr;     /*!< 0x08: Port output speed register */
    __IO uint32_t pupdr;       /*!< 0x0C: Port pull-up/pull-down register */
    __I  uint32_t idr;         /*!< 0x10: Port input data register */
    __IO uint32_t odr;         /*!< 0x14: Port output data register */
    __O  uint32_t bsrr;        /*!< 0x18: Port bit set/reset register */
    __IO uint32_t lckr;        /*!< 0x1C: Port configuration lock register */
    __IO uint32_t afr[2];      /*!< 0x20-0x24: Alternate function registers */
    __O  uint32_t brr;         /*!< 0x28: Port bit reset register */
    uint32_t      reserved[49];/*!< 0x2C-0xEC: Reserved */
    __IO uint32_t ds;          /*!< 0xF0: Drive strength control register */
} gpio_reg_t;

#define GPIOA                      ((gpio_reg_t *)GPIOA_BASE)
#define GPIOB                      ((gpio_reg_t *)GPIOB_BASE)
#define GPIOC                      ((gpio_reg_t *)GPIOC_BASE)
#define GPIOD                      ((gpio_reg_t *)GPIOD_BASE)
#define GPIOF                      ((gpio_reg_t *)GPIOF_BASE)

#define GPIO_PIN_COUNT             (16U)
#define GPIO_PIN_ALL_MASK          (0x0000FFFFUL)
#define GPIO_FIELD_2BIT_WIDTH      (2U)
#define GPIO_FIELD_2BIT_MASK       (0x3UL)
#define GPIO_AF_FIELD_WIDTH        (4U)
#define GPIO_AF_FIELD_MASK         (0xFUL)
#define GPIO_LCKR_LCKK_MASK        MH_BIT(16U)

/* ========================================================================= */
/* DMA Register Blocks                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t ccr;   /*!< 0x00: Channel configuration register */
    __IO uint32_t cndtr; /*!< 0x04: Channel number of data register */
    __IO uint32_t cpar;  /*!< 0x08: Channel peripheral address register */
    __IO uint32_t cmar;  /*!< 0x0C: Channel memory address register */
} dma_ch_reg_t;

typedef struct {
    __IO uint32_t isr;          /*!< 0x00: Interrupt status register */
    __IO uint32_t ifcr;         /*!< 0x04: Interrupt flag clear register */
    uint32_t      reserved[40]; /*!< 0x08-0xA4: Channel registers and reserved */
    __IO uint32_t rmpcr;        /*!< 0xA8: Channel remap control register */
} dma_reg_t;

#define DMA1                       ((dma_reg_t *)DMA1_BASE)
#define DMA1_CH1                   ((dma_ch_reg_t *)DMA1_CH1_BASE)
#define DMA1_CH2                   ((dma_ch_reg_t *)DMA1_CH2_BASE)
#define DMA1_CH3                   ((dma_ch_reg_t *)DMA1_CH3_BASE)
#define DMA1_CH4                   ((dma_ch_reg_t *)DMA1_CH4_BASE)
#define DMA1_CH5                   ((dma_ch_reg_t *)DMA1_CH5_BASE)

#define DMA_CCR_EN_MASK            MH_BIT(0U)
#define DMA_CCR_TCIE_MASK          MH_BIT(1U)
#define DMA_CCR_HTIE_MASK          MH_BIT(2U)
#define DMA_CCR_TEIE_MASK          MH_BIT(3U)
#define DMA_CCR_DIR_MASK           MH_BIT(4U)
#define DMA_CCR_CIRC_MASK          MH_BIT(5U)
#define DMA_CCR_PINC_MASK          MH_BIT(6U)
#define DMA_CCR_MINC_MASK          MH_BIT(7U)
#define DMA_CCR_PSIZE_POS          (8U)
#define DMA_CCR_PSIZE_MASK         (0x3UL << DMA_CCR_PSIZE_POS)
#define DMA_CCR_MSIZE_POS          (10U)
#define DMA_CCR_MSIZE_MASK         (0x3UL << DMA_CCR_MSIZE_POS)
#define DMA_CCR_PL_POS             (12U)
#define DMA_CCR_PL_MASK            (0x3UL << DMA_CCR_PL_POS)
#define DMA_CCR_MEM2MEM_MASK       MH_BIT(14U)
#define DMA_CNDTR_NDT_MASK         (0x0000FFFFUL)
#define DMA_RMPCR_FIELD_WIDTH      (4U)
#define DMA_RMPCR_FIELD_MASK       (0xFUL)

/* ========================================================================= */
/* DBGMCU Register Block                                                     */
/* ========================================================================= */

typedef struct {
    __I  uint32_t idcode; /*!< 0x00: MCU device ID code */
    __IO uint32_t cr;     /*!< 0x04: Debug MCU configuration register */
    __IO uint32_t apb1fz; /*!< 0x08: Debug MCU APB1 freeze register */
    __IO uint32_t apb2fz; /*!< 0x0C: Debug MCU APB2 freeze register */
} dbgmcu_reg_t;

#define DBGMCU                     ((dbgmcu_reg_t *)DBGMCU_BASE)

#define DBGMCU_IDCODE_DEV_POS      (0U)
#define DBGMCU_IDCODE_DEV_MASK     (0x00000FFFUL)
#define DBGMCU_IDCODE_REV_POS      (16U)
#define DBGMCU_IDCODE_REV_MASK     (0xFFFF0000UL)

/* ========================================================================= */
/* CRC Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t dr;        /*!< 0x00: Data register */
    __IO uint8_t  idr;       /*!< 0x04: Independent data register */
    uint8_t       reserved0; /*!< 0x05: Reserved */
    uint16_t      reserved1; /*!< 0x06: Reserved */
    __IO uint32_t cr;        /*!< 0x08: Control register */
    uint32_t      reserved2; /*!< 0x0C: Reserved */
    __IO uint32_t init;      /*!< 0x10: Initial CRC value register */
    __IO uint32_t pol;       /*!< 0x14: CRC polynomial register */
} crc_reg_t;

#define CRC                        ((crc_reg_t *)CRC_BASE)

#define CRC_INIT_DEFAULT_VAL       (0xFFFFFFFFUL)
#define CRC_POL_DEFAULT_VAL        (0x04C11DB7UL)
#define CRC_CR_RESET_MASK          MH_BIT(0U)
#define CRC_CR_POLYSIZE_POS        (3U)
#define CRC_CR_POLYSIZE_MASK       (0x3UL << CRC_CR_POLYSIZE_POS)
#define CRC_CR_REV_IN_POS          (5U)
#define CRC_CR_REV_IN_MASK         (0x3UL << CRC_CR_REV_IN_POS)
#define CRC_CR_REV_OUT_MASK        MH_BIT(7U)

/* ========================================================================= */
/* IWDG Register Block                                                       */
/* ========================================================================= */

typedef struct {
    __O  uint32_t kr;   /*!< 0x00: Key register */
    __IO uint32_t pr;   /*!< 0x04: Prescaler register */
    __IO uint32_t rlr;  /*!< 0x08: Reload register */
    __I  uint32_t sr;   /*!< 0x0C: Status register */
    __IO uint32_t winr; /*!< 0x10: Window register */
} iwdg_reg_t;

#define IWDG                       ((iwdg_reg_t *)IWDG_BASE)

#define IWDG_RLR_RL_MASK           (0x0FFFU)
#define IWDG_WINR_WIN_MASK         (0x0FFFU)
#define IWDG_SR_PVU_MASK           MH_BIT(0U)
#define IWDG_SR_RVU_MASK           MH_BIT(1U)
#define IWDG_SR_WVU_MASK           MH_BIT(2U)

/* ========================================================================= */
/* WWDG Register Block                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr;  /*!< 0x00: Control register */
    __IO uint32_t cfr; /*!< 0x04: Configuration register */
    __IO uint32_t sr;  /*!< 0x08: Status register */
} wwdg_reg_t;

#define WWDG                       ((wwdg_reg_t *)WWDG_BASE)

#define WWDG_CR_T_MASK             (0x7FUL)
#define WWDG_CR_WDGA_MASK          MH_BIT(7U)
#define WWDG_CFR_W_MASK            (0x7FUL)
#define WWDG_CFR_WDGTB_POS         (7U)
#define WWDG_CFR_WDGTB_MASK        (0x3UL << WWDG_CFR_WDGTB_POS)
#define WWDG_CFR_EWI_MASK          MH_BIT(9U)
#define WWDG_SR_EWIF_MASK          MH_BIT(0U)

/* ========================================================================= */
/* USART Register Block                                                      */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr1;       /*!< 0x00: Control register 1 */
    __IO uint32_t cr2;       /*!< 0x04: Control register 2 */
    __IO uint32_t cr3;       /*!< 0x08: Control register 3 */
    __IO uint32_t brr;       /*!< 0x0C: Baud rate register */
    __IO uint32_t gtpr;      /*!< 0x10: Guard time and prescaler register */
    __IO uint32_t rtor;      /*!< 0x14: Receiver timeout register */
    __IO uint32_t rqr;       /*!< 0x18: Request register */
    __I  uint32_t isr;       /*!< 0x1C: Interrupt and status register */
    __O  uint32_t icr;       /*!< 0x20: Interrupt flag clear register */
    __I  uint32_t rdr;       /*!< 0x24: Receive data register */
    __IO uint32_t tdr;       /*!< 0x28: Transmit data register */
    __IO uint32_t cr4;       /*!< 0x2C: Control register 4 */
} usart_reg_t;

#define USART1                     ((usart_reg_t *)USART1_BASE)
#define USART2                     ((usart_reg_t *)USART2_BASE)

/* USART_CR1 bits */
#define USART_CR1_UE_MASK          MH_BIT(0U)
#define USART_CR1_UESM_MASK        MH_BIT(1U)
#define USART_CR1_RE_MASK          MH_BIT(2U)
#define USART_CR1_TE_MASK          MH_BIT(3U)
#define USART_CR1_IDLEIE_MASK      MH_BIT(4U)
#define USART_CR1_RXNEIE_MASK      MH_BIT(5U)
#define USART_CR1_TCIE_MASK        MH_BIT(6U)
#define USART_CR1_TXEIE_MASK       MH_BIT(7U)
#define USART_CR1_PEIE_MASK        MH_BIT(8U)
#define USART_CR1_PS_MASK          MH_BIT(9U)
#define USART_CR1_PCE_MASK         MH_BIT(10U)
#define USART_CR1_WAKE_MASK        MH_BIT(11U)
#define USART_CR1_M0_MASK          MH_BIT(12U)
#define USART_CR1_MME_MASK         MH_BIT(13U)
#define USART_CR1_CMIE_MASK        MH_BIT(14U)
#define USART_CR1_OVER8_MASK       MH_BIT(15U)
#define USART_CR1_DEDT_POS         (16U)
#define USART_CR1_DEDT_MASK        (0x1FUL << USART_CR1_DEDT_POS)
#define USART_CR1_DEAT_POS         (21U)
#define USART_CR1_DEAT_MASK        (0x1FUL << USART_CR1_DEAT_POS)
#define USART_CR1_RTOIE_MASK       MH_BIT(26U)
#define USART_CR1_EOBIE_MASK       MH_BIT(27U)
#define USART_CR1_M1_MASK          MH_BIT(28U)

/* USART_CR2 bits */
#define USART_CR2_ADDM7_MASK       MH_BIT(4U)
#define USART_CR2_LBDL_MASK        MH_BIT(5U)
#define USART_CR2_LBDIE_MASK       MH_BIT(6U)
#define USART_CR2_LBCL_MASK        MH_BIT(8U)
#define USART_CR2_CPHA_MASK        MH_BIT(9U)
#define USART_CR2_CPOL_MASK        MH_BIT(10U)
#define USART_CR2_CLKEN_MASK       MH_BIT(11U)
#define USART_CR2_STOP_POS         (12U)
#define USART_CR2_STOP_MASK        (0x3UL << USART_CR2_STOP_POS)
#define USART_CR2_LINEN_MASK       MH_BIT(14U)
#define USART_CR2_SWAP_MASK        MH_BIT(15U)
#define USART_CR2_RXINV_MASK       MH_BIT(16U)
#define USART_CR2_TXINV_MASK       MH_BIT(17U)
#define USART_CR2_DATAINV_MASK     MH_BIT(18U)
#define USART_CR2_MSBFIRST_MASK    MH_BIT(19U)
#define USART_CR2_ABREN_MASK       MH_BIT(20U)
#define USART_CR2_ABRMOD_POS       (21U)
#define USART_CR2_ABRMOD_MASK      (0x3UL << USART_CR2_ABRMOD_POS)
#define USART_CR2_RTOEN_MASK       MH_BIT(23U)
#define USART_CR2_ADD_POS          (24U)
#define USART_CR2_ADD_MASK         (0xFFUL << USART_CR2_ADD_POS)

/* USART_CR3 bits */
#define USART_CR3_EIE_MASK         MH_BIT(0U)
#define USART_CR3_IREN_MASK        MH_BIT(1U)
#define USART_CR3_IRLP_MASK        MH_BIT(2U)
#define USART_CR3_HDSEL_MASK       MH_BIT(3U)
#define USART_CR3_NACK_MASK        MH_BIT(4U)
#define USART_CR3_SCEN_MASK        MH_BIT(5U)
#define USART_CR3_DMAR_MASK        MH_BIT(6U)
#define USART_CR3_DMAT_MASK        MH_BIT(7U)
#define USART_CR3_RTSE_MASK        MH_BIT(8U)
#define USART_CR3_CTSE_MASK        MH_BIT(9U)
#define USART_CR3_CTSIE_MASK       MH_BIT(10U)
#define USART_CR3_ONEBIT_MASK      MH_BIT(11U)
#define USART_CR3_OVRDIS_MASK      MH_BIT(12U)
#define USART_CR3_DDRE_MASK        MH_BIT(13U)
#define USART_CR3_DEM_MASK         MH_BIT(14U)
#define USART_CR3_DEP_MASK         MH_BIT(15U)
#define USART_CR3_SCARCNT_POS      (17U)
#define USART_CR3_SCARCNT_MASK     (0x7UL << USART_CR3_SCARCNT_POS)
#define USART_RTOR_RTO_MASK        (0xFFFFFFUL)
#define USART_RTOR_BLEN_POS        (24U)
#define USART_RTOR_BLEN_MASK       (0xFFUL << USART_RTOR_BLEN_POS)
#define USART_GTPR_PSC_MASK        (0xFFUL)
#define USART_GTPR_GT_POS          (8U)
#define USART_GTPR_GT_MASK         (0xFFUL << USART_GTPR_GT_POS)
#define USART_RQR_ABRRQ_MASK       MH_BIT(0U)
#define USART_RQR_SBKRQ_MASK       MH_BIT(1U)
#define USART_RQR_MMRQ_MASK        MH_BIT(2U)
#define USART_RQR_RXFRQ_MASK       MH_BIT(3U)
#define USART_RQR_TXFRQ_MASK       MH_BIT(4U)
#define USART_RQR_REQUEST_MASK     (USART_RQR_ABRRQ_MASK | USART_RQR_SBKRQ_MASK | \
                                    USART_RQR_MMRQ_MASK | USART_RQR_RXFRQ_MASK | \
                                    USART_RQR_TXFRQ_MASK)
#define USART_CR3_WUS_POS          (20U)
#define USART_CR3_WUS_MASK         (0x3UL << USART_CR3_WUS_POS)
#define USART_CR3_WUFIE_MASK       MH_BIT(22U)
#define USART_ISR_WUF_MASK         MH_BIT(20U)

/* USART_BRR / RDR / TDR helpers */
#define USART_BRR_MANTISSA_MASK    (0xFFF0UL)
#define USART_BRR_FRAC_MASK        (0x000FUL)
#define USART_DATA_MASK            (0x01FFUL)

/* USART_ISR bits */
#define USART_ISR_PE_MASK          MH_BIT(0U)
#define USART_ISR_FE_MASK          MH_BIT(1U)
#define USART_ISR_NF_MASK          MH_BIT(2U)
#define USART_ISR_ORE_MASK         MH_BIT(3U)
#define USART_ISR_IDLE_MASK        MH_BIT(4U)
#define USART_ISR_RXNE_MASK        MH_BIT(5U)
#define USART_ISR_TC_MASK          MH_BIT(6U)
#define USART_ISR_TXE_MASK         MH_BIT(7U)
#define USART_ISR_LBDF_MASK        MH_BIT(8U)
#define USART_ISR_CTSIF_MASK       MH_BIT(9U)
#define USART_ISR_CTS_MASK         MH_BIT(10U)
#define USART_ISR_RTOF_MASK        MH_BIT(11U)
#define USART_ISR_EOBF_MASK        MH_BIT(12U)
#define USART_ISR_ABRE_MASK        MH_BIT(14U)
#define USART_ISR_ABRF_MASK        MH_BIT(15U)
#define USART_ISR_BUSY_MASK        MH_BIT(16U)
#define USART_ISR_CMF_MASK         MH_BIT(17U)
#define USART_ISR_SBKF_MASK        MH_BIT(18U)
#define USART_ISR_RWU_MASK         MH_BIT(19U)
#define USART_ISR_TEACK_MASK       MH_BIT(21U)
#define USART_ISR_REACK_MASK       MH_BIT(22U)

/* USART_ICR clear masks */
#define USART_ICR_LBDCF_MASK       MH_BIT(8U)
#define USART_ICR_EOBCF_MASK       MH_BIT(12U)
#define USART_ICR_CLEAR_MASK       (USART_ISR_PE_MASK | USART_ISR_FE_MASK | USART_ISR_NF_MASK | \
                                    USART_ISR_ORE_MASK | USART_ISR_IDLE_MASK | USART_ISR_TC_MASK | \
                                    USART_ICR_LBDCF_MASK | USART_ISR_CTSIF_MASK | \
                                    USART_ISR_RTOF_MASK | USART_ICR_EOBCF_MASK | \
                                    USART_ISR_CMF_MASK | USART_ISR_WUF_MASK)

/* ========================================================================= */
/* SPI / I2S Register Block                                                  */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr1;         /*!< 0x00: Control register 1 */
    __IO uint32_t cr2;         /*!< 0x04: Control register 2 */
    __IO uint32_t sr;          /*!< 0x08: Status register */
    __IO uint32_t dr;          /*!< 0x0C: Data register */
    __IO uint32_t crcpr;       /*!< 0x10: CRC polynomial register */
    __I  uint32_t rxcrcr;      /*!< 0x14: RX CRC register */
    __I  uint32_t txcrcr;      /*!< 0x18: TX CRC register */
    __IO uint32_t i2scfgr;     /*!< 0x1C: I2S configuration register */
    __IO uint32_t i2spr;       /*!< 0x20: I2S prescaler register */
    uint32_t      reserved[10];/*!< 0x24-0x48: Reserved */
    __IO uint32_t cr3;         /*!< 0x4C: Extended control register 3 */
    __IO uint32_t cr4;         /*!< 0x50: Extended control register 4 */
} spi_reg_t;

#define SPI1                       ((spi_reg_t *)SPI1_BASE)
#define SPI2                       ((spi_reg_t *)SPI2_BASE)

#define SPI_CR1_CPHA_MASK          MH_BIT(0U)
#define SPI_CR1_CPOL_MASK          MH_BIT(1U)
#define SPI_CR1_MSTR_MASK          MH_BIT(2U)
#define SPI_CR1_BR_POS             (3U)
#define SPI_CR1_BR_MASK            (0x7UL << SPI_CR1_BR_POS)
#define SPI_CR1_SPE_MASK           MH_BIT(6U)
#define SPI_CR1_LSBFIRST_MASK      MH_BIT(7U)
#define SPI_CR1_SSI_MASK           MH_BIT(8U)
#define SPI_CR1_SSM_MASK           MH_BIT(9U)
#define SPI_CR1_RXONLY_MASK        MH_BIT(10U)
#define SPI_CR1_CRCL_MASK          MH_BIT(11U)
#define SPI_CR1_CRCNEXT_MASK       MH_BIT(12U)
#define SPI_CR1_CRCEN_MASK         MH_BIT(13U)
#define SPI_CR1_BIDIOE_MASK        MH_BIT(14U)
#define SPI_CR1_BIDIMODE_MASK      MH_BIT(15U)

#define SPI_CR2_RXDMAEN_MASK       MH_BIT(0U)
#define SPI_CR2_TXDMAEN_MASK       MH_BIT(1U)
#define SPI_CR2_SSOE_MASK          MH_BIT(2U)
#define SPI_CR2_NSSP_MASK          MH_BIT(3U)
#define SPI_CR2_FRF_MASK           MH_BIT(4U)
#define SPI_CR2_ERRIE_MASK         MH_BIT(5U)
#define SPI_CR2_RXNEIE_MASK        MH_BIT(6U)
#define SPI_CR2_TXEIE_MASK         MH_BIT(7U)
#define SPI_CR2_DS_POS             (8U)
#define SPI_CR2_DS_MASK            (0xFUL << SPI_CR2_DS_POS)
#define SPI_CR2_FRXTH_MASK         MH_BIT(12U)
#define SPI_CR2_LDMA_RX_MASK       MH_BIT(13U)
#define SPI_CR2_LDMA_TX_MASK       MH_BIT(14U)

#define SPI_SR_RXNE_MASK           MH_BIT(0U)
#define SPI_SR_TXE_MASK            MH_BIT(1U)
#define SPI_SR_CHSIDE_MASK         MH_BIT(2U)
#define SPI_SR_UDR_MASK            MH_BIT(3U)
#define SPI_SR_CRCERR_MASK         MH_BIT(4U)
#define SPI_SR_MODF_MASK           MH_BIT(5U)
#define SPI_SR_OVR_MASK            MH_BIT(6U)
#define SPI_SR_BSY_MASK            MH_BIT(7U)
#define SPI_SR_FRE_MASK            MH_BIT(8U)
#define SPI_SR_FRLVL_POS           (9U)
#define SPI_SR_FRLVL_MASK          (0x3UL << SPI_SR_FRLVL_POS)
#define SPI_SR_FTLVL_POS           (11U)
#define SPI_SR_FTLVL_MASK          (0x3UL << SPI_SR_FTLVL_POS)

#define SPI_I2SCFGR_CHLEN_MASK     MH_BIT(0U)
#define SPI_I2SCFGR_DATLEN_POS     (1U)
#define SPI_I2SCFGR_DATLEN_MASK    (0x3UL << SPI_I2SCFGR_DATLEN_POS)
#define SPI_I2SCFGR_DATLEN_24B     (1UL << SPI_I2SCFGR_DATLEN_POS)
#define SPI_I2SCFGR_DATLEN_32B     (2UL << SPI_I2SCFGR_DATLEN_POS)
#define SPI_I2SCFGR_CKPOL_MASK     MH_BIT(3U)
#define SPI_I2SCFGR_I2SSTD_POS     (4U)
#define SPI_I2SCFGR_I2SSTD_MASK    (0x3UL << SPI_I2SCFGR_I2SSTD_POS)
#define SPI_I2SCFGR_I2SSTD_PCM     (3UL << SPI_I2SCFGR_I2SSTD_POS)
#define SPI_I2SCFGR_PCMSYNC_MASK   MH_BIT(7U)
#define SPI_I2SCFGR_I2SCFG_POS     (8U)
#define SPI_I2SCFGR_I2SCFG_MASK    (0x3UL << SPI_I2SCFGR_I2SCFG_POS)
#define SPI_I2SCFGR_I2SE_MASK      MH_BIT(10U)
#define SPI_I2SCFGR_I2SMOD_MASK    MH_BIT(11U)
#define SPI_I2SCFGR_CLEAR_MASK     (SPI_I2SCFGR_CHLEN_MASK | SPI_I2SCFGR_DATLEN_MASK | \
                                    SPI_I2SCFGR_CKPOL_MASK | SPI_I2SCFGR_I2SSTD_MASK | \
                                    SPI_I2SCFGR_PCMSYNC_MASK | SPI_I2SCFGR_I2SCFG_MASK | \
                                    SPI_I2SCFGR_I2SE_MASK | SPI_I2SCFGR_I2SMOD_MASK)

#define SPI_I2SPR_RESET_VAL        (0x0002UL)
#define SPI_I2SPR_I2SDIV_MASK      (0xFFUL)
#define SPI_I2SPR_ODD_MASK         MH_BIT(8U)
#define SPI_I2SPR_MCKOE_MASK       MH_BIT(9U)

/* ========================================================================= */
/* I2C Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr1;      /*!< 0x00: Control register 1 */
    __IO uint32_t cr2;      /*!< 0x04: Control register 2 */
    __IO uint32_t oar1;     /*!< 0x08: Own address 1 register */
    __IO uint32_t oar2;     /*!< 0x0C: Own address 2 register */
    __IO uint32_t timingr;  /*!< 0x10: Timing register */
    __IO uint32_t timeoutr; /*!< 0x14: Timeout register */
    __IO uint32_t isr;      /*!< 0x18: Interrupt and status register */
    __O  uint32_t icr;      /*!< 0x1C: Interrupt clear register */
    __I  uint32_t pecr;     /*!< 0x20: PEC register */
    __I  uint32_t rxdr;     /*!< 0x24: Receive data register */
    __IO uint32_t txdr;     /*!< 0x28: Transmit data register */
} i2c_reg_t;

#define I2C1                       ((i2c_reg_t *)I2C1_BASE)
#define I2C2                       ((i2c_reg_t *)I2C2_BASE)

#define I2C_CR1_PE_MASK            MH_BIT(0U)
#define I2C_CR1_TXIE_MASK          MH_BIT(1U)
#define I2C_CR1_RXIE_MASK          MH_BIT(2U)
#define I2C_CR1_ADDRIE_MASK        MH_BIT(3U)
#define I2C_CR1_NACKIE_MASK        MH_BIT(4U)
#define I2C_CR1_STOPIE_MASK        MH_BIT(5U)
#define I2C_CR1_TCIE_MASK          MH_BIT(6U)
#define I2C_CR1_ERRIE_MASK         MH_BIT(7U)
#define I2C_CR1_DNF_POS            (8U)
#define I2C_CR1_DNF_MASK           (0xFUL << I2C_CR1_DNF_POS)
#define I2C_CR1_ANFOFF_MASK        MH_BIT(12U)
#define I2C_CR1_TXDMAEN_MASK       MH_BIT(14U)
#define I2C_CR1_RXDMAEN_MASK       MH_BIT(15U)
#define I2C_CR1_SBC_MASK           MH_BIT(16U)
#define I2C_CR1_NOSTRETCH_MASK     MH_BIT(17U)
#define I2C_CR1_WUPEN_MASK         MH_BIT(18U)
#define I2C_CR1_GCEN_MASK          MH_BIT(19U)
#define I2C_CR1_SMBHEN_MASK        MH_BIT(20U)
#define I2C_CR1_SMBDEN_MASK        MH_BIT(21U)
#define I2C_CR1_ALERTEN_MASK       MH_BIT(22U)
#define I2C_CR1_PECEN_MASK         MH_BIT(23U)

#define I2C_CR2_SADD_POS           (0U)
#define I2C_CR2_SADD_MASK          (0x3FFUL)
#define I2C_CR2_RD_WRN_MASK        MH_BIT(10U)
#define I2C_CR2_ADD10_MASK         MH_BIT(11U)
#define I2C_CR2_HEAD10R_MASK       MH_BIT(12U)
#define I2C_CR2_START_MASK         MH_BIT(13U)
#define I2C_CR2_STOP_MASK          MH_BIT(14U)
#define I2C_CR2_NACK_MASK          MH_BIT(15U)
#define I2C_CR2_NBYTES_POS         (16U)
#define I2C_CR2_NBYTES_MASK        (0xFFUL << I2C_CR2_NBYTES_POS)
#define I2C_CR2_RELOAD_MASK        MH_BIT(24U)
#define I2C_CR2_AUTOEND_MASK       MH_BIT(25U)
#define I2C_CR2_PECBYTE_MASK       MH_BIT(26U)

#define I2C_OAR1_OA1_MASK          (0x3FFUL)
#define I2C_OAR1_OA1MODE_MASK      MH_BIT(10U)
#define I2C_OAR1_OA1EN_MASK        MH_BIT(15U)

#define I2C_TIMEOUTR_TIMEOUTA_POS  (0U)
#define I2C_TIMEOUTR_TIMEOUTA_MASK (0xFFFUL << I2C_TIMEOUTR_TIMEOUTA_POS)
#define I2C_TIMEOUTR_TIDLE_MASK    MH_BIT(12U)
#define I2C_TIMEOUTR_TIMOUTEN_MASK MH_BIT(15U)
#define I2C_TIMEOUTR_TIMEOUTB_POS  (16U)
#define I2C_TIMEOUTR_TIMEOUTB_MASK (0xFFFUL << I2C_TIMEOUTR_TIMEOUTB_POS)
#define I2C_TIMEOUTR_TEXTEN_MASK   MH_BIT(31U)
#define I2C_PECR_PEC_MASK          (0xFFUL)

#define I2C_ISR_TXE_MASK           MH_BIT(0U)
#define I2C_ISR_TXIS_MASK          MH_BIT(1U)
#define I2C_ISR_RXNE_MASK          MH_BIT(2U)
#define I2C_ISR_ADDR_MASK          MH_BIT(3U)
#define I2C_ISR_NACKF_MASK         MH_BIT(4U)
#define I2C_ISR_STOPF_MASK         MH_BIT(5U)
#define I2C_ISR_TC_MASK            MH_BIT(6U)
#define I2C_ISR_TCR_MASK           MH_BIT(7U)
#define I2C_ISR_BERR_MASK          MH_BIT(8U)
#define I2C_ISR_ARLO_MASK          MH_BIT(9U)
#define I2C_ISR_OVR_MASK           MH_BIT(10U)
#define I2C_ISR_PECERR_MASK        MH_BIT(11U)
#define I2C_ISR_TIMEOUT_MASK       MH_BIT(12U)
#define I2C_ISR_ALERT_MASK         MH_BIT(13U)
#define I2C_ISR_BUSY_MASK          MH_BIT(15U)
#define I2C_ISR_DIR_MASK           MH_BIT(16U)
#define I2C_ISR_ADDCODE_POS        (17U)
#define I2C_ISR_ADDCODE_MASK       (0x7FUL << I2C_ISR_ADDCODE_POS)
#define I2C_OAR2_OA2_POS           (1U)
#define I2C_OAR2_OA2_MASK          (0x7FUL << I2C_OAR2_OA2_POS)
#define I2C_OAR2_OA2MSK_POS        (8U)
#define I2C_OAR2_OA2MSK_MASK       (0x7UL << I2C_OAR2_OA2MSK_POS)
#define I2C_OAR2_OA2EN_MASK        MH_BIT(15U)
#define I2C_RXDR_DATA_MASK         (0xFFUL)

/* ========================================================================= */
/* TIM Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t cr1;   /*!< 0x00: Control register 1 */
    __IO uint32_t cr2;   /*!< 0x04: Control register 2 */
    __IO uint32_t smcr;  /*!< 0x08: Slave mode control register */
    __IO uint32_t dier;  /*!< 0x0C: DMA/interrupt enable register */
    __IO uint32_t sr;    /*!< 0x10: Status register */
    __O  uint32_t egr;   /*!< 0x14: Event generation register */
    __IO uint32_t ccmr1; /*!< 0x18: Capture/compare mode register 1 */
    __IO uint32_t ccmr2; /*!< 0x1C: Capture/compare mode register 2 */
    __IO uint32_t ccer;  /*!< 0x20: Capture/compare enable register */
    __IO uint32_t cnt;   /*!< 0x24: Counter register */
    __IO uint32_t psc;   /*!< 0x28: Prescaler register */
    __IO uint32_t arr;   /*!< 0x2C: Auto-reload register */
    __IO uint32_t rcr;   /*!< 0x30: Repetition counter register */
    __IO uint32_t ccr1;  /*!< 0x34: Capture/compare register 1 */
    __IO uint32_t ccr2;  /*!< 0x38: Capture/compare register 2 */
    __IO uint32_t ccr3;  /*!< 0x3C: Capture/compare register 3 */
    __IO uint32_t ccr4;  /*!< 0x40: Capture/compare register 4 */
    __IO uint32_t bdtr;  /*!< 0x44: Break and dead-time register */
    __IO uint32_t dcr;   /*!< 0x48: DMA control register */
    __IO uint32_t dmar;  /*!< 0x4C: DMA address for full transfer */
    __IO uint32_t or;    /*!< 0x50: Option register */
} tim_reg_t;

#define TIM1                       ((tim_reg_t *)TIM1_BASE)
#define TIM3                       ((tim_reg_t *)TIM3_BASE)
#define TIM14                      ((tim_reg_t *)TIM14_BASE)
#define TIM16                      ((tim_reg_t *)TIM16_BASE)
#define TIM17                      ((tim_reg_t *)TIM17_BASE)

#define TIM_CR1_CEN_MASK           MH_BIT(0U)
#define TIM_CR1_UDIS_MASK          MH_BIT(1U)
#define TIM_CR1_URS_MASK           MH_BIT(2U)
#define TIM_CR1_OPM_MASK           MH_BIT(3U)
#define TIM_CR1_DIR_MASK           MH_BIT(4U)
#define TIM_CR1_CMS_POS            (5U)
#define TIM_CR1_CMS_MASK           (0x3UL << TIM_CR1_CMS_POS)
#define TIM_CR1_ARPE_MASK          MH_BIT(7U)
#define TIM_CR1_CKD_POS            (8U)
#define TIM_CR1_CKD_MASK           (0x3UL << TIM_CR1_CKD_POS)

#define TIM_CR2_CCPC_MASK          MH_BIT(0U)
#define TIM_CR2_CCUS_MASK          MH_BIT(2U)
#define TIM_CR2_CCDS_MASK          MH_BIT(3U)
#define TIM_CR2_OIS1_POS           (8U)
#define TIM_CR2_OIS_STRIDE         (2U)

#define TIM_EGR_UG_MASK            MH_BIT(0U)
#define TIM_CR2_TI1S_MASK          MH_BIT(7U)
#define TIM_SMCR_SMS_MASK          (0x7UL)
#define TIM_SMCR_OCCS_MASK         MH_BIT(3U)
#define TIM_SMCR_TS_POS            (4U)
#define TIM_SMCR_TS_MASK           (0x7UL << TIM_SMCR_TS_POS)
#define TIM_SMCR_MSM_MASK          MH_BIT(7U)
#define TIM_SMCR_ETF_POS           (8U)
#define TIM_SMCR_ETF_MASK          (0xFUL << TIM_SMCR_ETF_POS)
#define TIM_SMCR_ETPS_POS          (12U)
#define TIM_SMCR_ETPS_MASK         (0x3UL << TIM_SMCR_ETPS_POS)
#define TIM_SMCR_ECE_MASK          MH_BIT(14U)
#define TIM_SMCR_ETP_MASK          MH_BIT(15U)
#define TIM_CR2_MMS_POS            (4U)
#define TIM_CR2_MMS_MASK           (0x7UL << TIM_CR2_MMS_POS)
#define TIM14_OR_TI1_RMP_MASK      (0x3UL)

#define TIM_CCMR_CH_STRIDE         (8U)
#define TIM_CCMR_CCS_MASK          (0x03UL)
#define TIM_CCMR_OCFE_MASK         MH_BIT(2U)
#define TIM_CCMR_OCPE_POS          (3U)
#define TIM_CCMR_OCM_POS           (4U)
#define TIM_CCMR_OCM_MASK          (0x07UL << TIM_CCMR_OCM_POS)
#define TIM_CCMR_OCCE_MASK         MH_BIT(7U)
#define TIM_CCMR_OC_CLEAR_MASK     (TIM_CCMR_CCS_MASK | TIM_CCMR_OCM_MASK)
#define TIM_CCMR_ICPSC_POS         (2U)
#define TIM_CCMR_ICPSC_MASK        (0x03UL << TIM_CCMR_ICPSC_POS)
#define TIM_CCMR_ICF_POS           (4U)
#define TIM_CCMR_ICF_MASK          (0x0FUL << TIM_CCMR_ICF_POS)
#define TIM_CCMR_IC_CLEAR_MASK     (0xFFUL)

#define TIM_DCR_DBA_POS            (0U)
#define TIM_DCR_DBA_MASK           (0x1FUL << TIM_DCR_DBA_POS)
#define TIM_DCR_DBL_POS            (8U)
#define TIM_DCR_DBL_MASK           (0x1FUL << TIM_DCR_DBL_POS)

#define TIM_CCER_CH_STRIDE         (4U)
#define TIM_CCER_CH_MASK           (0x0FUL)
#define TIM_CCER_CCE_MASK          MH_BIT(0U)
#define TIM_CCER_CCP_MASK          MH_BIT(1U)
#define TIM_CCER_CCNE_MASK         MH_BIT(2U)
#define TIM_CCER_CCNP_MASK         MH_BIT(3U)
#define TIM_CCER_IC_POL_MASK       (TIM_CCER_CCP_MASK | TIM_CCER_CCNP_MASK)

#define TIM_BDTR_DTG_POS           (0U)
#define TIM_BDTR_DTG_MASK          (0xFFUL)
#define TIM_BDTR_LOCK_POS          (8U)
#define TIM_BDTR_LOCK_MASK         (0x3UL << TIM_BDTR_LOCK_POS)
#define TIM_BDTR_OSSI_MASK         MH_BIT(10U)
#define TIM_BDTR_OSSR_MASK         MH_BIT(11U)
#define TIM_BDTR_BKE_MASK          MH_BIT(12U)
#define TIM_BDTR_BKP_MASK          MH_BIT(13U)
#define TIM_BDTR_AOE_MASK          MH_BIT(14U)
#define TIM_BDTR_MOE_MASK          MH_BIT(15U)

/* ========================================================================= */
/* ADC Register Blocks                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t isr;         /*!< 0x00: Interrupt and status register */
    __IO uint32_t ier;         /*!< 0x04: Interrupt enable register */
    __IO uint32_t cr;          /*!< 0x08: Control register */
    __IO uint32_t cfgr1;       /*!< 0x0C: Configuration register 1 */
    __IO uint32_t cfgr2;       /*!< 0x10: Configuration register 2 */
    __IO uint32_t smpr;        /*!< 0x14: Sampling time register */
    uint32_t      reserved0[2];/*!< 0x18-0x1C: Reserved */
    __IO uint32_t tr;          /*!< 0x20: Watchdog threshold register */
    uint32_t      reserved1;   /*!< 0x24: Reserved */
    __IO uint32_t chselr;      /*!< 0x28: Channel selection register */
    uint32_t      reserved2[5];/*!< 0x2C-0x3C: Reserved */
    __I  uint32_t dr;          /*!< 0x40: Data register */
} adc_reg_t;

typedef struct {
    __IO uint32_t ccr; /*!< 0x00: ADC common configuration register */
} adc_common_reg_t;

#define ADC1                       ((adc_reg_t *)ADC1_BASE)
#define ADC_COMMON                 ((adc_common_reg_t *)ADC_COMMON_BASE)

#define ADC_ISR_ADRDY_MASK         MH_BIT(0U)
#define ADC_ISR_EOSMP_MASK         MH_BIT(1U)
#define ADC_ISR_EOC_MASK           MH_BIT(2U)
#define ADC_ISR_EOSEQ_MASK         MH_BIT(3U)
#define ADC_ISR_OVR_MASK           MH_BIT(4U)
#define ADC_ISR_AWD_MASK           MH_BIT(7U)

#define ADC_CR_ADEN_MASK           MH_BIT(0U)
#define ADC_CR_ADDIS_MASK          MH_BIT(1U)
#define ADC_CR_ADSTART_MASK        MH_BIT(2U)
#define ADC_CR_ADSTP_MASK          MH_BIT(4U)
#define ADC_CR_ADCAL_MASK          MH_BIT(31U)

#define ADC_TR_LT_POS              (0U)
#define ADC_TR_LT_MASK             (0xFFFUL << ADC_TR_LT_POS)
#define ADC_TR_HT_POS              (16U)
#define ADC_TR_HT_MASK             (0xFFFUL << ADC_TR_HT_POS)

#define ADC_CFGR1_DMAEN_MASK       MH_BIT(0U)
#define ADC_CFGR1_DMACFG_MASK      MH_BIT(1U)
#define ADC_CFGR1_SCANDIR_MASK     MH_BIT(2U)
#define ADC_CFGR1_RES_POS          (3U)
#define ADC_CFGR1_RES_MASK         (0x3UL << ADC_CFGR1_RES_POS)
#define ADC_CFGR1_ALIGN_MASK       MH_BIT(5U)
#define ADC_CFGR1_EXTSEL_POS       (6U)
#define ADC_CFGR1_EXTSEL_MASK      (0x7UL << ADC_CFGR1_EXTSEL_POS)
#define ADC_CFGR1_EXTEN_POS        (10U)
#define ADC_CFGR1_EXTEN_MASK       (0x3UL << ADC_CFGR1_EXTEN_POS)
#define ADC_CFGR1_OVRMOD_MASK      MH_BIT(12U)
#define ADC_CFGR1_CONT_MASK        MH_BIT(13U)
#define ADC_CFGR1_WAIT_MASK        MH_BIT(14U)
#define ADC_CFGR1_AUTOFF_MASK      MH_BIT(15U)
#define ADC_CFGR1_DISCEN_MASK      MH_BIT(16U)
#define ADC_CFGR1_AWDSGL_MASK      MH_BIT(22U)
#define ADC_CFGR1_AWDEN_MASK       MH_BIT(23U)
#define ADC_CFGR1_AWDCH_POS        (26U)
#define ADC_CFGR1_AWDCH_MASK       (0x1FUL << ADC_CFGR1_AWDCH_POS)

#define ADC_CFGR2_CKMODE_POS       (30U)
#define ADC_CFGR2_CKMODE_MASK      (0x3UL << ADC_CFGR2_CKMODE_POS)
#define ADC_SMPR_SMP_MASK          (0x7UL)
#define ADC_DR_DATA_MASK           (0x0000FFFFUL)

#define ADC_CCR_VREFEN_MASK        MH_BIT(22U)
#define ADC_CCR_TSEN_MASK          MH_BIT(23U)
#define ADC_CCR_VBATEN_MASK        MH_BIT(24U)

/* ========================================================================= */
/* COMP Register Block                                                       */
/* ========================================================================= */

typedef struct {
    __IO uint32_t csr;  /*!< 0x00: Comparator control and status register */
    __IO uint32_t ctrl; /*!< 0x04: Comparator extended control register */
} comp_reg_t;

#define COMP                       ((comp_reg_t *)COMP_BASE)

#define COMP_CSR_COMP2_SHIFT       (16U)
#define COMP_CSR_MODE_POS          (2U)
#define COMP_CSR_MODE_MASK         (0x3UL << COMP_CSR_MODE_POS)
#define COMP_CSR_INP_POS           (4U)
#define COMP_CSR_INP_MASK          (0x3UL << COMP_CSR_INP_POS)
#define COMP_CSR_OUTSEL_POS        (8U)
#define COMP_CSR_OUTSEL_MASK       (0x7UL << COMP_CSR_OUTSEL_POS)
#define COMP_CSR_POL_POS           (11U)
#define COMP_CSR_POL_MASK          (0x1UL << COMP_CSR_POL_POS)
#define COMP_CSR_HYST_POS          (12U)
#define COMP_CSR_HYST_MASK         (0x3UL << COMP_CSR_HYST_POS)
#define COMP_CSR_CFG_MASK          (COMP_CSR_MODE_MASK | COMP_CSR_INP_MASK | \
                                    COMP_CSR_OUTSEL_MASK | COMP_CSR_POL_MASK | \
                                    COMP_CSR_HYST_MASK)
#define COMP_CSR_COMP1EN_MASK      MH_BIT(0U)
#define COMP_CSR_COMP1SW1_MASK     MH_BIT(1U)
#define COMP_CSR_COMP1OUT_MASK     MH_BIT(14U)
#define COMP_CSR_COMP1LOCK_MASK    MH_BIT(15U)
#define COMP_CSR_COMP2EN_MASK      MH_BIT(16U)
#define COMP_CSR_WNDWEN_MASK       MH_BIT(23U)
#define COMP_CSR_COMP2OUT_MASK     MH_BIT(30U)
#define COMP_CSR_COMP2LOCK_MASK    MH_BIT(31U)

#define COMP_CTRL_FLTC1_POS        (6U)
#define COMP_CTRL_FLTC1_MASK       (0x7UL << COMP_CTRL_FLTC1_POS)
#define COMP_CTRL_FLTC2_POS        (9U)
#define COMP_CTRL_FLTC2_MASK       (0x7UL << COMP_CTRL_FLTC2_POS)
#define COMP_CTRL_FLTM1_POS        (12U)
#define COMP_CTRL_FLTM1_MASK       (0x3UL << COMP_CTRL_FLTM1_POS)
#define COMP_CTRL_FLTM2_POS        (14U)
#define COMP_CTRL_FLTM2_MASK       (0x3UL << COMP_CTRL_FLTM2_POS)
#define COMP_CTRL_COMP1_INM_POS    (24U)
#define COMP_CTRL_COMP2_INM_POS    (28U)
#define COMP_CTRL_INM_FIELD_MASK   (0xFUL)

/* ========================================================================= */
/* RTC Register Block                                                        */
/* ========================================================================= */

typedef struct {
    __IO uint32_t tr;        /*!< 0x00: Time register */
    __IO uint32_t dr;        /*!< 0x04: Date register */
    __IO uint32_t cr;        /*!< 0x08: Control register */
    __IO uint32_t isr;       /*!< 0x0C: Initialization and status register */
    __IO uint32_t prer;      /*!< 0x10: Prescaler register */
    __IO uint32_t wutr;      /*!< 0x14: Wakeup timer register */
    uint32_t      reserved0; /*!< 0x18: Reserved */
    __IO uint32_t alrmar;    /*!< 0x1C: Alarm A register */
    uint32_t      reserved1; /*!< 0x20: Reserved */
    __O  uint32_t wpr;       /*!< 0x24: Write protection register */
    __I  uint32_t ssr;       /*!< 0x28: Sub second register */
    __O  uint32_t shiftr;    /*!< 0x2C: Shift control register */
    __I  uint32_t tstr;      /*!< 0x30: Timestamp time register */
    __I  uint32_t tsdr;      /*!< 0x34: Timestamp date register */
    __I  uint32_t tsssr;     /*!< 0x38: Timestamp sub second register */
    __IO uint32_t calr;      /*!< 0x3C: Calibration register */
    __IO uint32_t tafcr;     /*!< 0x40: Tamper and alternate function register */
    __IO uint32_t alrmassr;  /*!< 0x44: Alarm A sub second register */
    uint32_t      reserved2[2]; /*!< 0x48-0x4C: Reserved */
    __IO uint32_t bkpr[5];   /*!< 0x50-0x60: Backup registers 0..4 */
} rtc_reg_t;

#define RTC                        ((rtc_reg_t *)RTC_BASE)

#define RTC_TR_RESERVED_MASK       (0x007F7F7FUL)
#define RTC_TR_SU_POS              (0U)
#define RTC_TR_SEC_MASK            (0x7FUL)
#define RTC_TR_MIN_POS             (8U)
#define RTC_TR_MIN_MASK            (0x7FUL << RTC_TR_MIN_POS)
#define RTC_TR_HOUR_POS            (16U)
#define RTC_TR_HOUR_MASK           (0x3FUL << RTC_TR_HOUR_POS)
#define RTC_TR_PM_MASK             MH_BIT(22U)

#define RTC_DR_RESERVED_MASK       (0x00FFFF3FUL)
#define RTC_DR_DAY_POS             (0U)
#define RTC_DR_DAY_MASK            (0x3FUL)
#define RTC_DR_MONTH_POS           (8U)
#define RTC_DR_MONTH_MASK          (0x1FUL << RTC_DR_MONTH_POS)
#define RTC_DR_WDU_POS             (13U)
#define RTC_DR_WDU_MASK            (0x7UL << RTC_DR_WDU_POS)
#define RTC_DR_YEAR_POS            (16U)
#define RTC_DR_YEAR_MASK           (0xFFUL << RTC_DR_YEAR_POS)

#define RTC_CR_WUCKSEL_POS         (0U)
#define RTC_CR_WUCKSEL_MASK        (0x7UL << RTC_CR_WUCKSEL_POS)
#define RTC_ALRMAR_DATE_POS         (24U)
#define RTC_ALRMAR_DATE_MASK        (0x3FUL << RTC_ALRMAR_DATE_POS)
#define RTC_ALRMAR_WDSEL_MASK       MH_BIT(30U)
#define RTC_ALRMASSR_SS_MASK        (0x7FFFUL)
#define RTC_ALRMASSR_MASKSS_POS     (24U)
#define RTC_ALRMASSR_MASKSS_MASK    (0xFUL << RTC_ALRMASSR_MASKSS_POS)
#define RTC_WUTR_RELOAD_MASK        (0xFFFFUL)
#define RTC_DR_RESET_VAL            (0x00002101UL)
#define RTC_ISR_RECALPF_MASK        MH_BIT(16U)

#define RTC_CR_TSEDGE_MASK         MH_BIT(3U)
#define RTC_CR_REFCKON_MASK        MH_BIT(4U)
#define RTC_CR_BYPSHAD_MASK        MH_BIT(5U)
#define RTC_CR_FMT_MASK            MH_BIT(6U)
#define RTC_CR_ALRAE_MASK          MH_BIT(8U)
#define RTC_CR_WUTE_MASK           MH_BIT(10U)
#define RTC_CR_TSE_MASK            MH_BIT(11U)
#define RTC_CR_ALRAIE_MASK         MH_BIT(12U)
#define RTC_CR_WUTIE_MASK          MH_BIT(14U)
#define RTC_CR_TSIE_MASK           MH_BIT(15U)
#define RTC_CR_ADD1H_MASK          MH_BIT(16U)
#define RTC_CR_SUB1H_MASK          MH_BIT(17U)
#define RTC_CR_BKP_MASK            MH_BIT(18U)
#define RTC_CR_COSEL_MASK          MH_BIT(19U)
#define RTC_CR_POL_MASK            MH_BIT(20U)
#define RTC_CR_OSEL_POS            (21U)
#define RTC_CR_OSEL_MASK           (0x3UL << RTC_CR_OSEL_POS)
#define RTC_CR_COE_MASK            MH_BIT(23U)
#define RTC_CALR_CALM_MASK         (0x1FFUL)
#define RTC_CALR_CALW16_MASK       MH_BIT(13U)
#define RTC_CALR_CALW8_MASK        MH_BIT(14U)
#define RTC_CALR_CALP_MASK         MH_BIT(15U)
#define RTC_SHIFTR_SUBFS_MASK      (0x7FFFUL)
#define RTC_SHIFTR_ADD1S_MASK      MH_BIT(31U)
#define RTC_SSR_SS_MASK            (0xFFFFUL)

#define RTC_TAFCR_TAMP1E_MASK      MH_BIT(0U)
#define RTC_TAFCR_TAMP1TRG_MASK    MH_BIT(1U)
#define RTC_TAFCR_TAMPIE_MASK      MH_BIT(2U)
#define RTC_TAFCR_TAMP2E_MASK      MH_BIT(3U)
#define RTC_TAFCR_TAMP2TRG_MASK    MH_BIT(4U)
#define RTC_TAFCR_TAMP3E_MASK      MH_BIT(5U)
#define RTC_TAFCR_TAMP3TRG_MASK    MH_BIT(6U)
#define RTC_TAFCR_TAMP_TRIG_SHIFT  (1U)
#define RTC_TAFCR_TAMPTS_MASK      MH_BIT(7U)
#define RTC_TAFCR_TAMPFREQ_POS     (8U)
#define RTC_TAFCR_TAMPFREQ_MASK    (0x7UL << RTC_TAFCR_TAMPFREQ_POS)
#define RTC_TAFCR_TAMPFLT_POS      (11U)
#define RTC_TAFCR_TAMPFLT_MASK     (0x3UL << RTC_TAFCR_TAMPFLT_POS)
#define RTC_TAFCR_TAMPPRCH_POS     (13U)
#define RTC_TAFCR_TAMPPRCH_MASK    (0x3UL << RTC_TAFCR_TAMPPRCH_POS)
#define RTC_TAFCR_TAMPPUDIS_MASK   MH_BIT(15U)
#define RTC_TAFCR_ALARMOUTTYPE_MASK MH_BIT(18U)

#define RTC_IT_ISR_SHIFT           (4U)
#define RTC_ISR_ALRAWF_MASK        MH_BIT(0U)
#define RTC_ISR_WUTWF_MASK         MH_BIT(2U)
#define RTC_ISR_SHPF_MASK          MH_BIT(3U)
#define RTC_ISR_INITS_MASK         MH_BIT(4U)
#define RTC_ISR_RSF_MASK           MH_BIT(5U)
#define RTC_ISR_INITF_MASK         MH_BIT(6U)
#define RTC_ISR_INIT_MASK          MH_BIT(7U)
#define RTC_ISR_ALRAF_MASK         MH_BIT(8U)
#define RTC_ISR_WUTF_MASK          MH_BIT(10U)
#define RTC_ISR_TSF_MASK           MH_BIT(11U)
#define RTC_ISR_TSOVF_MASK         MH_BIT(12U)
#define RTC_ISR_TAMP1F_MASK        MH_BIT(13U)
#define RTC_ISR_TAMP2F_MASK        MH_BIT(14U)
#define RTC_ISR_INIT_ENTER_VAL     (0xFFFFFFFFUL)
#define RTC_ISR_RSF_CLEAR_MASK     (0xFFFFFF5FUL)
#define RTC_ISR_FLAG_CLEAR_MASK    (0x0001FFFFUL)

#define RTC_PRER_PREDIV_S_POS      (0U)
#define RTC_PRER_PREDIV_S_MASK     (0x7FFFUL)
#define RTC_PRER_PREDIV_A_POS      (16U)
#define RTC_PRER_PREDIV_A_MASK     (0x7FUL << RTC_PRER_PREDIV_A_POS)

#define RTC_WPR_KEY1               (0xCAUL)
#define RTC_WPR_KEY2               (0x53UL)
#define RTC_WPR_LOCK_KEY           (0xFFUL)
#define RTC_BKP_COUNT              (5U)

#ifdef __cplusplus
}
#endif

#endif /* MH2030B_REG_H */
