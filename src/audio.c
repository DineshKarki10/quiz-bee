// audio.c
#include "audio.h"
#include <stdlib.h>

mpg123_handle *mh = NULL;
ao_device *dev = NULL;

void init_audio()
{
    mpg123_init();               // Initialize MP3 decoder
    ao_initialize();             // Setup audio output
    mh = mpg123_new(NULL, NULL); // Create decoder instance
}

void play_file(const char *filename)
{
    long rate;    // Sample rate (e.g., 44100 Hz)
    int channels; // Stereo (2) or Mono (1)
    int encoding; // Bit depth (e.g., 16-bit)

    mpg123_open(mh, filename);
    mpg123_getformat(mh, &rate, &channels, &encoding);

    ao_sample_format format = {
        .bits = mpg123_encsize(encoding) * 8, // Convert to bits
        .rate = rate,
        .channels = channels,
        .byte_format = AO_FMT_NATIVE};

    dev = ao_open_live(ao_default_driver_id(), &format, NULL);

    // Decode and play in chunks
    unsigned char buffer[4096];
    size_t done;
    while (mpg123_read(mh, buffer, sizeof(buffer), &done) == MPG123_OK)
    {
        ao_play(dev, (char *)buffer, done);
    }
}