/**
 *    Name:        menu.c
 *    Description: the window port's options menu (menu.h)
 *    Version:     0.1.0 (draft)
 *    Created:     17-11-2026
 *
 *    license:BSD-3-Clause
 *    DonPachi Recomp's menu (ports/sdl2/menu.c), its options, game options, graphics, controls and cheats pages.
 *    The font is the game's text layer (u62, rom_set.layer[2]): its 8x8 tiles, 8 bits a pixel, are ASCII as they are
 *    (the test mode's text: "0123456789ABCDEF" is tiles 30-39 and 41-46), uppercase only ('>' an arrow), pens 1-5 a
 *    shade from light to dark and pen 15 the outline, as DonPachi's. The tiles lie as the board's screen does, turned
 *    for the cabinet: a tile's row is the picture's column.
 */
#include "menu.h"
#include "achievements.h"
#include "hiscore.h"
#include "stats.h"
#include "updater.h"
#include "training.h"
#include "ui_sound.h"
#include "replay.h"
#include "scaler.h"

#include "cave/cheats.h"
#include "cave/machine.h"
#include "cave/board.h"
#include "cave/rom_set.h"
#include "cave/video.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define PICTURE_W   VIDEO_HEIGHT        /* 240: the picture as the cabinet shows it */
#define PICTURE_H   VIDEO_WIDTH         /* 320 */
#define COLUMNS     (PICTURE_W / 8)     /* 30 */

#define PANEL_LEFT  1                   /* the panel's columns and rows, in characters */
#define PANEL_RIGHT 28
#define PANEL_TOP   3
#define PANEL_ROWS  34

#define WHITE       0xF0F0F0u
#define GOLD        0xFFC83Cu
#define GREY        0x8C8C9Cu
#define CYAN        0x6CD8FFu

#define REPEAT_FIRST 18                 /* frames a direction is held before it repeats, then every REPEAT_NEXT */
#define REPEAT_NEXT  5
#define CAPTURE_FRAMES 345              /* the remapping's wait for a key or button: 6 s */
#define STICK_DEAD   16000
#define DIFFICULTY_WORD 4               /* the EEPROM word with the test mode's GAME DIFFICULTY (bits 8-9) */
#define CHEAT_ROWS   16                 /* the cheats page's: as many shown at a time, scrolled with the choice */

enum { PAGE_MAIN, PAGE_CONTROLS, PAGE_GRAPHICS, PAGE_GAME, PAGE_CHEATS, PAGE_FRONT, PAGE_TRAINING, PAGE_REPLAYS,
	PAGE_REPLAY_MENU, PAGE_DELETE, PAGE_SAVE_REPLAY, PAGE_ACHIEVEMENTS, PAGE_STATS, PAGE_UPDATE,
	PAGE_SOUND, PAGE_STATES, PAGE_STATE_MENU, PAGE_STATE_DELETE, PAGE_RENAME, PAGE_EXTRACT };
enum { NAV_NONE, NAV_UP, NAV_DOWN, NAV_LEFT, NAV_RIGHT, NAV_CHOOSE, NAV_BACK, NAV_CLOSE };

enum
{
	ITEM_RESUME, ITEM_RESET, ITEM_TEST_MODE, ITEM_FAST_SPEED, ITEM_VOLUME, ITEM_SCALE, ITEM_FULLSCREEN, ITEM_CONTROLS,
	ITEM_QUIT, ITEM_DEFAULTS, ITEM_BACK, ITEM_GRAPHICS, ITEM_SCALING, ITEM_SMOOTH, ITEM_SCANLINES, ITEM_VSYNC,
	ITEM_ROTATE, ITEM_DEADZONE, ITEM_SAVE_STATE, ITEM_LOAD_STATE, ITEM_GAME, ITEM_CHEATS, ITEM_SLOWDOWN, ITEM_CRT,
	ITEM_STATE_SLOT, ITEM_FILTER, ITEM_AUTO_FIRE, ITEM_TIMING, ITEM_FREE_PLAY, ITEM_HIGH_SCORES,
	ITEM_SKIP_WARNING, ITEM_FPS, ITEM_RENDERER, ITEM_PANELS,
	ITEM_START_GAME, ITEM_SETTINGS,   /* the main menu's */
	ITEM_MAIN_MENU,               /* the options': the game left, the main menu */
	ITEM_FRONT_AT_START,          /* the game options': the main menu as the program starts */
	ITEM_TRAINING,                /* the main menu's: the training page */
	ITEM_T_STAGE, ITEM_T_POINT, ITEM_T_SHIP, ITEM_T_STYLE, ITEM_T_POWER, ITEM_T_BOMBS, ITEM_T_RETRY, ITEM_T_START,
	ITEM_RETRY_TRAINING, ITEM_TRAINING_MENU,    /* a training game's options */
	ITEM_REPLAYS,                 /* the main menu's: the replays page */
	ITEM_WATCH, ITEM_DELETE, ITEM_DELETE_YES, ITEM_DELETE_NO,    /* a replay chosen */
	ITEM_YES, ITEM_NO,            /* a game over: its replay saved? */
	ITEM_STOP_REPLAY,             /* a replay playing: stopped */
	ITEM_HITBOX, ITEM_AURA,       /* the game options': the overlays (hitbox.h) */
	ITEM_ACHIEVEMENTS, ITEM_STATISTICS,    /* the main menu's pages */
	ITEM_UPDATE, ITEM_UPDATE_YES, ITEM_UPDATE_NO,    /* the main menu's, a newer release found (updater.h) */
	ITEM_CHECK_UPDATES,           /* the game options': the newest release looked up as the program starts */
	ITEM_DIFFICULTY,              /* the game options': the game's difficulty, the test mode's (in the EEPROM) */
	ITEM_SOUND,                   /* the sound's page: VOLUME, and MUSIC, EFFECTS and VOICES on their own */
	ITEM_MUSIC_VOLUME, ITEM_EFFECTS_VOLUME, ITEM_VOICES_VOLUME,
	ITEM_T_SPEED,                 /* the training page's: the game's speed, 50-100% */
	ITEM_BULLETS,                 /* the game options': the bullets' points (hitbox.h) */
	ITEM_VERSION,                 /* the main menu's version of the game: the World one or the Japanese one */
	ITEM_FILTER_LAYERS,           /* the filter on each layer and the sprites apart (layer_filter.h) */
	ITEM_MONITOR,                 /* the monitor the game is on (settings.monitor) */
	ITEM_CRT_CURVE,               /* the CRT look's curve on its own (crt_set_curve; DonPachi Recomp issue #6) */
	ITEM_OPPOSITE,                /* the controls': left and right held together, the last pressed wins (issue #3) */
	ITEM_BG_DIM,                  /* the graphics': the backgrounds dimmed (video_set_dim; issue #4) */
	ITEM_STATE_SAVE_HERE, ITEM_STATE_LOAD_IT, ITEM_STATE_RENAME, ITEM_STATE_DELETE, ITEM_STATE_DELETE_YES,
	                              /* a save state's slot chosen (issue #7) */
	ITEM_HQ_MUSIC, ITEM_EXTRACT_MUSIC,    /* the sound's: the home versions' music (hq_songs.h), a disc's copied */
	ITEM_AUTOBOMB,                /* the game options': a bomb set off for a ship about to be shot down (autobomb.h) */
	ITEM_FAST_FORWARD_KEY = 90,   /* the hotkeys (both players': [hotkeys]): fast forward, save state, load state */
	ITEM_SAVE_STATE_KEY, ITEM_LOAD_STATE_KEY, ITEM_SLOT_PREVIOUS_KEY, ITEM_SLOT_NEXT_KEY,
	ITEM_ACTION = 100,            /* + an action: a player's key and button for it */
	ITEM_CHEAT = 200,             /* + a cheat of the cheat file (cave/cheats.h) */
	ITEM_REPLAY = 1000,           /* + a replay of the list (replays[]) */
	ITEM_ACHIEVEMENT = 2000,      /* + an achievement (achievements.h) */
	ITEM_STAT_LINE = 3000,        /* + a line of the statistics page (stats.h) */
	ITEM_STATE = 4000             /* + a save state's slot (STATE_SLOTS) */
};

static const char *const item_labels[] = {
	"RESUME", "RESET", "TEST MODE", "FAST FWD SPEED", "VOLUME", "WINDOW SIZE", "FULL SCREEN", "CONTROLS",
	"QUIT TO DESKTOP", "RESET TO DEFAULTS", "BACK", "GRAPHICS", "SCALING", "SMOOTHING", "SCANLINES", "VSYNC",
	"ROTATE", "STICK DEADZONE", "SAVE STATE", "LOAD STATE", "GAME OPTIONS", "CHEATS", "SLOWDOWN", "CRT",
	"STATE SLOT", "FILTER", "C BUTTON AUTO FIRE", "INPUT TIMING", "FREE PLAY", "SAVE HIGH SCORES", "SKIP WARNING",
	"FPS METER", "RENDERER", "SIDE PANELS", "START GAME", "SETTINGS", "MAIN MENU", "MAIN MENU AT START",
	"TRAINING", "STAGE", "PLACE", "SHIP", "STYLE", "POWER", "BOMBS", "RETRY ON MISS", "START TRAINING",
	"RETRY TRAINING", "TRAINING MENU", "REPLAYS", "WATCH", "DELETE", "YES, DELETE IT", "NO", "YES", "NO",
	"STOP REPLAY", "HITBOX", "AURA", "ACHIEVEMENTS", "STATISTICS", "UPDATE", "YES, UPDATE", "NOT NOW",
	"CHECK FOR UPDATES", "DIFFICULTY", "SOUND", "MUSIC", "EFFECTS", "VOICES", "SPEED", "BULLETS", "VERSION: WORLD",
	"BY LAYER", "MONITOR", "CRT CURVE", "OPPOSITE DIRS", "BACKGROUND DIM", "SAVE HERE", "LOAD", "RENAME", "DELETE",
	"YES, DELETE IT", "HQ MUSIC", "EXTRACT MUSIC", "AUTOBOMB"
};

static const char *const action_labels[ACTIONS] = {
	"UP", "DOWN", "LEFT", "RIGHT", "SHOT", "BOMB", "AUTO FIRE", "START", "COIN", "SERVICE"
};

static menu_host host;
static bool open, just_closed;
static bool front;                      /* the main menu is up, or its SETTINGS (the game not started) */
static int training_pending;            /* START TRAINING: frames until the game is run there (LOADING... first) */
static int training_failed;             /* frames "COULD NOT REACH IT" is still shown */
static int page, selected, player;
static int items[128], item_count;
static int capture = -1;                /* the action waiting for its key or button, or -1 */
static int capture_frames;
static int held_direction, held_frames; /* the gamepads' d-pad and stick, for their repeats */
static bool update_found;               /* a newer release was found: UPDATE TO ... on the main menu */
static int update_listed = -1;          /* the updater's state the page's entries were made for */

static bool is_action(int item)
{
	return item >= ITEM_ACTION && item < ITEM_ACTION + ACTIONS;
}

static bool is_cheat(int item)
{
	return item >= ITEM_CHEAT && item < ITEM_REPLAY;
}

/* ---- the replays page's list (replay.h) ---- */

#define REPLAYS_LISTED 100
#define REPLAY_ROWS    15               /* shown at a time, scrolled with the choice */
#define ACHIEVEMENT_ROWS 14             /* the achievements' (one fewer: a gap under the chosen one's description) */
#define ACHIEVEMENT_GAP  8              /* (pixel lines between its EARNED line and the list: the owner, 10-12-2026) */

static replay_info replays[REPLAYS_LISTED];
static int replay_count, replay_chosen;

/* ---- the save states' pages: the list, a slot's, its name being typed ---- */

#define STATE_NAME_CHARS " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-.!?'"    /* (the font's: up and down go through them) */

static int state_chosen;                /* the slot whose page is up */
static char rename_text[STATE_NAME_MAX + 1];
static int rename_cursor;
static Uint32 rename_began;             /* (the text typed before this, the key that opened it, not taken) */

static bool is_state(int item)
{
	return item >= ITEM_STATE && item < ITEM_STATE + STATE_SLOTS;
}

/* the hotkeys' entries on the controls page */
static bool is_hotkey_item(int item)
{
	return item >= ITEM_FAST_FORWARD_KEY && item <= ITEM_SLOT_NEXT_KEY;
}

static int item_hotkey(int item)
{
	return HOTKEY_FAST_FORWARD + (item - ITEM_FAST_FORWARD_KEY);
}

/* ---- the entries ---- */

static void add_items(const int *list, size_t count)
{
	for (size_t index = 0; index < count; index++)
		items[item_count++] = list[index];
}

