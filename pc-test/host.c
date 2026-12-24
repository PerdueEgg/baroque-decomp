/* Runs the game's own C, compiled for Windows, inside a copy of the console's memory at the console's addresses. */
#include <windows.h>
#include <stdio.h>
#define _CRT_RAND_DEFINED
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern void floor_make(u16 count);
#define RAM ((u8 *)0x80000000)
/* Sony's rand(); its number is kept in the console's memory. */
int rand(void) { u32 *s = (u32 *)0x800c80bc; *s = *s * 0x41c64e6d + 12345; return *s >> 16 & 0x7fff; }
int fixed_mul(int a, int b) { return (int)((long long)a * b >> 12); }
static u32 crc(u8 *p, u32 n) { u32 c = ~0u; int k; while (n--) { c ^= *p++; for (k = 0; k < 8; k++) c = c >> 1 ^ (0xEDB88320 & -(c & 1)); } return ~c; }
int main(int argc, char **argv) {
    static u8 clean[0x200000]; char line[256], name[128]; u32 rooms, count, seed, fl; FILE *f, *in = fopen(argv[1], "r"), *out = fopen(argv[2], "wb");
    if (!VirtualAlloc((void *)0x80000000, 0x200000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { printf("no memory at 0x80000000: %lu\n", GetLastError()); return 1; }
    while (fgets(line, 256, in)) {
        if (sscanf(line, "%s %x %u %x %x", name, &rooms, &count, &seed, &fl) == 1) { f = fopen(name, "rb"); fread(clean, 1, 0x200000, f); fclose(f); continue; }
        memcpy(RAM, clean, 0x200000);
        *(u32 *)0x8006900c = rooms; *(u32 *)0x80068eac = seed; *(u32 *)0x80068e8c = fl; *(u16 *)0x800bf698 = (u16)atoi(strrchr(line, ' '));
        floor_make(count);
        { u32 *a = (u32 *)RAM, *b = (u32 *)clean, k, n = 0; for (k = 0; k < 0x7c000; k++) n += a[k] != b[k];
          fwrite(&n, 4, 1, out); for (k = 0; k < 0x7c000; k++) if (a[k] != b[k]) { u32 at = k * 4; fwrite(&at, 4, 1, out); fwrite(&a[k], 4, 1, out); } fflush(out); }
        if (argc > 3) { f = fopen(argv[3], "wb"); fwrite(RAM, 1, 0x200000, f); fclose(f); }
    }
    return 0;
}
