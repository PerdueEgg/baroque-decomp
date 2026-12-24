#ifndef SDK_PSX_H
#define SDK_PSX_H

/* The parts of Sony's Runtime Library 4.2 that the game uses. */

#include "types.h"

/* libc */
extern void *memcpy(void *dest, void *src, s32 size);
extern s32 abs(s32 value);
extern s32 rand(void);
extern void srand(s32 seed);

/* libetc */
extern s32 VSync(s32 mode);

/* libcd */
typedef struct { u8 minute, second, sector, track; } CdlLOC;
typedef struct { CdlLOC pos; u32 size; char name[16]; } CdlFILE;

enum { CdlSetloc = 0x02, CdlSetfilter = 0x0d, CdlSetmode = 0x0e, CdlGetlocP = 0x11, CdlPause = 0x09, CdlReadS = 0x1b };
enum { CdlComplete = 2, CdlDiskError = 5 };

extern s32 CdInit(void);
extern s32 CdLastCom(void);
extern s32 CdSync(s32 mode, u8 *result);
extern s32 CdControl(u8 com, u8 *param, u8 *result);
extern s32 CdControlF(u8 com, u8 *param);
extern s32 CdControlB(u8 com, u8 *param, u8 *result);
extern CdlLOC *CdIntToPos(s32 sector, CdlLOC *pos);
extern s32 CdPosToInt(CdlLOC *pos);
extern CdlFILE *CdSearchFile(CdlFILE *file, char *name);
extern s32 CdRead(s32 sectors, void *buf, s32 mode);
extern s32 CdReadSync(s32 mode, u8 *result);

/* libgpu */
extern s32 DrawSync(s32 mode);

/* libsnd, libspu */
extern s16 SsVabOpenHead(void *addr, s16 vab_id);
extern s16 SsVabTransBody(void *addr, s16 vab_id);
extern s16 SsVabTransCompleted(s16 mode);
extern void SsSetMVol(s16 left, s16 right);
extern void SsSetSerialAttr(s8 s_num, s8 attr, s8 mode);
extern void SsSetSerialVol(s16 s_num, s16 left, s16 right);
extern void SsInit(void);
extern s16 SsSepOpen(void *addr, s16 vab_id, s16 count);
extern void SsSepClose(s16 id);
extern void SsSepPlay(s16 id, s16 which, s8 mode, s16 times);
extern void SsSepStop(s16 id, s16 which);
extern void SsSepSetVol(s16 id, s16 which, s16 left, s16 right);
extern s16 SsIsEos(s16 id, s16 which);
extern void SpuSetKey(s32 on_off, u32 voices);
extern s32 SpuGetKeyStatus(u32 voice);
extern void SpuSetVoiceVolume(s32 voice, s16 left, s16 right);
extern s32 SpuMalloc(s32 size);
extern void SpuFree(u32 addr);
extern u32 SpuSetTransferStartAddr(u32 addr);
extern u32 SpuWrite(void *from, u32 size);
extern s32 SpuIsTransferCompleted(s32 mode);
typedef struct { s16 left, right; } SpuVolume;
typedef struct {
    u32 voice, mask;
    SpuVolume volume, volmode, volumex;
    u16 pitch, note, sample_note;
    s16 envx;
    u32 addr, loop_addr;
    s32 a_mode, s_mode, r_mode;
    u16 ar, dr, sr, rr, sl;
    u16 adsr1, adsr2;
} SpuVoiceAttr;
extern void SpuSetVoiceAttr(SpuVoiceAttr *attr);
extern void SpuSetKeyOnWithAttr(SpuVoiceAttr *attr);

typedef struct { s16 x, y, w, h; } RECT;

typedef struct { u32 tag; u32 code[15]; } DR_ENV;               /* 0x40 bytes: a DRAWENV as a primitive */
typedef struct {
    RECT clip;                  /* what may be drawn on */
    s16 offset[2];              /* 0x08 */
    RECT window;                /* 0x0c: the texture window */
    u16 page;                   /* 0x14 */
    u8 dither, draw_shown, clear;       /* 0x16 */
    u8 r, g, b;
    u32 rest[16];
} DRAWENV;                      /* 0x5c bytes */
typedef struct { RECT shown, screen; u8 interlaced, rgb24, pad0, pad1; } DISPENV;       /* 0x14 bytes */

extern void ResetGraph(s32 mode);
extern void SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
extern void SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern void PutDrawEnv(DRAWENV *env);
extern void PutDispEnv(DISPENV *env);
extern void SetDrawEnv(DR_ENV *to, DRAWENV *env);
extern void ClearImage(RECT *area, u8 r, u8 g, u8 b);
extern void LoadImage(RECT *area, void *data);
extern void AddPrim(void *order, void *primitive);
extern void DrawOTag(u32 *order);
extern void InitGeom();
extern s32 rsin(s32 angle);
extern s32 rcos(s32 angle);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } POLY_F4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } SPRT;
typedef struct CVECTOR { u8 r, g, b, code; } CVECTOR;
typedef struct { u32 tag; u32 code[1]; } DR_MODE;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, w, h; } TILE;
extern void SetPolyF4(POLY_F4 *p);
extern void SetPolyG4(POLY_G4 *p);
extern void SetPolyGT4(POLY_GT4 *p);
extern void SetPolyFT4(POLY_FT4 *p);
#define setlen(p, len) (((u8 *)(p))[3] = (u8)(len))
typedef struct { unsigned addr : 24; unsigned len : 8; } P_TAG;
#define setaddr(p, a) (((P_TAG *)(p))->addr = (u32)(a))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define setcode(p, code) (((u8 *)(p))[7] = (u8)(code))
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2c)
#define setSprt8(p) setlen(p, 3), setcode(p, 0x74)
#define setSprt16(p) setlen(p, 3), setcode(p, 0x7c)
#define setRGB0(p, r, g, b) (p)->r0 = r, (p)->g0 = g, (p)->b0 = b
#define setXY0(p, x, y) (p)->x0 = (x), (p)->y0 = (y)
#define setUV4(p, _u0, _v0, _u1, _v1, _u2, _v2, _u3, _v3)            \
    (p)->u0 = (_u0), (p)->v0 = (_v0),                               \
    (p)->u1 = (_u1), (p)->v1 = (_v1),                               \
    (p)->u2 = (_u2), (p)->v2 = (_v2),                               \
    (p)->u3 = (_u3), (p)->v3 = (_v3)
#define setUV0(p, _u0, _v0) (p)->u0 = (_u0), (p)->v0 = (_v0)
#define setUVWH(p, _u0, _v0, _w, _h)                                \
    (p)->u0 = (_u0), (p)->v0 = (_v0),                               \
    (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0),                        \
    (p)->u2 = (_u0), (p)->v2 = (_v0) + (_h),                        \
    (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)
#define setDrawPage(p, page) setlen(p, 1), ((u32 *)(p))[1] = 0xe1000000 | ((page) & 0x9ff)
extern void SetSemiTrans(void *p, s32 on);
extern void SetDrawTPage(DR_MODE *p, s32 on_shown, s32 dither, u16 tpage);
extern u16 GetTPage(s32 mode, s32 blend, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

#endif