static void build_items(void)
{
	item_count = 0;
	if (page == PAGE_FRONT)
	{
		static const int front_items[] = { ITEM_VERSION, ITEM_START_GAME, ITEM_TRAINING, ITEM_REPLAYS,
			ITEM_ACHIEVEMENTS, ITEM_STATISTICS, ITEM_SETTINGS, ITEM_QUIT };

		if (update_found)
			items[item_count++] = ITEM_UPDATE;    /* (first: seen at once) */
		add_items(front_items, sizeof(front_items) / sizeof(front_items[0]));
		update_listed = update_found;
	}
	else if (page == PAGE_UPDATE)
	{
		/* (asked; while it downloads and installs, only BACK: the download goes on) */
		const int state = updater_state();

		if (state == UPDATER_AVAILABLE || state == UPDATER_FAILED)
		{
			items[item_count++] = ITEM_UPDATE_YES;
			items[item_count++] = ITEM_UPDATE_NO;
		}
		else
			items[item_count++] = ITEM_BACK;
		update_listed = state;
	}
	else if (page == PAGE_MAIN && front)
	{
		/* (the main menu's SETTINGS: what can be set before a game) */
		static const int settings_items[] = { ITEM_SOUND, ITEM_GAME, ITEM_GRAPHICS, ITEM_CONTROLS, ITEM_BACK };

		add_items(settings_items, sizeof(settings_items) / sizeof(settings_items[0]));
	}
	else if (page == PAGE_SOUND)
	{
		static const int sound_items[] = { ITEM_VOLUME, ITEM_MUSIC_VOLUME, ITEM_EFFECTS_VOLUME, ITEM_VOICES_VOLUME,
			ITEM_HQ_MUSIC, ITEM_EXTRACT_MUSIC, ITEM_BACK };

		add_items(sound_items, sizeof(sound_items) / sizeof(sound_items[0]));
	}
	else if (page == PAGE_TRAINING)
	{
		static const int training_items[] = { ITEM_T_STAGE, ITEM_T_POINT, ITEM_T_SHIP, ITEM_T_STYLE, ITEM_T_POWER,
			ITEM_T_BOMBS, ITEM_T_SPEED, ITEM_T_RETRY, ITEM_T_START, ITEM_BACK };

		add_items(training_items, sizeof(training_items) / sizeof(training_items[0]));
	}
	else if (page == PAGE_REPLAYS)
	{
		for (int replay = 0; replay < replay_count; replay++)
			items[item_count++] = ITEM_REPLAY + replay;
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_ACHIEVEMENTS)
	{
		for (int index = 0; index < achievements_count(); index++)
			items[item_count++] = ITEM_ACHIEVEMENT + index;
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_STATS)
	{
		const int lines = stats_lines();

		for (int line = 0; line < lines && item_count < 120; line++)
			items[item_count++] = ITEM_STAT_LINE + line;
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_STATES)
	{
		for (int slot = 0; slot < STATE_SLOTS; slot++)
			items[item_count++] = ITEM_STATE + slot;
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_STATE_MENU)
	{
		items[item_count++] = ITEM_STATE_SAVE_HERE;
		if (host.state_used(state_chosen))
		{
			items[item_count++] = ITEM_STATE_LOAD_IT;
			items[item_count++] = ITEM_STATE_RENAME;
			items[item_count++] = ITEM_STATE_DELETE;
		}
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_STATE_DELETE)
	{
		static const int delete_items[] = { ITEM_DELETE_NO, ITEM_STATE_DELETE_YES };

		add_items(delete_items, sizeof(delete_items) / sizeof(delete_items[0]));
	}
	else if (page == PAGE_RENAME)
		items[item_count++] = ITEM_STATE_RENAME;
	else if (page == PAGE_EXTRACT)
		items[item_count++] = ITEM_BACK;    /* (the name typed is drawn instead: menu_draw) */
	else if (page == PAGE_REPLAY_MENU)
	{
		static const int replay_items[] = { ITEM_WATCH, ITEM_DELETE, ITEM_BACK };

		add_items(replay_items, sizeof(replay_items) / sizeof(replay_items[0]));
	}
	else if (page == PAGE_DELETE)
	{
		static const int delete_items[] = { ITEM_DELETE_NO, ITEM_DELETE_YES };

		add_items(delete_items, sizeof(delete_items) / sizeof(delete_items[0]));
	}
	else if (page == PAGE_SAVE_REPLAY)
	{
		static const int question_items[] = { ITEM_YES, ITEM_NO };

		add_items(question_items, sizeof(question_items) / sizeof(question_items[0]));
	}
	else if (page == PAGE_MAIN && host.in_replay && host.in_replay())
	{
		static const int replay_game_items[] = { ITEM_RESUME, ITEM_STOP_REPLAY, ITEM_SOUND, ITEM_GRAPHICS,
			ITEM_MAIN_MENU, ITEM_QUIT };

		add_items(replay_game_items, sizeof(replay_game_items) / sizeof(replay_game_items[0]));
	}
	else if (page == PAGE_MAIN && host.in_training && host.in_training())
	{
		/* (a training game's: its place again and its page; no RESET: the training is its own; save states too,
		   issue #7: one loaded goes on as a training game, RETRY to its place) */
		static const int training_game_items[] = { ITEM_RESUME, ITEM_RETRY_TRAINING, ITEM_TRAINING_MENU,
			ITEM_SAVE_STATE, ITEM_LOAD_STATE, ITEM_STATE_SLOT, ITEM_SOUND, ITEM_GAME, ITEM_GRAPHICS, ITEM_CONTROLS,
			ITEM_MAIN_MENU, ITEM_QUIT };

		add_items(training_game_items, sizeof(training_game_items) / sizeof(training_game_items[0]));
	}
	else if (page == PAGE_MAIN)
	{
		static const int main_items[] = { ITEM_RESUME, ITEM_RESET, ITEM_SOUND, ITEM_SAVE_STATE, ITEM_LOAD_STATE,
			ITEM_STATE_SLOT, ITEM_GAME, ITEM_GRAPHICS, ITEM_CONTROLS, ITEM_MAIN_MENU, ITEM_QUIT };

		add_items(main_items, sizeof(main_items) / sizeof(main_items[0]));
	}
	else if (page == PAGE_GAME)
	{
		static const int game_items[] = { ITEM_DIFFICULTY, ITEM_TIMING, ITEM_HITBOX, ITEM_AURA, ITEM_BULLETS,
			ITEM_FREE_PLAY, ITEM_HIGH_SCORES, ITEM_SKIP_WARNING, ITEM_FRONT_AT_START, ITEM_CHECK_UPDATES, ITEM_SLOWDOWN,
			ITEM_AUTO_FIRE, ITEM_AUTOBOMB, ITEM_FAST_SPEED, ITEM_TEST_MODE, ITEM_CHEATS, ITEM_BACK };

		for (size_t index = 0; index < sizeof(game_items) / sizeof(game_items[0]); index++)
			if (!(front && game_items[index] == ITEM_TEST_MODE))    /* (no game running to hold the switch for) */
				items[item_count++] = game_items[index];
	}
	else if (page == PAGE_CHEATS)
	{
		/* the cheat file's that the game can have (they write its RAM) */
		for (int cheat = 0; cheat < cheats_count() && item_count < 120; cheat++)
			if (cheats_usable(cheat))
				items[item_count++] = ITEM_CHEAT + cheat;
		items[item_count++] = ITEM_BACK;
	}
	else if (page == PAGE_GRAPHICS)
	{
		static const int graphics_items[] = { ITEM_SCALING, ITEM_SMOOTH, ITEM_FILTER, ITEM_FILTER_LAYERS,
			ITEM_SCANLINES, ITEM_CRT, ITEM_CRT_CURVE, ITEM_BG_DIM,
			ITEM_VSYNC, ITEM_RENDERER, ITEM_FPS, ITEM_PANELS, ITEM_ROTATE, ITEM_SCALE, ITEM_FULLSCREEN, ITEM_MONITOR, ITEM_BACK };

		add_items(graphics_items, sizeof(graphics_items) / sizeof(graphics_items[0]));
	}
	else
	{
		for (int action = 0; action < ACTIONS; action++)
			items[item_count++] = ITEM_ACTION + action;
		for (int item = ITEM_FAST_FORWARD_KEY; item <= ITEM_SLOT_NEXT_KEY; item++)
			items[item_count++] = item;
		items[item_count++] = ITEM_DEADZONE;
		items[item_count++] = ITEM_OPPOSITE;
		items[item_count++] = ITEM_DEFAULTS;
		items[item_count++] = ITEM_BACK;
	}
	if (selected >= item_count)
		selected = item_count - 1;
}

static void save(void)
{
	const char *const problem = settings_save(host.file, host.path);

	if (problem)
		fprintf(stderr, "%s: %s\n", host.path, problem);
}

static void close_menu(void)
{
	if (page == PAGE_RENAME)
		SDL_StopTextInput();
	ui_sound_preview_stop();
	open = false;
	just_closed = true;
	capture = -1;
}

/* the key or button names as the menu shows them */
static const char *pad_label(pad_input input)
{
	static const struct { int button; const char *label; } labels[] = {
		{ SDL_CONTROLLER_BUTTON_A, "A" }, { SDL_CONTROLLER_BUTTON_B, "B" }, { SDL_CONTROLLER_BUTTON_X, "X" },
		{ SDL_CONTROLLER_BUTTON_Y, "Y" }, { SDL_CONTROLLER_BUTTON_BACK, "VIEW" },
		{ SDL_CONTROLLER_BUTTON_GUIDE, "XBOX" }, { SDL_CONTROLLER_BUTTON_START, "START" },
		{ SDL_CONTROLLER_BUTTON_LEFTSTICK, "LS" }, { SDL_CONTROLLER_BUTTON_RIGHTSTICK, "RS" },
		{ SDL_CONTROLLER_BUTTON_LEFTSHOULDER, "LB" }, { SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, "RB" },
		{ SDL_CONTROLLER_BUTTON_DPAD_UP, "D-UP" }, { SDL_CONTROLLER_BUTTON_DPAD_DOWN, "D-DOWN" },
		{ SDL_CONTROLLER_BUTTON_DPAD_LEFT, "D-LEFT" }, { SDL_CONTROLLER_BUTTON_DPAD_RIGHT, "D-RIGHT" },
		{ SDL_CONTROLLER_BUTTON_MISC1, "SHARE" },
	};

	static char plain[16];

	if (input.kind == PAD_TRIGGER)
		return input.index == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? "LT" : "RT";
	if (input.kind == PAD_JOY_BUTTON || input.kind == PAD_JOY_AXIS || input.kind == PAD_JOY_HAT)
	{
		pads_menu_name(input, plain, sizeof(plain));    /* (a joystick read as it is: BTN 3, AXIS 2+, HAT UP) */
		return plain;
	}
	if (input.kind != PAD_BUTTON)
		return "-";
	for (size_t index = 0; index < sizeof(labels) / sizeof(labels[0]); index++)
		if (labels[index].button == input.index)
			return labels[index].label;
	return "PAD";
}

static void key_label(SDL_Scancode key, char *out, size_t size)
{
	const char *const name = key == SDL_SCANCODE_UNKNOWN ? "-" : SDL_GetScancodeName(key);

	snprintf(out, size, "%s", *name ? name : "?");
	for (char *letter = out; *letter; letter++)
		*letter = (char)toupper((unsigned char)*letter);
}

/* ---- changing the settings (in use and the file's) ---- */

/* a choice of 'count' moved by 'step', stopping at the ends, or round to the start (wrap) */
static int cycle(int value, int count, int step, bool wrap)
{
	value += step;
	if (value >= count)
		return wrap ? 0 : count - 1;
	if (value < 0)
		return wrap ? count - 1 : 0;
	return value;
}

static int clamp(int value, int low, int high)
{
	return value < low ? low : value > high ? high : value;
}

/* a setting changed: by 'step' (left -1, right +1, stopping at the ends), or by A (wrap: round to the start) */
static void change(int item, int step, bool wrap)
{
	settings *const in_use = host.options, *const file = host.file;

	if (is_cheat(item))
	{
		cheats_set(item - ITEM_CHEAT, !cheats_on(item - ITEM_CHEAT));    /* (for this run: not saved) */
		return;
	}
	switch (item)
	{
	case ITEM_SLOWDOWN:
		in_use->slowdown = file->slowdown = !in_use->slowdown;    /* (main.c puts it in use: game_program.c) */
		break;
	case ITEM_SKIP_WARNING:
		in_use->skip_warning = file->skip_warning = !in_use->skip_warning;
		break;
	case ITEM_FRONT_AT_START:
		in_use->main_menu = file->main_menu = !in_use->main_menu;
		break;
	case ITEM_CHECK_UPDATES:
		in_use->check_updates = file->check_updates = !in_use->check_updates;    /* (from the next start) */
		break;
	case ITEM_HITBOX:
		in_use->hitbox = file->hitbox = !in_use->hitbox;
		break;
	case ITEM_AURA:
		in_use->aura = file->aura = !in_use->aura;
		break;
	case ITEM_BULLETS:
		in_use->bullets = file->bullets = !in_use->bullets;
		break;
	case ITEM_T_STAGE:
		in_use->training_stage = file->training_stage = cycle(in_use->training_stage, TRAINING_STAGES, step, wrap);
		break;
	case ITEM_T_POINT:
		/* (START and BOSS; 2-7: BOSS, Hachi, and TRUE LAST BOSS, Hibachi) */
		in_use->training_point = file->training_point = in_use->training_stage == TRAINING_AREA_7
			? (training_place(in_use->training_stage, in_use->training_point) == TRAINING_TRUE_LAST
				? TRAINING_BOSS : TRAINING_TRUE_LAST)
			: (training_place(in_use->training_stage, in_use->training_point) == TRAINING_BOSS
				? TRAINING_START : TRAINING_BOSS);
		break;
	case ITEM_T_SHIP:
		in_use->training_ship = file->training_ship = cycle(in_use->training_ship, 3, step, wrap);
		break;
	case ITEM_T_STYLE:
		in_use->training_laser = file->training_laser = !in_use->training_laser;
		break;
	case ITEM_T_POWER:
		/* (1-4, MAX, ON PACE) */
		in_use->training_power = file->training_power = cycle(in_use->training_power, 6, step, wrap);
		break;
	case ITEM_T_BOMBS:
		in_use->training_max_bombs = file->training_max_bombs = !in_use->training_max_bombs;
		break;
	case ITEM_T_RETRY:
		in_use->training_retry = file->training_retry = !in_use->training_retry;
		break;
	case ITEM_T_SPEED:
		/* (50-100% in steps of 10: from 100 up, 50) */
		in_use->training_speed = file->training_speed = wrap && in_use->training_speed >= 100 ? 50
			: clamp(in_use->training_speed + step * 10, 50, 100);
		break;
	case ITEM_HIGH_SCORES:
		in_use->save_high_scores = file->save_high_scores = !in_use->save_high_scores;
		break;
	case ITEM_FREE_PLAY:
		in_use->free_play = file->free_play = !in_use->free_play;
		break;
	case ITEM_TIMING:
		in_use->arcade_timing = file->arcade_timing = !in_use->arcade_timing;
		break;
	case ITEM_AUTO_FIRE:
		in_use->c_button_full_auto = file->c_button_full_auto = !in_use->c_button_full_auto;
		host.apply_auto_fire();
		break;
	case ITEM_AUTOBOMB:
		in_use->autobomb = file->autobomb = !in_use->autobomb;
		break;
	case ITEM_DIFFICULTY:
	{
		/* the test mode's GAME DIFFICULTY: EEPROM word 4, bits 8-9 (0 NORMAL, 1 EASY, 2 HARD, 3 VERY HARD), read by
		   the game at its reset (each stage's base rank, $101968, from its table at 005092); in the order the menu
		   goes through them: easy, normal, hard, very hard. The EEPROM: kept in its file by main.c */
		static const unsigned order[4] = { 1u, 0u, 2u, 3u };
		const unsigned now = cave_board.eeprom.words[DIFFICULTY_WORD] >> 8 & 3u;
		int at = 0;

		while (order[at] != now)
			at++;
		at = (at + (step < 0 ? 3 : 1)) % 4;
		cave_board.eeprom.words[DIFFICULTY_WORD] =
			(uint16_t)((cave_board.eeprom.words[DIFFICULTY_WORD] & ~0x0300u) | order[at] << 8);
		host.apply_auto_fire();    /* (the EEPROM saved now, as the auto-fire's change saves it; that bit as it was) */
		return;    /* (not a setting of the file's) */
	}
	case ITEM_FAST_SPEED:
	{
		/* the speeds the menu offers (the file may hold any of 2-16: the next one up or down from it) */
		static const int speeds[] = { 2, 3, 4, 8, 16 };
		const int count = (int)(sizeof(speeds) / sizeof(speeds[0]));
		int at = 0;

		while (at < count - 1 && speeds[at] < in_use->fast_forward_speed)
			at++;
		if (step > 0 && speeds[at] <= in_use->fast_forward_speed)
			at = at == count - 1 ? (wrap ? 0 : at) : at + 1;
		else if (step < 0)
			at = at > 0 ? at - 1 : 0;
		in_use->fast_forward_speed = file->fast_forward_speed = speeds[at];
		break;
	}
	case ITEM_VOLUME:
		in_use->volume = wrap && in_use->volume >= 100 ? 0 : clamp(in_use->volume + step * 5, 0, 100);
		file->volume = in_use->volume;
		ui_sound_preview(UI_PREVIEW_MUSIC);    /* (heard as it changes: the music, at the volume being set) */
		break;
	case ITEM_HQ_MUSIC:
		in_use->hq_music = file->hq_music = !in_use->hq_music;
		if (host.apply_hq_music)
			host.apply_hq_music();
		break;
	case ITEM_MUSIC_VOLUME:
	case ITEM_EFFECTS_VOLUME:
	case ITEM_VOICES_VOLUME:
	{
		/* (applied by main.c each frame: cave_sound_set_level) */
		int *const now = item == ITEM_MUSIC_VOLUME ? &in_use->music_volume
			: item == ITEM_EFFECTS_VOLUME ? &in_use->effects_volume : &in_use->voices_volume;
		int *const kept = item == ITEM_MUSIC_VOLUME ? &file->music_volume
			: item == ITEM_EFFECTS_VOLUME ? &file->effects_volume : &file->voices_volume;

		*now = wrap && *now >= 100 ? 0 : clamp(*now + step * 5, 0, 100);
		*kept = *now;
		/* (heard as it changes: an example of the group, at its level) */
		ui_sound_preview(item == ITEM_MUSIC_VOLUME ? UI_PREVIEW_MUSIC : item == ITEM_EFFECTS_VOLUME
			? UI_PREVIEW_EFFECTS : UI_PREVIEW_VOICES);
		break;
	}
	case ITEM_SCALE:
		in_use->scale = wrap && in_use->scale >= 8 ? 1 : clamp(in_use->scale + step, 1, 8);
		file->scale = in_use->scale;
		host.apply_window();
		break;
	case ITEM_FULLSCREEN:
	{
		/* OFF, BORDERLESS, EXCLUSIVE */
		int at = !in_use->fullscreen ? 0 : in_use->exclusive ? 2 : 1;

		at = wrap ? (at + 1) % 3 : clamp(at + step, 0, 2);
		in_use->fullscreen = file->fullscreen = at != 0;
		if (at != 0)
			in_use->exclusive = file->exclusive = at == 2;
		host.apply_window();
		break;
	}
	case ITEM_MONITOR:
	{
		/* MAIN, then each monitor connected (and the one set, if it isn't now): the window moves to it at once */
		const int connected = SDL_GetNumVideoDisplays();
		const int last = clamp(connected > in_use->monitor ? connected : in_use->monitor, 1, SETTINGS_MONITORS);

		in_use->monitor = wrap ? (in_use->monitor + 1) % (last + 1) : clamp(in_use->monitor + step, 0, last);
		file->monitor = in_use->monitor;
		host.apply_window();
		break;
	}
	case ITEM_OPPOSITE:
		in_use->last_direction_wins = file->last_direction_wins = !in_use->last_direction_wins;
		break;
	case ITEM_DEADZONE:
		in_use->stick_dead[player] = file->stick_dead[player] =
			wrap && in_use->stick_dead[player] >= 95 ? 5 : clamp(in_use->stick_dead[player] + step * 5, 5, 95);
		break;
	case ITEM_SCALING:
		in_use->scaling = file->scaling = cycle(in_use->scaling, VIDEO_SCALINGS, step, wrap);
		break;
	case ITEM_SMOOTH:
		in_use->smooth = file->smooth = !in_use->smooth;
		host.apply_video();
		break;
	case ITEM_FILTER:
		in_use->filter = file->filter = cycle(in_use->filter, SCALERS, step, wrap);
		host.apply_video();
		break;
	case ITEM_FILTER_LAYERS:
		in_use->filter_layers = file->filter_layers = !in_use->filter_layers;
		break;
	case ITEM_SCANLINES:
		in_use->scanlines = file->scanlines = cycle(in_use->scanlines, 4, step, wrap);
		break;
	case ITEM_CRT:
		/* (OFF, then 10% to 100% by 10: a percentage from the file in between goes to the next step) */
		in_use->crt = file->crt = step > 0 ? (in_use->crt >= 100 ? (wrap ? 0 : 100) : (in_use->crt / 10 + 1) * 10)
			: in_use->crt <= 0 ? (wrap ? 100 : 0) : (in_use->crt - 1) / 10 * 10;
		break;
	case ITEM_CRT_CURVE:
		/* (AS CRT, FLAT, then 10% to 100% by 10, as the CRT's) */
		in_use->crt_curve = file->crt_curve = step > 0
			? (in_use->crt_curve >= 100 ? (wrap ? -1 : 100) : in_use->crt_curve < 0 ? 0 : (in_use->crt_curve / 10 + 1) * 10)
			: in_use->crt_curve < 0 ? (wrap ? 100 : -1) : in_use->crt_curve == 0 ? -1 : (in_use->crt_curve - 1) / 10 * 10;
		break;
	case ITEM_BG_DIM:
		in_use->background_dim = file->background_dim = cycle(in_use->background_dim / 10, 8, step, wrap) * 10;
		break;
	case ITEM_STATE_SLOT:
		host.state_slot(step);
		return;    /* (not a setting: not saved) */
	case ITEM_VSYNC:
		in_use->vsync = file->vsync = !in_use->vsync;
		host.apply_video();
		break;
	case ITEM_FPS:
		in_use->show_fps = file->show_fps = !in_use->show_fps;
		break;
	case ITEM_RENDERER:
		in_use->renderer = file->renderer = cycle(in_use->renderer, RENDERERS, step, wrap);
		menu_notice("USED FROM THE NEXT START");
		break;
	case ITEM_PANELS:
		in_use->side_panels = file->side_panels = cycle(in_use->side_panels, PANEL_STYLES, step, wrap);
		host.apply_window();    /* (the window wider or narrower for them) */
		break;
	case ITEM_ROTATE:
		in_use->rotate = file->rotate = cycle(in_use->rotate, ROTATIONS, step, wrap);
		host.apply_window();    /* (the window's shape turns with it) */
		break;
	default:
		return;
	}
	save();
}

