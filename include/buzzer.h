
#ifndef CHROME_DINO_IN_C_BUZZER_H
#define CHROME_DINO_IN_C_BUZZER_H
#include "TYPE_ALIASES.h"

void buzzer_init(void);
void play_tone(u16 frequency);
void stop_tone(void);

#endif //CHROME_DINO_IN_C_BUZZER_H