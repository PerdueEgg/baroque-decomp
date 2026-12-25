# The Sega Saturn version next to this one

First survey (2026-12-24), from the disc T-33901G V1.004. Those of the Saturn's functions that differ are decompiled in [../saturn](../saturn/README.md); the rest was read next to this one's.
It was built with GCC for the SH-2, and is the same source for the most part: function after function has the same steps in the same order.

## What is where

| Saturn | here | loaded to |
| --- | --- | --- |
| `AAA.BIN` | library and part of `SLPM_863.41` (sound, files) | `0x06004000` |
| `BRQ.BIN` | `GAME.BIN` and the rest of the main program | `0x06058000` |
| `CPK.BIN`, `BRIGHT.BIN` | `MOVIE.BIN`, `BRIGHT.BIN` | `0x06058000` |
| `BF*.BIN`, `LAB`, `TURO` | the same names | `0x060b8000` once unpacked |
| `TOWN*.BIN` | `GROUND*.BIN` | `0x060b8000` once unpacked |

The floor files are packed the same way as here (`unpack` in `tools/disc.py`) and begin with the same `FloorData`; numbers are stored the
other way round (big endian). Creatures: `0x0608cc78` in `BRQ.BIN`, 40 bytes each as here. Items: pointers to the kinds at `0x06091e7c`.

## The same in both

- **All 496 rooms of the 41 floor files that both have**: shape, openings, links and the number of things in them.
- **Everything the rooms are made of** (32 floor files, `sat_models.py`, `sat_pictures.py`): all 12,995 models corner for corner, the pictures dot for dot (except one on
  `BF01` to `BF09`) and their color tables (one or a few of the 20 to 37 differ on most floors). The colors at the corners are the Saturn's 5 bits times 8. Only on the four floors
  `BF10F` to `BF13F` they were made brighter here.
- **What the creatures do** (but see "What got lost" below): 29 of their lists of scripts have the same steps with the same speeds, turns and distances (`sat_scripts.py`). Six characters have other lines
  to say, and six short lists are only in one of the two.
- **How the player walks**: forward 9, back 4, sideways 6 a frame, half of that when exhausted, turning 69/4096 of a circle; sliding along walls too.
- All 242 items of this version. Their prices or sizes (`size`) are the same too.
- The creatures 1 to 26, with the same protections.

## Only here (PlayStation)

- **The Item Keeper** (his picture file, and every line about him), and with him storing items. On the Saturn an item thrown into a sphere just comes
  out above ground.
- The training files `TRN*` of the Coffin Man (see below for what the Saturn has instead).
- Creature numbers 27 to 49, the second colors and the training's creatures. So everybody from 27 up on the Saturn has a number 23 higher here.
- Sorting the bag, the list of all items found, the ranking's picture, a second set of floor files (`BF05_0`, `BF14_0`, ...).

## The Coffin Man's dungeon is another one

The Saturn has one too: `TRAIN.BIN`, 12 rooms, with the Coffin Man as a guide who explains the game while one walks ("ボイスナビゲート", 23 lines), and
up to 10 floors deep. `BRQ.BIN` lists the file with its creatures' pictures at `0x0608c644`, and the townspeople send one there. Here it was replaced by `TRN00`
to `TRN02` and `TRN_00` to `TRN_09`, which use the same 12 rooms, and goes 7 floors down.
**So the unused `TRAIN.BIN` on this version's disc is the Saturn's training dungeon**, left behind: its floor data is the same number for number.

## Conversations

822 lines are the same in both; about 65 were reworded here (mostly a comma or a spelling), 90 are only on the Saturn and 150 only here. Only on the Saturn:

- the guide's 23 lines in `TRAIN.BIN`;
- about 35 lines of people in white coats who wake the player, measure him and write him off ("こいつもクズか"): no program refers to them directly, so they may
  be left over, or belong to a film. Not settled;
- single lines of the townspeople.

`sat_lines.py` tells for each line which file uses it.

## The functions, one by one (2026-12-25)

`sat_pair.py` finds for every function of `BRQ.BIN` and of the floor files its twin here (by the numbers in it, whom it calls, and its neighbors), `sat_diff2.py` compares all numbers in them.
Of 1,977 different ones about 1,560 have a certain twin; in those of the creatures, floors, items and fighting no number differs that changes how the game plays, apart from what is listed here. Checked by hand
besides: hunger and healing (one VT every 60 pictures, one HP by the recovery value), leveling, status effects, traps, the player's walk.
So **the balance is in the tables**:

