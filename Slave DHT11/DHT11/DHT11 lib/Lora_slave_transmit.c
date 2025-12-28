#include "Lora_slave_transmit.h"
Data_transmit Mydata_transmit;
uint8_t Lora_transmit_data(LoRa*Lora,DHT11*ht,uint8_t Txbuffer[sizeof(Mydata_transmit)])
{
	Mydata_transmit.id             = 0xAA ;
  Mydata_transmit.temp           = get_Tem(ht);
  Mydata_transmit.hum            = get_Hum(ht);
	Txbuffer[0] = Mydata_transmit.id;
	Txbuffer[1] = Mydata_transmit.temp;
	Txbuffer[2] = Mydata_transmit.hum;
	if(LoRa_transmit(Lora,Txbuffer,sizeof(Mydata_transmit),500)==1)
		{
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,1);
			return 1 ;
		}
	else {HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,0);
	      return 0 ;}
	
}