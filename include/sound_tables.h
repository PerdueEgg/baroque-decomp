#ifndef SOUND_TABLES_H
#define SOUND_TABLES_H

#include "types.h"

typedef struct { u8 place, piece, which, priority; } Effect;
typedef struct { u8 priority, voice; } Sample;
typedef struct { u16 file; Sample *list; } BankFile;
typedef struct { u8 file, channel; } CdTrack;

/* What is heard in a room of its own; the floor's list says which. */
typedef struct {
    u16 x1, z1, x2, z2;         /* 0x00: from the room's corner; the sound comes from the nearest point of this line */
    u16 sound;                  /* 0x08 */
    u16 fall;                   /* 0x0a: how fast it fades with the distance; bit 15 = only if ... */
} RoomSound;

#endif
