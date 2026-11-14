/** @addtogroup CMSIS
  * @{
  */

/** @addtogroup MH2030B_system
  * @{
  */  
  
/**
  * @brief Define to prevent recursive inclusion
  */
#ifndef __SYSTEM_MH2030B_H
#define __SYSTEM_MH2030B_H

#ifdef __cplusplus
 extern "C" {
#endif 

/** @addtogroup MH2030B_System_Includes
  * @{
  */

/**
  * @}
  */


/** @addtogroup MH2030B_System_Exported_types
  * @{
  */

extern uint32_t SystemCoreClock;          /*!< System Clock Frequency (Core Clock) */

/**
  * @}
  */

/** @addtogroup MH2030B_System_Exported_Constants
  * @{
  */

/**
  * @}
  */

/** @addtogroup MH2030B_System_Exported_Macros
  * @{
  */

/**
  * @}
  */

/** @addtogroup MH2030B_System_Exported_Functions
  * @{
  */
  
extern void SystemInit(void);
extern void SystemCoreClockUpdate(void);
/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /*__SYSTEM_MH2030B_H */

/**
  * @}
  */
  
/**
  * @}
  */  
