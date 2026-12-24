#ifndef FILE_H
#define FILE_H

#include "main.h"
#include "sdk/psx.h"

#define FILE_COUNT 266
#define LOAD_BUFFER ((u8 *)0x801e4800)

typedef struct { CdlLOC pos; u32 size; } FileInfo;   /* size -1: not on the disc */

extern FileInfo g_file_table[FILE_COUNT];
extern char *g_file_names[FILE_COUNT];

extern s32 file_read(u32 id, void *dest);
extern s32 unpack(u8 *src, u8 *dest);
extern s32 unpack_part(u8 *src, u8 *dest, u16 *left);
extern s32 file_seek(s32 id, u32 sector);
extern s32 file_read_packed(u32 id, s32 buf, s32 dest);
extern void files_find(void);
extern void cd_start(void);
extern s32 file_seek_fast(s32 id, u32 sector);

#endif
