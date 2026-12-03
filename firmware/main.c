
#include "stm32l432xx.h"
#include "dht11.h"
#include "usart.h"
#include <stdint.h>

// Limites ambientales del SEMS
#define TEMP_MIN  18U
#define TEMP_MAX  30U
#define HUM_MIN   30U
#define HUM_MAX   70U

#define LED_VERDE_PIN  3U
#define LED_ROJO_PIN   5U

static void SEMS_LED_Init(void)
{
    // Habilitar reloj GPIOB
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

    // Configurar PB3 y PB5 como salidas
    GPIOB->MODER &= ~(
        (3U << (LED_VERDE_PIN * 2U)) |
        (3U << (LED_ROJO_PIN * 2U))
    );

    GPIOB->MODER |= (
        (1U << (LED_VERDE_PIN * 2U)) |
        (1U << (LED_ROJO_PIN * 2U))
    );

    // Salidas push-pull
    GPIOB->OTYPER &= ~(
        (1U << LED_VERDE_PIN) |
        (1U << LED_ROJO_PIN)
    );

    // Sin resistencias pull-up ni pull-down
    GPIOB->PUPDR &= ~(
        (3U << (LED_VERDE_PIN * 2U)) |
        (3U << (LED_ROJO_PIN * 2U))
    );

    // Inicialmente ambos LED apagados
    GPIOB->BSRR =
        (1U << (LED_VERDE_PIN + 16U)) |
        (1U << (LED_ROJO_PIN + 16U));
}

static void SEMS_ActualizarLEDs(uint8_t alarma_activa)
{
    if (alarma_activa == 0U)
    {
        // Verde encendido, rojo apagado
        GPIOB->BSRR =
            (1U << LED_VERDE_PIN) |
            (1U << (LED_ROJO_PIN + 16U));
    }
    else
    {
        // Rojo encendido, verde apagado
        GPIOB->BSRR =
            (1U << LED_ROJO_PIN) |
            (1U << (LED_VERDE_PIN + 16U));
    }
}

// Convertir un numero entero a texto y transmitirlo
static void USART1_SendUInt(uint32_t numero)
{
    char buffer[10];
    uint8_t i = 0U;

    if (numero == 0U)
    {
        USART1_SendChar('0');
        return;
    }

    while (numero > 0U)
    {
        buffer[i++] = (char)('0' + (numero % 10U));
        numero /= 10U;
    }

    while (i > 0U)
    {
        USART1_SendChar(buffer[--i]);
    }
}

// Evaluar temperatura y humedad
static void SEMS_EvaluarAlarmas(
    uint8_t temperatura,
    uint8_t humedad)
{
    uint8_t alarma_activa = 0U;

    // Evaluacion de temperatura
    if (temperatura < TEMP_MIN)
    {
        USART1_SendString("ALERTA_TEMPERATURA_BAJA\r\n");
        alarma_activa = 1U;
    }
    else if (temperatura > TEMP_MAX)
    {
        USART1_SendString("ALERTA_TEMPERATURA_ALTA\r\n");
        alarma_activa = 1U;
    }

    // Evaluacion de humedad
    if (humedad < HUM_MIN)
    {
        USART1_SendString("ALERTA_HUMEDAD_BAJA\r\n");
        alarma_activa = 1U;
    }
    else if (humedad > HUM_MAX)
    {
        USART1_SendString("ALERTA_HUMEDAD_ALTA\r\n");
        alarma_activa = 1U;
    }

    // Si ninguna variable esta fuera de rango
        if (alarma_activa == 0U)
    {
        USART1_SendString("ESTADO_NORMAL\r\n");
    }

    SEMS_ActualizarLEDs(alarma_activa);
}

int main(void)
{
    uint8_t humedad = 0U;
    uint8_t temperatura = 0U;
    uint8_t lectura_correcta = 0U;

    uint32_t ultima_lectura;

    SystemCoreClockUpdate();

    // Inicializacion de perifericos
    TIM2_Microseconds_Init();
    DHT11_Init();
    USART1_Init();
    
    SEMS_LED_Init();

    USART1_SendString(
        "\r\nSEMS - MONITOREO AMBIENTAL\r\n"
    );

    USART1_SendString(
        "Sistema de alarmas iniciado\r\n"
    );

    USART1_SendString(
        "Limites: T=18-30 C | H=30-70 %\r\n\r\n"
    );

    // Permitir primera lectura inmediata
    ultima_lectura = TIM2->CNT - 2000000U;

    while (1)
    {
        // Intervalo de lectura: 2 segundos
        if ((uint32_t)(TIM2->CNT - ultima_lectura) >= 2000000U)
        {
            ultima_lectura = TIM2->CNT;

            lectura_correcta = DHT11_ReadData(
                &humedad,
                &temperatura
            );

            if (lectura_correcta == 1U)
            {
                // Mostrar mediciones
                USART1_SendString("Temperatura: ");
                USART1_SendUInt(temperatura);
                USART1_SendString(" C\r\n");

                USART1_SendString("Humedad: ");
                USART1_SendUInt(humedad);
                USART1_SendString(" %\r\n");

                // Evaluar limites y generar alarmas
                SEMS_EvaluarAlarmas(
                    temperatura,
                    humedad
                );
            }
            else
            {
                USART1_SendString(
                    "ERROR: lectura DHT11 o checksum\r\n"
                );
                // Apagar ambos LED mientras no haya una lectura válida
                GPIOB->BSRR =   
                    (1U << (LED_VERDE_PIN + 16U)) |
                    (1U << (LED_ROJO_PIN + 16U));
            }

            USART1_SendString("--------------------------\r\n");
        }
    }
}
