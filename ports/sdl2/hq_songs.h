/**
 *    Name:        hq_songs.h
 *    Description: DoDonPachi's songs and the home versions' tracks they are (the Saturn's and the PlayStation's), for
 *                 SOUND > HQ MUSIC (Cave68kSDK's hq_music.h; DonPachi Recomp issue #8, as DonPachi Recomp's)
 *    Version:     0.1.0
 *    Created:     02-12-2026
 *
 *    license:BSD-3-Clause
 *    The arcade plays each song as one looped sound on the YMZ280B's voice 0 (#55-#65, the board's description): a
 *    song is known by where its sound starts (logged through both loops, 2-7, the ending and the continue:
 *    tests/music_log; Hibachi has the bosses' song: tests/hibachi_music). The two discs hold the same recordings
 *    in another order; their long tracks loop the arcade's song again and again, sample for sample (so their loops
 *    join exactly). Matched by their notes against the arcade's; the ship select's (the Saturn's track 13, the
 *    PlayStation's 6) and the continue's and name entry's (2 and 5) found by the owner's ear.
 *    The Saturn's stage clear isn't a CD track (its sound chip plays it, from the game's data): the arcade's own
 *    heard (the PlayStation's track 4 has it). The Saturn's credits (track 12, by ear) follow its ending's track,
 *    the arcade's ending song going on through both; once the disc's ending tracks have ended, the arcade's ending
 *    song is heard again to its end
 */
#ifndef DDONPACH_HQ_SONGS_H
#define DDONPACH_HQ_SONGS_H

#include <stdbool.h>

/* The player's disc at 'path' (empty: the music folder beside the program) looked for and opened: false if there is
   none, its reason kept for hq_songs_status */
bool hq_songs_open(const char *path);
void hq_songs_close(void);

/* Once a board frame, the game's music watched: its song's track played, or stopped (on, the option) */
void hq_songs_frame(bool on);

/* The disc found, for the menu: "SATURN", "PLAYSTATION", "NO DISC FOUND", "WRONG DISC" */
const char *hq_songs_status(void);

/* Whether the music is kept quiet for the board's next sound: with HQ MUSIC on ('on') and a disc, always (the disc's
   tracks play in its place; a moment of quiet while one is read), unless the song is one the disc hasn't, one whose
   track couldn't be read, or the ending's arcade song after the disc's tracks */
bool hq_songs_mute_arcade(bool on);

#endif
