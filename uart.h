#ifndef UART_H
#define UART_H

#include <stdint.h>

// Макрос для розрахунку UBRR
#define UART_BAUDRATE(baud) ((F_CPU / (16UL * (baud))) - 1)

void uart_init(uint16_t ubrr);
void uart_tx(char data);
void uart_tx_str(const char *str);
uint8_t uart_available(void);
char uart_rx(void);

#define UART_RX_BUFFER_SIZE 64
#define UART_TX_BUFFER_SIZE 64

#endif