/* to a page, on its first entry */
static void to_page(int to)
{
	page = to;
	selected = 0;
	build_items();
}

/* back to the page before, on the entry that opened this one */
static void replays_page(int at);

static void states_page(int at);

static void back(void)
{
	if (page == PAGE_EXTRACT)
	{
		/* (back to the sound page, on EXTRACT MUSIC; a copy still going goes on) */
		if (host.extract_music_reset)
			host.extract_music_reset();
		page = PAGE_SOUND;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_EXTRACT_MUSIC; selected++)
			;
		return;
	}
	if (page == PAGE_RENAME)
	{
		/* (the name as it was: back to the slot's page, on RENAME) */
		SDL_StopTextInput();
		page = PAGE_STATE_MENU;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_STATE_RENAME; selected++)
			;
		return;
	}
	if (page == PAGE_STATE_MENU || page == PAGE_STATE_DELETE)
	{
		states_page(state_chosen);
		return;
	}
	if (page == PAGE_STATES)
	{
		/* (back to the options, on STATE SLOT) */
		page = PAGE_MAIN;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_STATE_SLOT; selected++)
			;
		return;
	}
	if (page == PAGE_REPLAY_MENU || page == PAGE_DELETE)
	{
		replays_page(replay_chosen);
		return;
	}
	if (page == PAGE_REPLAYS || page == PAGE_ACHIEVEMENTS || page == PAGE_STATS)
	{
		/* (back to the main menu, on the entry that opened it) */
		const int opened_by = page == PAGE_REPLAYS ? ITEM_REPLAYS : page == PAGE_STATS ? ITEM_STATISTICS
			: ITEM_ACHIEVEMENTS;

		page = PAGE_FRONT;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != opened_by; selected++)
			;
		return;
	}
	if (page == PAGE_UPDATE)
	{
		/* (back to the main menu, on UPDATE) */
		page = PAGE_FRONT;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_UPDATE; selected++)
			;
		return;
	}
	if (page == PAGE_TRAINING)
	{
		/* (back to the main menu, on TRAINING) */
		page = PAGE_FRONT;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_TRAINING; selected++)
			;
		return;
	}
	if (page == PAGE_MAIN && front)
	{
		/* (the main menu's SETTINGS: back to the main menu, on SETTINGS) */
		page = PAGE_FRONT;
		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_SETTINGS; selected++)
			;
		return;
	}
	{
	const int opened_by = page == PAGE_GRAPHICS ? ITEM_GRAPHICS : page == PAGE_GAME ? ITEM_GAME
		: page == PAGE_SOUND ? ITEM_SOUND : page == PAGE_CHEATS ? ITEM_CHEATS : ITEM_CONTROLS;

	page = page == PAGE_CHEATS ? PAGE_GAME : PAGE_MAIN;
	build_items();
	for (selected = 0; selected < item_count - 1 && items[selected] != opened_by; selected++)
		;
	}
}

static void choose(int item)
{
	switch (item)
	{
	case ITEM_RESUME:
		close_menu();
		break;
	case ITEM_START_GAME:
		front = false;
		close_menu();    /* (the game starts: it runs from its reset, as the board switched on) */
		break;
	case ITEM_VERSION:
		/* the other version, from its reset (main.c: its data, EEPROM and high scores) */
		if (host.version && host.set_version)
			host.set_version(!host.version());
		break;
	case ITEM_SETTINGS:
		to_page(PAGE_MAIN);
		break;
	case ITEM_TRAINING:
		to_page(PAGE_TRAINING);
		break;
	case ITEM_REPLAYS:
		replays_page(0);
		break;
	case ITEM_ACHIEVEMENTS:
		to_page(PAGE_ACHIEVEMENTS);
		break;
	case ITEM_STATISTICS:
		to_page(PAGE_STATS);
		break;
	case ITEM_UPDATE:
		to_page(PAGE_UPDATE);
		break;
	case ITEM_UPDATE_YES:
		updater_download();    /* (on its thread: the page shows how far it is) */
		build_items();
		selected = 0;
		break;
	case ITEM_UPDATE_NO:
		back();
		break;
	case ITEM_WATCH:
		if (host.play_replay(replays[replay_chosen].file))
		{
			front = false;
			close_menu();
		}
		break;
	case ITEM_DELETE:
		to_page(PAGE_DELETE);
		break;
	case ITEM_DELETE_YES:
		menu_notice(replay_delete(replays[replay_chosen].file) ? "REPLAY DELETED" : "IT COULD NOT BE DELETED");
		replays_page(replay_chosen);
		break;
	case ITEM_DELETE_NO:
		to_page(page == PAGE_STATE_DELETE ? PAGE_STATE_MENU : PAGE_REPLAY_MENU);
		break;
	case ITEM_STATE_SLOT:
		states_page(host.state_slot(0));
		break;
	case ITEM_STATE_SAVE_HERE:
	case ITEM_STATE_LOAD_IT:
		host.state_slot(state_chosen - host.state_slot(0));
		close_menu();
		host.state(item == ITEM_STATE_SAVE_HERE);
		break;
	case ITEM_STATE_RENAME:
		if (page == PAGE_RENAME)
		{
			/* (the name typed kept: its spaces at the ends left off) */
			char name[STATE_NAME_MAX + 1];
			int from = 0, to = (int)strlen(rename_text);

			while (rename_text[from] == ' ')
				from++;
			while (to > from && rename_text[to - 1] == ' ')
				to--;
			snprintf(name, sizeof(name), "%.*s", to - from, rename_text + from);
			host.state_rename(state_chosen, name);
			back();
			break;
		}
		snprintf(rename_text, sizeof(rename_text), "%s", host.state_name(state_chosen));
		rename_cursor = (int)strlen(rename_text);
		rename_began = SDL_GetTicks();
		SDL_StartTextInput();
		to_page(PAGE_RENAME);
		break;
	case ITEM_STATE_DELETE:
		to_page(PAGE_STATE_DELETE);
		break;
	case ITEM_EXTRACT_MUSIC:
		to_page(PAGE_EXTRACT);
		break;
	case ITEM_STATE_DELETE_YES:
		host.state_delete(state_chosen);
		menu_notice("STATE DELETED");
		states_page(state_chosen);
		break;
	case ITEM_YES:
	case ITEM_NO:
		host.keep_replay(item == ITEM_YES);
		close_menu();
		break;
	case ITEM_STOP_REPLAY:
		host.stop_replay();
		break;
	case ITEM_T_START:
		training_failed = 0;
		training_pending = 2;    /* (LOADING... on the screen first: menu_draw runs it a frame later) */
		break;
	case ITEM_RETRY_TRAINING:
		host.retry_training();
		close_menu();
		break;
	case ITEM_TRAINING_MENU:
		host.main_menu();
		menu_open_training();
		break;
	case ITEM_MAIN_MENU:
		host.main_menu();
		menu_open_front();
		break;
	case ITEM_RESET:
		host.reset();
		close_menu();
		break;
	case ITEM_TEST_MODE:
		host.test_mode();
		close_menu();
		break;
	case ITEM_CONTROLS:
		to_page(PAGE_CONTROLS);
		break;
	case ITEM_GRAPHICS:
		to_page(PAGE_GRAPHICS);
		break;
	case ITEM_GAME:
		to_page(PAGE_GAME);
		break;
	case ITEM_CHEATS:
		to_page(PAGE_CHEATS);
		break;
	case ITEM_SOUND:
		to_page(PAGE_SOUND);
		break;
	case ITEM_QUIT:
		host.quit();
		close_menu();
		break;
	case ITEM_SAVE_STATE:
	case ITEM_LOAD_STATE:
		close_menu();
		host.state(item == ITEM_SAVE_STATE);
		break;
	case ITEM_DEFAULTS:
	{
		/* the player's keys, buttons and stick, and the hotkeys, as the port had them before the file */
		settings defaults;

		settings_defaults(&defaults);
		for (settings *s = host.options; s; s = s == host.options ? host.file : NULL)
		{
			memcpy(s->keys[player], defaults.keys[player], sizeof(defaults.keys[player]));
			memcpy(s->buttons[player], defaults.buttons[player], sizeof(defaults.buttons[player]));
			s->stick_dead[player] = defaults.stick_dead[player];
			s->left_stick[player] = defaults.left_stick[player];
			for (int hotkey = HOTKEY_FAST_FORWARD; hotkey <= HOTKEY_SLOT_NEXT; hotkey++)
			{
				memcpy(s->hot_keys[hotkey], defaults.hot_keys[hotkey], sizeof(defaults.hot_keys[hotkey]));
				memcpy(s->hot_buttons[hotkey], defaults.hot_buttons[hotkey], sizeof(defaults.hot_buttons[hotkey]));
			}
		}
		save();
		break;
	}
	case ITEM_BACK:
		back();
		break;
	default:
		if (item >= ITEM_REPLAY && item < ITEM_ACHIEVEMENT)
		{
			replay_chosen = item - ITEM_REPLAY;
			to_page(PAGE_REPLAY_MENU);
			break;
		}
		if (is_state(item))
		{
			/* (the slot chosen is the one F5 and F8 use from now on too) */
			state_chosen = item - ITEM_STATE;
			host.state_slot(state_chosen - host.state_slot(0));
			to_page(PAGE_STATE_MENU);
			break;
		}
		if (is_action(item) || is_hotkey_item(item))
		{
			capture = item;
			capture_frames = CAPTURE_FRAMES;
		}
		else
			change(item, 1, true);
		break;
	}
}

/* the name being typed: up and down change the letter at the cursor, left and right move it; A keeps the name, B
   leaves it as it was */
static void rename_navigate(int nav)
{
	const int length = (int)strlen(rename_text);
	static const char chars[] = STATE_NAME_CHARS;
	const int count = (int)sizeof(chars) - 1;

	if (nav == NAV_UP || nav == NAV_DOWN)
	{
		if (rename_cursor >= length)
		{
			if (length >= STATE_NAME_MAX)
				return;
			rename_text[length] = ' ';    /* (at the end: a letter added) */
			rename_text[length + 1] = '\0';
		}
		{
			const char *const at = strchr(chars, rename_text[rename_cursor]);
			const int index = at ? (int)(at - chars) : 0;

			rename_text[rename_cursor] = chars[(index + (nav == NAV_UP ? 1 : count - 1)) % count];
		}
		ui_sound_play(UI_SOUND_MOVE);
	}
	else if (nav == NAV_LEFT && rename_cursor > 0)
	{
		rename_cursor--;
		ui_sound_play(UI_SOUND_MOVE);
	}
	else if (nav == NAV_RIGHT && rename_cursor < length && rename_cursor < STATE_NAME_MAX - 1)
	{
		rename_cursor++;
		ui_sound_play(UI_SOUND_MOVE);
	}
	else if (nav == NAV_CHOOSE)
	{
		ui_sound_play(UI_SOUND_CHOOSE);
		choose(ITEM_STATE_RENAME);
	}
	else if (nav == NAV_BACK || nav == NAV_CLOSE)
	{
		ui_sound_play(UI_SOUND_BACK);
		back();
	}
}

/* the character before the cursor taken out (Backspace; X on the gamepad), or the one at it (Delete) */
static void rename_erase(bool before)
{
	const int at = before ? rename_cursor - 1 : rename_cursor;

	if (at < 0 || at >= (int)strlen(rename_text))
		return;
	memmove(rename_text + at, rename_text + at + 1, strlen(rename_text + at));
	if (before)
		rename_cursor--;
}

/* typed text put in at the cursor: the font's characters only, upper case */
static void rename_type(const char *text)
{
	for (; *text; text++)
	{
		const char ch = (char)toupper((unsigned char)*text);
		const int length = (int)strlen(rename_text);

		if (ch == '\0' || !strchr(STATE_NAME_CHARS, ch) || length >= STATE_NAME_MAX)
			continue;
		memmove(rename_text + rename_cursor + 1, rename_text + rename_cursor, (size_t)(length - rename_cursor + 1));
		rename_text[rename_cursor] = ch;
		if (rename_cursor < STATE_NAME_MAX - 1)
			rename_cursor++;
		else
			rename_cursor = length + 1 < STATE_NAME_MAX ? length + 1 : STATE_NAME_MAX - 1;
	}
}

