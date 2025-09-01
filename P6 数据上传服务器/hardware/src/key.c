

//单片机头文件
#include "stm32f10x.h"

//硬件驱动
#include "key.h"
#include "Delay.h"
#include "led.h"


/*
************************************************************
*	函数名称：	Led_Init
*
*	函数功能：	蜂鸣器初始化
*
*	入口参数：	无
*
*	返回参数：	无
*
*	说明：		
************************************************************
*/
void Key_Init(void)
{
	// GPIO初始化
	GPIO_InitTypeDef gpio_initstruct;
	EXTI_InitTypeDef exti_initstruct;
	NVIC_InitTypeDef NVIC_InitStruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		//打开GPIOC的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	
	gpio_initstruct.GPIO_Mode = GPIO_Mode_IPU;				//设置为输出
	gpio_initstruct.GPIO_Pin = GPIO_Pin_1;						//将初始化的Pin脚
	gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;				//可承载的最大频率
	GPIO_Init(GPIOA, &gpio_initstruct);							//初始化GPIO
	// 中断初始化
	
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource1);
	
	
	exti_initstruct.EXTI_Line = EXTI_Line1;
	exti_initstruct.EXTI_LineCmd = ENABLE;
	exti_initstruct.EXTI_Mode = EXTI_Mode_Interrupt;
	exti_initstruct.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&exti_initstruct);
	
	//初始化中断控制器
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI1_IRQn; 
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 2;        
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStruct);
	
}

//中断函数定义（函数名在中断向量表中找）
void EXTI1_IRQHandler(void)
{
	//延时消抖
	DelayXms(10);
	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == 0)
	{
		if(led_info.Led_Status == LED_ON)
			Led_Set(LED_OFF);
		else
		{
			Led_Set(LED_ON);
		}
	}
	//清除中断挂起位
	EXTI_ClearITPendingBit(EXTI_Line1);
}
