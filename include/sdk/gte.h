#ifndef GTE_H
#define GTE_H

/* The few instructions of the geometry processor that the game uses directly, through CodeWarrior's built-in functions:
 * __evaluate puts a value into an argument register, __I_xx is the instruction xx. */

#define GTE_ARG0 -1

/* The rotation part of a matrix into the processor. */
#define gte_SetRotMatrix(m)             \
    __evaluate(GTE_ARG0, (long)(m));    \
    __asm_start();                      \
    __I_lw(12, 0, GTE_ARG0);            \
    __I_lw(13, 4, GTE_ARG0);            \
    __I_ctc2(12, 0);                    \
    __I_ctc2(13, 1);                    \
    __I_lw(12, 8, GTE_ARG0);            \
    __I_lw(13, 12, GTE_ARG0);           \
    __I_lw(14, 16, GTE_ARG0);           \
    __I_ctc2(12, 2);                    \
    __I_ctc2(13, 3);                    \
    __I_ctc2(14, 4);                    \
    __asm_end();

/* A short vector into the processor. */
#define gte_ldv0(v)                     \
    __evaluate(GTE_ARG0, (long)(v));    \
    __asm_start();                      \
    __I_lwc2(0, 0, GTE_ARG0);           \
    __I_lwc2(1, 4, GTE_ARG0);           \
    __asm_end();

/* Turns it. */
#define gte_rtv0()                      \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4a486012);               \
    __asm_end();

/* The result, as three words. */
#define gte_stlvnl(out)                 \
    __evaluate(GTE_ARG0, (long)(out));  \
    __asm_start();                      \
    __I_swc2(25, 0, GTE_ARG0);          \
    __I_swc2(26, 4, GTE_ARG0);          \
    __I_swc2(27, 8, GTE_ARG0);          \
    __asm_end();

/* One column of a matrix into the processor, times its matrix, and out again. */
#define gte_ldclmv(m)                   \
    __evaluate(GTE_ARG0, (long)(m));    \
    __asm_start();                      \
    __I_lhu(12, 0, GTE_ARG0);           \
    __I_lhu(13, 6, GTE_ARG0);           \
    __I_lhu(14, 12, GTE_ARG0);          \
    __I_mtc2(12, 9);                    \
    __I_mtc2(13, 10);                   \
    __I_mtc2(14, 11);                   \
    __asm_end();

#define gte_rtir()                      \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4a49e012);               \
    __asm_end();

#define gte_stclmv(m)                   \
    __evaluate(GTE_ARG0, (long)(m));    \
    __asm_start();                      \
    __I_mfc2(12, 9);                    \
    __I_mfc2(13, 10);                   \
    __I_mfc2(14, 11);                   \
    __I_sh(12, 0, GTE_ARG0);            \
    __I_sh(13, 6, GTE_ARG0);            \
    __I_sh(14, 12, GTE_ARG0);           \
    __asm_end();

/* c = a * b, without the places. */
#define gte_MulMatrix0(a, b, c)         \
    { gte_SetRotMatrix(a);              \
      gte_ldclmv(b);                    \
      gte_rtir();                       \
      gte_stclmv(c);                    \
      gte_ldclmv((char *)(b) + 2);      \
      gte_rtir();                       \
      gte_stclmv((char *)(c) + 2);      \
      gte_ldclmv((char *)(b) + 4);      \
      gte_rtir();                       \
      gte_stclmv((char *)(c) + 4); }

/* What went wrong in the last sum; negative = the point is not on the screen. */
#define gte_stflg(r)                    \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_cfc2(12, 31);                   \
    __I_nop();                          \
    __I_sw(12, 0, GTE_ARG0);            \
    __asm_end();

/* The last three points on the screen, into a POLY_F4. */
#define gte_stsxy3_f4(p)                \
    __evaluate(GTE_ARG0, (long)(p));    \
    __asm_start();                      \
    __I_swc2(12, 8, GTE_ARG0);          \
    __I_swc2(13, 12, GTE_ARG0);         \
    __I_swc2(14, 16, GTE_ARG0);         \
    __asm_end();

/* The same into a POLY_G4, */
#define gte_stsxy3_g4(p)                \
    __evaluate(GTE_ARG0, (long)(p));    \
    __asm_start();                      \
    __I_swc2(12, 8, GTE_ARG0);          \
    __I_swc2(13, 16, GTE_ARG0);         \
    __I_swc2(14, 24, GTE_ARG0);         \
    __asm_end();

/* a POLY_GT4. */
#define gte_stsxy3_gt4(p)               \
    __evaluate(GTE_ARG0, (long)(p));    \
    __asm_start();                      \
    __I_swc2(12, 8, GTE_ARG0);          \
    __I_swc2(13, 20, GTE_ARG0);         \
    __I_swc2(14, 32, GTE_ARG0);         \
    __asm_end();

/* Only the last point. */
#define gte_stsxy(r)                    \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(14, 0, GTE_ARG0);          \
    __asm_end();

