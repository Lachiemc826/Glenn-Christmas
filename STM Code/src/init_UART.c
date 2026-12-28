#include "stm32f303xc.h"

#include "stm32f303xc.h"
#include <stdint.h>

void init_UART(uint32_t pclk_hz, uint32_t baud_rate)
{
    /*
     * USART1 setup for STM32F3DISCOVERY
     *
     * PC4 = USART1_TX
     * PC5 = USART1_RX
     * AF7 = USART1 alternate function
     *
     * UART hardware frame:
     * 1 start bit, 8 data bits, no parity, 1 stop bit
     */

    // ------------------------------------------------------------
    // 1. Enable GPIOC clock
    // ------------------------------------------------------------
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // ------------------------------------------------------------
    // 2. Enable USART1 clock
    // USART1 is on APB2
    // ------------------------------------------------------------
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // ------------------------------------------------------------
    // 3. Set PC4 and PC5 to alternate function mode
    // MODER:
    // 00 = input
    // 01 = output
    // 10 = alternate function
    // 11 = analogue
    // ------------------------------------------------------------
    GPIOC->MODER &= ~((3U << (4 * 2)) | (3U << (5 * 2)));
    GPIOC->MODER |=  ((2U << (4 * 2)) | (2U << (5 * 2)));

    // ------------------------------------------------------------
    // 4. Set PC4 and PC5 to high speed
    // OSPEEDR:
    // 00 = low speed
    // 01 = medium speed
    // 10 = high speed
    // 11 = high speed
    // ------------------------------------------------------------
    GPIOC->OSPEEDR &= ~((3U << (4 * 2)) | (3U << (5 * 2)));
    GPIOC->OSPEEDR |=  ((3U << (4 * 2)) | (3U << (5 * 2)));

    // ------------------------------------------------------------
    // 5. Select AF7 for PC4 and PC5
    // PC4 and PC5 are in AFRL because they are pins 0 to 7
    // Each pin gets 4 bits
    // ------------------------------------------------------------
    GPIOC->AFR[0] &= ~((0xFU << (4 * 4)) | (0xFU << (5 * 4)));
    GPIOC->AFR[0] |=  ((7U   << (4 * 4)) | (7U   << (5 * 4)));

    // ------------------------------------------------------------
    // 6. Optional pull-up on RX pin PC5
    // Helps keep RX stable when nothing is connected
    // ------------------------------------------------------------
    GPIOC->PUPDR &= ~(3U << (5 * 2));
    GPIOC->PUPDR |=  (1U << (5 * 2));

    // ------------------------------------------------------------
    // 7. Disable USART before configuring it
    // ------------------------------------------------------------
    USART1->CR1 &= ~USART_CR1_UE;

    // ------------------------------------------------------------
    // 8. Set baud rate
    // For oversampling by 16:
    // BRR = peripheral clock / baud rate
    //
    // Example:
    // 8 MHz / 9600 = 833
    // ------------------------------------------------------------
    USART1->BRR = pclk_hz / baud_rate;

    // ------------------------------------------------------------
    // 9. Configure UART hardware frame as 8N1
    //
    // 8 data bits
    // No parity
    // 1 stop bit
    // Oversampling by 16
    // ------------------------------------------------------------

    // 8 data bits:
    // M bit = 0 means 8 data bits on STM32F3 USART
    USART1->CR1 &= ~USART_CR1_M;

    // No parity:
    // PCE = 0 disables parity control
    USART1->CR1 &= ~USART_CR1_PCE;

    // 1 stop bit:
    // STOP[1:0] = 00 means 1 stop bit
    USART1->CR2 &= ~USART_CR2_STOP;

    // Oversampling by 16:
    // OVER8 = 0
    USART1->CR1 &= ~USART_CR1_OVER8;

    // ------------------------------------------------------------
    // 10. Clear error flags if needed
    // ORE = overrun error
    // FE  = framing error
    // NE  = noise error
    // ------------------------------------------------------------
    USART1->ICR |= USART_ICR_ORECF;
    USART1->ICR |= USART_ICR_FECF;
    USART1->ICR |= USART_ICR_NCF;

    // ------------------------------------------------------------
    // 11. Enable transmitter and receiver
    // ------------------------------------------------------------
    USART1->CR1 |= USART_CR1_TE;
    USART1->CR1 |= USART_CR1_RE;

    // ------------------------------------------------------------
    // 12. Enable USART
    // ------------------------------------------------------------
    USART1->CR1 |= USART_CR1_UE;
}
