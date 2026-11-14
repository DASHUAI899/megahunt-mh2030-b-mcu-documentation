/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __mh2030b_CONF_H
#define __mh2030b_CONF_H

/* Includes ------------------------------------------------------------------*/
/* Uncomment/Comment the line below to enable/disable peripheral header file inclusion */
#include "mh2030b_adc.h"
#include "mh2030b_crc.h"
#include "mh2030b_comp.h"
#include "mh2030b_dbgmcu.h"
#include "mh2030b_dma.h"
#include "mh2030b_exti.h"
#include "mh2030b_flash.h"
#include "mh2030b_gpio.h"
#include "mh2030b_syscfg.h"
#include "mh2030b_i2c.h"
#include "mh2030b_iwdg.h"
#include "mh2030b_pwr.h"
#include "mh2030b_rcc.h"
#include "mh2030b_rtc.h"
#include "mh2030b_spi.h"
#include "mh2030b_tim.h"
#include "mh2030b_usart.h"
#include "mh2030b_wwdg.h"
#include "mh2030b_misc.h"  

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Uncomment the line below to expanse the "assert_param" macro in the 
   Standard Peripheral Library drivers code */
/* #define USE_FULL_ASSERT    1 */

/* Exported macro ------------------------------------------------------------*/
#ifdef  USE_FULL_ASSERT

/**
  * @brief  The assert_param macro is used for function's parameters check.
  * @param  expr: If expr is false, it calls assert_failed function which reports 
  *         the name of the source file and the source line number of the call 
  *         that failed. If expr is true, it returns no value.
  * @retval None
  */
  #define assert_param(expr) ((expr) ? (void)0 : assert_failed((uint8_t *)__FILE__, __LINE__))
/* Exported functions ------------------------------------------------------- */
  void assert_failed(uint8_t* file, uint32_t line);
#else
  #define assert_param(expr) ((void)0)
#endif /* USE_FULL_ASSERT */

#endif /* __mh210x_CONF_H */

/******************* (C) COPYRIGHT  MHSEMICONDUCTOR *****END OF FILE****/
