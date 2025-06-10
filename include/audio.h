// The codes for audio.h
#pragma once
#include <ao/ao.h>  // This is audio output library
#include <mpg123.h> // MP3 decoding library

// Global audio handles
extern mpg123_handle *mh;
extern ao_device *dev;

void init_audio();                    // Initialize the libraries
void play_file(const char *filename); // Play single file
void cleanup_audio();                 // Release resources