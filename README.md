# SEMS — Sistema de Monitoreo Ambiental

Sistema embebido para la adquisición y supervisión de temperatura y humedad relativa mediante un sensor DHT11 y una tarjeta **NUCLEO-L432KC (STM32L432KC)**.

El firmware se desarrolló en lenguaje C utilizando CMSIS y acceso directo a registros del microcontrolador. El sistema evalúa las mediciones frente a umbrales configurados, indica el estado mediante LEDs y transmite los datos al computador por comunicación serial USART1/UART. La implementación funciona sin Linux, sin Milk-V Duo S y sin RTOS.

## Contenido del proyecto

| Recurso | Descripción | Enlace |
|---|---|---|
| Presentación | Diapositivas de sustentación del proyecto SEMS | [Presentación SEMS](docs/Presentacion_SEMS_Sustentacion.pptx) |
| Documentación | Documento técnico y de sustentación del proyecto | [Documentación SEMS](docs/SEMS_Documento_Sustentacion.docx) |
| Firmware | Código fuente del firmware STM32L432KC | **[Agregar URL del repositorio de firmware](PEGAR_URL_DEL_REPOSITORIO_FIRMWARE)** |

> **Antes de publicar:** coloca los archivos de presentación y documentación dentro de la carpeta `docs/`. Reemplaza `PEGAR_URL_DEL_REPOSITORIO_FIRMWARE` por la URL real del repositorio donde está alojado el firmware. No se debe usar el repositorio de referencia como si fuera el repositorio de tu implementación.

## Características principales

- Microcontrolador: STM32L432KC en tarjeta NUCLEO-L432KC.
- Sensor: DHT11 para temperatura y humedad relativa.
- Lenguaje: C.
- Interfaz de bajo nivel: CMSIS y acceso directo a registros.
- Temporización: TIM2 como contador libre de 32 bits, configurado para una resolución de 1 µs.
- Comunicación: USART1 en modo asíncrono, aproximadamente 115200 baudios.
- Indicadores: LED verde para estado normal y LED rojo para alarma.
- Entorno de desarrollo: Visual Studio Code y PlatformIO en Windows.
- Arquitectura: bare-metal, secuencial, sin Linux y sin RTOS.

## Asignación de pines

| Pin del STM32 | Función |
|---|---|
| PB4 | Línea DATA del DHT11 |
| PB3 | LED verde |
| PB5 | LED rojo externo |
| PA9 | USART1_TX hacia el adaptador USB-UART |
| PA10 | USART1_RX desde el adaptador USB-UART |
| GND | Referencia común |

La conexión serial se realiza de forma cruzada: PA9 (TX) del STM32 hacia RXD del adaptador USB-UART, y PA10 (RX) hacia TXD. Se utiliza nivel lógico de 3.3 V.

## Umbrales de alarma

| Variable | Rango normal | Condición de alarma |
|---|---:|---|
| Temperatura | 18 °C a 30 °C | Menor que 18 °C o mayor que 30 °C |
| Humedad relativa | 30 % a 70 % | Menor que 30 % o mayor que 70 % |

Los límites son inclusivos: una lectura de 18 °C, 30 °C, 30 % o 70 % se considera dentro del rango normal para la variable correspondiente.

## Funcionamiento general

1. TIM2 proporciona la referencia temporal para medir los pulsos del DHT11 y programar las adquisiciones periódicas.
2. El STM32 inicia la comunicación con el DHT11 y recibe una trama de 40 bits (cinco bytes).
3. Se verifica el checksum antes de aceptar los datos.
4. Se comparan temperatura y humedad con los umbrales establecidos.
5. Se actualizan los LEDs según el estado detectado.
6. Se transmiten las mediciones y los mensajes de estado al computador mediante USART1.

El firmware ejecuta las funciones de forma secuencial. Las esperas del protocolo DHT11 y la transmisión serial son bloqueantes; TIM2 continúa contando por hardware durante esas esperas. El periodo de adquisición es de aproximadamente 2 segundos y puede ser ligeramente mayor por el tiempo de ejecución de las operaciones.

## Evidencia y pruebas

Se realizaron pruebas de operación normal con una lectura observada de 29 °C y 64 %, con mensaje `ESTADO_NORMAL` y LED verde encendido. También se probaron condiciones de alarma mediante entradas controladas para temperatura baja, temperatura alta, humedad baja, humedad alta y dos alarmas en una misma evaluación.

Las pruebas de igualdad exacta con los umbrales deben identificarse como verificaciones esperadas a partir de la lógica, salvo que se adjunte evidencia de su ejecución.

## Estructura sugerida del repositorio

```text
SEMS/
├── README.md
├── docs/
│   ├── Presentacion_SEMS_Sustentacion.pptx
│   └── SEMS_Documento_Sustentacion.docx
└── firmware/
    └── Enlace al repositorio independiente del firmware
```

Si el firmware se mantiene en un repositorio independiente, conserva el enlace en la tabla de recursos de este README. Si decides incorporarlo a este mismo repositorio, reemplaza la referencia externa por la carpeta `firmware/` y agrega allí el código fuente y los archivos de configuración de PlatformIO.

## Repositorio de referencia

El siguiente proyecto se consultó como referencia inicial de arquitectura, pero **no corresponde al repositorio de la implementación SEMS adaptada y desarrollada para esta entrega**:

- [Smart Environmental Monitoring System — repositorio de referencia](https://github.com/anhenaobe/smart-environmental-monitoring-system)

La implementación de este proyecto se adaptó para ejecutar directamente en el STM32L432KC y transmitir los datos a un computador con Windows, sin depender de Linux ni de la tarjeta Milk-V Duo S.

## Herramientas

- [PlatformIO](https://platformio.org/)
- [Documentación de la placa NUCLEO-L432KC](https://docs.platformio.org/en/latest/boards/ststm32/nucleo_l432kc.html)
- [CMSIS](https://arm-software.github.io/CMSIS_5/)
- [STMicroelectronics](https://www.st.com/)

## Créditos

Proyecto académico de sistemas embebidos. Completar aquí los nombres de los integrantes y sus contribuciones antes de publicar el repositorio.
