# Baroque (PlayStation) decompilation

A byte-for-byte decompilation of Baroque: Yuganda Mousou (Sting, 1999), Japanese release SLPM-86341. The end goal is a
PC port that combines this version's content with the feel of the Sega Saturn original, so the code should be readable,
not only matching.

No game data or compiler is included: you need your own disc and CodeWarrior for PlayStation Release 4.

**Left out of the public repository:** the tables of the game's rooms and creatures (`src/floor_data/`, `src/script/`: about 4 MB of numbers that are on every
disc) and the small pictures of the memory card files, which `tools/extract.py` takes from your disc. All functions are here. Without the tables
the floor files build and compare the same, only the count of tables is missing.

The PC port that is made from this is [Sephirah](https://github.com/PerdueEgg/sephirah).

## Status

| File | Functions | Whole file |
| --- | --- | --- |
| `BRIGHT.BIN` (depth adjustment screen) | 41 of 41 | identical |
| `SLPM_863.41` (main program) | 637 of 652 | not yet: only finished functions are compared |
| `GAME.BIN` (dungeon, items, menus, effects, 3D) | 422 of 441 | not yet: only finished functions are compared |
| the 68 floor files (creatures, characters, places) | 1,643 of 1,686 different ones | not yet: only finished functions are compared |

`SLPM_863.41`: 98% of the functions and 93% of the code. All 652 are written; the other 15 do the right thing as
far as can be read, but differ from the disc in some instructions, most of them only in which register holds what. The
build lists them. **All its tables are done** too (28 KB: the values and drops of the enemies, sounds and music, the file
lists of all floors, the scripts of the screens, ...); what lies between them belongs to Sony's library.
`GAME.BIN`: 96% of the functions and 85% of the code. All 441 are written; the other 19 differ from the disc in some
instructions. Among them are four big ones of the 3D library and the floors: `job_run` (turns a model into faces, a
handful of instructions off), `depth_jobs_place` (sorts the half transparent faces), `room_place` (puts a room on the map)
and `floor_lay_rooms`. **All its tables are done** (31 KB: the script of the menus, everything that is
said, all 242 items, the models and numbers of the effects), apart from the 24 bytes that belong to `room_place`.
What follows them on the disc is not data: it is room for variables, filled with leftovers of the developers' own build
([docs/original-names.md](docs/original-names.md)).
**Parts of it already run on a PC:** compiled for Windows, the code makes the same random dungeon floors as the disc, in 9,400 of 9,400 tries
([pc-test/README.md](pc-test/README.md)).
The floor files: all 1,686 different functions are written; the 1,643 finished ones are 97% of the functions and 91% of the code. Of the 43 others, 15 belong to
`TRAIN.BIN` and `STEST.BIN`, which the finished game never uses. Some of them began as machine drafts.
**The unfinished functions were run side by side with the disc's** in an emulator, with thousands of made-up situations each, comparing memory,
results and calls. That found two real mistakes (`attack_power`, `scene_set_depth`), now corrected; in the others no difference is left that the game could
run into. A few were reached only in part: `contact_find` (a quarter of its code), `buttons_screen`, `item_about_draw`, `bone_fly`, `gate_double_update` (half).
**The Saturn version** is compared function by function: [docs/saturn.md](docs/saturn.md) lists what is different. Those functions of it that differ are decompiled too, in [saturn/](saturn/README.md)
(27 so far, all the same as on the disc). Only the PlayStation version is meant to be complete.
**The PlayStation 2 remake** has all 242 items, all characters and much of the text, so the official English names are known ([docs/official-names.md](docs/official-names.md)).
**Names:** every function has one, apart from the unused `TRAIN.BIN` and `STEST.BIN`; so does nearly all data, and the
fields of the main structures. They come from what the code does. Fields that are set or cleared and never looked at are
called `unused_..`; still numbered (`unk..`) are only those of the two unused programs ([docs/floor-files.md](docs/floor-files.md)).
**What every creature does, looks like and says is written out** in `src/script/`: 6,990 tables (483 KB), all the same as on the disc.
(Until 2026-12-24 it was 4,045: what several floor files say and do with the same function was there only once. The rest is in `own_*.c`.)
Not written out, because they are pictures and stay on the disc: the pieces of the animations, and the models. **The rooms of all floors, who lives there and how often, and what lies about** are in
`src/floor_data/` (6,255 tables, 183 KB, all the same too). `tools/models.py` takes the 3D models of the rooms from the disc, `tools/creatures.py` the
creatures and characters with their animations. How everything is stored is known for 95% of the
floor files' data ([docs/floor-data.md](docs/floor-data.md)).
A finished function means the same bytes, not that every name in it is certain: names and comments say so where
they are guesses.
The memory card functions (`src/main/card_file.c`, 27 of them) lie behind Sony's library on the disc (`0x8005d664` to `0x8005e3e4`) and were
overlooked at first; they are all finished.
Three functions that were counted as the game's before (`0x800412e8`, `0x80041344`, `0x800413e8`) are left out now: they
look like part of Sony's sound library (another compiler's habits, the library's own tables).
Sony's own library functions in it are listed in `config/sdk.tsv` and are not counted.

The disc has 70 code overlays and the main program: roughly 2,200 different functions, some of them shared by many files.

## Building

1. Put the compiler in `toolchain/` ([docs/toolchain.md](docs/toolchain.md)).
2. `python tools/extract.py "...(Track 1).bin"` copies the program files into `retail/`.
3. `python tools/build.py bright` compiles, links and compares.
   `python tools/build.py main` checks the finished functions of the main program and shows the progress.
   `python tools/build.py game` does the same for `GAME.BIN`.
   `python tools/build.py overlays` does the same for the 68 floor files.
4. `python tools/models.py "...(Track 1).bin" BF04` puts the rooms of a floor into `assets/` as 3D models, `all` those of every floor.
   `python tools/creatures.py "...(Track 1).bin" all` does the same for the creatures: moving pictures (.gif) and strips (.png) in `assets/creatures/`.

   `--report` (for `build.py`) lists every function that differs; `--diff NAME` shows how (needs `mipsel-linux-gnu-objdump`).

## Layout

- `src/<overlay>/`, `include/`: the C code.
- `config/images.toml`: the files, their hashes, sources and compiler options.
- `config/<overlay>.symbols`: names and addresses; also the order in which the linker places functions.
- `config/main.symbols`: what the overlays use from the main program. `func_...` = one of Sony's functions
  that is not in their list yet, or a second name where a file saw other parameters.
- `config/main.functions.tsv`: address and size of every game function in the main program.
- `config/sdk.tsv`: Sony's library functions found in the main program.
- `src/main/`:
  - `game` (the outermost loop), `save` (saved games and the list of scores), `file` (CD files, unpacking), `pad`
    (controller, sticks, motors), `voice` (the sound effects), `sound` (music from the CD, volumes), `screen` (memory
    card and message screens)
  - `math3d`, `actor` (everything that lives in the world, how enemies are drawn and animated, random numbers,
    rooms, who can reach whom), `world`, `sense` (directions), `player` (walking, picking up, striking), `walk` (how enemies find their way), `collide` (walls, doors
    and things that can be pushed), `combat` (damage, experience), `death` (being hit, and dying), `status` (the seven status effects), `item` (what items do),
    `trap`
  - `stage` (starting and leaving a floor), `floors` (which floor comes next, and the question whether to leave one),
    `picture` (the pictures of a floor and the models that use them), `card` (conversation pictures, the status screen),
    `map` (the map screen)
  - `image` (loading pictures and finding room for them), `tiles` (building the picture layers), `show` (layers and
    copies, once a frame), `quad` (four-cornered pieces with and without a picture)
  - `text` (also what a conversation changes in the game), `gauge` (level, health and vitality on the screen), `layer` (the picture layers), `fade`, `palette`
    (color tables), `copy` (the Saturn's video memory, imitated), `draw`
  - `misc`: not sorted yet.
  - the tables: `data_main` (enemies, steps, gauges, powers, ...), `data_sound`, `data_files` (all files of the disc, and which are loaded for
    each floor), `data_card` (scripts of the screens, what the memory card shows), `data_small` (everything of at most 8 bytes, from all of the
    original's files together: texts of the items, how hard each enemy strikes)
- `src/game/`:
  - the dungeon: `generate` (which rooms, and joining them), `rooms`, `corridor`, `floor_draw`
  - the menus: `status_screen`, `bag_menu` (also the chests), `wear`
  - items: `item_use`, `item_steps` (using one, step by step), `item_effect`, `item_world` (lying about and thrown),
    `item_values` (what they are worth; also which ones are known), `parasites`, `bones`
  - `attack` (the swing of a weapon and what is seen of it), `effects` (light, blood, fire, smoke)
  - the 3D library: `scene` (camera, light, order by depth), `scene_models`, `faces`
  - the tables: `data_menus` (the dungeon, the script of the menus, all messages), `data_items` (every item with its name in
    Japanese and English), `data_models` (models of items and effects)
- `src/enemy/`: the creatures and characters of the floor files, one source each ([docs/floor-files.md](docs/floor-files.md)).
- `src/script/`: the scripts, conversations and animations of the creatures; `include/script.h` explains the words in them.
- `include/creature.h`: what they have in common.
- `src/floor/`: the rest of the floor files: what the places do, and the film, train and test programs.
- `docs/standards.md`: the rules for the code, and what still breaks them; `tools/style.py` counts it.
- `tools/`: `extract.py`, `build.py`, `style.py`, `link.py`, `overlays.py` (finds the functions of the floor files and which are the same).
- `docs/characters.md`: who the characters are, what the game remembers of each, and how the story goes on.
- `docs/official-names.md`: what the official translation of the remake calls everything.
- `docs/saturn.md`: what the Saturn version has more, less and other numbers of.
- `docs/original-names.md`: names of functions, structures and fields from the original source, found in those leftovers.
- `docs/compiler-notes.md`: how CodeWarrior behaves, for matching. Read it before starting a new file.

## License

MIT ([LICENSE](LICENSE)). It covers what was written for this project and gives no rights to Sting's game or Sony's libraries.
