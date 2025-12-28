#include "Lora_slave_receiver.h"
Data_receive_slave Mydata_receive_slave;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receive_slave)])
{
	LoRa_receive(Lora,Rxbuff,sizeof(Mydata_receive_slave));
	Mydata_receive_slave.start = Rxbuff[0];
}
void Quat_on (uint8_t Temp_max)
{
	if (Temp_max > 28)
	{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,1);
	}
	else {HAL_GPIO_WritePin(GPIOA,GPIO_PIN_4,0);}
}
