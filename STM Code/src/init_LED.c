#include <stdint.h>
#include "stm32f303xc.h"

// LED pins on STM32F3Discovery
#define LED_START_PIN   8
#define LED_END_PIN     15

void LED_Init(void)
{
    /*
     * Enable GPIOE clock.
     * LEDs PE8-PE15 are on GPIOE.
     */
    RCC->AHBENR |= RCC_AHBENR_GPIOEEN;

    /*
     * Set PE8-PE15 as general purpose output mode.
     * Each pin has 2 MODER bits:
     *
     * 00 = input
     * 01 = output
     * 10 = alternate function
     * 11 = analog
     */
    for (uint8_t pin = LED_START_PIN; pin <= LED_END_PIN; pin++)
    {
        GPIOE->MODER &= ~(3U << (pin * 2));   // Clear mode bits
        GPIOE->MODER |=  (1U << (pin * 2));   // Set as output
    }
}

void LED_On(uint8_t pin)
{
    if (pin < LED_START_PIN || pin > LED_END_PIN)
    {
        return;
    }

    GPIOE->BSRR = (1U << pin);
}

void LED_Off(uint8_t pin)
{
    if (pin < LED_START_PIN || pin > LED_END_PIN)
    {
        return;
    }

    GPIOE->BSRR = (1U << (pin + 16));
}

void LED_Toggle(uint8_t pin)
{
    if (pin < LED_START_PIN || pin > LED_END_PIN)
    {
        return;
    }

    GPIOE->ODR ^= (1U << pin);
}
