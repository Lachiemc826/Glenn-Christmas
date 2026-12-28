#include <stdint.h>
#include "UART_driver.h"
#include "stm32f303xc.h"

#define STX 0x02
#define ETX 0x03
#define MAX_DATA_SIZE 64
#define UART_TIMEOUT 1000000U


uint8_t UART_available(void)
{
    if (USART1->ISR & USART_ISR_RXNE)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}


void UART_clear_errors(void)
{
    if (USART1->ISR & USART_ISR_ORE)
    {
        USART1->ICR = USART_ICR_ORECF;
    }

    if (USART1->ISR & USART_ISR_FE)
    {
        USART1->ICR = USART_ICR_FECF;
    }

    if (USART1->ISR & USART_ISR_NE)
    {
        USART1->ICR = USART_ICR_NCF;
    }
}


uint8_t UART_receive_char_timeout(uint8_t *data)
{
    uint32_t timeout = UART_TIMEOUT;

    while (!(USART1->ISR & USART_ISR_RXNE))
    {
        if (timeout == 0)
        {
            return 0;
        }

        timeout--;
    }

    *data = (uint8_t)(USART1->RDR & 0xFF);

    return 1;
}


uint8_t UART_receive_frame(uint8_t *buffer, uint8_t *length)
{
    uint8_t byte;
    uint8_t received_checksum;
    uint8_t calculated_checksum;

    UART_clear_errors();

    /*
     * 1. Wait for STX
     */
    do
    {
        if (UART_receive_char_timeout(&byte) == 0)
        {
            return 0;
        }
    }
    while (byte != STX);

    /*
     * 2. Read length
     */
    if (UART_receive_char_timeout(length) == 0)
    {
        return 0;
    }

    /*
     * 3. Validate length
     */
    if (*length > MAX_DATA_SIZE)
    {
        return 0;
    }

    /*
     * 4. Read data
     */
    for (uint8_t i = 0; i < *length; i++)
    {
        if (UART_receive_char_timeout(&buffer[i]) == 0)
        {
            return 0;
        }
    }

    /*
     * 5. Read ETX
     */
    if (UART_receive_char_timeout(&byte) == 0)
    {
        return 0;
    }

    if (byte != ETX)
    {
        return 0;
    }

    /*
     * 6. Read checksum
     */
    if (UART_receive_char_timeout(&received_checksum) == 0)
    {
        return 0;
    }

    calculated_checksum = calculate_checksum(*length, buffer);

    if (received_checksum != calculated_checksum)
    {
        return 0;
    }

    return 1;
}




uint8_t UART_receive_character(uint8_t *buffer, uint8_t *length)
{
    UART_clear_errors();

     /* 4. Read data
     */
    for (uint8_t i = 0; i < *length; i++)
    {
        if (UART_receive_char_timeout(&buffer[i]) == 0)
        {
            return 0;
        }
    }
    return 1;
}
