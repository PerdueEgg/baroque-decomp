# CodeWarrior notes

Options that match: `-O4 -sdata 8 -Cpp_exceptions off -RTTI off`.

- **The overlay header is part of the memory image.** Code starts 0x40 after the load address.
- **Exceptions must be off**, even for C. Otherwise a function that ends in a call never becomes a jump (`j`, `jr $v1`).
- **Definition order matters.** Once a function is compiled, the compiler knows which registers it changes, and later
  callers in the same file keep values in the others. A loop that keeps `$v0`/`$v1` across a call proves that the callee
  was defined earlier in the same source file.
- **The linker does not keep source order**, so the order on the disc is not the order in the source.
- **Small data:** variables of 8 bytes or less are `$gp`-relative and live in the main program, even when only an overlay
  uses them. Overlay data that small needs `__declspec(data)` (macro `DATA`), and data files use `-sdata 0`.
- `addi`/`add` = signed arithmetic, `addiu`/`addu` = unsigned or pointer. `x * k + c` on a signed variable needs a cast
  to `u32` to give `addu`.
- `sltu; xori 1; andi 0xff` = a `!x` stored as `u8`.
- `sll 16; sra 16` after `lhu` = a `u16` field cast to `s16` (a plain `s16` field gives `lh`).
- A parameter's type shows in the instruction order: `clut_load(..., u16 count)` evaluates its pointer first.
- `move $s1, $v1` after building an address: the variable is assigned the same value in two places.
- Local initialization order and declaration order both change register choice; try them before anything clever.
- **A function's place in the source file can change its own code**, not only its callers': `file_seek` matches only at
  the end (or the very start) of `file.c`. Before giving up on two swapped instructions, move the function.
- **Callers show the source order.** In `actor.c`, `hit_effect_add` saves its registers around a call to `actor_kind`, so
  it comes before it; `actor_clear` does not around `actor_info`, so it comes after it.
- A structure member (`p->x`) and a cast (`*(s32 *)((u8 *)p + 8)`) give different code: with the cast the compiler keeps
  the address in a register. Use structures, and a union where one place has two uses.
- `u16 layers` instead of `s32`: a copy of the argument made after its first use (`andi $v0,$a0,1; move $v1,$a0`).
- `*p++ = 0` and `*p = 0; p++` differ; a short clearing loop with no extra register is the second one in a `for`.
- `if (c) n = 1; else n = 0;` and `n = 0; if (c) n = 1;` differ.
- A function that sets only `$a2`/`$a3` before a call passes its own first arguments on.
- `for (;;) { if (end) break; ... }` keeps its test at the top and jumps back with `b`; `while` moves it to the bottom.
- A counter of type `u16` shows as `andi 0xffff` after each step.
- `fixed_mul` and `fixed_div_unsigned` were written in assembly.

## Found while doing the main program

- **Reading a field twice** (`info->hp` in two places) leaves register copies (`move`) that a local variable does not.
- `x -= y` on a `u16` gives `subu`; `x = x - y` gives `sub`. `x |= f()` and `x = x | f()` differ too.
- `a = b = 0xffff` through a second variable explains odd `ori`/`andi 0xffff` pairs, even if the second one is unused.
- `(s16)` on a variable that is an `s16` already leaves a visible copy.
- `info = f(a); info->x = 200;` and `f(a)->x = 200;` differ in when the 200 is loaded.
- `switch` tests its cases from the last one written to the first; an `if`/`else if` tests in the order written.
- A pointer to a fixed address (`(T *)0x8010b810`) is folded into every access. It stays in a register only if the
  variable is assigned twice, for example an address and then `+= offset`.
- A fixed address written as a number and an `extern` variable at that address are scheduled differently (`save.c`).
- `volatile`: no stores moved into a branch's delay slot, and the value is read again each time. The play time and the
  words at 0x8010b800 that the programs leave for each other are volatile.
- A tail call needs no frame: three-instruction functions that load `$a2`/`$a3` and jump are ordinary calls.
- Chains and pointers: `p[0] = 0; p[1] = 0;` and `*p++ = 0; *p++ = 0;` differ.
- A function that never uses `$v0` for its own work may be one that returns something, even without a `return`.
- Unused local arrays still count in the size of the stack frame.
- **The compiler carries something over from the function before.** The same function can match or not depending on what
  was compiled just before it. Moving it within the file is a real fix (`gauge_draw_level`, `draw_set_corner`,
  `item_find_player_touching`), and trying variants in one long file can mislead: always check the real source file.
- Structures are copied word by word only if they hold a word; one of halfwords is copied halfword by halfword.
- `HI16`/`LO16` pairs carry their addend together (`tools/link.py`).
- Jump tables are unlisted data: `link.py` finds where each one belongs from the original instructions and compares it.

## Loops, copies and types (found with the player, the sounds and the text)

- **An index as `u32` stops a loop from being rewritten.** With `list[n]` and a `u16 n` the compiler keeps a second
  counter that goes up by the size of an entry. If the original multiplies again each time round (`sll`, `addu`), write
  `list[(u32)n]`.
- **`int` and `long` are different types to the compiler** although both have 32 bits. A copy of an `int` in another `int`
  disappears; a copy in a `long` stays. So does a cast in the middle of an expression. (`s32` is `int` here.)
