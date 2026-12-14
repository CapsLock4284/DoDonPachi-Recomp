# TODO

## Players' requests (GitHub issues, 28-11-2026: first on the list)

In this order; each goes to all three games (DonPachi, DoDonPachi, ESP Ra.De.): the CRT and the background dimming
in Cave68kSDK's port kit and drawing, the inputs in each port. New menu entries kept short: the menus are getting
full, so no label or value may run into another.

- [x] **AUTOBOMB** (DoDonPachi Recomp #14, BINJ2, 12-12-2026, wanted by the owner too; done 13-12-2026): DonPachi
      Recomp's autobomb.c with DoDonPachi's memory: the records' +0 bit 15 (in play, cleared as the ship is shot down)
      and +$24 (the bombs, a byte), and the bomb going off at $10C976 (bit 15; bit 0 set the laser's: $8101, $9101,
      $9501 with the shot held into it; $8100 / $8300 a normal one), found by pressing a bomb in a test game with the
      shot let go and held. As in DonPachi a frame with the shot let go makes the bomb a normal one (checked: held,
      let go a frame, held again with the bomb: $8100). GAME OPTIONS > AUTOBOMB (off by default; `[game] autobomb`);
      a game with it on counts for nothing (as a cheat). Checked headless: the test player over 12,000 frames, 9 ships
      lost and 4 games without it, 4 lost (each with no bomb left) and 2 games with it, 19 bombs, none the laser's.
      The menu's GAME OPTIONS page has 17 entries now: 10 pixel lines apart, the font's 8 and 2 between.
      The owner's test: it never bombed. DonPachi's autobomb_frame left out any frame with program_change_pending(),
      and DoDonPachi's look-ahead picture (main.c's look_ahead, FAST timing) leaves its state loaded and pending after
      every frame, so it was always true (the headless test above has no look-ahead: it bombed there). Now only a
      reset asked for is left out (main.c's reset_asked: a load would drop it); a pending state is no matter
      (program_state_save keeps it). Checked in the port itself, built here and run headless with the test player:
      3 ships lost over 9,000 frames, each with no bomb left, 12 bombs set off
- [ ] **AUTOBOMB in ESP Ra.De.** (BINJ2, DoDonPachi Recomp #14): the same, with ESP Ra.De.'s memory
- [x] **SECOND LOOP earned without the second loop** (DoDonPachi Recomp #13, LumenCrest, 09-12-2026; done
      10-12-2026): a game that doesn't get the second loop leaves 1-6's ending with GM_LOOP 1 and GM_STAGE 5 for about
      180 frames in play (mode 7) before its game over: gm_area() read 11 (2-6), and game_watch took it for a stage, so
      achievements.c's "g->stage >= 6" gave SECOND LOOP (and the panels saw 2-6). game_watch.c: after 1-6 is cleared
      into the ending, only 2-1 (area 6) is a stage. Checked: tests/loop2_watch (1-6 played again from a save state with
      loop2_check's rule held: 3 misses, a continue: not earned; 2 misses: earned as 2-1 begins); achievements_check
      as before
- [ ] **The gadgets in TATE** (owner, 10-12-2026; LumenCrest's TATE play in DoDonPachi Recomp #13): with the picture
      rotated for a monitor on its side, the side panels' gadgets have no room beside it and aren't shown. The owner's
      plan: the left panel's gadgets above the picture and the right panel's below it (the screen's long side, where
      the room is), laid out in rows to fit the width; the HELP and the achievement box with them
- [x] **The achievements' descriptions** (DoDonPachi Recomp #13, LumenCrest, 09-12-2026; done 10-12-2026, all three
      games): the HELP gadget shows the chosen achievement's description, when it was earned, then the rule
      (menu.c item_help); a description longer than the page's 30 letters scrolls along its line (put_ticker_y:
      28 letters at a time, a letter every 6 frames, 75 frames' pause at each end). The page's list 8 pixel lines
      lower and 14 rows (were 15), so its first entry isn't against the EARNED line (the owner's look, 10-12-2026). Only ESP Ra.De. has such (4, up
      to 33 letters); DonPachi's and DoDonPachi's longest are 28. To see on the owner's PC
- [x] **HQ MUSIC: the arcade's music first** (DonPachi Recomp #8, BPzeBanshee, 10-12-2026: v0.19.1 still had it; done
      10-12-2026): four songs begin with a short piece music_log left out (it logged pieces over 2 s): the ship select's
      2F1B2 bank 12 (1.2 s), the bosses' 3E82E bank 05 (1.4 s), stage 2's 20000 bank 06 (its first half minute) and
      stage 4's 3DFC4 bank 09 (1.4 s); unknown, the arcade's music was heard until the next. Now in hq_songs.c's table,
      each song's start moved to where its track has that piece (onsets of the arcade's output matched to the Saturn's
      tracks: the bosses 0.46 s, stage 2 0.49, stage 4 0.55; the PlayStation's as much earlier as its tracks are). And
      main.c mutes the music chip whenever HQ MUSIC is on with a disc (hq_songs_mute_arcade), unless the song's track
      couldn't be read. Checked headless (hq_music_check with the owner's WAVs): the output against the arcade's music
      alone, correlation 0.55-0.63 before at the ship select, a boss's start and stage 2's start, 0.06-0.19 now.
      music_log now logs all of the music chip's pieces. DoDonPachi Recomp: the same mute (its table had every song;
      the frame a song began in was the arcade's)
- [x] **The EEPROM saved over with the ROM set's** (DonPachi Recomp #9, Chvddling; found 10-12-2026, all three games):
      their donpachi.eeprom was the ROM set's own (000C FFFB, word 4 0000: not the home defaults' FFFF and C
      FULL-AUTO), written that day. The one way it gets there: switch_version's failure (no ROM set for the version
      chosen, or its drop window closed) calls program_switch(), which puts the ROM set's EEPROM on the board for the
      reset, and returns without eeprom_open: the next EEPROM check (a second on) saved it over the player's file.
      Now that branch reopens the player's EEPROM and high scores, as the switch that works does (main.c)
- [x] **The crash log names the module** (Cave68kSDK #1, 10-12-2026, all three games): "crashed: ... (FILE+OFFSET)",
      the DLL's own name (it said "the program's" for any, and Enio-Perceval's crash was in a DLL at 00007FFF...);
      "window: exclusive full screen" and "renderer: making NAME (setting S)" logged before each is done
- [x] **The CRT's curve on its own** (DonPachi Recomp #6, Saul-Santana): GRAPHICS > CRT CURVE (AS CRT, FLAT,
      then 10-100%) beside CRT, so FULL's lines, stripes and glow can be had on a flat screen; by default the curve its
      CRT level has now (Cave68kSDK `port/crt.c`: crt_set_curve). DonPachi's tried and pushed by the owner
      (28-11-2026); DoDonPachi's and ESP Ra.De.'s the same code, to try
- [x] **CRT and CRT CURVE as percentages** (the owner, 28-11-2026): CRT is OFF or 10-100% in steps of 10, CRT
      CURVE AS CRT, FLAT or 10-100%; the ini takes any number from 0 to 100 (`light` and `full` still read, as 60
      and 100%, the same look as before). Cave68kSDK `port/crt.c`: between the old looks, 60% LIGHT, 100% FULL; to try
- [x] **The menus' entries fit their pages** (the owner: the menus getting full): a page with more entries than fit
      puts them closer together (never under 10 pixel lines apart), so none runs into the hints at the foot (the
      GRAPHICS and CONTROLS pages did), and a label too long for its value is cut short with a '.' (28-11-2026)
