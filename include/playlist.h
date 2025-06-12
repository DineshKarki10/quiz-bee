#pragma once
#define MAX_TRACKS 100 // Maximum tracks in playlist

typedef struct
{
    char *path;  // File path (e.g., "music/song.mp3")
    char *title; // Track title (from filename or ID3)
} Track;

extern Track playlist[MAX_TRACKS]; // Global playlist array
extern int track_count;            // Current track count
extern int current_track;          // Currently playing index

void load_directory(const char *dir_path); // Load all MP3s from folder