static void navigate(int nav)
{
	const int item = items[selected];

	if (page == PAGE_RENAME)
	{
		if (nav != NAV_NONE)
			rename_navigate(nav);
		return;
	}

	/* (the menu's sounds, ui_sound.h: the cursor's, a choice's, going back's) */
	if (nav == NAV_UP || nav == NAV_DOWN || nav == NAV_LEFT || nav == NAV_RIGHT)
	{
		if (page != PAGE_SOUND)
			ui_sound_play(UI_SOUND_MOVE);    /* (the SOUND page: its example is heard instead) */
	}
	else if (nav == NAV_CHOOSE)
		ui_sound_play(item == ITEM_BACK || item == ITEM_RESUME || item == ITEM_NO || item == ITEM_DELETE_NO
			|| item == ITEM_UPDATE_NO ? UI_SOUND_BACK : UI_SOUND_CHOOSE);
	else if ((nav == NAV_BACK || nav == NAV_CLOSE) && page != PAGE_FRONT)
		ui_sound_play(UI_SOUND_BACK);
	switch (nav)
	{
	case NAV_UP:
		selected = (selected + item_count - 1) % item_count;
		break;
	case NAV_DOWN:
		selected = (selected + 1) % item_count;
		break;
	case NAV_LEFT:
	case NAV_RIGHT:
		if (page == PAGE_STATES)
		{
			/* (a page of the list at a time: right down 15 slots, left up 15) */
			selected += nav == NAV_RIGHT ? REPLAY_ROWS : -REPLAY_ROWS;
			if (selected < 0)
				selected = 0;
			if (selected > STATE_SLOTS - 1)
				selected = STATE_SLOTS - 1;
		}
		else if (page == PAGE_CONTROLS && item != ITEM_DEADZONE)
			player ^= 1;
		else
			change(item, nav == NAV_RIGHT ? 1 : -1, false);
		break;
	case NAV_CHOOSE:
		choose(item);
		break;
	case NAV_BACK:
		if (page == PAGE_FRONT)
			break;    /* (the main menu stays until a game starts) */
		if (page == PAGE_SAVE_REPLAY)
		{
			choose(ITEM_NO);
			break;
		}
		if (page != PAGE_MAIN || front)
			back();
		else
			close_menu();
		break;
	case NAV_CLOSE:
		if (page == PAGE_SAVE_REPLAY)
		{
			choose(ITEM_NO);
			break;
		}
		if (front)
		{
			if (page != PAGE_FRONT)
				menu_open_front();    /* (from its settings: back to the main menu, not into a game) */
			break;
		}
		close_menu();
		break;
	}
}

/* ---- remapping: the next key or button is the action's ---- */

/* the keys and buttons of the item being remapped, in 's' */
static SDL_Scancode *captured_keys(settings *s)
{
	return is_hotkey_item(capture) ? s->hot_keys[item_hotkey(capture)] : s->keys[player][capture - ITEM_ACTION];
}

static pad_input *captured_buttons(settings *s)
{
	return is_hotkey_item(capture) ? s->hot_buttons[item_hotkey(capture)]
		: s->buttons[player][capture - ITEM_ACTION];
}

static void bind_key(SDL_Scancode key)
{
	SDL_Scancode keys[BINDINGS_MAX] = { key };

	memcpy(captured_keys(host.options), keys, sizeof(keys));
	memcpy(captured_keys(host.file), keys, sizeof(keys));
	capture = -1;
	save();
}

static bool plain_kind(pad_input input)
{
	return input.kind == PAD_JOY_BUTTON || input.kind == PAD_JOY_AXIS || input.kind == PAD_JOY_HAT;
}

/* the new binding, and the action's others of the other kind kept (a gamepad's named buttons beside a plain
   joystick's: either device works) */
static void bind_pad(pad_input input)
{
	pad_input inputs[BINDINGS_MAX] = { input };
	const pad_input *const had = captured_buttons(host.options);

	for (int index = 0, kept = 1; index < BINDINGS_MAX && kept < BINDINGS_MAX; index++)
		if (had[index].kind != PAD_NONE && plain_kind(had[index]) != plain_kind(input))
			inputs[kept++] = had[index];

	memcpy(captured_buttons(host.options), inputs, sizeof(inputs));
	memcpy(captured_buttons(host.file), inputs, sizeof(inputs));
	capture = -1;
	save();
}

static bool capture_event(const SDL_Event *event)
{
	pad_input plain;

	if (pads_capture(event, &plain))
		bind_pad(plain);    /* (a joystick SDL has no layout for: its button, hat or axis by number) */
	else if (event->type == SDL_KEYDOWN && !event->key.repeat)
	{
		if (event->key.keysym.scancode == SDL_SCANCODE_ESCAPE)
			capture = -1;    /* (cancel) */
		else
			bind_key(event->key.keysym.scancode);
	}
	else if (event->type == SDL_CONTROLLERBUTTONDOWN)
		bind_pad((pad_input){ PAD_BUTTON, event->cbutton.button, 0 });
	else if (event->type == SDL_CONTROLLERAXISMOTION && event->caxis.value > 16384
			&& (event->caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT || event->caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT))
		bind_pad((pad_input){ PAD_TRIGGER, event->caxis.axis, 0 });
	return true;
}

/* ---- the menu's own input ---- */

void menu_init(const menu_host *menu)
{
	host = *menu;
}

bool menu_is_open(void)
{
	return open;
}

void menu_open(void)
{
	open = true;
	front = false;
	page = PAGE_MAIN;
	selected = 0;
	capture = -1;
	held_direction = NAV_NONE;
	build_items();
}

void menu_open_front(void)
{
	menu_open();
	front = true;
	page = PAGE_FRONT;
	build_items();
	selected = 0;    /* (on START GAME) */
}

void menu_open_training(void)
{
	menu_open_front();
	page = PAGE_TRAINING;
	build_items();
	for (selected = 0; selected < item_count - 1 && items[selected] != ITEM_T_START; selected++)
		;    /* (on START TRAINING: again at once) */
}

/* the replays page, its list read again, on the replay at 'at' (or the last) */
static void replays_page(int at)
{
	replay_count = replay_list(replays, REPLAYS_LISTED);
	page = PAGE_REPLAYS;
	build_items();
	selected = at < item_count - 1 ? at : item_count - 1;
	if (selected > 0 && selected >= replay_count && replay_count > 0)
		selected = replay_count - 1;
}

/* the save states' list, on the slot at 'at' */
static void states_page(int at)
{
	page = PAGE_STATES;
	build_items();
	selected = at >= 0 && at < STATE_SLOTS ? at : 0;
}

void menu_open_replays(void)
{
	menu_open_front();
	replays_page(0);
}

void menu_ask_save_replay(void)
{
	open = true;
	front = false;
	page = PAGE_SAVE_REPLAY;
	selected = 0;
	capture = -1;
	held_direction = NAV_NONE;
	build_items();
}

bool menu_in_front(void)
{
	return open && front;
}

bool menu_just_closed(void)
{
	const bool closed = just_closed;

	just_closed = false;
	return closed;
}

bool menu_event(const SDL_Event *event)
{
	if (!open)
		return false;
	if (capture >= 0)
		return capture_event(event);
	if (event->type == SDL_DROPFILE)
	{
		/* a file dropped on the window: on EXTRACT MUSIC's page, the disc to copy the music of */
		if (page == PAGE_EXTRACT && host.extract_music)
		{
			int track, tracks, percent;

			if (!host.extract_music_state || host.extract_music_state(&track, &tracks, &percent) != 1)
				host.extract_music(event->drop.file);
		}
		SDL_free(event->drop.file);
		return true;
	}
	if (page == PAGE_RENAME)
	{
		/* the name: typed with the keys (the arrows, Backspace, Delete, Enter to keep it, Escape to leave it), or
		   the gamepad's d-pad (menu_tick), A to keep it, B to leave it, X to take a letter out */
		if (event->type == SDL_TEXTINPUT)
		{
			if (SDL_TICKS_PASSED(event->text.timestamp, rename_began) && event->text.timestamp != rename_began)
				rename_type(event->text.text);
		}
		else if (event->type == SDL_KEYDOWN)
		{
			const SDL_Scancode key = event->key.keysym.scancode;

			if (key == SDL_SCANCODE_UP)
				rename_navigate(NAV_UP);
			else if (key == SDL_SCANCODE_DOWN)
				rename_navigate(NAV_DOWN);
			else if (key == SDL_SCANCODE_LEFT)
				rename_navigate(NAV_LEFT);
			else if (key == SDL_SCANCODE_RIGHT)
				rename_navigate(NAV_RIGHT);
			else if (key == SDL_SCANCODE_BACKSPACE)
				rename_erase(true);
			else if (key == SDL_SCANCODE_DELETE)
				rename_erase(false);
			else if (key == SDL_SCANCODE_HOME)
				rename_cursor = 0;
			else if (key == SDL_SCANCODE_END)
				rename_cursor = (int)strlen(rename_text) < STATE_NAME_MAX ? (int)strlen(rename_text) : STATE_NAME_MAX - 1;
			else if (event->key.repeat)
				;
			else if (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER)
				rename_navigate(NAV_CHOOSE);
			else if (key == SDL_SCANCODE_ESCAPE)
				rename_navigate(NAV_BACK);
		}
		else if (event->type == SDL_CONTROLLERBUTTONDOWN)
		{
			const int button = event->cbutton.button;

			if (button == SDL_CONTROLLER_BUTTON_A || button == SDL_CONTROLLER_BUTTON_START)
				rename_navigate(NAV_CHOOSE);
			else if (button == SDL_CONTROLLER_BUTTON_B || button == SDL_CONTROLLER_BUTTON_BACK)
				rename_navigate(NAV_BACK);
			else if (button == SDL_CONTROLLER_BUTTON_X)
				rename_erase(true);
		}
		else if (pads_plain_button(event) >= 0)
		{
			const int button = pads_plain_button(event);

			if (button == 0)
				rename_navigate(NAV_CHOOSE);
			else if (button == 1)
				rename_navigate(NAV_BACK);
		}
		return true;
	}
	if (event->type == SDL_KEYDOWN)
	{
		const SDL_Scancode key = event->key.keysym.scancode;
		int nav = NAV_NONE;

		if (key == SDL_SCANCODE_UP)
			nav = NAV_UP;
		else if (key == SDL_SCANCODE_DOWN)
			nav = NAV_DOWN;
		else if (key == SDL_SCANCODE_LEFT)
			nav = NAV_LEFT;
		else if (key == SDL_SCANCODE_RIGHT)
			nav = NAV_RIGHT;
		else if (event->key.repeat)
			nav = NAV_NONE;    /* (only the arrows repeat) */
		else if (key == SDL_SCANCODE_RETURN || key == SDL_SCANCODE_KP_ENTER || key == SDL_SCANCODE_Z
				|| key == SDL_SCANCODE_SPACE)
			nav = NAV_CHOOSE;
		else if (key == SDL_SCANCODE_BACKSPACE || key == SDL_SCANCODE_X)
			nav = NAV_BACK;
		else if (key == SDL_SCANCODE_ESCAPE)
			nav = NAV_CLOSE;
		navigate(nav);
	}
	else if (event->type == SDL_CONTROLLERBUTTONDOWN)
	{
		const int button = event->cbutton.button;

		if (button == SDL_CONTROLLER_BUTTON_A || button == SDL_CONTROLLER_BUTTON_START)
			navigate(NAV_CHOOSE);
		else if (button == SDL_CONTROLLER_BUTTON_B)
			navigate(NAV_BACK);
		else if (button == SDL_CONTROLLER_BUTTON_BACK)
			navigate(NAV_CLOSE);
		/* (the d-pad is read in menu_tick, with the stick, for their repeats) */
	}
	else if (pads_plain_button(event) >= 0)
	{
		/* a joystick read as it is (pads.h): its first button chooses, its second goes back (its d-pad and stick
		   in menu_tick) */
		const int button = pads_plain_button(event);

		if (button == 0)
			navigate(NAV_CHOOSE);
		else if (button == 1)
			navigate(NAV_BACK);
	}
	return true;
}

/* the direction the gamepads' and joysticks' d-pads and sticks point */
static int pad_direction(void)
{
	static const int navs[5] = { NAV_NONE, NAV_UP, NAV_DOWN, NAV_LEFT, NAV_RIGHT };

	for (int index = 0; index < 2; index++)
	{
		const int direction = pads_direction(&host.pads[index], STICK_DEAD);

		if (direction)
			return navs[direction];
	}
	return NAV_NONE;
}

static unsigned ticker_frames;    /* menu_tick's count: a long line scrolls with it (put_ticker_y) */

void menu_tick(void)
{
	int direction;

	if (!open)
		return;
	ticker_frames++;
	{
		/* the SOUND page's example stops as its entry is left (another entry, page or the menu closed) */
		static int previewed = -1;
		const int now = page == PAGE_SOUND ? items[selected] : -1;

		if (now != previewed)
			ui_sound_preview_stop();
		previewed = now;
	}
	if (updater_state() == UPDATER_AVAILABLE)
		update_found = true;
	if (page == PAGE_FRONT && update_listed != update_found)
	{
		/* (the check has found a newer release while the main menu was up: its entry added, the choice kept) */
		const int was = items[selected];

		build_items();
		for (selected = 0; selected < item_count - 1 && items[selected] != was; selected++)
			;
	}
	if (page == PAGE_UPDATE)
	{
		if (updater_state() == UPDATER_READY && host.install_update)
			host.install_update();    /* (the files put in place and the program closed to start again, or FAILED) */
		if (update_listed != updater_state())
		{
			build_items();
			selected = 0;
		}
	}
	if (capture >= 0)
	{
		if (--capture_frames <= 0)
			capture = -1;    /* (nothing pressed: no change) */
		return;
	}
	direction = pad_direction();
	if (direction != held_direction)
	{
		held_direction = direction;
		held_frames = 0;
		navigate(direction);
	}
	else if (direction != NAV_NONE && ++held_frames >= REPEAT_FIRST && (held_frames - REPEAT_FIRST) % REPEAT_NEXT == 0)
		navigate(direction);
}

/* ---- drawing ---- */

static uint32_t shade(uint32_t colour, int percent)
{
	const uint32_t r = (colour >> 16 & 255u) * (uint32_t)percent / 100u, g = (colour >> 8 & 255u) * (uint32_t)percent / 100u,
		b = (colour & 255u) * (uint32_t)percent / 100u;

	return r << 16 | g << 8 | b;
}

/* a tile's pen at (tx, ty): MAME's layout_8x8x8, as video.c reads the layer (a pixel's low nibble in one byte, its
   high nibble in the next) */
static unsigned tile_pen(const uint8_t *tile, int tx, int ty)
{
	const uint8_t *const pair = &tile[ty * 8 + (tx >> 1) * 2];
	const unsigned shift = (tx & 1) ? 0u : 4u;

	return (unsigned)((pair[1] >> shift & 15u) << 4 | (pair[0] >> shift & 15u));
}

/* character 'ch' at pixel (x, y) of the picture, 'scale' times its size */
static void put_glyph(uint32_t *out, int x, int y, char ch, uint32_t colour, int scale)
{
	static const int pens[16] = { 0, 100, 92, 84, 76, 68, 60, 60, 60, 60, 60, 60, 60, 60, 60, -1 };
	const int code = toupper((unsigned char)ch);
	const uint8_t *tile;

	if (code <= 0x20 || code >= 0x60 || x < 0 || x + 8 * scale > PICTURE_W || y < 0 || y + 8 * scale > PICTURE_H
			|| !rom_set.layer[2])
		return;
	tile = rom_set.layer[2] + code * 64;
	for (int i = 0; i < 8; i++)          /* the picture's x within the character: the tile's row */
		for (int j = 0; j < 8; j++)      /* its y: the tile's column, from the right */
		{
			const unsigned pen = tile_pen(tile, 7 - j, i);
			uint32_t value;

			if (pen == 0)
				continue;
			value = pen >= 16 ? shade(colour, 60) : pens[pen] < 0 ? 0x101018u : shade(colour, pens[pen]);
			for (int dy = 0; dy < scale; dy++)
				for (int dx = 0; dx < scale; dx++)
					out[(y + j * scale + dy) * PICTURE_W + x + i * scale + dx] = value;
		}
}

static void put_char_y(uint32_t *out, int column, int y, char ch, uint32_t colour)
{
	if (column >= 0 && column < COLUMNS)
		put_glyph(out, column * 8, y, ch, colour, 1);
}

static void put_text_y(uint32_t *out, int column, int y, const char *text, uint32_t colour)
{
	for (; *text; text++, column++)
		put_char_y(out, column, y, *text, colour);
}

static void put_right_y(uint32_t *out, int right_column, int y, const char *text, uint32_t colour)
{
	put_text_y(out, right_column - (int)strlen(text) + 1, y, text, colour);
}

/* a line centred to the pixel (an odd number of letters half a letter off the columns) */
static void put_centre_y(uint32_t *out, int y, const char *text, uint32_t colour)
{
	for (int x = (PICTURE_W - (int)strlen(text) * 8) / 2; *text; text++, x += 8)
		put_glyph(out, x, y, *text, colour, 1);
}