- **One variable has one register for its whole life.** The same register for unrelated values means that the original used
  one variable twice, very often a parameter: `torturer_revolution` goes on with `user` for every enemy it looks at.
- Two variables of different types that never live at the same time can share a register too.
- **Global variables are often members of a structure.** Reading `g_progress.region` twice loads it twice, where a plain
  global is loaded once (`player_die`).
- Loads and stores past a call in caller-saved registers (`$t0`, `$t1`): the callee stands earlier in the same file.
- Variables kept on the stack get their places in the order in which they are declared.
- `if ((x = f()) != 0)`, `x = f(); if (x)` and `x = found = f(); if (found)` all differ.
- `a <= b` and `b >= a` load in a different order. `(y << 6) + x` and `y * 64 + x` add in a different order.
- `c ? 0 : x` leaves a copy and a branch that an `if` does not.
- `a = b = c = -1` goes through a register copy; three separate assignments of -1 do too, but in another order.
- The type of a parameter shows in the caller (`andi 0xffff`, `sll`/`sra`) and nowhere in the function itself. A search that
  tries types at random can therefore find "matches" with impossible ones. Check the callers before keeping a type.

## Found with the floors, the pictures and the layers

- **A small parameter leaves a second copy in loops.** `list[n].field` in a loop with a `u16` or `s16` parameter `n`
  gives an extra `addu` (a copy of the parameter) before the loop; with `s32` there is none. The callers look the same.
- `((u8 *)&g_state.member)[n]` in a loop moves the address out of the loop; the index on a plain global array does not.
- After a store through a structure, another member of the same structure is read again; a separate global is not.
- `while (++p < end)` computes the next address in a second register and copies it; `p++; ... while (p < end)` does not.
- The same address for two pointer variables: `b = (T *)a` disappears, writing the expression twice keeps both.
- `switch` compares in the reverse order of its cases. A chain of `if ((x & 0x38) == 0) ... else if ((x & 0x38) == 8)`
  leaves a copy of the value (`addu v1,v0,zero`), a variable for it does not.
- A chain of `if` that gives a small variable one constant after another keeps `li`, `sll`, `sra` for each.
- `n = 0` for a small variable gives `sll`/`sra` of zero only when the zero comes through another variable (`a = b = 0`).
- Parameters used as variables: `view = view >> 8` instead of a new one saves a register (`direction_within`).
- What stands before a function in its file matters: with the callee above it, values stay in `$t` and `$a` registers
  across the call. If the original saves everything in `$s` registers, the callee must come later or be in another file.
- Two arrays of pointers to primitives next to each other (`POLY_GT4 *` and `POLY_FT4 *` on the same place) are normal; the
  original even mixes them up once (`quad_draw`).

## Found with the enemy scripts and the memory card menu

- **Loops whose constants stay inside** (addresses built again every time round): the loop's body contains another loop that
  runs once: `do { while (1) { ...; break; } } while (++p < end);`. It may be the trace of a macro or an inlined function,
  but it is what gives the original's code (`actor_next_reached`, `map_write`, `map_fill`, `map_room_show`). Where it stands
  decides which parts are left alone, and `for (;;)` and `while (1)` can differ.
- **How an endless loop is written changes the registers**: `for (;;)` and `while (1)` give the same instructions, but
  values used in a `while (1)` loop count for more when registers are handed out (`actor_run_script`).
- `if (c) { ...; goto next; } else switch (x) {...}`, the same without `else`, and the same with `continue` before the `}`
  give the same instructions but remember values differently: without `else` or `continue` a value is copied again.
- **A jump over nothing (`b` to the next instruction + `nop`)** is an `else` whose only instruction was moved up into a delay
  slot: write `if (a) {...} else { x = y; }`, not `x = y; if (a) {...}` (`attack_effects`, `bag_pick_unknown`).
- `T x = f();` at the top and `T x; ... x = f();` differ in the order of the loads. Try the assignments in every order.
- One variable used for two things again: `measured` in `actor_run_script` is a distance in one case and a word from memory
  in another. Two variables swap `$v0` and `$v1`.
- `x = f(); switch (x)` with a global `x` stores and loads it again; `switch (x = f())` does not.
- A value that is stored in a global and at once loaded again: the global is `volatile` (`g_loaded_to`).
- `x = (tile >> 5)` used twice without a variable leaves a copy (`addu a0,v0,zero`); with a variable there is none.
- A wrong parameter in a prototype shows in the caller's registers: `room_mark_seen` matched when `map_square_show` had
  three parameters and not four.
- The processor for 3D sums (GTE) is used through CodeWarrior's built-in functions (`__I_ctc2`, `__I_lwc2`, ...): see
  `include/sdk/gte.h`. Those functions are ordinary C, not assembly.

## Found with GAME.BIN

- **A wrapper that runs once** (`for (;;) { ...; break; }`) inside a loop keeps addresses from being moved out of it and
  indexes from becoming running pointers (`screen_clear`, `items_sort`).
- **One variable for unrelated things** is the rule here. Look which values share a register on the disc and give them one
  variable: a level and then a bonus (`item_make`), a count and then a loop counter (`bag_steal`), a parameter as the
  running pointer of a loop (`bag_add`).
