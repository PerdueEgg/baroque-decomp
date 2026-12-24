#include "globals.h"
#include "main.h"

/* The names of the files on the disc, and which are loaded when. (file.c, floors.c) */

/* The files on the disc, by number. */
char *g_file_names[266] = {
    /* 000 */ "\\BGM\\XA01.XA;1", "\\BGM\\XA02.XA;1", "\\BGM\\XA03.XA;1", "\\BGM\\XA01.XA;1",
    /* 004 */ "\\BGM\\XA02.XA;1", "\\BGM\\XA03.XA;1", "\\BGM\\XA01.XA;1", "\\BGM\\XA02.XA;1",
    /* 008 */ "\\BGM\\XA03.XA;1", "\\BGM\\XA01.XA;1", "\\BGM\\XA02.XA;1", "\\BGM\\XA03.XA;1",
    /* 00c */ "\\BGM\\XA01.XA;1", "\\BGM\\XA02.XA;1", "\\BGM\\XA03.XA;1", "\\BGM\\XA01.XA;1",
    /* 010 */ "\\BGM\\XA03.XA;1", "\\BGM\\XA03.XA;1", "\\BGM\\XA03.XA;1", "\\BGM\\XA03.XA;1",
    /* 014 */ "\\BGM\\XA03.XA;1", "\\BGM\\XA03.XA;1", "\\ENMY\\BOS.TXD;1", "\\ENMY\\DEATH.TXD;1",
    /* 018 */ "\\ENMY\\DEVIL.TXD;1", "\\ENMY\\EMP.TXD;1", "\\ENMY\\EMPS.TXD;1", "\\ENMY\\FOOL.TXD;1",
    /* 01c */ "\\ENMY\\GURU.TXD;1", "\\ENMY\\HANG.TXD;1", "\\ENMY\\HERMIT.TXD;1", "\\ENMY\\HIERO.TXD;1",
    /* 020 */ "\\ENMY\\JUDG.TXD;1", "\\ENMY\\JUSTICE.TXD;1", "\\ENMY\\KATO.TXD;1", "\\ENMY\\LOVER.TXD;1",
    /* 024 */ "\\ENMY\\MAGIC.TXD;1", "\\ENMY\\MOON.TXD;1", "\\ENMY\\PON.TXD;1", "\\ENMY\\POWER.TXD;1",
    /* 028 */ "\\ENMY\\STAR.TXD;1", "\\ENMY\\SUN.TXD;1", "\\ENMY\\TANK.TXD;1", "\\ENMY\\TEMP.TXD;1",
    /* 02c */ "\\ENMY\\TOWER.TXD;1", "\\ENMY\\WORLD.TXD;1", "\\ETC\\ABBAR.TXD;1", "\\ETC\\AB_MES.MSB;1",
    /* 030 */ "\\ETC\\ALLMSG.MSB;1", "\\ETC\\CHUDAN.BIN;1", "\\ETC\\EFE.TXD;1", "\\ETC\\FONT.BIN;1",
    /* 034 */ "\\ETC\\GAUGE.BIN;1", "\\ETC\\ITEM.MSB;1", "\\ETC\\ITEM.TXD;1", "\\ETC\\ITMWIN.BIN;1",
    /* 038 */ "\\ETC\\PALET.BIN;1", "\\ETC\\TITLE.CNS;1", "\\ETC\\YJB.TXD;1", "\\MAP\\BF01.TXD;1",
    /* 03c */ "\\MAP\\BF02.TXD;1", "\\MAP\\BF03.TXD;1", "\\MAP\\BF04.TXD;1", "\\MAP\\BF05.TXD;1",
    /* 040 */ "\\MAP\\BF06.TXD;1", "\\MAP\\BF06F.TXD;1", "\\MAP\\BF07.TXD;1", "\\MAP\\BF07F.TXD;1",
    /* 044 */ "\\MAP\\BF08.TXD;1", "\\MAP\\BF08F.TXD;1", "\\MAP\\BF09.TXD;1", "\\MAP\\BF0T.TXD;1",
    /* 048 */ "\\MAP\\BF10.TXD;1", "\\MAP\\BF11.TXD;1", "\\MAP\\BF12.TXD;1", "\\MAP\\BF13.TXD;1",
    /* 04c */ "\\MAP\\BF13S.TXD;1", "\\MAP\\GROUND.TXD;1", "\\MAP\\LAB.TXD;1", "\\MAP\\TURO.TXD;1",
    /* 050 */ "\\MOVIE\\DEMO.STR;1", "\\MOVIE\\END.STR;1", "\\MOVIE\\END01A.STR;1", "\\MOVIE\\END01B.STR;1",
    /* 054 */ "\\MOVIE\\END02B1.STR;1", "\\MOVIE\\END02B2.STR;1", "\\MOVIE\\END03A.STR;1", "\\MOVIE\\END03B.STR;1",
    /* 058 */ "\\MOVIE\\END04.STR;1", "\\ETC\\KAO.BIN;1", "\\MOVIE\\MULTILG.STR;1", "\\MOVIE\\OP01.STR;1",
    /* 05c */ "\\MOVIE\\TITLE01.STR;1", "\\MOVIE\\TITLE02.STR;1", "\\NPC\\ALICE.TXD;1", "\\NPC\\BRS.TXD;1",
    /* 060 */ "\\NPC\\COLIEL.TXD;1", "\\NPC\\HAKO.TXD;1", "\\NPC\\IRIZ.TXD;1", "\\NPC\\JQT.TXD;1",
    /* 064 */ "\\NPC\\JUSO.TXD;1", "\\NPC\\KEIB1.TXD;1", "\\NPC\\KEIB2.TXD;1", "\\NPC\\KEN.TXD;1",
    /* 068 */ "\\NPC\\KENT1.TXD;1", "\\NPC\\KOK.TXD;1", "\\NPC\\MUS.TXD;1", "\\NPC\\MUSB.TXD;1",
    /* 06c */ "\\NPC\\SAA.TXD;1", "\\NPC\\SAA1.TXD;1", "\\NPC\\SAB.TXD;1", "\\NPC\\SAT1.TXD;1",
    /* 070 */ "\\NPC\\SAT2.TXD;1", "\\NPC\\TDM.TXD;1", "\\NPC\\TENDO.TXD;1", "\\NPC\\UMA1.TXD;1",
    /* 074 */ "\\NPC\\UMA2.TXD;1", "\\NPC\\UMB1.TXD;1", "\\NPC\\UMB2.TXD;1", "\\NPC\\UMC1.TXD;1",
    /* 078 */ "\\NPC\\UMC2.TXD;1", "\\SEC\\SEA00.VB;1", "\\SEC\\SEA00.VH;1", "\\SEC\\SEC00.VB;1",
    /* 07c */ "\\SEC\\SEC01.VB;1", "\\SEC\\SEC02.VB;1", "\\SEC\\SEC03.VB;1", "\\SEC\\SEC04.VB;1",
    /* 080 */ "\\SEC\\SEC05.VB;1", "\\SEC\\SEC06.VB;1", "\\SEC\\SEC07.VB;1", "\\SEC\\SEC08.VB;1",
    /* 084 */ "\\SEC\\SEC09.VB;1", "\\SEC\\SEC10.VB;1", "\\SEC\\SEC11.VB;1", "\\SEC\\SEC12.VB;1",
    /* 088 */ "\\SEC\\SEC13.VB;1", "\\SEC\\SECFF.VB;1", "\\SEC\\SEESP.VB;1", "\\SEE\\SEE00.VB;1",
    /* 08c */ "\\SEE\\SEE01.VB;1", "\\SEE\\SEE02.VB;1", "\\SEE\\SEE03.VB;1", "\\SEE\\SEE04.VB;1",
    /* 090 */ "\\SEE\\SEE05.VB;1", "\\SEE\\SEE06.VB;1", "\\SEE\\SEE07.VB;1", "\\SEE\\SEE08.VB;1",
    /* 094 */ "\\SEE\\SEE09.VB;1", "\\SEE\\SEE10.VB;1", "\\SEE\\SEE11.VB;1", "\\SEE\\SEE12.VB;1",
    /* 098 */ "\\SEE\\SEE13.VB;1", "\\SEE\\SEE14.VB;1", "\\SEE\\SEE15.VB;1", "\\SEE\\SEE16.VB;1",
    /* 09c */ "\\SEE\\SEE17.VB;1", "\\SEE\\SEE18.VB;1", "\\SEE\\SEE19.VB;1", "\\SEE\\SEE20.VB;1",
    /* 0a0 */ "\\SEE\\SEE21.VB;1", "\\SEQ\\SEPACK.SEP;1", "\\SEQ\\SEPACK.VAB;1", "\\BIN00\\BF01.BIN;1",
    /* 0a4 */ "\\BIN00\\BF02.BIN;1", "\\BIN00\\BF03.BIN;1", "\\BIN00\\BF04.BIN;1", "\\BIN00\\BF04C.BIN;1",
    /* 0a8 */ "\\BIN00\\BF05.BIN;1", "\\BIN00\\BF06.BIN;1", "\\BIN00\\BF07.BIN;1", "\\BIN00\\BF08.BIN;1",
    /* 0ac */ "\\BIN00\\BF09.BIN;1", "\\BIN00\\BF10.BIN;1", "\\BIN00\\BF10F.BIN;1", "\\BIN00\\BF11.BIN;1",
    /* 0b0 */ "\\BIN00\\BF11F.BIN;1", "\\BIN00\\BF12.BIN;1", "\\BIN00\\BF12F.BIN;1", "\\BIN00\\BF13.BIN;1",
    /* 0b4 */ "\\BIN00\\BF13F.BIN;1", "\\BIN00\\BF14.BIN;1", "\\BIN00\\BF15.BIN;1", "\\BIN00\\BF16.BIN;1",
    /* 0b8 */ "\\BIN00\\BF17.BIN;1", "\\BIN00\\BF18.BIN;1", "\\BIN00\\BF19.BIN;1", "\\BIN00\\BF20.BIN;1",
    /* 0bc */ "\\BIN00\\BF21.BIN;1", "\\BIN00\\BF21_2.BIN;1", "\\BIN00\\BF21_3.BIN;1", "\\BIN00\\BF22.BIN;1",
    /* 0c0 */ "\\BIN00\\BF22S.BIN;1", "\\BIN01\\GROUND.BIN;1", "\\BIN01\\GROUND00.BIN;1", "\\BIN01\\GROUND01.BIN;1",
    /* 0c4 */ "\\BIN01\\GROUND02.BIN;1", "\\BIN01\\GROUND03.BIN;1", "\\BIN01\\GROUND04.BIN;1", "\\BIN01\\GROUND05.BIN;1",
    /* 0c8 */ "\\BIN01\\GROUND06.BIN;1", "\\BIN01\\GROUND07.BIN;1", "\\BIN01\\LAB.BIN;1", "\\BIN02\\TRN00.BIN;1",
    /* 0cc */ "\\BIN01\\TURO.BIN;1", "\\BIN01\\MOVIE.BIN;1", "\\BIN01\\BRIGHT.BIN;1", "\\ETC\\TITLE.CNS;1",
    /* 0d0 */ "\\ETC\\BP.MSB;1", "\\BIN01\\GAME.BIN;1", "\\ETC\\KAO.BIN;1", "\\ETC\\T_MUSI.BIN;1",
    /* 0d4 */ "\\ETC\\GND.BIN;1", "\\ETC\\RANKING.CNS;1", "\\ETC\\BUPBACK0.DIM;1", "\\ETC\\BUPBACK1.DIM;1",
    /* 0d8 */ "\\ETC\\BUPBACK2.DIM;1", "\\ETC\\BUPBACK3.DIM;1", "\\ETC\\RANK.DIM;1", "\\ETC\\LOGO.CNS;1",
    /* 0dc */ "\\ETC\\ENDLOGO.SLB;1", "\\ETC\\ITEM.DIM;1", "\\ETC\\CUD.MSB;1", "\\ETC\\BUPBACK4.DIM;1",
    /* 0e0 */ "\\ETC\\SCREEN.DIM;1", "\\ETC\\ITEM2.MSB;1", "\\SNAP\\SL00.DIM;1", "\\NPC\\MM.TXD;1",
    /* 0e4 */ "\\BIN02\\BF05_0.BIN;1", "\\BIN02\\BF07_2.BIN;1", "\\BIN02\\BF09_2.BIN;1", "\\BIN02\\BF14_0.BIN;1",
    /* 0e8 */ "\\BIN02\\BF15_0.BIN;1", "\\BIN02\\BF16_0.BIN;1", "\\BIN02\\BF17_0.BIN;1", "\\BIN02\\BF18_0.BIN;1",
    /* 0ec */ "\\BIN02\\BF19_0.BIN;1", "\\BIN02\\BF20_0.BIN;1", "\\BIN02\\BF06_0.BIN;1", "\\BIN02\\TRN01.BIN;1",
    /* 0f0 */ "\\BIN02\\TRN02.BIN;1", "\\BIN02\\TRN_00.BIN;1", "\\BIN02\\TRN_01.BIN;1", "\\BIN02\\TRN_02.BIN;1",
    /* 0f4 */ "\\BIN02\\TRN_03.BIN;1", "\\BIN02\\TRN_04.BIN;1", "\\BIN02\\TRN_05.BIN;1", "\\BIN02\\TRN_06.BIN;1",
    /* 0f8 */ "\\BIN02\\TRN_07.BIN;1", "\\BIN02\\TRN_08.BIN;1", "\\BIN02\\TRN_09.BIN;1", "\\SNAP\\SL01.DIM;1",
    /* 0fc */ "\\SNAP\\SL02.DIM;1", "\\SNAP\\SL03.DIM;1", "\\SNAP\\SL04.DIM;1", "\\SNAP\\SL05.DIM;1",
    /* 100 */ "\\SNAP\\SL06.DIM;1", "\\SNAP\\SL07.DIM;1", "\\SNAP\\SL08.DIM;1", "\\SNAP\\SL09.DIM;1",
    /* 104 */ "\\SNAP\\SL0A.DIM;1", "\\SNAP\\SL0B.DIM;1", "\\SNAP\\SL0C.DIM;1", "\\SNAP\\SL0D.DIM;1",
    /* 108 */ "\\SNAP\\SL0E.DIM;1", "\\SNAP\\MOVIE.DIM;1",
};

