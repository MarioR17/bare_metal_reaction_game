#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#define F_CPU 16000000UL

ISR(INT0_vect)
{
        _delay_ms(5);

        if (!(PIND & (1 << 2))) {
                // Toggle Pin 9 on interrupt
                PORTB ^= (1 << PB1);
        }

        EIFR |= (1 << INTF0);
}

int main(void)
{
        // Set Pin 8 and Pin 9 to output
        DDRB |= (1 << PB0) | (1 << PB1);

        // Pin 2 Input with pull up ({0, 1})
        DDRD &= ~(1 << PD2);
        PORTD |= (1 << PD2);

        // Interrupt on falling edge (ISC01=1, ISC00=0)
        EICRA |= (1 << ISC01);
        EICRA &= ~(1 << ISC00);

        // Enable INT0
        EIMSK |= (1 << INT0);

        sei();

        while (1) {
                PORTB |= (1 << PB0);
                _delay_ms(3000);

                PORTB &= ~(1 << PB0);
                _delay_ms(3000);
        }

        return 0;
}
