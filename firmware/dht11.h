
#ifndef DHT11_H
#define DHT11_H

#include "stm32l432xx.h"
#include <stdint.h>

#define DHT11_PIN 4U

void TIM2_Microseconds_Init(void);
void DHT11_Init(void);

uint8_t DHT11_Start(void);

uint8_t DHT11_ReadData(
    uint8_t *humedad,
    uint8_t *temperatura
);

#endif