/* A line too long for the picture (an achievement's description: DoDonPachi Recomp issue #13): COLUMNS - 2 of its
   letters at a time, from its start for a moment, then on a letter every TICKER_STEP frames to its end, a moment there,
   and from the start again. A line that fits is centred, as put_centre_y */
#define TICKER_STEP 6
#define TICKER_HOLD 75

static const char *ticker_text;    /* the line scrolled: ticker_frames counts from when it was first shown */

static void put_ticker_y(uint32_t *out, int y, const char *text, uint32_t colour)
{
	const int length = (int)strlen(text), shown = COLUMNS - 2;
	char window[COLUMNS + 1];
	int offset;

	if (length <= COLUMNS)
	{
		put_centre_y(out, y, text, colour);
		return;
	}
	if (text != ticker_text)
	{
		ticker_text = text;
		ticker_frames = 0;
	}
	{
		const unsigned steps = (unsigned)(length - shown);
		const unsigned at = ticker_frames % (2u * TICKER_HOLD + steps * TICKER_STEP);

		offset = at < TICKER_HOLD ? 0 : at >= TICKER_HOLD + steps * TICKER_STEP ? (int)steps
			: (int)((at - TICKER_HOLD) / TICKER_STEP);
	}
	snprintf(window, sizeof(window), "%.*s", shown, text + offset);
	put_centre_y(out, y, window, colour);
}

static void put_centre(uint32_t *out, int row, const char *text, uint32_t colour)
{
	put_centre_y(out, row * 8, text, colour);
}

static void fill(uint32_t *out, int x0, int y0, int x1, int y1, uint32_t colour)
{
	for (int y = y0; y < y1; y++)
		for (int x = x0; x < x1; x++)
			out[y * PICTURE_W + x] = colour;
}

/* ---- the notice ---- */

#define NOTICE_FRAMES 100

static char notice[COLUMNS + 1];
static int notice_frames;

void menu_notice(const char *text)
{
	snprintf(notice, sizeof(notice), "%s", text);
	notice_frames = NOTICE_FRAMES;
}

void menu_notice_for(const char *text, int frames)
{
	snprintf(notice, sizeof(notice), "%s", text);
	notice_frames = frames;
}

const uint32_t *menu_with_notice(const uint32_t *picture)
{
	static uint32_t out[PICTURE_W * PICTURE_H];
	const int width = (int)strlen(notice), column = (COLUMNS - width) / 2, row = 5;

	if (notice_frames <= 0 || !notice[0])
		return picture;    /* (none, or taken away: menu_notice("")) */
	notice_frames--;
	memcpy(out, picture, sizeof(out));
	/* a dark band under it */
	for (int y = row * 8 - 3; y < row * 8 + 11; y++)
		for (int x = column * 8 - 6; x < (column + width) * 8 + 6; x++)
			if (x >= 0 && x < PICTURE_W && y >= 0 && y < PICTURE_H)
				out[y * PICTURE_W + x] = 0x000000u;
	put_text_y(out, column, row * 8, notice, GOLD);
	return out;
}

void menu_put_meter(uint32_t *picture, const char *const *lines, int count)
{
	int widest = 0;

	for (int line = 0; line < count; line++)
		if ((int)strlen(lines[line]) > widest)
			widest = (int)strlen(lines[line]);
	if (widest > COLUMNS)
		widest = COLUMNS;
	{
		const int left = PICTURE_W - widest * 8 - 2, top = PICTURE_H - count * 10 - 2;

		fill(picture, left - 2, top - 2, PICTURE_W, PICTURE_H, 0x000000u);
		for (int line = 0; line < count; line++)
			for (int at = 0; lines[line][at] && at < widest; at++)
				put_glyph(picture, left + at * 8, top + line * 10, lines[line][at], line ? WHITE : GOLD, 1);
	}
}

void menu_put_speed(uint32_t *picture, int percent)
{
	char text[16];
	int width, left;

	snprintf(text, sizeof(text), "SPEED %d%%", percent);
	width = (int)strlen(text) * 8;
	left = (PICTURE_W - width) / 2;
	fill(picture, left - 2, PICTURE_H - 12, left + width + 2, PICTURE_H, 0x000000u);
	for (int at = 0; text[at]; at++)
		put_glyph(picture, left + at * 8, PICTURE_H - 10, text[at], CYAN, 1);
}

/* ---- the entries' names and values ---- */

static const char *item_label(int item)
{
	if (is_state(item))
	{
		/* a slot: its number and name ("  7 2-3 TYPE-A SHOT") */
		static char label[40];

		snprintf(label, sizeof(label), "%3d %s", item - ITEM_STATE + 1, host.state_name(item - ITEM_STATE));
		return label;
	}
	if (item >= ITEM_STAT_LINE)
		return stats_label(item - ITEM_STAT_LINE);
	if (item >= ITEM_ACHIEVEMENT)
		return achievements_name(item - ITEM_ACHIEVEMENT);
	if (item >= ITEM_REPLAY && item < ITEM_ACHIEVEMENT)
	{
		/* a replay: its date, "11-18 18:40" */
		static char date[16];

		snprintf(date, sizeof(date), "%.11s", replays[item - ITEM_REPLAY].date + 5);
		return date;
	}
	if (is_hotkey_item(item))
	{
		static const char *const names[] = { "FAST FWD", "SAVE STATE", "LOAD STATE", "PREV SLOT", "NEXT SLOT" };

		return names[item - ITEM_FAST_FORWARD_KEY];
	}
	if (is_cheat(item))
	{
		/* the cheat file's name, made to fit beside its ON / OFF ("Maximum" as "Max") */
		static char name[64];
		const char *const full = cheats_name(item - ITEM_CHEAT), *const longer = strstr(full, "Maximum");

		if (longer)
			snprintf(name, sizeof(name), "%.*sMax%s", (int)(longer - full), full, longer + 7);
		else
			snprintf(name, sizeof(name), "%s", full);
		name[19] = '\0';
		return name;
	}
	if (item == ITEM_VERSION && host.version && host.version() == 1)
		return "VERSION: JAPAN";
	if (item == ITEM_UPDATE)
	{
		static char label[40];

		snprintf(label, sizeof(label), "UPDATE TO V%s", updater_latest());
		return label;
	}
	if (item == ITEM_UPDATE_YES && updater_state() == UPDATER_FAILED)
		return "TRY AGAIN";
	return is_action(item) ? action_labels[item - ITEM_ACTION] : item_labels[item];
}

static void item_value(int item, char *out, size_t size)
{
	const settings *const s = host.options;

	out[0] = '\0';
	if (is_state(item))
	{
		snprintf(out, size, "%s", host.state_used(item - ITEM_STATE) ? "" : "EMPTY");
		return;
	}
	if (item >= ITEM_STAT_LINE)
	{
		const char *const value = stats_value(item - ITEM_STAT_LINE);

		snprintf(out, size, "%s", value ? value : "");
		return;
	}
	if (item >= ITEM_ACHIEVEMENT)
	{
		snprintf(out, size, "%s", achievements_date(item - ITEM_ACHIEVEMENT) ? "DONE" : "");
		return;
	}
	if (item >= ITEM_REPLAY && item < ITEM_ACHIEVEMENT)
	{
		/* its furthest stage and score (the score as the game shows it: its last digit 0) */
		const replay_info *const r = &replays[item - ITEM_REPLAY];

		if (r->all_clear)
			snprintf(out, size, "ALL %lu0", (unsigned long)r->score);
		else
			snprintf(out, size, "%d-%d %lu0", r->stage / 6 + 1, r->stage % 6 + 1, (unsigned long)r->score);
		return;
	}
	switch (item)
	{
	case ITEM_SLOWDOWN:
		snprintf(out, size, "%s", s->slowdown ? "ON" : "OFF");
		break;
	case ITEM_SKIP_WARNING:
		snprintf(out, size, "%s", s->skip_warning ? "ON" : "OFF");
		break;
	case ITEM_FRONT_AT_START:
		snprintf(out, size, "%s", s->main_menu ? "ON" : "OFF");
		break;
	case ITEM_CHECK_UPDATES:
		snprintf(out, size, "%s", s->check_updates ? "ON" : "OFF");
		break;
	case ITEM_HITBOX:
		snprintf(out, size, "%s", s->hitbox ? "ON" : "OFF");
		break;
	case ITEM_AURA:
		snprintf(out, size, "%s", s->aura ? "ON" : "OFF");
		break;
	case ITEM_BULLETS:
		snprintf(out, size, "%s", s->bullets ? "ON" : "OFF");
		break;
	case ITEM_T_STAGE:
		if (s->training_stage == TRAINING_AREA_7)
			snprintf(out, size, "2-7");    /* (the second loop's hidden Area 7) */
		else
			snprintf(out, size, "%d-%d", s->training_stage / 6 + 1, s->training_stage % 6 + 1);
		break;
	case ITEM_T_POINT:
	{
		const int point = training_place(s->training_stage, s->training_point);

		if (s->training_stage == TRAINING_AREA_7)
			snprintf(out, size, "%s", point == TRAINING_TRUE_LAST ? "HIBACHI (TLB)" : "HACHI");
		else
			snprintf(out, size, "%s", point == TRAINING_BOSS ? "BOSS" : "START");
		break;
	}
	case ITEM_T_SHIP:
		snprintf(out, size, "TYPE-%c", 'A' + s->training_ship);
		break;
	case ITEM_T_STYLE:
		snprintf(out, size, "%s", s->training_laser ? "LASER" : "SHOT");
		break;
	case ITEM_T_POWER:
		if (s->training_power == TRAINING_POWER_ON_PACE)
		{
			/* (what it gives at the place chosen: "ON PACE (2)") */
			const int power = training_on_pace(s->training_stage, s->training_point);

			if (power >= TRAINING_MAX_POWER)
				snprintf(out, size, "ON PACE (MAX)");
			else
				snprintf(out, size, "ON PACE (%d)", power + 1);
		}
		else if (s->training_power >= TRAINING_MAX_POWER)
			snprintf(out, size, "MAX");
		else
			snprintf(out, size, "%d", s->training_power + 1);
		break;
	case ITEM_T_SPEED:
		snprintf(out, size, "%d%%%s", s->training_speed, s->training_speed == 100 ? " (ARCADE)" : "");
		break;
	case ITEM_T_BOMBS:
		snprintf(out, size, "%s", s->training_max_bombs ? "6 (MAX)" : "3");
		break;
	case ITEM_T_RETRY:
		snprintf(out, size, "%s", s->training_retry ? "ON" : "OFF");
		break;
	case ITEM_HIGH_SCORES:
		snprintf(out, size, "%s", s->save_high_scores ? "ON" : "OFF");
		break;
	case ITEM_FREE_PLAY:
		snprintf(out, size, "%s", s->free_play ? "ON" : "OFF");
		break;
	case ITEM_TIMING:
		snprintf(out, size, "%s", s->arcade_timing ? "ARCADE" : "FAST");
		break;
	case ITEM_AUTO_FIRE:
		snprintf(out, size, "%s", s->c_button_full_auto ? "ON" : "OFF");
		break;
	case ITEM_AUTOBOMB:
		snprintf(out, size, "%s", s->autobomb ? "ON" : "OFF");
		break;
	case ITEM_DIFFICULTY:
	{
		static const char *const names[4] = { "NORMAL", "EASY", "HARD", "VERY HARD" };

		snprintf(out, size, "%s", names[cave_board.eeprom.words[DIFFICULTY_WORD] >> 8 & 3u]);
		break;
	}
	case ITEM_FAST_SPEED:
		snprintf(out, size, "%dX", s->fast_forward_speed);
		break;
	case ITEM_VOLUME:
		snprintf(out, size, "%d%%", s->volume);
		break;
	case ITEM_MUSIC_VOLUME:
		snprintf(out, size, "%d%%", s->music_volume);
		break;
	case ITEM_EFFECTS_VOLUME:
		snprintf(out, size, "%d%%", s->effects_volume);
		break;
	case ITEM_VOICES_VOLUME:
		snprintf(out, size, "%d%%", s->voices_volume);
		break;
	case ITEM_HQ_MUSIC:
		snprintf(out, size, "%s", !s->hq_music ? "OFF" : host.hq_music_status ? host.hq_music_status() : "ON");
		break;
	case ITEM_EXTRACT_MUSIC:
	{
		int track, tracks, percent;

		if (host.extract_music_state && host.extract_music_state(&track, &tracks, &percent) == 1)
			snprintf(out, size, "%d%%", percent);
		break;
	}
	case ITEM_SCALE:
		snprintf(out, size, "%dX", s->scale);
		break;
	case ITEM_FULLSCREEN:
		snprintf(out, size, "%s", !s->fullscreen ? "OFF" : s->exclusive ? "EXCLUSIVE" : "BORDERLESS");
		break;
	case ITEM_MONITOR:
	{
		SDL_Rect bounds;

		if (s->monitor <= 0)
			snprintf(out, size, "MAIN");
		else if (s->monitor > SDL_GetNumVideoDisplays() || SDL_GetDisplayBounds(s->monitor - 1, &bounds) != 0)
			snprintf(out, size, "%d: NOT FOUND", s->monitor);
		else
			snprintf(out, size, "%d: %dX%d", s->monitor, bounds.w, bounds.h);
		break;
	}
	case ITEM_CONTROLS:
	case ITEM_GRAPHICS:
	case ITEM_GAME:
	case ITEM_CHEATS:
	case ITEM_SOUND:
		snprintf(out, size, ">");
		break;
	case ITEM_DEADZONE:
		snprintf(out, size, "%d%%", s->stick_dead[player]);
		break;
	case ITEM_OPPOSITE:
		snprintf(out, size, "%s", s->last_direction_wins ? "LAST WINS" : "BOTH");
		break;
	case ITEM_SCALING:
		snprintf(out, size, "%s", settings_scaling_names[s->scaling]);
		break;
	case ITEM_SMOOTH:
		snprintf(out, size, "%s", s->smooth ? "ON" : "OFF");
		break;
	case ITEM_FILTER:
		snprintf(out, size, "%s", scaler_name(s->filter));
		break;
	case ITEM_FILTER_LAYERS:
		/* (xBR blends: by layer it can't, so it stays on the whole picture) */
		snprintf(out, size, "%s", !s->filter_layers ? "OFF" : scaler_by_layer(s->filter) || s->filter == SCALER_OFF
			? "ON" : "NO (XBR)");
		break;
	case ITEM_SCANLINES:
		snprintf(out, size, "%s", settings_scanline_names[s->scanlines]);
		break;
	case ITEM_CRT:
		if (s->crt > 0)
			snprintf(out, size, "%d%%", s->crt);
		else
			snprintf(out, size, "OFF");
		break;
	case ITEM_CRT_CURVE:
	{
		if (s->crt_curve > 0)
			snprintf(out, size, "%d%%", s->crt_curve);
		else
			snprintf(out, size, "%s", s->crt_curve == 0 ? "FLAT" : "AS CRT");
		break;
	}
	case ITEM_BG_DIM:
		if (s->background_dim)
			snprintf(out, size, "%d%%", s->background_dim);
		else
			snprintf(out, size, "OFF");
		break;
	case ITEM_STATE_SLOT:
	{
		const int slot = host.state_slot(0);

		snprintf(out, size, "%d%s", slot + 1, !host.state_used(slot) ? " (EMPTY)" : "");
		break;
	}
	case ITEM_VSYNC:
		snprintf(out, size, "%s", s->vsync ? "ON" : "OFF");
		break;
	case ITEM_FPS:
		snprintf(out, size, "%s", s->show_fps ? "ON" : "OFF");
		break;
	case ITEM_RENDERER:
		snprintf(out, size, "%s", settings_renderer_names[s->renderer]);
		break;
	case ITEM_PANELS:
		snprintf(out, size, "%s", s->side_panels == PANELS_GADGETS ? "GADGETS" : s->side_panels == PANELS_CLASSIC
			? "CLASSIC" : "OFF");
		break;
	case ITEM_ROTATE:
		snprintf(out, size, "%s", s->rotate == ROTATE_NONE ? "OFF" : settings_rotate_names[s->rotate]);
		break;
	default:
		if (is_cheat(item))
			snprintf(out, size, "%s", cheats_on(item - ITEM_CHEAT) ? "ON" : "OFF");
		else if (is_action(item) || is_hotkey_item(item))
		{
			const bool hotkey = is_hotkey_item(item);
			char key[32];

			key_label(hotkey ? s->hot_keys[item_hotkey(item)][0] : s->keys[player][item - ITEM_ACTION][0], key,
				sizeof(key));
			if (strlen(key) > 10)
				key[10] = '\0';
			snprintf(out, size, "%s / %s", key,
				pad_label(hotkey ? s->hot_buttons[item_hotkey(item)][0] : s->buttons[player][item - ITEM_ACTION][0]));
		}
		break;
	}
}

