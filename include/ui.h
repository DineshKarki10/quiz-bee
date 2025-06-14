// ui.h
#pragma once
#include <stdbool.h>

extern volatile bool paused; // Thread-safe flags
extern volatile bool stop_playback;

void start_ui(); // Launch input thread