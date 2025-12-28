#include "Adc_value.h"
Adc_value Myadc;
static void Error_handle (void)
{
	//_________________________//
}
uint16_t Get_adc_channel(ADC_HandleTypeDef * hadc, uint32_t channel)
{
	 uint16_t adc ;
	
	 ADC_ChannelConfTypeDef Config = {0} ;
	 Config.Channel  = channel ;
	 Config.Rank     = ADC_REGULAR_RANK_1 ;
	 Config.SamplingTime = ADC_SAMPLETIME_239CYCLES_5 ;
	 if (HAL_ADC_ConfigChannel(hadc,&Config) != HAL_OK)
	 { Error_handle();}
	 
	 HAL_ADC_Start(hadc);
	 HAL_ADC_PollForConversion(hadc,1000);
	 adc = HAL_ADC_GetValue(hadc);
	 HAL_ADC_Stop(hadc);
	 return adc ;
}

uint8_t Get_Soil_Moisture(ADC_HandleTypeDef * hadc, uint32_t channel)
{
	
	if (Get_adc_channel(hadc,channel)>3000)
	{
		return 1 ;
		
	}
	else {return 0 ;}
//	 Myadc.adc_valuemoi = Get_adc_channel(hadc,channel);
//		if ( abs(Myadc.adc_valuemoi - Myadc.adc_valuecu) >2)
//		{
//			Myadc.dem ++ ;
//			Myadc.adc_valuecu = Myadc.adc_valuemoi ;
//			Myadc.adc_valuetong += Myadc.adc_valuemoi ;
//			if (Myadc.dem == count )
//			{
//				Myadc.adc_value = Myadc.adc_valuetong / count;
//				Myadc.adc_valuetong  = 0 ;
//				Myadc.dem = 0;
//			}
//		}
//		if ( Myadc.adc_value < HUM_MIN){Myadc.adc_value =HUM_MIN;}
//		else if ( Myadc.adc_value > HUM_MAX ){Myadc.adc_value =HUM_MAX;}
//		return Soil_Moisture =(uint8_t)((float)(Myadc.adc_value-HUM_MIN)/(float)(HUM_MAX-HUM_MIN)*100);
}