/* A gap above the entry at 'index' of the page's list (a group's first: QUIT, MAIN MENU, BACK, SCALE, ...) */
static bool gap_before(int index)
{
	const int item = items[index];

	return (item == ITEM_QUIT && !(index > 0 && items[index - 1] == ITEM_MAIN_MENU)) || item == ITEM_MAIN_MENU
		|| item == ITEM_BACK || item == ITEM_FAST_FORWARD_KEY || item == ITEM_DEADZONE
		|| item == ITEM_SCALE || item == ITEM_SAVE_STATE || item == ITEM_GAME
		|| item == ITEM_T_START || (item == ITEM_SOUND && index > 0 && items[index - 1] == ITEM_TRAINING_MENU);
}

static void put_hints(uint32_t *out, const char *first, const char *second)
{
	const int y = (PANEL_TOP + PANEL_ROWS - 3) * 8;

	put_text_y(out, (COLUMNS - (int)strlen(first)) / 2, y, first, GREY);
	put_text_y(out, (COLUMNS - (int)strlen(second)) / 2, y + 11, second, GREY);
}

/* the first of the cheats (or replays) shown (the list scrolled to keep the choice in it), and how many there are */
static int cheats_first(int *total)
{
	const int rows = page == PAGE_CHEATS ? CHEAT_ROWS : page == PAGE_ACHIEVEMENTS ? ACHIEVEMENT_ROWS : REPLAY_ROWS;
	const int cheats = item_count - 1, chosen = selected < cheats ? selected : cheats - 1;
	int first = chosen - rows / 2;

	if (first > cheats - rows)
		first = cheats - rows;
	if (first < 0)
		first = 0;
	*total = cheats;
	return first;
}

/* ---- the main menu: the title over a dark sky, its entries ---- */

/* the bee (the game's own sprite, from the player's ROM set: a frame of its flight, 32 x 32) at (x, y), head up; its
   colours made here (the game's palette is not set up before it runs): gold, brighter for its
   lower pens, as the bee's own palette goes */
#define BEE_CODE 0x4496u

static void put_bee(uint32_t *out, int x, int y)
{
	if (!rom_set.sprites)
		return;
	for (int row = 0; row < 32; row++)
		for (int column = 0; column < 32; column++)
		{
			const uint32_t pixel = (BEE_CODE << 8) + (uint32_t)((31 - column) * 32 + (31 - row));
			const uint8_t byte = rom_set.sprites[(pixel >> 1) & (rom_set_region_size(CAVE_ROM_SPRITES) - 1u)];
			const unsigned pen = (pixel & 1u) ? (byte & 15u) : (byte >> 4);
			uint32_t colour;

			if (!pen || x + column < 0 || x + column >= PICTURE_W || y + row < 0 || y + row >= PICTURE_H)
				continue;
			if (pen == 1u)
				colour = 0xFFFFFFu;
			else if (pen < 12u)
				colour = shade(GOLD, 110 - (int)pen * 9);
			else
				colour = shade(0xC0E000u, 130 - (int)pen * 8);
			out[(y + row) * PICTURE_W + x + column] = colour;
		}
}

/* a BCD score as the game shows it (its last digit, the continues, left as 0), with commas */
static void score_text(char *out, size_t size, const unsigned char *bcd)
{
	char digits[16];
	int length = 0, at = 0;

	for (int byte = 0; byte < 4; byte++)
	{
		digits[length++] = (char)('0' + (bcd[byte] >> 4));
		digits[length++] = (char)('0' + (bcd[byte] & 15));
	}
	digits[length++] = '0';
	digits[length] = '\0';
	while (at < length - 1 && digits[at] == '0')
		at++;
	{
		char grouped[24];
		int put = 0;

		for (int i = at; i < length; i++)
		{
			grouped[put++] = digits[i];
			if ((length - 1 - i) % 3 == 0 && i < length - 1)
				grouped[put++] = ',';
		}
		grouped[put] = '\0';
		snprintf(out, size, "%s", grouped);
	}
}

static void draw_front(uint32_t *out)
{
	static const char title[] = "DODONPACHI";
	const int scale = 2, title_w = (int)strlen(title) * 8 * scale, title_x = (PICTURE_W - title_w) / 2;
	const unsigned char *const table = hiscore_table();

	for (int y = 0; y < PICTURE_H; y++)
	{
		/* dark red to black (the game's colours), with a few fixed stars */
		const uint32_t red = (uint32_t)(44 - y * 36 / PICTURE_H);

		for (int x = 0; x < PICTURE_W; x++)
		{
			const unsigned hash = (unsigned)(x * 73856093u ^ y * 19349663u);

			out[y * PICTURE_W + x] = hash % 997u == 0u ? 0xA09088u : red << 16 | (red / 4u) << 8 | red / 3u;
		}
	}
	put_centre(out, 2, rom_set.version ? "ARCADE  JAPANESE VERSION" : "ARCADE  INTERNATIONAL VERSION", GREY);
	/* the title between two bees, its shadow under it */
	put_bee(out, title_x - 36, 46);
	put_bee(out, title_x + title_w + 4, 46);
	for (int at = 0; title[at]; at++)
		put_glyph(out, title_x + at * 8 * scale + 2, 56, title[at], 0x300800u, scale);
	for (int at = 0; title[at]; at++)
		put_glyph(out, title_x + at * 8 * scale, 54, title[at], GOLD, scale);
	put_centre_y(out, 80, "R E C O M P", GREY);
	/* the high score kept (the file's #1) */
	if (table)
	{
		char score[24];

		score_text(score, sizeof(score), table);
		put_centre_y(out, 104, "HIGH SCORE", GREY);
		put_centre_y(out, 116, score, WHITE);
	}
	for (int index = 0; index < item_count; index++)
	{
		const bool chosen = index == selected;
		const char *const label = item_label(items[index]);
		const int x = (PICTURE_W - (int)strlen(label) * 8) / 2, y = 156 + index * (item_count > 7 ? 17 : 20);

		if (chosen)
		{
			put_glyph(out, x - 16, y, '>', GOLD, 1);
			put_glyph(out, x + ((int)strlen(label) + 1) * 8, y, '<', GOLD, 1);
		}
		put_centre_y(out, y, label, chosen ? GOLD : items[index] == ITEM_UPDATE ? CYAN : WHITE);
	}
	if (notice_frames > 0)
	{
		notice_frames--;
		put_centre(out, 33, notice, CYAN);
	}
	put_centre(out, 37, "A: CHOOSE", GREY);
#ifdef DDONPACH_VERSION
	{
		/* the version, small in the corner (CMake's project version) */
		char version[24];

		snprintf(version, sizeof(version), "V%s", DDONPACH_VERSION);
		put_text_y(out, COLUMNS - (int)strlen(version), PICTURE_H - 10, version, GREY);
	}
#endif
}

/* the update's page: the versions, and what is asked or how far it is */
static void draw_update(uint32_t *out)
{
	const int state = updater_state();
	char line[64];

	put_centre(out, PANEL_TOP + 1, "UPDATE", GOLD);
#ifdef DDONPACH_VERSION
	snprintf(line, sizeof(line), "V%s  >  V%s", DDONPACH_VERSION, updater_latest());
#else
	snprintf(line, sizeof(line), "V%s", updater_latest());
#endif
	put_centre(out, PANEL_TOP + 3, line, WHITE);
	if (state == UPDATER_AVAILABLE)
	{
		put_centre(out, PANEL_TOP + 6, "DOWNLOAD AND INSTALL IT?", WHITE);
		put_centre(out, PANEL_TOP + 8, "THE PROGRAM STARTS AGAIN", GREY);
		put_centre(out, PANEL_TOP + 10, "SETTINGS, SCORES, REPLAYS", GREY);
		put_centre(out, PANEL_TOP + 12, "AND THE ROM ARE KEPT", GREY);
		put_centre(out, PANEL_TOP + 14, "(NOTES: GITHUB RELEASES)", GREY);
	}
	else if (state == UPDATER_DOWNLOADING || state == UPDATER_READY)
	{
		const int percent = state == UPDATER_READY ? 100 : updater_progress();
		const int left = PANEL_LEFT * 8 + 24, right = (PANEL_RIGHT + 1) * 8 - 24, y = (PANEL_TOP + 9) * 8;

		snprintf(line, sizeof(line), state == UPDATER_READY ? "INSTALLING..." : "DOWNLOADING  %d%%", percent);
		put_centre(out, PANEL_TOP + 6, line, CYAN);
		fill(out, left, y, right, y + 8, 0x3C2028u);
		fill(out, left, y, left + (right - left) * percent / 100, y + 8, GOLD);
	}
	else if (state == UPDATER_FAILED)
	{
		/* (why, in capitals, broken into lines of the panel's width) */
		const char *why = updater_problem();
		int row = PANEL_TOP + 6;

		put_centre(out, row, "IT DID NOT WORK:", GOLD);
		for (row += 2; *why && row < PANEL_TOP + 15; row++)
		{
			size_t length = strlen(why), cut = length;

			if (length > 26)
			{
				for (cut = 26; cut > 0 && why[cut] != ' '; cut--)
					;
				if (cut == 0)
					cut = 26;
			}
			for (size_t at = 0; at < cut; at++)
				line[at] = (char)toupper((unsigned char)why[at]);
			line[cut] = '\0';
			put_centre(out, row, line, WHITE);
			why += cut;
			while (*why == ' ')
				why++;
		}
	}
}

/* ---- the help: what the chosen entry does, on the right side panel while a page is up (menu_help) ---- */

