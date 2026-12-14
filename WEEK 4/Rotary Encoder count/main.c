#include "stm32f10x.h"                  
#include "Delay.h"
#include "OLED.h"
#include "Encoder.h"

int16_t Num;

int main(void)
{
      OLED_Init();
	Encoder_Init();
	
	OLED_ShowString(1 ,1 , "Num:");

	

	
	
	while (1)
	{
        Num += Encoder_Get();//范围一次扭动的增量,只汇报最终加了还是减了多少
		OLED_ShowSignedNum(1 , 5 , Num , 5);
		
	}
}