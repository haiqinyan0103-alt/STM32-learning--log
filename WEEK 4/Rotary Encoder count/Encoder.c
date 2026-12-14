#include "stm32f10x.h"                  // Device header

int16_t Encoder_Count;



void Encoder_Init(void)
{

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);  //启用GPIOB和AFIO（中断通道）外设
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO , ENABLE);   //注：EXTI和NVIC不用特地开启时钟
	
	GPIO_InitTypeDef GPIO_InitStructure; //常规初始化GPIOB外设
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU ;//EXTI输入外部中断用上拉输入高电平模式
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB , &GPIO_InitStructure);
	
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB , GPIO_PinSource0);//配置AFIO ,选择引脚PB0和PB1，（引脚数字不能相同
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB , GPIO_PinSource1);
	
	EXTI_InitTypeDef EXTI_InitStructure;//同理GPIO_Init结构体一样配置EXTI
	EXTI_InitStructure.EXTI_Line = EXTI_Line0 | EXTI_Line1; //对应PB1和0
	EXTI_InitStructure.EXTI_LineCmd = ENABLE; //启动中断模式
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; //中断模式
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;//下降沿触发
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//启动
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;//设占和从占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//启动
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;//设置抢占和从占优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	
	
	
}



void EXTI0_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line0) == SET)//确定是对应引脚，虽然EXTI0通道只有一个引脚...
	{
		
		if(GPIO_ReadInputDataBit(GPIOB , GPIO_Pin_1) == 0)//交叉互查：进 EXTI0 查 PB1，进 EXTI1 查 PB0。
		{
			Encoder_Count--;
		}
		
		EXTI_ClearITPendingBit(EXTI_Line0);
	
	}	
	
}

int16_t Encoder_Get(void)
{
	int16_t Temp = Encoder_Count;
	Encoder_Count = 0;
	return Temp;
}




void EXTI1_IRQHandler(void)
{
	
	if(EXTI_GetITStatus(EXTI_Line1) == SET)
	{
		if(GPIO_ReadInputDataBit(GPIOB , GPIO_Pin_0) == 0)//交叉互查：进 EXTI0 查 PB1，进 EXTI1 查 PB0。
		{
			Encoder_Count++;
		}
		EXTI_ClearITPendingBit(EXTI_Line1);
	
	}	
	
}
