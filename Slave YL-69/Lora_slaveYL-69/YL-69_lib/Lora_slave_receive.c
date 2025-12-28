#include "Lora_slave_receiver.h"
Data_receive_slave Mydata_receiver;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receiver)])
{
	LoRa_receive(Lora,Rxbuff,sizeof(Mydata_receiver));
	Mydata_receiver.start = Rxbuff[0];
}
