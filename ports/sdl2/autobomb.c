/**
 *    Name:        autobomb.c
 *    Description: the bomb set off for a player whose ship is about to be shot down (autobomb.h)
 *    Version:     0.1.0 (draft)
 *    Created:     13-12-2026
 *
 *    license:BSD-3-Clause
 *    DonPachi Recomp's, with DoDonPachi's memory (game_memory.h), found as DonPachi's was: the test player's games
 *    and a bomb pressed in one, the shot let go or held into the laser. It reads: $1017A6 the game's mode (7
 *    playing); $102C8C / $102CCC the ships' records, +0 bit 15 in play (cleared as the ship is shot down), +$24 the
 *    bombs left (a byte); $10C976 bit 15 a bomb going off, with bit 0 clear a normal one ($8100 / $8300, all around
 *    the ship), with it set the laser's ($8101, then $9101, $9501: the shot held into the bomb, a column ahead).
 *    The laser's bomb: a bomb pressed while the laser is on (the shot held a while). Letting the shot go for one frame
 *    before the bomb makes it a normal bomb, all around the ship (the shot may be held again in the bomb's own frame).
 *    So where a bomb now would be the laser's, it lets the shot go now and presses the bomb next frame, if the ship
 *    is still saved that way; only if it isn't (the hit a frame too near) does it set off the laser's bomb.
 */
#include "autobomb.h"
#include "game_memory.h"

#include "cave/machine.h"
#include "cave/program.h"
#include "cave/sound.h"

#include <stddef.h>
#include <stdint.h>

#define MODE        GM_MODE
#define PLAYING     7u
#define TRY_FRAMES  (AUTOBOMB_AHEAD + 2)    /* with the bomb: the ship still flying this long */
#define BOMB        0x10C976u               /* bit 15 a bomb going off; bit 0 the laser's (clear: a normal one) */

static uint32_t record(int player)
{
	return GM_RECORD_1 + (uint32_t)player * GM_RECORD_STEP;
}

static bool flying(int player)
{
	return (*(const uint16_t *)cave_work_ram_at(record(player), 2) & 0x8000u) != 0;
}

static unsigned bombs(int player)
{
	return *cave_work_ram_byte(record(player) + GM_BOMBS);    /* (the high byte: the bombs; the low, the most) */
}

/* the board's inputs: player 0's or 1's (active low) */
static uint16_t *inputs(int player)
{
	return player ? &cave_board.in1 : &cave_board.in0;
}

/* a bomb going off, and a laser bomb (the shot held into it: the laser's bomb, a column ahead of the ship) */
static bool laser_bomb(void)
{
	const unsigned bomb = *(const uint16_t *)cave_work_ram_at(BOMB, 2);

	return (bomb & 0x8000u) && (bomb & 0x0001u);
}

/* 'frames' frames from where the board is, the inputs as they are now; for player 'plan_for' (or -1: none) its shot
   let go in frame 'let_go' (0: not) and its bomb pressed in frame 'bomb_at' (0: not). The frame (1-) each player's ship
   was shot down in, 0 if it wasn't; and whether the bomb was a laser bomb */
static void run_ahead(int frames, int plan_for, int let_go, int bomb_at, int shot_down[2], bool *laser)
{
	const uint16_t in0 = cave_board.in0, in1 = cave_board.in1;

	shot_down[0] = shot_down[1] = 0;
	/* (frames thrown away: the sound's own state, its filters and resampler, left as the real frames had it; were
	   they mixed, the next real frame would start from where the look ahead got to, a click each frame) */
	cave_sound_quiet = true;
	for (int frame = 1; frame <= frames; frame++)
	{
		if (plan_for >= 0 && frame == let_go)
			*inputs(plan_for) |= CAVE_BUTTON1;    /* (active low: let go) */
		if (plan_for >= 0 && frame == bomb_at)
			*inputs(plan_for) &= (uint16_t)~CAVE_BUTTON2;
		program_run_frame();
		cave_board.in0 = in0;
		cave_board.in1 = in1;
		cave_sound_drop();    /* (what it played isn't heard) */
		for (int player = 0; player < 2; player++)
			if (!shot_down[player] && !flying(player))
				shot_down[player] = frame;
	}
	cave_sound_quiet = false;
	if (laser)
		*laser = laser_bomb();
}

