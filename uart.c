#include "uart.h"

#include <avr/io.h>
#include <avr/interrupt.h>

// Ring buffer storage
static volatile uint8_t rx_buffer[UART_RX_BUFFER_SIZE];
static volatile uint8_t rx_head = 0;
static volatile uint8_t rx_tail = 0;

static volatile uint8_t tx_buffer[UART_TX_BUFFER_SIZE];
static volatile uint8_t tx_head = 0;
static volatile uint8_t tx_tail = 0;

void uart_init(uint16_t ubrr) {
    UBRRH = (uint8_t)(ubrr >> 8);
    UBRRL = (uint8_t)ubrr;

    UCSRB =
        (1 << RXEN)  |
        (1 << TXEN)  |
        (1 << RXCIE);

    UCSRC =
        (1 << URSEL) |
        (1 << UCSZ1) |
        (1 << UCSZ0);
}

void uart_tx(char data) {
    uint8_t next =
        (tx_head + 1) % UART_TX_BUFFER_SIZE;

    while (next == tx_tail);

    tx_buffer[tx_head] = data;
    tx_head = next;

    UCSRB |= (1 << UDRIE);
}

void uart_tx_str(const char *str) {
    while (*str) {
        uart_tx(*str++);
    }
}

uint8_t uart_available(void) {
    return (rx_head != rx_tail);
}

char uart_rx(void) {
    while (rx_head == rx_tail);
    
    uint8_t data = rx_buffer[rx_tail];

    rx_tail = 
        (rx_tail + 1) % UART_RX_BUFFER_SIZE;

    return data;
}

ISR(USART_RXC_vect) {
    uint8_t data = UDR;

    uint8_t next =
        (rx_head + 1) % UART_RX_BUFFER_SIZE;

    if (next != rx_tail) {
        rx_buffer[rx_head] = data;
        rx_head = next;
    }
}

ISR(USART_UDRE_vect) {
    if (tx_head == tx_tail) {
        UCSRB &= ~(1 << UDRIE);

        return;
    }

    UDR = tx_buffer[tx_tail];

    tx_tail =
        (tx_tail + 1) % UART_TX_BUFFER_SIZE;
}
