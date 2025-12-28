#include "LoRa.h"

/* ----------------------------------------------------------------------------- *\
		name        : newLoRa

		description : it's a constructor for LoRa structure that assign default values
									and pass created object (LoRa struct instanse)

		arguments   : Nothing

		returns     : A LoRa object whith these default values:
											----------------------------------------
										  |   carrier frequency = 433 MHz        |
										  |    spreading factor = 7				       |
											|           bandwidth = 125 KHz        |
											| 		    coding rate = 4/5            |
											----------------------------------------
\* ----------------------------------------------------------------------------- */
/* ----------------------------------------------------------------------------- *\
		name        : LoRa_reset

		description : reset module

		arguments   :
			LoRa* LoRa --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_reset(LoRa* Lora){
	HAL_GPIO_WritePin(Lora->reset_port, Lora->reset_pin, 0);
	HAL_Delay(1);
	HAL_GPIO_WritePin(Lora->reset_port, Lora->reset_pin, 1);
	HAL_Delay(100);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_gotoMode

		description : set LoRa Op mode

		arguments   :
			LoRa* LoRa    --> LoRa object handler
			mode	        --> select from defined modes

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_gotoMode(LoRa* Lora, int mode){
	uint8_t    read;
	uint8_t    data;

	read = LoRa_read(Lora, RegOpMode);
	data = read;

	if(mode == SLEEP_MODE){
		data = (read & 0xF8) | 0x00;
		Lora->current_mode = SLEEP_MODE;
	}else if (mode == STNBY_MODE){
		data = (read & 0xF8) | 0x01;
		Lora->current_mode = STNBY_MODE;
	}else if (mode == TRANSMIT_MODE){
		data = (read & 0xF8) | 0x03;
		Lora->current_mode = TRANSMIT_MODE;
	}else if (mode == RXCONTIN_MODE){
		data = (read & 0xF8) | 0x05;
		Lora->current_mode = RXCONTIN_MODE;
	}else if (mode == RXSINGLE_MODE){
		data = (read & 0xF8) | 0x06;
		Lora->current_mode = RXSINGLE_MODE;
	}

	LoRa_write(Lora, RegOpMode, data);
	//HAL_Delay(10);
}


/* ----------------------------------------------------------------------------- *\
		name        : LoRa_readReg

		description : read a register(s) by an address and a length,
									then store value(s) at output array.
		arguments   :
			LoRa* LoRa        --> LoRa object handler
			uint8_t* address  -->	pointer to the beginning of address array
			uint16_t r_length -->	detemines number of addresse bytes that
														you want to send
			uint8_t* output		--> pointer to the beginning of output array
			uint16_t w_length	--> detemines number of bytes that you want to read

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_readReg(LoRa* Lora, uint8_t* address, uint16_t r_length, uint8_t* output, uint16_t w_length){
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 0);
	HAL_SPI_Transmit(Lora->hSPIx, address, r_length, TRANSMIT_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	HAL_SPI_Receive(Lora->hSPIx, output, w_length, RECEIVE_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 1);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_writeReg

		description : write a value(s) in a register(s) by an address

		arguments   :
			LoRa* LoRa        --> LoRa object handler
			uint8_t* address  -->	pointer to the beginning of address array
			uint16_t r_length -->	detemines number of addresse bytes that
														you want to send
			uint8_t* output		--> pointer to the beginning of values array
			uint16_t w_length	--> detemines number of bytes that you want to send

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_writeReg(LoRa* Lora, uint8_t* address, uint16_t r_length, uint8_t* values, uint16_t w_length){
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 0);
	HAL_SPI_Transmit(Lora->hSPIx, address, r_length, TRANSMIT_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	HAL_SPI_Transmit(Lora->hSPIx, values, w_length, TRANSMIT_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 1);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setLowDaraRateOptimization

		description : set the LowDataRateOptimization flag. Is is mandated for when the symbol length exceeds 16ms.

		arguments   :
			LoRa*	LoRa         --> LoRa object handler
			uint8_t	value        --> 0 to disable, otherwise to enable

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setLowDaraRateOptimization(LoRa* Lora, uint8_t value){
	uint8_t	data;
	uint8_t	read;

	read = LoRa_read(Lora, RegModemConfig3);
	
	if(value)
		data = read | 0x08;// set bit 3 =1 , bat bit LowDaraRateOptimization
	else
		data = read & 0xF7;// reset bit 3 =0 , tat LowDaraRateOptimization

	LoRa_write(Lora, RegModemConfig3, data);
	HAL_Delay(10);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setAutoLDO

		description : set the LowDataRateOptimization flag automatically based on the symbol length.

		arguments   :
			LoRa*	LoRa         --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setAutoLDO(LoRa* Lora){
	double BW[] = {7.8, 10.4, 15.6, 20.8, 31.25, 41.7, 62.5, 125.0, 250.0, 500.0};
	
	LoRa_setLowDaraRateOptimization(Lora, (long)((1 << Lora->spredingFactor) / ((double)BW[Lora->bandWidth])) > 16.0);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setFrequency

		description : set carrier frequency e.g 433 MHz

		arguments   :
			LoRa* LoRa        --> LoRa object handler
			int   freq        --> desired frequency in MHz unit, e.g 434

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setFrequency(LoRa* Lora, int freq){
	uint8_t  data;
	uint32_t F;
	F = (freq * 524288)>>5;

	// write Msb:
	data = F >> 16;
	LoRa_write(Lora, RegFrMsb, data);
	HAL_Delay(5);

	// write Mid:
	data = F >> 8;
	LoRa_write(Lora, RegFrMid, data);
	HAL_Delay(5);

	// write Lsb:
	data = F >> 0;
	LoRa_write(Lora, RegFrLsb, data);
	HAL_Delay(5);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setSpreadingFactor

		description : set spreading factor, from 7 to 12.

		arguments   :
			LoRa* LoRa        --> LoRa object handler
			int   SP          --> desired spreading factor e.g 7

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setSpreadingFactor(LoRa* Lora, int SF){
	uint8_t	data;
	uint8_t	read;

	if(SF>12)
		SF = 12;
	if(SF<7)
		SF = 7;

	read = LoRa_read(Lora, RegModemConfig2);
	HAL_Delay(10);

	data = (SF << 4) + (read & 0x0F);
	LoRa_write(Lora, RegModemConfig2, data);
	HAL_Delay(10);
	
	LoRa_setAutoLDO(Lora);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setPower

		description : set power gain.

		arguments   :
			LoRa* LoRa        --> LoRa object handler
			int   power       --> desired power like POWER_17db

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setPower(LoRa* Lora, uint8_t power){
	LoRa_write(Lora, RegPaConfig, power);
	HAL_Delay(10);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setOCP

		description : set maximum allowed current.

		arguments   :
			LoRa* LoRa        --> LoRa object handler
			int   current     --> desired max currnet in mA, e.g 120

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setOCP(LoRa* Lora, uint8_t current){
	uint8_t	OcpTrim = 0;

	if(current<45)
		current = 45;
	if(current>240)
		current = 240;

	if(current <= 120)
		OcpTrim = (current - 45)/5;
	else if(current <= 240)
		OcpTrim = (current + 30)/10;

	OcpTrim = OcpTrim + (1 << 5);
	LoRa_write(Lora, RegOcp, OcpTrim);
	HAL_Delay(10);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setTOMsb_setCRCon

		description : set timeout msb to 0xFF + set CRC enable.

		arguments   :
			LoRa* LoRa        --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setTOMsb_setCRCon(LoRa* Lora){
	uint8_t read, data;

	read = LoRa_read(Lora, RegModemConfig2);

	data = read | 0x07;
	LoRa_write(Lora, RegModemConfig2, data);\
	HAL_Delay(10);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_setTOMsb_setCRCon

		description : set timeout msb to 0xFF + set CRC enable.

		arguments   :
			LoRa* LoRa        --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_setSyncWord(LoRa* Lora, uint8_t syncword){
	LoRa_write(Lora, RegSyncWord, syncword);
	HAL_Delay(10);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_read

		description : read a register by an address

		arguments   :
			LoRa*   LoRa        --> LoRa object handler
			uint8_t address     -->	address of the register e.g 0x1D

		returns     : register value
\* ----------------------------------------------------------------------------- */
uint8_t LoRa_read(LoRa* Lora, uint8_t address){
	uint8_t read_data;
	uint8_t data_addr;

	data_addr = address & 0x7F; // read mode , bit 7 = 0
	LoRa_readReg(Lora, &data_addr, 1, &read_data, 1);
	//HAL_Delay(5);

	return read_data;
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_write

		description : write a value in a register by an address

		arguments   :
			LoRa*   LoRa        --> LoRa object handler
			uint8_t address     -->	address of the register e.g 0x1D
			uint8_t value       --> value that you want to write

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_write(LoRa* Lora, uint8_t address, uint8_t value){
	uint8_t data;
	uint8_t addr;

	addr = address | 0x80;
	data = value;
	LoRa_writeReg(Lora, &addr, 1, &data, 1);
	//HAL_Delay(5);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_BurstWrite

		description : write a set of values in a register by an address respectively

		arguments   :
			LoRa*   LoRa        --> LoRa object handler
			uint8_t address     -->	address of the register e.g 0x1D
			uint8_t *value      --> address of values that you want to write

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_BurstWrite(LoRa* Lora, uint8_t address, uint8_t *value, uint8_t length){
	uint8_t addr;
	addr = address | 0x80; // write mode ,set bit 7 = 1 

	//NSS = 1
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 0);
	
	HAL_SPI_Transmit(Lora->hSPIx, &addr, 1, TRANSMIT_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	//Write data in FiFo
	HAL_SPI_Transmit(Lora->hSPIx, value, length, TRANSMIT_TIMEOUT);
	while (HAL_SPI_GetState(Lora->hSPIx) != HAL_SPI_STATE_READY)
		;
	//NSS = 0
	//HAL_Delay(5);
	HAL_GPIO_WritePin(Lora->CS_port, Lora->CS_pin, 1);
}
/* ----------------------------------------------------------------------------- *\
		name        : LoRa_isvalid

		description : check the LoRa instruct values

		arguments   :
			LoRa* LoRa --> LoRa object handler

		returns     : returns 1 if all of the values were given, otherwise returns 0
\* ----------------------------------------------------------------------------- */
uint8_t LoRa_isvalid(LoRa* Lora){

	return 1;
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_transmit

		description : Transmit data

		arguments   :
			LoRa*    LoRa     --> LoRa object handler
			uint8_t  data			--> A pointer to the data you wanna send
			uint8_t	 length   --> Size of your data in Bytes
			uint16_t timeOut	--> Timeout in milliseconds
		returns     : 1 in case of success, 0 in case of timeout
\* ----------------------------------------------------------------------------- */
uint8_t LoRa_transmit(LoRa* Lora, uint8_t* data, uint8_t length, uint16_t timeout){
	uint8_t read;

	int mode = Lora->current_mode;
	LoRa_gotoMode(Lora, STNBY_MODE);
	read = LoRa_read(Lora, RegFiFoTxBaseAddr);
	LoRa_write(Lora, RegFiFoAddPtr, read);
	LoRa_write(Lora, RegPayloadLength, length);
	LoRa_BurstWrite(Lora, RegFiFo, data, length);
	LoRa_gotoMode(Lora, TRANSMIT_MODE);
	while(1){
		read = LoRa_read(Lora, RegIrqFlags);
		if((read & 0x08)!=0){
			LoRa_write(Lora, RegIrqFlags, 0xFF);
			HAL_GPIO_WritePin(GPIOB,GPIO_PIN_10,1);
			LoRa_gotoMode(Lora, mode);
			return 1;
		}
		else{
			if(--timeout==0){
				LoRa_gotoMode(Lora, mode);
				return 0;
			}
		}
		HAL_Delay(1);
	}
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_startReceiving

		description : Start receiving continuously

		arguments   :
			LoRa*    LoRa     --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
void LoRa_startReceiving(LoRa* Lora){
	LoRa_gotoMode(Lora, RXCONTIN_MODE);
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_Receive

		description : Read received data from module

		arguments   :
			LoRa*    LoRa     --> LoRa object handler
			uint8_t  data			--> A pointer to the array that you want to write bytes in it
			uint8_t	 length   --> Determines how many bytes you want to read

		returns     : The number of bytes received
\* ----------------------------------------------------------------------------- */
uint8_t LoRa_receive(LoRa* Lora, uint8_t* data, uint8_t length){
	uint8_t read;
	uint8_t number_of_bytes;
	uint8_t min = 0;
	for(int i=0; i<length; i++)
		data[i]=0;

	LoRa_gotoMode(Lora, STNBY_MODE);
	read = LoRa_read(Lora, RegIrqFlags);
	if((read & 0x40) != 0){
		LoRa_write(Lora, RegIrqFlags, 0xFF);
		number_of_bytes = LoRa_read(Lora, RegRxNbBytes);
		read = LoRa_read(Lora, RegFiFoRxCurrentAddr);
		LoRa_write(Lora, RegFiFoAddPtr, read);
		min = length >= number_of_bytes ? number_of_bytes : length;
		for(int i=0; i<min; i++)
			data[i] = LoRa_read(Lora, RegFiFo);
	}
	LoRa_gotoMode(Lora, RXCONTIN_MODE);
    return min;
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_getRSSI

		description : initialize and set the right setting according to LoRa sruct vars

		arguments   :
			LoRa* LoRa        --> LoRa object handler

		returns     : Returns the RSSI value of last received packet.
\* ----------------------------------------------------------------------------- */
int LoRa_getRSSI(LoRa* Lora){
	uint8_t read;
	read = LoRa_read(Lora, RegPktRssiValue);
	return -164 + read;
}

/* ----------------------------------------------------------------------------- *\
		name        : LoRa_init

		description : initialize and set the right setting according to LoRa sruct vars

		arguments   :
			LoRa* LoRa        --> LoRa object handler

		returns     : Nothing
\* ----------------------------------------------------------------------------- */
uint16_t LoRa_config(LoRa* Lora){
	uint8_t    data;
	uint8_t    read;

	if(LoRa_isvalid(Lora)){
		// goto sleep mode:
			LoRa_gotoMode(Lora, SLEEP_MODE);
			HAL_Delay(10);

		// turn on LoRa mode:
			read = LoRa_read(Lora, RegOpMode);
			HAL_Delay(10);
			data = read | 0x80;// set bit 7 =1 , write mode 
			LoRa_write(Lora, RegOpMode, data);
			HAL_Delay(100);

		// set frequency:
			LoRa_setFrequency(Lora, Lora->frequency);

		// set output power gain:
			LoRa_setPower(Lora, Lora->power);

		// set over current protection:
			LoRa_setOCP(Lora, Lora->overCurrentProtection);

		// set LNA gain:
			LoRa_write(Lora, RegLna, 0x23);

		// set spreading factor, CRC on, and Timeout Msb:
			LoRa_setTOMsb_setCRCon(Lora);
			LoRa_setSpreadingFactor(Lora, Lora->spredingFactor);

		// set Timeout Lsb:
			LoRa_write(Lora, RegSymbTimeoutL, 0xFF);

		// set bandwidth, coding rate and expilicit mode:
			// 8 bit RegModemConfig --> | X | X | X | X | X | X | X | X |
			//       bits represent --> |   bandwidth   |     CR    |I/E|
			data = 0;
			data = (Lora->bandWidth << 4) + (Lora->crcRate << 1)  ;
			LoRa_write(Lora, RegModemConfig1, data);
			LoRa_setAutoLDO(Lora);

		// set preamble:
			LoRa_write(Lora, RegPreambleMsb, Lora->preamble >> 8);
			LoRa_write(Lora, RegPreambleLsb, Lora->preamble >> 0);

		// DIO mapping:   --> DIO: RxDone
			read = LoRa_read(Lora, RegDioMapping1);
			data = read | 0x3F;
			LoRa_write(Lora, RegDioMapping1, data);

		// goto standby mode:
			LoRa_gotoMode(Lora, STNBY_MODE);
			Lora->current_mode = STNBY_MODE;
			HAL_Delay(10);

			read = LoRa_read(Lora, RegVersion);
			if(read == 0x12)
				return LORA_OK;
			else
				return LORA_NOT_FOUND;
	}
	else {
		return LORA_UNAVAILABLE;
	}
}
void Lora_init (LoRa* Lora,GPIO_TypeDef*		CS_port,
	                          uint16_t		CS_pin,
	                          GPIO_TypeDef*		reset_port,
	                          uint16_t		reset_pin,
	                          GPIO_TypeDef*		DIO0_port,
	                          uint16_t		DIO0_pin,
	                          SPI_HandleTypeDef*	hSPIx)
{
 
 Lora->CS_port    = CS_port;
 Lora->CS_pin     = CS_pin;
 Lora->reset_port = reset_port;
 Lora->reset_pin  = reset_pin;
 Lora->DIO0_port  = DIO0_port;
 Lora->DIO0_pin   = DIO0_pin;
 Lora->hSPIx      = hSPIx;
 
 Lora->frequency             = 433       ;
 Lora->spredingFactor        = SF_7      ;
 Lora->bandWidth			       = BW_125KHz ;
 Lora->crcRate               = CR_4_5    ;
 Lora->power				         = POWER_20db;
 Lora->overCurrentProtection = 100       ;
 Lora->preamble			         = 8         ;
 LoRa_reset(Lora);
 LoRa_config(Lora);
}
