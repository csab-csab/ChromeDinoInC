#include <avr/io.h>
#include "TYPE_ALIASES.h"

//buzzer vibrates. to get a 1000hz sound, it needs to go up and down 1000 times every second
//One full sound wave consists of two parts; one high, one low.

/*
    Register | What lives inside it
    TCCR1A   | "COM1A1, COM1A0 (pin toggle), WGM11, WGM10"
    TCCR1B   | "WGM13, WGM12 (CTC mode), CS12, CS11, CS10 (prescaler / start-stop)"
 */


//Use 16-bit timer (timer1); driving passive buzzer with exact square-wave audio frequencies0x00
//Instead of triggering an interrupt, we let timer 1 toggle physical output pin directly, this means we use 0 cpu cycles
//playing audio once configured
//This is because the timer is a separate circuit; it does not involve the cpu, other than initialising it
void buzzer_init(void) {

    //Sets arduino pin 9 as output for our timer1
    DDRB |= ( 1 << DDB1);

    //Controls what happens to pin 9 when timer value is reached
    //Here we set it to toggle mode by setting COM1A1 bit to 0 and COM1A0 to 1
    //Toggle mode will set pin 9 to the opposite of what it is. so when high it sets to low and vice versa when
    //our counter (TCNT1 register) reaches target in (OCR1A register)
    TCCR1A |= (1 << COM1A0);
    TCCR1A &= ~(1 << COM1A1);
}

void stop_tone(void) {
    //stop timer
    TCCR1B &= ~(1 << CS11);

    //Because Timer1's Output Compare pin (OC1A / Pin 9) takes over control
    //of the physical pin from PORTB for as long as COM1A0 is set to 1.
    //When we stop the timer clock (CS11 = 0),
    //the pin simply freezes in whatever state it was last in—which has a 50/50 chance of being HIGH (5V).
    //If we leave COM1A0 connected we cannot pull pin 9 to low because it will get ignored
    //So we clear it ;)
    TCCR1A &= ~(1 << COM1A0);

    //Set pin 9 (buzzer) off
    PORTB &= ~( 1 << PB1);
}

//The equivalent of tone()
//when timer reaches target, toggle mode sets pin9 (buzzer) to opposite of what it is
void play_tone(const u16 frequency) {

    //No divide by zero errors plus we don't need to make noise if 0
    if (frequency == 0) {
        stop_tone();
        return;
    }

    //Set toggle mode again before playing sound, to let timer take control of pin 9 (buzzer)
    TCCR1A |= (1 << COM1A0);

    //Because one full sound wave requires two flips (on and off), the timer has to match at twice the target frequency
    //we use a prescaler of 8 so we can fit into 16 bit register,
    //giving us the equation below which we store in compare value
    //32-bit literal (UL) so it doesn't overflow
    const u16 compare_value = (1000000UL/frequency)-1;

    //Write our counter target into target register
    OCR1A = compare_value;

    //Clear counter register (0 and anything is 0)
    TCNT1 &= 0x00;

    //Set CTC mode (this resets TCNT1 to 0 when timer reaches its target in OCR1A)
    TCCR1B &= ~(1 << WGM13);
    TCCR1B |= (1 << WGM12);
    TCCR1A &= ~(1 << WGM11);
    TCCR1A &= ~(1 << WGM10);

    //Set pre-scaler 8 and start timer
    TCCR1B &= ~(1 << CS12); //CS12 = 0
    TCCR1B |= (1 << CS11); //CS11 = 1
    TCCR1B &= ~(1 << CS10); //CS10 = 0
}

