#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2030b.h"

#define PRINTF_LOG 	printf

USART_TypeDef* USART_TEST = USART1;

void CLK_Configuration(void);
void UART_Configuration(uint32_t bound);
void GPIO_Configuration(GPIO_TypeDef* gpiox,GPIOMode_TypeDef gpiomode,uint32_t gpiopin);

RCC_ClocksTypeDef clocks;

uint8_t GetCmd(void)
{
	uint8_t temp = 0;
	if(USART_GetFlagStatus(USART1,USART_FLAG_RXNE))
	{
		temp = USART_ReceiveData(USART1);
	}
	return temp;
}

void TestList(void)
{
	PRINTF_LOG("/*********************************************************/\n");
	PRINTF_LOG("1:PF2(NREST) Out Test\n");
	PRINTF_LOG("2:PF2(NREST) In Test\n");
	PRINTF_LOG("3:PF3(BOOT0) Out Test\n");
	PRINTF_LOG("4:PF3(BOOT0) In Test\n");
	PRINTF_LOG("c: Config NREST°™>PF2,BOOT0°™>PF3\n");
	PRINTF_LOG("d: Config PF2°™>NREST,PF3°™>BOOT0\n");
	PRINTF_LOG("r: Show List\n");
	PRINTF_LOG("/*********************************************************/\n");
}


int main(void)
{	
	uint8_t cmd = 0;
	
	CLK_Configuration();
	Delay_Init();
	UART_Configuration(115200);
	RCC_GetClocksFreq(&clocks);
	
	PRINTF_LOG("\n");
	PRINTF_LOG("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n", \
	(float)clocks.SYSCLK_Frequency/1000000, (float)clocks.HCLK_Frequency/1000000, \
	(float)clocks.PCLK_Frequency/1000000);
	
	PRINTF_LOG("GPIO IOTest PF2(NREST) PF3(BOOT0)\n");
	PRINTF_LOG("Addr:0x1FFFF810, Value:0x%x\n",*(uint32_t *)0x1FFFF810);
	TestList();
	
	while(1)
	{
		cmd = GetCmd();
		switch(cmd)
		{
			case '1':
			{
				PRINTF_LOG("1:PF2(NREST) Out Test\n");
				GPIO_Configuration(GPIOF,GPIO_Mode_OUT,GPIO_Pin_2);
				while(1)
				{
					GPIO_SetBits(GPIOF,GPIO_Pin_2);
					Delay_Us(500);
					
					GPIO_ResetBits(GPIOF,GPIO_Pin_2);
					Delay_Us(500);	
				}
			}
			
			case '2':
			{
				PRINTF_LOG("2:PF2(NREST) In Test\n");
				GPIO_Configuration(GPIOF,GPIO_Mode_IN,GPIO_Pin_2);
				break;
			}

			case '3':
			{
				PRINTF_LOG("3:PF3(BOOT0) Out Test\n");
				GPIO_Configuration(GPIOF,GPIO_Mode_OUT,GPIO_Pin_3);
				while(1)
				{
					GPIO_SetBits(GPIOF,GPIO_Pin_3);
					Delay_Us(500);
					
					GPIO_ResetBits(GPIOF,GPIO_Pin_3);
					Delay_Us(500);	
				}
			}

			case '4':
			{
				PRINTF_LOG("4:PF3(BOOT0) In Test\n");
				GPIO_Configuration(GPIOF,GPIO_Mode_IN,GPIO_Pin_3);
				break;
			}		

			case 'c':
			{
				PRINTF_LOG("Config NREST°™>PF2,BOOT0°™>PF3\n");
				
				FLASH_Unlock();
				FLASH_OB_Unlock();
				FLASH_OB_Erase();
				FLASH_OB_User1Config(OB_BOOT0_NoRMP,OB_RST_NoRMP);
				FLASH_OB_Launch();
				break;
			}

			case 'd':
			{
				PRINTF_LOG("Config PF2°™>NREST,PF3°™>BOOT0\n");
			
				FLASH_Unlock();
				FLASH_OB_Unlock();
				FLASH_OB_Erase();
				FLASH_OB_User1Config(OB_BOOT0_RMP,OB_RST_RMP);
				FLASH_OB_Launch();
				break;
			}
			
			case 'r':
			{
				TestList();
				break;
			}					
		}
	}
}

