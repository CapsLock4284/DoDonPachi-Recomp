/* hq_music_check VBLANKS [OUT.wav] [ROM]: the home versions' music (hq_songs.h, Cave68kSDK's hq_music.h) played as the
   window port plays it, through a game (tests/player.h, kept from harm from VBLANK 2,500): the player's disc from
   DDONPACH_MUSIC (or the music folder), the port's output made as main.c makes it (the board's sound, the music not
   heard while a track plays for it, the track added in stereo) and written to OUT.wav (hq_music_check.wav), 48 kHz
   stereo; each change printed. A track being read is waited for. Not in build.sh's list (it needs SDL2 and
   libchdr): built with the objects build.sh makes, runtime/port's cd_audio.c, hq_music.c and paths.c,
   ports/sdl2/hq_songs.c, libchdr's library and SDL2 (tests/soak.sh builds it so). OUT.wav "-": none written (a long
   run: a gigabyte for both loops). MORTAL=1: not kept from harm, the attract mode first, the score set high: lives
   lost, the continue left to run out, the name entry (music_log's) */
#include "cave/board.h"
#include "cave/boards.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"
#include "hq_music.h"
#include "hq_songs.h"

#include <SDL.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool played;

static unsigned player_inputs(uint64_t frame)
{
	if (getenv("MORTAL") && (played || frame < 6000))
		return 0;    /* (the attract mode first; after the game, no continue) */
#include "player.h"
}

static void put32(FILE *f, uint32_t v)
{
	fputc(v & 255, f); fputc(v >> 8 & 255, f); fputc(v >> 16 & 255, f); fputc(v >> 24 & 255, f);
}

int main(int argc, char **argv)
{
	const uint64_t vblanks = argc > 1 ? strtoull(argv[1], NULL, 10) : 12000;
	const char *const name = argc > 2 ? argv[2] : "hq_music_check.wav";
	FILE *const out = strcmp(name, "-") ? fopen(name, "wb") : NULL;
	uint64_t written = 0;
	bool covered = false;
	const char *problem;

	SDL_Init(0);
	if (!hq_songs_open(getenv("DDONPACH_MUSIC") ? getenv("DDONPACH_MUSIC") : "music"))
		return 1;
	printf("disc: %s\n", hq_songs_status());
	if (out)
	{
		fwrite("RIFF\0\0\0\0WAVEfmt ", 1, 16, out);
		put32(out, 16); put32(out, 1u | 2u << 16); put32(out, 48000); put32(out, 48000 * 4); put32(out, 4u | 16u << 16);
		fwrite("data\0\0\0\0", 1, 8, out);
	}
	cave_board_describe(&cave_board_ddonpach);
	if ((problem = rom_set_load_version(argc > 3 ? argv[3] : "ddonpach.zip", 0)) != NULL
			|| (problem = program_start()) != NULL)
	{
		printf("%s\n", problem);
		return 1;
	}
	cave_board.in0 = cave_board.in1 = 0xFFFFu;
	while (cave_board.frame < vblanks)
	{
		int16_t mono[2048], stereo[4096];
		unsigned count;

		program_run_frame();
		hq_songs_frame(true);
		for (int waits = 0; waits < 500 && hq_music_reading(); waits++)
			SDL_Delay(10);
		if (hq_music_covers() != covered)
		{
			covered = !covered;
			printf("%7" PRIu64 " (%.1f s) %s\n", cave_board.frame, written / 48000.0,
				covered ? "a track plays: the arcade's music not heard" : "the arcade's music heard");
		}
		cave_sound_set_level(CAVE_SOUND_MUSIC, hq_songs_mute_arcade(true) ? 0.0f : 1.0f);    /* (as main.c) */
		while ((count = cave_sound_take(mono, 2048u)) > 0)
		{
			for (unsigned i = 0; i < count; i++)
				stereo[i * 2u] = stereo[i * 2u + 1u] = mono[i];
			hq_music_mix(stereo, count, 0.8f);
			if (out)
				fwrite(stereo, 4, count, out);
			written += count;
		}
		cave_board.in0 = (uint16_t)~player_inputs(cave_board.frame);
		if ((*cave_work_ram_byte(0x1017A6u) << 8 | *cave_work_ram_byte(0x1017A7u)) == 7u)
		{
			if (!getenv("MORTAL") && cave_board.frame > 2500u)
				*cave_work_ram_byte(0x102CCAu) = 0x80u;    /* (player 1's time without harm after a life: held) */
			if (getenv("MORTAL"))
			{
				*cave_work_ram_byte(0x10161Eu) = 0x05;    /* (the score high enough for the table) */
				played = true;
			}
		}
	}
	if (out)
	{
		fseek(out, 4, SEEK_SET);
		put32(out, (uint32_t)(36u + written * 4u));
		fseek(out, 40, SEEK_SET);
		put32(out, (uint32_t)(written * 4u));
		fclose(out);
	}
	hq_songs_close();
	return 0;
}
