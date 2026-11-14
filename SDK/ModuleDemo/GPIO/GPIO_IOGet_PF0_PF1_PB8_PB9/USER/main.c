#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2030b.h"

#define PRINTF_LOG 	printf

#define GPIO_GROUP_TEST		GPIOB
#define GPIO_PIN_TEST		GPIO_Pin_0

USART_TypeDef* USART_TEST = USART1;

void CLK_Configuration(void);
void UART_Configuration(uint32_t bound);
void GPIO_Configuration(void);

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

int main(void)
{	
	uint8_t cmd;
	
	CLK_Configuration();
	Delay_Init();
	UART_Configuration(115200);
	RCC_GetClocksFreq(&clocks);
	
	PRINTF_LOG("\n");
	PRINTF_LOG("SYSCLK: %3.1fMhz, HCLK: %3.1fMhz, PCLK: %3.1fMhz\n", \
	(float)clocks.SYSCLK_Frequency/1000000, (float)clocks.HCLK_Frequency/1000000, \
	(float)clocks.PCLK_Frequency/1000000);
	
	GPIO_Configuration();
	
	PRINTF_LOG("1: read PF0 State\n");
	PRINTF_LOG("2: read PF1 State\n");
	PRINTF_LOG("3: read PB8 State\n");
	PRINTF_LOG("4: read PB9 State\n");
	
	while(1)
	{
		cmd = GetCmd();
		switch(cmd)
		{
			case '1':
			{
				if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_0) == Bit_SET)
				{
					PRINTF_LOG("PF0 is High\n");
				}
				else
				{
					PRINTF_LOG("PF0 is Low\n");
				}
				break;
			}
			
			case '2':
			{
				if(GPIO_ReadInputDataBit(GPIOF,GPIO_Pin_1) == Bit_SET)
				{
					PRINTF_LOG("PF1 is High\n");
				}
				else
				{
					PRINTF_LOG("PF1 is Low\n");
				}
				break;
			}

			case '3':
			{
				if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_8) == Bit_SET)
				{
					PRINTF_LOG("PB8 is High\n");
				}
				else
				{
					PRINTF_LOG("PB8 is Low\n");
				}
				break;
			}

			case '4':
			{
				if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_9) == Bit_SET)
				{
					PRINTF_LOG("PB9 is High\n");
				}
				else
				{
					PRINTF_LOG("PB9 is Low\n");
				}
				break;
			}
		}
	
	}
}

void GPIO_Configuration(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOF|RCC_AHBPeriph_GPIOB, ENABLE );
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;	
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOF, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_Level_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;	
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOF, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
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
void EXTI0_1_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line0)==SET)
	{
		Delay_Ms(10);
		PRINTF_LOG("Falling edge detected\n");
	}
	EXTI_ClearITPendingBit(EXTI_Line0);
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