- `x += y` with a `u32` gives `addu`, with an `s32` gives `add`; the same for pointers: `door = doors + n` gives `addu`.
  `(y << 3) + x` and `y * 8 + x` differ in the order of the operands.
- A `u16` parameter that is used several times leaves a copy (`addu`). No copy = the parameter is `s32`; a copy = `u16`.
- **Conversions of `s16` arguments are done by the caller.** If `sll`/`sra` before a call is missing, the parameter is
  `s16` and the value came as one already; if the caller has them and the function does not, that is normal.
- Loop counters: `u16 n;` declared before the other variable gives the counter the higher register in most effects.
- `if (++p->x == 3)` compares the value before it is stored; `p->x++; if (p->x == 3)` reads it again.
- `if (x) { big = 0x100; } else { big = 0; }` with nothing between leaves a jump over nothing; so does `? :`.
- **Reading a member again although nothing changed it**: `if (*(s32 *)&self->picture == 6)` before a later
  `self->picture`. In the original, the two probably had different types (a union). (`flame`, `light`, `cloud_rise`)
- `a.x = a.y = a.z = v` stores z first. The order of the stores on the disc shows how the line was written.
- Chains of `if`/`else if` test in the order of the source and copy the value; `switch` tests in the reverse order of its
  cases, and the bodies stand in the order of the source.
- `for (n = 0; ...; n++) f(table[first], number + n)`: two running values (`table[first]`, `number`) that the compiler
  turned into pointers mean two `u16` variables with `++`, not one pointer (`howl_ring`).
- `self->word[n + 4]` and `self->up[n]` are the same place but not the same instructions (`bubbles`, `fires`).
- Room for a local variable that is never used stays when its address is taken (`(void)&unused;`).
- The memory of the processor at `0x1f800000` is a normal `extern` structure (each access loads the address again).
- `return other(a, b);` as the only line gives a plain jump (`beats_start`).
- Static functions in a header (`bag_item.h`): the callee has to stand earlier in the same file for values to be kept in
  `$t`/`$a` registers across the call.
- Structures of the effects: 0x5c to 0x7b of a big effect are free for each effect to use; `EFFECT` in `include/effect.h`.

## Found with the 3D library

- **The order of functions in a file matters.** The compiler knows which registers a function that it has already
  compiled uses, so callers keep values in `t0` and up across a call (`job_run` and `color_add_r`). A function can also
  match only when some other one that uses the same variables stands before it (`part_draw` needs `frame_bend`,
  `light_table_build` needs `scene_begin`). The very first function of a file gets a different start.
- The order on the disc is not always the order in the source: `color_add_*` stand after `job_run` but were compiled first.
- The order in which a function declares its variables decides who gets which register, also between unrelated ones. When
  only registers differ, trying many orders pays off.
- One variable used for unrelated things (`most` in `job_run`) shows as one unusual register in unrelated places.
- Addresses of `v[1]`, `v[2]` kept in registers or on the stack through a loop while `v[0]` is not: an array, not
  separate variables.
- `sw` and at once `lw` of the same place on the stack: a structure or union that was assigned as a whole, or `*(T *)&x`.
- `subu` = unsigned or pointer subtraction, `sub`/`addi` = signed; `((u32)a - (u32)b) / n`.
- Bytes of a word read from the stack in order `a` then `b`, stored in the reverse registers: `((u8 *)&b)[n]`, not a union.
- Fixed addresses such as the fast memory at `0x1f800000` must be `extern` symbols; as constants the compiler shares the `lui`.
- `if ((p = f()))` instead of `p = f(); if (p)` changes the branch from the variable to the result.
- Tables: compiled with `-sdata 0`, in the order of the disc; the first one of each file needs its address in the symbol
  list, the others follow. All-zero tables stay data when they are written out (`= {0}`).

## Found with the enemies

- `s32 x = 5;` and `s32 x; x = 5;` give the variable another priority for registers (`reaper_claw_hit`, `ice_pieces_make`).
- `size.x = size.y = size.z = n;` stores z, y, x; three assignments of 0 in a row store x, y, z.
- `addi` or `addiu` on a value from memory says whether it is signed. Random numbers are unsigned: a signed `add` after them
  means that the sum went through an `s32` variable first.
- A table of which `[n]`, `[n + 1]` and `[n + 2]` each have their own `lui`: a structure of arrays (`g_lightning_steps`).
- One local for "nobody yet" and the one found: `target = first_within(self, target, ...)` in a `do` loop (`power_beam`).
- Two fields of a byte in a `union` with another byte need a `struct` around them: a union takes at least two bytes.
- `target = (T *)(u32)my->target;` keeps a copy in a second register where a plain assignment does not (`lovers_chase`).
- `ori`/`andi 0xffff` on a counter that only exists as `u16` inside an `s32`: `n = (n + 1) & 7 & 0xffff` (`lovers_embrace`).
- Code full of `nop` behind every call and with `jr ra` before the stack is put back: `-O0` (`TRAIN.BIN`).
- A function given the second argument only, with `$v1` instead of `$v0` for its own work: it returns something.
- A function whose argument is kept on the stack from the start has its address taken somewhere (`tower_attack`).

## Found with the floor files

