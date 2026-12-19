#include <avr/io.h>
#include <avr/interrupt.h>
#include "TYPE_ALIASES.h"

/*ATmega328p runs at 16mhz per second. (16, 000, 000 ticks per second) so 16,000,000 * 0.001s = 16,000 ticks per ms.
 * To fit it into 255 (8-bit number that our timer TCNT 0 Register can hold)
 * we use prescaler of 64 (16,000 / 64 = 250 so it fits). Timer starts from 0 to 249.
 * Triggers interrupt on tick 249; interrupt every ms.*/


//Static so other C files cant modify time_millis
//Volatile to prevent CPU caching
static volatile ul time_millis = 0;

//Interrupt Service Routine
ISR(TIMER0_COMPA_vect) {
    time_millis++;
}

//Initialise timer registers for get_millis()
void timer0_init(void) {
    //TCCR0A Timer/Counter Control register, selects counting mode
    //Set WGM01 bit to 1 to enable CTC (Clear timer on compare match) mode and Set WGM00 bit to 0 to enable CTC mode
    TCCR0A |= (1 << WGM01);
    TCCR0A &= ~(1 << WGM00);

    //TCCR0B Timer/Counter Control register b, selects prescaler and starts timer
    //CS02 = 0, CS01 = 1, CS00 = 1 for 64 prescaler
    TCCR0B |= (1 << CS00);
    TCCR0B |= (1 << CS01);
    TCCR0B &= ~(1 << CS02);

    //OCR0A Output compare register, value our timer gets compared against (aka max-value)
    OCR0A = 249;

    //TIMSK0 Timer Interrupt Mask Register 0: Enables timer interrupt
    TIMSK0 |= (1 << OCIE0A);

    //Initialise actual counter register as 0
    TCNT0 = 0;

    //Enable CPU global interrupt switch
    sei();
}

ul get_millis(void) {

    //disable interrupts while reading register to prevent torn reads
    cli();
    ul timer_millis_lcl = time_millis;
    //re-enable interrupts
    sei();

    return timer_millis_lcl;
}
