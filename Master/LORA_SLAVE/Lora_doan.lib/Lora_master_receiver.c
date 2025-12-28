#include "Lora_master_receiver.h"
Data_receive_slave1 Mydata_receive_slave1;
Data_receive_slave2 Mydata_receive_slave2;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receive_slave1)], uint8_t id_slave1,uint8_t id_slave2)
{
	LoRa_receive(Lora,Rxbuff,sizeof(Mydata_receive_slave1));
	if (Rxbuff[0]==id_slave1)
	{
		Mydata_receive_slave1.id  = Rxbuff[0];
		Mydata_receive_slave1.hum = Rxbuff[2];
		Mydata_receive_slave1.temp = Rxbuff[1];
	}
  if (Rxbuff[0]==id_slave2)
	{
		Mydata_receive_slave2.id = Rxbuff[0];
		Mydata_receive_slave2.Soil_Moisture = Rxbuff[1] ;
		Mydata_receive_slave2.data = Rxbuff[2] ;
	}
}
