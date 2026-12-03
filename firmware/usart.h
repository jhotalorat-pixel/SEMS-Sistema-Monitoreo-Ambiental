
#ifndef USART_H
#define USART_H

#include "stm32l432xx.h"
#include <stdint.h>

void USART1_Init(void);
void USART1_SendChar(char caracter);
void USART1_SendString(const char *texto);

#endif
