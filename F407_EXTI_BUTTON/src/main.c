#include "stm32f4xx.h"

void RCC_Config(void);
void GPIO_Config(void);
void NVIC_Config(void);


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
void GPIO_Config(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIOInitStructure;
	//LED
	GPIOInitStructure.GPIO_Mode=GPIO_Mode_OUT;
	GPIOInitStructure.GPIO_OType=GPIO_OType_PP;
	GPIOInitStructure.GPIO_Pin=GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	GPIOInitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIOInitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOD,&GPIOInitStructure);
	//BUTTON
	GPIOInitStructure.GPIO_Mode=GPIO_Mode_IN;
	GPIOInitStructure.GPIO_Pin=GPIO_Pin_0;
	GPIOInitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOB,&GPIOInitStructure);
}
void NVIC_Config(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG,ENABLE);
	NVIC_InitTypeDef NVICInitStructure;
	EXTI_InitTypeDef EXTIInitStructure;

	EXTIInitStructure.EXTI_Line=EXTI_Line0;
	EXTIInitStructure.EXTI_LineCmd=ENABLE;
	EXTIInitStructure.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTIInitStructure.EXTI_Trigger=EXTI_Trigger_Rising;
	EXTI_Init(&EXTIInitStructure);

	NVICInitStructure.NVIC_IRQChannel=EXTI0_IRQn;
	NVICInitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVICInitStructure.NVIC_IRQChannelPreemptionPriority=0;
	NVICInitStructure.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVICInitStructure);
}
void EXTI0_IRQHandler()
{
	if(EXTI_GetITStatus(EXTI_Line0)!=RESET)
	{
		GPIO_SetBits(GPIOD,GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15);
	}
	EXTI_ClearITPendingBit(EXTI_Line0);
}
int main()
{
	RCC_Config();
	GPIO_Config();
	NVIC_Config();
	while(1)
	{

	}
}
