# The floor files

68 files hold what is special about each floor: which creatures and characters are there, and what the place itself does
(`BF..`, `GROUND..`, `TRN..`, `LAB`, `TURO`, `TRAIN`, and also `MOVIE` and `STEST`, which are not floors). `config/overlays.functions.tsv`
lists all their functions: 5,507, of which only 1,702 are different. 16 of those are Sony's own (the film player of `MOVIE.BIN`,
`config/overlays.sdk.tsv`) and are not decompiled. The same Devil is in eleven files, each time at another address.

## Addresses

All of them are loaded to nearly the same address, so real addresses would mean 68 things at once. In this project file
number k (the order is in `tools/overlays.py`) is moved up to `0x81000000 + k * 0x50000`. A function that is in several files goes by its
address in the first of them. `python tools/overlays.py where 0x8137f798` gives the file and the real address.

`python tools/build.py overlays` compiles every source once, puts each function at its place and compares it with the disc,
looking up in the same file whatever it refers to. "Counting every copy" adds up the files that a finished function is in; they hold the
same instructions apart from addresses. Whole files are not put together yet.

## Who is who

A creature's number is what its maker gives to `actor_find_files`. The enemies are the major arcana of the tarot, with their own
numbers. 
| Number | Card | Source | In the original source |
| --- | --- | --- | --- |
| 1 | The Magician | `magician.c` | |
| 2 | The High Priestess | `priestess.c` | |
| 3, 24 | The Empress | `empress.c`, `empress_b.c` | |
| 4 | The Emperor | `emperor.c` | |
| 5 | The Hierophant | `hierophant.c` | `Hiero` |
| 6 | The Lovers | `lovers.c` | `Lover` |
| 7 | The Chariot | `chariot.c` | |
| 8 | Strength | `power.c` | `Power` |
| 9, 25 | The Hermit | `hermit.c`, `hermit_b.c` | |
| 10 | Wheel of Fortune | `wheel.c` | |
| 11 | Justice | `justice.c` | |
| 12 | The Hanged Man | `hanged_man.c` | |
| 13 | Death | `reaper.c` | `Death` |
| 14 | Temperance | `temperance.c` | |
| 15 | The Devil | `devil.c` | `Devil` |
| 16 | The Tower | `tower.c` | `Tower` |
| 17 | The Star | `star.c` | |
| 18, 26 | The Moon | `moon.c`, `moon_b.c` | |
| 19 | The Sun | `sun.c` | |
| 20 | Judgement | `judgement.c` | |
| 21 | The World | `world.c` | |
| 22 | The Fool | `fool.c` | |
| 23 | not a card; its picture file must be `BOS` or `GURU` | `shared.c` | |