/* For every floor: */
static FileLoad s_files_00[12] = {
    {0xc1, 0, (void *)0x8010e000},  /* BIN01/GROUND.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x75, 1, (void *)0x80165800},  /* NPC/UMB1.TXD */
    {0x77, 1, (void *)0x80169800},  /* NPC/UMC1.TXD */
    {0x73, 1, (void *)0x8016d800},  /* NPC/UMA1.TXD */
    {0x65, 1, (void *)0x8016f800},  /* NPC/KEIB1.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_01[7] = {
    {0xcc, 0, (void *)0x8010e000},  /* BIN01/TURO.BIN */
    {0x4f, 0, (void *)0x801e4800},  /* MAP/TURO.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x1e, 1, (void *)0x80161800},  /* ENMY/HERMIT.TXD */
    {0x1c, 1, (void *)0x80181800},  /* ENMY/GURU.TXD */
    {0x6a, 1, (void *)0x80183800},  /* NPC/MUS.TXD */
    {0xffff},
};

static FileLoad s_files_02[8] = {
    {0xa3, 0, (void *)0x8010e000},  /* BIN00/BF01.BIN */
    {0x3b, 0, (void *)0x801e4800},  /* MAP/BF01.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x22, 1, (void *)0x80161800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8017f800},  /* ENMY/GURU.TXD */
    {0x64, 1, (void *)0x80181800},  /* NPC/JUSO.TXD */
    {0xd2, 0, (void *)0x801a1800},  /* ETC/KAO.BIN */
    {0xffff},
};

