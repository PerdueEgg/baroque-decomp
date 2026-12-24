#include "file.h"

/* Loading files from the CD, and unpacking the compressed ones. */

/* Loads a list of files; the entry with id 0xffff ends it. */
void files_load(FileLoad *list) {
    while (list->id != 0xffff) {
        if (list->packed == 1) {
            file_read(list->id, LOAD_BUFFER);
            unpack(LOAD_BUFFER, list->dest);
        } else {
            file_read(list->id, list->dest);
        }
        list++;
    }
}

s32 file_read(u32 id, void *dest) {
    u8 result[8];
    FileInfo *file;
    if (id >= FILE_COUNT) {
        return 0;
    }
    file = &g_file_table[id];
    if (file->size != -1) {
        do {
            file_seek(id, 0);
            while (!CdRead((file->size + 0x7ff) >> 11, dest, 0x80)) {
                CdSync(0, 0);
            }
        } while (CdReadSync(0, result) == -1);
    }
    return file->size;
}

/* The packed format is a list of pieces: 1 to 0x7f = that many bytes as they are; 0x80 and up = copy
 * (n & 0x7f) + 3 bytes from 1 to 256 bytes back (the next byte + 1); 0 = the end. */
s32 unpack(u8 *src, u8 *dest) {
    u8 *start = dest;
    u8 *from;
    u8 n;
    u8 c;
    while ((c = *src) != 0) {
        src++;
        if (c & 0x80) {
            n = (c & 0x7f) + 3;
            from = dest - *src++ - 1;
            do {
                *dest++ = *from++;
            } while (--n);
        } else {
            n = c & 0x7f;
            do {
                *dest++ = *src++;
            } while (--n);
        }
    }
    return (u32)dest - (u32)start;
}

/* Reads a packed file in pieces of 19 sectors and unpacks it as it goes. */
s32 file_read_packed(u32 id, s32 buf, s32 dest) {
    u8 result[8];
    u16 left;
    s32 sectors;
    u32 sector = 0;
    s32 to;
    u32 size;
    FileInfo *file;
    if (id >= FILE_COUNT) {
        return 0;
    }
    file = &g_file_table[id];
    size = file->size;
    sectors = (size + 0x7ff) >> 11;
    if (size != -1) {
        left = 0;
        to = buf;
        for (;;) {
            do {
                file_seek(id, sector);
                if (sectors >= 20) {
                    while (!CdRead(19, (void *)to, 0x80)) {
                        CdSync(0, 0);
                    }
                } else {
                    while (!CdRead(sectors, (void *)to, 0x80)) {
                        CdSync(0, 0);
                    }
                }
            } while (CdReadSync(0, result) == -1);
            if (sectors < 20) {
                break;
            }
            dest += unpack_part((u8 *)buf, (u8 *)dest, &left);
            to = buf;
            sectors -= 19;
            to += left;
            sector += 19;
        }
        unpack((u8 *)buf, (u8 *)dest);
    }
    return file->size;
}

s32 unpack_part(u8 *src, u8 *dest, u16 *left) {
    u8 *rest = LOAD_BUFFER;
    u16 count = 0;
    u8 *end = src + *left + 0x9800;
    s32 used = 0;
    s32 limit = *left + 0x9400;
    u8 *start = dest;
    u8 c, n;
    u8 *from;
    while ((c = *src) != 0) {
        src++;
        used++;
        if (c & 0x80) {
            n = (c & 0x7f) + 3;
            from = dest - *src++ - 1;
            used++;
            do {
                *dest++ = *from++;
            } while (--n);
            if (used > limit && (s32)src % 4 == 0) {
                break;
            }
        } else {
            n = c & 0x7f;
            do {
                *dest++ = *src++;
                used++;
            } while (--n);
            if (used > limit && (s32)src % 4 == 0) {
                break;
            }
        }
    }
    for (;;) {
        if (src >= end) {
            break;
        }
        *rest++ = *src++;
        count++;
    }
    *left = count;
    return (u32)dest - (u32)start;
}

void files_find(void) {
    CdlFILE found;
    s32 i;
    for (i = 0; i < FILE_COUNT; i++) {
        if (!CdSearchFile(&found, g_file_names[i])) {
            g_file_table[i].size = -1;
        } else {
            g_file_table[i].size = found.size;
            g_file_table[i].pos = found.pos;
        }
    }
}

void cd_start(void) {
    u8 param[4];
    while (!CdInit()) {
        CdSync(0, 0);
    }
    param[0] = 0x80;
    CdControlB(CdlSetmode, param, 0);
    VSync(3);
    files_find();
    sound_start(0);
}

s32 file_seek_fast(s32 id, u32 sector) {
    CdlLOC pos;
    FileInfo *file = &g_file_table[id];
    if (file->size != -1) {
        CdIntToPos(CdPosToInt(&file->pos) + sector, &pos);
        while (!CdControlF(CdlSetloc, (u8 *)&pos)) {
            CdSync(0, 0);
        }
    }
    return 0;
}

/* The place of a function in the file can matter: anywhere earlier, the compiler orders this one differently. */
s32 file_seek(s32 id, u32 sector) {
    CdlLOC pos;
    u8 result[8];
    FileInfo *file = &g_file_table[id];
    if (file->size != -1) {
        CdIntToPos(CdPosToInt(&file->pos) + sector, &pos);
        while (!CdControl(CdlSetloc, (u8 *)&pos, result)) {
            CdSync(0, 0);
        }
    }
    return 0;
}