- **`if ((id = info->id) == 5)` and `id = info->id; if (id == 5)` are different**: only the first copies the value to a second register
  in the empty place after the branch (`addu $v1,$v0,$zero`). The same with `else if`, `while` and `if ((p = f()))`.
- **Work in `$v1` or `$a0` where `$v0` is free: the function was declared without `void`** (it returns something, but no value is given). Found in dozens of
  short functions.
- `return 0;` inside and `return 1;` at the end, not a variable that is returned: the disc then has a jump over each answer.
- `--p->wait == 0` keeps the new value and cuts it (`andi`); `p->wait--; if (p->wait == 0)` reads it again; `x = p->wait - 1; p->wait = x;`
  is neither.
- `if (on) { n = 1; } else { n = 0; }` leaves a jump over nothing; `n = 0; if (on) n = 1;` does not.
- `do { } while (++p < &list[30]);` computes the next address before the comparison. The end is best written as a place in the same list.
- A word of a structure through a cast, `*(u8 *)((u8 *)self + 0x48)`, makes the compiler keep the address of the word in a register when it is used often;
  a field of a structure does not. Hence `Own` in the files of `src/floor/`.
- A structure inside a union, or a union of bytes, is put at a multiple of four: lay out one structure for each size instead.
- `(u8 *)0x801b6800 + n` puts the constant together around the other argument; `n + 0x801b6800` does not.
- `x = y = z = 0x1000` stores z first.
- `a < b` loads a first; `b > a` loads b first.
- `sum = f(self); sum += 4;` against `sum = f(self) + 4;`: the first keeps one register, the second takes another.
- Local arrays with fixed indexes stay in memory, single variables and `Vec3` go into registers.
- A function that ends in a jump to the next one: `self->update = next; next(self);`.
- What a function called earlier in the same file leaves alone, the caller keeps in `$t0` and up. If the disc uses `$s0` there, the two were in different
  files (`collector_picture`).

## Found while finishing the enemies

- **Code that came earlier changes code that comes later.** Once the compiler has seen a long stretch without a branch (some sixteen
  statements), it arranges everything after it a little differently. In the original every floor was one big source file; `include/before.h`
  stands in for what came before. It made fifteen functions exact at once.
- **A thing inside something bigger is treated differently from a thing of its own.** The address of `models[1]` is kept in a register
  through a loop or a call, the address of a single `model` is made anew each time. The same with the end of a list: `&g_small_effects[30]`,
  not the name of what follows it.
- **The fields of one structure are read again after a write to another field; separate variables are not.** What a scene keeps at `0x800c6ab0`
  is one structure (`g_work` in `archangel.c`, `bf12_1.c`, `bf14.c`), used differently by each scene.
- `x += -(x / 7)` gives `neg` and `add`; `x -= x / 7` gives `sub`.
- `if (++self->n == 9)` compares the new value; `n = self->n + 1; self->n = n; if (n == 9)` takes another register.
- `size.x = size.y = size.z += 0xb33` is one statement in the original; written as three the registers differ.
- An angle worked out in steps wants an `s32` variable that is cut only where it is used: `(s16)way`.
- `while (n) { }` with `n` never changed inside turns into an endless loop with its test left out (`fool_part_b`; probably a forgotten `n--`).
- Signed or not decides between `add` and `addu`, and the type of the field also decides which of two values is loaded first.
- The order in which local variables are declared decides their places on the stack and, between equals, their registers.
- `*to++ = *from++` with both as `u8 *` gives the odd double copy of each pointer in `MOVIE.BIN`.

## Found with the floors' own events and the film

- **A constant address kept in a register.** `ScoreFile *p = SCORES; p->mono` works out every address by itself. The original sets such a
  pointer in two steps, and then it stays in a register: `ScoreFile *p = SHARED; p = (ScoreFile *)((u8 *)p + SCORES_AT);` (`include/saves.h`).
  When only the address of a field is passed on, one step is right, and the constant moves out of the loop.
- **Counters that only the compiler made.** A draft with `x += 0x18` next to `column++` was usually `column * 0x18 + 0x1a` in the original.
  Written out in full it becomes the same counter; written as a counter it becomes something else.
- **Parameters.** A `u16` or `u8` parameter is not cut on entry but by the caller, and only when what is passed is wider. So
  `andi a1,x,0xffff` before a call shows the type of the parameter, and no `andi` shows that both have the same type. Changing a `u16` parameter
  inside the function gives it a second register.
- `MOVIE` was made from several source files; we use five: `movie_start.c`, `movie.c` (the menus, the name and the drawing), `movie_buttons.c`, `movie_film.c` (the player
  of the films and the memory card screen) and `movie_main.c`. Inside one file callers keep values in `$t0` and up, because the compiler
  knows what the functions before them use. Where a caller treats a parameter differently from the function itself, a file border lies between
  them: each file had its own idea of the type (`colors_to_vram`, `film_show`, `image_draw`, `color_draw`).
- What other programs read as well is `volatile` (`g_mode` and the words around it).
- A function that ends in `j` to another one hands over: `void a(Actor *self) { b(self, 0x20); }`. Our list had counted three such pairs as one.
- `if (c) n = 1; else n = 0;` and `c ? 1 : 0` differ; so do `new = f(); made = new; if (new)` and `if ((made = f()) != 0)`.
- `while (1) { if (p == 0) break; ... }` keeps the test on top; `while (p)` puts it at the end.
- `*(s32 *)&p->n < 8` followed by `p->n` reads the word twice.
- `lzss_unpack` unpacks files with Haruhiko Okumura's well-known LZSS code, with a window of 1,024 bytes. Laid out like the published program it matched.

