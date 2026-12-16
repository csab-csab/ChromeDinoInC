#include <avr/io.h>
#include <avr/interrupt.h>
#include "TYPE_ALIASES.h"

//Static so other C files cant modify time_millis
//Volatile to prevent CPU caching
static volatile ul time_millis = 0;

ISR(TIMER0_COMPA_vect) {
    time_millis++;
}

//Initialise timer registers for get_millis()
void timer0_init(void) {
    //TCCR0A Timer/Counter Control register, selects counting mode
    //Set WGM01 bit to 1 to enable CTC mode and Set WGM00 bit to 0 to enable CTC mode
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
