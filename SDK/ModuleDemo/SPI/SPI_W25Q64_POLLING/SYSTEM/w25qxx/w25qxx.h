#ifndef __FLASH_H
#define __FLASH_H			    
#include "mh2030B.h"

#if 1
#define SPI_TEST					(SPI1)
#define SPI_PERIPH_ENABEL	(RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE ))		 

#define SPI_NSS_PIN								GPIO_Pin_4
#define SPI_NSS_GROUP							GPIOA
#define SPI_NSS_GROUP_PERIPH 			RCC_AHBPeriph_GPIOA
#define SPI_NSS_PINS							GPIO_PinSource4
#define SPI_NSS_AF								GPIO_AF_0

#define SPI_CLK_PIN								GPIO_Pin_5
#define SPI_CLK_GROUP							GPIOA
#define SPI_CLK_GROUP_PERIPH 			RCC_AHBPeriph_GPIOA
#define SPI_CLK_PINS							GPIO_PinSource5
#define SPI_CLK_AF								GPIO_AF_0

#define SPI_MISO_PIN							GPIO_Pin_6
#define SPI_MISO_GROUP						GPIOA
#define SPI_MISO_GROUP_PERIPH 		RCC_AHBPeriph_GPIOA
#define SPI_MISO_PINS							GPIO_PinSource6
#define SPI_MISO_AF								GPIO_AF_0

#define SPI_MOSI_PIN							GPIO_Pin_7
#define SPI_MOSI_GROUP						GPIOA
#define SPI_MOSI_GROUP_PERIPH 		RCC_AHBPeriph_GPIOA
#define SPI_MOSI_PINS							GPIO_PinSource7
#define SPI_MOSI_AF								GPIO_AF_0

//W25QXX的片选信号
#define	W25QXX_CS_H 							GPIO_SetBits(SPI_NSS_GROUP,SPI_NSS_PIN);
#define	W25QXX_CS_L 							GPIO_ResetBits(SPI_NSS_GROUP,SPI_NSS_PIN);	
#endif

#if 0
#define SPI_TEST					(SPI2)
#define SPI_PERIPH_ENABEL	(RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE ))		 

#define SPI_NSS_PIN								GPIO_Pin_9
#define SPI_NSS_GROUP							GPIOA
#define SPI_NSS_GROUP_PERIPH 			RCC_AHBPeriph_GPIOA
#define SPI_NSS_PINS							GPIO_PinSource9
#define SPI_NSS_AF								GPIO_AF_8

#define SPI_CLK_PIN								GPIO_Pin_6
#define SPI_CLK_GROUP							GPIOB
#define SPI_CLK_GROUP_PERIPH 			RCC_AHBPeriph_GPIOB
#define SPI_CLK_PINS							GPIO_PinSource6
#define SPI_CLK_AF								GPIO_AF_8

#define SPI_MISO_PIN							GPIO_Pin_7
#define SPI_MISO_GROUP						GPIOB
#define SPI_MISO_GROUP_PERIPH 		RCC_AHBPeriph_GPIOB
#define SPI_MISO_PINS							GPIO_PinSource7
#define SPI_MISO_AF								GPIO_AF_8

#define SPI_MOSI_PIN							GPIO_Pin_8
#define SPI_MOSI_GROUP						GPIOA
#define SPI_MOSI_GROUP_PERIPH 		RCC_AHBPeriph_GPIOA
#define SPI_MOSI_PINS							GPIO_PinSource8
#define SPI_MOSI_AF								GPIO_AF_8

//W25QXX的片选信号
#define	W25QXX_CS_H 							GPIO_SetBits(SPI_NSS_GROUP,SPI_NSS_PIN);
#define	W25QXX_CS_L 							GPIO_ResetBits(SPI_NSS_GROUP,SPI_NSS_PIN);	
#endif

//W25X系列/Q系列芯片列表	   	
#define W25Q80 	0XEF13 	
#define W25Q16 	0XEF14
#define W25Q32 	0XEF15
#define W25Q64 	0XEF16
#define W25Q128	0XEF17

extern u16 W25QXX_TYPE;					//定义W25QXX芯片型号		   

//指令表
#define W25X_WriteEnable		0x06 
#define W25X_WriteDisable		0x04 
#define W25X_ReadStatusReg		0x05 
#define W25X_WriteStatusReg		0x01 
#define W25X_ReadData			0x03 
#define W25X_FastReadData		0x0B 
#define W25X_FastReadDual		0x3B 
#define W25X_PageProgram		0x02 
#define W25X_BlockErase			0xD8 
#define W25X_SectorErase		0x20 
#define W25X_ChipErase			0xC7 
#define W25X_PowerDown			0xB9 
#define W25X_ReleasePowerDown	0xAB 
#define W25X_DeviceID			0xAB 
#define W25X_ManufactDeviceID	0x90 
#define W25X_JedecDeviceID		0x9F 

void W25QXX_Init(void);
u16  W25QXX_ReadID(void);  	    		//读取FLASH ID
u8	 W25QXX_ReadSR(void);        		//读取状态寄存器 
void W25QXX_Write_SR(u8 sr);  			//写状态寄存器
void W25QXX_Write_Enable(void);  		//写使能 
void W25QXX_Write_Disable(void);		//写保护
void W25QXX_Write_NoCheck(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite);
void W25QXX_Read(u8* pBuffer,u32 ReadAddr,u16 NumByteToRead);   //读取flash
void W25QXX_Write(u8* pBuffer,u32 WriteAddr,u16 NumByteToWrite);//写入flash
void W25QXX_Erase_Chip(void);    	  	//整片擦除
void W25QXX_Erase_Sector(u32 Dst_Addr);	//扇区擦除
void W25QXX_Wait_Busy(void);           	//等待空闲
void W25QXX_PowerDown(void);        	//进入掉电模式
void W25QXX_WAKEUP(void);				//唤醒
#endif
















