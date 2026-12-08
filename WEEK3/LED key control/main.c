#include "stm32f10x.h"                  
#include "Delay.h"
#include "LED.h"
#include "Key.h"

uint8_t Key_num;

int main(void)
{
	LED_Init();
	KEY_Init();
	
	while (1)
	{
       Key_num = Key_Getnum();
		if(Key_num == 1)
		{
			LED1_Turn();
		}
		if(Key_num == 2)
		{
			LED2_Turn();
			
		}
		
		
	}
}