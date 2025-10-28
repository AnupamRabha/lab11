#include "uart_ee627.h"
#include <stdint.h>

int main(void)
{
    UART_setup();

    uint8_t pattern = 0x55;
    while (1)
    {
        UART_send(pattern);
        pattern = (pattern == 0x55) ? 0xAA : 0x55;

        // ~1 sec delay at 16 MHz
        volatile uint32_t i;
        for (i = 0; i < 1600000; i++) { }
    }
}
