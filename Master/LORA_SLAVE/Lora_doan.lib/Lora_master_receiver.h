#ifndef LORA_RECEIVER_H
#define LORA_RECEIVER_H
#include "main.h"
#include "spi.h"
#include "gpio.h"
#include "LoRa.h"
typedef struct __attribute__((packed))
{
	uint8_t id;
	uint8_t temp;
	uint8_t hum;
}Data_receive_slave1;
extern Data_receive_slave1 Mydata_receive_slave1;
typedef struct __attribute__((packed))
{
	uint8_t id;
	uint8_t Soil_Moisture;
	uint8_t data;
}Data_receive_slave2;
extern Data_receive_slave2 Mydata_receive_slave2;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receive_slave1)], uint8_t id_slave1,uint8_t id_slave2);
#endif