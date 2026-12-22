#ifndef CHROME_DINO_IN_C_MUSIC_H
#define CHROME_DINO_IN_C_MUSIC_H
#include <stddef.h>

//only need non-static (functions used by other scripts in header)
void music_init(void);
void update_song();
void play_intro_song(void);
void last_christmas(void);
#endif //CHROME_DINO_IN_C_MUSIC_H