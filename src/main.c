#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "usart0.h"

#define USART0_BAUD_RATE 9600

int main(void) {
    sei();
    usart0_init(USART0_BAUD_RATE);
    while (1) {
        int data;
        if ((data = usart0_getchar_nb()) != USART0_E_NODATA)
            usart0_putchar_nb(data);
    }
}