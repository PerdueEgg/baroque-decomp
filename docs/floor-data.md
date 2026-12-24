# What is in the data of a floor file

Behind its code, each floor file holds up to 190 KB of data. 95% of that is accounted for: `floorfile.py` and `cov.py` (among the scripts in
`decomp-investigation/main-program`) follow every pointer and mark what they have understood. That was tried on all 65 floors and towns, with the shapes below. The
structures are in `include/globals.h`, `include/rooms.h` and `include/model.h`.

    FloorData (0x48 bytes)      one for each floor; g_tower_floors points to it. TRAIN and the TRN files have 3 to 10
      cluts, images             where the color tables and pictures are in the floor's picture file (MAP/BFxx.TXD): place, width, height
      models_a                  the squares of rooms and corridors, by number. Each is a list of parts: model, place, turn
      models_b                  walls, doors and whatever else stands on a square (numbers from 0xec on)
      objects, shapes           the same two lists once more, for walking into: flat pieces with four corners each. 0 = nothing in the way
      rooms                     RoomSet: the rooms, and for some floors two sets of colors that their models change between
      start                     the function that is called when the floor begins
      plans                     how many rooms the floor gets, each number with its chance in 16
      effects                   functions that make lights, smoke and the like
      spawns                    the creatures of the floor: number, picture file, function, 1 = there from the start
      enemy_shares              how often each of them comes, in 255
      enemy_counts, item_counts how many at the start, each number with its chance in 16
      spawn_times               how long until the next one comes; the last time repeats

**All of that is written out as C in `src/floor_data/`**, one file for each floor file: 840 rooms, 172 floors (the trial floors are several to a file), 6,255 tables,
all identical to the disc. Only the models, and what is for walking into them, stay on the disc. Made by `gens_rooms.py`; the words are explained in
`include/floor_tables.h`.

    Room (0x24 bytes)
      shape                     x, y, width, height, then the number of a model for each square; 0xff = nothing
      looks                     two bits for each square: which way it is turned
      doors                     flags (0x300 = which side), x, y
      place                     which pieces of 8 x 8 squares it takes up
      things                    0, 1: models to put on squares. 2: a creature at a place. 3: an effect at a place.
                                4: items and enemies, one of several lists by chance. 5: marks for doors

    TexturedModel (0x1c bytes)  size, points, faces (which way, which corners), pictures of the faces, four corner colors for each face
    animation                   how long, the pieces (for a picture), a model (its size and faces go with the picture)

## The models

`python tools/models.py "...(Track 1).bin" BF04` takes them from the disc into `assets/`: every room put together, all pieces side by side (`.glb`, for Blender or
Windows' 3D Viewer) and the pictures (`.png`). `all` instead of names does every floor (250 MB). One square is 128 units of the game, 8,192 of a model's points.
A room's number for a square is a piece of models_a, from 0xec on of models_b; the looks say how often it is turned by a quarter. The four numbers of a face
go around it, as on the Saturn; the PlayStation wants them in another order. A picture has 16 colors, color 0x0000 is not drawn.

## The creatures' pictures

Everything alive is flat (the Tower and the Sun too: they hang on walls). A picture of an animation has a list of pieces and a model. The pieces say where in the
creature's file (`ENMY/`, `NPC/`, packed like all files that are loaded this way) their dots are, how large they are and which of its color tables they use; in the
first number only the lower 20 bits are the place, the rest is a place in video memory. The model says where each piece goes; its dots are 32 units, for a few creatures up to 40.
The color tables stand in the same file, at the place that the floor's list of creatures gives. That is how there are blue and purple versions, mostly on the training floors, of the same
enemies: other tables, same dots. Which file a creature uses follows from the order of that list (`enemy_files_add`). `config/creatures.tsv` lists the 663 different animations. Still missing: the Collector, the single Little and the brother, who are drawn in other ways.

The Chariot, Strength, the Hanged Man, the Tower and the Sun have numbers for a second version (33, 34, 38, 42, 45), but no floor has them.

## Slips in the original

- `BF04C` says that it has six creatures, but there are five. The sixth would be made of the addresses of functions. Nothing happens, because its flags happen to be even.

## The same function, another table

The compiler's output is the same for two functions that differ only in what they point to. `config/overlays.functions.tsv` counts them once, but the tables
behind them can be quite different: `character_stand` is Eliza's in one file and the Horned Girl's in the next, and the town exists nine times
(`GROUND`, `GROUND00` to `07`), once for each part of the story, with other conversations. `miss.py` compares them all; `src/script/own_*.c` holds those that differ.
For a port: such a function needs its table as a parameter, or one entry for each floor.

## Not understood yet

- what a few effects use: lists of sizes, turns and colors (named, where code uses them)
- animations that nothing points to, probably left over
- the end of `BF01`, `BF14` and the `GROUND` files is room for variables, with leftovers in it
