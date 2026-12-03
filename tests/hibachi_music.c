/* hibachi_music: training's 2-7 Hibachi place reached, then its music recorded (the music alone, hibachi.pcm, 48 kHz
   mono) and each sound voice 0 starts printed: the song the full runs (music_log) don't reach. Run where
   ddonpach.zip is */
#include "cave/boards.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"
#include "../ports/sdl2/training.c"

#include <stdlib.h>

int main(int argc, char **argv)
{
	const training_setup setup = { TRAINING_AREA_7, TRAINING_TRUE_LAST, 0, false, TRAINING_MAX_POWER, true };
	const char *problem;
	FILE *const out = fopen("hibachi.pcm", "wb");
	uint32_t last = 0;

	cave_board_describe(&cave_board_ddonpach);
	if ((problem = rom_set_load(argc > 1 ? argv[1] : "ddonpach.zip")) != NULL || (problem = program_start()) != NULL
			|| (problem = training_prepare(&setup)) != NULL)
	{
		printf("%s\n", problem);
		return 1;
	}
	cave_sound_set_level(CAVE_SOUND_EFFECTS, 0.0f);
	cave_sound_set_level(CAVE_SOUND_VOICES, 0.0f);
	printf("there: voice 0 at %06X\n", (unsigned)(cave_board.sound.ymz280b.voice[0].start / 2u));
	for (int frame = 0; frame < 5000; frame++)
	{
		int16_t pcm[4096];
		unsigned got;

		*cave_work_ram_byte(0x102CCAu) = 0x80u;
		cave_board.in0 = (uint16_t)~(frame % 4 < 2 ? CAVE_BUTTON1 : 0u);
		cave_board.in1 = 0xFFFFu;
		program_run_frame();
		while ((got = cave_sound_take(pcm, 4096)) > 0)
			fwrite(pcm, 2, got, out);
		if (cave_board.sound.ymz280b.voice[0].start != last && cave_board.sound.ymz280b.voice[0].playing)
			printf("frame %d: voice 0 starts %06X\n", frame, (unsigned)(cave_board.sound.ymz280b.voice[0].start / 2u));
		last = cave_board.sound.ymz280b.voice[0].start;
	}
	fclose(out);
	return 0;
}
