/* music_log [VBLANKS]: the music as the game starts it, for the home versions' tracks (the HQ music: DonPachi Recomp
   issue #8, as there): each sound started on the YMZ280B's voice 0 (the music's: #55-#65, the board's description),
   its start in the samples' ROM (bytes), its loop and its length, with the game's mode, loop and stage, through a
   game played by tests/player.h kept from harm (INVINCIBLE: $102CCA held, both loops and the ending). PCM=FILE: the
   port's sound output too, the music alone (48,000 a second, 16-bit mono). MORTAL=1: not kept from harm, the
   score set high: lives lost, the continue left to run out, the game over and the name entry; the attract mode
   first. Run where ddonpach.zip is */
#include "cave/board.h"
#include "cave/boards.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"

#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool played;

static unsigned player_inputs(uint64_t frame)
{
	if (getenv("MORTAL") && (played || frame < 6000))
		return 0;    /* (the attract mode first; after the game, no continue) */
#include "player.h"
}

static unsigned word(uint32_t address)
{
	return *cave_work_ram_byte(address) << 8 | *cave_work_ram_byte(address + 1u);
}

int main(int argc, char **argv)
{
	const uint64_t vblanks = argc > 1 ? strtoull(argv[1], NULL, 10) : 300000;
	FILE *const pcm = getenv("PCM") ? fopen(getenv("PCM"), "wb") : NULL;
	uint64_t pcm_samples = 0;
	uint32_t last_start = 0;
	bool was_playing = false;
	const char *problem;

	cave_board_describe(&cave_board_ddonpach);
	if ((problem = rom_set_load_version(argc > 2 ? argv[2] : "ddonpach.zip", 0)) != NULL
			|| (problem = program_start()) != NULL)
	{
		printf("%s\n", problem);
		return 1;
	}
	if (pcm)
	{
		cave_sound_set_level(CAVE_SOUND_EFFECTS, 0.0f);
		cave_sound_set_level(CAVE_SOUND_VOICES, 0.0f);
	}
	cave_board.in0 = cave_board.in1 = 0xFFFFu;
	while (cave_board.frame < vblanks)
	{
		const cave_ymz_voice *const voice = &cave_board.sound.ymz280b.voice[0];

		program_run_frame();
		if (pcm)
		{
			int16_t out[4096];
			unsigned got;

			while ((got = cave_sound_take(out, 4096)) > 0)
			{
				fwrite(out, 2, got, pcm);
				pcm_samples += got;
			}
		}
		else
			cave_sound_drop();
		if (voice->playing && (!was_playing || voice->start != last_start))
			printf("%7" PRIu64 " %10" PRIu64 " START mode %X loop %u stage %u  start %06X stop %06X loop %06X-%06X%s"
				"  %.1f s\n", cave_board.frame, pcm_samples, word(0x1017A6u), word(0x10197Au), word(0x101978u),
				(unsigned)(voice->start / 2u), (unsigned)(voice->stop / 2u), (unsigned)(voice->loop_start / 2u),
				(unsigned)(voice->loop_end / 2u), voice->looping ? " looped" : "",
				(voice->stop - voice->start) / (double)(voice->fnum + 1u) / 172.0);
		else if (was_playing && !voice->playing)
			printf("%7" PRIu64 " %10" PRIu64 " stop\n", cave_board.frame, pcm_samples);
		was_playing = voice->playing;
		last_start = voice->start;
		cave_board.in0 = (uint16_t)~player_inputs(cave_board.frame);
		if (word(0x1017A6u) == 7u)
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
	if (pcm)
		fclose(pcm);
	return 0;
}
