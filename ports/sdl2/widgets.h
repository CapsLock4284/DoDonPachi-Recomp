/**
 *    Name:        widgets.h
 *    Description: the side panels: what the game is doing, from its memory, beside the picture on a wide screen. Left:
 *                 the player's ship, its shot and laser power (1 to MAX) and bombs, and the board's speed (the game's
 *                 frames a second and the slowdown, now, this stage and this game), and the stage's 13 bees,
 *                 each greyed until it is taken. Right: the score chasing the high
 *                 score table (#5 first, then #4 ... #1) with a graph of the run (a coloured line where each was
 *                 passed), and the loop's stages one under the other, each one's score against the best ever
 *                 for it (+ or -)
 *    Version:     0.1.0 (draft)
 *    Created:     18-11-2026
 *
 *    license:BSD-3-Clause
 *    DonPachi Recomp's side panels (ports/sdl2/widgets.c), made again for DoDonPachi, and as wide as the screen
 *    leaves room for (main.c works the width out: WIDGET_W at least). From the game's memory, player 1 / player 2
 *    (found by watching it through whole games: tests/ and the owner's notes in TODO.md):
 *      $10161E / $101622  the score (BCD; shown with the continues used as its last digit)
 *      $1016EA            the high score table's five scores (BCD, #1 first: hiscore.h)
 *      $101754 / $101758  the ship, 0-2 (type A, B, C)     $101756 / $10175A  its style, 0 shot, 1 laser
 *      $102C8C / $102CCC  the player's record (bit 15: the player in the game)
 *      $102CAC / $102CEC  the style's own weapon's power, 0-4 (4: MAX; the shot for a shot style, the laser for a
 *                         laser style)    $102CAE / $102CEE  the other weapon's, 0-4. A power-up adds one to each
 *                         (09:5174); a life lost takes one from the first and the second back to 0
 *      $102CB0 / $102CF0  the bombs (high byte) and the most the ship can carry (low byte: 3, up to 6)
 *      $101978            the stage of the loop, 0-5 (6: between the loops, and the ending)   $10197A  the loop, 0/1
 *      $1017A5 bit 7      no game (the attract mode, the title)
 *      $103F8E            the bees taken since the stage began or the last miss (the game sets it back to 0 then:
 *                         the panel counts its rises in each stage); the bee's sprite $4496, palette $17
 *    The game is not touched: the panels only read. The stages' best scores are kept in ddonpach.stages (or
 *    ddonpach_jpn.stages) beside the program, from clean games only (no cheat, no save state, the slowdown on).
 */
#ifndef DDONPACH_WIDGETS_H
#define DDONPACH_WIDGETS_H

#include <stdbool.h>
#include <stdint.h>

#define WIDGET_W        120     /* a panel's least width, in the game's pixels: drawn at the picture's scale */
#define WIDGET_MAX_W    256     /* and its most (a very wide screen keeps some black at its sides) */
#define WIDGET_H        320
#define WIDGET_GAP      8       /* between the picture and a panel */

/* The stages' best scores from 'path' (or NULL: ddonpach.stages beside the program); a file that is not there is no
   problem. NULL, or what was wrong with it */
const char *widgets_open(const char *path);

/* After each of the board's frames (not the look-ahead's): 'clean' the game counts (no cheat, no save state, the
   slowdown on): only then are the stages' best scores kept */
void widgets_frame(bool clean);

/* Forgets the run (the board was reset) */
void widgets_reset(void);

/* A game begins where the game is now, its ship select unseen (training's place: the game came there unseen) */
void widgets_game_begun(void);

/* Training's place put back (RETRY TRAINING, or a miss with RETRY ON MISS): the run's panels begin again from it */
void widgets_retried(void);

/* The panels' own account of the game where it is now (the bees taken in each stage, the stage's measures, the chain,
   the score graph), kept with a save state and put back when it is loaded (DoDonPachi Recomp issue #9: the bees
   stayed as they were before the load); the session's counts go on as they are. NULL: no memory */
typedef struct widgets_saved widgets_saved;
widgets_saved *widgets_save(void);
void widgets_load(const widgets_saved *saved);
void widgets_saved_free(widgets_saved *saved);

/* An achievement earned (achievements.h): "ACHIEVEMENT UNLOCKED" and its name over the right panel's top (never over
   the game) for 4 seconds; busy while one is shown, so the next waits ('more': waiting after it, "+2 MORE") */
void widgets_toast(const char *name, int more);
bool widgets_toast_busy(void);

/* The FPS meter (main.c, F9: its second's figures), shown on the right panel (over the score's graph) while the
   panels are shown, so it never covers the game: 'on' false, not shown */
