
#include "audio.h"    // Audio playback functions
#include "playlist.h" // Playlist management
#include "ui.h"       // User input handling
#include "metadata.h" // ID3 tag reading
#include <stdio.h>    // Standard I/O functions
#include <unistd.h>   // POSIX API for usleep()

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc < 2)
    {
        printf("Usage: %s <directory|file.mp3>\n", argv[0]);
        return 1; // Exit with error if no path provided
    }

    // Initialize audio subsystem (libao + libmpg123)
    init_audio();

    /*Load tracks from specified directory
     Scans for MP3 files
     Populates the global playlist array
    */
    load_directory(argv[1]);

    /*Start UI thread for keyboard input
    Creates a separate thread listening for:
    [Space] Play/Pause
    [N] Next track
    [P] Previous track
    [Q] Quit
    */
    start_ui();

    // Print control instructions
    printf("Controls: [Space] Pause | [N] Next | [P] Prev | [Q] Quit\n");

    // Main Player Loop
    while (!stop_playback)
    { // Runs until 'Q' is pressed
        if (!paused)
        { // Only play if not paused
            // Display current track metadata (artist/title)
            print_metadata(playlist[current_track].path);

            // Play the current track
            // Handles MP3 decoding
            // Streams to audio output
            play_file(playlist[current_track].path);
        }

        // Small delay to prevent CPU overutilization
        // 100,000 microseconds = 100 milliseconds
        usleep(100000);
    }

    // Cleanup
    cleanup_audio();

    return 0;
}