## Found with the film player

- **The order in which arguments are worked out depends on the types of the parameters.** Arguments that must be cut to 16 bits come in another order
  than whole words. If a call has the right instructions in the wrong order, look at the types in the prototype first (`image_load`, `image_draw`).
- **A variable that is set only once disappears** into the place where it is used; set twice, it stays, and its value is worked out before the other
  arguments (`text` in `options_draw`).
- **Places in lists.** `p += n` adds with `add`, `p + n` and `&p[n]` with `addu`. `to = (s32 *)(line + n * 4); line = (s32)to;` keeps `line` as a whole number;
  often that is simply the parameter itself, used again (`letter_put`).
- `x = c ? 0 : 1` with `x` itself in the condition gives a second register for the old value; reading it into a variable first does not.
- `a = 1; b = 1;` and `b = a = 1;` differ when one is in a structure. A chain of `u16` ends in `andi v0,zero,0xffff`.
- A list inside a structure: name the structure itself in `extern`, not an address with a cast. Only then is the place of the field added to the
  address beforehand (`FILM.place[n].w`).
- `switch (x = f())` reuses what `f` returned; `x = f(); switch (x)` reads `x` again.
- The film player (`images_load_tim` to `film_next_data`) follows the example program that came with Sony's library. Knowing that solved its last functions.

## Found with the menu screens

- **Casts that do nothing still count.** The compiler works out equal expressions once and keeps the result, but only when it sees them as equal.
  `(long)x` and `x` give the same value and are different expressions to it. So where the original has a copy that seems useless
  (`addu v0,v1,zero`), one of the places probably had another type: through a macro, a cast or another prototype. What solved real functions:
  - `if (p->n) { if (*(s32 *)&p->n > 0) p->n -= k; }`: read once, and copied for the second test (`haiki`, `rev_snow`, `justice_effect_c`).
  - `text += (long)x + (long)y * 18;` next to a plain `x * 16` (`name_screen`, the last of the ten big menu screens).
  - `*(volatile s32 *)&p->n` where the word is really read twice (`bf15_feather`).
  Only casts of the **same size** or harmless ones are allowed. `*(s32 *)&byte` can look nearer and is simply wrong.
- `x << 4` and `x * 16` are different too: they come out in another order and other registers.
- **Prototypes again.** The floor files saw `text_clear` with `u16` parameters, although the function itself has `s32` (`FLOOR_TEXT` in `main.h`).
- **Order of the functions in a file.** The compiler knows what functions defined further up do with `$v1` and `$t0`, and keeps values there across the
  call. A small helper can therefore have to stand before a function with a lower address (`half_get_bit`, `half_flip_bit`).
- Two pointers into the shared memory: the one used later is set first, the one passed to the call second.
- `if (a) ...; if (b) ...` and `if (a) ... else if (b) ...` can differ in nothing but the target of one jump. Compare the jump targets as well.
- Small tables on the stack are copied as a structure in the block that uses them (`Pair marks = *(Pair *)&table;`).
- `self->n++` adds with `addiu`, `self->n + 1` with `addi`.

## Found with the last near misses

- **What the compiler knows of a function decides registers, and that shows where the original's files ended.** Hiding or showing the body of a called
  function made these exact: `buttons_draw` (the text functions must be unknown: `movie_buttons.c` is a file of its own), `film_choose` (it must be known that
  `do_nothing` does nothing), `item_pick_kind` (`item_info` must be unknown, although others in the file need it). `chips` became exact when the general
  helpers from `random_bits` on moved to `effects.c`, and `effects.c` no longer needs `before.h` since.
- `if (a >= b) return;` against `if (a < b) { ... }` around the rest of a loop: the jump goes to another place (`rooms_add_things`).
- `bit = 1; n--; bit <<= n; return bit;` is not `return 1 << n` (`item_kind_bit`).
- `x = f() | A; g(x);` with the variable itself changed (`x |= A;`) against `g(x | A)` (`brand_burn`).
- `*(table + 11)` against `table[11]` (`bone_home_begin`), `n * 64` against `n << 6` (`room_put_models`), and a value held in a variable of its own
  between two pointers (`clut_load`).
- `(long)` once more: `(long)g_player.flags & g_states_ending` (`states_end_step`).
- Tests of a `switch` come out in the opposite order of the source. `for (;;)` and `while (1)` differ in where `continue` jumps to (`card_wait`).
- `u8 bit = 1; bit <<= by;`, and `if (x == sum) return 0; return 1;` with the sum in a variable: the shapes of the memory card's checks.
- `pmt.py` (among the scripts) tries thousands of small rewrites of one function and goes on from the nearest; `know.py` hides called functions one at a
  time; `cut.py` tries where a file may have begun. What `pmt.py` finds is only a hint: the source is then written by hand, and must still make sense.

More, from the round after it:

