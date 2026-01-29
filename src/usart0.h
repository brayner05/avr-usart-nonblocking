#ifndef USART0_H_
#define USART0_H_
#include <stdint.h>

// USART0 Error Types:
#define USART0_E_NODATA ((int) (-1))

extern void usart0_init(uint32_t baud_rate);
extern int usart0_getchar_nb(void);
extern void usart0_putchar_nb(uint8_t data);

#endif