| | Saturn | here |
| --- | --- | --- |
| Tower | 21 floors and the bottom | 31 floors and the bottom, afterwards 7, later 100 more |
| Rooms on a floor | 4 to 14 on average | 3 to 8 |
| The player's health at the start | 166 | 99 |
| Creatures' health (22 kinds, on average) | 1 | 0.79 |
| ... defence | 1 | 1.17 |
| ... experience for them | 1 | 1.43 |
| Creatures on a floor at first | 7 to 13 | about one fewer on 13 of 20 floors |
| First new creature after | 400 to 1,200 pictures on most floors | 1,800 on 12 of 20 floors |
| Things lying about | 3 to 10 | fewer on most floors |
| Last floor before the end (`BF21`) | creatures and items | empty |

(Average over the kinds, geometric. A few changed much: the World 322 HP and 22 defence there, 123 and 52 here; the Hermit 159 and 39, 57 and 55.)

Smaller ones: a gift of the Boxbearer comes from lower down there (-0x1e0000, here -0x3c000); the second Priestess appears only once there; the thief shows what it carries further before it
(0x8000, here 0x4000).

## What got lost on the way to the PlayStation (2026-12-25)

A fan site (nervetower.neocities.org) names three things: small movements, sounds, and the music's transitions. All three are true. Read from both programs.

**Movements: numbers converted by the wrong amount.** The Saturn counts angles in 1/256 of a circle with 16 binary places (a circle = `0x1000000`), this version in 1/4096.
So an angle has to be moved down by 12 bits. In a few places it was moved down by 4, as lengths are, and only its lowest 16 bits count: nearly always a whole number of turns,
so nothing is to be seen.

| Where | Saturn | here | should be |
| --- | --- | --- | --- |
| Hanged Man (Hungones), swinging when he wakes and strikes (`hanged_man_swing`) | starts with `0x20000`, pull `0x5000` | the same in `0x2000`, `0x5000`, added as they are | added `>> 8` |
| the same, swaying sideways while he comes nearer (`hanged_man_go`) | `0x10000`, `0x3000` | `0x1000`, `0x3000`, added as they are | added `>> 8` |
| the same, bending forward when he strikes on the ground | `0x100000` | 0 | `0x100` |
| machines of the floor `BF13` that tremble (`bf13_square_tremble`) | `0x8000`, `0x10000` | `0x800`, `0x1000` | 8, `0x10` |
| ... that spin: ventilators (`bf13_square_spin`) | `0xa0000` | `-0x6000` | `0xa0` |
| ... that sway (`bf13_square_sway`) | `0x10000` | `0x1000` | `0x10` |
| Death's thrown blade, how it is tilted (`reaper_blade_thrown`) | `0xe40000` | `0x4000` | `0xe40` |
| the Absolute God's feathers, how they roll | `0xa0000` + 4 x speed | `0xa000` + 4 x speed | both `>> 8` |

The same squares on `BF12` are right here. All other angles in the functions that have a twin were compared: no further ones.

**Sounds.** The recorded sounds are nearly all there: of 193 four are missing (one each of `SEE03` and `SEE16`, two of `SEC11`), and no call of them was found on the Saturn either. The
notes of the played ones are the same but for 27 that were arranged anew, some with other voices. What is missing is when they are heard:

- **Rooms:** both have the same list of 52 sounds that belong to rooms (`g_room_sound_list`). Of the 34 pairs that give them to rooms, **six are set to nothing here**: numbers 6 to 9, 14 and 15 of `g_room_sound_pairs`; on the Saturn (9, 0), (0, 12), (13, 14), (15, 16), (23, 24), (25, 26). Those are two rooms each of `BF08` and `BF09`, `BF10`, and `BF12` and `BF13`.
- **The Tower** (enemy 16) rumbles on the Saturn as long as it shakes (`0xaa7c`, every 16 frames, in `tower_choose`). Not here.
- `0xaa2d` on `BF04` has no counterpart here yet.

**Music.** On the Saturn the main program compares the music of the next floor with what plays. The same: it goes on without a break. Another: it fades out first. This version still has all of
that (`cd_music_fade`, how = 4), but sets `g_sound_wanted` to 0 before the comparison on every floor of the tower, and stops the disc to load. So each floor starts its music from the beginning.

## Five items that were cut

聖霊偽翼 (a wing: 2 more HP, VT, attack, defence and critical chance), 混沌刑具 (a torturer: shuffles the creatures of the floor), 階骨 (a bone: to the stairs), 宝骨 (a bone: to a room,
often with an item) and 箱虫 (a parasite: looks into boxes and at traps).