static const char *item_help(int item)
{
	if (is_action(item))
		return "THE KEYS AND GAMEPAD BUTTONS FOR THIS. A: SET A NEW ONE (PRESS IT: A KEY, A GAMEPAD'S BUTTON, OR ANY "
			"JOYSTICK'S BUTTON, D-PAD OR STICK), LEFT / RIGHT: THE OTHER PLAYER.";
	if (is_cheat(item))
	{
		/* an own cheat: what it does; then, as for the file's, what a cheat costs */
		static char text[512];

		snprintf(text, sizeof(text), "%s ON FOR THIS RUN ONLY. WHILE ANY CHEAT IS ON: NO HIGH SCORES, STAGE BESTS, "
			"ACHIEVEMENTS, STATISTICS OR REPLAYS.", cheats_own(item - ITEM_CHEAT) ? cheats_help(item - ITEM_CHEAT)
			: "A CHEAT FROM MAME'S CHEAT FILE.");
		return text;
	}
	if (item >= ITEM_REPLAY && item < ITEM_ACHIEVEMENT)
		return "A SAVED REPLAY. A: WATCH IT OR DELETE IT.";
	if (is_state(item))
		return "A SAVE STATE'S SLOT (F5 AND F8 USE IT FROM NOW ON). A: SAVE HERE, OR LOAD, RENAME OR DELETE WHAT IT "
			"HOLDS. LEFT / RIGHT: 15 SLOTS UP OR DOWN. KEPT UNTIL THE GAME CLOSES.";
	if (item >= ITEM_ACHIEVEMENT && item < ITEM_STAT_LINE)
	{
		/* what it asks for and when it was earned (the HELP gadget's: the page's line may be scrolled), then the rule */
		static char text[320];
		const char *const date = achievements_date(item - ITEM_ACHIEVEMENT);

		snprintf(text, sizeof(text), "%s. %s%s. " "EARNED IN ARCADE GAMES ONLY: NOT IN TRAINING, A REPLAY, OR A GAME WITH A CHEAT OR A LOADED SAVE STATE.", achievements_text(item - ITEM_ACHIEVEMENT),
			date ? "EARNED " : "NOT YET EARNED", date ? date : "");
		return text;
	}
	if (item >= ITEM_STAT_LINE && item < ITEM_STATE)
		return "TOTALS FROM EVERY ARCADE GAME YOU HAVE PLAYED. KEPT IN DDONPACH.STATS BESIDE THE GAME.";
	switch (item)
	{
	case ITEM_RESUME:
		return "BACK TO THE GAME.";
	case ITEM_RESET:
		return "RESTART THE ARCADE BOARD, AS IF SWITCHED OFF AND ON (F3).";
	case ITEM_TEST_MODE:
		return "THE ARCADE'S OWN TEST MODE: ITS SETTINGS, SOUND TEST AND CHECKS (F4). FROM THE TITLE OR THE ATTRACT "
			"MODE.";
	case ITEM_FAST_SPEED:
		return "HOW FAST THE FAST FORWARD KEY RUNS THE GAME WHILE HELD.";
	case ITEM_SOUND:
		return "THE VOLUME: ALL OF THE SOUND, OR THE MUSIC, THE EFFECTS AND THE VOICES ON THEIR OWN.";
	case ITEM_VOLUME:
		return "ALL OF THE SOUND: THE MUSIC, THE EFFECTS AND THE VOICES TOGETHER.";
	case ITEM_MUSIC_VOLUME:
		return "THE MUSIC'S VOLUME, UNDER THE VOLUME ABOVE. A PIECE OF A STAGE'S MUSIC PLAYS WHILE YOU SET IT.";
	case ITEM_EFFECTS_VOLUME:
		return "THE SOUND EFFECTS' VOLUME (SHOTS, EXPLOSIONS, ITEMS), UNDER THE VOLUME ABOVE.";
	case ITEM_VOICES_VOLUME:
		return "THE VOICES' VOLUME (THE ANNOUNCER), UNDER THE VOLUME ABOVE.";
	case ITEM_HQ_MUSIC:
		return "THE SATURN'S OR PLAYSTATION'S SOUNDTRACK IN PLACE OF THE ARCADE'S MUSIC, FROM YOUR OWN DISC IN THE MUSIC "
			"FOLDER BESIDE THE GAME: ITS .CHD, ITS .CUE AND .BIN FILES, A .ZIP OF ITS TRACKS, OR ITS TRACKS AS WAV OR FLAC "
			"FILES. AT THE MUSIC'S VOLUME. ONLY WHAT IS HEARD: THE GAME IS THE SAME.";
	case ITEM_EXTRACT_MUSIC:
		return "YOUR DISC'S MUSIC COPIED INTO THE MUSIC FOLDER AS FLAC FILES (LOSSLESS, ABOUT 60% OF ITS SIZE): DROP ITS "
			".CUE, .CHD OR .ZIP ON THE WINDOW. HQ MUSIC THEN READS THEM, THE DISC NOT NEEDED.";
	case ITEM_SCALE:
		return "THE WINDOW'S SIZE, AS TIMES THE ARCADE'S PICTURE.";
	case ITEM_FULLSCREEN:
		return "BORDERLESS: A WINDOW OVER THE WHOLE SCREEN (QUICK TO SWITCH). EXCLUSIVE: TRUE FULL SCREEN. "
			"ALT+ENTER OR F11 SWITCHES.";
	case ITEM_MONITOR:
		return "THE MONITOR THE GAME OPENS ON. MAIN: WINDOWS' MAIN DISPLAY. EACH OTHER IS SHOWN WITH ITS SIZE (A "
			"MONITOR ON ITS SIDE IS TALLER THAN WIDE). THE GAME MOVES TO IT AT ONCE.";
	case ITEM_CONTROLS:
		return "THE KEYS AND GAMEPAD BUTTONS FOR BOTH PLAYERS, AND THE HOTKEYS.";
	case ITEM_QUIT:
		return "CLOSE THE GAME.";
	case ITEM_DEFAULTS:
		return "THIS PLAYER'S KEYS AND BUTTONS, AND THE HOTKEYS, BACK AS THEY CAME.";
	case ITEM_BACK:
		return "BACK TO THE PAGE BEFORE.";
	case ITEM_GRAPHICS:
		return "SCALING, SMOOTHING, FILTERS, SCANLINES, THE CRT LOOK, VSYNC, THE FPS METER, THE SIDE PANELS, ROTATION.";
	case ITEM_SCALING:
		return "FIT: AS BIG AS IT GOES. INTEGER: WHOLE PIXELS ONLY (SHARPEST). STRETCH: FILLS THE SCREEN.";
	case ITEM_SMOOTH:
		return "SOFTENS THE PIXELS' EDGES WHEN SCALED.";
	case ITEM_FILTER:
		return "PIXEL-ART SCALERS: SMOOTHER EDGES, STILL SHARP. SCALE2X/3X THE LIGHTEST, MMPX KEEPS THE ART'S LOOK, "
			"XBR THE SMOOTHEST. NOT WITH THE CRT LOOK.";
	case ITEM_FILTER_LAYERS:
		return "THE FILTER ON EACH OF THE GAME'S LAYERS AND ITS SPRITES APART, THEN PUT TOGETHER: SHARPER SPRITE EDGES, "
			"NOTHING SMEARED INTO THE BACKGROUND. SCALE2X, SCALE3X AND MMPX ONLY.";
	case ITEM_SCANLINES:
		return "DARK LINES ACROSS THE PICTURE, AS ON AN ARCADE SCREEN.";
	case ITEM_CRT:
		return "THE ARCADE MONITOR'S LOOK: A CURVED SCREEN, ITS LINES, PHOSPHOR STRIPES AND GLOW, 10% TO 100% "
			"(60% WAS LIGHT, 100% FULL). IT HAS ITS OWN LINES (SCANLINES IS LEFT ASIDE). BEST IN FULL SCREEN.";
	case ITEM_BG_DIM:
		return "THE STAGES' BACKGROUNDS DARKER, BY 10% STEPS UP TO 70%: THE BULLETS EASIER TO SEE. THE SHIPS, THE "
			"BULLETS AND THE SCORE STAY AS THEY ARE. (A FEW BIG ENEMIES ARE PART OF THE BACKGROUND, AND DIM WITH IT.)";
	case ITEM_CRT_CURVE:
		return "THE CRT LOOK'S CURVE ON ITS OWN, 10% TO 100%: FLAT KEEPS ITS LINES, STRIPES AND GLOW ON A FLAT SCREEN. "
			"AS CRT: THE CURVE OF THE CRT PERCENTAGE CHOSEN.";
	case ITEM_VSYNC:
		return "SHOWS EACH PICTURE IN STEP WITH YOUR SCREEN: NO TEARING, MAYBE A LITTLE MORE LAG.";
	case ITEM_FPS:
		return "THE FRAME RATE AND THE PC'S TIME A FRAME, ON THE RIGHT PANEL (F9 TOO). EACH SECOND IS ALSO WRITTEN TO "
			"DDONPACH_FPS.LOG BESIDE THE PROGRAM.";
	case ITEM_RENDERER:
		return "HOW THE PICTURE REACHES THE SCREEN. AUTO: DIRECT3D 12 ON WINDOWS, THE QUICKEST. "
			"USED FROM THE NEXT START.";
	case ITEM_ROTATE:
		return "TURNS THE PICTURE FOR A SCREEN ON ITS SIDE (TATE). THE SIDE PANELS ARE HIDDEN THEN.";
	case ITEM_PANELS:
		return "PANELS AT THE SIDES ON A WIDE SCREEN. CLASSIC: POWER, BOMBS, THE BOARD'S SPEED, BEES; THE HIGH SCORE "
			"CHASE, THE NEXT EXTRA LIFE, THE STAGES AGAINST THEIR BESTS. GADGETS: THE SAME AND MORE (THE RANK, THE CHAIN, "
			"THE CONTROLS, THE STAGE'S ACHIEVEMENTS) AS BLUE GADGETS, SHARP AT YOUR SCREEN'S RESOLUTION.";
	case ITEM_DEADZONE:
		return "HOW FAR THE STICK MUST MOVE BEFORE IT COUNTS.";
	case ITEM_OPPOSITE:
		return "LEFT AND RIGHT (OR UP AND DOWN) HELD TOGETHER. LAST WINS: THE ONE PRESSED LAST MOVES YOU, THE OTHER AGAIN "
			"WHEN IT IS LET GO. BOTH: AS THE ARCADE, WHICH STOPS YOU. BOTH PLAYERS.";
	case ITEM_SAVE_STATE:
		return "KEEPS THE GAME AS IT IS NOW IN THE CHOSEN SLOT, TO GO BACK TO (F5). NO HIGH SCORES FROM A GAME THAT "
			"LOADS ONE.";
	case ITEM_LOAD_STATE:
		return "BACK TO THE CHOSEN SLOT'S SAVED STATE (F8).";
	case ITEM_STATE_SLOT:
		return "WHICH OF THE 100 SAVE STATES SAVE AND LOAD USE (LEFT / RIGHT, F6 / F7). A: THE LIST, TO SAVE, LOAD, "
			"NAME OR DELETE THEM. KEPT UNTIL THE GAME CLOSES; IN TRAINING TOO.";
	case ITEM_STATE_SAVE_HERE:
		return "KEEPS THE GAME AS IT IS NOW IN THIS SLOT (WHAT IT HELD BEFORE GOES; A NAME YOU GAVE IT STAYS).";
	case ITEM_STATE_LOAD_IT:
		return "BACK TO THIS SLOT'S SAVED STATE. ONE SAVED IN TRAINING GOES ON AS A TRAINING GAME, RETRY TO ITS PLACE.";
	case ITEM_STATE_RENAME:
		return "TYPE A NAME WITH THE KEYS, OR UP / DOWN FOR THE LETTER AND LEFT / RIGHT TO MOVE. ENTER OR A: KEEP IT. "
			"ESC OR B: AS IT WAS. X: TAKE A LETTER OUT. NO NAME: THE ONE MADE FROM THE GAME.";
	case ITEM_STATE_DELETE:
		return "EMPTIES THIS SLOT.";
	case ITEM_GAME:
		return "DIFFICULTY, AUTO FIRE, SLOWDOWN, HITBOX, AURA, BULLETS, FREE PLAY, HIGH SCORES, CHEATS AND MORE.";
	case ITEM_CHEATS:
		return "INVINCIBILITY FOR EACH PLAYER; MORE WITH MAME'S CHEAT FILE IN THE CHEATS FOLDER.";
	case ITEM_SLOWDOWN:
		return "ON: THE GAME SLOWS WHEN THE SCREEN IS BUSY, AS THE ARCADE BOARD DID. OFF: ALWAYS FULL SPEED (STAGE "
			"BESTS ARE KEPT ONLY WITH IT ON).";
	case ITEM_AUTO_FIRE:
		return "THE BOARD'S OWN AUTO FIRE ON THE C BUTTON (THE TEST MODE'S SETTING). TAKES EFFECT AFTER A RESET (F3) "
			"OR RESTART.";
	case ITEM_AUTOBOMB:
		return "A BOMB GOES OFF FOR YOU WHEN YOUR SHIP IS ABOUT TO BE HIT, IF ONE IS LEFT AND IT SAVES THE SHIP. AN "
			"ASSIST: THE GAME COUNTS FOR NO HIGH SCORE, ACHIEVEMENT OR STATISTIC.";
	case ITEM_TIMING:
		return "FAST: LESS INPUT LAG THAN THE ARCADE. ARCADE: THE BOARD'S OWN TIMING, AS ON THE REAL MACHINE.";
	case ITEM_FREE_PLAY:
		return "START PUTS IN THE CREDITS FOR YOU: NO COIN NEEDED.";
	case ITEM_HIGH_SCORES:
		return "KEEPS THE HIGH SCORE TABLE BETWEEN SESSIONS (THE ARCADE FORGETS IT WHEN SWITCHED OFF).";
	case ITEM_SKIP_WARNING:
		return "SKIPS THE 31-SECOND WARNING SCREEN AS THE GAME STARTS (THE GAME STILL RUNS IT, UNSEEN).";
	case ITEM_FRONT_AT_START:
		return "SHOWS THIS MAIN MENU AS THE PROGRAM STARTS. OFF: STRAIGHT INTO THE ARCADE GAME.";
	case ITEM_HITBOX:
		return "SHOWS YOUR SHIP'S REAL HITBOX: THE SMALL BOX THE GAME TESTS BULLETS AGAINST.";
	case ITEM_AURA:
		return "SHOWS THE LASER'S AURA WHILE IT FIRES: ENEMIES INSIDE IT TAKE EXTRA DAMAGE.";
	case ITEM_BULLETS:
		return "MARKS THE POINT OF EACH ENEMY BULLET THE GAME TESTS: IT HITS ONLY IF THAT POINT GETS INSIDE YOUR HITBOX.";
	case ITEM_DIFFICULTY:
		return "THE ARCADE'S DIFFICULTY (AS ITS TEST MODE SETS IT). IT TAKES EFFECT AFTER A RESET (F3) OR RESTART.";
	case ITEM_CHECK_UPDATES:
		return "LOOKS FOR A NEWER VERSION ON GITHUB AS THE GAME STARTS. IT IS OFFERED ON THE MAIN MENU, AND ONLY "
			"INSTALLED IF YOU SAY YES.";
	case ITEM_UPDATE:
		return "A NEWER VERSION IS OUT: DOWNLOAD AND INSTALL IT (YOU ARE ASKED FIRST).";
	case ITEM_UPDATE_YES:
		return "THE NEW VERSION IS DOWNLOADED AND PUT IN PLACE; THE GAME STARTS AGAIN. YOUR SETTINGS AND SAVES ARE KEPT.";
	case ITEM_UPDATE_NO:
		return "NOT NOW: IT IS OFFERED AGAIN NEXT TIME.";
	case ITEM_START_GAME:
		return "PLAY THE ARCADE GAME FROM THE START.";
	case ITEM_SETTINGS:
		return "SOUND, GAME OPTIONS, GRAPHICS, CONTROLS.";
	case ITEM_MAIN_MENU:
		return "LEAVE THIS GAME FOR THE MAIN MENU.";
	case ITEM_VERSION:
		return "WORLD OR JAPAN (THE ORIGINAL JAPANESE RELEASE). JAPAN NEEDS MAME'S DDONPACHJ.ZIP ONCE. EACH KEEPS ITS "
			"OWN HIGH SCORES, STAGE BESTS AND ARCADE SETTINGS.";
	case ITEM_TRAINING:
		return "PRACTISE ANY STAGE, 1-1 TO 2-7: FROM ITS START OR ITS BOSS, WITH YOUR CHOICE OF SHIP, STYLE AND POWER.";
	case ITEM_T_STAGE:
		return "THE STAGE TO PRACTISE: 1-1 TO 1-6 THE FIRST LOOP, 2-1 TO 2-6 THE SECOND (HARDER), 2-7 THE HIDDEN ONE.";
	case ITEM_T_POINT:
		return "WHERE TO START: THE STAGE'S START, OR ITS BOSS FROM THE WARNING. 2-7: HACHI, OR THE TRUE LAST BOSS "
			"HIBACHI.";
	case ITEM_T_SHIP:
		return "TYPE-A: FAST, NARROW SHOT. TYPE-B: ITS SHOT TURNS AS YOU MOVE. TYPE-C: SLOW, WIDE SPREAD SHOT.";
	case ITEM_T_STYLE:
		return "SHOT: THE SHOT IS THE STRONGER WEAPON. LASER: THE LASER IS (WITH ITS AURA). EVERY SHIP HAS BOTH.";
	case ITEM_T_POWER:
		return "THE POWER TO START WITH. ON PACE: AS IF EVERY POWER-UP ON THE WAY THERE WAS TAKEN.";
	case ITEM_T_BOMBS:
		return "3 BOMBS, OR 6: THE MOST THE GAME ALLOWS.";
	case ITEM_T_SPEED:
		return "THE GAME'S SPEED, 50% TO 100% (THE ARCADE'S), TO LEARN A HARD PART SLOWER. SHOWN AT THE PICTURE'S FOOT.";
	case ITEM_T_RETRY:
		return "A MISS GOES STRAIGHT BACK TO THE START POINT.";
	case ITEM_T_START:
		return "GO! THE GAME IS RUN TO THE PLACE CHOSEN, UNSEEN, IN A MOMENT.";
	case ITEM_RETRY_TRAINING:
		return "BACK TO THE START POINT OF THIS TRAINING, AS IT BEGAN.";
	case ITEM_TRAINING_MENU:
		return "BACK TO THE TRAINING PAGE, TO CHOOSE AGAIN.";
	case ITEM_REPLAYS:
		return "WATCH YOUR SAVED GAMES AGAIN.";
	case ITEM_WATCH:
		return "PLAY IT FROM ITS START. FAST FORWARD WORKS TOO.";
	case ITEM_DELETE:
		return "REMOVE IT FOR GOOD (IT ASKS FIRST).";
	case ITEM_DELETE_YES:
		return "ITS FILE IS DELETED: THIS CAN'T BE UNDONE.";
	case ITEM_DELETE_NO:
		return "KEEP IT.";
	case ITEM_YES:
		return "SAVES THIS GAME'S REPLAY IN THE REPLAYS FOLDER, TO WATCH OR SHARE.";
	case ITEM_NO:
		return "THE REPLAY IS NOT KEPT.";
	case ITEM_STOP_REPLAY:
		return "STOP WATCHING: BACK TO THE REPLAYS.";
	case ITEM_ACHIEVEMENTS:
		return "28 GOALS, AND WHEN YOU MET THEM. EARNED IN ARCADE GAMES ONLY.";
	case ITEM_STATISTICS:
		return "YOUR TOTALS AND RECORDS FROM EVERY ARCADE GAME: PLAY TIME, CLEARS, DEATHS, BEST SCORES AND MORE.";
	case ITEM_FAST_FORWARD_KEY:
		return "HOLD IT TO RUN THE GAME FASTER (NO SOUND MEANWHILE).";
	case ITEM_SAVE_STATE_KEY:
		return "KEEPS THE GAME AS IT IS NOW (A SAVE STATE).";
	case ITEM_LOAD_STATE_KEY:
		return "BACK TO THE CHOSEN SLOT'S SAVE STATE.";
	case ITEM_SLOT_PREVIOUS_KEY:
		return "THE SAVE STATES' SLOT BEFORE THIS ONE.";
	case ITEM_SLOT_NEXT_KEY:
		return "THE SAVE STATES' SLOT AFTER THIS ONE.";
	}
	return NULL;
}

bool menu_help(const char **title, const char **text)
{
	if (!open || capture >= 0 || selected >= item_count || !(*text = item_help(items[selected])))
		return false;
	*title = item_label(items[selected]);
	return true;
}