/* The last three depths. */
#define gte_stsz3c(r)                   \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(17, 0, GTE_ARG0);          \
    __I_swc2(18, 4, GTE_ARG0);          \
    __I_swc2(19, 8, GTE_ARG0);          \
    __asm_end();

/* Only the last one. */
#define gte_stsz(r)                     \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(19, 0, GTE_ARG0);          \
    __asm_end();

/* A point of the world to the screen. */
#define gte_rtps()                      \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4a180001);               \
    __asm_end();

/* How much of the far color is mixed in. */
#define gte_lddp(r)                     \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_mtc2(GTE_ARG0, 8);              \
    __asm_end();

/* Three words into the processor. */
#define gte_ldlvl(v)                    \
    __evaluate(GTE_ARG0, (long)(v));    \
    __asm_start();                      \
    __I_lwc2(9, 0, GTE_ARG0);           \
    __I_lwc2(10, 4, GTE_ARG0);          \
    __I_lwc2(11, 8, GTE_ARG0);          \
    __asm_end();

/* A color. */
#define gte_ldrgb(c)                    \
    __evaluate(GTE_ARG0, (long)(c));    \
    __asm_start();                      \
    __I_lwc2(6, 0, GTE_ARG0);           \
    __asm_end();

/* Light and color times each other, and the far color mixed in. */
#define gte_dpcl()                      \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4a680029);               \
    __asm_end();

/* The last three colors, into a POLY_G4. */
#define gte_strgb3_g4(p)                \
    __evaluate(GTE_ARG0, (long)(p));    \
    __asm_start();                      \
    __I_swc2(20, 4, GTE_ARG0);          \
    __I_swc2(21, 12, GTE_ARG0);         \
    __I_swc2(22, 20, GTE_ARG0);         \
    __asm_end();

/* Only the last one. */
#define gte_strgb(r)                    \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(22, 0, GTE_ARG0);          \
    __asm_end();

/* The place part of a matrix into the processor. */
#define gte_SetTransMatrix(m)           \
    __evaluate(GTE_ARG0, (long)(m));    \
    __asm_start();                      \
    __I_lw(12, 20, GTE_ARG0);           \
    __I_lw(13, 24, GTE_ARG0);           \
    __I_ctc2(12, 5);                    \
    __I_lw(14, 28, GTE_ARG0);           \
    __I_ctc2(13, 6);                    \
    __I_ctc2(14, 7);                    \
    __asm_end();

/* The colors of the lights. */
#define gte_SetColorMatrix(m)           \
    __evaluate(GTE_ARG0, (long)(m));    \
    __asm_start();                      \
    __I_lw(12, 0, GTE_ARG0);            \
    __I_lw(13, 4, GTE_ARG0);            \
    __I_ctc2(12, 16);                   \
    __I_ctc2(13, 17);                   \
    __I_lw(12, 8, GTE_ARG0);            \
    __I_lw(13, 12, GTE_ARG0);           \
    __I_lw(14, 16, GTE_ARG0);           \
    __I_ctc2(12, 18);                   \
    __I_ctc2(13, 19);                   \
    __I_ctc2(14, 20);                   \
    __asm_end();

/* Three short vectors into the processor. */
#define gte_ldv3(a, b, c)               \
    __evaluate(GTE_ARG0 - 0, (long)(a));\
    __evaluate(GTE_ARG0 - 1, (long)(b));\
    __evaluate(GTE_ARG0 - 2, (long)(c));\
    __asm_start();                      \
    __I_lwc2(0, 0, GTE_ARG0);           \
    __I_lwc2(1, 4, GTE_ARG0);           \
    __I_lwc2(2, 0, GTE_ARG0 - 1);       \
    __I_lwc2(3, 4, GTE_ARG0 - 1);       \
    __I_lwc2(4, 0, GTE_ARG0 - 2);       \
    __I_lwc2(5, 4, GTE_ARG0 - 2);       \
    __asm_end();

/* Three points of the world to the screen. */
#define gte_rtpt()                      \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4a280030);               \
    __asm_end();

/* Which way round the last three points go: negative = it is seen from behind. */
#define gte_nclip()                     \
    __asm_start();                      \
    __I_nop();                          \
    __I_nop();                          \
    __I_word(0x4b400006);               \
    __asm_end();

/* The result of that. */
#define gte_stopz(r)                    \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(24, 0, GTE_ARG0);          \
    __asm_end();

#define gte_strgb3_gt4(p)               \
    __evaluate(GTE_ARG0, (long)(p));    \
    __asm_start();                      \
    __I_swc2(20, 4, GTE_ARG0);          \
    __I_swc2(21, 16, GTE_ARG0);         \
    __I_swc2(22, 28, GTE_ARG0);         \
    __asm_end();

/* The second of the three sums as they are inside. */
#define gte_stmac2(r)                   \
    __evaluate(GTE_ARG0, (long)(r));    \
    __asm_start();                      \
    __I_swc2(26, 0, GTE_ARG0);          \
    __asm_end();

#endif
