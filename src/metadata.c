#include "metadata.h"
#include "audio.h"
#include <mpg123.h>

void print_metadata(const char *filename)
{
    mpg123_id3v1 *v1; // ID3v1 tags (older)
    mpg123_id3v2 *v2; // ID3v2 tags (modern)

    mpg123_open(mh, filename);
    // Checking for tags
    if (mpg123_meta_check(mh) & MPG123_ID3)
    {
        mpg123_id3(mh, &v1, &v2);
        // Prefer ID3v2
        if (v2 && v2->title)
        {
            printf("Now Playing: %s - %s\n",
                   v2->artist ? v2->artist : "Unknown",
                   v2->title);
        }
    }
    mpg123_close(mh);
}