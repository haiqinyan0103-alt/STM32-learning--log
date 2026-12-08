#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void KEY_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB , ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11; //这里|是按位或的意思不是逻辑判断
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOB , &GPIO_InitStructure);
	
}


uint8_t Key_Getnum(void)
{
	uint8_t Key_num = 0;
	
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0) //控制B1位置的按键
	{
		Delay_ms(20);  //防止按键抖动的干扰
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0);
		Delay_ms(20);
		Key_num = 1;
		
		
	}
	
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11) == 0)   //控制B2位置的按键
	{
		Delay_ms(20);  //防止按键抖动的干扰
		while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11) == 0);
		Delay_ms(20);
		Key_num = 2;
		
		
	}
		
	return Key_num;
}