typedef struct
{
	bool on;
	double game, board, windows;    /* frames a second: the game's own, the board's, the pictures shown */
	unsigned late;                  /* frames the PC came to late */
	double work, work_most;         /* a frame's work and picture, ms: on average, at most */
} widgets_meter;

void widgets_set_meter(const widgets_meter *meter);

/* A panel ('width' as widgets_draw's) of the menu's help instead of the game's: the chosen entry's name and what it
   does, in lines that fit (DonPachi Recomp's) */
void widgets_draw_help(uint32_t *pixels, int width, const char *title, const char *text);

/* Both panels, 'width' x WIDGET_H each (WIDGET_W to WIDGET_MAX_W), upright as the player sees them; a row is 'width'
   pixels */
void widgets_draw(uint32_t *left, uint32_t *right, int width);

/* ---- what the gadget panels show (gadgets.h): the panels' run, read as it is now ---- */

#define WIDGET_HISTORY 288      /* the bullets graph's frames: 5 seconds */
#define WIDGET_GRAPH_POINTS 512 /* the score graph's points (widgets.c's POINTS) */
#define WIDGET_GRAPH_MARKS  32

enum { WIDGET_STAGE_TODO, WIDGET_STAGE_LIVE, WIDGET_STAGE_DONE };

typedef struct
{
	bool on;                    /* a game seen from its start (the last one's, through the attract mode) */
	bool showing;               /* a game being played now */
	int player;                 /* the one followed: 0, or 1 playing alone */
	/* the ship */
	int ship;                   /* 0-2 */
	bool laser;                 /* its style */
	unsigned own_power, other_power, bombs, bombs_most;
	/* the rank, 0-63 */
	unsigned rank;
	/* the chain (player 1's: $1017EA the hits, $1017D0 its timer, 56 down to 0; $101842 the game's best) */
	bool chain_known;
	unsigned hits, best_hits, chain_timer;
	unsigned laser_count;       /* $101820: the laser's hits on one enemy, the count the game shows by it (0: none) */
	unsigned shot_hits, laser_hits, bomb_hits;    /* this chain's hits, by what made them */
	/* the last points scored (as the game counts them: shown with a 0 after), the hits then */
	bool gained;
	uint32_t last_gain;
	unsigned last_gain_hits;
	/* the board */
	double game_rate, board_rate;
	unsigned slowdown_now;      /* percent, over the last second */
	int bullets_now, history_count;
	uint8_t bullets[WIDGET_HISTORY];    /* oldest first */
	bool lagged[WIDGET_HISTORY];
	unsigned stage_lagged, stage_frames, game_lagged, game_frames;
	/* the bees */
	int bee_area;               /* the stage they are of (0-11), or -1 */
	unsigned bees_taken;
	bool bee_area_over;         /* that stage is over: those not taken were missed */
	/* the score (as the game counts it, as the others: shown with a 0 after) and what it chases */
	uint32_t score;
	int chasing;                /* the high score table's place, 0 (#1) ... 4 (#5), or -1 all passed */
	uint32_t chase;
	uint32_t next_extend;       /* the score of the next extra life, or 0: none left */
	/* the score graph (the gadgets' SCORE GRAPH): the score through the game, oldest first (as the game counts it),
	   where each stage began, and the high score table as the game began, with where each place was passed */
	uint32_t table[5];
	int passed_at[5];           /* -1: not passed */
	int graph_count;
	uint32_t graph[WIDGET_GRAPH_POINTS];
	int marks[WIDGET_GRAPH_MARKS], mark_count;
	/* the session, since the program started: the time played (the board's frames), games, credits, the best score
	   (as the game counts it) */
	uint32_t session_frames;
	unsigned session_games, session_credits;
	uint32_t session_best;
	char loop2_title[12], loop2_text[24];
	uint32_t loop2_colour;
	/* the loop's stages */
	int loop_shown;             /* 0 or 1 */
	struct
	{
		int state;              /* WIDGET_STAGE_* */
		uint32_t made;          /* its score (as the game counts it: no last digit) so far or in all */
		uint32_t best;          /* the best before it, or 0 */
		bool counts, new_best;  /* it counts for a best (clean, no continue); it beat it */
	} stages[6];
	/* the controls as the board was given them (1 held) */
	uint16_t held;
	/* an achievement's box ("" none), its frames left, the ones waiting after it */
	char toast[32];
	int toast_frames, toast_more;
	widgets_meter meter;
} widgets_view;

void widgets_view_now(widgets_view *out);

#endif
