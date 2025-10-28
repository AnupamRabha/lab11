#include "uart_ee627.h"

// =====================================================
// 1. Manual Base Addresses (from TM4C123GH6PM datasheet)
// =====================================================
#define SYSCTL_RCGCUART   (*((volatile uint32_t *)0x400FE618))
#define SYSCTL_RCGCGPIO   (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_PRUART     (*((volatile uint32_t *)0x400FEA18))
#define SYSCTL_PRGPIO     (*((volatile uint32_t *)0x400FEA08))

#define GPIO_PORTA_AFSEL  (*((volatile uint32_t *)0x40004420))
#define GPIO_PORTA_PCTL   (*((volatile uint32_t *)0x4000452C))
#define GPIO_PORTA_DEN    (*((volatile uint32_t *)0x4000451C))
#define GPIO_PORTA_DIR    (*((volatile uint32_t *)0x40004400))

#define UART0_CTL         (*((volatile uint32_t *)0x4000C030))
#define UART0_IBRD        (*((volatile uint32_t *)0x4000C024))
#define UART0_FBRD        (*((volatile uint32_t *)0x4000C028))
#define UART0_LCRH        (*((volatile uint32_t *)0x4000C02C))
#define UART0_CC          (*((volatile uint32_t *)0x4000CFC8))
#define UART0_FR          (*((volatile uint32_t *)0x4000C018))
#define UART0_DR          (*((volatile uint32_t *)0x4000C000))

// =====================================================
// 2. UART_setup() — Manual Register Configuration
// =====================================================
void UART_setup(void)
{
    // --- Enable UART0 and GPIOA clocks ---
    SYSCTL_RCGCUART |= 0x01;      // UART0
    SYSCTL_RCGCGPIO |= 0x01;      // Port A

    // Wait for peripherals to be ready (optional but safe)
    while ((SYSCTL_PRUART & 0x01) == 0) { }
    while ((SYSCTL_PRGPIO & 0x01) == 0) { }

    // --- Configure PA0 (RX), PA1 (TX) as UART ---
    GPIO_PORTA_AFSEL |= 0x03;     // PA0, PA1 = alternate function
    GPIO_PORTA_PCTL  &= ~0xFF;    // Clear PMCx for PA0/PA1
    GPIO_PORTA_PCTL  |= 0x11;     // PA0=1 (U0Rx), PA1=1 (U0Tx)
    GPIO_PORTA_DEN   |= 0x03;     // Enable digital on PA0, PA1
    GPIO_PORTA_DIR   |= 0x02;     // PA1 output (TX), PA0 input (RX)

    // --- Disable UART before config ---
    UART0_CTL = 0;

    // --- Baud rate: 9600 @ 16 MHz ---
    // Divisor = 16,000,000 / (16 * 9600) = 104.1667
    // IBRD = 104, FBRD = 0.1667 * 64 + 0.5 ≈ 11
    UART0_IBRD = 104;
    UART0_FBRD = 11;

    // --- 8-N-1, FIFO enabled ---
    UART0_LCRH = 0x70;  // 0b01110000 → WLEN=8, FEN=1, STP2=0, EPS=0, PEN=0

    // --- Use system clock (PIOSC = 16 MHz) ---
    UART0_CC = 0x0;     // 0x0 = PIOSC, 0x5 = PLL

    // --- Enable UART, TX, RX ---
    UART0_CTL = 0x301;  // 0x301 = UARTEN=1, TXE=1, RXE=1
}

// =====================================================
// 3. UART_send() — Blocking send
// =====================================================
bool UART_send(uint8_t data)
{
    // Wait until TX FIFO not full (TXFF == 0)
    while (UART0_FR & (1 << 5)) { }  // Bit 5 = TXFF

    UART0_DR = data;
    return true;
}
