#include "stm32f4xx.h"


uint8_t flag=0;


void RCC_Config(void);
void Gpio_Config(void);
void Delay_ms(uint32_t time);

void RCC_Config(void)
{
    // RCC yapýlandýrma yapýsýný tanýmla
    RCC_DeInit(); // RCC'yi varsayýlan duruma getir

    // HSE'yi baþlat ve PLL kaynaðý olarak kullan
    RCC_HSEConfig(RCC_HSE_ON);
    if (RCC_WaitForHSEStartUp() == SUCCESS)
    {
        // Flash bellek yapýlandýrmasý (5 Wait State)
        FLASH_SetLatency(FLASH_Latency_5);
        FLASH_PrefetchBufferCmd(ENABLE);
        FLASH_InstructionCacheCmd(ENABLE);
        FLASH_DataCacheCmd(ENABLE);

        // PLL yapýlandýrmasý (HSE'yi PLL kaynaðý olarak kullan)
        RCC_PLLConfig(RCC_PLLSource_HSE, 8, 336, 2, 7);
        RCC_PLLCmd(ENABLE);

        // PLL'nin kilitlenmesini bekle
        while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);

        // AHB, APB1 ve APB2 prescaler'larýný ayarla
        RCC_HCLKConfig(RCC_SYSCLK_Div1);   // AHB = SYSCLK / 1 = 168 MHz
        RCC_PCLK1Config(RCC_HCLK_Div4);    // APB1 = AHB / 4 = 42 MHz
        RCC_PCLK2Config(RCC_HCLK_Div2);    // APB2 = AHB / 2 = 84 MHz

        // PLL'yi sistem saat kaynaðý olarak seç
        RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);

        // Sistemin PLL kullanmaya baþladýðýný doðrula
        while (RCC_GetSYSCLKSource() != 0x08);
    }
}
void Gpio_Config(void)
{
	GPIO_InitTypeDef GPIOInitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);
	//LED
	GPIOInitStructure.GPIO_Mode=GPIO_Mode_OUT;
	GPIOInitStructure.GPIO_OType=GPIO_OType_PP;
	GPIOInitStructure.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	GPIOInitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIOInitStructure.GPIO_Speed=GPIO_Speed_100MHz;
	GPIO_Init(GPIOD,&GPIOInitStructure);
	//USER BUTTON
	GPIOInitStructure.GPIO_Mode=GPIO_Mode_IN;
	GPIOInitStructure.GPIO_Pin=GPIO_Pin_0;
	GPIOInitStructure.GPIO_PuPd=GPIO_PuPd_DOWN;
	GPIO_Init(GPIOA,&GPIOInitStructure);
}
void Delay_ms(uint32_t time)
{
	//1/168M 5,95238 NANO SANÝYE 5952,380 1 CYCLE
	float newtime=(float)time*5952.380;
	while(newtime--);
}

int main(void)
{
	RCC_Config();
	Gpio_Config();
	while(1)
	{
		while(!(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)));
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0))
		{
			Delay_ms(200);
			if(flag==0)
			{
				flag=1;
				GPIO_SetBits(GPIOD,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
			}
			else
			{
				flag=0;
				GPIO_ResetBits(GPIOD,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
			}

		}
		Delay_ms(200);
	}
}





