#ifndef LORA_TRANSMIT_H
#define LORA_TRANSMIT_H
#include "main.h"
#include "LoRa.h"
typedef struct __attribute__((packed))
{
	uint8_t id;
  uint8_t Soil_Moisture;
	uint8_t data;
} Data_transmit;
extern Data_transmit Mydata_transmit;
uint8_t Lora_transmit_data (LoRa*Lora,uint8_t Txbuffer[sizeof(Mydata_transmit)],uint8_t Soil_Moisture);

#endif