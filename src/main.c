#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <util/delay.h>
#include <stdbool.h>

#define USART0_BAUD_RATE 9600

// USART0 Buffer config:
#define USART0_RX_BUFFER_SIZE 64
#define USART0_TX_BUFFER_SIZE 64

// USART0 Error Types:
#define USART0_E_NODATA ((int) (-1))

typedef struct {
    volatile uint8_t *raw_buffer;
    volatile uint8_t head;
    volatile uint8_t tail;
    volatile uint8_t size;
} USART_Buffer;

static USART_Buffer usart0_rx_buffer;
static USART_Buffer usart0_tx_buffer;

inline static void usart0_init_buffer(USART_Buffer *buffer, volatile uint8_t *buffer_memory, uint8_t size) {
    buffer->raw_buffer = buffer_memory;
    buffer->size = size;
    buffer->head = 0;
    buffer->tail = 0;
}

inline static void usart0_buffer_write(USART_Buffer *buffer, uint8_t data) {
    buffer->raw_buffer[buffer->head] = data;
    buffer->head = (buffer->head + 1) % buffer->size;
}

inline static uint8_t usart0_buffer_read(USART_Buffer *buffer) {
    uint8_t data = buffer->raw_buffer[buffer->tail];
    if (buffer->tail != buffer->head)
        buffer->tail = (buffer->tail + 1) % buffer->size;

    return data;
}

inline static bool usart0_buffer_empty(USART_Buffer *buffer) {
    return buffer->head == buffer->tail;
}

ISR(USART_RX_vect) {
    uint8_t data = UDR0;
    usart0_buffer_write(&usart0_rx_buffer, data);
}

ISR(USART_UDRE_vect) {
    if (usart0_buffer_empty(&usart0_tx_buffer)) {
        uint8_t data = usart0_buffer_read(&usart0_tx_buffer);
        UDR0 = data;
        UCSR0B &= ~_BV(UDRIE0);
    }
}

static void usart0_init(uint32_t baud_rate) {
    static volatile uint8_t usart0_rx_raw_buffer[USART0_RX_BUFFER_SIZE];
    static volatile uint8_t usart0_tx_raw_buffer[USART0_TX_BUFFER_SIZE];

    // Set BAUD Rate:
    UBRR0 = F_CPU / (16 * baud_rate) - 1;

    // Enable RX, enable TX, enable Receive Complete Interrupt:
    UCSR0B |= _BV(RXEN0) | _BV(TXEN0) | _BV(RXCIE0);

    // Set 8-bit chars:
    UCSR0C |= (3 << UCSZ00); 

    // Initialize USART buffers:
    usart0_init_buffer(&usart0_rx_buffer, usart0_rx_raw_buffer, USART0_RX_BUFFER_SIZE);
    usart0_init_buffer(&usart0_tx_buffer, usart0_tx_raw_buffer, USART0_TX_BUFFER_SIZE);
}

static int usart0_getchar_nb(void) {
    if (usart0_buffer_empty(&usart0_rx_buffer))
        return USART0_E_NODATA;
    
    uint8_t data = usart0_buffer_read(&usart0_rx_buffer);
    return data;
}

static void usart_putchar_nb(uint8_t ch) {
    usart0_buffer_write(&usart0_tx_buffer, ch);
    UCSR0B |= _BV(UDRIE0);

    if (ch == '\r') {
        usart0_buffer_write(&usart0_tx_buffer, '\n');
        UCSR0B |= _BV(UDRIE0);
    }
}

int main(void) {
    sei();
    usart0_init(USART0_BAUD_RATE);
    while (1) {
        int data;
        if ((data = usart0_getchar_nb()) != USART0_E_NODATA)
            usart_putchar_nb(data);
    }
}