The characters go by the names that the game shows over them (read from its own text; the English is that of the remake's translation, [official-names.md](official-names.md)):

| Number | Name | Source |
| --- | --- | --- |
| 50 | イライザ, Eliza | `eliza.c` |
| 51 | アリス, Alice | `alice.c` |
| 52 | 上級天使, the Archangel | `archangel.c` |
| 54 | 天導天使, "Tendo" in the original source: an angel that guides | `angelicus.c` |
| 56 | 作業天使, a working angel | `worker.c` |
| 57 | 作業天使, a working angel ("SagyoB" in the original source) | `worker_2.c` |
| 58 | 心読みの者, the one who reads minds | `mind_reader.c` |
| 59 | 警備天使, a Sentry Angel | `sentry.c` |
| 60 | カンオケ男, the Coffin Man | `coffin_man.c` |
| 61 | 箱の者, the Boxbearer | `boxbearer.c` |
| 62 | 首の者, the Longneck | `longneck.c` |
| 63 | 角女, the Horned Girl | `horned_girl.c` |
| 64 | 袋の者, the Bagged One | `bagged_one.c` |
| 65 | 研究天使, a research angel | `researcher.c` |
| 66 | 呪葬天使, an angel of curses and burials | `cursebringer.c` |
| 68 | 作業天使, a working angel | `worker_3.c` |
| 69 | 作業天使, a working angel | `worker_4.c` |
| 75 | 作業天使, a working angel | `worker_5.c` |
| 78 | 物の者, the one with the things (it keeps items) | `collector.c` |
| 53 | コリエル, a Koriel | `koriel.c` |

55, 67, 70 to 74, 76 and 77 have no entry in that list; who they are comes from what they say: `brother`, `absolute_god`, `clone_1` to `clone_5`,
`little`, `little_swarm` ([characters.md](characters.md)).

27 to 49 are 1 to 23 once more, mostly in the `TRN..` files: the same code with other scripts, in the `_b` files. That the
numbers are the cards' is certain where the original source or a picture file (`ENMY/*.TXD`) has the name; for the others it follows from the order.

## Scripts

What a creature does is a list of scripts, one for each state it can be in: play an animation, walk to the player, does it see
him, call this function, go to the next state (`actor_run_script` in `src/main/actor.c`). The functions in `src/enemy/` are what the
scripts call. The scripts, what the characters say and under which conditions, and the animations are written out in `src/script/`, one file for each
source of `src/enemy/` and `src/floor/` that has some: 189 lists with 962 scripts, 610 conversations and about 1,900 animations. The build
compares every table with the disc.

`include/script.h` has the words they are written in and explains them. An example, the first thing to read:

    Word magician_script_4[] = {
        BEGIN(NEW_PICTURE | NEW_WALK),
        WALK_TO_PLAYER(0x3800, 0),
        CALL(magician_state_3),
        ...
        END,
    };

- They were written by a program from the disc, so the names are only numbers so far.
- The conversations hold addresses of texts (`TEXT` in the notes on the compiler), not the texts.
- An animation names the pieces of its pictures (`..._pieces_12`). Those 5,190 lists (276 KB) are pictures more than code; they have names and
  addresses in `config/scripts.symbols`, but are not written out.
- Where a file has the same function twice, the second one is called `..._twin`: scripts and code point to one or the other.
- Models and other tables of the floor files are not written out yet; they only have names (see below).

## State of the sources

**The creatures and characters (`src/enemy/`) are gone over**: every function, field and local variable has a name that says what it is for, and
what is not plain from the name has a comment. A file that ends in `_b` has the kinds of the same card that come in other places; they
share most of their functions with the first file.

- `_make`: puts the creature into the world; no ending: runs its scripts
- `_look_out`: has not noticed the player yet; `_approach`: walks to him; `_choose`: decides what to do next
- `..._begin`, the name alone, `..._end`: called when a state begins, in every frame of it, when its animation is over
- `unused_..`: is set, or only has room, and nothing looks at it

**The rest (`src/floor/`) is gone over too**, the title program (`movie_start.c`, `movie.c`, `movie_buttons.c`, `movie_film.c`, `movie_main.c`) included. Only
the unused `train.c` and `stest.c` still have `unk..`, `temp_..` and `var_..`. Many floor files have their own copy of a
creature's function; it is called by the file and the creature (`bf17_emperor_breath_begin` is the same as `emperor_breath_begin`).

- What a conversation asks (`IF_ASKED`) is answered the other way round: 0 = this text now, 1 = not this one.
- `..._forget`: sets something back; `..._note...`: remembers that it has happened
- `g_work`: what a scene keeps while it runs; `g_task` is the function that runs instead of the game, and each step of a scene names the next

`src/floor/` holds everything else: what the places themselves do, the machinery, and the programs that are not floors. A file named after a floor
has what is only there; `ground_...` is what the `GROUND` floors share, `common...` what other floors share. These functions are called by their
file and moved address (`bf01_start`), or by the original name where it is known.

**Names of data** go by what it is handed over as: `sun_model_2`, `sun_colors`, `sun_anim_1`; `_body` is how much room a creature takes up when it
walks (radius, bottom, top), `_things` is what a floor adds to its rooms, `_pictures` are numbers of pictures. The number at the end counts them within the file.

**Notes of a creature** (`my->...`, the last 0x28 bytes of its actor): `wait` counts down, `count` up, `step` says how far along it is, `flag` is yes or no,
`other` is another actor and `other_serial` its number, to notice when that one is gone; `speed` and `way` go into its movement. Where a creature has two of a
kind, the place is added (`wait_5a`) until the file is gone over.

**What the game remembers of the characters**, and how the story goes on: [characters.md](characters.md).

**What can be wrong with somebody** are bits in `Actor.flags` (`include/actor.h`): `PARALYSED`, `CONFUSED`, `POISONED`, `IN_DARKNESS`, `STOMACH_ACHE`,
`IN_LUST`, `EXHAUSTED`. Known from the items that cause them.
An attack uses the same bits moved down by 16: `CAUSES(POISONED)`. The lowest three bits of an attack are the kinds of force.

`Own` at the top of some of these files is a list of the words that things of that file keep for themselves, by size and place (`own->b1c` is the byte at
0x1c). By now nearly all of them have real names.

## Slips in the original that were found on the way

Kept as they are, to match. A port may want to mend them.

- Temperance's fourth strike is meant to confuse, but hands over the 32-bit `CONFUSED` where 16 bits are taken: nothing is left of it.
- When the Fool dies, the loop that should add a few effects never counts down and goes on until there is no room for more.
- `angelicus6_07` works out the distance of the camera in another way than `angelicus6_05` does for the same movement: `(n - far) * 4096`
  for `n * 4096 - far`. Most likely a slip; the picture is getting dark at that moment.
- `angelicus_2_look_at_items` measures the distance to every item and does nothing with it.

## Two files that the game does not use

`TRAIN.BIN` and `STEST.BIN` are leftovers of an earlier build. They are missing from the game's own list of files, and their calls into the main
program land in the middle of unrelated functions: of the 33 places that `TRAIN` calls only 2 are the start of a function, of the 12 of `STEST` none.
`TRAIN` is the Coffin Man's training dungeon of the Saturn version, which uses it ([saturn.md](saturn.md)); it holds the behavior of about four creatures. Their unfinished
functions (12 and 3) come last, because nothing depends on them.

`TRAIN.BIN` was compiled with little or no optimization (`-O0` fits best so far); everything else with `-O4`.
