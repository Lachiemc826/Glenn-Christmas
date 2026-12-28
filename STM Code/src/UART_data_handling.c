#include <UART_driver.h>
#include "stm32f303xc.h"


/*
uint8_t UART_get_integer(uint8_t *buffer, uint8_t length){

	uint8_t final_val = 0;

	uint8_t numbs[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

	uint8_t index_val = 0;

	for (uint8_t i = 0 ; i < 10 ; i++){

		if (buffer[index_val] == numbs[i]){
			final_val +=
		}

	}

}
*/
uint8_t UART_convert_int(uint8_t *buffer, uint8_t length){

	uint8_t final_val = 0;

	uint8_t binary[] = {'0', '1'};

	for (uint8_t i = 0 ; i < length ; i++){
		if (buffer[i] == binary[0]){
			final_val += 0U;
		}
		else if (buffer[i] == binary[1]){
			final_val += 1U;
		}
	}

	return final_val;

}
