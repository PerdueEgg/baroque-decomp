# Rules for the code

The code has to give the same bytes and be a source that a person can read. These rules were gone through with the standards of another decompilation project
(https://f4decomp.com/standards) at hand. `python tools/style.py` counts what breaks them, `-v` shows the places.

## Kept

- A function counts as finished only when it is byte-exact inside its real file, built with all the others. `tools/build.py` checks that.
- No assembly in place of C. The exceptions are the console's own instructions (the geometry chip), which Sony gives as macros too.
- One name, one meaning. Names from the original program are listed in `docs/original-names.md`, official English names in `docs/official-names.md`; the rest are ours.
- Nothing of the disc is in the source: no program files, pictures, sounds or conversations.
- An unfinished function does the right thing and reads well. A form that is nearer to the bytes but reads worse stays out.

## Aimed at, with the count of 24 December 2026

| What | Places |
|---|---|
| Functions that two files declare differently (48 before) | 20 |
| Code that is only there for the compiler (`before.h`) | 3 |
| `do { } while (0)` outside a macro | 2 |
| `volatile` on a use | 6 |
| Casts to `(long)` that change nothing | 21 |
| A field read through a cast pointer | 149 |
| A numbered place in a structure | 40 |
| `goto` | 53 |
| Names without a meaning | 23 |

`TRAIN.BIN` and `STEST.BIN` are not counted: the finished game never runs them. Not every place is wrong: the original may well have had a `goto`. But each is
one to look at again, and a wrong shared declaration can be the very reason why a function does not match (`docs/compiler-notes.md`).

## Not taken over

- Checking against a second program made from the same source: there is only one PlayStation release. The Saturn version is a different program; it is used
  to understand the code (`docs/saturn.md`), and `behave.py` runs unfinished functions next to the disc's own code.
- Rules about libraries of others that came as source: Sony's library is only named here, not rewritten.
