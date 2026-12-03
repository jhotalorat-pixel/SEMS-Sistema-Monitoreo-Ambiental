
#include "usart.h"

void USART1_Init(void)
{
    // 1. Habilitar reloj de GPIOA
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;

    // 2. Habilitar reloj de USART1
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // 3. PA9 y PA10 como función alternativa
    GPIOA->MODER &= ~((3U << (9U * 2U)) |
                      (3U << (10U * 2U)));

    GPIOA->MODER |=  ((2U << (9U * 2U)) |
                      (2U << (10U * 2U)));

    // 4. Configurar función alternativa AF7
    GPIOA->AFR[1] &= ~((0xFU << 4U) |
                       (0xFU << 8U));

    GPIOA->AFR[1] |=  ((7U << 4U) |
                       (7U << 8U));

    // 5. Salidas push-pull
    GPIOA->OTYPER &= ~((1U << 9U) |
                       (1U << 10U));

    // 6. Sin resistencias internas
    GPIOA->PUPDR &= ~((3U << 18U) |
                      (3U << 20U));

    // 7. Deshabilitar USART durante configuración
    USART1->CR1 &= ~USART_CR1_UE;

    // 8. Configurar baud rate: 115200
    USART1->BRR = 35U;

    // 9. Configurar transmisión y recepción
    // 8 bits, sin paridad, 1 bit de parada
    USART1->CR1 = USART_CR1_TE | USART_CR1_RE;

    USART1->CR2 = 0U;
    USART1->CR3 = 0U;

    // 10. Habilitar USART1
    USART1->CR1 |= USART_CR1_UE;
}

// Transmitir un carácter
void USART1_SendChar(char caracter)
{
    // Esperar hasta que el registro de transmisión esté vacío
    while (!(USART1->ISR & (1U << USART_ISR_TXE_Pos)))
    {
    }

    // Escribir el carácter en el registro de transmisión
    USART1->TDR = (uint8_t)caracter;
}

// Transmitir una cadena
void USART1_SendString(const char *texto)
{
    while (*texto != '\0')
    {
        USART1_SendChar(*texto);
        texto++;
    }

    // Esperar a que termine la transmisión
    while (!(USART1->ISR & USART_ISR_TC))
    {
    }
}
