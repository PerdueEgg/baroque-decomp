#ifndef MAIN_TABLES_H
#define MAIN_TABLES_H

#include "types.h"

/* The shapes of tables in src/main/data_main.c and data_card.c. */

typedef struct { s32 at; u8 width, height, clut, unused_07; } PicturePart;      /* clut: bit 7 = has a place of its own */

/* Pictures of a file: where its colors are, how many color tables, and the pictures. */
typedef struct { s32 cluts; u16 clut_count; struct FloorImage *images; u16 image_count; } PictureSet;

/* A step of a screen's script. CALL: a function; JUMP to other steps; BRANCH: go on with one of the steps that follow, by
 * the number of the answer; SHOW: the function runs once a frame until the screen is done; STOP: this was the last. */
enum { SCRIPT_CALL, SCRIPT_JUMP, SCRIPT_BRANCH, SCRIPT_SHOW, SCRIPT_STOP };
typedef struct { s32 op; void *arg; } ScriptStep;

/* What a file on the memory card begins with, as the console wants it. */
typedef struct {
    char mark[2];
    u8 kind, blocks;            /* kind: 0x10 + how many pictures */
    u8 title[64];               /* 0x04 */
    u8 unused_44[28];
    u16 colors[16];             /* 0x60 */
    u32 pictures[96];           /* 0x80: up to three of 16 x 16 dots, 4 bits each */
} SaveTitle;

#endif
