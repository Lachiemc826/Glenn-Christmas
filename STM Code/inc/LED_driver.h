#ifndef LED_H
#define LED_H

#include <stdint.h>

void LED_Init(void);
void LED_On(uint8_t pin);
void LED_Off(uint8_t pin);
void LED_Toggle(uint8_t pin);

#endif