- **On both discs their names and descriptions are in `ITEM.MSB`.**
- On the Saturn they are also in the table of items, but all their chances of being found are 0. (Something may still give them on purpose; none was found.)
- Here the table leaves them out, and so does the list of items (`ITEM2.MSB`): 242 items, without these. The remake does not have them either.
- `saturn/src/cut_items.c` has the code of the first four. They are finished. The wing even belongs to a set: worn with the sword and the coat of the three elements (三属の剣, 三属のコート)
  it adds 4 instead of 2. Nothing in the game says so.
- 混沌刑具 also moves the player, unless he is the one who uses it: everybody but the user, creatures up to number 26, goes to another room.
- 宝骨 goes to the first item that lies in a room one may go to, and to the way down if there is none.
- Items that do something similar and stayed: 再階骨 (back to stairs already seen), 歩加骨 (to another room), 飛翔刑具 (sends the creatures elsewhere).

So they could be brought back in the port as an extra, with the Saturn's code as the model.

## Other numbers

- **Floors are bigger on the Saturn.** On average it takes 4 to 14 rooms for a floor, this version 3 to 8 (floor 18: 13.9 against 3.2).
- Which creatures live on a floor, how often, and when the next one comes was set anew for nearly every floor. The last floor before the end
  (`BF21`) has creatures and items on the Saturn and none here.
- Creatures are balanced differently: the Hermit has 159 HP there and 57 here, but 39 defence there and 55 here; the World 322 and 123.
- Of 242 items 211 have other chances of being found. Compared field by field, only ten have other values: how often a sword or coat turns out to be sticky (`values[6]` and `values[4]`):
  貧弱の剣 20 (here 0), 炎浄, 氷結 and 雷鳴の剣 2 (0), 嵐の剣 10 (0), 古い剣 10 (20), 双子の剣 25 (0), 干渉の剣 20 (0), バラの剣 10 (0), 皮のコート 10 (20), each of 256.

## The light: why the two look different

Since models, pictures and colors are the same, the different look comes from how light is worked out, and from the console's own way of putting it on.
Read from the Saturn's code (`0x06004894`, `0x0600590c` in `AAA.BIN`; set at `0x06061eea` in `BRQ.BIN`, `status_change_light` here), not yet checked against a running Saturn.

| | here | Saturn |
| --- | --- | --- |
| base light | 1.23 | 1.23 |
| light at the distance d | 1 to 0.7 until 560, then 0.43 falling to 0.35 at 640 | 1 / (1.15 + t * abs(t)), t = 0.00116 * (d - 128): 0.89 near, 0.67 at 640 |
| color at a corner (0 to 31) | corner * light | corner + 32 * light - 32 |
| color of a dot | picture * corner / 16 | picture + corner - 16 |
| nothing is drawn beyond | 640 | 640 |

- **Here light multiplies, there it adds and takes away.** Taking the same amount from red, green and blue makes dark places black and leaves the strongest color
  standing: more contrast, deeper colors. Multiplying makes everything grayer and dimmer alike.
- Far away it is much darker here: a third of the light is left at the end, on the Saturn two thirds.
- At 560 the light jumps here from 0.7 to 0.43 (`light_table_build`): the second curve begins at the camera instead of where the first one ends. Most likely a slip.
- In darkness: here one sees 320 far and the light is gone at 300, there 384 with t = 0.0035 * (d - 64). The other effect makes the light green: red and blue
  times 0.8 here, 0.9 there.
- The Saturn could also darken faces that are seen from the side, but its smallest light is set to 1, so that never shows.
- The angle of view is the same, but the Saturn shows 352 x 224 dots and this version 384 x 240.

`look.py` draws a room with both formulas. For the port this is a small piece of a shader: `out = picture + corner + 32 * light - 48`, kept between 0 and 31.

## Controls

The same function with the same numbers (`player_walk`, around `0x0605b7c0` in `BRQ.BIN`). With the analog pad the Saturn takes sideways steps with its analog shoulder
buttons, faster the further they are pressed; here L1 and R1 are on or off. Vibration is only here.

## For the port

One set of rooms can serve both versions. What makes them play differently is almost entirely in tables: creatures, chances, floor sizes. So
"Saturn balance" and "PlayStation balance" can be a setting, once the five items' code is read. The light can be a setting too (above).
Still to compare: the order of drawing, half transparent things, and how many frames a second each reaches.
