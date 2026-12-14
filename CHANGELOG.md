# Changelog

What has changed in each release of DoDonPachi Recomp, newest first. Changes made since the last release go under
**Unreleased**; when a release is made, that section becomes its version (and is pasted into the GitHub release's
notes). The release zip carries this file as `CHANGES.txt`.

## Unreleased

### Added
- **AUTOBOMB** (GAME OPTIONS, off by default; BINJ2's request, #14): a bomb set off for you when your ship is about
  to be shot down, if one is left and it really saves the ship, as DonPachi Recomp has it. The game is looked at a few
  frames ahead (it plays the same each time), so the bomb goes off only when it's needed. It's a normal bomb, not the
  laser's (the shot is let go for a frame first, if there is time). A game played with it on counts for no high
  score, achievement or statistic, as with a cheat.

## v0.10.2 (2026-12-10)

### Fixed
- **HQ MUSIC: a blip of the arcade's music at a song's change** (LumenCrest, DonPachi Recomp #8): the first moment of
  each song was the arcade's. With HQ MUSIC on, the arcade's music is now never heard, except for a song the disc
  hasn't (the Saturn's stage clear) and the ending's last part, as before.
- **The test mode's settings lost** (as DonPachi Recomp #9): choosing a version whose ROM set isn't there (NO
  JAPANESE ROM SET) put the arcade's factory EEPROM on the board and then saved it over yours, the difficulty and the
  other test mode settings back to the factory's. Now your own EEPROM and high scores are put back.
- **SECOND LOOP was earned without the second loop** (LumenCrest, #13): a game that ends after the first loop (no
  second loop earned) keeps the loop at 1 and the stage at 5 for a few seconds on its way out, and that read as 2-6
  in play. Now only 2-1 starts the second loop, as the game itself has it (checked: tests/loop2_watch).
- **The log names where a crash happened**: the file (the program, SDL2.dll, or a graphics driver's or Windows'
  DLL) and the place in it; before, every crash was called "the program's", even one in a driver. And the start's
  steps are logged before they're taken (the exclusive full screen, the renderer being made), so a start that
  crashes on an old card's driver shows which step it was (Cave68kSDK #1).

### Added
- **The achievements' descriptions in the HELP gadget**: with an achievement chosen on the ACHIEVEMENTS page, the
  side panel's HELP shows what it asks for and when it was earned (LumenCrest's idea, DoDonPachi Recomp #13), and a
  description too long for the page's line scrolls along it. The page's list sits a little lower, clear of
  the EARNED line.

## v0.10.1 (2026-12-09)

### Fixed
- **A crash at the start on old graphics cards** (Cave68kSDK #1): if the game ends before its first pictures with
  a renderer other than SOFTWARE (as on the older cards CRT Emudriver supports), the next start uses SOFTWARE by
  itself: it says RENDERER: SOFTWARE, ddonpach.log says why, and ddonpach.ini keeps it (SETTINGS > GRAPHICS >
  RENDERER sets it back).
- **Replays with player 2**: a game played by player 2 alone was never offered as a replay, and when player 2 joined
  a game, its replay ended there. Now both are recorded to the real game over (the replay's score the better of the
  two players').

## v0.10.0 (2026-12-07)

### Changed
- **Replays begin at their own game** (the owner's idea): a Start outside a game (the attract mode, the title, the
  ranking after a game over) now resets the board and takes it straight to the ship select, unseen, in a quarter of
  a second, so every game begins from a freshly switched-on board and its replay holds only that short way in.
  Before, a replay held everything since the game was switched on, so one late in a session took a long while to
  load. Now any replay loads in about a quarter of a second, however long you've been playing. A press of Start
  during the warning screen goes straight to the ship select too. Older replays still play, the long way. The high
  score table carries over as before (with SAVE HIGH SCORES on); the credits you put in are spent on the game.

### Fixed
- **The chain's hits on the panels** (issue #10, LumenCrest): the game keeps its hits in BCD (25 hits as $25), and
  the panels read them as a plain number: 10 hits showed as 16, 99 as 153, and the game's best (MAX HIT) the same.
  Now they match the game. The same misreading reached the statistics' BEST HIT COMBO (put right in your
  ddonpach.stats as it is next read), the second loop's HITS line (it showed 624 where the game needs 270), and the
  100, 500 and 1000 hit achievements (they could be earned at 64, 256 and 512 hits; ones already earned are kept).
- **The chain on a boss** (issue #10): on a boss the game counts the laser's hits on it in a counter of its own,
  shown by the boss ("21 HIT"), while the chain from before the boss stays in its memory, ended. The CHAIN gadget
  now shows the counter the game shows: the chain while it is going, the laser's count (with LASER) when it isn't,
  and 0 once both are over. Checked against the owner's replays through their bosses. Its SHOT, LASER and BOMB
  cells follow that number too: this chain's split while it goes (a hit after the last chain ended starts a new
  split), all of the laser's count under LASER on a boss, and 0 once it is over.
- **A replay looked frozen as it started** (issue #11, LumenCrest): a replay holds every input since the game was
  switched on, so before its own game begins, the session's earlier games are played through again unseen. That
  happened all at once, the window not answering meanwhile: after an hour of play, half a minute or more (longer on a
  Steam Deck), which looked like a lock-up. Now it runs a slice at a time with LOADING THE REPLAY and how far it has
  got, the window alive (Esc opens the menu, STOP REPLAY stops it), over a black screen: those frames aren't drawn,
  which also makes them quicker to run. About 7,900 frames a second here: a replay of a
  session's 6th game loads in about 5 seconds.
- **HQ MUSIC: a moment of the arcade's song first** (as DonPachi Recomp's issue #8; LumenCrest heard it here too):
  each song played the arcade's music for a moment, up to a few seconds from a .zip on a slower computer, while its
  track was read. The song likely to come next is now read ahead (stage 1 during the ship select, the boss during a
  stage, the next stage during the boss), so the disc's song starts at once; and when one still has to be read (the
  sound test's, a song after a continue), the arcade's music stays quiet for that moment instead. With the Saturn
  disc, at the arcade's speed: the ship select, stage 1 and its boss from the disc on their first frame.

## v0.9.1 (2026-12-04)

### Added
- **Hands-off testing** (for the project, not the game): `tests/soak.sh` builds the test tools with AddressSanitizer
  and UBSan and runs the options menu (each entry changing its own setting only), whole games with the HQ music on
  each disc and a game lost, the replays, the slowdown against its last run and the kept runs' inputs, a PASS or
  FAIL line for each. `QUICK=1` for a few minutes. It would have found the HQ music's crash at stage 2's loop and
  the MUSIC and EFFECTS volume changing HQ MUSIC (both put back to try it: both found).

### Fixed
- **Hitches**: now and then a frame took a tenth of a second or more (seen in the FPS log's LOOK column). The
  look-ahead picture saved and freed the game's state every frame; the SDK now keeps that memory for the next one
  (Cave68kSDK, 04-12-2026: found and checked on ESP Ra.De. Recomp).

## v0.9.0 (2026-12-03)

### Added
- **HQ MUSIC: the Saturn's or PlayStation's soundtrack** (as DonPachi Recomp's, its issue #8): SETTINGS > SOUND >
  HQ MUSIC plays the home versions' CD music in place of the arcade's, in stereo, from your own disc in the `music`
  folder beside the game: its `.chd`, its `.cue` with the `.bin` files, a `.zip` of its tracks as WAV files, or its
  tracks as WAV or FLAC files named by their number. Each arcade song was matched to its CD track: the stages, the
  bosses (Hibachi's too), between the loops, 2-7, the ending (the Saturn's credits track after it, then the
  arcade's ending song again if the credits go on longer), the ship select, and the continue and name entry; the
  discs' long tracks loop the song sample for sample, so their loops join exactly. The Saturn plays its stage clear
  from the game's data, not a CD track, so with its disc the arcade's is heard there. The game itself is the same
  (its timing and slowdown too). Off by default; `hq_music` and `hq_music_path` in `ddonpach.ini`, at the MUSIC
  volume.
- **EXTRACT MUSIC**: SETTINGS > SOUND > EXTRACT MUSIC copies your disc's music into the `music` folder as FLAC
  files: drop its `.cue`, `.chd` or `.zip` on the game window. Lossless, about 60% of the disc's audio, while the
  game goes on; HQ MUSIC then plays them, the disc not needed.
- **A `music` folder in the downloads**, beside the game, with a README on what to put in it.
- **The sound is stereo** (the board's own still the same in both sides): for the HQ music's.
- **More save states, with names, and in training** (GitHub issue #7): 100 slots instead of 5. OPTIONS > STATE SLOT
  (A) lists them, each with a name made from the game (its stage, ship and style; TR for a training game's), and
  for each SAVE HERE, LOAD, RENAME (typed with the keys, or letter by letter with the gamepad) and DELETE; F5 / F8
  and F6 / F7 as before. A training game has SAVE STATE, LOAD STATE and STATE SLOT in its options too: a state
  saved there goes on as a training game when loaded, RETRY to its own place. Kept until the game closes, as
  before (a save state holds the running program, which isn't good in another run).

### Fixed
- **The bees on the side panels when training is retried** (GitHub issue #8): RETRY TRAINING, and RETRY ON MISS,
  put the stage back as it was, its bees too, but the panels went on counting the bees taken before the retry. They
  begin again from the place now, as the first time (the session's games and credits not counting a retry).
- **The bees on the side panels when a save state is loaded** (GitHub issue #9): the panels kept the bees taken
  just before the load. Each save state now keeps the panels' own account of the game with it (the bees taken in
  each stage, the stage's measures, the chain, the score graph), and loading it puts that back too.
- **A drawing tablet no longer moves the menus by itself** (GitHub issue #6: a Wacom Bamboo Pad on Linux, seen as
  a joystick): devices named as a tablet, pen or touchpad (Wacom, Huion, XP-Pen and the like) are left alone,
  and on any joystick without a known layout an axis resting at one end isn't read as held.
- **The bombs on the side panels as a continue runs out**: for its last few frames they read nonsense (127/136, the
  game clearing them); they show - there now.

## v0.8.0 (2026-11-28)

### Added
- **The last direction pressed wins**: left and right held together (or up and down), the one pressed last moves
  you, and the other again once it is let go, as a keyboard player expects (it used to stop the ship, as the
  arcade's wiring does). On by default; CONTROLS > OPPOSITE DIRS (LAST WINS or BOTH), or `last_direction_wins` in
  `ddonpach.ini`. (GitHub issue #3)
- **CRT CURVE**: SETTINGS > GRAPHICS > CRT CURVE sets the CRT look's curve on its own: FLAT keeps the CRT's lines,
  phosphor stripes and glow on a flat screen; or 10% to 100%; AS CRT (the default) is the curve of the CRT level
  chosen, as before. From DonPachi Recomp's issue #6.
- **BACKGROUND DIM**: SETTINGS > GRAPHICS > BACKGROUND DIM darkens the stages' backgrounds, OFF or 10% to 70%, so
  the bullets stand out more; the ships, bullets, items and the score stay as they are. A few big enemies are drawn
  as part of the background, and dim with it. Also `background_dim` in `ddonpach.ini`. The picture only: the game,
  replays and the slowdown are the same. (GitHub issue #4)
- **A build for Macs with Apple Silicon** (moopa, pull request #5): `tools/make_macos_app.sh` builds DoDonPachi.app
  on a Mac (Xcode, Homebrew's cmake and sdl2-compat), with its own icon; its files are kept in
  `~/Library/Application Support/DoDonPachi`. Not in this release's downloads: built on a Mac from the source, and
  without the in-game updater there.

### Changed
- **CRT as a percentage**: SETTINGS > GRAPHICS > CRT is OFF or 10% to 100% in steps of 10 (it was OFF, LIGHT
  or FULL), and `crt` in `ddonpach.ini` takes any number from 0 to 100 for a look between the steps. An ini
  that still says `light` or `full` reads as 60% or 100%, the same look as before.
- **The menus' entries fit their pages**: a page with more entries than fit puts them a little closer together, so
  none runs into the hints at the foot, and a label too long for its value is cut short rather than running into
  it.
- **Cave68kSDK brought up to date** (its newest runtime, shared with DonPachi Recomp and ESP Ra.De. Recomp): the
  same game, frame for frame and slowdown for slowdown (300,000 VBLANKs through both loops checked against the last
  one).
- **SESSION counts player 2 joining as a credit**, as starting a game and each continue already were.
- **Screenshots in the README**: the gadget panels and the classic ones.
- **The port's shared parts now come from Cave68kSDK** (its port kit, `runtime/port`): the scalers, the CRT look,
  the gadget panels' drawing and font, where your files are kept, background saving and the updater, the same code
  as before (built to the same machine code), now shared with DonPachi Recomp.

### Fixed
- **The power with the laser style**: the side panels and the SHIP gadget showed the shot's power as the laser's and
  the laser's as the shot's when the laser style was chosen (the shot style was right). The game keeps the shot's
  power and the laser's in the same two places whichever the style; read that way now. The statistics' power-ups
  are counted from both too (with the shot at MAX, a laser's power-up was missed).

## v0.7.0 (2026-11-26)

### Added
- **SCORE GRAPH on the gadget panels** (the one thing the classic panels had that the gadgets didn't): under SCORE,
  your score through the game against the high score place you're chasing (dashed at the top), a line in each
  place's colour where you passed it, marks where each stage began, and the next extra life's score (dotted).
- **SESSION on the gadget panels**, under BEES: since you started the program, the time you've played, the games
  and credits (each continue is one), and your best score.

### Changed
- **The LOOP 2 line shows every way in** (the owner's idea): besides the misses left, it now takes turns showing
  how far you are on the other three ways the game gives the second loop: your best chain against what your ship
  needs (HITS 412/624), the score against 50 million (SCORE 31M/50M) and the stages with all 13 bees (BEE STAGE
  2/4), a few seconds each. Once you've made one of them it stays on it (YES: HITS, YES: SCORE or YES: BEES).
- **The gadget panels' GOALS show the achievements you're closest to** (the owner's idea): instead of the same five
  every stage, the five you haven't earned yet that this game is nearest to, each with how far there is to go
  ("SCORE 10M 2,340,000 TO GO", "100 HITS BEST 49", "CLEAR 1-6 AT 1-2", "SURVIVOR 2:50"), its box filling up as it
  nears. Met (or held so far, as a stage's NO MISS), it's ticked; out of this game's reach (a continue for ONE
  CREDIT, say), crossed. The list is chosen again as each stage begins and every 10 seconds, so lines don't jump
  about. Once few are left, the stage's own (NO MISS, NO BOMB, ALL 13 BEES, the next hits goal, SURVIVOR) fill the
  rest, with a gold dot on those earned before.

## v0.6.0 (2026-11-26)

### Added
- **Gadget side panels**: SIDE PANELS in the graphics options is now CLASSIC, GADGETS or OFF. GADGETS shows the
  panels as blue gadgets with brushed-steel frames, drawn smooth at your screen's resolution in an open font
  (Chakra Petch): the ship, the rank as a green-to-red bar, the chain (its hits in big digits, its time left, the
  hits by shot, laser and bomb), the board's frames a second and slowdown, the stage's bees as the game's own bee
  sprite, the score and the place you're chasing, each stage against its best, the last points scored, the
  controls, and the stage's achievements. CLASSIC is the panels as before, and stays the default; an old
  `side_panels = on` reads as classic.
- **Choose the monitor** (a player's request, DonPachi Recomp's issue #5): SETTINGS > GRAPHICS > MONITOR puts the
  game on any of your monitors, windowed or full screen, without making it Windows' main display. Each monitor is
  shown with its size, so one turned on its side for TATE is easy to spot (taller than wide, as "2: 1080X1920").
  The game moves there as soon as you choose it, and opens there from then on. Also `monitor` in `ddonpach.ini`, or
  `--monitor N` for one run. If that monitor isn't connected, the game opens on the main one.

## v0.5.0 (2026-11-25)

### Added
- **A rank gauge** on the right side panel (a player's request): how hard the game is making itself right now, 0
  to 63, as the game itself works it out every frame. It climbs with the stage and loop, your power, your lives,
  the bees and the time since your last miss (one more about every 36 seconds), and a life lost brings it down.
- **`--playtest`**: the game plays itself all the way through, as fast as your PC can run it, to check a build:
  both loops, 2-7, Hibachi and the ending, with every ship and style (or one: `--playtest B-laser`). Player 1 is kept
  from harm and nothing is saved; a message at the end says whether it passed, and `ddonpach_playtest.txt` has each
  stage's time.

### Changed
- **The arcade's slowdown, timed closer still:** on the real board the VBLANK interrupt (the "next frame" signal the
  game waits for) comes 90 microseconds before the end of the frame, not right at its end. A check of the port
  against MAME, running the same inputs side by side, found it; the port now does the same, so a frame that only
  just fits, or only just misses, falls the same way it does on the board. Most frames are unchanged. Checked against
  MAME's 68000 at the board's timing over 100,000 frames: the same frames slow down at the same moments.
- **Replays and crash files** now note this. Replays saved by older versions still play, with the old timing, so
  they stay in step; replays saved from now on need this version or newer to play.
- **The picture is drawn at the same moment the board's screen takes it**, 90 microseconds after that interrupt
  rather than right as the game finishes handling it. Now and then the game changes something in those 90
  microseconds (a step of a fade, for one), and the picture shows that now, as on the board. Compared with MAME's own
  DoDonPachi picture by picture: the same to the pixel everywhere the two games are still the same game. The game
  itself, its timing and the input latency are unchanged.

## v0.4.2 (2026-11-23)

### Fixed
- **Short "fast forward" jumps after a hitch** (a player's report on GitHub): when the PC finished a frame late
  (another program busy for a moment), the game ran the frames it owed at once, one after another, until it was back
  on time: two or three frames in one refresh of the screen, a jump forward. Now it makes the time up gently, a
  tenth of a frame at a time (at most 11% fast, for a moment), so a hitch is no longer followed by a jump. The
  arcade's own slowdown is not affected.

## v0.4.1 (2026-11-23)

### Fixed
- **A gamepad plugged in before the very first run** wasn't seen until it was unplugged and plugged in again: the
  first run's window that asks for the ROM set took the "device plugged in" messages before the game could see
  them. Now the game looks at every device plugged in once that window closes (and after choosing the other
  version, which can show it again).

## v0.4.0 (2026-11-23)

### New
- **Any gamepad or arcade stick** (a DonPachi Recomp player's report: a controller the game didn't see). Before,
  only devices SDL knows by their layout were opened. Now `gamecontrollerdb.txt` (the SDL community's list of
  layouts, over 2,000) comes beside the program and gives many more their Xbox layout; and any other device with a
  stick or d-pad and buttons is read as it is: its d-pad and stick move, buttons 1, 2 and 3 are shot, bomb and
  auto-fire, its last button start and the one before coin, its first button chooses in the menus and its second
  goes back. Its buttons, d-pad and stick can be set on the CONTROLS page as any other (shown as BTN 3, HAT UP,
  AXIS 2+; kept in `ddonpach.ini` as `joy_button_3`, `joy_hat_1_up`, `joy_axis_2+`), beside a gamepad's own.
  `ddonpach.log` names each device the game finds and how it reads it.
- **Help in the menus**, as DonPachi Recomp has: while a menu page is up (with the side panels on), the right panel
  explains the chosen entry: its name, then what it does. Every entry has one, from the training's places and ON
  PACE to the sound's groups, BY LAYER and VERSION.
- **LOOP 2 on the right panel**: whether this game still gets the second loop, from the game's own rule read from
  its program: YES (and how) once it is sure, the misses left while those alone would do it ("1 MISS LEFT"), what is
  still short otherwise, NO after a continue or with two players. In the second loop it becomes HIBACHI: AFTER 2-6,
  then 2-7 NOW!. The rule: alone, no continue, and any one of 2 misses or fewer, MAX HIT 624 / 768 / 816 (types A, B,
  C), 50,000,000 points or 4 stages with all 13 bees (README). The score graph is a little shorter for it.

## v0.3.0 (2026-11-21)

### New
- **The Japanese version** (VERSION on the main menu: WORLD / JAPAN): MAME's `ddonpachj`, the original Japanese
  release. Checked frame by frame against the arcade program on MAME's 68000, through both loops into Area 7, as the
  World one was. A merged `ddonpach.zip` already has it inside: its data is taken on the first run with the World one;
  with separate sets, put `ddonpachj.zip` beside `ddonpach.zip` or drop it on the first run's window (it can be
  skipped and added later, when JAPAN is chosen). Each version keeps its own high scores, stage bests and arcade
  settings; achievements and statistics are shared.
- **Faster xBR filters**: xBR 2x, 3x and 4x take about a quarter less time a frame (the same picture, pixel for
  pixel), and all the filters now share their work across up to 8 of your processor's cores instead of 4.
- **The FPS log** (`ddonpach_fps.log`) times the filter and the uploads to the graphics card on their own, so a
  slow picture shows where its time goes.
- **The next extra life** on the right side panel: how much more score it takes ("1UP IN"; the game gives one at
  6,000,000 and one at 20,000,000), with a dotted line on the score graph once it is in sight.
- **The FPS meter moved off the game**: with the side panels on, F9's meter is drawn on the right panel instead of
  over the picture's corner. Without the panels (or rotated) it stays in the corner.
- **Filters by layer** (SETTINGS > GRAPHICS > BY LAYER, `[video] filter_layers`, off by default): the FILTER now
  runs on each of the game's layers and its sprites on their own, then puts them back together the way the arcade
  board does. Sprite outlines stay clean instead of smearing into the background, and lines that cross (the mesh in
  stage 3) keep their shape. Works with Scale2x, Scale3x and MMPX (xBR mixes colours, so it stays on the whole
  picture). It costs a few more milliseconds a frame; the game itself is unchanged.
- **Four more achievements** (28 now): HIDDEN EXTEND (the stage 3 ship's hidden 1UP: open its six side boxes with
  the laser, then destroy its tower, no bomb), HIDDEN STAGE (reach 2-7), HIBACHI (face the true last boss) and TRUE
  ENDING (shoot Hibachi down).
- **Bullet points** (GAME OPTIONS > BULLETS, `[game] bullets`, off by default): each enemy bullet's point, a white
  pixel in a small green cross. The game tests a bullet only by that point, the middle of its sprite, so a bullet
  hits you only when its point gets inside your hitbox, however big it looks: with HITBOX on you see exactly what
  can hit you. Drawn over the picture only; the game is not changed.

### Fixed
- **A short hitch about once a minute** in play: the lifetime statistics were saved every minute in the middle of
  a frame, and on some PCs writing the file takes 10-20 ms (once over 100 ms, a visible stutter). The port's files
  (statistics, achievements, high scores, the stages' bests) are now written by a helper thread, so the game never
  waits for the disk.

## v0.2.0 (2026-11-20)

### New
- **Separate volumes for the music, the sound effects and the voices** (SETTINGS > SOUND, `[sound]` in
  `ddonpach.ini`): VOLUME sets all of it as before; MUSIC, EFFECTS and VOICES set each on its own, under it, in steps
  of 5% (VOLUME too, now). While you change one, an example plays at the level you are setting (a piece of stage 1's
  music, shots and enemies shot down, a voice), over and over until you move off it. Players asked for it. The game
  itself is untouched: only what you hear changes (checked through both loops: the board the same, frame by frame,
  whatever the levels; at 100% the sound the same as before, sample for sample).
- **Training: ON PACE power** (TRAINING > POWER, now the default): the power a player would have at the place from
  the power-ups on the way there, none missed; the page shows what it gives ("ON PACE (2)"). It rises from level 1 at
  1-1's start to MAX at 1-3's boss, and stays MAX in the second loop. So a boss is practised with the power it is
  really met with. 1 to MAX can still be chosen.
- **Training: the true last boss** (TRAINING > STAGE 2-7): the second loop's hidden Area 7, at its boss Hachi or at
  Hibachi, the true last boss (Hachi is shot down for you on the way, unseen: the loading takes a few seconds more).
- **Training: SPEED** (TRAINING > SPEED, 50% to 100% in steps of 10): the game played slower, to learn a place and
  work up to full speed. The game itself is the same, frame for frame (its slowdown, patterns and timings as they
  are), only slower; the sound is slowed with it (lower in pitch, as a tape played slow), and the speed shows at the
  foot of the screen while it isn't 100%.
- **Training loads faster**: about twice as fast to a stage's start and a third faster to a boss (the way there run
  unheard and without the slowdown, and 1-1's boss shot down on the way instead of waited out), and a place already
  loaded this session (the same choices) comes back at once.

### Fixed
- **Training: a boss place began too late into the fight** in 1-3 to 1-6 and 2-3 to 2-6 (up to 24 seconds in, the
  boss already firing): it began where the stage's scroll ends, which in those stages comes long after the boss.
  Every boss place now begins at the boss's WARNING, as the boss's music starts. In 1-5, 1-6, 2-5 and 2-6 the
  enemies the unseen run had left alive were then waiting there, firing as the ship came in (a miss at once): the
  way to those bosses is now flown firing, as a player would, and the items it drops are taken away; and every place
  now begins with 3 seconds without harm, as after a life (the ship blinks), so nothing left on the screen can take a
  life as you start. The HIGH on the screen is no longer raised by the way there (2-6's: the second loop's 6,000,000
  area bonus).

## v0.1.0 (2026-11-19)

The first release: Cave's 1997 arcade shooter DoDonPachi, rebuilt from the arcade program as a native Windows and
Linux game. You need your own ROM set (MAME's `ddonpach.zip`, the International version).

### The arcade game, exactly
- The whole program translated to C and checked against the original running on MAME's 68000 core: the same at every
  frame through both loops, the true last boss and the ending, with every ship and style.
- **The arcade's slowdown**: the game slows down at the same moments as the real board, as it counts the 68000's time
  instruction by instruction (checked frame by frame against MAME). GAME OPTIONS > SLOWDOWN turns it off.
- **Low input lag**: the board's own timing as an option (INPUT TIMING: ARCADE), or a frame quicker (FAST, the
  default); the picture reaches a Windows screen through Direct3D 12 (about 1.5 ms after a frame is finished).

### Playing
- **Main menu**: START GAME, TRAINING, REPLAYS, ACHIEVEMENTS, STATISTICS, SETTINGS.
- **Training**: any stage of either loop, from its start or at its boss, with your choice of ship, style, power and
  bombs; RETRY ON MISS.
- **Difficulty** in GAME OPTIONS (EASY to VERY HARD): the arcade's own setting, without the test menu.
- **Side panels** on wide screens: your power and bombs, the board's speed and slowdown, the enemy bullets on screen
  with a 5-second graph, the stage's 13 bees, your stick and buttons; the score chasing the high score table, and
  each stage's score against your best for it.
- **Replays** of every arcade game, kept if you want them, to watch again or share.
- **24 achievements** and **lifetime statistics** (arcade games only).
- **High scores** kept between sessions.
- **Hitbox and aura displays**, save states, fast forward, free play (on by default).
- **Graphics**: a CRT look, pixel-art filters (Scale2x/3x, xBR, MMPX), scanlines, scaling modes, full screen.
- **Cheats**: P1 / P2 INVINCIBLE, and MAME's cheat file if you add it (a game with a cheat on doesn't count).
- **Menu sounds** from the game's own samples.
- **Updates from inside the game**: from this version on, a newer release is offered on the main menu (UPDATE TO
  V...) and installed when you say yes; your settings, scores and replays are kept. GAME OPTIONS > CHECK FOR UPDATES
  turns it off.
