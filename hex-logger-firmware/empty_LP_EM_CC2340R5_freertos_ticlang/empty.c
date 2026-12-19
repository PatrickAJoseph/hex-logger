#include <unistd.h>
#include <stdint.h>
#include <stddef.h>

/* Driver Header files */
#include <ti/drivers/GPIO.h>
#include <ti/drivers/UART2.h>

/* Driver configuration */
#include "ti_drivers_config.h"
#include "hex_logger.h"

UART2_Handle uartHandle;
UART2_Params uartParams;

HEX_LOGGER_FILE_MARKER(0);

void uart_send(uint8_t* data, size_t size)
{
    UART2_write(uartHandle, (void*)data, size, NULL);
}

/* Hex logger handle. */
HEX_LOGGER_DEFINE(test_logger, uart_send);

/*
 *  ======== mainThread ========
 */
void *mainThread(void *arg0)
{
    /* 1 second delay */
    uint32_t time = 1;
    uint8_t counter = 0;

    /* Call driver init functions */
    GPIO_init();

    /* Configure the LED pin */
    GPIO_setConfig(CONFIG_GPIO_LED_0, GPIO_CFG_OUT_STD | GPIO_CFG_OUT_LOW);

    /* Turn on user LED */
    GPIO_write(CONFIG_GPIO_LED_0, CONFIG_GPIO_LED_ON);

    UART2_Params_init(&uartParams);

    uartParams.baudRate = 3000000;

    uartHandle = UART2_open(0, &uartParams);

    while (1)
    {
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_1, counter);
        counter++;
        sleep(time);
        GPIO_toggle(CONFIG_GPIO_LED_0);
    }
}
