#ifndef LORA_RECEIVER_H
#define LORA_RECEIVER_H
#include "main.h"
#include "spi.h"
#include "gpio.h"
#include "LoRa.h"
typedef struct __attribute__((packed))
{
	uint8_t start;
//	uint8_t data1;
//	uint8_t data2;
}Data_receive_slave;
extern Data_receive_slave Mydata_receiver;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receiver)]);
#endif