#ifndef UART_EE627_H
#define UART_EE627_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initialize UART0 at 9600 baud, 8-N-1 (no parity)
 *
 * Configures PA0 (RX), PA1 (TX), 16 MHz system clock (default PIOSC)
 * Must be called once before using UART_send().
 */
void UART_setup(void);

/**
 * @brief Send a single byte over UART0 (blocking)
 *
 * @param data Byte to transmit (e.g., 0x55 or 0xAA)
 * @return true if byte was sent successfully, false if UART busy
 */
bool UART_send(uint8_t data);

#endif /* UART_EE627_H */
