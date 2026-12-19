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

struct counter {
    uint8_t counter_1;
    int8_t counter_2;
    uint16_t counter_3;
    int16_t counter_4;
    uint32_t counter_5;
    int32_t counter_6;
    uint64_t counter_7;
    int64_t counter_8;
    float counter_9;
    double counter_10;
};

struct counter counter;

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
        counter.counter_1++;
        counter.counter_2++;
        counter.counter_3++;
        counter.counter_4++;
        counter.counter_5++;
        counter.counter_6++;
        counter.counter_7++;
        counter.counter_8++;
        counter.counter_9 += 0.01f;
        counter.counter_10 += 0.02;

        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_1, counter.counter_1);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_2, counter.counter_2);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_3, counter.counter_3);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_4, counter.counter_4);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_5, counter.counter_5);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_6, counter.counter_6);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_7, counter.counter_7);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_8, counter.counter_8);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_9, counter.counter_9);
        HEX_LOGGER_SEND(test_logger, INFO, 0, counter_10, counter.counter_10);
        HEX_LOGGER_SEND(test_logger, DEBUG, 0, string_1, "This is test string 1");

        usleep(1000 * 100);
        GPIO_toggle(CONFIG_GPIO_LED_0);
    }
}