static FileLoad s_files_03[8] = {
    {0xa4, 0, (void *)0x8010e000},  /* BIN00/BF02.BIN */
    {0x3c, 0, (void *)0x801e4800},  /* MAP/BF02.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x22, 1, (void *)0x80161800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8017f800},  /* ENMY/GURU.TXD */
    {0x62, 1, (void *)0x80181800},  /* NPC/IRIZ.TXD */
    {0x6e, 1, (void *)0x8018d800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_04[7] = {
    {0xa6, 0, (void *)0x8010e000},  /* BIN00/BF04.BIN */
    {0x3c, 0, (void *)0x801e4800},  /* MAP/BF02.TXD */
    {0x1a, 1, (void *)0x80147800},  /* ENMY/EMPS.TXD */
    {0x22, 1, (void *)0x80163800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x80181800},  /* ENMY/GURU.TXD */
    {0x6c, 1, (void *)0x80183800},  /* NPC/SAA.TXD */
    {0xffff},
};

static FileLoad s_files_05[8] = {
    {0xa9, 0, (void *)0x8010e000},  /* BIN00/BF06.BIN */
    {0x3d, 0, (void *)0x801e4800},  /* MAP/BF03.TXD */
    {0x28, 1, (void *)0x80141800},  /* ENMY/STAR.TXD */
    {0x1a, 1, (void *)0x80161800},  /* ENMY/EMPS.TXD */
    {0x22, 1, (void *)0x8017d800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8019b800},  /* ENMY/GURU.TXD */
    {0x5e, 1, (void *)0x8019d800},  /* NPC/ALICE.TXD */
    {0xffff},
};

static FileLoad s_files_06[8] = {
    {0xe4, 0, (void *)0x8010e000},  /* BIN02/BF05_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1a, 1, (void *)0x80141800},  /* ENMY/EMPS.TXD */
    {0x18, 1, (void *)0x8015d800},  /* ENMY/DEVIL.TXD */
    {0x22, 1, (void *)0x8017d800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8019b800},  /* ENMY/GURU.TXD */
    {0x64, 1, (void *)0x8019d800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_07[8] = {
    {0xa5, 0, (void *)0x8010e000},  /* BIN00/BF03.BIN */
    {0x3b, 0, (void *)0x801e4800},  /* MAP/BF01.TXD */
    {0x28, 1, (void *)0x8013f800},  /* ENMY/STAR.TXD */
    {0x18, 1, (void *)0x8015f800},  /* ENMY/DEVIL.TXD */
    {0x1a, 1, (void *)0x8017f800},  /* ENMY/EMPS.TXD */
    {0x6e, 1, (void *)0x8019b800},  /* NPC/SAB.TXD */
    {0x69, 1, (void *)0x8019f800},  /* NPC/KOK.TXD */
    {0xffff},
};

static FileLoad s_files_08[8] = {
    {0xa8, 0, (void *)0x8010e000},  /* BIN00/BF05.BIN */
    {0x3e, 0, (void *)0x801e4800},  /* MAP/BF04.TXD */
    {0x28, 1, (void *)0x8013f800},  /* ENMY/STAR.TXD */
    {0x1a, 1, (void *)0x8015f800},  /* ENMY/EMPS.TXD */
    {0x1e, 1, (void *)0x8017b800},  /* ENMY/HERMIT.TXD */
    {0x6e, 1, (void *)0x8019b800},  /* NPC/SAB.TXD */
    {0x61, 1, (void *)0x8019f800},  /* NPC/HAKO.TXD */
    {0xffff},
};

static FileLoad s_files_09[8] = {
    {0xaa, 0, (void *)0x8010e000},  /* BIN00/BF07.BIN */
    {0x3d, 0, (void *)0x801e4800},  /* MAP/BF03.TXD */
    {0x18, 1, (void *)0x80141800},  /* ENMY/DEVIL.TXD */
    {0x28, 1, (void *)0x80161800},  /* ENMY/STAR.TXD */
    {0x21, 1, (void *)0x80181800},  /* ENMY/JUSTICE.TXD */
    {0x60, 1, (void *)0x801a1800},  /* NPC/COLIEL.TXD */
    {0x6e, 1, (void *)0x801a5800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_0a[6] = {
    {0xe5, 0, (void *)0x8010e000},  /* BIN02/BF07_2.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1e, 1, (void *)0x80141800},  /* ENMY/HERMIT.TXD */
    {0x18, 1, (void *)0x80161800},  /* ENMY/DEVIL.TXD */
    {0x21, 1, (void *)0x80181800},  /* ENMY/JUSTICE.TXD */
    {0xffff},
};

static FileLoad s_files_0b[8] = {
    {0xab, 0, (void *)0x8010e000},  /* BIN00/BF08.BIN */
    {0x3f, 0, (void *)0x801e4800},  /* MAP/BF05.TXD */
    {0x18, 1, (void *)0x80141800},  /* ENMY/DEVIL.TXD */
    {0x27, 1, (void *)0x80161800},  /* ENMY/POWER.TXD */
    {0x21, 1, (void *)0x80179800},  /* ENMY/JUSTICE.TXD */
    {0x6f, 1, (void *)0x80199800},  /* NPC/SAT1.TXD */
    {0x64, 1, (void *)0x8019b800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_0c[8] = {
    {0xac, 0, (void *)0x8010e000},  /* BIN00/BF09.BIN */
    {0x3f, 0, (void *)0x801e4800},  /* MAP/BF05.TXD */
    {0x17, 1, (void *)0x80141800},  /* ENMY/DEATH.TXD */
    {0x27, 1, (void *)0x8015f800},  /* ENMY/POWER.TXD */
    {0x18, 1, (void *)0x80177800},  /* ENMY/DEVIL.TXD */
    {0x60, 1, (void *)0x80197800},  /* NPC/COLIEL.TXD */
    {0x6e, 1, (void *)0x8019b800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_0d[6] = {
    {0xe6, 0, (void *)0x8010e000},  /* BIN02/BF09_2.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x27, 1, (void *)0x80141800},  /* ENMY/POWER.TXD */
    {0x17, 1, (void *)0x80159800},  /* ENMY/DEATH.TXD */
    {0x21, 1, (void *)0x80177800},  /* ENMY/JUSTICE.TXD */
    {0xffff},
};

static FileLoad s_files_0e[8] = {
    {0xad, 0, (void *)0x8010e000},  /* BIN00/BF10.BIN */
    {0x40, 0, (void *)0x801e4800},  /* MAP/BF06.TXD */
    {0x27, 1, (void *)0x80141800},  /* ENMY/POWER.TXD */
    {0x17, 1, (void *)0x80159800},  /* ENMY/DEATH.TXD */
    {0x2c, 1, (void *)0x80177800},  /* ENMY/TOWER.TXD */
    {0x72, 1, (void *)0x80183800},  /* NPC/TENDO.TXD */
    {0x60, 1, (void *)0x8018f800},  /* NPC/COLIEL.TXD */
    {0xffff},
};

static FileLoad s_files_0f[8] = {
    {0xaf, 0, (void *)0x8010e000},  /* BIN00/BF11.BIN */
    {0x42, 0, (void *)0x801e4800},  /* MAP/BF07.TXD */
    {0x17, 1, (void *)0x80141800},  /* ENMY/DEATH.TXD */
    {0x1d, 1, (void *)0x8015f800},  /* ENMY/HANG.TXD */
    {0x2c, 1, (void *)0x8017b800},  /* ENMY/TOWER.TXD */
    {0x60, 1, (void *)0x80187800},  /* NPC/COLIEL.TXD */
    {0x6e, 1, (void *)0x8018b800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_10[8] = {
    {0xb1, 0, (void *)0x8010e000},  /* BIN00/BF12.BIN */
    {0x44, 0, (void *)0x801e4800},  /* MAP/BF08.TXD */
    {0x1d, 1, (void *)0x80141800},  /* ENMY/HANG.TXD */
    {0x2d, 1, (void *)0x8015d800},  /* ENMY/WORLD.TXD */
    {0x2c, 1, (void *)0x80179800},  /* ENMY/TOWER.TXD */
    {0x5e, 1, (void *)0x80185800},  /* NPC/ALICE.TXD */
    {0x62, 1, (void *)0x80191800},  /* NPC/IRIZ.TXD */
    {0xffff},
};

static FileLoad s_files_11[8] = {
    {0xb3, 0, (void *)0x8010e000},  /* BIN00/BF13.BIN */
    {0x44, 0, (void *)0x801e4800},  /* MAP/BF08.TXD */
    {0x1d, 1, (void *)0x80141800},  /* ENMY/HANG.TXD */
    {0x29, 1, (void *)0x8015d800},  /* ENMY/SUN.TXD */
    {0x2d, 1, (void *)0x80177800},  /* ENMY/WORLD.TXD */
    {0x6e, 1, (void *)0x80193800},  /* NPC/SAB.TXD */
    {0x64, 1, (void *)0x80197800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_12[8] = {
    {0xe7, 0, (void *)0x8010e000},  /* BIN02/BF14_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x20, 1, (void *)0x80141800},  /* ENMY/JUDG.TXD */
    {0x29, 1, (void *)0x8015f800},  /* ENMY/SUN.TXD */
    {0x2d, 1, (void *)0x80179800},  /* ENMY/WORLD.TXD */
    {0x70, 1, (void *)0x80195800},  /* NPC/SAT2.TXD */
    {0x67, 1, (void *)0x80197800},  /* NPC/KEN.TXD */
    {0xffff},
};

static FileLoad s_files_13[9] = {
    {0xb5, 0, (void *)0x8010e000},  /* BIN00/BF14.BIN */
    {0x46, 0, (void *)0x801e4800},  /* MAP/BF09.TXD */
    {0x1e, 1, (void *)0x80141800},  /* ENMY/HERMIT.TXD */
    {0x29, 1, (void *)0x80161800},  /* ENMY/SUN.TXD */
    {0x23, 1, (void *)0x8017b800},  /* ENMY/LOVER.TXD */
    {0x70, 1, (void *)0x80199800},  /* NPC/SAT2.TXD */
    {0x67, 1, (void *)0x8019b800},  /* NPC/KEN.TXD */
    {0xd3, 0, (void *)0x801a1800},  /* ETC/T_MUSI.BIN */
    {0xffff},
};

static FileLoad s_files_14[6] = {
    {0xe8, 0, (void *)0x8010e000},  /* BIN02/BF15_0.BIN */
    {0x46, 0, (void *)0x801e4800},  /* MAP/BF09.TXD */
    {0x1e, 1, (void *)0x80141800},  /* ENMY/HERMIT.TXD */
    {0x29, 1, (void *)0x80161800},  /* ENMY/SUN.TXD */
    {0x24, 1, (void *)0x8017b800},  /* ENMY/MAGIC.TXD */
    {0xffff},
};

static FileLoad s_files_15[8] = {
    {0xb6, 0, (void *)0x8010e000},  /* BIN00/BF15.BIN */
    {0x48, 0, (void *)0x801e4800},  /* MAP/BF10.TXD */
    {0x1e, 1, (void *)0x80141800},  /* ENMY/HERMIT.TXD */
    {0x23, 1, (void *)0x80161800},  /* ENMY/LOVER.TXD */
    {0x29, 1, (void *)0x8017f800},  /* ENMY/SUN.TXD */
    {0x6b, 1, (void *)0x80199800},  /* NPC/MUSB.TXD */
    {0x6e, 1, (void *)0x8019b800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_16[6] = {
    {0xe9, 0, (void *)0x8010e000},  /* BIN02/BF16_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1e, 1, (void *)0x80141800},  /* ENMY/HERMIT.TXD */
    {0x19, 1, (void *)0x80161800},  /* ENMY/EMP.TXD */
    {0x24, 1, (void *)0x80179800},  /* ENMY/MAGIC.TXD */
    {0xffff},
};

static FileLoad s_files_17[8] = {
    {0xb7, 0, (void *)0x8010e000},  /* BIN00/BF16.BIN */
    {0x49, 0, (void *)0x801e4800},  /* MAP/BF11.TXD */
    {0x19, 1, (void *)0x80141800},  /* ENMY/EMP.TXD */
    {0x25, 1, (void *)0x80159800},  /* ENMY/MOON.TXD */
    {0x23, 1, (void *)0x80179800},  /* ENMY/LOVER.TXD */
    {0x5e, 1, (void *)0x80197800},  /* NPC/ALICE.TXD */
    {0x60, 1, (void *)0x801a3800},  /* NPC/COLIEL.TXD */
    {0xffff},
};

static FileLoad s_files_18[6] = {
    {0xea, 0, (void *)0x8010e000},  /* BIN02/BF17_0.BIN */
    {0x46, 0, (void *)0x801e4800},  /* MAP/BF09.TXD */
    {0x1b, 1, (void *)0x80141800},  /* ENMY/FOOL.TXD */
    {0x19, 1, (void *)0x8015b800},  /* ENMY/EMP.TXD */
    {0x24, 1, (void *)0x80173800},  /* ENMY/MAGIC.TXD */
    {0xffff},
};

static FileLoad s_files_19[7] = {
    {0xb8, 0, (void *)0x8010e000},  /* BIN00/BF17.BIN */
    {0x46, 0, (void *)0x801e4800},  /* MAP/BF09.TXD */
    {0x1b, 1, (void *)0x80141800},  /* ENMY/FOOL.TXD */
    {0x19, 1, (void *)0x8015b800},  /* ENMY/EMP.TXD */
    {0x26, 1, (void *)0x80173800},  /* ENMY/PON.TXD */
    {0x64, 1, (void *)0x8018b800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_1a[6] = {
    {0xeb, 0, (void *)0x8010e000},  /* BIN02/BF18_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1b, 1, (void *)0x80141800},  /* ENMY/FOOL.TXD */
    {0x26, 1, (void *)0x8015b800},  /* ENMY/PON.TXD */
    {0x25, 1, (void *)0x80173800},  /* ENMY/MOON.TXD */
    {0xffff},
};

static FileLoad s_files_1b[6] = {
    {0xb9, 0, (void *)0x8010e000},  /* BIN00/BF18.BIN */
    {0x48, 0, (void *)0x801e4800},  /* MAP/BF10.TXD */
    {0x1b, 1, (void *)0x80141800},  /* ENMY/FOOL.TXD */
    {0x26, 1, (void *)0x8015b800},  /* ENMY/PON.TXD */
    {0x2b, 1, (void *)0x80173800},  /* ENMY/TEMP.TXD */
    {0xffff},
};

static FileLoad s_files_1c[7] = {
    {0xec, 0, (void *)0x8010e000},  /* BIN02/BF19_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1f, 1, (void *)0x80141800},  /* ENMY/HIERO.TXD */
    {0x26, 1, (void *)0x8015f800},  /* ENMY/PON.TXD */
    {0x2b, 1, (void *)0x80177800},  /* ENMY/TEMP.TXD */
    {0x64, 1, (void *)0x80193800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_1d[7] = {
    {0xba, 0, (void *)0x8010e000},  /* BIN00/BF19.BIN */
    {0x49, 0, (void *)0x801e4800},  /* MAP/BF11.TXD */
    {0x1a, 1, (void *)0x80141800},  /* ENMY/EMPS.TXD */
    {0x1f, 1, (void *)0x8015d800},  /* ENMY/HIERO.TXD */
    {0x2a, 1, (void *)0x8017b800},  /* ENMY/TANK.TXD */
    {0x60, 1, (void *)0x80199800},  /* NPC/COLIEL.TXD */
    {0xffff},
};

static FileLoad s_files_1e[6] = {
    {0xbb, 0, (void *)0x8010e000},  /* BIN00/BF20.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1a, 1, (void *)0x80141800},  /* ENMY/EMPS.TXD */
    {0x2b, 1, (void *)0x8015d800},  /* ENMY/TEMP.TXD */
    {0x2a, 1, (void *)0x80179800},  /* ENMY/TANK.TXD */
    {0xffff},
};

static FileLoad s_files_1f[6] = {
    {0xed, 0, (void *)0x8010e000},  /* BIN02/BF20_0.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x1f, 1, (void *)0x80141800},  /* ENMY/HIERO.TXD */
    {0x2b, 1, (void *)0x8015f800},  /* ENMY/TEMP.TXD */
    {0x2a, 1, (void *)0x8017b800},  /* ENMY/TANK.TXD */
    {0xffff},
};

static FileLoad s_files_20[4] = {
    {0xbc, 0, (void *)0x8010e000},  /* BIN00/BF21.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x63, 1, (void *)0x80141800},  /* NPC/JQT.TXD */
    {0xffff},
};

static FileLoad s_files_21[4] = {
    {0xbf, 0, (void *)0x8010e000},  /* BIN00/BF22.BIN */
    {0x4b, 0, (void *)0x801e4800},  /* MAP/BF13.TXD */
    {0x16, 1, (void *)0x80141800},  /* ENMY/BOS.TXD */
    {0xffff},
};

static FileLoad s_files_22[12] = {
    {0xc2, 0, (void *)0x8010e000},  /* BIN01/GROUND00.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x77, 1, (void *)0x80169800},  /* NPC/UMC1.TXD */
    {0x73, 1, (void *)0x8016d800},  /* NPC/UMA1.TXD */
    {0x65, 1, (void *)0x8016f800},  /* NPC/KEIB1.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_23[12] = {
    {0xc3, 0, (void *)0x8010e000},  /* BIN01/GROUND01.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x77, 1, (void *)0x80169800},  /* NPC/UMC1.TXD */
    {0x73, 1, (void *)0x8016d800},  /* NPC/UMA1.TXD */
    {0x66, 1, (void *)0x8016f800},  /* NPC/KEIB2.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_24[12] = {
    {0xc4, 0, (void *)0x8010e000},  /* BIN01/GROUND02.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x77, 1, (void *)0x80169800},  /* NPC/UMC1.TXD */
    {0x74, 1, (void *)0x8016d800},  /* NPC/UMA2.TXD */
    {0x66, 1, (void *)0x8016f800},  /* NPC/KEIB2.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_25[12] = {
    {0xc5, 0, (void *)0x8010e000},  /* BIN01/GROUND03.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x78, 1, (void *)0x80169800},  /* NPC/UMC2.TXD */
    {0x73, 1, (void *)0x8016d800},  /* NPC/UMA1.TXD */
    {0x66, 1, (void *)0x8016f800},  /* NPC/KEIB2.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_26[12] = {
    {0xc6, 0, (void *)0x8010e000},  /* BIN01/GROUND04.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x78, 1, (void *)0x80169800},  /* NPC/UMC2.TXD */
    {0x74, 1, (void *)0x8016d800},  /* NPC/UMA2.TXD */
    {0x66, 1, (void *)0x8016f800},  /* NPC/KEIB2.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_27[12] = {
    {0xc7, 0, (void *)0x8010e000},  /* BIN01/GROUND05.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x78, 1, (void *)0x80169800},  /* NPC/UMC2.TXD */
    {0x73, 1, (void *)0x8016d800},  /* NPC/UMA1.TXD */
    {0x65, 1, (void *)0x8016f800},  /* NPC/KEIB1.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_28[12] = {
    {0xc8, 0, (void *)0x8010e000},  /* BIN01/GROUND06.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x77, 1, (void *)0x80169800},  /* NPC/UMC1.TXD */
    {0x74, 1, (void *)0x8016d800},  /* NPC/UMA2.TXD */
    {0x65, 1, (void *)0x8016f800},  /* NPC/KEIB1.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_29[12] = {
    {0xc9, 0, (void *)0x8010e000},  /* BIN01/GROUND07.BIN */
    {0x4d, 0, (void *)0x801e4800},  /* MAP/GROUND.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x71, 1, (void *)0x80161800},  /* NPC/TDM.TXD */
    {0x76, 1, (void *)0x80165800},  /* NPC/UMB2.TXD */
    {0x78, 1, (void *)0x80169800},  /* NPC/UMC2.TXD */
    {0x74, 1, (void *)0x8016d800},  /* NPC/UMA2.TXD */
    {0x65, 1, (void *)0x8016f800},  /* NPC/KEIB1.TXD */
    {0x63, 1, (void *)0x80175800},  /* NPC/JQT.TXD */
    {0xe3, 1, (void *)0x80181800},  /* NPC/MM.TXD */
    {0xd4, 0, (void *)0x80191800},  /* ETC/GND.BIN */
    {0xffff},
};

static FileLoad s_files_2a[7] = {
    {0xa7, 0, (void *)0x8010e000},  /* BIN00/BF04C.BIN */
    {0x3c, 0, (void *)0x801e4800},  /* MAP/BF02.TXD */
    {0x1a, 1, (void *)0x80147800},  /* ENMY/EMPS.TXD */
    {0x22, 1, (void *)0x80163800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x80181800},  /* ENMY/GURU.TXD */
    {0x6d, 1, (void *)0x80183800},  /* NPC/SAA1.TXD */
    {0xffff},
};

static FileLoad s_files_2b[8] = {
    {0xae, 0, (void *)0x8010e000},  /* BIN00/BF10F.BIN */
    {0x41, 0, (void *)0x801e4800},  /* MAP/BF06F.TXD */
    {0x27, 1, (void *)0x80141800},  /* ENMY/POWER.TXD */
    {0x17, 1, (void *)0x80159800},  /* ENMY/DEATH.TXD */
    {0x2c, 1, (void *)0x80177800},  /* ENMY/TOWER.TXD */
    {0x72, 1, (void *)0x80183800},  /* NPC/TENDO.TXD */
    {0x60, 1, (void *)0x8018f800},  /* NPC/COLIEL.TXD */
    {0xffff},
};

static FileLoad s_files_2c[8] = {
    {0xb0, 0, (void *)0x8010e000},  /* BIN00/BF11F.BIN */
    {0x43, 0, (void *)0x801e4800},  /* MAP/BF07F.TXD */
    {0x17, 1, (void *)0x80141800},  /* ENMY/DEATH.TXD */
    {0x1d, 1, (void *)0x8015f800},  /* ENMY/HANG.TXD */
    {0x2c, 1, (void *)0x8017b800},  /* ENMY/TOWER.TXD */
    {0x60, 1, (void *)0x80187800},  /* NPC/COLIEL.TXD */
    {0x6e, 1, (void *)0x8018b800},  /* NPC/SAB.TXD */
    {0xffff},
};

static FileLoad s_files_2d[8] = {
    {0xb2, 0, (void *)0x8010e000},  /* BIN00/BF12F.BIN */
    {0x45, 0, (void *)0x801e4800},  /* MAP/BF08F.TXD */
    {0x1d, 1, (void *)0x80141800},  /* ENMY/HANG.TXD */
    {0x20, 1, (void *)0x8015d800},  /* ENMY/JUDG.TXD */
    {0x2c, 1, (void *)0x8017b800},  /* ENMY/TOWER.TXD */
    {0x5e, 1, (void *)0x80187800},  /* NPC/ALICE.TXD */
    {0x62, 1, (void *)0x80193800},  /* NPC/IRIZ.TXD */
    {0xffff},
};

static FileLoad s_files_2e[8] = {
    {0xb4, 0, (void *)0x8010e000},  /* BIN00/BF13F.BIN */
    {0x45, 0, (void *)0x801e4800},  /* MAP/BF08F.TXD */
    {0x1d, 1, (void *)0x80141800},  /* ENMY/HANG.TXD */
    {0x29, 1, (void *)0x8015d800},  /* ENMY/SUN.TXD */
    {0x2d, 1, (void *)0x80177800},  /* ENMY/WORLD.TXD */
    {0x6e, 1, (void *)0x80193800},  /* NPC/SAB.TXD */
    {0x64, 1, (void *)0x80197800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_2f[4] = {
    {0xbd, 0, (void *)0x8010e000},  /* BIN00/BF21_2.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x63, 1, (void *)0x80141800},  /* NPC/JQT.TXD */
    {0xffff},
};

static FileLoad s_files_30[4] = {
    {0xbe, 0, (void *)0x8010e000},  /* BIN00/BF21_3.BIN */
    {0x4a, 0, (void *)0x801e4800},  /* MAP/BF12.TXD */
    {0x63, 1, (void *)0x80141800},  /* NPC/JQT.TXD */
    {0xffff},
};

static FileLoad s_files_31[4] = {
    {0xc0, 0, (void *)0x8010e000},  /* BIN00/BF22S.BIN */
    {0x4c, 0, (void *)0x801e4800},  /* MAP/BF13S.TXD */
    {0x16, 1, (void *)0x80141800},  /* ENMY/BOS.TXD */
    {0xffff},
};

static FileLoad s_files_32[8] = {
    {0xee, 0, (void *)0x8010e000},  /* BIN02/BF06_0.BIN */
    {0x3d, 0, (void *)0x801e4800},  /* MAP/BF03.TXD */
    {0x28, 1, (void *)0x80141800},  /* ENMY/STAR.TXD */
    {0x1a, 1, (void *)0x80161800},  /* ENMY/EMPS.TXD */
    {0x22, 1, (void *)0x8017d800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8019b800},  /* ENMY/GURU.TXD */
    {0x72, 1, (void *)0x8019d800},  /* NPC/TENDO.TXD */
    {0xffff},
};

static FileLoad s_files_33[4] = {
    {0xcb, 0, (void *)0x8010e000},  /* BIN02/TRN00.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0xffff},
};

static FileLoad s_files_34[5] = {
    {0xef, 0, (void *)0x8010e000},  /* BIN02/TRN01.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x1a, 1, (void *)0x80161800},  /* ENMY/EMPS.TXD */
    {0xffff},
};

static FileLoad s_files_35[5] = {
    {0xf0, 0, (void *)0x8010e000},  /* BIN02/TRN02.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x64, 1, (void *)0x80161800},  /* NPC/JUSO.TXD */
    {0xffff},
};

static FileLoad s_files_36[6] = {
    {0xf1, 0, (void *)0x8010e000},  /* BIN02/TRN_00.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x25, 1, (void *)0x80141800},  /* ENMY/MOON.TXD */
    {0x22, 1, (void *)0x80161800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8017f800},  /* ENMY/GURU.TXD */
    {0xffff},
};

static FileLoad s_files_37[7] = {
    {0xf2, 0, (void *)0x8010e000},  /* BIN02/TRN_01.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x1a, 1, (void *)0x80141800},  /* ENMY/EMPS.TXD */
    {0x18, 1, (void *)0x8015d800},  /* ENMY/DEVIL.TXD */
    {0x22, 1, (void *)0x8017d800},  /* ENMY/KATO.TXD */
    {0x1c, 1, (void *)0x8019b800},  /* ENMY/GURU.TXD */
    {0xffff},
};

static FileLoad s_files_38[6] = {
    {0xf3, 0, (void *)0x8010e000},  /* BIN02/TRN_02.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x28, 1, (void *)0x80141800},  /* ENMY/STAR.TXD */
    {0x18, 1, (void *)0x80161800},  /* ENMY/DEVIL.TXD */
    {0x21, 1, (void *)0x80181800},  /* ENMY/JUSTICE.TXD */
    {0xffff},
};

static FileLoad s_files_39[6] = {
    {0xf4, 0, (void *)0x8010e000},  /* BIN02/TRN_03.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x18, 1, (void *)0x80141800},  /* ENMY/DEVIL.TXD */
    {0x1e, 1, (void *)0x80161800},  /* ENMY/HERMIT.TXD */
    {0x17, 1, (void *)0x80181800},  /* ENMY/DEATH.TXD */
    {0xffff},
};

static FileLoad s_files_3a[6] = {
    {0xf5, 0, (void *)0x8010e000},  /* BIN02/TRN_04.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x18, 1, (void *)0x80141800},  /* ENMY/DEVIL.TXD */
    {0x1e, 1, (void *)0x80161800},  /* ENMY/HERMIT.TXD */
    {0x2d, 1, (void *)0x80181800},  /* ENMY/WORLD.TXD */
    {0xffff},
};

static FileLoad s_files_3b[6] = {
    {0xf6, 0, (void *)0x8010e000},  /* BIN02/TRN_05.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x20, 1, (void *)0x80141800},  /* ENMY/JUDG.TXD */
    {0x2d, 1, (void *)0x8015f800},  /* ENMY/WORLD.TXD */
    {0x23, 1, (void *)0x8017b800},  /* ENMY/LOVER.TXD */
    {0xffff},
};

static FileLoad s_files_3c[6] = {
    {0xf7, 0, (void *)0x8010e000},  /* BIN02/TRN_06.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x18, 1, (void *)0x80141800},  /* ENMY/DEVIL.TXD */
    {0x19, 1, (void *)0x80161800},  /* ENMY/EMP.TXD */
    {0x1b, 1, (void *)0x80179800},  /* ENMY/FOOL.TXD */
    {0xffff},
};

static FileLoad s_files_3d[6] = {
    {0xf8, 0, (void *)0x8010e000},  /* BIN02/TRN_07.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x19, 1, (void *)0x80141800},  /* ENMY/EMP.TXD */
    {0x1b, 1, (void *)0x80159800},  /* ENMY/FOOL.TXD */
    {0x24, 1, (void *)0x80173800},  /* ENMY/MAGIC.TXD */
    {0xffff},
};

static FileLoad s_files_3e[6] = {
    {0xf9, 0, (void *)0x8010e000},  /* BIN02/TRN_08.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x24, 1, (void *)0x80141800},  /* ENMY/MAGIC.TXD */
    {0x26, 1, (void *)0x80161800},  /* ENMY/PON.TXD */
    {0x1f, 1, (void *)0x80179800},  /* ENMY/HIERO.TXD */
    {0xffff},
};

static FileLoad s_files_3f[6] = {
    {0xfa, 0, (void *)0x8010e000},  /* BIN02/TRN_09.BIN */
    {0x47, 0, (void *)0x801e4800},  /* MAP/BF0T.TXD */
    {0x26, 1, (void *)0x80141800},  /* ENMY/PON.TXD */
    {0x1f, 1, (void *)0x80159800},  /* ENMY/HIERO.TXD */
    {0x2b, 1, (void *)0x80177800},  /* ENMY/TEMP.TXD */
    {0xffff},
};

static FileLoad s_files_40[9] = {
    {0xca, 0, (void *)0x8010e000},  /* BIN01/LAB.BIN */
    {0x4e, 0, (void *)0x801e4800},  /* MAP/LAB.TXD */
    {0x68, 1, (void *)0x80141800},  /* NPC/KENT1.TXD */
    {0x5f, 1, (void *)0x80143800},  /* NPC/BRS.TXD */
    {0x5f, 1, (void *)0x80149800},  /* NPC/BRS.TXD */
    {0x5f, 1, (void *)0x8014f800},  /* NPC/BRS.TXD */
    {0x5f, 1, (void *)0x80155800},  /* NPC/BRS.TXD */
    {0x5f, 1, (void *)0x8015b800},  /* NPC/BRS.TXD */
    {0xffff},
};

/* The lists above, by the number of the floor. */
FileLoad *g_floor_files[65] = {
    s_files_00, s_files_01, s_files_02, s_files_03, s_files_04, s_files_05, s_files_06, s_files_07,
    s_files_08, s_files_09, s_files_0a, s_files_0b, s_files_0c, s_files_0d, s_files_0e, s_files_0f,
    s_files_10, s_files_11, s_files_12, s_files_13, s_files_14, s_files_15, s_files_16, s_files_17,
    s_files_18, s_files_19, s_files_1a, s_files_1b, s_files_1c, s_files_1d, s_files_1e, s_files_1f,
    s_files_20, s_files_21, s_files_22, s_files_23, s_files_24, s_files_25, s_files_26, s_files_27,
    s_files_28, s_files_29, s_files_2a, s_files_2b, s_files_2c, s_files_2d, s_files_2e, s_files_2f,
    s_files_30, s_files_31, s_files_32, s_files_33, s_files_34, s_files_35, s_files_36, s_files_37,
    s_files_38, s_files_39, s_files_3a, s_files_3b, s_files_3c, s_files_3d, s_files_3e, s_files_3f,
    s_files_40,
};

/* What has to be loaded: the file, 1 = it is packed, where it goes. For the title and its menus: */
FileLoad g_files_menu_first[6] = {
    {0x33, 0, (void *)0x801c6800},  /* ETC/FONT.BIN */
    {0x34, 0, (void *)0x801a9800},  /* ETC/GAUGE.BIN */
    {0x38, 0, (void *)0x801ad400},  /* ETC/PALET.BIN */
    {0x31, 0, (void *)0x801b1800},  /* ETC/CHUDAN.BIN */
    {0xde, 0, (void *)0x801c0800},  /* ETC/CUD.MSB */
    {0xffff},
};

FileLoad g_files_menu[7] = {
    {0x37, 0, (void *)0x801ad800},  /* ETC/ITMWIN.BIN */
    {0x35, 0, (void *)0x801c1000},  /* ETC/ITEM.MSB */
    {0x36, 1, (void *)0x80141800},  /* ETC/ITEM.TXD */
    {0x32, 0, (void *)0x80151800},  /* ETC/EFE.TXD */
    {0x3a, 1, (void *)0x801b4800},  /* ETC/YJB.TXD */
    {0x30, 0, (void *)0x801b6800},  /* ETC/ALLMSG.MSB */
    {0xffff},
};

/* Where the description of each floor is, when its file has been loaded. */
FloorData *g_tower_floors[33] = {
    (FloorData *)0x801203a8, (FloorData *)0x8012a1c0, (FloorData *)0x8013cba8, (FloorData *)0x8013fc54,
    (FloorData *)0x80135224, (FloorData *)0x80137b9c, (FloorData *)0x80129b14, (FloorData *)0x80133fb0,
    (FloorData *)0x80138414, (FloorData *)0x80137f9c, (FloorData *)0x80138bcc, (FloorData *)0x801333cc,
    (FloorData *)0x80137194, (FloorData *)0x8013b11c, (FloorData *)0x8013f100, (FloorData *)0x80138914,
    (FloorData *)0x8013709c, (FloorData *)0x8012fde4, (FloorData *)0x80136f34, (FloorData *)0x80134318,
    (FloorData *)0x80133b30, (FloorData *)0x8012f770, (FloorData *)0x80128db8, (FloorData *)0x8012ea54,
    (FloorData *)0x80132f64, (FloorData *)0x8012bf0c, (FloorData *)0x80129430, (FloorData *)0x8012fa00,
    (FloorData *)0x80132abc, (FloorData *)0x80131820, (FloorData *)0x80132768, (FloorData *)0x80122c0c,
    (FloorData *)0x80118aa0,
};
