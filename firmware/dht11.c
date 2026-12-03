
#include "dht11.h"

void TIM2_Microseconds_Init(void)
{
    // Habilitar reloj de TIM2
    RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN;

    // Detener temporizador
    TIM2->CR1 &= ~TIM_CR1_CEN;

    // Configurar contador a 1 MHz
    TIM2->PSC = 3U;

    // Contador de 32 bits
    TIM2->ARR = 0xFFFFFFFFU;

    // Reiniciar contador y aplicar configuración
    TIM2->CNT = 0U;
    TIM2->EGR = TIM_EGR_UG;

    // Deshabilitar interrupciones
    TIM2->DIER = 0U;

    // Limpiar bandera de actualización
    TIM2->SR = 0U;

    // Iniciar temporizador
    TIM2->CR1 |= TIM_CR1_CEN;
}

void DHT11_Init(void)
{
    // Habilitar reloj de GPIOB
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

    // PB4 como salida inicialmente
    GPIOB->MODER &= ~(3U << (DHT11_PIN * 2U));
    GPIOB->MODER |=  (1U << (DHT11_PIN * 2U));

    // Configurar salida open-drain
    GPIOB->OTYPER |= (1U << DHT11_PIN);

    // Sin pull-up interno
    GPIOB->PUPDR &= ~(3U << (DHT11_PIN * 2U));

    // Liberar la línea DATA
    GPIOB->BSRR = (1U << DHT11_PIN);
}

// Cambiar PB4 a salida
static void DHT11_SetOutput(void)
{
    GPIOB->MODER &= ~(3U << (DHT11_PIN * 2U));
    GPIOB->MODER |=  (1U << (DHT11_PIN * 2U));
}

// Cambiar PB4 a entrada
static void DHT11_SetInput(void)
{
    GPIOB->MODER &= ~(3U << (DHT11_PIN * 2U));
}

// Espera medida mediante TIM2
static void DHT11_WaitUs(uint32_t us)
{
    uint32_t inicio = TIM2->CNT;

    while ((uint32_t)(TIM2->CNT - inicio) < us)
    {
    }
}

// Esperar un nivel lógico con tiempo máximo
static uint8_t DHT11_WaitLevel(uint8_t level, uint32_t timeout)
{
    uint32_t inicio = TIM2->CNT;

    while (((GPIOB->IDR >> DHT11_PIN) & 1U) != level)
    {
        if ((uint32_t)(TIM2->CNT - inicio) >= timeout)
        {
            return 0U;
        }
    }

    return 1U;
}

// Iniciar comunicación y comprobar respuesta
uint8_t DHT11_Start(void)
{
    
    // Configurar PB4 como salida
    DHT11_SetOutput();

    // Enviar señal de inicio
    GPIOB->BSRR = (1U << (DHT11_PIN + 16U));

    // Mantener nivel bajo durante 18 ms
    DHT11_WaitUs(18000U);

    // Liberar línea
    GPIOB->BSRR = (1U << DHT11_PIN);

    // Esperar 30 us
    DHT11_WaitUs(30U);

    // Configurar PB4 como entrada
    DHT11_SetInput();

    // Respuesta del sensor: bajo
    if (!DHT11_WaitLevel(0U, 100U))
        return 0U;

    // Respuesta del sensor: alto
    if (!DHT11_WaitLevel(1U, 100U))
        return 0U;

    // Inicio de transmisión: bajo
    if (!DHT11_WaitLevel(0U, 100U))
        return 0U;

    return 1U;
}

/* Leer un bit del DHT11 */
static uint8_t DHT11_ReadBit(uint8_t *bit)
{
    uint32_t inicio;
    uint32_t duracion;

    // Esperar que DATA pase a nivel alto
    if (!DHT11_WaitLevel(1U, 100U))
        return 0U;

    // Medir duración del nivel alto
    inicio = TIM2->CNT;

    // Esperar que DATA vuelva a nivel bajo
    if (!DHT11_WaitLevel(0U, 100U))
        return 0U;

    duracion = TIM2->CNT - inicio;

    // Distinguir entre 0 y 1
    *bit = (duracion > 40U) ? 1U : 0U;

    return 1U;
}

/* Leer un byte: 8 bits */
static uint8_t DHT11_ReadByte(uint8_t *dato)
{
    uint8_t bit;
    uint8_t valor = 0U;

    for (uint8_t i = 0U; i < 8U; i++)
    {
        if (!DHT11_ReadBit(&bit))
            return 0U;

        valor <<= 1;
        valor |= bit;
    }

    *dato = valor;

    return 1U;
}

/* Leer y validar los datos del sensor */
uint8_t DHT11_ReadData(
    uint8_t *humedad,
    uint8_t *temperatura)
{
    uint8_t datos[5];

    // Iniciar comunicación
    if (!DHT11_Start())
        return 0U;

    // Recibir los cinco bytes
    for (uint8_t i = 0U; i < 5U; i++)
    {
        if (!DHT11_ReadByte(&datos[i]))
            return 0U;
    }

    // Comprobar checksum
    uint8_t checksum =
        (uint8_t)(datos[0] + datos[1] +
                  datos[2] + datos[3]);

    if (checksum != datos[4])
        return 0U;

    // Entregar valores enteros
    *humedad = datos[0];
    *temperatura = datos[2];

    return 1U;
}

