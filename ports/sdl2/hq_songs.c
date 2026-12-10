/**
 *    Name:        hq_songs.c
 *    Description: DoDonPachi's songs and the home versions' tracks they are (hq_songs.h)
 *    Version:     0.1.2
 *    Created:     02-12-2026
 *    Modified:    10-12-2026
 *
 *    license:BSD-3-Clause
 *    The song likely to come next is read before it is wanted (hq_music_prefetch: the ship select's stage 1, a
 *    stage's boss, the boss's next stage), so a song starts at once rather than after its track is read (DonPachi
 *    Recomp issue #8: several seconds from a .zip on a slow computer). With HQ MUSIC on and a disc, the music is never
 *    the sound chip's (hq_songs_mute_arcade), except a song the disc hasn't (a stage cleared on the Saturn's) or whose
 *    track couldn't be read, and the ending's end: the frame a song started in was heard as the arcade's (a blip at a
 *    song's change, LumenCrest in DonPachi Recomp #8), and a sound not in the table would have been
 */
#include "hq_songs.h"

#include "hq_music.h"
#include "paths.h"

#include "cave/machine.h"

#include <stdint.h>
#include <stdio.h>

#define SILENT_FRAMES 20        /* the music's voice quiet this long: the song has ended */

enum
{
	SONG_STAGE_1, SONG_STAGE_2, SONG_STAGE_3, SONG_BOSS, SONG_STAGE_CLEAR, SONG_BETWEEN_LOOPS, SONG_AREA_7,
	SONG_ENDING, SONG_SHIP_SELECT, SONG_CONTINUE, SONGS
};

/* each song's sound: where it starts in the samples' ROM (bytes) */
static const uint32_t starts[SONGS] = {
	0x3517D2u,    /* #60: stages 1 and 4 */
	0x2130C8u,    /* #55: stages 2 and 5 */
	0x0018F0u,    /* #63: stages 3 and 6 */
	0x2815C7u,    /* #56: the bosses (Hibachi's too) */
	0x300000u,    /* #57: a stage cleared */
	0x193993u,    /* #62: between the loops */
	0x1C640Cu,    /* #64: 2-7 */
	0x3C04F5u,    /* #61: the ending */
	0x315EA6u,    /* #59: the ship select (the program's table at $6D198: start, loop $315EC6-$3517D2) */
	0x200000u,    /* #58: the continue and the name entry (loop $200AF4-$2130C8) */
};

enum { DISC_SATURN, DISC_PLAYSTATION, DISCS };

/* each song on each disc: its track, where it begins, where it loops (seconds from the track's INDEX 01). The long
   tracks' loops are where they repeat exactly; 2-7's and between the loops' by their onsets (a crossfade) */
static const hq_song songs[DISCS][SONGS] = {
	{   /* the Saturn's */
		{ 4, 1.18f, 57.9435f, 114.7089f },
		{ 5, 0.0f, 0.0f, 56.4718f },
		{ 6, 0.0f, 0.0f, 59.5989f },
		{ 8, 0.25f, 55.9243f, 111.5977f },
		{ 0, 0.0f, 0.0f, 0.0f },             /* (its sound chip's, not a CD track: the arcade's) */
		{ 11, 0.80f, 0.80f, 26.789f },
		{ 9, 0.60f, 0.60f, 21.763f },
		{ 10, 0.0f, 0.0f, 0.0f },
		{ 13, 0.0f, 1.0f, 30.9894f },        /* (found by the owner by ear; it repeats every 29.989 s, not exactly) */
		{ 2, 0.30f, 1.0f, 38.4844f },        /* (the owner's ear: the name entry; 4 times its 9.371 s, not exactly) */
	},
	{   /* the PlayStation's: the same recordings in another order */
		{ 7, 1.18f, 57.9435f, 114.7089f },
		{ 2, 0.0f, 0.0f, 56.4718f },
		{ 10, 0.0f, 0.0f, 59.5989f },
		{ 3, 0.35f, 56.0277f, 111.7011f },
		{ 4, 0.15f, 0.0f, 0.0f },
		{ 9, 0.80f, 0.80f, 26.789f },
		{ 11, 0.0f, 0.0f, 21.165f },
		{ 8, 0.0f, 0.0f, 0.0f },
		{ 6, 0.0f, 1.0f, 30.9894f },         /* (the Saturn's track 13, the same samples) */
		{ 5, 0.30f, 1.0f, 38.4844f },        /* (the Saturn's track 2, the same samples) */
	},
};

/* after the ending's track, the credits' (the owner's ear: the Saturn's 12; the arcade's ending song goes on through
   its credits, about 117 s, the Saturn's track 10 is 90 s). The PlayStation's track 12 is silence: none */
static const hq_song credits[DISCS] = { { 12, 0.0f, 0.0f, 0.0f }, { 0, 0.0f, 0.0f, 0.0f } };
#define SONG_CREDITS SONGS    /* (song_now while they play: no sound of the arcade's starts them) */
#define SONG_ARCADE (SONGS + 1)    /* (song_now once the ending's tracks have ended: the arcade's song heard again) */

