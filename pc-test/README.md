# The game's code on a PC

A test, not yet a port. The C in `src/main` and `src/game` is compiled with an ordinary 32-bit Windows compiler (MinGW) and runs inside a copy of the
console's memory, at the console's own addresses. The same work is done by the disc's own code in an emulator (`unicorn` for Python), and afterwards all
memory is compared.

What it makes: **random dungeon floors**. 9,400 floors with random numbers of their own, for 47 floor files: in every one of them all memory comes out the
same, apart from the addresses of functions, which are others on the PC. That covers about 40 functions, seven of which are not byte-exact
yet (`room_place`, `floor_lay_rooms`, `door_join_near`, `door_join_same`, `square_reset_colors`,
`actor_put_in_room`, `item_make`): on the ways that these floors take they do the same as the original.

Left out so far: what the floor files' own code does (their creatures and effects are switched off), and everything that needs Sony's library.

    sh:  bash build.sh host.c gen.exe $(cd ../src; ls main/*.c game/*.c | sed 's/\.c$//' | grep -v data_)
         python3 compare.py 200      200 floors for each file
         python3 cover.py            which functions took part
         python3 picture.py          draws some of the last floors to floors.png

`host.c` holds what the console has and the PC has not: so far `rand` and `fixed_mul`. `img_*.bin` are made from the disc's files and must not be passed on.

## What a port still needs (seen while doing this)

- All C files get through an ordinary PC compiler; three needed small changes (`prep.py` makes them on the way).
- About 75 of Sony's functions by name and some 80 more without one: drawing, sound, disc, controllers, memory card, films. They need replacements.
- The code uses fixed addresses. On 64-bit Windows a 32-bit program can have memory at 0x80000000, so this can stay at first.
- Tables with addresses of functions have to point to the PC's functions.
- The geometry processor's instructions (`include/sdk/gte.h`) need to be written out in C.
