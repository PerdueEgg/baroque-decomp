#ifndef TYPES_H
#define TYPES_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

/* Some calls leave out what the function takes: the value is still in its register on the console. A PC has to be given it (PORT is set by the port's
 * build); the original compiler sees nothing here. */
#ifdef PORT
#define LEFT_OUT(a) a
#define LEFT_OUT_2(a, b) a, b
#else
#define LEFT_OUT(a)
#define LEFT_OUT_2(a, b)
#endif

/* Entry n of a table, with the address worked out as a number; the entries are 1 << shift bytes long. */
#define ENTRY(type, table, n, shift) ((type *)(((n) << (shift)) + (u32)(s32)(table)))

#endif
