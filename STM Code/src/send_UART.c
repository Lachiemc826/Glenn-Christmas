#include "stm32f303xc.h"
#define STX 0x02
#define ETX 0x03



void UART_send_char(uint8_t data)
{
    while (!(USART1->ISR & USART_ISR_TXE))
    {
        // wait until transmit register is empty
    }

    USART1->TDR = data;
}


uint8_t calculate_checksum(uint8_t length, uint8_t *data){

	uint8_t checksum = 0;

	//start XORing through all the bytes to get the final checksum

	checksum ^= length;

	for (uint8_t i = 0; i < length ; i++){
		checksum ^= data[i];
	}

	checksum ^= ETX;

	return checksum;

}

void UART_send_frame(uint8_t *data, uint8_t length){

	uint8_t checksum = calculate_checksum(length, data);

	UART_send_char(STX);

	UART_send_char(length);

	for (uint8_t i = 0 ; i < length ; i++){
		UART_send_char(data[i]);
	}


	UART_send_char(ETX);
	UART_send_char(checksum);
}