void GPIO_Configuration(GPIO_TypeDef* gpiox,GPIOMode_TypeDef gpiomode,uint32_t gpiopin)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	EXTI_InitTypeDef  EXTI_InitStructure;
	
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOF, ENABLE );
	
	if(GPIO_Mode_IN == gpiomode)//≈‰÷√Œ™ ‰»Î
	{
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
		
		if(GPIO_Pin_2 == gpiopin)
		{
				SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOF,EXTI_PinSource2);
			
				NVIC_InitStructure.NVIC_IRQChannel = EXTI2_3_IRQn;
				NVIC_InitStructure.NVIC_IRQChannelPriority=0;
				NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
				NVIC_Init(&NVIC_InitStructure);	
				
				EXTI_InitStructure.EXTI_Line=EXTI_Line2;
				EXTI_InitStructure.EXTI_Mode=EXTI_Mode_Interrupt;
				EXTI_InitStructure.EXTI_Trigger=EXTI_Trigger_Falling;
				EXTI_InitStructure.EXTI_LineCmd=ENABLE;
				EXTI_Init(&EXTI_InitStructure);
		}
		else if(GPIO_Pin_3 == gpiopin)
		{
				SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOF,EXTI_PinSource3);
			
				NVIC_InitStructure.NVIC_IRQChannel = EXTI2_3_IRQn;
				NVIC_InitStructure.NVIC_IRQChannelPriority=0;
				NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
				NVIC_Init(&NVIC_InitStructure);	
				
				EXTI_InitStructure.EXTI_Line=EXTI_Line3;
				EXTI_InitStructure.EXTI_Mode=EXTI_Mode_Interrupt;
				EXTI_InitStructure.EXTI_Trigger=EXTI_Trigger_Falling;
				EXTI_InitStructure.EXTI_LineCmd=ENABLE;
				EXTI_Init(&EXTI_InitStructure);
		}
	}

	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_3;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Mode = gpiomode;	
	GPIO_InitStructure.GPIO_Pin = gpiopin;
	GPIO_Init(gpiox, &GPIO_InitStructure);
}

void CLK_Configuration(void)
{
	RCC_DeInit();
	
	RCC_HSICmd(ENABLE);
	while(RCC_GetFlagStatus(RCC_FLAG_HSIRDY) == RESET);
	
	RCC_PLLCmd(DISABLE);
	
	RCC_PLLConfig(RCC_PLLSource_HSI_Div2,RCC_PLLMul_18);
	
	RCC_PLLCmd(ENABLE);
	while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);
	
	RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
	RCC_HCLKConfig(RCC_SYSCLK_Div1);
	RCC_PCLKConfig(RCC_HCLK_Div1);
}

void UART_Configuration(uint32_t bound)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA,ENABLE);

	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_1);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_1);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;	
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitStructure.USART_BaudRate = bound;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	USART_Init(USART_TEST, &USART_InitStructure);
	USART_Cmd(USART_TEST, ENABLE);
}

void EXTI2_3_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line2)==SET)
	{
		Delay_Ms(10);
		PRINTF_LOG("PF2 edge detected\n");
		EXTI_ClearITPendingBit(EXTI_Line2);
	}
	
	if(EXTI_GetITStatus(EXTI_Line3)==SET)
	{
		Delay_Ms(10);
		PRINTF_LOG("PF3 edge detected\n");
		EXTI_ClearITPendingBit(EXTI_Line3);
	}
}

int SER_PutChar (int ch)
{
	while(!USART_GetFlagStatus(USART_TEST,USART_FLAG_TC));
	USART_SendData(USART_TEST, (uint8_t) ch);

	return ch;
}

int fputc(int c, FILE *f)
{
	/* Place your implementation of fputc here */
	/* e.g. write a character to the USART */
	if (c == '\n')
	{
		SER_PutChar('\r');
	}
	return (SER_PutChar(c));
}

