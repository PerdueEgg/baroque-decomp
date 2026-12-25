# The Sega Saturn version

Functions of the Saturn version of Baroque (T-33901G V1.004, 1998) as C that compiles to the same bytes as on the disc.

**This is not going to be a whole decompilation.** The PlayStation version next door is, and both come from the same source: of the Saturn's functions, hundreds were
compared with their PlayStation twins and do the same with the same numbers. Here are the ones that **differ**, or that show how the source once looked. What was found by comparing is in
[../docs/saturn.md](../docs/saturn.md).

| File | What | Functions |
| --- | --- | --- |
| `src/hanged_man.c` | the Hanged Man (Hungones), whose swinging got lost on the PlayStation | 19 of 19 |
| `src/floor_13.c` | the floor's squares that tremble and spin | 6 of 6 |
| `src/tower.c` | the Tower, which rumbles | 1 of 1 |
| `src/reaper.c` | Death's thrown blade | 1 of 1 |
| `src/light.c`, `src/light_states.c` | how light is worked out, which gives the Saturn its look | 4 of 4 |
| `src/cut_items.c` | four of the five items that the PlayStation version leaves out, and what they use | 7 of 7 |
| `src/guide.c` | the voice in the training dungeon, which only the Saturn has | 34 of 34 |

72 functions, 6,636 bytes, all the same as on the disc.

## Building

No game data and no compiler are included.

1. `python tools/extract.py "...(Track 1).bin"` copies the program files into `retail/`.
2. The compiler is `cc1` of Cygnus' GCC 2.7-96Q3 for the SH (options `-O2 -m2`). Put it at `toolchain/cc1`, or set `SATURN_CC1`. GNU binutils for `sh-elf` and `cpp` have to be in the path.
3. `python tools/build.py` compiles every function and compares it. With a part of a file's name only that one; with `-v` it shows what differs.

`config/NAME.txt` says where the functions of `src/NAME.c` are, `config/symbols.txt` where everything else is. The names are those of the PlayStation version.

## What helps with matching

- Lengths have 16 binary places here and 12 there; an angle is a 32-bit number with `0x1000000` once round, there 16 bits with `0x1000`.
- A call goes through `r0` when the function gives something back and through `r1` when it does not. So the calls tell which functions are `void`.
- A small result is widened after the call (`extu.w`): the function is declared `u16`.
- What several functions have in common is written out in each of them, with both branches of an `if` (a macro, not an inline function).
- Tables that are local to a function are written out number by number on the stack: `u16 waits[13] = {9, 9, 15, ...};`.
