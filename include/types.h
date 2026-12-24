#ifndef TYPES_H
#define TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

/* Entry n of a table, with the address worked out as a number; the entries are 1 << shift bytes long. */
#define ENTRY(type, table, n, shift) ((type *)(((n) << (shift)) + (u32)(s32)(table)))

#endif