static int disc = -1;
static char status[64] = "NO DISC FOUND";
static int song_now = -1;
static uint32_t last_start;
static bool was_playing;
static int quiet;
static int last_stage = -1;     /* the last stage's song heard (SONG_STAGE_1-3): the next stage's read ahead */

/* the song most likely to follow 'song': its track read now (none: a song the disc hasn't, or none to guess) */
static void read_ahead(int song)
{
	int next = -1;

	if (song >= SONG_STAGE_1 && song <= SONG_STAGE_3)
	{
		last_stage = song;
		next = SONG_BOSS;
	}
	else if (song == SONG_SHIP_SELECT || song == SONG_BETWEEN_LOOPS)
		next = SONG_STAGE_1;
	else if ((song == SONG_BOSS || song == SONG_STAGE_CLEAR) && last_stage >= 0)
		next = last_stage == SONG_STAGE_3 ? SONG_STAGE_1 : last_stage + 1;    /* (stages 1-3's songs, then 4-6) */
	else if (song == SONG_CONTINUE && last_stage >= 0)
		next = last_stage;    /* (the game goes on: its stage's song again) */
	if (next >= 0 && disc >= 0 && songs[disc][next].track)
		hq_music_prefetch(songs[disc][next].track);
}

bool hq_songs_open(const char *path)
{
	char where[1024], why[256];

	hq_songs_close();
	paths_find(path && path[0] ? path : "music", where, sizeof(where));
	if (!hq_music_open(where, why, sizeof(why)))
	{
		fprintf(stderr, "hq music: %s\n", why);
		snprintf(status, sizeof(status), "NO DISC FOUND");
		return false;
	}
	{
		/* the disc told by its track 4: the Saturn's stages 1 and 4 (424 s), the PlayStation's stage clear (10.9 s) */
		const double seconds = cd_audio_track_length(hq_music_disc(), 4) / (double)CD_AUDIO_RATE;

		disc = seconds > 400.0 && seconds < 450.0 ? DISC_SATURN : seconds > 8.0 && seconds < 14.0 ? DISC_PLAYSTATION : -1;
		if (disc < 0)
		{
			fprintf(stderr, "hq music: %s (%s): its track 4 isn't DoDonPachi's (%.1f s)\n", where,
				cd_audio_kind(hq_music_disc()), seconds);
			snprintf(status, sizeof(status), "WRONG DISC");
			hq_music_close();
			return false;
		}
		snprintf(status, sizeof(status), "%s", disc == DISC_SATURN ? "SATURN" : "PLAYSTATION");
		fprintf(stderr, "hq music: %s (%s), the %s disc\n", where, cd_audio_kind(hq_music_disc()),
			disc == DISC_SATURN ? "Saturn" : "PlayStation");
		hq_music_prefetch(songs[disc][SONG_SHIP_SELECT].track);    /* (the first song a game plays) */
	}
	return true;
}

void hq_songs_close(void)
{
	hq_music_close();
	disc = -1;
	song_now = -1;
	was_playing = false;
	last_stage = -1;
}

static int song_of(uint32_t start)
{
	for (int song = 0; song < SONGS; song++)
		if (starts[song] == start)
			return song;
	return -1;
}

void hq_songs_frame(bool on)
{
	const cave_ymz_voice *const voice = &cave_board.sound.ymz280b.voice[0];
	const uint32_t start = voice->start / 2u;    /* (in nibbles: its byte) */

	if (!on || disc < 0)
	{
		if (song_now >= 0)
			hq_music_play(NULL);
		song_now = -1;
		was_playing = false;
		return;
	}
	if (voice->playing)
	{
		if (!was_playing || start != last_start)
		{
			const int song = song_of(start);

			if (song != song_now)
			{
				hq_music_play(song >= 0 && songs[disc][song].track ? &songs[disc][song] : NULL);
				if (song == SONG_ENDING && songs[disc][song].track && credits[disc].track)
					hq_music_prefetch(credits[disc].track);
				else if (song >= 0)
					read_ahead(song);
			}
			song_now = song;
		}
		last_start = start;
		was_playing = true;
		quiet = 0;
		if (song_now == SONG_ENDING && credits[disc].track && hq_music_ended())
		{
			hq_music_play(&credits[disc]);
			song_now = SONG_CREDITS;
		}
		else if ((song_now == SONG_ENDING || song_now == SONG_CREDITS) && hq_music_ended())
		{
			/* the arcade's ending goes on longer than the disc's (the PlayStation's track 8 is 90 s, the arcade's
			   ending and credits about 117 s): its own song heard again to the end, not silence (the owner) */
			hq_music_play(NULL);
			song_now = SONG_ARCADE;
		}
	}
	else if (was_playing && ++quiet >= SILENT_FRAMES)
	{
		hq_music_play(NULL);
		song_now = -1;
		was_playing = false;
	}
}

bool hq_songs_mute_arcade(bool on)
{
	if (!on || disc < 0)
		return false;
	/* (the arcade's for a song the disc hasn't, one whose track couldn't be read, and after the ending's tracks) */
	return !(song_now >= 0 && song_now != SONG_CREDITS && !hq_music_covers() && !hq_music_reading());
}

const char *hq_songs_status(void)
{
	return status;
}
