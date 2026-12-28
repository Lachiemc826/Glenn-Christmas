#ifndef UART_H
#define UART_H

#include <stdint.h>



//......................................UART......................................

//________________________________Initialization_______________________________
void init_UART(uint32_t pclk_hz, uint32_t baud_rate);


//____________________________________Send_____________________________________
void UART_send_frame(uint8_t *data, uint8_t length);
void UART_send_char(uint8_t data);
uint8_t calculate_checksum(uint8_t length, uint8_t *data);


//__________________________________Receive____________________________________
uint8_t UART_receive_char(void);
uint8_t UART_available(void);
void UART_clear_errors(void);
uint8_t UART_receive_frame(uint8_t *buffer, uint8_t *length);


uint8_t UART_convert_int(uint8_t *buffer, uint8_t length);

uint8_t UART_receive_character(uint8_t *buffer, uint8_t *length);

#endif