static bool looking;       /* in its look ahead (crash_log.c) */
static bool pending[2];    /* the shot let go last frame: the bomb this one (a normal bomb, not the laser's) */
static unsigned set_off, set_off_laser;

bool autobomb_frame(bool player2)
{
	const int players = player2 ? 2 : 1;
	bool watch[2] = { false, false }, any = false, pressed = false;

	/* (not with a reset asked for: its state put back would drop the reset (main.c doesn't call it then). A state
	   loaded and not yet put back is no matter: program_state_save keeps that one, and putting it back leaves it
	   so. DoDonPachi's look-ahead picture leaves one so after every frame: DonPachi's program_change_pending()
	   test here was always true, and it never bombed) */
	if (*(const uint16_t *)cave_work_ram_at(MODE, 2) != PLAYING)
	{
		pending[0] = pending[1] = false;
		return false;
	}
	for (int player = 0; player < players; player++)
	{
		if (pending[player])
		{
			/* the bomb planned last frame, its shot let go then (the shot may be held again now) */
			pending[player] = false;
			if (flying(player) && bombs(player) > 0u)
			{
				*inputs(player) &= (uint16_t)~CAVE_BUTTON2;
				set_off++;
				pressed = true;
			}
			continue;
		}
		/* (its bomb button already held: the player's own) */
		watch[player] = flying(player) && bombs(player) > 0u && (*inputs(player) & CAVE_BUTTON2);
		any |= watch[player];
	}
	if (!any)
		return pressed;
	{
		void (*const after_vblank)(void) = program_after_vblank;
		program_state *const now = program_state_save();
		int shot_down[2];

		if (!now)
			return pressed;
		program_after_vblank = NULL;    /* (nothing drawn while it looks ahead) */
		looking = true;
		run_ahead(AUTOBOMB_AHEAD, -1, 0, 0, shot_down, NULL);
		program_state_load(now);
		for (int player = 0; player < players; player++)
		{
			int with_bomb[2];
			bool laser, bomb_now = false;

			/* shot down in this very frame: too late for a bomb (the game has the button a frame later) */
			if (!watch[player] || shot_down[player] < 2)
				continue;
			/* the bomb now */
			run_ahead(TRY_FRAMES, player, 0, 1, with_bomb, &laser);
			program_state_load(now);
			bomb_now = !with_bomb[player];
			if (bomb_now && !laser)
			{
				*inputs(player) &= (uint16_t)~CAVE_BUTTON2;
				set_off++;
				pressed = true;
				continue;
			}
			/* it would be the laser's bomb (the shot held into it): the shot let go now and the bomb next frame
			   makes it a normal one, if there is time for that */
			if (shot_down[player] >= 3 && !(*inputs(player) & CAVE_BUTTON1))
			{
				run_ahead(TRY_FRAMES + 1, player, 1, 2, with_bomb, &laser);
				program_state_load(now);
				if (!with_bomb[player] && !laser)
				{
					*inputs(player) |= CAVE_BUTTON1;
					pending[player] = true;
					continue;
				}
			}
			/* only the laser's bomb saves the ship now: that rather than a miss */
			if (bomb_now)
			{
				*inputs(player) &= (uint16_t)~CAVE_BUTTON2;
				set_off++;
				set_off_laser++;
				pressed = true;
			}
		}
		program_after_vblank = after_vblank;
		looking = false;
		program_state_free(now);
	}
	return pressed;
}

void autobomb_reset(void)
{
	pending[0] = pending[1] = false;
}

bool autobomb_looking(void)
{
	return looking;
}

unsigned autobomb_count(void)
{
	return set_off;
}

unsigned autobomb_laser_count(void)
{
	return set_off_laser;
}
