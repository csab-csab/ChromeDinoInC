#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

#include "TYPE_ALIASES.h"
#include "time.h"
#include "buzzer.h"

//time between frame updates in milliseconds
static const ul frame_delay = 33;
static ul last_frame_time = 0;

//LED blink test for non-blocking timer
static ul last_toggle = 0;

static void init(void) {
    //we will use the built-in LED to check when the button is on
    DDRB|= (1 << DDB5);

    //configure Data Direction register 6 (arduino maps pin 6 to this, to read mode (0))
    //this is used to read the jump button input
    DDRD &= ~(1 << DDD6);

    timer0_init();
    buzzer_init();
}

//static to prevent other .c files from being able to access
static int button_state(void) {
    //Reads the value of the 6th bit of PIND (as this contains the reading from pin 6 on arduino)
    //this statement ensures that if this bit is 0 buttonState != 0, otherwise its 1
    //we do this because
    return (PIND & (1 << PIND6)) != 0;
}

int main(void) {
    init();

    while (1) {

        if (button_state() == 1) {
            PORTB |= (1 << PORTB5);

        }
        else if (button_state() == 0 ) {
            // PORTB &= ~(1 << PORTB5);
        }

        //30fps(33ms frame_delay) game loop
        if (get_millis()-last_frame_time >= frame_delay) {
            last_frame_time = get_millis();

            //flash led on and off
            if (get_millis()-last_toggle > 500) {
                last_toggle = get_millis();
                PORTB ^= (1 << PORTB5);
                play_tone(1000);
            }
            else {
                stop_tone();
            }

        }


    }
}