- Wrong types of a function's own parameters and result leave one or two odd spots that no rewriting solves: `list_move(u16 *place, u16 how)`,
  `layer_build` (`s32`, although it returns nothing), `parasite_takes` (gives a `u16`). The other way round, a `void` function may use `$v0` for a
  variable, one with a result may not (`glyphs_unpack`).
- The original's files did not agree on the prototypes. `actor_set_speed` takes its angle as `s32` in `collide.c` and `bones.c`, `actor_put_on_square` its
  square in `item.c` and `fool.c`. A missing prototype means `int` arguments: `actor_send_to_room` in `item.c` (`torturer_flight`).
- `a = b = c = x` decides which copy is stored first. So does the order of `a + b` for the registers.
- Something worked out twice in the original stays so when it is written out twice; put in a variable it does not (`map_draw`).
- The order in which variables get their first value decides their registers. A line that seems to stand in an odd place may have to
  (`ink = color;` after the lines with `dots` in `glyphs_unpack`).
- Dead leftovers such as `at_y = 0xb8 - at_y;` after the last use are the traces of macros.
- When ours is longer than the original, the comparison shows the beginning of the next function at the end. That is no difference.

- A call of Sony's with one argument too many looks like a missing instruction: `InitGeom()` takes nothing (`frames_init`). `args.py` tries that everywhere.
- A copy in the slot behind a branch, while the branch tests the first register: the assignment stands in the condition, `if ((kind = id & 0xff00) == 0xe00)` (`item_bit`).
- An `andi` into a saved register in that slot, needed on one side only: the assignment stands before the `if`, for both sides (`n = *drop; if (*drop == 0xe00)`, `enemy_dying`). The Saturn's code showed it.
- `andi s0,v0,0xffff` behind a call, used as an `s32`: `amount = (u16)random_range(5, 15);` (`player_attack`).
- `kills += killed` loads and adds in other registers than `kills = kills + (u32)killed`; without `(u32)` it is an `add` in place of an `addu`.
- The same constant loaded twice for three fields: `a = b = c = 4;` with `c` a byte (`world_shield_make`).
- A register that seems to be saved for nothing: one variable was used again for something else (in `item_about_draw` one `number` for five things).
- **A copy that seems to do nothing (`sll v0,a1,6; addu a3,v0,zero; add v0,a0,v0`) is the compiler's own memory of an expression that comes again.** So there is no variable: write
  the expression out each time. (`map_square_show`, `sequences_update`: no `volume`, `attack_power`: no copy of the forces.) `devar.py` tries it.
- **A variable is often used again for something else**, and its uses together decide which register it gets: one `number` for five things (`item_about_draw`), the random number and
  then the id (`item_unknown_pick`), the result put into the loop counter before `return` (`item_known_bit`: that gives the counter `v0`). `reuse.py` tries all pairs. Mind: it also merges
  what must not be merged; `auto4.py` runs `behave.py` on every step.
- A parameter is changed in place (`id >>= 8; id--;`) more often than copied.
- **Which `t` registers a function uses depends on the functions it calls**, when they stand before it in the file and are exact. So finish the called one first: with
  `item_known_bit` done, `kind_know` was exact by itself.
- The `do { } while` at the end decides whether a value is made in its own register (`item_unknown_pick`).
- Unfinished functions that came nearer by such steps, but read worse and are not proven: `spec/nearer/` among the scripts in `decomp-investigation/main-program`.
- `incond.py` (with `MORE=1` for the second set) tries such small steps on a function by itself and keeps what comes nearer. Run `behave.py` afterwards: two of 40 were not the same any more.
- `(y << 6) + x` and `y * 64 + x` are not the same to the compiler (which of the two is added to the other).

### Causes that are outside the function

- **A wrong declaration of a called function.** `fool_vanish` was right all along; the file declared a function it calls with `s32` where the definition has `u16`. So: one
  declaration for all files, the one of the definition. `oneproto.py` compares and tries them.
- **A wrong type of the function's own parameters.** `text_clear` takes `u16`. The address that seemed to be counted along by hand was then made by the compiler itself.

- **`s32` or `u32` where we had `u16`.** `room_find_other` was right in all its steps, but `room_get` takes a `u32` and it returns one itself; its number is a `u32` with
  `(u16)` at everything that is put into it. `actor_put_on_square` takes an `s32`; the caller that wants 16 bits says so (`fool_vanish`).
- **Some functions were called without their parameters being known** (`trap_flight` calls `room_find_other`): then nothing is cut to 16 bits. `extern u32 room_find_other();`

### More small steps

- **A copy into a variable of another width stays; a copy into one of the same width goes.** So `addu s0,s2,zero` where a `u16` is copied tells that the copy is 32 bits wide
  (`room_find_other`; `flags = how` in `sprite_animate`).
- **The address of an entry worked out as a number** loads the table first and multiplies the index afterwards (`ENTRY` in `include/types.h`: `square_change_colors`,
  `fluid_culture_hit`). `table[n]` does it the other way round. The two casts in it are needed, one is not enough.
- Values worked out step by step in place keep one register: `there -= red; there *= part; there >>= 5;` (`colors_mix`), `bit <<= which` instead of `bit = 1 << which`.
- `moving = square & 0xff` and later `moving = 0`: an index that is used again as the answer (`square_change_colors`).
- A `u16` of its own for `flags & 0xff` (`door_join_same`).
- The order of the declarations decides which register a variable gets when two are equally good (`depth_job_add`).

