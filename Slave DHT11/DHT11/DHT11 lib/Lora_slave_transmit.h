#ifndef LORA_TRANSMIT_H
#define LORA_TRANSMIT_H
#include "main.h"
#include "LoRa.h"
#include "DHT11.h"
typedef struct __attribute__((packed))
{
	uint8_t id;
	uint8_t temp;
	uint8_t hum;
} Data_transmit;
extern Data_transmit Mydata_transmit;
uint8_t Lora_transmit_data (LoRa*Lora,DHT11*ht,uint8_t Txbuffer[sizeof(Mydata_transmit)]);

#endif