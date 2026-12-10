/**
 *    Name:        loop2_watch.c
 *    Description: the SECOND LOOP achievement ("REACH STAGE 2-1") against the game's own second loop: the test player
 *                 (tests/player.h) with P1 INVINCIBLE to 1-6 (a save state there), then 1-6 played again with the
 *                 second loop's rule held one way or the other (tests/loop2_check's cases), the port's game watch
 *                 (ports/sdl2/game_watch.c) followed through the ending. A game that doesn't get the second loop ends
 *                 with the loop at 1 and the stage at 5 for a few seconds in play: the watch took that for 2-6, and
 *                 the achievement was earned (issue #13). Each stage change is printed
 *    Created:     10-12-2026
 *
 *    license:BSD-3-Clause
 *    Usage: loop2_watch [ddonpach.zip]   PASS or FAIL each. About 3 minutes
 */
#include "cave/boards.h"
#include "cave/cheats.h"
#include "cave/machine.h"
#include "cave/program.h"
#include "cave/rom_set.h"
#include "cave/sound.h"
#include "m68000/ops.h"

#include "../ports/sdl2/own_cheats.c"
#include "../ports/sdl2/loop2.h"
#include "../ports/sdl2/game_watch.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned player_inputs(uint64_t frame)
{
#include "player.h"
}

static int failures;

static void verdict(const char *what, bool pass)
{
	printf("%-72s %s\n", what, pass ? "PASS" : "FAIL");
	if (!pass)
		failures++;
}

static void frame(void)
{
	program_run_frame();
	cave_sound_drop();
	cheats_apply();
	cave_board.in0 = (uint16_t)~player_inputs(cave_board.frame);
}

static void set_word(uint32_t address, unsigned value)
{
	*cave_work_ram_byte(address) = (uint8_t)(value >> 8);
	*cave_work_ram_byte(address + 1u) = (uint8_t)value;
}

/* a case: the values held through the stage (-1: the game's own) */
typedef struct
{
	const char *name;
	int misses, hits, score_high, bee_stages, credit;
	bool not_alone, expected;
} test_case;

static void hold(const test_case *c)
{
	if (c->misses >= 0)
		set_word(0x101948u, (unsigned)c->misses);
	if (c->hits >= 0)
		set_word(0x101842u, (unsigned)c->hits);
	if (c->score_high >= 0)
		set_word(0x10161Eu, (unsigned)c->score_high);
	if (c->bee_stages >= 0)
		set_word(0x1017C2u, (unsigned)c->bee_stages);
	if (c->credit >= 0)
		set_word(0x10174Eu, (unsigned)c->credit);
	if (c->not_alone)
		*cave_work_ram_byte(0x1017A9u) &= (uint8_t)~LOOP2_ALONE;
}


static int failures_watch;

static void watch_case(const program_state *at_1_6, const test_case *c)
{
	int last_mode = -1, last_area = -100, last_stage = -100;
	bool last_playing = false, earned = false;

	program_state_load(at_1_6);
	game_watch_reset();
	game_watch.on = game_watch.counts = true;
	game_watch.stage = 5;
	printf("== %s\n", c->name);
	for (int frames = 0; frames < 40000; frames++)
	{
		const game_watch_state *g;
		if (gm_word(GM_LOOP) == 0u)
			hold(c);
		frame();
		game_watch_frame(true);
		g = &game_watch;
		{
			const int mode = gm_word(GM_MODE), area = gm_area();
			if (mode != last_mode || area != last_area || g->stage != last_stage || g->playing != last_playing)
			{
				printf("frame %6d mode %2d loop %u stage %u area %3d | watch on %d playing %d stage %d cleared %d flying %d\n",
					frames, mode, gm_word(GM_LOOP), gm_word(GM_STAGE), area, g->on, g->playing, g->stage, g->cleared,
					gm_flying(0));
				last_mode = mode; last_area = area; last_stage = g->stage; last_playing = g->playing;
			}
			if (!earned && g->playing && g->stage >= 6)
			{
				earned = true;
				printf("   SECOND LOOP earned here (frame %d)\n", frames);
			}
		}
		if (gm_word(GM_LOOP) == 1u && gm_word(GM_STAGE) == 0u && gm_word(GM_MODE) == 7u && frames > 0 && gm_flying(0) && game_watch.stage == 6)
		{
			printf("   2-1 played (flying)\n");
			break;
		}
		if (gm_word(GM_LOOP) == 0u && gm_word(GM_STAGE) == 0u && frames > 1000)
			break;
	}
	printf("%-72s %s\n", c->expected ? "  SECOND LOOP earned at 2-1" : "  SECOND LOOP not earned", earned == c->expected ? "PASS" : "FAIL");
	if (earned != c->expected)
		failures_watch++;
}

int main(int argc, char **argv)
{
	const char *const rom = argc > 1 ? argv[1] : "ddonpach.zip";
	static const test_case cases[] = {
		{ "3 misses, nothing else (no second loop)",  3,   0, 0x0100, 0, -1, false, false },
		{ "2 misses, nothing else (second loop)",     2,   0, 0x0100, 0, -1, false, true },
		{ "a continue (no second loop)",              0,   0, 0x0100, 0, 0x0101, false, false },
	};
	const char *problem;
	program_state *at_1_6;

	own_cheats_add();
	cheats_load("no-cheat-file.xml");
	for (int cheat = 0; cheat < cheats_count(); cheat++)
		if (!strcmp(cheats_name(cheat), "P1 INVINCIBLE"))
			cheats_set(cheat, true);
	cave_board_describe(&cave_board_ddonpach);
	if ((problem = rom_set_load(rom)) != NULL || (problem = program_start()) != NULL)
	{
		printf("%s: %s\n", rom, problem);
		return 1;
	}
	cave_board.in0 = cave_board.in1 = 0xFFFFu;
	while (cave_board.frame < 400000u && !(gm_word(GM_LOOP) == 0u && gm_word(GM_STAGE) == 5u
			&& gm_word(GM_MODE) == 7u))
		frame();
	at_1_6 = program_state_save();
	for (size_t c = 0; c < sizeof(cases) / sizeof(cases[0]); c++)
		watch_case(at_1_6, &cases[c]);
	printf(failures_watch ? "%d FAILED\n" : "all PASS\n", failures_watch);
	return failures_watch != 0;
}
