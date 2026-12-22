#include <stddef.h>

#include "buzzer.h"
#include "notes.h"
#include "time.h"
//Whether a song is currently playing or not
static int is_playing = 0;
//index of our current note in the song
static size_t note_index = 0;

//1 is the duration of on time
//2 is the duration of off time
static int duration_index = 1;

//How long the current note lasts
static ul current_duration = 0;
//the get_mills() value when the note started playing
static ul last_note_time = 0;

//pointer to current song
//this needs to be const as it prevents overwriting the actual song contents while allowing setting pointer to
//different song
static const int (*current_song)[3] = NULL;
static size_t current_song_len = 0;


//Songs
//Each row is a single note with 3 integers:
//Column [0]: Frequency in Hz (via macros like D3, Db3, E3 defined in notes.h).
//Column [1]: Note duration in milliseconds (how long the tone plays — here, 136 ms).
//Column [2]: Silence duration between notes in milliseconds (how long to stay silent before the next note).
static const int intro_song[8][3] = {
    {D3, 68, 0},
    {Db3, 68, 0},
    {E3, 68, 0},
    {F3, 68, 0},
    {Fb3, 68, 0},
    {G3, 68, 0},
    {Gb3, 68, 0},
    {A3, 68, 0},
};


void music_init(void) {
    buzzer_init();
}


//Initialises necessary variables and plays first note
static void start_song(const int notes[][3], size_t len) {
    //Set pointer to our current song
    current_song = notes;
    //assign length
    current_song_len = len;

    //initialise
    note_index = 0;
    duration_index = 1;
    current_duration = notes[note_index][duration_index];

    //play
    last_note_time = get_millis();
    play_tone((u16)notes[0][0]);
    is_playing = 1;
}

//Call this every frame update, and it automatically handles playing each note of the song
//using get_millis() and duration between notes and their respective on and off times
void update_song() {

    if (!is_playing) {
        return;
    }

    current_duration = current_song[note_index][duration_index];

    if (get_millis()-last_note_time >= current_duration){

        last_note_time = get_millis();

        //if noise time is up
        if (duration_index == 1) {
            duration_index++;
        }
        //if silent time is up
        else {
            duration_index = 1;
            note_index++;
        }

        //if we reached the end of song
        if (note_index >= current_song_len) {
            stop_tone();
            is_playing = 0;
            return;
        }

        //Actually plays tone if not silent time, otherwise it stops it.
        if (duration_index == 1) {
            play_tone((u16)current_song[note_index][0]);
        }
        else {
            stop_tone();
        }
    }
}

void play_intro_song(void) {
    size_t length = sizeof(intro_song)/sizeof(intro_song[0]);
    start_song(intro_song, length);
}