## Where the original's tables are

- Anything of at most 8 bytes, from every program of the game, is in the main program (`0x800684e0` to `0x80068d8c`), because `$gp` reaches it there: the
  floor files' and `MOVIE.BIN`'s too. So a floor file is not complete without the main program of the same build. In it: `src/main/data_small.c`.
- `const` tables and the jump tables of `switch` come first (`0x8005e454`), then the others in the order of the source files, then the small ones.
- Texts in quotes have no names of their own. `tools/link.py` puts each where the table that holds it points to on the disc.

## Checking by behavior

Functions that are not byte-exact are run next to the disc's own code in an emulator (`behave.py` among the scripts in
`decomp-investigation/main-program`): the same made-up situation for both, then all memory, the result and the calls of Sony's functions are compared. New
situations are made from the values that the code compares with, so that it reaches as much as possible; planted mistakes are found. What to know:

- A difference counts only when it comes again on clean memory; most first ones are remains of the run before.
- Impossible situations differ too (a room at x = 0xfffe, a list of 45,000 entries). Look at the situation before the code.
- "The same" with a quarter of the code reached says little. The number stands next to each result.
- It found what reading had missed: a depth stored in the wrong variable (`scene_set_depth`), and the order in which the damage is divided and
  protected against (`attack_power`).

## Text

Letters are numbers of pictures in `ETC/FONT.BIN` (64 bytes each: four tiles of 8 x 8 with two bits a dot). How bytes make
up a number is explained at `text_next_tile` in `src/main/text.c`. `ETC/ITEM.MSB` is loaded to `0x801c1000`; `TEXT(n)` is a place in it.
The names of the items and messages were read this way from the game's own font.
The whole font is written down as letters now (`texts/font.txt` among the scripts in `decomp-investigation/main-program`); `texts/msg.py 1786` prints the
text at that place of `ETC/ALLMSG.MSB`, the conversations, which are loaded to `0x801b6800`. `N_(0x1786)` at the start of a conversation is that place.

## Found by running the code on a PC

Matching instructions do not show everything. A function can be called without all that it takes, and still match: the value is in its register from
before. On the console that works, on a PC it is lost. There were about 50 such calls; they now say what is meant with `LEFT_OUT(...)` (include/types.h), which
the original compiler does not see. Three functions of Sony's had wrong names (`CompMatrixLV`, `SetLineF3`, `SetDrawTPage`).

## Found while finishing the last ones (2026-12-25)

About thirty functions that several rounds of automatic tries had left over. In nearly all of them the author had used one variable more, or had used one again, than we had:

- **A value of its own for a call.** `length = -((random_bits() & 0x7c000) + 0x4000); angle += 0x400; vector_turn(&way, 0, length, 0, angle, ...)`, not all of it inside the call (`sparks`, `streak`). The same
  variable does this job several times in a function, and sometimes one that had another job before: `at = x + y * w;` (`actor_put_in_room`).
- **Look, then change:** `sine = side[i]; if (sine < 0) { side[i] = -sine; }`, not `side[i]` three times (the `gate_double_update` functions).
- **Two results of one choice** go into a variable of their own: `place = nearest;` ... `place = farthest;` ... (`face_finish_shaded`).
- `found[k] = item; k++;` and `found[k++] = item;` are different things for the compiler: only in the first one the place in the table is counted along (`justice_spoil`).
- `if (a) { ... } else { i = 0; }` leaves a jump over nothing; `i = 0; if (a) { ... }` does not.
- Where a text's address goes into a call, the addition belongs into the call and the number before it: `text = texts.at[n]; text_write_all(font, (u8 *)text + 0x801b6800, ...)`.
- The order in which counters are set to 0 before a loop shows in the code (`wheel_approach`, `coffin_man_give_unknown`); it works together with the order of the declarations, so both have to be tried at once.
- When something is read again although nothing seems to have changed it, both belong to **one structure** (`sagyob`: the notes about the Cursebringer).
- `before.h` was missing in `rooms.c`; that was all that `square_reset_colors` needed.

**`TRAIN.BIN` is done.** With `-O0` the code is the source, line by line; what was wrong were the drafts. Its calls have to have declarations with the right parameters: an angle handed over as `s16` is read
after the other arguments, one without a declaration before them.

## A wrong condition, found by running the behaviour check again (2026-12-28)

