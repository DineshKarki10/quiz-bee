#include "playlist.h"// A custom header 
#include <dirent.h> // Directory handling
#include <string.h> // String manipulation
#include <stdlib.h> // Memory allocation

Track playlist[MAX_TRACKS];
int track_count = 0;
int current_track = 0;

void load_directory(const char *dir_path)
{
    DIR *dir = opendir(dir_path);
    if (!dir)
        return;

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL && track_count < MAX_TRACKS)
    {
        // Check for .mp3 extension
        if (strstr(entry->d_name, ".mp3"))
        {
            playlist[track_count].path = strdup(entry->d_name); // Allocate memory
            playlist[track_count].title = strdup(entry->d_name);
            track_count++;
        }
    }
    closedir(dir);
}