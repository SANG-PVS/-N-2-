#include "Lora_slave_transmit.h"
Data_transmit Mydata_transmit;
uint8_t Lora_transmit_data(LoRa*Lora,uint8_t Txbuffer[sizeof(Mydata_transmit)],uint8_t Soil_Moisture)
{
	Mydata_transmit.id             = 0xAB ;
	Mydata_transmit.Soil_Moisture  = Soil_Moisture;
	Mydata_transmit.data = 2;
	Txbuffer[0] = Mydata_transmit.id;
	Txbuffer[1] = Mydata_transmit.Soil_Moisture;
	Txbuffer[2] = Mydata_transmit.data;
	if(LoRa_transmit(Lora,Txbuffer,sizeof(Mydata_transmit),500)==1)
		{
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,1);
			return 1 ;
		}
	else {HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,0);
	      return 0 ;}
	
}