`status_update` (the player's states run out) differed from the disc in 38 places. Run side by side with the disc's own code once more, with all the others, it also turned out to
*behave* differently, which the first check had not reached: the beep that warns that the shield or the overcharge is about to end went by `g_shield_time < 50`, where the disc looks at
the shorter of the two times. With the condition right, one more idea made it exact: **the time that is left is kept in the variable that counted the ended effects before** (`ended`),
not in one of its own. A variable used a second time for something else puts both values into one register, and nothing else does.

So: when a function stays apart, run `behave.py` on it again before trying forms. A difference in what it does is the best hint there is. The 48 others were run again too (those the
check can run: all but `parasite_takes`, `picture_shrink`, `room_put_door_marks` and `stest_4f8d0`): no difference.

## How the compiler decides (read from the compiler itself, 2027-01-01)

The last functions were finished by reading `cc_mips_40.dll` and by watching it work: what it merges, in which order it gives out the registers and in which order it arranges the
instructions. Before that, 48 functions had been left over from many rounds of tries; 46 of them are exact now. What was found:

**The steps.** Simplifying the C code (copies, constants, dead code, the same expression twice) → instructions with any number of registers → loads are moved → the same
instruction twice → real registers → order of the instructions → delay slots.

**Copies.** `x = y;` stays in the code when `y` is still used afterwards, or when the variable has another job elsewhere that gets in the way. Otherwise both become one register. The
first step removes a copy before that, unless the types differ (`long` and `s32` are different types for it, and so are a pointer and a number) and it is used more than once, or
it is used inside another loop, one that runs only once included.

**Registers.** Every value has a weight: two for each time it is read, one for each time it is written, times 8 for each loop around it. Values that get in the way of fewer than 25 others are
set aside first, in this order: parameters, what the compiler made itself, then the variables **from the last declared to the first**. Then the ones with the smallest weight for each value that
they get in the way of. Registers are given out in the opposite order, always the lowest free one. So:

- the order of the declarations decides between values that are otherwise equal;
- a variable that got one more job has more weight and more neighbours, and often comes first then. That is the usual reason why a register is a different one all through a function;
- a value in `$v1` although `$v0` looks free: the function returns it, or it has another job;
- when there are not enough registers, the order in which things are saved and restored decides which ones go on the stack (`message_show`).

**Order of the instructions.** First what most others wait for, then the longest way to the end, then the order of the source. Writes into one structure wait for each other, separate
variables do not, and an address written as a number may be anything. So the order shows whether things are one structure (`g_trn00_gear`), separate variables (`g_text_letters`, `g_text_longest`)
or a fixed address (`g_chest_size`).

**What it was, again and again:**

- One variable for two jobs: `what` in `sprite_animate` (the kind, then the time of the picture), `number` in `player_values_update` (the item, then the protection), `item` there for the result of a
  search, `work` in `contact_find`, `result` in `parasite_takes`, `save` in `score_take_out`.
- A pointer of its own before a loop: `sizes = g_sample_sizes[...]` (`sample_play`).
- Step by step instead of all at once: `way = direction_to(...); way *= 16; to = way; way = (way - self->angle) & 0xff0;` (`bone_fly`).
- Everything that moves on stands in the head of the loop: `for (i = 49 - place; i; i--, from--, to--)` (`score_insert`).
- `if (...) { ... } else { bonus = 0; }`, not `bonus = 0;` before it (`item_make`).
- A wrong type of the result: `parasite_takes` returns `s32`, not `u16`.

**More found with the last ones (46 of the 48 are exact now):**

- **Write it again, plainly.** What a machine makes of the instructions (jumps, casts, everything in its own variable) hides the answer. Written the way a person would write it, `fool_choose`,
  `picture_shrink` and `frame_draw_box` were right at once or nearly.
- **Check the declarations of other functions in the file.** A wrong width of a parameter changes the order of the instructions before the call: `image_part_load` in `walk.c` took 8 bits
  for the sizes instead of 16 (`carried_add`), the last parameter of `frame_draw_box` is `u16`. The same with fields: `DrawJob.page` is `u32` (`job_run`).
- **`long` is not `int`.** Both are 32 bits, but values of different types are not joined. The fields of the sound test are `long` (`stest_4f600`, `stest_4f8d0`).
- **Loops that the compiler does not count.** A loop that runs only once, `while (1) { ...; break; }`, takes away the "times 8" of the loops around it, and nothing is moved out of them or kept from one use to
  the next. When all registers of a function go by the plain number of uses, that is what happened: `carried_add`, `trap_vanishing`, `floor_lay_rooms`, `torturer_gathering`. What Sting wrote there is not
  known (perhaps a macro), so the sources have the empty form with a comment.
- **Weight of a piece of code:** a piece that begins with a label takes the weight of the statement before it.
- **`add` or `addu`:** `room = room + n` gives `add`, `room = rooms + n` with two variables gives `addu`.
- **The place on the stack** goes by the order of the declarations as well: the last declared is nearest to `$sp` (`depth_jobs_place`).
- `if ((most = a) > (next_ = next1 = c))`: a value that is stored and compared at once (`BOUNDS` in `faces.c`). A comparison in a variable of its own gives `slt $v0` instead of `slt $at`.
- `nodes++; n++;` and `n++; nodes++;` are different. So is the place of an assignment before or behind an `if` that does not need it.
- One expression written out twice is not the same as a variable: `if (TEST.bank[line] >= 0)` and again `TEST.bank[line]`, `b = to = X` (`options_screen`).

**Left over (2).**

- `sound_play`: `index = number` is a copy of its own on the disc (`$s6`), used only for `g_effect_times[index]`. Ours joins them, everything else is the same. Tried: all types, all places, other jobs for
  the variable, loops that run once (those keep the copy, but then `number * 4` is worked out again as well).
- `room_place`: the disc has in `$a2` first the square of the room, then `x * 8`, then how many squares are left; in `$a3` a copy of `x`, then `y * 8`, then how many rows; in `$t2` first `x`, then `at`. So there
  are probably fewer variables than here. With all three written like that the rest gets worse, so something is still missing.
