#ifndef LORA_RECEIVER_H
#define LORA_RECEIVER_H
#include "main.h"
#include "spi.h"
#include "gpio.h"
#include "LoRa.h"
typedef struct __attribute__((packed))
{
	uint8_t start;
}Data_receive_slave;
extern Data_receive_slave Mydata_receive_slave;
void Lora_receiver_cmd (LoRa* Lora,uint8_t Rxbuff[sizeof(Mydata_receive_slave)]);
void Quat_on (uint8_t Temp_max);
#endif