- [x] **The last direction pressed wins** (DoDonPachi Recomp #3, Chvddling): left and right held together, the one
      pressed last counts (the other again when it is let go), the same for up and down; keys and gamepads together;
      on by default, CONTROLS > OPPOSITE DIRS (LAST WINS / BOTH: the board's own way), [game] last_direction_wins;
      in all three ports' read_keys (28-11-2026), to try
- [x] DonPachi and DoDonPachi on the newest Cave68kSDK (with ESP Ra.De.'s VBLANK fix): their slowdown the same as
      before, every frame (DonPachi 200,000 VBLANKs, DoDonPachi 300,000 through both loops, old and new runtime)
- [x] **The backgrounds dimmed** (DoDonPachi Recomp #4, Chvddling): GRAPHICS > BACKGROUND DIM, OFF or 10-70%
      (Cave68kSDK video_set_dim, 28-11-2026): the layers darkened before the sprites go over them. DonPachi and
      DoDonPachi dim layers 0 and 1 (layer 2 is their text, and DoDonPachi's life bar frame; a few big enemies are
      background tiles and dim with it); ESP Ra.De. all three (its score and text are sprites). Checked on pictures
      of each at 50%; to try
- [x] **The power shown by style** (the owner asked for a check, 28-11-2026): the record's +$20 is the shot's power and
      +$22 the laser's whichever the style (the shot's code, func_0069BC, reads +$20; a miss in loop 1 keeps the
      style's weapon a level down and the other at 0: func_00659E), not the style's own and the other's; the panels
      and the SHIP gadget had them swapped with the laser style. Seen in a run (type C both styles, misses, the MAX
      item). The bombs read 127/136 for the continue's last few frames (the record cleared): shown as - then, both panels
- [x] **A drawing tablet read as a joystick** (DoDonPachi Recomp #6, rncar: a Wacom Bamboo Pad on Arch Linux, its
      axes resting at one end, the menus cycling): pads.c leaves alone a device named as a tablet, pen or touchpad
      (wacom, huion, xp-pen, tablet, stylus, digitizer, touchpad, trackpad, " pen"), and a joystick read as it is
      has an axis resting at one end (SDL_JoystickGetAxisInitialState) not read as held. All three ports (28-11-2026);
      confirmed fixed by rncar (01-12-2026)
- [x] A release of each game with them: DonPachi Recomp v0.17.0 (closes #6), DoDonPachi Recomp v0.8.0 (closes #3
      and #4; with moopa's Mac build, #5), 28-11-2026. ESP Ra.De. Recomp's first release still to come
- [x] **The bees back when training is retried** (DoDonPachi Recomp #8, rncar): RETRY TRAINING (and RETRY ON MISS) put
      the place's save state back, the game's bees with it, but the side panels kept counting the bees taken before
      (and a score falling back to 0 read as a continue). widgets_retried() begins the panels' run again from the
      place, the session's games and credits left as they are. Checked (headless: three bees taken, retried: 3 on
      the panel before, 0 after), 02-12-2026. DoDonPachi only (DonPachi's retry already puts its panels back with the place)
- [x] **Save states: more slots, names, and in training** (DoDonPachi Recomp #7, Chvddling; the owner: "rather large,
      some people like to have a bunch"): DoDonPachi's done, 02-12-2026: 100 slots (STATE_SLOTS; a used one about
      0.3 MB, still in memory only: a state holds the running program's stack, no good in another run); OPTIONS >
      STATE SLOT (A) lists them (SAVE STATES, 15 at a time), each slot's page SAVE HERE, LOAD, RENAME, DELETE with
      what it holds; a name made from the game ("TR 2-3 TYPE-A LASER"), RENAME typed (SDL_TEXTINPUT) or picked
      letter by letter (up / down, the font's characters), 20 at most, kept when saved over; a training game's
      options have SAVE / LOAD STATE and STATE SLOT, a state saved in training loading as a training game with its
      own place (refcounted kept_place). The menu's pages checked headless (pictures). To try in the game
- [x] **The panels' bees put back with a save state** (DoDonPachi Recomp #9, domainfilterdd, 03-12-2026): a state
      loaded, the BEES kept the ones taken before the load. widgets_save / widgets_load: each slot keeps the panels'
      run (the bees by stage, the stage's measures, the chain, the graph), put back with it (the session's counts go
      on). Checked headless: 2 bees saved, 3 more taken, loaded: 2 again (5 before the fix, then 8)
- [x] **Releases with the HQ music**: DonPachi Recomp v0.18.0 (closes #8: HQ MUSIC, EXTRACT MUSIC), DoDonPachi
      Recomp v0.9.0 (closes #9; HQ MUSIC, the save states of #7, the bees of #8 and #9, the tablet of #6),
      03-12-2026. Tried by the owner first: DoDonPachi through all its stages with the HQ music, no crash
- [x] **The chain's hits on the gadget panels wrong** (#10, LumenCrest, 07-12-2026: "regularly go higher than the
      game window", "don't even do anything during bosses"). (1) $1017EA, the HUD's hits, and $101842, MAX HIT, are
      BCD (func_0444AC adds each hit with ABCD): read as binary everywhere, the panels' CHAIN and BEST, game_watch's
      max_hit (achievements' 100/500/1000 combos, stats' best_hit_combo) and loop2.h's hits (its needed 624/768/816
      were the program's $270/$300/$330). Now gm_bcd_word / gm_from_bcd; ddonpach.stats without "hits_decimal = 1"
      has its best combo turned back (exact: the old value was the BCD word); achievements earned early are kept.
      (2) On a boss the HUD's chain is 0 and the game shows the laser's hits on it by the boss: $101820 (binary,
      $FFFF none; 9-25 matched to the pictures at 14 frames of a lasered 1-1 boss); in stages it runs beside the
      chain (both non-zero in 1,387 of 30,000 frames of a lasering run). The CHAIN gadget shows it, noted LASER,
      while the chain is 0. Checked with tests/panels_shot (GADGETS=2): 17 HIT, BEST 24 against the HUD's chain 17
      and MAX 24; the boss's 9, 12, 17, 21, 24 as the game's own. (3) The owner (07-12-2026): "combos during bosses
      still do not work": in the owner's replays the chain from before the boss stays in $1017EA (21, 34, 14), its
      timer $1017D0 at 0, the game showing only the laser's count. The gadget now shows the chain only while its
      timer runs, else the laser's count, else 0: played headless through the owner's replays' bosses
      (2026-12-07_193438, Japanese; 2026-11-26_132915), the gadget's number against the game's at every 90-120
      frames: the same each time. (4) The owner: the SHOT / LASER / BOMB cells "do not work": they counted (the
      owner's 26-11 replay: 964, 612, 102) but didn't follow the number over them (the ended chain's split kept, the
      boss's laser count not in them, a new chain above the old one's ended count taken as the same). Now: a rise
      after the chain's timer was 0 begins a new split; the cells show the chain's while it is live, the laser's
      count under LASER, else 0
- [x] **A replay "freezing" the game** (#11, LumenCrest, 07-12-2026: a short Japanese replay, on a Steam Deck, locked
      up before it got past WATCH / DELETE). Not the Japanese version's (six of its games recorded and played back
      headless, a copy of tests/replay_check with its version 1: all in step, the same at their ends): a replay's
      inputs run from the board's reset, so its game begins after the session's earlier games (the 6th's at frame
      33,064), and menu_play_replay ran those frames in one go, the window not answering. 07-12-2026: run a slice of
      14 ms a frame of the window's from the main loop (replay_catch_up), LOADING THE REPLAY nn% over a black
      picture; the menu and STOP REPLAY as ever. The owner, 07-12-2026: the stage showed behind it without its
      sprites: picture_wanted (at_screen_vblank's draw) left on from before; now off for the catch-up, those frames
      not drawn. 7,900 frames a second here (with the panels' bookkeeping). The owner
      had noticed replays slow to load too. Replays begun at their own game: the next item
- [x] **Replays from their own game, not the board's switch-on** (the owner, 07-12-2026: "maybe start a new replay
      once you press the Start button"; wanted in the next release, DonPachi Recomp's too). A replay needs the exact
      board at its start and a save state can't be carried to another run, so each game gets its own switch-on:
      main.c's quick_start, on a Start outside a game ($1017A5 bit 7, the attract mode and the ranking; or the mode 4,
      the title with a credit in; not the test mode, its mode $C with the flag clear) with a credit or free play: the
      board reset as F3, then run unseen with the port's own inputs, a coin every 12 frames (held 6) until the
      credits a game takes, then Start the same way until one is taken, to the ship select, every frame as the main
      loop's (recorded, the panels, achievements and stats, the high score table put back), none drawn. 1,469 frames
      (0.25 s) whenever Start is pressed; the replay's game then begins at frame 1,468. Checked headless (a copy of
      the path in a harness, tests/replay_check's way): five games started from the warning, the attract mode and
      after game overs, each replay in step and the same at its end, its catch-up 0.25 s. Older replays play the
      long way (LOADING THE REPLAY). The credits put in are spent on it (the board's are cleared by the reset)
- [x] **A game played by player 2 alone isn't offered as a replay** (found 07-12-2026 with the quick start's test):
      the mode word is 7 for player 1 alone, 6 for player 2 alone and 0 for both (as DonPachi's; 0 also outside a
      game, the lives telling), and replay.c counted only 7 and 8: player 2's game alone was never one, and a player
      2 joining ended the recording there (mode 0). 07-12-2026: 7, 6, 8, or 0 with lives; the score the better of
      the two, the ship and style the one playing's. Checked headless: player 1 then player 2 joining, recorded to
      the game over (5,984; before, ended at 4,027), and player 2 alone (offered at 5,344): both in step, the same
      at their ends
- [x] **HQ MUSIC: a moment of the arcade's song first** (DonPachi Recomp #8, BPzeBanshee, 06-12-2026; LumenCrest
      there, 07-12-2026, heard it in DoDonPachi's sound test too): a track read whole as its song starts, the
      arcade's music heard meanwhile. 07-12-2026, as DonPachi Recomp's: the next song's track read ahead
      (hq_songs.c read_ahead: the ship select's stage 1, a stage's boss, the boss's and stage clear's next stage,
      between the loops' stage 1, the continue's stage again; the ship select's at the disc's opening; the ending's
      credits as before), on the loader's own slot behind a song waited for (Cave68kSDK hq_music.c, from DonPachi
      Recomp), and the arcade's music quiet while a song's track is still read (main.c: hq_music_reading). The
      Saturn's .chd at the arcade's speed: the ship select, stage 1 and its boss from the disc at their first frame
      (before: 9, 34 and 32 frames of the arcade's)
- [x] **The same save states in DonPachi Recomp and ESP Ra.De. Recomp** (03-12-2026): 100 named slots, the list
      (left / right 15), SAVE HERE / LOAD / RENAME / DELETE, in each. DonPachi's in training too, with its panels'
      run kept with each state (it already was); its training's place no longer taken into the chosen slot (a
      refcounted kept_place with its setup, for the attempts' replays), a miss back to the last state saved or
      loaded in it (F5 in training, as before) or the place; a training state loaded after its training goes on as
      it. ESP Ra.De. without training or panels (not made yet). The menus' pages checked headless (pictures); to
      try in the games
- [x] **Hands-off testing** (the owner, 02-12-2026; all three done 03-12-2026: DoDonPachi's tests/soak.sh,
      DonPachi's tests/harness/soak.sh with its save state check too, ESP Ra.De.'s tests/soak.sh with the menu and
      the slowdown only, its replays, training and HQ music not made yet; found by two bugs that night: DoDonPachi's HQ music crashed at the
      stage 2 song's first loop, and its MUSIC and EFFECTS volume changed HQ MUSIC instead): `tests/soak.sh`, one
      script run in WSL before a commit or overnight, PASS or FAIL a line at its end. (1) The tools built with
      AddressSanitizer (and UBSan), so a bad read stops at its line even where the program would go on. (2) Whole
      games played by tests/player.h with the HQ music on, both discs, both loops and the ending: every song started,
      looped and changed many times. (3) Every menu page's entries pressed left and right, each changing its own
      setting only (the settings compared before and after), new entries checked by themselves. (4) The `.inp` runs
      kept played again and ended where they did before (the game and its slowdown unchanged). Not on GitHub (the
      ROMs are needed): on the owner's machine, maybe a nightly scheduled task. DoDonPachi first, then DonPachi and
      ESP Ra.De. DoDonPachi's done, 03-12-2026: tests/soak.sh (QUICK=1 a few minutes, all about 20; ONLY= some),
      tests/menu_check (new: two entries changing one setting, or one used and not saved, fail), hq_music_check ("-":
      no .wav; MORTAL=1), replay_check, slowdown_check against its last run, replay_crash's ends kept (now with a hash
      of the work RAM; its file_save.c path mended, as achievements_check's and panels_shot's). Both bugs put back:
      both found. It found too video.c's sprite row taken from left of the row (UBSan), and needed tasks.c's switches
      of stacks told to ASan (Cave68kSDK). libchdr built from its sources (no cmake). DonPachi and ESP Ra.De. next
- [x] **The PS1/Saturn HQ soundtrack** (DonPachi Recomp #8, BPzeBanshee): an option (off by default) playing the
      home versions' soundtrack in place of the arcade's music, from the .zip of .wavs the community shares (as Final
      Burn Alpha/Neo did; OGG/FLAC maybe later): the port seeing which song the game starts and playing the file
      instead, the game itself untouched. The player's own files, never in the repo. DoDonPachi too, if its home
      versions' music is shared the same way
- [ ] **RetroArch's shaders** (DoDonPachi Recomp #12, ericlin2522-debug, 08-12-2026: "more CRT TV shaders and
      filters, like spelunkomp"): RetroArch's slang presets (.slangp) drawn through librashader (its C API; MPL-2.0,
      fine to link from this BSD-licensed port), as Spelunkomp does: a handful built in (CRT Geom, CRT Lottes, CRT
      Guest, CRT Royale, scanlines, ...) and the player's own presets from a shaders folder beside the program (a
      RetroArch shader pack dropped in whole). librashader needs OpenGL, Direct3D 11 or Vulkan, so the picture drawn
      through one of those while a shader is on (SDL2's renderer has no shaders); our own CRT look and filters kept
      as they are when none is. The presets' own licences (mostly GPL-2.0-or-later, some public domain or MIT) in
      the downloads' notices. librashader is Rust: built for Windows and Linux into the release. Nothing taken from
      Spelunkomp's code (GPL-3). Made once in the port and carried to DonPachi Recomp and ESP Ra.De. Recomp
- [ ] **CRT output at the game's own lines** (Cave68kSDK #1, Enio-Perceval, 05-12-2026; the owner: "I will see what
      I can do"): on a 15 kHz CRT through CRT Emudriver (a Sony Wega, turned for TATE), exclusive full screen stays at
      the desktop's mode (480i, the highest at 15 kHz) and scales the picture. Wanted: exclusive full screen in a mode
      of the board's own 240 lines (320 x 240 at 57.445 Hz, the picture as the board sends it, no scaling, the CRT
      turned by the player). A CRT OUTPUT setting: the mode the system lists nearest the board's (SDL's display
      modes), else a "super resolution" one (2560 x 240: the columns stretched by the CRT, the lines one for one); on
      Windows a mode made as the game starts with Switchres (as GroovyMAME, and Spelunkomp's CRT output: its idea
      only, none of its code, GPL-3), synced one frame a refresh. Needs the player's report of what their card lists
- [ ] **The renderer: a crash on old graphics cards** (Cave68kSDK #1, Enio-Perceval, 05-12-2026): with CRT
      Emudriver's cards (old Radeons) the game crashed at once with the renderer on AUTO or any other but SOFTWARE
      ([video] renderer = software by hand worked). A renderer that can't be made already falls back to software
      (main.c), so it is one that is made and then crashes: on Windows AUTO asks for Direct3D 12. To ask: their
      esprade.log / crash log and the card and Windows version. And a guard whatever the cause: the renderer's
      name written to the settings as the window opens and cleared after its first frames shown, so a start that
      never got there starts the next time with SOFTWARE (and says so in the log and the menu). The guard done
      09-12-2026 (main.c, renderer_guard_start: ddonpach.renderer beside the program, from just before the window
      until 120 pictures shown or a proper exit; checked headless on Linux: kept by a kill, gone after the
      pictures); the cause still to find from their log

## Next

      DoDonPachi's, 02-12-2026 (DonPachi Recomp's SDK parts: hq_music, cd_audio, flac_write, music_extract): the
      arcade's 11 songs (#55-#65) each one looped sound on the YMZ280B's voice 0, known by its start (tests/music_log;
      Hibachi has the bosses' #56: tests/hibachi_music). The owner's Saturn and PlayStation discs (CHDs) hold the same
      recordings in another order (most of them identical), their long tracks the song looped again and again sample
      for sample: stages 1/4 = Saturn 04 / PS 07, 2/5 = 05 / 02, 3/6 = 06 / 10, bosses = 08 / 03, between the loops =
      11 / 09, 2-7 = 09 / 11, the ending = 10 / 08, the stage clear = PS 04 (the Saturn's from its sound chip, not
      a CD track: the arcade's), the ship select (#59, start $315EA6) = 13 / 06 (the owner found it by ear, 02-12-2026: the same samples on both; it repeats
      every 29.989 s, not exactly, so looped 1.0-30.99 s with the crossfade), the continue and name entry (#58,
      $200000) = 02 / 05 (the owner by ear, the name entry; its notes 0.98 like #58's, the others 0.93; the same
      samples on both; looped 1.0-38.48 s, 4 times its 9.371 s). The Saturn's 12 the credits (the owner by ear:
      after the ending's 10, hq_music_ended and hq_music_prefetch; the PS's 12 is 180 s of silence). #65 ($167D98)
      never heard. The program's table of the 11 songs at $6D132 (pointers) and $6D15E on (each: start, loop start,
      loop end, end). Not the arcade's (the owner, 02-12-2026): the Saturn's 03, its own special stage's, and 07, a
      second boss fight's (the bosses' song again, another take; where the Saturn plays it not known). All matched.
      Told apart by track 4 (424 s or 10.9 s).
      ports/sdl2/hq_songs.c, SOUND > HQ MUSIC and EXTRACT MUSIC, stereo; checked with tests/hq_music_check on both
      CHDs (ship select arcade, stage 1, the boss, the clear, stage 2). To hear: build/hq_music_listen.wav
- [ ] **The picture and the slowdown against the real MAME** (owner, 23-11-2026: first on the list; the slowdown part
      parked 26-11-2026, see its last item): a Lua script for
      the owner's own MAME (`mame ddonpach -autoboot_script ...`) that plays tests/player.h's inputs by the VBLANK,
      holds P1's time without harm at $80 from VBLANK 2,500 as cref_timed's INVINCIBLE=1 does, saves the picture at
      chosen frames through both loops (and 2-7) and logs the frames MAME's own machine slows down on. The port's
      pictures at the same frames (a test tool) compared pixel by pixel; the slowdown log against slowdown_check's.
      Covers "The picture side by side with MAME's own" and "The slowdown against the real MAME" below: our checks so
      far run MAME's 68000 core on Cave68kSDK's board model, so MAME's own drawing and timing are not yet compared
      - [x] Written 25-11-2026: `tools/mame/ddp_check.lua` (MAME 0.254+; its header has the command line) writes
            build/mame_check: log.txt (a line a VBLANK: the inputs, whether the game came to its wait since the last
            VBLANK, a signature of both ships' records and the scores), and every 5,000 VBLANKs the work RAM and
            MAME's picture. `tests/mame_compare DIR` plays the port with MAME's logged inputs, lines the two up by the
            game's first wait (after the self-test), and compares each VBLANK's slowdown and signature, and the RAM and
            the pictures where MAME kept them (the first pictures that differ written as PPMs). Checked on itself:
            MAKE=1 writes the folder from the port (SHIFT=N: MAME's count N ahead), compared the same
      - [x] The owner's first run (MAME 0.289, 25-11-2026; run without -noplugin / -nocheat, which his MAME
            hasn't: the high score table was the game's own all the same). Found: (1) the script gave the inputs a
            VBLANK late (MAME's frame notifier comes after the VBLANK's interrupt read them): ddp_check.lua 0.2.0 gives
            the next VBLANK's, and mame_compare finds the delay itself (0, 1 or 2: the one that keeps the two the same
            longest) so either script's log compares; (2) with that, the same for 4,148 VBLANKs (the ship, the scores,
            every slowed VBLANK), then at VBLANK 4,149 (1-1) MAME's own machine slowed down a frame where the port,
            and MAME's 68000 core on Cave68kSDK's board, didn't: the board model takes a little less time there than
            MAME's machine. Everything after differs from that alone (the games go apart)
      - [x] A second run with ddp_check.lua 0.2.0 (25-11-2026): "0 VBLANKs later", the inputs lined up. The same
            until VBLANK 3,188 (another place: the first run's inputs were a VBLANK late, so its game went another
            way), where again MAME's machine slowed down a frame and the port didn't: the same way both times
      - [ ] Step 1 of finding it: ddp_check.lua 0.3.0 writes waits.txt, each game frame's end in the 68000's cycles
            (MAME's time in the write tap, the CPU's own), and mame_compare sets it beside the port's (m68k_time at
            its wait) for every frame before the two part: mame_compare_waits.txt, the difference and the port's
            spare to the next VBLANK. Its shape tells the cause (the same each frame: the VBLANK's place or the
            interrupt's answer; more on busy frames: wait states; at the sound's starts: the YMZ280B). Checked on
            itself (MAKE=1: 0 cycles every frame). The owner's third run (25-11-2026, 0.3.1), the 3,047 frames
            before the two part: MAME's frames ended about 1,460 cycles sooner, steadily; now and then a pair of
            frames 1,400 shorter and 1,400 longer; from frame 1,840 on, some busy frames up to 30,000 cycles longer
      - [x] Found, 1: MAME's VBLANK interrupt comes 90 us (1,440 cycles) before the frame's end, not at it (cave.cpp:
            cave_state::interrupt sets the interrupt's timer to 17376 - m_time_vblank_irq us after the screen's
            VBLANK; init_donpachi, which init_ddonpach calls, sets m_time_vblank_irq = 90: DonPachi's too). The phase
            matters against the YMZ280B's interrupts (its clock runs from the power on) and the 2,000 us window after
            the VBLANK (agallet_vblank_irq). Tried in a copy of game_program.c (the VBLANK at FRAME_CYCLES - 1,440):
            the steady 1,460 gone (about -50 cycles left), the two still part at VBLANK 3,188. In Cave68kSDK
            (25-11-2026): cave_board_desc's vblank_lead_usec (90 for ddonpach and donpachi), program_set_vblank_lead
            (on; off for replays and crash files from before: replay format 2, DDPINP02). cref_timed and the slowdown
            checks take it too (NO_VBLANK_LEAD=1: the old timing). Checked: cref_timed against slowdown_check, 20,000
            VBLANKs and INVINCIBLE=1 100,000 (94,987 game frames, 5,012 lagged in both), the same at every frame;
            replay_check's six games in step; DonPachi's 20,000 (19,562 frames, 437 VBLANKs without one in both),
            its replays, training replays and crash files the same
      - [x] Then the pairs and the large ones (1,848: +18,800): ddp_check.lua 0.4.0 writes irq.txt, each read of the
            interrupt's cause and of the YMZ280B with its cycle, for the first 6,000 VBLANKs, to set beside the
            port's (a probe build with a hook in a copy of machine.c's irq_cause). The owner's fourth run (-sound
            none): MAME's YMZ280B raises its interrupt only at its next stream update (ymz280b.cpp: "signaled on next
            CPU execution"), so it comes late by however long that is: an emulation artifact, not the board's, and
            not copied. The fifth run (sound on, 25-11-2026): the same to the cycle as the fourth (MAME's sound
            output changes nothing). Confirmed with a probe (a copy of the port's sound.c and machine.c, not kept):
            814 of MAME's 1,127 sound interrupts in the first 6,000 VBLANKs come on a 20 ms tick (every 320,000
            cycles from the power on: MAME's 50 Hz stream update), the rest just after the program touches the chip;
            the port's at the voice's last sample, as the chip does. With the port's sound interrupt held to MAME's
            updates the same way, the two stayed the same past 3,188 to VBLANK 4,159 (frames' ends -0.2 cycles apart
            on average, from +144), and 305 of 452 sound interrupts came on the same cycle; the rest a tick apart
            (MAME's updates don't fall on every tick). So the parting is MAME's emulation, not the board's: the
            port stays as the chip. Comparisons with the real MAME hold only to the first frame the late interrupt
            tips over
      - [x] The pictures (owner's sixth run, 25-11-2026: DDP_EVERY=100, DDP_FRAMES=4000, build/mame_pics). MAME's
            picture at its VBLANK N is the port's as interrupt N-1 ends (mame_compare compares N with N and N-1 as the
            port is at the VBLANK, not as it shows it). Probed (copies, not kept): the port's picture drawn at the
            screen's own VBLANK (the interrupt's 90 us lead after it) is MAME's to the pixel at all 19 pictures to
            1,900 (the warning, the attract mode, the title); drawn as the interrupt ends, as the port does now, 18
            (1,400: a step of the warning's fade the game writes in those 90 us). From 2,000 on (the ship select,
            stage 1) what moves differs (explosions' debris, bullets, the select's radar, a text typed in): the
            game's own state, not the drawing (the layers, colours and sprites line up; latching the sprites later
            is worse). With the sound interrupt held to MAME's updates (the probe above) 2,300-2,500 come out the
            same too; the rest is not separated from MAME's sound updates. The work RAM's snapshots don't compare:
            ddp_check.lua reads them at another point of the frame (counters one apart even at VBLANK 200)
      - [x] The picture drawn at the screen's VBLANK (the frame's end) instead of as the interrupt ends (25-11-2026):
            Cave68kSDK's program_at_screen_vblank (the frame's end, the lead after the interrupt; with no lead, as
            the interrupt returns), main.c's at_screen_vblank and look_ahead on it, latency_check too. mame_compare
            compares MAME's N against the port's picture so drawn after interrupt N-1, counts the pictures before
            the two part apart from those after, and no longer compares the RAM. The sixth run: 20 of 31 the same
            before the parting (all to 1,900, and 2,100); the 11 that differ from 2,000 on are the game's state
            (above). Checked: MAKE=1 (and SHIFT=3) the same; slowdown_check with the hook drawing writes the same
            waits as without; cref_timed against slowdown_check 20,000 the same; replay_check's six in step;
            latency_check: the board 2 frames, FAST 1, ARCADE 2, as before. DonPachi Recomp's port doesn't use it yet
      - [ ] **The picture line by line, as the board draws it** (owner, 25-11-2026: on the list, not now). Found
            drawing each frame both ways over 20,000 frames: the vblank interrupt is still running at the screen's
            VBLANK in every frame (by up to 4.5 ms), and in 934 (5%) a picture drawn there (MAME's way, 0.5.0's)
            differs from one drawn as the interrupt returns (before 0.5.0): a colour's step (the WARNING's flash), now
            and then the scroll. The board draws line by line as the screen scans, the interrupt's later writes
            reaching the lines drawn after them, so it is neither. The way: the scroll, line-scroll and palette
            writes kept with their cycle during the frame, and each line drawn with what was set when the board
            draws it (the visible lines' times from MAME's screen: 271.5 lines a frame); the sprites as now (the
            sprite chip takes them at the VBLANK). Then checked against MAME (its drawing a frame at once) and, if
            ever, a capture of a real board. In Cave68kSDK's video, for both games (DonPachi Recomp keeps drawing as
            its interrupt returns until then)
      - [ ] VBLANK 4,149: how near its time the frame came in the port, what ran in it, and what MAME's machine
            spends there that the board model doesn't (wait states, the VBLANK's place in the frame, the YMZ280B's
            interrupt); fixed in Cave68kSDK if so, then checked again to the end
      - Parked (owner, 26-11-2026, as DonPachi Recomp's): the parting found so far is MAME's own (its YMZ280B's
        interrupt held to its sound updates), and what a difference of a few cycles changes is which frames slow
        down in a given game, not the game, its scoring, picture or sound, or how much slowdown there is.
        DonPachi Recomp found the same kind of drift from the boot on (its random numbers, counted on the
        frame's wait, a round apart): see its TODO. It matters for MAME input recordings played on the port;
        taken up again with those, if ever

## Translating the program (step 4 of the SDK plan)

- [x] The ROM set read (both versions); the program's chips interleaved, checked by the reset vector.
- [x] The translator's profile: the memory map, the frame wait (0571AC, as DonPachi's).
- [x] DonPachi's call tables carried over by matching code (tools/match_code.py).
- [x] `--check` clean: all 1,650 routines translate (DoDonPachi's own calls added: the records' callbacks, the stage routines, a movem with A7).
- [x] The C builds against Cave68kSDK (all 1,662 routines; tests/build.sh, include/game_board.h).
- [x] It boots: the warning screen, the title screen and the attract mode's demo, drawn right (tests/boot.c).
- [x] The whole game checked against MAME's 68000 (owner, 18-11-2026): player 1 kept from harm (INVINCIBLE=1 in
      tests/slowdown_check and tools/cref/cref_timed: $102CCA, the time without harm after a life, held), both loops to
      the last boss. The base player (tests/player.h) and the six of tests/players/ (types A, B, C, shot and laser, button
      C, bombs): 300,000 VBLANKs each, the same at every game frame (270,000-290,000 each), but type B laser's (below).
      Found and fixed: 02C52C's command 4 (call_tables.py PAST_THE_STUBS: the objects' timed scripts), and the movems
      with A7 (MOVEM_WITHOUT_SP) 8 cycles short each (their time now the 68000's). The C now built with
      `decompile.py --checks`: a jump-table value with no case stops the program (invalid_jump, the crash log and the
      replay), never a silent skip. A sweep with every switch reporting (all players, the attract mode, continues,
      2 players, the test mode) found no other. Tools: CYCLELOG=FILE (each frame's cycle at its wait, both sides),
      cref_timed TRACE_CYCLES=1 (each traced instruction's cycle)
- [x] **An interrupt over the stack's temporary bytes, as the board has it** (owner: "this needs to mirror the
      arcade board, that's the point"): 057A70 (a number to
      decimal digits) builds its digits below the stack pointer (movea.l A7, A0; move.b Dn, -(A0) x3, clr.b -(A0))
      and reads them back as a long; an interrupt in between (the YMZ280B's) pushes its PC and status register there
      on the 68000, and the digits read back are those bytes: a glitch the arcade and MAME show, the port not (the C
      keeps the bytes in its own variables). Rare: once in about 2 million frames of the checks (type B laser's run,
      game frame 47,518: 672 cycles more on the board, the game going its own way after). To match it: the runtime
      counting the interrupts taken and the status register as they came, the C of this routine writing the frame's
      bytes into its slots when one came between its writes and its read.
      Done 18-11: the frame's bytes there are the PC's alone (the 68000 pushes the PC at A7-4..A7-1, its status
      register below), so no flags are needed. tools/call_tables.py STACK_DIGITS (057A6E and its twin 001F98, the
      only two: a scan for "movea.l A7, An"), applied by tools/decompile.py after the core writes src/
      (interrupt_frames: after each of the 4 writes, if program_interrupts() moved, the slots get the next
      instruction's address). Checked: all 7 full-game runs the same as MAME's 68000 at every frame, type B laser's
      included (290,204 game frames)
- [x] The Japanese version (`ddonpachj`, Master Ver. 97/02/05: its own program chips u27.bin and u26.bin, the rest
      the World set's; owner's merged ddonpach.zip has them in ddonpachj/). Done 20-11-2026, as DonPachi Recomp's:
      - The programs compared (tools/version_map.py, DonPachi Recomp's): 97.9% of the words matched, the code moved
        (by 0, -888, -952 bytes and so on); the work RAM the same (the 905 addresses each program names: the same
        ones), so the port's features (training, the panels, achievements, statistics, cheats, hitboxes, sounds) work
        on it as they are.
      - `python tools/decompile.py --set japan` writes src_jpn/ (about 70 minutes): symbols.txt's names carried over
        (build/decompile_jpn/symbols_jpn.txt: none left out), tools/call_tables.py's and game_profile.py's addresses
        through game_profile.here (the International address's place; where the aligner had no run, in 049DF4's five
        repeated copies, a nearby run's shift taken if the instruction is the same there), jpn_names.h naming its C
        jpn_NAME; CMakeLists.txt and tests/build.sh build it in beside the other (the SDK's DONPACHI_JAPAN_PROGRAM),
        the runtime runs the program of the set loaded.
      - Checked against MAME's 68000 (tools/cref/cref_timed and tests/slowdown_check with VERSION=1; cref_timed's
        frame wait the Japanese program's, 056DF4): the attract mode (30,000 VBLANKs), the test player's game
        (60,000) and, kept from harm, both loops into Area 7 (240,000): 309,710 game frames, all the same at every
        frame, the same frames slowed down.
      - The port: VERSION: WORLD / JAPAN first on the main menu (switch_version, from the reset: its data, EEPROM, high
        scores and stage bests, the save states and kept training places let go; DonPachi Recomp's), `[game] version`;
        a Japanese version chosen but not there at the start: the World one, told on the menu. Its data taken on the
        first run with the World one (owner, 20-11-2026: a merged ddonpach.zip or ddonpachj.zip beside it, nothing
        asked; the first run's window asks for ddonpachj.zip after ddonpach.zip, skippable), else asked for when
        JAPAN is first chosen; ddonpachj.zip alone goes over the World data. Checked (Linux, headless): merged,
        World alone and separate sets; started as Japan (its own EEPROM file)

## The board (in Cave68kSDK)

- [x] The picture: the 8-bit text layer, the palette's banks of 256, the sprites' byte order (the stage backgrounds
      are sprites: layers 0 and 1 stay empty).
- [x] The picture checked against MAME's source: the layers' offsets, the background colour, the colour banks and
      the priorities are MAME's (cave_v.cpp, sprite013.cpp, init_ddonpach). The small dark shapes are the wrecks
      ground enemies leave (their colour bank is dark). The layers' row-scroll and row-select added to Cave68kSDK
      (MAME's), in case a later stage uses them (the first stage and the demo do not).
- [x] The picture side by side with MAME's own, from a later stage. (Not a player that gets further: the full-game
      check below has one, and the real MAME's game drifts from the port's within a few thousand VBLANKs, its YMZ280B
      interrupt held to MAME's own sound updates.) The way (26-11-2026): tools/mame/ddp_check.lua 0.5.0 keeps the
      board's video memories (video_N.bin: sprites, layers, their registers, palette, video registers, work RAM) with
      MAME's picture every DDP_VIDEO_EVERY VBLANKs (2,500) and the one before; tests/mame_redraw puts each in the
      port's board, draws it as the port does and compares it with MAME's picture: MAME's own drawing against the
      port's at every stage the run reaches, however far the games have parted. Checked on itself (MAKE=1: 12 states
      from the port, all drawn the same). The owner's run (MAME 0.289, 26-11-2026, build/mame_redraw): ALL 120 PICTURES
      THE SAME, pixel for pixel, 1-1 to 1-6, 2-1 to 2-6 and 2-7 with Hibachi (27 points there). Found on the way:
      MAME's memories are kept after its interrupt has begun, where the game has already turned its sprite bank over
      ($800008 bit 0): MAME's picture N is N-1's memories with the other bank (113 points; the other 7 the same
      either way). Not a difference of the port's: where the script keeps them
- [x] **The arcade's slowdown matched** (owner: very important, for every game on this board). The original program on
      MAME's 68000 core at the board's timing (tools/cref/cref_timed) against the port (tests/slowdown_check), the
      same inputs (tests/player.h): over 150,000 VBLANKs (about 42 minutes), the same board at all 147,446 game
      frames, on the same VBLANKs, 2,553 VBLANKs lagged in both; and with a second player (sweeping faster, a bomb now
      and then) 147,002 of 147,002. Found and fixed on the way: three jumps past their stub tables, a routine reading
      its caller's stack, the core's DIVU by a constant (it lost the remainder), a jump table whose fourth case is the
      code after its three stubs (053E20: sprites of priority 3), and four object types whose first pointer is code,
      not a count (147, 149, 180, 206: made by 03622A, which calls that pointer at 036278).
- [x] The same check with a player that goes further into the game (done 18-11-2026, ticked 23-11-2026): P1 kept from
      harm from VBLANK 2,500 in both (cref_timed and slowdown_check, INVINCIBLE=1, the same write on the same frame),
      the test players through both loops, 2-7, Hibachi and the ending with every ship and style: the same board at
      every frame and every lagged VBLANK (commit 66d772f, "Full-game check against MAME")
- [x] The YMZ280B sound chip (in Cave68kSDK, after MAME's ymz280b.cpp): its voices, the mix, and its interrupt at the
      sample a voice ends, in the port and in tools/cref alike. DoDonPachi's interrupt handler tells the chip's
      interrupt from the VBLANK's by the time (the cause's bit 2), so it is part of the slowdown: checked again over
      150,000 VBLANKs, the same at all 147,505 game frames (2,494 lagged in both), and 147,399 of 147,399 with the
      second player (2,600 lagged).
- [ ] Listen to it against MAME (the levels, and the samples' order u6 then u7): by ear, or recordings of the two
      side by side (MAME's -wavwrite against the port's).

## The port

- [x] **Which monitor** (a player's request: DonPachi Recomp's GitHub issue #5, 25-11-2026, for all the ports: a
      monitor set up for TATE, without making it Windows' main display): GRAPHICS > MONITOR, MAIN or 1 to 8, each
      shown with its size ("2: 1080X1920"); `[window] monitor` (main or a number), `--monitor N` for a run. The
      window, full screen too, and the ROM window open on it; chosen in the menu, the game moves there at once (out
      of full screen, centred, back in). One not connected: the main one. The log names the monitor used. As
      DonPachi Recomp's

- [x] The game in a window (ports/sdl2, DonPachi Recomp's port cut down): the picture with its video settings
      (scaling, scanlines, the CRT look, the pixel-art scalers, rotation), the sound, keys and gamepads
      (ddonpach.ini), the EEPROM kept, save states, fast forward, MAME's cheat files, the ROM drop window, its own
      icon. The test mode: the service switch held 2 seconds at the title (the game ignores it on its warning screen
      and at the reset, so F4 holds it instead of resetting).
- [x] **Any gamepad or arcade stick** (owner, 23-11-2026, from a DonPachi Recomp player's report: a controller not
      seen): `ports/sdl2/pads.c`, as DonPachi Recomp's. gamecontrollerdb.txt (SDL_GameControllerDB, zlib, 2,310
      layouts as of 23-11-2026: `ports/sdl2/release/`, copied beside the program by the build and the release
      scripts) loaded at the start; every device opened on SDL_JOYDEVICEADDED, a plain joystick when SDL has no
      layout for it (one with no stick or hat, or fewer than 2 buttons, left alone); its buttons, axes and hats
      bound by number on the CONTROLS page (`joy_button_N`, `joy_axis_N+/-`, `joy_hat_N_dir`), beside the gamepad's
      named ones; defaults until bound. The log names each device. Checked by DonPachi Recomp's
      `tests/harness/pads_check` (SDL's virtual joysticks: the same pads.c). Fixed 23-11-2026: a device plugged in before the first run was missed (the ROM drop window took its SDL_JOYDEVICEADDED): `pads_scan` once that window may have run. Not done: a plain joystick's button to
      open the options menu (Esc does)
- [x] Auto-fire on button C (owner): the test mode's "C BUTTON FULL-AUTO", as DonPachi Recomp's home default (EEPROM
      words 1 and 4, bit 2 of word 4); [game] c_button_full_auto, on by default, sets it as the game starts.
- [x] Type C's pods (owner): they showed for a frame and never fired. A translation bug: the jump table at 00E008
      (by the ship's type) had type C's code right after its 2 stubs, which the translator missed. Fixed in
      tools/call_tables.py (PAST_THE_STUBS); every ship type and style checked against the original on MAME's 68000
      with button C held, the laser and bombs: exact over 20,000 VBLANKs each.
- [ ] Better graphics, never touching the game (owner idea): the picture is made from the board's memories after the
      frame's work, so the renderer can change freely. First: the layers and sprites scaled one by one (sharper than
      the whole frame's scalers), an option off by default, in Cave68kSDK's video.c for every game on the board.
      Later perhaps: replacement art packs, a GPU shader pipeline; a wider picture is a judgment call (the game
      only places things on its own 240 x 320).
  - [x] **The first: filters by layer** (owner, 20-11-2026; both games): GRAPHICS > BY LAYER (`[video]
        filter_layers`, off by default; `ports/sdl2/layer_filter.c`, as DonPachi Recomp's). Cave68kSDK's
        `video_draw_planes` gives each tile layer and the sprites apart (a colour with its priority key in the top
        byte), the FILTER's scaler makes each larger, `video_compose` puts them together by the board's rules. Scale2x,
        Scale3x and MMPX only (they pick among their input's pixels; xBR blends: NO (XBR) in the menu, the whole
        picture's). The port's overlays (hitbox, aura, bullets, a notice) stay sharp; the menu up, the whole picture's
        scaler. Checked: `tests/layer_check` (the planes put together are `video_draw`'s picture, pixel for pixel, every
        third frame of 120,000 VBLANKs of the test player); a picture of 1-3's mesh over the ground (MMPX: crossing
        lines clean by layer, blobbed over the whole picture); about 4 ms a frame against 1 over the whole picture
        (the cloud's 2 cores). Not seen yet on the owner's PC
  - [x] **The filters cheaper** (owner, 21-11-2026: a high priority; his FPS log with xBR 4x: SHOW 11.7 ms of a
        17.4 ms frame, 201 late frames in 7.5 minutes). xBR: only the sub-pixels a corner's lines reach are worked
        out (the rest written as the pixel), luma kept in bytes: about a quarter less time (xBR 4x 4.84 to 3.70 ms on
        the cloud's 2 cores; the same pictures, every one of 600 frames compared); the work shared across up to 8
        threads (was 4). The FPS log now times FILTER and UPLOAD (the pictures given to the graphics card) inside
        SHOW, to see where the rest goes
  - [x] The owner's second log (21-11-2026, xBR 4x): late frames 201 in 7.5 minutes to 24 in 5.75; FILTER 2.05 ms
        a frame (was most of SHOW's 11.7), UPLOAD 2.7, PRESENT 5.2. The one hiccup he felt (19:59:03): RUN 119.8 ms,
        the game's frame itself, and RUN 12-18 ms about once a minute: the statistics' save each minute of play
        (stats.c SAVE_EVERY), its file written in the frame. Fixed: every file written in play (statistics,
        achievements, high scores, the stages' bests) built in memory and written by a helper thread
        (`ports/sdl2/file_save.c`; the tests write at once, FILE_SAVE_SYNC); written out as the program closes
  - [ ] Next, by the owner's new log: if UPLOAD or PRESENT is the cost (the 4x picture is 4.9 MB a frame to the
        graphics card), the scaler on the graphics card instead (a shader: SDL2's renderer has none, so OpenGL or
        Direct3D directly, or SDL3's GPU API), or a renderer that uploads quicker
- [x] **The side panels, DoDonPachi's own** (18-11-2026; `ports/sdl2/widgets.c`, GRAPHICS > SIDE PANELS,
      `[video] side_panels`, on by default): as wide as the screen leaves room for (owner: DonPachi's left black at
      the sides of a 16:9 screen): main.c works the width out from the screen's shape, WIDGET_W (120) to 256 game
      pixels, at the picture's own scale; the game's picture is never changed (owner: it must stay the arcade's).
      Each widget is laid out for any width. The game's memory they read is listed in widgets.h (found by
      watching whole games of the test players). Checked with `tests/panels_shot` (pictures of the panels beside
      the game at 120, 156 and 251 wide) and the port itself (SDL's offscreen driver).
- [x] **Widget ideas for the side panels** (owner, 18-11-2026):
  - [x] The power level, 1 to MAX: DoDonPachi keeps two levels, 0-4 each ($102CAC the style's own weapon, $102CAE
        the other): a power-up raises both, so there are no halves; a life lost takes the first down one and the
        second back to 0. Shown as two rows of five (SHOT, LASER: LV 1-4, MAX)
  - [x] The stage's score against the best ever for that stage (`ddonpach.stages`: the 12 stages of both loops,
        from clean games; a stage after a continue doesn't count). As a list (owner, 18-11-2026): the loop's six
        stages one under the other, each finished one's score and + or - against its best, the one being played
        live, those to come with their best
  - [x] The board's FPS with the percentage of slowdown (over the last second, this stage, this game)
  - [x] **The bee tracker, from DonPachi** (owner, 18-11-2026): the stage's 13 bees on the left panel, greyed until
        taken ($103F8E: the bees since the stage began or the last miss; the panel counts its rises in each stage;
        the icon from the bee's own sprite, $4496 in palette $17, at half size)
  - [x] **The high score chase** (owner, 18-11-2026): the score against #5 of the table, then #4 once passed, up to
        #1; a line in each place's colour on the graph where it was passed
- [x] **Fixed** (owner's playtest, 18-11-2026): a game started from the ranking after a game over (Start pressed
      there, the attract mode never coming) was taken for the last one going on: its score back to 0 read as a
      continue, so its stages showed UNRANKED, and the graph and stage list went on from the last game. The game's
      mode ($1017A6: $B the ship select, 7 playing, 8 the continue's count down, 4 the ranking) now says when a game
      is on and when a new one begins; the high score file's "a new game" (a tainted game's next) the same. A
      real continue still makes its stage UNRANKED (its score starts again from 0 part way); the stages after count.
- [x] **The input display, as DonPachi Recomp's** (owner, 18-11-2026): at the left panel's foot, under the bees, the
      stick (3 x 3 cells, the way it points lit) and the S, B and C buttons, lit while held: what the board is given
      each frame (IN0, or IN1 when the panel follows player 2), so what the game reads. The bees' section a little
      tighter for the room (at 120 wide: the bees in two rows, the controls under them). Checked on pictures
      (`tests/panels_shot` at 120, 156 and 251 wide: the stick and SHOT lit as the test player holds them)
- [x] **Bullet count with the slowdown** (owner, 18-11-2026): on the left panel's BOARD section, under the FPS: the
      slowdown now, BULLETS (the enemies' bullets on screen), and a graph of the last 5 seconds (288 board frames,
      the newest at the right): a bar for the bullets (the most in a column's frames), red where a frame was slowed,
      gold where not, against the most in that time (40 at least, to 20s). It replaces the slowdown's bar; "OF
      57.55" beside the FPS where the panel is wide enough. The bullets: the records at $106CB6, $40 each, 245 of
      them (to $10A9F6; func_0057EE tests the first 225 in loop 1, all in loop 2), +0 bit 15 in play (the slots
      not in play keep their old positions); counted on the frames that aren't slowed (the memory half way through
      a frame otherwise). Checked: each counted bullet marked on the picture lands on one (114 in 1-2's boss fight);
      the table at $10A9F6 ($20 each, 160, tested after them with the ship's box moved) is not the bullets. Found
      with it: the slowdown isn't only bullets (1-2: 33% slowed with 9 on screen, a crowd of tanks and explosions)
- [x] **The second loop's qualification** (owner, 18-11-2026: maybe; 21-11-2026: wanted, "absolutely"; done
      22-11-2026): `ports/sdl2/loop2.h`, the right panel's LOOP 2 (`widgets.c`, under a shorter score graph). The
      game's rule, read from its program (World 040A00 on, Japanese the same; the hits' table 040038 / 03FCC0): at
      1-6's end, alone ($1017A8 bit 6), first credit ($10174E = $0100) and any of misses ($101948) <= 2, MAX HIT >=
      624 / 768 / 816 by the ship's record +$1C, score >= $05000000, stages of all 13 bees ($1017C2) >= 4. Not the
      guides' 270 / 300 / 330. Loop 2 can't be continued (the count down ends the game) and Hibachi asks nothing
      more: 2-6 cleared, 2-7 next. `tests/loop2_check`: the game's choice against loop2.h at each edge, PASS
- [ ] **MAYBE: a death map** (owner, 18-11-2026: maybe; 21-11-2026: to decide once he sees how it looks): where each life was lost and each bomb used in a stage, as
      marks on a bar of the stage's progress (its scroll position, $10198E), kept across games (in a file beside
      `ddonpach.stages`), so the stages' hard places show
- [x] **MAYBE: the next extra life** (owner, 18-11-2026: maybe; done 21-11-2026: the right panel's "1UP IN" under
      the high score chase, the amount still to score; "1UP" alone where the panel is narrow; NO MORE after the
      last; a dotted line on the graph at its score once that is under the graph's top. $101950 / $101954, the next
      extend's score, as game_memory.h; the graph 12 pixels shorter for the line. Checked: tests/panels_shot,
      the test player through 6,000,000 to 20,000,000): the score of the next extend and how far there is to
      go, from the game's own extend scores (to find, where it gives the life: game_watch.c's "extended" event)
- [ ] ~~**MAYBE: a hit chain meter**~~ (owner, 18-11-2026: maybe; 21-11-2026: not needed, the game's own HUD shows
      the chain): the live hit count large, the chain's timer draining as a bar, and the best chain this stage and
      this game ($101842: player 1's MAX HIT; the count and its timer to find)
- [x] **Tooltips in the options menu, as DonPachi Recomp's** (owner, 21-11-2026; done 21-11-2026: `item_help` and
      `menu_help` in menu.c, a text for every entry (checked: each of the enum's), the cheats', achievements',
      statistics' and replays' as theirs; `widgets_draw_help` in widgets.c, drawn by main.c's `draw_panels` over the
      right panel while a page is up; checked on a picture of the GRAPHICS page's help at 156 wide): while a menu page is up (with
      the side panels on), the right panel becomes a HELP panel: the chosen entry's name, then what it does, in
      lines broken at the spaces to the panel's width. DonPachi's way: `menu_help()` in `menu.c` (`item_help`: a
      text for every entry, the controls' actions, cheats, achievements, statistics) and `widgets_draw_help()` in
      `widgets.c`, drawn by main.c in place of the right panel while the menu is open. Every DoDonPachi entry to
      get its own text (the training's places and ON PACE, SPEED, the sound mixer's groups, BY LAYER, VERSION...)
- [x] **The FPS meter on a side panel, not over the game** (owner, 20-11-2026; done 21-11-2026: with the panels shown,
      F9's meter is a box over the right panel's score graph, GAME, BOARD, WINDOW, LATE, WORK MS, MOST MS, its
      colours as the corner's warnings (`widgets_set_meter`); the corner only without the panels or rotated. Checked:
      tests/panels_shot METER=1 at 120 and 156): F9 / FPS METER now draws over
      the picture's corner, on the game's area; it is to go onto the side panels instead (a section of its own,
      or over a panel's top as the achievement toast is), so the game is never covered. Over the picture only when
      the panels are off or the picture is rotated. DonPachi Recomp to get the same meter and log (its TODO)
- [x] **Gadget-style side panels, our own** (owner, 23-11-2026: an idea, not now; the look of M2's ShotTriggers
      "gadgets", Dai-Fukkatsu's shown, but our own design, nothing of M2's art or layout): in BLUE (owner: it fits the
      game), brushed-metal frames, header strips, gauges, big outlined score digits, an open-licence font built in
      (SIL OFL), drawn at the screen's own resolution (not the game's 8x8 font scaled up); the game's own sprites from
      the player's ROM for ships, enemies, bees and items. A full-screen mockup first, agreed before any code.
      Gadgets, easiest first: rank gauge; GPS / the last enemy destroyed and its points; music info (the track from
      the sound commands, our own title table); hits by weapon and the chain's timer; achievements by area; which bee
      of a stage was missed; a stage map (the whole stage drawn from its data, "you are here") with its enemies and
      their points (names our own: they are not in the ROM). No painted art (portraits): an artist's, loaded from a
      folder, if ever. The mockup (25-11-2026, a design canvas: 1920 x 1080, the game in the middle at its size):
      the owner's picks: keep the ship status, the chain (hits by weapon), the bees, the score, the last kill and
      the achievements by stage; add the board's FPS and slowdown; the bees as the game's own bee sprite; the
      stages' scores against their bests (the owner's own wish: before the map); the rank smaller, a left-to-right
      bar green to red, not a dial; no music or track names; the stage map put back, after the stages; the input
      display (the stick and S, B, C, as today's), and the second loop's line (LOOP 2 / HIBACHI) under the score.
      Agreed (owner, 25-11-2026: "looks great"). Switchable with today's panels (owner): SIDE PANELS in the graphics
      options as CLASSIC, GADGETS or OFF (`side_panels` in ddonpach.ini), each kept as it is. Done (26-11-2026):
      ports/sdl2/gadgets.c (the panels), gadget_canvas.c (rounded boxes, gradients and Chakra Petch's outlines,
      tools/make_gadget_font.py, drawn anti-aliased at the screen's resolution); their frames drawn once a size, and
      each gadget drawn again and given to the graphics card only when what it shows changed (its drawing recorded as
      a hash first), at k the scale rounded (3 at 1080p). The owner's FPS logs (26-11-2026, 1080p, xbr3x, D3D12)
      before that: 16.55 ms of work a frame and 11.6 frames a second late with gadgets, 11.0 ms and none with the
      classic panels. The stage map stays below, after the stages
      - [x] MAYBE (owner, 25-11-2026), gadgets to add later: a line for the session (play time, games, credits,
            the best today): the one kept (owner, 26-11-2026: "seems good"); DONE 26-11-2026, kept ("I like it"):
            SESSION under BEES (PLAYED, GAMES, CREDITS, BEST since the program started; SESSION_LINE 0 in gadgets.c
            takes it out, the panel exactly as before). Dropped (owner, 26-11-2026): a boss's
            timer (not really used), a boss's health (the game shows it on screen), the misses and bombs this stage
            and the lives (not as important as the rest), each stage's time against its best (an auto-scrolling
            game: almost always the same). Done: the classic panels'
            score graph (owner, 25-11-2026: the one thing the gadgets don't have; DONE 26-11-2026, kept (owner: "I like it"); the
            owner's "easily removable": SCORE_GRAPH 0 in gadgets.c takes it out, the panel exactly as before): the score
            through the game against the place chased, a line where each place was passed, the 1UP dotted line;
            under SCORE, minding the room it takes from the stages and goals on narrow screens
            DONE (26-11-2026): the goals gadget showing the unearned achievements you're closest to (owner,
            25-11-2026: "I really like that idea"; achievements_goal in achievements.c, goals_choose in gadgets.c): today it is the same five each stage (NO MISS, NO BOMB, ALL 13 BEES, the next HITS goal,
            SURVIVOR); instead, lines that change with the game, each with how far there is to go: SCORE 10,000,000
            and the score still to make, FULL POWER once one weapon is MAX, BOMB HOARDER at 5 bombs, ONE CREDIT on a
            first credit near 1-6, PERFECT LOOP while the first loop has no miss, QUEEN BEE while no bee is missed,
            HIDDEN STAGE while LOOP 2 heads for 2-7, and so on; those already earned left out (or last, with the gold
            dot), the stage's own goals kept while they can still be won
- [x] **A rank gauge** (owner, 25-11-2026: a player's request; for the gadget-style panels above, the first of
      their gadgets): the game's rank as a gauge, how hard the game is making itself now (bullet speed, intervals).
      Done 25-11-2026 on today's right panel (widgets.c's draw_rank, under 1UP IN; the graph 8 shorter and the
      stages' rows 18 for it; the FPS meter over the rank, the graph and the second loop's lines): $101969, 0-63,
      worked out every frame of play by func_000442 (the same as DonPachi's at $101A33, found by its clamp at 63):
      the stage's base from a table, the stage, the loop (32), each ship's type, style and power, more on the first
      credit and without a miss, the lives (2 each), the bees since the stage began or the last miss, the time since
      the last miss (1 each 2,048 frames). Seen over the test players' games: 22-24 at 1-1's start, 2 down for each
      life lost, 63 by 1-3 at MAX power without a miss. To move to the gadgets when they come
- [ ] Side panel ideas still open: the lives; the hit counter's chain (the GP gauge's DoDonPachi equivalent);
      the boss's health; the stage's progress (its scroll position); the run's statistics (bombs used, misses by
      stage); the high score chase and the stage bests per ship and style
- [x] The options menu (Escape / View): DonPachi Recomp's, in DoDonPachi's own font (its text layer's 8x8 tiles,
      8 bits a pixel, ASCII as they are): options, game options (slowdown, C button auto-fire, fast forward speed,
      the test mode, cheats), graphics, controls (remapping, both players, the hotkeys). Its sounds: below.
- [x] **The menu's sounds, from DoDonPachi's own samples** (the YMZ280B's; owner, 18-11-2026: before the first
      release; `ports/sdl2/ui_sound.c`, as DonPachi Recomp's): MOVE the ship select's cursor ($2F1A68), CHOOSE its
      choice ($2F2AF1), BACK a short one of the game's ($2F465A), and the achievement pop-up the extra life's
      ($12960A): the owner's choice, by ear, of eleven the game plays (logged as each of the chip's voices starts:
      the coin, Start, the ship select, a power-up, a bee, an extra life; decoded to listen to, never kept in the
      repository). Decoded as the chip does (4-bit ADPCM at the game's frequency $5C, about 16,021 a second), at the
      game's own level for each, to 48 kHz, and mixed over the game's sound; while the menu has the game paused,
      over silence at the board's pace. Checked: the port's own sound output recorded (SDL's disk driver): each cursor
      move, the choice and going back where they were pressed, at the samples' own levels
- [x] **Input latency checked against the arcade, exact** (owner, 18-11-2026: "I want this to be exact"): measure,
      frame by frame, how many frames pass from a key press to the first picture that answers it, and compare with
      the board. On the board: the inputs are read by the game's code at a known point of its frame (in the vblank
      interrupt or the main loop: find where IN0 is read), and the picture the board shows is the one the 013 and the
      layers have at VBLANK. In the port: the key read at the frame's start (read_keys), the game's frame, the
      look-ahead's picture, then the window's present (and the monitor's own lag after it). A test: a scripted press
      at a known frame, the frame its effect first appears in the picture (the ship's sprite moving), both on MAME
      (cref) and the port, with INPUT TIMING FAST and ARCADE; then the port's own extra from SDL's input and the
      present (the time from the key's event to the present, logged as the FPS log does). The aim: ARCADE timing the
      board's latency exactly, FAST one frame less (the look-ahead), and nothing else added by the port.
      Done 18-11 (tests/latency_check): the game reads IN0 in its vblank interrupt (level_1_interrupt), as VBLANK
      starts; read_keys sets the inputs just before that interrupt runs, so the port samples where the board does.
      A press read at VBLANK N first shows in the picture after VBLANK N+2 on the board (the game moves and fires a
      frame after it reads, the board shows a frame's work after the next VBLANK): 2 frames. ARCADE: 2 window frames
      from the read_keys that takes it, the board's exactly; FAST: 1 (one better). Both keys (left, shot), at 3
      places in the game. The port adds the PC's own work before the picture is shown (2.7 ms a frame on the owner's
      PC, the board's blanking 2.0 ms) and what Windows and the monitor add after the present.
- [x] The display's own delay (after the present): the owner's PC uses SDL's "direct3d" renderer (Direct3D 9) in
      borderless full screen, which Windows' compositor (DWM) may hold up to a refresh before the monitor shows it.
      To look at: Direct3D 11 (flip model: "independent flip" in borderless full screen skips the compositor) or
      exclusive full screen, checked with PresentMon (its present mode and latency). The [video] renderer setting
      (GRAPHICS > RENDERER: auto, direct3d, direct3d11, direct3d12, opengl, software) is in, and auto is now
      direct3d12 on Windows: PresentMon on the owner's PC (borderless, vsync off) showed it 1.4 ms from present to
      screen against 27 ms for direct3d (README). Done
- [ ] Look-ahead for input latency, "better than arcade" (owner; an option, after the exact check above): predictive
      emulation, as rollback in fighting games
      (RetroArch calls it run-ahead). Each frame: the game kept (program_state_save), run on 1-2 frames with the
      inputs held now, that frame shown, then put back and run the one real frame; the sound from the real frames
      only. It hides the frames the game itself waits before it answers an input, without changing what it does
      (the real run is the same as without it, slowdown included). Costs 2-3 times the game's work a frame; the
      saved state must take the sound chip and the frame's timing with it.
- [x] The quicker picture (owner: input lag as low as possible): each frame shown as its VBLANK comes, a frame
      sooner. Generic, no addresses: a look-ahead of one frame (state saved, next frame run silently, its interrupt
      draws the picture, state put back). Checked: the same game at every frame over 30,000 VBLANKs, each picture the
      same as the next real frame's, type C with button C the same as MAME over 18,000 VBLANKs. The save states now
      keep the program's timing and the EEPROM's transfer (Cave68kSDK). INPUT TIMING (FAST / ARCADE) in the game
      options. It is the base for the run-ahead above (more frames, the inputs held).
- [x] Free play (on by default): Cave68kSDK's free_play.c, now for both games (each board description says where
      its credits are: DoDonPachi's word at $1013AA, 2 a game when bit 0 of $101297, DISCOUNT CONTINUE, is set).
      Start drops the coins, then presses Start (6 frames on, 6 off) until the game takes it, at most 5 s: on the
      title the game may take it 150 frames after the credit. Checked: player 1 from the attract and the title,
      player 2 joining, 2 credits a game; DonPachi's the same as before. With DISCOUNT CONTINUE a continue takes 1:
      free play drops 2, one left over.
- [x] High scores (owner): ports/sdl2/hiscore.c, DonPachi Recomp's with DoDonPachi's table ($1016EA-$10174D: five
      BCD scores, five names, then five words each: area, ship and style, max hits, continues). The game's HIGH
      ($101626) and its last digit ($101750: the score's last digit is the continues used) put back from #1. Not
      kept from a game with a save state or a cheat: the file's table and HIGH put back when it ends (between games:
      $1017A5 bit 7). Checked: a new #1 entered and saved, put back after a boot (the SCORE RANKING shows it), a
      save-state game's entry dropped and the HIGH put back, the file untouched.
- [x] The start's WARNING screen skipped (owner): its 1,809 frames run unseen at once (0.15 s), the game unchanged;
      SKIP WARNING in the game options.
      Fixed 18-11 (owner: the FPS log's burst right after starting): a game started before the reset's frame 2,400
      cleared the between-games flag again, and up to 577 frames of it ran unseen too; the skip now ends for good
      when the warning is over (until the next reset).
- [x] FPS meter (owner: "feels slower than the original"): F9 / FPS METER, GAME (the game's frames), BOARD (the
      board's: 57.55), WINDOW, LATE, WORK. The picture is now drawn only when it is shown (the look-ahead's, or with
      arcade timing the last frame's): half the drawing a frame, nothing drawn in fast forward's unseen frames or the
      warning's skip (which had drawn each of its 1,809 frames: seconds, not 0.15 s). In the cloud (software
      renderer): 57.5 / 57.5 / 57.5, LATE 0, WORK 6 ms (was 11).
- [x] Frames dropped in heavy action on the owner's PC (owner: about 42 fps in explosions): the picture's drawing
      was the cost (4.1 ms a frame on average, 13.5 at most; twice a frame before the look-ahead drew only its own).
      Cave68kSDK's video.c: the layers in one pass, the sprites clipped once: 1.1 ms (identical pictures, every frame
      of 14,000, both games). The meter's log (ddonpach_fps.log) times each part of a frame.
- [x] Crash in stage 3 (owner's report; the attract mode too, at its frame 8,436): "the code keeps a stack the C does
      not have, at 02C5C2". 02C5B8 keeps a long for each of its objects on the stack (pushed in one loop, popped into
      the objects last first in the next: all read before any written); the translation followed the stack 2 places
      deep. tools/call_tables.py MORE_DEPTHS gives it 16 (its callers: 10 and 9 objects).
- [x] The crash log (owner): a message box; ddonpach.log kept from the run before (ddonpach_previous.log); the inputs
      since the reset written at a stop or crash (ddonpach_crash_DATE_TIME.inp, crash_log.h), played again by
      tests/replay_crash (the same EEPROM, slowdown, high score table put back). Not replayable after a save state, a
      cheat or a change of the slowdown setting (the log says so).
- [ ] The slowdown against the real MAME (owner's report): our checks compare MAME's 68000 core on the SDK's board
      model; a recording of MAME's own ddonpach (its frames of slowdown over a known input run) would check the
      board model's timing itself.
- [x] **The main menu** (18-11-2026; menu.c's PAGE_FRONT, as DonPachi Recomp's): START GAME, SETTINGS, QUIT TO
      DESKTOP, the title "DODONPACHI" between two of the game's bees, the version (International or Japanese),
      the high score kept and the program's version; as the program starts ([game] main_menu, MAIN MENU AT START in
      the game options) and from the options' MAIN MENU (the board reset). The game waits at its start while it is
      up. Its entries to come as they are made: TRAINING, REPLAYS, ACHIEVEMENTS, STATISTICS, VERSION.
      Found with it: a reset (F3, the menu's RESET, MAIN MENU) showed the WARNING screen again although SKIP
      WARNING was on (the reset comes with the next frame, and the work RAM still held the last run's flag): fixed
      in main.c's warning_showing.
- [x] **Training** (18-11-2026; `ports/sdl2/training.c`, the main menu's TRAINING, `[training]`): a stage's start or
      its boss, 1-1 to 2-6, the ship, style, power (both weapons, 1-4 or MAX) and bombs (3 or 6), RETRY ON MISS;
      in a training game's options RETRY TRAINING and TRAINING MENU. The way there: from the reset, a coin, Start,
      the ship and style chosen; 1-1 played kept from harm ($102CCA), not firing, until it is cleared ($1017A4 = 3),
      when the stage and loop are set ($101978, $10197A) to the one before the place's (2-1: 1-6, through the loop's
      end); a boss: on to where its stage's scroll ends ($101996 = $FFFF). There: score 0 and the HUD's digits
      cleared ($10162A: 8 sprites), 3 lives ($101965), the bombs ($102CB0), the power. All 24 places reached
      (`tests/training_check`: 0.3-4.6 s each on the build machine, the bosses of 1-3 and 2-3 the longest).
      Still to do, as DonPachi Recomp's: a point part way through a stage, the mid-bosses, the difficulty, ON PACE
      power, the true last boss (2-6's second), a quicker way (1-1's boss is waited out)
- [x] **Training: ON PACE power and bombs** (owner, 18-11-2026: "so we're not hugely overpowered or underpowered when
      fighting bosses"), as DonPachi Recomp's POWER: ON PACE. Done 20-11-2026 (`training.c`'s on_pace,
      `[training] power = on_pace`, the page showing "ON PACE (2)"): the items logged as they come out (their records
      at $10A9F6, $20 each, 10 of them: $8010 a P, $8012 a bomb) through both loops, the test player with P1
      INVINCIBLE shooting all it can, each P taken seen in the power as it rises (a P raises both weapons a level):
      one P in 1-1, two in 1-2, the last that counts at 1-3's start; so level 1 at 1-1, 2 at its boss and 1-2's
      start, 4 at 1-2's boss and 1-3's start, MAX from 1-3's boss on and through loop 2 (the power carries over).
      Checked: training at each of the 24 places with ON PACE, the power set as the table says. Bombs need none:
      their most is 3 until a life is lost (each loss raises it by one, to 6), and the stock is full at each place
- [x] **Training fixes** (owner, 20-11-2026): ON PACE the default power; the boss places of 1-3 to 1-6 and 2-3 to
      2-6 began well into the fight (the scroll's end, up to 24 s after the boss came: in the owner's words, the
      boss "a bit too early"): every boss now from its WARNING (the owner's picture of 1-1's as the reference), as
      the boss's music (#56, $502B8E in nibbles) starts on the YMZ280B's voice 0; and 2-7, the second loop's hidden
      Area 7 (stage 6 of loop 1: 2-6's end set as the place's way there), at Hachi (its speech over, 38.6 s in) or at
      the true last boss Hibachi (Hachi shot down on the way: the ship at MAX firing from below its middle, about 17,000
      frames, unseen; then from Hibachi's WARNING, the boss's music again). Checked: each of the 14 boss places reached
      (1 to 4.7 s of loading here), pictures of each at its first frame and a second after. Then (owner: 1-5, 1-6,
      2-5, 2-6 a miss as they load): the enemies the run had left alive (it never fires) waited at the WARNING; the
      way to stage 5 and 6's bosses now fires at MAX (the score held at 0), its items taken away at the place, and
      the HIGH and its last digit put back as they were at the ship select, their sprites drawn again (the way to 2-6
      passes 2-5's clear: 6,000,000). The other places' frames unchanged. Checked: standing still at each place, no
      miss in 8 s (1-1 and 2-1: the boss's own fire at 8.2 s), the HIGH 5908065 at 1-5, 2-6 and Hibachi. Still a miss
      at 1-5 and 2-5 on the owner's PC (another setup: found here with EASY and ship C, a hit at 1.9 s): every place
      now starts with the game's own guard, $B4 (3 s, counted down a frame at a time, as after a life); checked at
      every difficulty, ship and style for 1-5 and 2-5, and every place: no miss in 10 s.
      Loading (owner: slow next to DonPachi): the way there run with cave_sound_quiet and the slowdown off (it only
      waits; main.c's menu_training), 1-1 flown firing at MAX when it is only the way (its boss down in seconds, not
      waited out: about 8,600 frames fewer), and the last 8 places reached kept in memory for the session (the same
      choices and EEPROM: put back at once). Measured here, all 26 places: 74.3 s before, 43.1 s after (a start
      0.2-1.5 s, a boss 0.5-2.8 s, Hibachi 3.1 s). Firing on the way to every boss was tried: slower (more on screen)
- [x] **Training: a slower speed to choose** (owner, 18-11-2026: "would let players ramp up to full speed for
      training"). Done 20-11-2026: SPEED on the training page (`[training] speed`, 50-100 in steps of 10), the
      board's frames paced further apart in main.c (game_speed: a training game, the menu closed), so the game is
      the same frame for frame. The sound slowed with it, as a tape (lower): the board's output stretched to
      100/speed as many samples (linear, from chunk to chunk); keeping its pitch (time-stretching) left for later if
      wanted. "SPEED 70%" at the picture's foot while it isn't 100%; the FPS meter shows the board's rate as played
- [x] **Difficulty in the game options** (owner, 18-11-2026: as DonPachi Recomp's, "an easier way of selecting
      difficulty without having to get into the test menu"): DIFFICULTY first in GAME OPTIONS (EASY / NORMAL / HARD /
      VERY HARD), the test mode's GAME DIFFICULTY: EEPROM word 4, bits 8-9 (0 NORMAL, 1 EASY, 2 HARD, 3 VERY HARD,
      as DonPachi's; found by setting each bit before the boot and reading what the game took: $101294 bits 0-1).
      What it does: at a game's start the game picks a table by it (rom_005092: 005092-0050C1), each stage's base
      rank into $101968: EASY 0 in every stage; NORMAL $10, $14 ... $2C; HARD $20, $26 ... $4A; VERY HARD $3F from
      the start. Read at the reset: the menu's note says F3 or a restart. The EEPROM saved as it changes (as the
      auto-fire's). Checked: the port (the page, the EEPROM file's word 4 after the change, kept after a restart).
      The high score table and the stages' bests keep all difficulties together, as the arcade's table does; to
      keep them apart (DonPachi Recomp's statistics keep a best score for each difficulty), later if wanted
- [ ] **MAYBE: a novice mode** (owner, 18-11-2026: maybe, not now): an easier game with fewer bullets. The owner's
      design: a true novice mode plays at the regular speed with fewer bullets, and nothing else changed (to start
      with, to see how it goes):
      - fewer bullets: of the bullets fired each frame (the records at $106CB6, +0 bit 15 in play; the side panel
        counts them), some taken away by a fixed rule (every other one): the patterns thinner, the same shape. To
        check: bullets that make others or drive an effect; the whole game run with it (tests/cheats_check's way)
      - its own version, chosen as the World and Japanese versions are (the main menu's VERSION: WORLD / JAPAN /
        NOVICE, as DonPachi Recomp's VERSION: USA / JAPAN): its own high score table (`ddonpach_novice.hiscore`),
        stage bests and EEPROM file, never mixed with the arcade game's; a "NOVICE" banner over the game's own
        SCORE RANKING screen (drawn over the picture by the port, the picture itself the arcade's), and on the
        side panel while it is played
      - both loops if the same rule holds through loop 2 (the whole-game check says); loop 1 alone otherwise
      - replays: the version in the replay's header, the same rule applied in playback (a fixed rule, no chance:
        in step); achievements and statistics: to decide (kept apart, or not counted)
      - fewer bullets also means less slowdown (the board less busy): one more reason it is its own version
      Kept for later, if the fewer bullets aren't enough: slower bullets (each one's speed halved as it is fired),
      enemies firing less or with less health; enemies taken away is the riskiest (the stages are scripted around
      them). Separately, the arcade's own difficulty in the game options and the training's slower speed (the
      entries above) are assists of their own, not the novice mode
- [x] **Replays** (18-11-2026; `ports/sdl2/replay.c`, on the crash log's recording: crash_log_view): each game, from
      its ship select ($1017A6 = $B) to its end (the mode out of 7/8), asked about at its game over (SAVE THIS GAME'S
      REPLAY?), saved to replays/ as "DDREPLAY": the run from the board's reset (the EEPROM, slowdown, the high score
      table put back, each frame's inputs), the game's first frame, and the board's hash every 600 frames. The main
      menu's REPLAYS: the list (date, stage, score), WATCH, DELETE. Playback: the board reset with the replay's own
      EEPROM, slowdown and table (the player's back after), the frames before the game run unseen; "THE REPLAY IS OUT
      OF STEP" if a check differs; STOP REPLAY, a reset or the main menu end it. Checked: `tests/replay_check` (each
      game of a run recorded from the power on, played back from a reset: in step all the way, the same end) and the
      port (a game over, YES, the file played back in step). Still to do, as DonPachi Recomp's: names for replays,
      training attempts as replays, a replay of a game quit part way, pause and frame step in playback
- [x] **Achievements and statistics** (18-11-2026; `ports/sdl2/achievements.c`, `stats.c`, on `game_watch.c`:
      the game's events each frame from its memory, `game_memory.h`): 24 achievements (the stages and loops, one
      credit, no miss, no bomb, the bees, hit combos 100/500/1000 ($101842, player 1's MAX HIT), scores 10M/50M/100M,
      full power, 6 bombs, an extra life, two players, every ship, both styles, 5 minutes without dying), a toast on
      the right panel; the statistics' totals, records, each stage's and each ship's. Checked headless over a whole
      two-loop game (tests via the test players) and the port's pages. Player 1 only for the lives, the combo and
      the score (player 2's places to find).
- [x] Achievements, statistics: more (DonPachi Recomp's area targets have DoDonPachi equivalents to find: the
      hidden 1-ups, the true last boss). Done 20-11-2026, four more (28): HIDDEN EXTEND (the stage 3 ship's 1UP),
      HIDDEN STAGE (2-7 begun), HIBACHI (its WARNING), TRUE ENDING (Hibachi shot down: the ending). Found: the extends
      are func_044BBE's, by the score ($101950 / $101954 the next one's score, BCD: 6,000,000 then 20,000,000 as
      shown, then $FFFF), and the 1UP item's (func_04D178, func_04E5C0: +1 life, sound $48, its next score left as
      it is), so a life gained with the next extend's score unchanged is the 1UP's. 2-7 is the stage 6 of loop 1
      after 2-6 is cleared (the same values are the pause between the loops after 1-6); Hibachi's WARNING the boss
      music ($502B8E on voice 0, Hachi has its own); after it the loop is 2, the ending. Checked: `tests/
      achievements_check` (the test player, invincible, both loops: 2-7, Hibachi and the ending earned in order, the
      two score extends EXTRA LIFE only; the run again with a life given in 1-3 as the 1UP item gives it: HIDDEN
      EXTEND). Not seen: the real 1UP item taken (none of the test players gets it: all 6 side boxes of the stage 3
      ship opened with the laser, then its tower shot down, no bomb), and the Japanese version's runs
      each reads DonPachi's memory; DoDonPachi's addresses to find.
- [x] **The hitbox and aura overlays** (18-11-2026; `ports/sdl2/hitbox.c`, GAME OPTIONS > HITBOX and AURA): the
      ship's box from its record (+06/+08 the position, +10..+16 the reach: the bullets' test, func_0057EE), and
      the aura's own record ($103BAE player 1, $103ECE player 2: in play while the laser is fired, at the ship;
      type A shot's reaches 56 pixels ahead, 16 behind and to the sides). Drawn two frames back (three with arcade
      timing): measured, the ship's sprite against its record. Checked on pictures (headless and the port).
- [x] **The aura overlay, not a priority** (owner, 18-11-2026: "would be cool to see"): DoDonPachi's ship has an aura, a small space around it where enemies take extra damage from its shots. An overlay as DonPachi Recomp's HITBOX shows the ship's hitbox, drawing the aura's range around the ship (an option, off by default; never changing the game). To find: where the game tests an enemy against the aura (its range, from the ship's position in its record at $102C8C, and whether it differs for shot and laser), in the code that adds an enemy's damage
- [x] **An invincibility cheat** (owner, 18-11-2026: to see every stage before the release, "a very difficult game"):
      `ports/sdl2/own_cheats.c`, P1 INVINCIBLE and P2 INVINCIBLE on the CHEATS page (cave/cheats.h's own cheats, there
      without MAME's cheat file; `--cheat "P1 INVINCIBLE"` on the command line). The ship's record's +$3E (byte), the
      time without harm after a life ($102CCA for player 1, $102D0A for player 2: not 0, the ship isn't hit, counted
      down; $FF the game's own, left alone), held at $80 while the player is in a game, as the checks' INVINCIBLE=1.
      Checked: `tests/cheats_check` (the test player with the cheat on as the menu sets it, from the power on: both
      loops, 2-6's true last boss and the ending, no life lost, in 39 s; without it, 20 lives lost in 1-1's first
      30,000 VBLANKs), and the port (the ship drawn as without it: the glow every other frame is the laser's aura, as
      the arcade's)
- [x] **Bullet hitboxes** (owner, 18-11-2026; DonPachi Recomp's TODO has the same): beside HITBOX and AURA, the
      enemies' bullets as the game tests them. Done 20-11-2026 (GAME OPTIONS > BULLETS, `[game] bullets`, off;
      `hitbox.c`): a bullet is a point, not a box: func_0057EE takes each record's +06/+08 (as the ship's position)
      and tests it inside the ship's box. The records: $106CB6, $40 bytes, 225 tested in the first loop, 245 in the
      second (five a pass, 45 or 49 passes); a record is passed over when its top byte has any of $51 (bits 14, 12, 8
      of +00: one that has hit, or can't); the overlay draws those in play (bit 15) without them. Checked: the points
      against the bullet sprites in the bank shown, 40,000 frames of the test player: the record a frame before the
      bank sits on its sprite's middle (0.14 pixels on average; 2 to 6 pixels at the other delays), the same delay as
      the ship's box, so it is drawn with the hitbox's. The game options' rows 11 pixels apart to fit it
- [x] **Separate volumes for music, sound effects and voices** (owner, 18-11-2026, players asked for it; DonPachi
      Recomp's has the same): SETTINGS > SOUND, VOLUME and MUSIC, EFFECTS and VOICES under it, in steps of 5, an
      example of each played while its volume is changed (owner, 19-11), `[sound] music / effects / voices`. Done
      19-11-2026: Cave68kSDK's groups in the YMZ280B's mix (each voice's level by where its sound starts,
      cave_sound_set_level); DoDonPachi's table from the program's own (66 sounds, pointers at $06D056: the music the
      last 11, #55-#65, all on voice 0), the voices #44-#54 chosen by the owner by ear, the rest effects. Checked
      through both loops: the board the same at any levels, at 100% the sound the same sample for sample, the groups
      adding up to the whole
- [x] **Update from inside the program** (owner, 18-11-2026: "ask, then install"; the repository made public for
      it; `ports/sdl2/updater.c`, the same file in DonPachi Recomp): as the program starts ([game] check_updates,
      CHECK FOR UPDATES in the game options, on by default) GitHub's releases/latest is looked up on a thread
      (WinHTTP on Windows, the curl command on Linux); a newer tag with an asset ending "-win64.zip" (Linux
      "-linux-x64.tar.gz") puts UPDATE TO V... at the top of the main menu; its page asks (YES, UPDATE / NOT NOW),
      downloads with a percentage, checks the asset's SHA-256 (GitHub's "digest"), unpacks it (the runtime's
      inflate; .zip and .tar.gz; its top folder left off; no ".." or drive in a name) into update_new/, renames each
      file it replaces to .old (Windows lets a running .exe be renamed) and moves the new one in (all put back if one
      fails), then the program saves and closes and starts the new one with the same arguments; the next start
      deletes the .old files (update_old.txt). The player's files are never in the package. Checked:
      `tests/updater_check` against DonPachi Recomp's real 0.9.0 release (its JSON, both packages, the install and
      restart, the clean-up), and the port itself pointed at that release (offscreen: the entry, the question, the
      download, the install, the restart)
- [x] A release package (tools/make_release.ps1 and .sh, as DonPachi Recomp's): the asset's name must end "-win64.zip"
      (and "-linux-x64.tar.gz" for Linux) and the release's tag be the version ("v0.2.0"), for the updater to find it.
      Done: v0.1.0 released with it (19-11-2026).