void menu_draw(const uint32_t *game, uint32_t *out)
{
	if (training_pending > 0 && --training_pending == 0)
	{
		/* (the LOADING... frame is on the screen: the game run to the place now, a few seconds) */
		if (host.training())
		{
			front = false;
			close_menu();    /* (the game is at the place: it goes on from there) */
			memcpy(out, game, sizeof(uint32_t) * PICTURE_W * PICTURE_H);
			return;
		}
		training_failed = 240;
	}
	if (page == PAGE_FRONT)
	{
		draw_front(out);
		return;
	}
	const int left = PANEL_LEFT * 8 - 4, right = (PANEL_RIGHT + 1) * 8 + 4;
	const int top = PANEL_TOP * 8 - 4, bottom = (PANEL_TOP + PANEL_ROWS) * 8 + 4;
	int cheats_total = 0, cheats_shown = 0;

	for (int index = 0; index < PICTURE_W * PICTURE_H; index++)
		out[index] = shade(game[index], 30);
	fill(out, left, top, right, bottom, 0x1C0C10u);
	fill(out, left, top, right, top + 2, GOLD);
	fill(out, left, bottom - 2, right, bottom, GOLD);
	fill(out, left, top, left + 2, bottom, GOLD);
	fill(out, right - 2, top, right, bottom, GOLD);

	if (page == PAGE_MAIN)
		put_centre(out, PANEL_TOP + 1, front ? "SETTINGS" : "OPTIONS", GOLD);
	else if (page == PAGE_GRAPHICS)
		put_centre(out, PANEL_TOP + 1, "GRAPHICS", GOLD);
	else if (page == PAGE_GAME)
		put_centre(out, PANEL_TOP + 1, "GAME OPTIONS", GOLD);
	else if (page == PAGE_SOUND)
		put_centre(out, PANEL_TOP + 1, "SOUND", GOLD);
	else if (page == PAGE_TRAINING)
	{
		put_centre(out, PANEL_TOP + 1, "TRAINING", GOLD);
		if (training_pending > 0)
			put_centre(out, PANEL_TOP + 26, "LOADING...", CYAN);
		else if (training_failed > 0)
		{
			training_failed--;
			put_centre(out, PANEL_TOP + 26, "COULD NOT REACH IT", CYAN);
		}
		else
			put_centre(out, PANEL_TOP + 26, "NO HIGH SCORES IN TRAINING", GREY);
	}
	else if (page == PAGE_CHEATS)
	{
		put_centre(out, PANEL_TOP + 1, "CHEATS", GOLD);
		cheats_shown = cheats_first(&cheats_total);
		if (cheats_total == 0)
			put_centre(out, PANEL_TOP + 3, "NO CHEAT FILE", GREY);
		else if (cheats_total > CHEAT_ROWS)
		{
			char shown[32];

			snprintf(shown, sizeof(shown), "%d-%d OF %d", cheats_shown + 1, cheats_shown + CHEAT_ROWS, cheats_total);
			put_centre(out, PANEL_TOP + 2, shown, GREY);
		}
	}
	else if (page == PAGE_ACHIEVEMENTS || page == PAGE_STATS)
	{
		char title[32];

		if (page == PAGE_ACHIEVEMENTS)
			snprintf(title, sizeof(title), "ACHIEVEMENTS  %d/%d", achievements_done(), achievements_count());
		else
			snprintf(title, sizeof(title), "STATISTICS");
		put_centre(out, PANEL_TOP + 1, title, GOLD);
		cheats_shown = cheats_first(&cheats_total);
		if (page == PAGE_ACHIEVEMENTS && selected < achievements_count())
		{
			/* the chosen one: what it asks for, and when it was earned */
			const char *const date = achievements_date(selected);
			char line[48];

			put_ticker_y(out, (PANEL_TOP + 2) * 8, achievements_text(selected), CYAN);
			snprintf(line, sizeof(line), date ? "EARNED %s" : "NOT YET", date);
			put_centre(out, PANEL_TOP + 3, line, date ? GOLD : GREY);
		}
	}
	else if (page == PAGE_REPLAYS)
	{
		put_centre(out, PANEL_TOP + 1, "REPLAYS", GOLD);
		cheats_shown = cheats_first(&cheats_total);
		if (cheats_total == 0)
		{
			put_centre(out, PANEL_TOP + 3, "NO REPLAYS YET:", GREY);
			put_centre(out, PANEL_TOP + 5, "EACH GAME ASKS AT ITS END", GREY);
		}
		else if (cheats_total > REPLAY_ROWS)
		{
			char shown[32];

			snprintf(shown, sizeof(shown), "%d-%d OF %d", cheats_shown + 1, cheats_shown + REPLAY_ROWS, cheats_total);
			put_centre(out, PANEL_TOP + 2, shown, GREY);
		}
	}
	else if (page == PAGE_REPLAY_MENU || page == PAGE_DELETE)
	{
		/* the replay chosen: its date, ship, how far, its score and length */
		const replay_info *const r = &replays[replay_chosen];
		char line[48];

		put_centre(out, PANEL_TOP + 1, page == PAGE_DELETE ? "DELETE THIS REPLAY?" : "REPLAY", GOLD);
		put_centre(out, PANEL_TOP + 3, r->date, WHITE);
		snprintf(line, sizeof(line), "TYPE-%c %s", 'A' + r->ship, r->laser ? "LASER" : "SHOT");
		put_centre(out, PANEL_TOP + 5, line, WHITE);
		if (r->all_clear)
			snprintf(line, sizeof(line), "ALL CLEAR");
		else
			snprintf(line, sizeof(line), "REACHED %d-%d", r->stage / 6 + 1, r->stage % 6 + 1);
		put_centre(out, PANEL_TOP + 7, line, WHITE);
		snprintf(line, sizeof(line), "SCORE %lu0", (unsigned long)r->score);
		put_centre(out, PANEL_TOP + 9, line, GOLD);
		{
			const unsigned seconds = (unsigned)(r->frames * 17376ull / 1000000ull);

			snprintf(line, sizeof(line), "%u:%02u", seconds / 60u, seconds % 60u);
			put_centre(out, PANEL_TOP + 11, line, GREY);
		}
	}
	else if (page == PAGE_STATES)
	{
		char shown[32];

		put_centre(out, PANEL_TOP + 1, "SAVE STATES", GOLD);
		cheats_shown = cheats_first(&cheats_total);
		snprintf(shown, sizeof(shown), "%d-%d OF %d", cheats_shown + 1, cheats_shown + REPLAY_ROWS, cheats_total);
		put_centre_y(out, (PANEL_TOP + 1) * 8 + 11, shown, GREY);    /* (under the title, apart from it) */
	}
	else if (page == PAGE_STATE_MENU || page == PAGE_STATE_DELETE || page == PAGE_RENAME)
	{
		/* the slot chosen: its name, and what it holds */
		char line[48];

		if (page == PAGE_STATE_DELETE)
			snprintf(line, sizeof(line), "DELETE SLOT %d?", state_chosen + 1);
		else
			snprintf(line, sizeof(line), page == PAGE_RENAME ? "NAME SLOT %d" : "SLOT %d", state_chosen + 1);
		put_centre(out, PANEL_TOP + 1, line, GOLD);
		if (page == PAGE_RENAME)
		{
			/* the name being typed, in a box, the cursor's letter in gold over a bar */
			const int x = (COLUMNS - STATE_NAME_MAX) / 2, y = (PANEL_TOP + 4) * 8;

			fill(out, x * 8 - 3, y - 3, (x + STATE_NAME_MAX) * 8 + 3, y + 11, 0x3A2028u);
			for (int at = 0; at < STATE_NAME_MAX; at++)
			{
				const char ch = at < (int)strlen(rename_text) ? rename_text[at] : ' ';

				if (at == rename_cursor)
					fill(out, (x + at) * 8, y + 9, (x + at) * 8 + 8, y + 10, GOLD);
				if (ch != ' ')
					put_glyph(out, (x + at) * 8, y, ch, at == rename_cursor ? GOLD : WHITE, 1);
			}
			put_centre(out, PANEL_TOP + 8, "TYPE, OR UP/DOWN: A LETTER", GREY);
			put_centre(out, PANEL_TOP + 10, "LEFT/RIGHT: MOVE", GREY);
			put_centre(out, PANEL_TOP + 12, "BACKSPACE OR X: TAKE OUT", GREY);
			put_centre(out, PANEL_TOP + 14, "NONE: THE NAME MADE FOR IT", GREY);
		}
		else if (host.state_used(state_chosen))
		{
			put_centre(out, PANEL_TOP + 3, host.state_name(state_chosen), WHITE);
			for (int at = 0; at < 4; at++)
			{
				const char *const text = host.state_detail(state_chosen, at);

				if (text)
					put_centre(out, PANEL_TOP + 5 + at * 2, text, at == 2 ? GOLD : at == 3 ? GREY : WHITE);
			}
		}
		else
			put_centre(out, PANEL_TOP + 3, "EMPTY", GREY);
	}
	else if (page == PAGE_EXTRACT)
	{
		/* what to drop, how far the copy is, or how it ended (each line 24 at most) */
		int track = 0, tracks = 0, percent = 0, y = (PANEL_TOP + 3) * 8;
		const int state = host.extract_music_state ? host.extract_music_state(&track, &tracks, &percent) : 0;
		const char *result = host.extract_music_result ? host.extract_music_result() : "";
		char line[64];

		put_centre(out, PANEL_TOP + 1, "EXTRACT MUSIC", GOLD);
		if (state == 1)
		{
			const int left = PANEL_LEFT * 8 + 24, right = (PANEL_RIGHT + 1) * 8 - 24;

			snprintf(line, sizeof(line), "COPYING TRACK %d OF %d", track, tracks);
			put_centre_y(out, y, line, CYAN);
			y += 18;
			fill(out, left, y, right, y + 8, 0x3A2028u);
			fill(out, left, y, left + (right - left) * percent / 100, y + 8, GOLD);
			put_centre_y(out, y += 20, "EXTRACTING MUSIC...", GREY);
		}
		else if (state == 2)
		{
			put_centre_y(out, y, "DONE:", GOLD);
			put_centre_y(out, y += 12, result, WHITE);
			put_centre_y(out, y += 20, "IN THE MUSIC FOLDER", GREY);
			put_centre_y(out, y += 12, "HQ MUSIC PLAYS THEM NOW", GREY);
			put_centre_y(out, y += 18, "THE DISC'S OWN FILES", GREY);
			put_centre_y(out, y += 12, "AREN'T NEEDED THERE NOW", GREY);
		}
		else
		{
			if (state == 3 || result[0])
			{
				put_centre_y(out, y, "IT DID NOT WORK:", 0xFF4848u);
				y += 12;
				while (*result)
				{
					/* (why, in capitals, in lines of 24 at most) */
					size_t length = strlen(result), cut = length;

					if (length > 24)
					{
						for (cut = 24; cut > 0 && result[cut] != ' '; cut--)
							;
						if (cut == 0)
							cut = 24;
					}
					for (size_t at = 0; at < cut && at < sizeof(line) - 1; at++)
						line[at] = (char)toupper((unsigned char)result[at]);
					line[cut < sizeof(line) - 1 ? cut : sizeof(line) - 1] = '\0';
					put_centre_y(out, y, line, WHITE);
					y += 10;
					result += cut;
					while (*result == ' ')
						result++;
				}
				y += 8;
			}
			put_centre_y(out, y, "DROP YOUR DISC HERE:", WHITE);
			put_centre_y(out, y += 12, "ITS .CUE, .CHD OR .ZIP", CYAN);
			put_centre_y(out, y += 12, "(SATURN OR PLAYSTATION)", GREY);
			put_centre_y(out, y += 18, "ITS MUSIC IS COPIED TO", GREY);
			put_centre_y(out, y += 12, "THE MUSIC FOLDER AS", GREY);
			put_centre_y(out, y += 12, "FLAC FILES (ABOUT 60%)", GREY);
		}
	}
	else if (page == PAGE_SAVE_REPLAY)
	{
		put_centre(out, PANEL_TOP + 1, "GAME OVER", GOLD);
		put_centre(out, PANEL_TOP + 4, "SAVE THIS GAME'S REPLAY?", WHITE);
		put_centre(out, PANEL_TOP + 6, "(MAIN MENU > REPLAYS)", GREY);
	}
	else if (page == PAGE_UPDATE)
		draw_update(out);
	else
	{
		char title[48];

		snprintf(title, sizeof(title), "CONTROLS  < PLAYER %d >", player + 1);
		put_centre(out, PANEL_TOP + 1, title, GOLD);
		put_centre(out, PANEL_TOP + 2, "KEY / GAMEPAD", GREY);
	}
	{
		/* the entries, in pixel lines: 16 apart, the controls page's 12 (18 of them), the game options' 11 (17 of them,
		   their note above the hints), the graphics page's 14 */
		const bool listed = page == PAGE_CHEATS || page == PAGE_REPLAYS || page == PAGE_ACHIEVEMENTS || page == PAGE_STATS
			|| page == PAGE_STATES;
		int step = page == PAGE_GAME ? 11 : page == PAGE_CONTROLS ? 12 : listed ? 13
			: page == PAGE_GRAPHICS ? 14 : 16;    /* (the graphics page's 14 entries) */
		int y = (PANEL_TOP + ((page == PAGE_CHEATS || page == PAGE_REPLAYS) && cheats_total == 0 ? 8
			: page == PAGE_REPLAY_MENU || page == PAGE_DELETE || page == PAGE_STATE_MENU || page == PAGE_STATE_DELETE
			? 14 : page == PAGE_SAVE_REPLAY ? 9
			: page == PAGE_UPDATE ? 19 : page == PAGE_EXTRACT ? 21 : 4)) * 8
			+ (page == PAGE_ACHIEVEMENTS ? ACHIEVEMENT_GAP : 0);

		if (!listed && item_count > 1)
		{
			/* closer together when a page has more entries than fit above its foot (the game options' note, then
			   the hints): no entry runs into another, nor into what is under them */
			const int foot = (PANEL_TOP + PANEL_ROWS - 3) * 8 - 2 - (page == PAGE_GAME ? 26 : 0);
			int gaps = 0;

			for (int index = 0; index < item_count; index++)
				gaps += gap_before(index) ? (page == PAGE_CONTROLS ? 6 : 8) : 0;
			if (y + gaps + (item_count - 1) * step + 8 > foot)
				step = (foot - y - gaps - 8) / (item_count - 1);
			if (step < 10)
				step = 10;    /* (the font's 8 lines and 2 between) */
		}

		for (int index = 0; index < item_count && page != PAGE_RENAME; index++)
		{
			const int item = items[index];
			const bool chosen = index == selected;
			char value[48];

			if (listed && page != PAGE_CHEATS && index < cheats_total
					&& (index < cheats_shown || index >= cheats_shown
						+ (page == PAGE_ACHIEVEMENTS ? ACHIEVEMENT_ROWS : REPLAY_ROWS)))
				continue;    /* (scrolled out of the list) */
			if (page == PAGE_CHEATS && index < cheats_total
					&& (index < cheats_shown || index >= cheats_shown + CHEAT_ROWS))
				continue;    /* (scrolled out of the list) */
			if (gap_before(index))
				y += page == PAGE_CONTROLS ? 6 : 8;    /* (a gap before them) */
			if (chosen)
				put_char_y(out, PANEL_LEFT + 1, y, '>', GOLD);
			item_value(item, value, sizeof(value));
			if (chosen && capture >= 0)
				snprintf(value, sizeof(value), "PRESS...");
			{
				/* the label, cut short (with a '.') where it would run into its value: a space between them */
				char label[64];
				const int room = (PANEL_RIGHT - 1) - (PANEL_LEFT + 3) + 1 - (value[0] ? (int)strlen(value) + 1 : 0);

				snprintf(label, sizeof(label), "%s", item_label(item));
				if (room > 1 && (int)strlen(label) > room)
				{
					label[room - 1] = '.';
					label[room] = '\0';
				}
				put_text_y(out, PANEL_LEFT + 3, y, label, chosen ? GOLD
					: item >= ITEM_STAT_LINE && item < ITEM_STATE && !stats_value(item - ITEM_STAT_LINE) ? CYAN    /* (headings) */
					: is_state(item) && !host.state_used(item - ITEM_STATE) ? GREY : WHITE);
			}
			put_right_y(out, PANEL_RIGHT - 1, y, value, chosen ? CYAN : GREY);
			y += step;
		}
		if (page == PAGE_GAME)
		{
			/* (what the entries need: the difficulty and the auto-fire are read by the game as it starts) */
			static const char *const note[2] = { "DIFFICULTY, AUTO FIRE:", "ON F3 RESET OR RESTART" };

			for (int line = 0; line < 2; line++)
				put_text_y(out, (COLUMNS - (int)strlen(note[line])) / 2, y + 6 + line * 10, note[line], GOLD);
		}
	}

	if (capture >= 0)
	{
		char seconds[40];

		snprintf(seconds, sizeof(seconds), "PRESS A KEY OR BUTTON  %d", capture_frames / 58 + 1);
		put_centre(out, PANEL_TOP + PANEL_ROWS - 3, seconds, CYAN);
		put_centre(out, PANEL_TOP + PANEL_ROWS - 2, "(ESC: NO CHANGE)", GREY);
	}
	else if (page == PAGE_MAIN)
		put_hints(out, "A: CHOOSE   <>: CHANGE", front ? "B: BACK" : "B / VIEW: CLOSE");
	else if (page == PAGE_CONTROLS)
		put_centre(out, PANEL_TOP + PANEL_ROWS - 1, "A:CHANGE <>:PLAYER B:BACK", GREY);
	else if (page == PAGE_UPDATE)
		put_hints(out, "A: CHOOSE", "B: BACK");
	else if (page == PAGE_RENAME)
		put_hints(out, "ENTER / A: KEEP THE NAME", "ESC / B: AS IT WAS");
	else if (page == PAGE_EXTRACT)
		put_hints(out, "", "B: BACK");
	else if (page == PAGE_STATES)
		put_hints(out, "A: CHOOSE   <>: 15 SLOTS", "B: BACK");
	else if (page == PAGE_STATE_MENU || page == PAGE_STATE_DELETE)
		put_hints(out, "A: CHOOSE", "B: BACK");
	else
		put_hints(out, "A: CHOOSE   <>: CHANGE", "B: BACK");
}
