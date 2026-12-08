#include "stm32f10x.h"                  // Device header
#include "Delay.h"
uint16_t CountSensor_Count;

void CountSensor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);  //启用GPIOB和AFIO外设
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO , ENABLE);   //注：EXTI和NVIC不用特地开启时钟
	
	GPIO_InitTypeDef GPIO_InitStructure; //常规初始化GPIOB外设
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU ;//EXTI输入外部中断用上拉输入高电平模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB , &GPIO_InitStructure);
	
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB , GPIO_PinSource14);//配置AFIO ,选择引脚PB14，
	//PB14对应EXTI14
	
	EXTI_InitTypeDef EXTI_InitStructure;//同理GPIO_Init结构体一样配置EXTI
	EXTI_InitStructure.EXTI_Line = EXTI_Line14; //对应PB14
	EXTI_InitStructure.EXTI_LineCmd = ENABLE; //启动中断模式
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; //中断模式
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;//下降沿触发
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;//对应PB14
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//启动
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;//设置抢占和从占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	
	
}



uint16_t CountSensor_Get(void)
{
	
	
	return CountSensor_Count;
	
	
}




void EXTI15_10_IRQHandler(void)//这个不放头文件声明，自会执行
{
	if(EXTI_GetFlagStatus(EXTI_Line14) == SET )
	{
		EXTI_ClearITPendingBit(EXTI_Line14);//传感器触发只会标志1，不手动代码清除变0会卡在中断函数
		CountSensor_Count++;//实现计数
		Delay_ms(10);//减少传感器过于敏锐次数一次加很多的干扰
	}
	
	
}

