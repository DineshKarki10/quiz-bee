#include "playlist.h"
#include "ui.h"
#include<stdio.h>
#include <pthread.h> // Threading
#include <unistd.h>  // usleep()

volatile bool paused = false;
volatile bool stop_playback = false;

static void *input_thread(void *arg)
{
    (void)arg; // Unused parameter
    char cmd;
    while (!stop_playback)
    {
        cmd = getchar(); // Non-blocking input
        switch (cmd)
        {
        case ' ':
            paused = !paused;
            break; // Toggle pause
        case 'n':
            next_track();
            break; // Force track change
        case 'q':
            stop_playback = true;
            break;
        }
    }
    return NULL;
}

void start_ui()
{
    pthread_t thread;
    pthread_create(&thread, NULL, input_thread, NULL); // Detached thread
}