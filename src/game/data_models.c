#include "globals.h"
#include "model.h"
#include "tables.h"

/* The models of items and effects and the numbers that move them, in the order they have on the disc. */

extern void blades(), drops(), fires(), howl(), lights(), puff(), short_streaks(), streaks();
extern u32 *g_item_colors[];

extern FaceShape s_square_shapes[1];
extern TexturedFace s_square_b_faces[1];
extern u32 s_color_ad40[4];
static Vertex s_item_1_verts[4] = {{1536, -1024, 0}, {-1536, -1024, 0}, {-1536, 0, 0}, {1536, 0, 0}};
static Vertex s_item_2_verts[4] = {{1228, -844, 0}, {-1228, -844, 0}, {-1228, 0, 0}, {1228, 0, 0}};
static Vertex s_item_3_verts[4] = {{1024, -1024, 0}, {-1024, -1024, 0}, {-1024, 0, 0}, {1024, 0, 0}};
static Vertex s_item_4_verts[4] = {{1024, -947, 0}, {-1024, -947, 0}, {-1024, 0, 0}, {1024, 0, 0}};
static Vertex s_item_5_verts[4] = {{512, -742, 0}, {-512, -742, 0}, {-512, 0, 0}, {512, 0, 0}};
static Vertex s_item_6_verts[4] = {{614, -742, 0}, {-614, -742, 0}, {-614, 0, 0}, {614, 0, 0}};
static Vertex s_item_7_verts[4] = {{512, -998, 0}, {-512, -998, 0}, {-512, 0, 0}, {512, 0, 0}};
static Vertex s_item_8_verts[4] = {{512, -793, 0}, {-512, -793, 0}, {-512, 0, 0}, {512, 0, 0}};
static Vertex s_item_9_verts[4] = {{409, -537, 0}, {-409, -537, 0}, {-409, 0, 0}, {409, 0, 0}};
static Vertex s_item_10_verts[4] = {{1228, -896, 0}, {-1228, -896, 0}, {-1228, 0, 0}, {1228, 0, 0}};
static Vertex s_item_11_verts[4] = {{819, -742, 0}, {-819, -742, 0}, {-819, 0, 0}, {819, 0, 0}};
static Vertex s_item_12_verts[4] = {{409, -844, 0}, {-409, -844, 0}, {-409, 0, 0}, {409, 0, 0}};
static Vertex s_item_13_verts[4] = {{1024, -1152, 0}, {-1024, -1152, 0}, {-1024, 0, 0}, {1024, 0, 0}};
static Vertex s_item_14_verts[4] = {{307, -614, 0}, {-307, -614, 0}, {-307, 0, 0}, {307, 0, 0}};
static Vertex s_item_15_verts[4] = {{819, -768, 0}, {-819, -768, 0}, {-819, 0, 0}, {819, 0, 0}};
static FaceShape s_item_shapes[1] = {{{0, 0, -4096}, 0, {1, 0, 3, 2}}};
static TexturedFace s_item_faces[1] = {{0x1080, 0x48c, 0x0}};
TexturedModel g_item_models[15] = {
    {0x481c6, s_item_1_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x3a3fd, s_item_2_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x38918, s_item_3_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x367d0, s_item_4_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x233a5, s_item_5_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x25a4a, s_item_6_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x2bd44, s_item_7_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x24e44, s_item_8_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x1a669, s_item_9_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x3b67c, s_item_10_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x2b2f8, s_item_11_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x24ac9, s_item_12_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x3c353, s_item_13_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x10f87, s_item_14_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
    {0x2bdd0, s_item_15_verts, 4, s_item_shapes, 1, 0, s_item_faces, g_item_colors},
};
static u32 s_color_7ea0[4] = {0xa000, 0xa000, 0xa000, 0xa000};
static Vertex s_splinter_small_verts[3] = {{0, -192, 0}, {76, 102, 0}, {-76, 102, 0}};
static Vertex s_splinter_big_verts[4] = {{-89, -192, 0}, {128, -96, 0}, {102, 166, 0}, {-128, 204, 0}};
static FaceShape s_splinter_small_shapes[1] = {{{0, 0, -4096}, 0, {0, 1, 2, 0}}};
static FaceShape s_splinter_big_shapes[1] = {{{0, 0, -4096}, 0, {0, 1, 2, 3}}};
static TexturedFace s_splinter_small_faces[1] = {{0x344, 0x42b, 0xa0a080}};
TexturedModel g_splinter_small = {0, s_splinter_small_verts, 3, s_splinter_small_shapes, 1, 0, s_splinter_small_faces, 0};
TexturedModel g_splinter_big = {0, s_splinter_big_verts, 4, s_splinter_big_shapes, 1, 0, s_splinter_small_faces, 0};
static u32 s_color_7f40[4] = {0xf80000, 0xf80000, 0xe0e0e0, 0xe0e0e0};
static u32 s_color_7f50[4] = {0xc000, 0xc000, 0xe0e0e0, 0xe0e0e0};
static Vertex s_death_beam_verts[4] = {{-512, -9600, -3840}, {512, -9600, -3840}, {512, 0, -3840}, {-512, 0, -3840}};
static TexturedFace s_death_beam_faces[1] = {{0x1304, 0x52c, 0xa0a0a0}};
TexturedModel g_death_beam = {0, s_death_beam_verts, 4, s_square_shapes, 1, 0, s_death_beam_faces, 0};
static Vertex s_death_glow_verts[4] = {{-128, -2560, 0}, {128, -2560, 0}, {19, 0, 0}, {-19, 0, 0}};
TexturedModel g_death_glow = {0, s_death_glow_verts, 4, s_square_shapes, 1, 0, s_death_beam_faces, 0};
static Vertex s_death_flash_verts[20] = {
    {-376, -517, 0}, {0, -640, 0}, {0, -384, 0}, {-225, -310, 0}, {-608, -197, 0}, {-365, -118, 0},
    {-608, 197, 0}, {-365, 118, 0}, {-376, 517, 0}, {-225, 310, 0}, {0, 640, 0}, {0, 384, 0},
    {376, 517, 0}, {225, 310, 0}, {608, 197, 0}, {365, 118, 0}, {608, -197, 0}, {365, -118, 0},
    {376, -517, 0}, {225, -310, 0},
};

static FaceShape s_death_flash_shapes[10] = {
    {{0, 0, -4096}, 0, {0, 1, 2, 3}}, {{0, 0, -4096}, 0, {4, 0, 3, 5}}, {{0, 0, -4096}, 0, {6, 4, 5, 7}},
    {{0, 0, -4096}, 0, {8, 6, 7, 9}}, {{0, 0, -4096}, 0, {10, 8, 9, 11}}, {{0, 0, -4096}, 0, {12, 10, 11, 13}},
    {{0, 0, -4096}, 0, {14, 12, 13, 15}}, {{0, 0, -4096}, 0, {16, 14, 15, 17}}, {{0, 0, -4096}, 0, {18, 16, 17, 19}},
    {{0, 0, -4096}, 0, {1, 18, 19, 2}},
};

static TexturedFace s_death_flash_faces[10] = {
    {0x1304, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080},
    {0x1704, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080},
    {0x1704, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080}, {0x1704, 0x52c, 0x808080},
    {0x1704, 0x52c, 0x808080},
};
TexturedModel g_death_flash_model = {0, s_death_flash_verts, 20, s_death_flash_shapes, 10, 0, s_death_flash_faces, 0};
static u32 s_color_81b0[4] = {0xe0e0, 0xe0e0, 0xf8f8f8, 0xf8f8f8};
static u32 s_color_81c0[4] = {0xc0c0, 0xc0c0, 0xd8d8d8, 0xd8d8d8};
static u32 s_color_81d0[4] = {0xa0a0, 0xa0a0, 0xb0b0b0, 0xb0b0b0};
static u32 s_color_81e0[4] = {0x8080, 0x8080, 0x888888, 0x888888};
static u32 s_color_81f0[4] = {0x6060, 0x6060, 0x606060, 0x606060};
static u32 s_color_8200[4] = {0x4040, 0x4040, 0x404040, 0x404040};
static u32 s_color_8210[4] = {0x2020, 0x2020, 0x202020, 0x202020};
static u32 s_color_8220[4] = {0x0, 0x0, 0x0, 0x0};
static u32 *s_colors_8230[10] = {
    s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0, s_color_81b0,
};

static u32 *s_colors_8258[10] = {
    s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0, s_color_81c0,
};

static u32 *s_colors_8280[10] = {
    s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0, s_color_81d0,
};

static u32 *s_colors_82a8[10] = {
    s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0, s_color_81e0,
};

static u32 *s_colors_82d0[10] = {
    s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0, s_color_81f0,
};

static u32 *s_colors_82f8[10] = {
    s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200, s_color_8200,
};

static u32 *s_colors_8320[10] = {
    s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210, s_color_8210,
};

static u32 *s_colors_8348[10] = {
    s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220, s_color_8220,
};

u32 **g_death_colors[8] = {
    s_colors_8230, s_colors_8258, s_colors_8280, s_colors_82a8, s_colors_82d0, s_colors_82f8, s_colors_8320, s_colors_8348,
};
static u32 s_color_8390[4] = {0xc0c0f0, 0xc0c0f0, 0x8080a0, 0x8080a0};
u32 *g_pillar_colors[6] = {s_color_8390, s_color_8390, s_color_8390, s_color_8390, s_color_8390, s_color_8390};
static Vertex s_pillar_verts[12] = {
    {0, -1017, -448}, {387, -1017, -224}, {387, 0, -224}, {0, 0, -448}, {387, -1017, 224}, {387, 0, 224},
    {0, -1017, 448}, {0, 0, 448}, {-387, -1017, 224}, {-387, 0, 224}, {-387, -1017, -224}, {-387, 0, -224},
};

static FaceShape s_pillar_shapes[6] = {
    {{2048, 0, -3547}, 0, {0, 1, 2, 3}}, {{4096, 0, 0}, 0, {1, 4, 5, 2}}, {{2048, 0, 3547}, 0, {4, 6, 7, 5}},
    {{-2048, 0, 3547}, 0, {6, 8, 9, 7}}, {{-4096, 0, 0}, 0, {8, 10, 11, 9}}, {{-2048, 0, -3547}, 0, {10, 0, 3, 11}},
};

static TexturedFace s_pillar_faces[6] = {
    {0x1300, 0x48c, 0xc, 31}, {0x1300, 0x48c, 0xc, 31}, {0x1300, 0x48c, 0xc, 31},
    {0x1300, 0x48c, 0xc, 31}, {0x1300, 0x48c, 0xc, 31}, {0x1300, 0x48c, 0xc, 31},
};
TexturedModel g_pillar_model = {0x60000, s_pillar_verts, 12, s_pillar_shapes, 6, 0, s_pillar_faces, 0};
u32 *g_wave_colors[48] = {
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
    s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40, s_color_ad40,
};

static Vertex s_wave_verts[48] = {
    {0, 0, -12288}, {-4702, 0, -11352}, {-3918, -960, -9460}, {0, -960, -10240}, {-8688, 0, -8688}, {-7240, -960, -7240},
    {-11352, 0, -4702}, {-9460, -960, -3918}, {-12288, 0, 0}, {-10240, -960, 0}, {-11352, 0, 4702}, {-9460, -960, 3918},
    {-8688, 0, 8688}, {-7240, -960, 7240}, {-4702, 0, 11352}, {-3918, -960, 9460}, {0, 0, 12288}, {0, -960, 10240},
    {4702, 0, 11352}, {3918, -960, 9460}, {8688, 0, 8688}, {7240, -960, 7240}, {9460, -960, 3918}, {11352, 0, 4702},
    {10240, -960, 0}, {12288, 0, 0}, {9460, -960, -3918}, {11352, 0, -4702}, {8688, 0, -8688}, {7240, -960, -7240},
    {3918, -960, -9460}, {4702, 0, -11352}, {-3232, 0, -7804}, {0, 0, -8448}, {-5973, 0, -5973}, {-7804, 0, -3232},
    {-8448, 0, 0}, {-7804, 0, 3232}, {-5973, 0, 5973}, {-3232, 0, 7804}, {0, 0, 8448}, {3232, 0, 7804},
    {5973, 0, 5973}, {7804, 0, 3232}, {8448, 0, 0}, {7804, 0, -3232}, {5973, 0, -5973}, {3232, 0, -7804},
};

static FaceShape s_wave_shapes[32] = {
    {{-552, -2960, -2775}, 0, {0, 1, 2, 3}}, {{-1572, -2960, -2353}, 0, {1, 4, 5, 2}}, {{-2353, -2960, -1572}, 0, {4, 6, 7, 5}},
    {{-2775, -2960, -552}, 0, {6, 8, 9, 7}}, {{-2775, -2960, 552}, 0, {8, 10, 11, 9}}, {{-2353, -2960, 1572}, 0, {10, 12, 13, 11}},
    {{-1572, -2960, 2353}, 0, {12, 14, 15, 13}}, {{-552, -2960, 2775}, 0, {14, 16, 17, 15}}, {{552, -2960, 2775}, 0, {16, 18, 19, 17}},
    {{1572, -2960, 2353}, 0, {18, 20, 21, 19}}, {{2353, -2960, 1572}, 0, {20, 23, 22, 21}}, {{2775, -2960, 552}, 0, {23, 25, 24, 22}},
    {{2775, -2960, -552}, 0, {25, 27, 26, 24}}, {{2353, -2960, -1572}, 0, {27, 28, 29, 26}}, {{552, -2960, -2775}, 0, {31, 0, 3, 30}},
    {{1572, -2960, -2353}, 0, {28, 31, 30, 29}}, {{589, -2765, 2963}, 0, {32, 33, 3, 2}}, {{1678, -2765, 2512}, 0, {34, 32, 2, 5}},
    {{2512, -2765, 1678}, 0, {35, 34, 5, 7}}, {{2963, -2765, 589}, 0, {36, 35, 7, 9}}, {{2963, -2765, -589}, 0, {37, 36, 9, 11}},
    {{2512, -2765, -1678}, 0, {38, 37, 11, 13}}, {{1678, -2765, -2512}, 0, {39, 38, 13, 15}}, {{589, -2765, -2963}, 0, {40, 39, 15, 17}},
    {{-589, -2765, -2963}, 0, {41, 40, 17, 19}}, {{-1678, -2765, -2512}, 0, {42, 41, 19, 21}}, {{-2512, -2765, -1678}, 0, {43, 42, 21, 22}},
    {{-2963, -2765, -589}, 0, {44, 43, 22, 24}}, {{-2963, -2765, 589}, 0, {45, 44, 24, 26}}, {{-2512, -2765, 1678}, 0, {46, 45, 26, 29}},
    {{-1678, -2765, 2512}, 0, {47, 46, 29, 30}}, {{-589, -2765, 2963}, 0, {33, 47, 30, 3}},
};

static TexturedFace s_wave_faces[32] = {
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
    {0x1104, 0x42c, 0x808080}, {0x1104, 0x42c, 0x808080},
};
TexturedModel g_wave_model = {0x60000, s_wave_verts, 48, s_wave_shapes, 32, 0, s_wave_faces, 0};
static u32 s_color_8ad8[4] = {0xf8f800, 0xf8f800, 0xf8f800, 0xf8f8};
u32 *g_hunter_colors[4] = {s_color_8ad8, s_color_8ad8, s_color_8ad8, s_color_8ad8};
static Vertex s_hunter_verts[9] = {
    {-452, -452, 0}, {0, -640, 0}, {0, 0, 0}, {-640, 0, 0}, {0, 640, 0}, {-452, 452, 0},
    {640, 0, 0}, {452, 452, 0}, {452, -452, 0},
};

static FaceShape s_hunter_shapes[4] = {
    {{0, 0, -4096}, 0, {3, 0, 1, 2}}, {{0, 0, -4096}, 0, {4, 5, 3, 2}}, {{0, 0, -4096}, 0, {6, 7, 4, 2}},
    {{0, 0, -4096}, 0, {1, 8, 6, 2}},
};

static TexturedFace s_hunter_faces[4] = {
    {0x304, 0x42c, 0x808080}, {0x304, 0x42c, 0x808080}, {0x304, 0x42c, 0x808080},
    {0x304, 0x42c, 0x808080},
};
TexturedModel g_hunter_model = {0, s_hunter_verts, 9, s_hunter_shapes, 4, 0, s_hunter_faces, 0};
static u32 s_color_8bcc[4] = {0x28f8, 0x28f8, 0x28f8, 0x28f8f8};
static u32 s_color_8bdc[4] = {0xf8f8, 0xf8f8, 0xf8f8, 0xf8f8f8};
u32 *g_streak_colors[6] = {s_color_8bcc, s_color_8bcc, s_color_8bdc, s_color_8bdc, s_color_8bdc, s_color_8bdc};
static Vertex s_streak_verts[4] = {{-64, -614, 0}, {0, -768, 0}, {64, -614, 0}, {0, 256, 0}};
static FaceShape s_streak_shapes[1] = {{{0, 0, -4096}, 0, {0, 1, 2, 3}}};
static TexturedFace s_streak_faces[1] = {{0x1104, 0x42c, 0x808080}};
TexturedModel g_streak_model = {0, s_streak_verts, 4, s_streak_shapes, 1, 0, s_streak_faces, 0};
static Vertex s_bubble_verts[4] = {{-44, -83, 0}, {44, -83, 0}, {44, 83, 0}, {-44, 83, 0}};
static TexturedFace s_bubble_faces[1] = {{0x1300, 0x48c, 0xc, 15}};
TexturedModel g_bubble_model = {0, s_bubble_verts, 4, s_square_shapes, 1, 0, s_bubble_faces, 0};
static Vertex s_spike_verts[4] = {{-768, -3072, 0}, {768, -3072, 0}, {768, 0, 0}, {-768, 0, 0}};
static FaceShape s_spike_shapes[1] = {{{4096, 0, 0}, 0, {0, 1, 2, 3}}};
TexturedModel g_spike_model = {0x60000, s_spike_verts, 4, s_spike_shapes, 1, 0, s_square_b_faces, 0};
static u32 s_color_8ce0[4] = {0xf8f8f8, 0x80d080, 0xf8f8f8, 0x80d080};
static u32 s_color_8cf0[4] = {0xf8f8f8, 0xc0f8c0, 0xf8f8f8, 0xc0f8c0};
static u32 s_color_8d00[4] = {0xf8f8f8, 0xf8f8f8, 0xf8f8f8, 0xf8f8f8};
u32 *g_shield_colors[5] = {s_color_8ce0, s_color_8cf0, s_color_8d00, s_color_8cf0, s_color_8ce0};
static Vertex s_shield_verts[4] = {{-960, -1152, 0}, {960, -1152, 0}, {960, 1152, 0}, {-960, 1152, 0}};
static TexturedFace s_shield_1_faces[1] = {{0x1104, 0x52c, 0x404040}};
static TexturedFace s_shield_2_faces[1] = {{0x1104, 0x52c, 0x606060}};
static TexturedFace s_shield_3_faces[1] = {{0x1104, 0x52c, 0x808080}};
TexturedModel g_shield_models[5] = {
    {0, s_shield_verts, 4, s_square_shapes, 1, 0, s_shield_1_faces, 0},
    {0, s_shield_verts, 4, s_square_shapes, 1, 0, s_shield_2_faces, 0},
    {0, s_shield_verts, 4, s_square_shapes, 1, 0, s_shield_3_faces, 0},
    {0, s_shield_verts, 4, s_square_shapes, 1, 0, s_shield_2_faces, 0},
    {0, s_shield_verts, 4, s_square_shapes, 1, 0, s_shield_1_faces, 0},
};

static Vertex s_player_shield_verts[24] = {
    {837, 1655, 0}, {2311, 1995, 0}, {1282, 2883, 0}, {488, 2710, 0}, {-837, 1655, 0}, {-488, 2710, 0},
    {-2311, 1995, 0}, {-1282, 2883, 0}, {992, 572, 0}, {2882, 712, 0}, {-992, 572, 0}, {-2882, 712, 0},
    {992, -572, 0}, {2882, -712, 0}, {-992, -572, 0}, {-2882, -712, 0}, {837, -1655, 0}, {2311, -1995, 0},
    {-837, -1655, 0}, {-2311, -1995, 0}, {488, -2710, 0}, {1282, -2883, 0}, {-488, -2710, 0}, {-1282, -2883, 0},
};

static FaceShape s_player_shield_shapes[15] = {
    {{0, 0, -4096}, 0, {0, 1, 2, 3}}, {{0, 0, -4096}, 0, {4, 0, 3, 5}}, {{0, 0, -4096}, 0, {6, 4, 5, 7}},
    {{0, 0, -4096}, 0, {8, 9, 1, 0}}, {{0, 0, -4096}, 0, {10, 8, 0, 4}}, {{0, 0, -4096}, 0, {11, 10, 4, 6}},
    {{0, 0, -4096}, 0, {12, 13, 9, 8}}, {{0, 0, -4096}, 0, {14, 12, 8, 10}}, {{0, 0, -4096}, 0, {15, 14, 10, 11}},
    {{0, 0, -4096}, 0, {16, 17, 13, 12}}, {{0, 0, -4096}, 0, {18, 16, 12, 14}}, {{0, 0, -4096}, 0, {19, 18, 14, 15}},
    {{0, 0, -4096}, 0, {20, 21, 17, 16}}, {{0, 0, -4096}, 0, {22, 20, 16, 18}}, {{0, 0, -4096}, 0, {23, 22, 18, 19}},
};

static TexturedFace s_player_shield_faces[15] = {
    {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800},
    {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800},
    {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800},
    {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800},
    {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800}, {0x305, 0x428, 0xd800},
};
TexturedModel g_player_shield_model = {0, s_player_shield_verts, 24, s_player_shield_shapes, 15, 0, s_player_shield_faces, 0};
static s16 s_swing_box[3] = {4, -8, 0};
ItemShape g_swing_shape = {0x8000, s_swing_box};
s32 g_ring_sizes[50] = {
    0x10000, 0xe000, 0xc000, 0x12000, 0xc000, 0xc000, 0xe000, 0xc000, 0x12000, 0xc000,
    0xe000, 0x12000, 0xa000, 0xc000, 0x12000, 0xc000, 0x1c000, 0xe000, 0xc000, 0x4000,
    0xc000, 0xc000, 0xc000, 0x4000, 0xa000, 0x4000, 0x4000, 0xe000, 0xc000, 0x12000,
    0xc000, 0xc000, 0xe000, 0xc000, 0x12000, 0xc000, 0xe000, 0x12000, 0xa000, 0xc000,
    0x12000, 0xc000, 0x1c000, 0xe000, 0xc000, 0x4000, 0xc000, 0xc000, 0xc000, 0x4000,
};
static s16 s_shot_box[3] = {4, -8, 0};
ItemShape g_shot_shape = {0x8000, s_shot_box};
s32 g_fire_places[4] = {0x18000, 0x8000, -0x8000, -0x18000};
u16 g_fire_pictures[4] = {0, 1, 2, 1};
static Vertex s_sparkle_verts[4] = {{-224, -224, 0}, {224, -224, 0}, {224, 224, 0}, {-224, 224, 0}};
s32 g_splinter_speeds[5] = {-0x3000, -0x3e65, -0x4f32, -0x58cc, -0x6732};
u16 g_pillar_pictures[4] = {0, 1, 2, 1};
u16 g_swing_steps[8] = {0xd0, 0x120, 0x150, 0x160, 0x190, 0x1c0, 0x200, 0x250};
static u32 s_color_91ec[4] = {0xfb7f09bd, 0x8ad0bb0, 0xe5bfbb9, 0xfc20076c};
static u32 s_color_91fc[4] = {0x60510ac, 0x1293fcb0, 0xfd67047e, 0x2e21406};
static u32 s_color_920c[4] = {0x14fafe3f, 0xff34013b, 0xff94156a, 0x1553003e};
static u32 s_color_921c[4] = {0x158fdf6, 0xfc6c14b6, 0x1396027c, 0x3a1faff};
static u32 s_color_922c[4] = {0xf9ba11fa, 0xfed04c1, 0x5d4f8a3, 0xd7c};
static u32 s_color_923c[4] = {0xa80000, 0xa80000, 0xa80000, 0xa80000};
static u32 s_color_924c[4] = {0x70e0e0, 0xa82850, 0xa82850, 0x70e0e0};
static Vertex s_cross_verts[4] = {{-12, -160, 0}, {12, -160, 0}, {0, 0, 0}, {0, 0, 0}};
static TexturedFace s_cross_1_faces[1] = {{0x1104, 0x428, 0xf8f8f8}};
static TexturedFace s_cross_2_faces[1] = {{0x1104, 0x428, 0xf8f8}};
TexturedModel g_cross_models[2] = {
    {0, s_cross_verts, 4, s_square_shapes, 1, 0, s_cross_1_faces, 0},
    {0, s_cross_verts, 4, s_square_shapes, 1, 0, s_cross_2_faces, 0},
};
s32 g_drift_speeds[8] = {-0x1000, 0x1000, 0x0, -0x1800, 0x1800, 0x2000, -0x2000, -0x800};
CloudTimes g_cloud_times = {{1, 1, 1, 1, 2, 2, 3, 4, 2}};
CrossPlaces g_cross_places = {{{0x0, 0x0}, {0x0, -0x5000}, {0x5000, 0x0}, {0x0, 0x5000}, {-0x5000, 0x0}}};
BeatSizes g_beat_sizes = {{0x1000, 0xccc, 0x999, 0x666, 0x999, 0xccc}};
BubblePlaces g_bubble_places = {{-0x8000, 0x2000, -0x3000, 0x7000}};
FaceShape s_square_shapes[1] = {{{0, 0, -4096}, 0, {0, 1, 2, 3}}};
static TexturedFace s_square_a_faces[1] = {{0x1100, 0x488, 0xc, 15}};
TexturedFace s_square_b_faces[1] = {{0x1100, 0x488, 0xc, 15}};
static Vertex s_swing_verts[34] = {
    {-108, 62, 5459}, {-522, 344, 5302}, {-359, 290, 5012}, {-26, 58, 5167}, {-916, 636, 5014}, {-675, 532, 4733},
    {-1281, 929, 4602}, {-968, 778, 4337}, {-1606, 1217, 4077}, {-1230, 1023, 3835}, {-1885, 1492, 3452}, {-1455, 1260, 3238},
    {-2111, 1748, 2742}, {-1636, 1482, 2562}, {-2278, 1978, 1964}, {-1771, 1686, 1822}, {-2381, 2177, 1138}, {-1854, 1866, 1038},
    {-2418, 2339, 284}, {-1863, 2004, 226}, {315, -204, 5482}, {313, -157, 5195}, {738, -449, 5370}, {653, -352, 5096},
    {1150, -665, 5126}, {984, -521, 4870}, {1541, -848, 4755}, {1297, -659, 4525}, {1900, -992, 4268}, {1586, -764, 4069},
    {2221, -1095, 3675}, {1843, -833, 3512}, {2493, -1153, 2992}, {2061, -864, 2869},
};
static FaceShape s_swing_8_shapes[1] = {{{2141, 3446, 560}, 0, {0, 1, 2, 3}}};
static FaceShape s_swing_9_shapes[1] = {{{2141, 3446, 560}, 0, {1, 4, 5, 2}}};
static FaceShape s_swing_10_shapes[1] = {{{2141, 3446, 560}, 0, {4, 6, 7, 5}}};
static FaceShape s_swing_11_shapes[1] = {{{2141, 3446, 560}, 0, {6, 8, 9, 7}}};
static FaceShape s_swing_12_shapes[1] = {{{2141, 3446, 560}, 0, {8, 10, 11, 9}}};
static FaceShape s_swing_13_shapes[1] = {{{2141, 3446, 560}, 0, {10, 12, 13, 11}}};
static FaceShape s_swing_7_shapes[1] = {{{2141, 3446, 560}, 0, {20, 0, 3, 21}}};
static FaceShape s_swing_6_shapes[1] = {{{2141, 3446, 560}, 0, {22, 20, 21, 23}}};
static FaceShape s_swing_5_shapes[1] = {{{2141, 3446, 560}, 0, {24, 22, 23, 25}}};
static FaceShape s_swing_4_shapes[1] = {{{2141, 3446, 560}, 0, {26, 24, 25, 27}}};
static FaceShape s_swing_3_shapes[1] = {{{2141, 3446, 560}, 0, {28, 26, 27, 29}}};
static FaceShape s_swing_2_shapes[1] = {{{2141, 3446, 560}, 0, {30, 28, 29, 31}}};
static FaceShape s_swing_1_shapes[1] = {{{2141, 3446, 560}, 0, {32, 30, 31, 33}}};
static TexturedFace s_swing_faces[1] = {{0x150, 0x488, 0x0}};
TexturedModel g_swing_models[13] = {
    {0, s_swing_verts, 34, s_swing_1_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_2_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_3_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_4_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_5_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_6_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_7_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_8_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_9_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_10_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_11_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_12_shapes, 1, 0, s_swing_faces, 0},
    {0, s_swing_verts, 34, s_swing_13_shapes, 1, 0, s_swing_faces, 0},
};
static Vertex s_footprint_b_verts[4] = {{-12, -12, 0}, {12, -12, 0}, {12, 12, 0}, {-12, 12, 0}};
static TexturedFace s_model_9b20_faces[1] = {{0x344, 0x428, 0xf8f8f8}};
static Vertex s_puff_verts[4] = {{-512, -512, 0}, {512, -512, 0}, {512, 512, 0}, {-512, 512, 0}};
TexturedModel g_puff_model = {0, s_puff_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_light_verts[4] = {{-192, -256, 0}, {192, -256, 0}, {192, 256, 0}, {-192, 256, 0}};
TexturedModel g_light_model = {0, s_light_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_model_9720_verts[4] = {{-768, -1024, 0}, {768, -1024, 0}, {768, 1024, 0}, {-768, 1024, 0}};
static TexturedModel s_model_9720 = {0, s_model_9720_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_footprint_verts[4] = {{-1024, -1024, 0}, {1024, -1024, 0}, {1024, 1024, 0}, {-1024, 1024, 0}};
TexturedModel g_footprint_model = {0, s_footprint_verts, 4, s_square_shapes, 1, 0, s_square_b_faces, 0};
static TexturedFace s_footprint_b_faces[1] = {{0x1104, 0x428, 0x280040}};
TexturedModel g_footprint_model_b = {0, s_footprint_b_verts, 4, s_square_shapes, 1, 0, s_footprint_b_faces, 0};
static Vertex s_crumb_verts[4] = {{-128, -128, 0}, {128, -128, 0}, {128, 128, 0}, {-128, 128, 0}};
TexturedModel g_crumb_model = {0, s_crumb_verts, 4, s_square_shapes, 1, 0, s_square_b_faces, 0};
static Vertex s_drop_verts[4] = {{-128, -320, 0}, {128, -320, 0}, {128, 12, 0}, {-128, 12, 0}};
TexturedModel g_drop_model = {0, s_drop_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_model_9820_verts[4] = {{-192, -192, 0}, {192, -192, 0}, {192, 192, 0}, {-192, 192, 0}};
static TexturedModel s_model_9820 = {0, s_model_9820_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_model_9868_verts[4] = {{-512, -192, 0}, {512, -192, 0}, {512, 192, 0}, {-512, 192, 0}};
static TexturedFace s_model_9868_faces[1] = {{0x1110, 0x488, 0xc, 15}};
static TexturedModel s_model_9868 = {0, s_model_9868_verts, 4, s_square_shapes, 1, 0, s_model_9868_faces, 0};
static TexturedModel s_model_9884 = {0, s_model_9868_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
TexturedModel *g_shot_models[4] = {&s_model_9820, &s_model_9868, &s_model_9820, &s_model_9884};
static Vertex s_feather_verts[4] = {{-128, -64, 0}, {128, -64, 0}, {128, 64, 0}, {-128, 64, 0}};
TexturedModel g_feather_model = {0, s_feather_verts, 4, s_square_shapes, 1, 0, s_square_b_faces, 0};
static Vertex s_howl_verts[18] = {
    {0, -43, -256}, {96, -41, -236}, {96, 41, -236}, {0, 43, -256}, {179, -37, -181}, {179, 37, -181},
    {234, -30, -97}, {234, 30, -97}, {253, -21, 0}, {253, 21, 0}, {-253, -21, 0}, {-253, 21, 0},
    {-234, -30, -97}, {-234, 30, -97}, {-179, -37, -181}, {-179, 37, -181}, {-96, -41, -236}, {-96, 41, -236},
};
static FaceShape s_howl_5_shapes[1] = {{{806, 0, -4015}, 0, {0, 1, 2, 3}}};
static FaceShape s_howl_6_shapes[1] = {{{2291, 0, -3395}, 0, {1, 4, 5, 2}}};
static FaceShape s_howl_7_shapes[1] = {{{3416, 0, -2259}, 0, {4, 6, 7, 5}}};
static FaceShape s_howl_8_shapes[1] = {{{4018, 0, -791}, 0, {6, 8, 9, 7}}};
static FaceShape s_howl_1_shapes[1] = {{{-4018, 0, -791}, 0, {10, 12, 13, 11}}};
static FaceShape s_howl_2_shapes[1] = {{{-3416, 0, -2259}, 0, {12, 14, 15, 13}}};
static FaceShape s_howl_3_shapes[1] = {{{-2291, 0, -3395}, 0, {14, 16, 17, 15}}};
static FaceShape s_howl_4_shapes[1] = {{{-806, 0, -4015}, 0, {16, 0, 3, 17}}};
TexturedModel g_howl_models[8] = {
    {0, s_howl_verts, 18, s_howl_1_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_2_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_3_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_4_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_5_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_6_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_7_shapes, 1, 0, s_square_b_faces, 0},
    {0, s_howl_verts, 18, s_howl_8_shapes, 1, 0, s_square_b_faces, 0},
};
static TexturedFace s_model_9acc_faces[1] = {{0x344, 0x428, 0xe0f8}};
static TexturedFace s_model_9ae8_faces[1] = {{0x344, 0x428, 0xf8f8}};
static TexturedFace s_model_9b04_faces[1] = {{0x344, 0x428, 0xa0f8f8}};
static TexturedModel s_model_9acc = {0, s_footprint_b_verts, 4, s_square_shapes, 1, 0, s_model_9acc_faces, 0};
static TexturedModel s_model_9ae8 = {0, s_footprint_b_verts, 4, s_square_shapes, 1, 0, s_model_9ae8_faces, 0};
static TexturedModel s_model_9b04 = {0, s_footprint_b_verts, 4, s_square_shapes, 1, 0, s_model_9b04_faces, 0};
static TexturedModel s_model_9b20 = {0, s_footprint_b_verts, 4, s_square_shapes, 1, 0, s_model_9b20_faces, 0};
TexturedModel *g_chip_models[4] = {&s_model_9acc, &s_model_9ae8, &s_model_9b04, &s_model_9b20};
static u32 s_color_9b4c[4] = {0xf0f0f0, 0x909090, 0x404040, 0x909090};
u32 *g_shard_colors[11] = {
    s_color_9b4c, s_color_9b4c, s_color_9b4c, s_color_9b4c, s_color_9b4c, s_color_9b4c, s_color_9b4c, s_color_9b4c,
    s_color_9b4c, s_color_9b4c, s_color_9b4c,
};

static Vertex s_shard_1_verts[12] = {
    {-120, 9, 206}, {-45, 77, 177}, {127, 5, 163}, {-4, -146, 191}, {-114, 50, -176}, {-5, -154, -194},
    {135, 5, -166}, {-4, 145, -169}, {-5, -296, 0}, {259, 3, 0}, {-289, 3, 0}, {109, 309, 83},
};

static FaceShape s_shard_1_shapes[10] = {
    {{1127, 456, 3911}, 0, {0, 1, 2, 3}}, {{-27, 342, -4081}, 0, {4, 5, 6, 7}}, {{2760, -2443, -1784}, 0, {8, 9, 6, 5}},
    {{-2202, -2091, -2748}, 0, {10, 8, 5, 4}}, {{-2256, 3244, -1076}, 0, {11, 10, 4, 7}}, {{2881, 1990, -2123}, 0, {11, 7, 6, 9}},
    {{2612, -2312, 2145}, 0, {9, 8, 3, 2}}, {{-2612, -2480, 1948}, 0, {8, 10, 0, 3}}, {{-2442, 2673, 1914}, 0, {10, 11, 1, 0}},
    {{2066, 51, 3536}, 0, {11, 9, 2, 1}},
};

static TexturedFace s_shard_1_faces[10] = {
    {0x1104, 0x42c, 0xf8d878}, {0x1704, 0x42c, 0xf87010}, {0x1704, 0x42c, 0xf87010},
    {0x1704, 0x42c, 0xa07800}, {0x1704, 0x42c, 0xf8b858}, {0x1704, 0x42c, 0xf86818},
    {0x1704, 0x42c, 0xf8d818}, {0x1704, 0x42c, 0xf8b840}, {0x1704, 0x42c, 0xf8f878},
    {0x1704, 0x42c, 0xf8b838},
};

static Vertex s_shard_2_verts[12] = {
    {-45, 9, 59}, {8, 98, 52}, {55, -9, 94}, {11, -52, 65}, {-34, -13, -25}, {-11, -12, -48},
    {64, 5, -58}, {-8, 21, -70}, {-34, -121, 0}, {102, 2, -13}, {-92, -37, 10}, {27, 116, 1},
};

static FaceShape s_shard_2_shapes[10] = {
    {{-67, 330, 4082}, 0, {0, 1, 2, 3}}, {{-2668, -1497, -2723}, 0, {7, 4, 5, 6}}, {{1278, -1792, -3454}, 0, {8, 9, 6, 5}},
    {{-1876, -843, -3541}, 0, {10, 8, 5, 4}}, {{-3055, 2272, -1509}, 0, {11, 10, 4, 7}}, {{2757, 2102, -2181}, 0, {9, 11, 7, 6}},
    {{2734, -2922, 868}, 0, {2, 9, 8, 3}}, {{-1912, -1730, 3182}, 0, {8, 10, 0, 3}}, {{-3179, 2499, 645}, 0, {10, 11, 1, 0}},
    {{3165, 1844, 1831}, 0, {11, 9, 2, 1}},
};

static TexturedFace s_shard_2_faces[10] = {
    {0x1104, 0x42c, 0xf8b878}, {0x1704, 0x42c, 0xe08020}, {0x1704, 0x42c, 0xf8b838},
    {0x1704, 0x42c, 0xc08018}, {0x1704, 0x42c, 0xd8a028}, {0x1704, 0x42c, 0xe0a028},
    {0x1704, 0x42c, 0xf8b838}, {0x1704, 0x42c, 0xf8d058}, {0x1704, 0x42c, 0xe89028},
    {0x1704, 0x42c, 0xf8b838},
};

static Vertex s_shard_3_verts[12] = {
    {-89, -4, 75}, {9, 53, 61}, {70, 8, 82}, {-5, -63, 85}, {-92, -8, -103}, {12, -47, -120},
    {46, -12, -110}, {-6, 51, -89}, {-10, -98, -10}, {86, -1, -3}, {-107, -7, -4}, {-1, 109, -25},
};

static FaceShape s_shard_3_shapes[10] = {
    {{118, 817, 4011}, 0, {0, 1, 2, 3}}, {{-180, 1178, -3918}, 0, {4, 5, 6, 7}}, {{2881, -2820, -722}, 0, {8, 9, 6, 5}},
    {{-2795, -2968, -391}, 0, {4, 10, 8, 5}}, {{-2879, 2276, -1817}, 0, {11, 10, 4, 7}}, {{3146, 2224, -1387}, 0, {6, 9, 11, 7}},
    {{2806, -2858, 855}, 0, {2, 9, 8, 3}}, {{-2634, -2905, 1181}, 0, {3, 8, 10, 0}}, {{-2962, 2777, 536}, 0, {0, 10, 11, 1}},
    {{2923, 2572, 1269}, 0, {11, 9, 2, 1}},
};

static TexturedFace s_shard_3_faces[10] = {
    {0x1104, 0x42c, 0xc88848}, {0x1704, 0x42c, 0xf8c888}, {0x1704, 0x42c, 0xf8b878},
    {0x1704, 0x42c, 0xf8c888}, {0x1704, 0x42c, 0xf8b878}, {0x1704, 0x42c, 0xf8b878},
    {0x1704, 0x42c, 0xd89058}, {0x1704, 0x42c, 0xd89058}, {0x1704, 0x42c, 0xc88048},
    {0x1704, 0x42c, 0xd89058},
};

TexturedModel g_shard_models[3] = {
    {0, s_shard_1_verts, 12, s_shard_1_shapes, 10, 0, s_shard_1_faces, 0},
    {0, s_shard_2_verts, 12, s_shard_2_shapes, 10, 0, s_shard_2_faces, 0},
    {0, s_shard_3_verts, 12, s_shard_3_shapes, 10, 0, s_shard_3_faces, 0},
};
static u32 s_color_a074[4] = {0xa0a0a0, 0xa0a0a0, 0x484848, 0x484848};
static u32 s_color_a084[4] = {0xa0a0a0, 0xa0a0a0, 0xf8f8f8, 0xf8f8f8};
static u32 *s_colors_a094[15] = {
    s_color_a084, s_color_a074, s_color_a074, s_color_a084, s_color_a074, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a084,
    s_color_a074, s_color_a074, s_color_a084, s_color_a074, s_color_a084,
};

static Vertex s_blade_1_verts[24] = {
    {64, -826, 826}, {38, -835, 835}, {38, -546, 546}, {140, -609, 609}, {38, -428, 428}, {166, -437, 437},
    {76, -256, 256}, {179, -356, 356}, {25, -102, 102}, {153, -256, 256}, {-12, -3, 3}, {25, -21, 21},
    {0, -844, 844}, {-76, -555, 555}, {-51, -464, 464}, {-140, -301, 301}, {-51, -138, 138}, {-51, -48, 48},
    {-51, -781, 781}, {-140, -564, 564}, {-115, -455, 455}, {-166, -319, 319}, {-140, -174, 175}, {-115, -120, 120},
};

static FaceShape s_blade_1_shapes[15] = {
    {{0, -2896, -2896}, 0, {1, 0, 3, 2}}, {{0, -2896, -2896}, 0, {2, 3, 5, 4}}, {{0, -2896, -2896}, 0, {4, 5, 7, 6}},
    {{0, -2896, -2896}, 0, {6, 7, 9, 8}}, {{0, -2896, -2896}, 0, {8, 9, 11, 10}}, {{0, -2896, -2896}, 0, {12, 1, 2, 13}},
    {{0, -2896, -2896}, 0, {13, 2, 4, 14}}, {{0, -2896, -2896}, 0, {14, 4, 6, 15}}, {{0, -2896, -2896}, 0, {15, 6, 8, 16}},
    {{0, -2896, -2896}, 0, {16, 8, 10, 17}}, {{0, -2896, -2896}, 0, {18, 12, 13, 19}}, {{0, -2896, -2896}, 0, {19, 13, 14, 20}},
    {{0, -2896, -2896}, 0, {20, 14, 15, 21}}, {{0, -2896, -2896}, 0, {21, 15, 16, 22}}, {{0, -2896, -2896}, 0, {22, 16, 17, 23}},
};

static TexturedFace s_blade_faces[15] = {
    {0x1304, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068},
    {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068},
    {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068},
    {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068},
    {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068}, {0x1704, 0x42c, 0xd0b068},
};

static u32 *s_colors_a340[15] = {
    s_color_a074, s_color_a084, s_color_a074, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a084,
    s_color_a084, s_color_a084, s_color_a074, s_color_a074, s_color_a074,
};

static Vertex s_blade_2_verts[24] = {
    {-64, -18, 18}, {-166, -144, 144}, {-25, -244, 244}, {0, 0, 0}, {-166, -289, 289}, {-64, -434, 434},
    {-140, -389, 389}, {-76, -497, 497}, {-166, -506, 506}, {-64, -633, 633}, {-140, -624, 624}, {-38, -769, 769},
    {89, -280, 280}, {64, -54, 54}, {12, -425, 425}, {0, -470, 470}, {128, -660, 660}, {0, -805, 805},
    {166, -271, 271}, {115, -117, 117}, {192, -343, 343}, {76, -479, 479}, {192, -633, 633}, {64, -760, 760},
};

static FaceShape s_blade_2_shapes[15] = {
    {{0, -2896, -2896}, 0, {0, 1, 2, 3}}, {{0, -2896, -2896}, 0, {1, 4, 5, 2}}, {{0, -2896, -2896}, 0, {4, 6, 7, 5}},
    {{0, -2896, -2896}, 0, {6, 8, 9, 7}}, {{0, -2896, -2896}, 0, {8, 10, 11, 9}}, {{0, -2896, -2896}, 0, {3, 2, 12, 13}},
    {{0, -2896, -2896}, 0, {2, 5, 14, 12}}, {{0, -2896, -2896}, 0, {5, 7, 15, 14}}, {{0, -2896, -2896}, 0, {7, 9, 16, 15}},
    {{0, -2896, -2896}, 0, {9, 11, 17, 16}}, {{0, -2896, -2896}, 0, {13, 12, 18, 19}}, {{0, -2896, -2896}, 0, {12, 14, 20, 18}},
    {{0, -2896, -2896}, 0, {14, 15, 21, 20}}, {{0, -2896, -2896}, 0, {15, 16, 22, 21}}, {{0, -2896, -2896}, 0, {16, 17, 23, 22}},
};

static u32 *s_colors_a4c0[15] = {
    s_color_a074, s_color_a084, s_color_a074, s_color_a074, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a084, s_color_a074,
    s_color_a074, s_color_a074, s_color_a074, s_color_a084, s_color_a074,
};
u32 **g_blade_colors[3] = {s_colors_a094, s_colors_a340, s_colors_a4c0};
static Vertex s_blade_3_verts[24] = {
    {-102, -63, 63}, {-64, -36, 36}, {-76, -217, 217}, {-192, -280, 280}, {-76, -389, 389}, {-204, -434, 434},
    {-25, -606, 606}, {-179, -552, 552}, {-38, -678, 678}, {-128, -633, 633}, {-12, -841, 841}, {-51, -823, 823},
    {-25, 0, 0}, {0, -235, 235}, {102, -398, 398}, {25, -651, 651}, {38, -760, 760}, {12, -823, 823},
    {12, -27, 27}, {115, -253, 253}, {204, -443, 443}, {204, -552, 552}, {192, -615, 615}, {38, -805, 805},
};

static FaceShape s_blade_3_shapes[15] = {
    {{0, -2896, -2896}, 0, {1, 0, 3, 2}}, {{0, -2896, -2896}, 0, {2, 3, 5, 4}}, {{0, -2896, -2896}, 0, {4, 5, 7, 6}},
    {{0, -2896, -2896}, 0, {6, 7, 9, 8}}, {{0, -2896, -2896}, 0, {8, 9, 11, 10}}, {{0, -2896, -2896}, 0, {12, 1, 2, 13}},
    {{0, -2896, -2896}, 0, {13, 2, 4, 14}}, {{0, -2896, -2896}, 0, {14, 4, 6, 15}}, {{0, -2896, -2896}, 0, {15, 6, 8, 16}},
    {{0, -2896, -2896}, 0, {16, 8, 10, 17}}, {{0, -2896, -2896}, 0, {18, 12, 13, 19}}, {{0, -2896, -2896}, 0, {19, 13, 14, 20}},
    {{0, -2896, -2896}, 0, {20, 14, 15, 21}}, {{0, -2896, -2896}, 0, {21, 15, 16, 22}}, {{0, -2896, -2896}, 0, {22, 16, 17, 23}},
};

TexturedModel g_blade_models[3] = {
    {0, s_blade_1_verts, 24, s_blade_1_shapes, 15, 0, s_blade_faces, 0},
    {0, s_blade_2_verts, 24, s_blade_2_shapes, 15, 0, s_blade_faces, 0},
    {0, s_blade_3_verts, 24, s_blade_3_shapes, 15, 0, s_blade_faces, 0},
};
static u32 s_color_a6a0[4] = {0xc0c0f0, 0xc0c0f0, 0x8080a0, 0x8080a0};
static Vertex s_model_a6e0_verts[4] = {{-512, -640, 0}, {512, -640, 0}, {512, 0, 0}, {-512, 0, 0}};
static Vertex s_fire_verts[4] = {{-512, -19200, 0}, {512, -19200, 0}, {512, 0, 0}, {-512, 0, 0}};
static TexturedModel s_model_a6e0 = {0, s_model_a6e0_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
TexturedModel g_fire_model = {0, s_fire_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
u32 *g_death_beam_colors[2] = {s_color_7f40, s_color_7f50};
static u32 s_color_a720[4] = {0x1000b0, 0x1000b0, 0xf00000, 0xf00000};
static u32 s_color_a730[4] = {0x2000a0, 0x2000a0, 0xe00000, 0xe00000};
static u32 s_color_a740[4] = {0x300090, 0x300090, 0xd00000, 0xd00000};
static u32 s_color_a750[4] = {0x400080, 0x400080, 0xc00000, 0xc00000};
static u32 s_color_a760[4] = {0x500070, 0x500070, 0xb00010, 0xb00010};
static u32 s_color_a770[4] = {0x600060, 0x600060, 0xa00020, 0xa00020};
static u32 s_color_a780[4] = {0x700050, 0x700050, 0x900030, 0x900030};
static u32 s_color_a790[4] = {0x800040, 0x800040, 0x800040, 0x800040};
static u32 s_color_a7a0[4] = {0x900030, 0x900030, 0x700050, 0x700050};
static u32 s_color_a7b0[4] = {0xa00020, 0xa00020, 0x600060, 0x600060};
static u32 s_color_a7c0[4] = {0xb01010, 0xb01010, 0x500070, 0x500070};
static u32 s_color_a7d0[4] = {0xc02000, 0xc02000, 0x400080, 0x400080};
u32 *g_column_colors[12][9] = {
    {s_color_a720, s_color_a720, s_color_a720, s_color_a720, s_color_a720, s_color_a720, s_color_a720, s_color_a720, s_color_a720}, {s_color_a730, s_color_a730, s_color_a730, s_color_a730, s_color_a730, s_color_a730, s_color_a730, s_color_a730, s_color_a730}, {s_color_a740, s_color_a740, s_color_a740, s_color_a740, s_color_a740, s_color_a740, s_color_a740, s_color_a740, s_color_a740}, {s_color_a750, s_color_a750, s_color_a750, s_color_a750, s_color_a750, s_color_a750, s_color_a750, s_color_a750, s_color_a750}, {s_color_a760, s_color_a760, s_color_a760, s_color_a760, s_color_a760, s_color_a760, s_color_a760, s_color_a760, s_color_a760}, {s_color_a770, s_color_a770, s_color_a770, s_color_a770, s_color_a770, s_color_a770, s_color_a770, s_color_a770, s_color_a770}, {s_color_a780, s_color_a780, s_color_a780, s_color_a780, s_color_a780, s_color_a780, s_color_a780, s_color_a780, s_color_a780}, {s_color_a790, s_color_a790, s_color_a790, s_color_a790, s_color_a790, s_color_a790, s_color_a790, s_color_a790, s_color_a790}, {s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0, s_color_a7a0},
    {s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0, s_color_a7b0}, {s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0, s_color_a7c0}, {s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0, s_color_a7d0},
};

static Vertex s_column_verts[16] = {
    {0, -3200, -1920}, {1357, -3200, -1357}, {1357, 0, -1357}, {0, 0, -1920}, {1920, -3200, 0}, {1920, 0, 0},
    {1357, -3200, 1357}, {1357, 0, 1357}, {0, -3200, 1920}, {0, 0, 1920}, {-1357, -3200, 1357}, {-1357, 0, 1357},
    {-1920, -3200, 0}, {-1920, 0, 0}, {-1357, -3200, -1357}, {-1357, 0, -1357},
};

static FaceShape s_column_shapes[8] = {
    {{1567, 0, -3784}, 0, {0, 1, 2, 3}}, {{3784, 0, -1567}, 0, {1, 4, 5, 2}}, {{3784, 0, 1567}, 0, {4, 6, 7, 5}},
    {{1567, 0, 3784}, 0, {6, 8, 9, 7}}, {{-1567, 0, 3784}, 0, {8, 10, 11, 9}}, {{-3784, 0, 1567}, 0, {10, 12, 13, 11}},
    {{-3784, 0, -1567}, 0, {12, 14, 15, 13}}, {{-1567, 0, -3784}, 0, {14, 0, 3, 15}},
};

static TexturedFace s_column_1_faces[8] = {
    {0x1300, 0x58c, 0x10, 78}, {0x1300, 0x58c, 0x10, 79}, {0x1300, 0x58c, 0x10, 80},
    {0x1300, 0x58c, 0x10, 81}, {0x1300, 0x58c, 0x10, 78}, {0x1300, 0x58c, 0x10, 79},
    {0x1300, 0x58c, 0x10, 80}, {0x1300, 0x58c, 0x10, 81},
};

static TexturedFace s_column_2_faces[8] = {
    {0x1300, 0x58c, 0x10, 79}, {0x1300, 0x58c, 0x10, 80}, {0x1300, 0x58c, 0x10, 81},
    {0x1300, 0x58c, 0x10, 78}, {0x1300, 0x58c, 0x10, 79}, {0x1300, 0x58c, 0x10, 80},
    {0x1300, 0x58c, 0x10, 81}, {0x1300, 0x58c, 0x10, 78},
};

static TexturedFace s_column_3_faces[8] = {
    {0x1300, 0x58c, 0x10, 80}, {0x1300, 0x58c, 0x10, 81}, {0x1300, 0x58c, 0x10, 78},
    {0x1300, 0x58c, 0x10, 79}, {0x1300, 0x58c, 0x10, 80}, {0x1300, 0x58c, 0x10, 81},
    {0x1300, 0x58c, 0x10, 78}, {0x1300, 0x58c, 0x10, 79},
};

static TexturedFace s_column_4_faces[8] = {
    {0x1300, 0x58c, 0x10, 81}, {0x1300, 0x58c, 0x10, 78}, {0x1300, 0x58c, 0x10, 79},
    {0x1300, 0x58c, 0x10, 80}, {0x1300, 0x58c, 0x10, 81}, {0x1300, 0x58c, 0x10, 78},
    {0x1300, 0x58c, 0x10, 79}, {0x1300, 0x58c, 0x10, 80},
};

TexturedModel g_column_models[4] = {
    {0x1e000, s_column_verts, 16, s_column_shapes, 8, 0, s_column_1_faces, 0},
    {0x1e000, s_column_verts, 16, s_column_shapes, 8, 0, s_column_2_faces, 0},
    {0x1e000, s_column_verts, 16, s_column_shapes, 8, 0, s_column_3_faces, 0},
    {0x1e000, s_column_verts, 16, s_column_shapes, 8, 0, s_column_4_faces, 0},
};
u32 s_color_ad40[4] = {0x60f8, 0x60f8, 0xd0f8, 0xd0f8};
static Vertex s_drift_verts[12] = {
    {-128, -192, 0}, {128, -192, 0}, {128, 64, 0}, {-128, 64, 0}, {-192, -64, 0}, {64, -64, 0},
    {64, 192, 0}, {-192, 192, 0}, {-192, -192, 0}, {64, -192, 0}, {64, 64, 0}, {-192, 64, 0},
};

static FaceShape s_drift_shapes[3] = {
    {{0, 0, -4096}, 0, {0, 1, 2, 3}}, {{0, 0, -4096}, 0, {4, 5, 6, 7}}, {{0, 0, -4096}, 0, {8, 9, 10, 11}},
};

static TexturedFace s_drift_faces[3] = {
    {0x1300, 0x50c, 0xe, 38}, {0x1300, 0x50c, 0xe, 38}, {0x1300, 0x50c, 0xe, 38},
};
TexturedModel g_drift_model = {0, s_drift_verts, 12, s_drift_shapes, 3, 0, s_drift_faces, 0};

/* What is seen for each kind of force. */
void *g_force_effects[9] = {short_streaks, fires, blades, puff, lights, streaks, drops, howl, 0};

Vec3 g_light_places[12] = {
    {0x2000, 0x7000, -0x4000}, {-0x7000, -0x3000, -0x4000}, {0xc000, -0x8000, -0x4000}, {-0x2000, -0x5000, -0x4000},
    {-0xd000, 0x9000, -0x4000}, {0xa000, 0xc000, -0x4000}, {-0x3000, 0x2000, -0x4000}, {0x5000, -0xb000, -0x4000},
    {-0x8000, 0xe000, -0x4000}, {0x9000, -0x1000, -0x4000}, {-0xe000, -0xa000, -0x4000}, {0x6000, 0x3000, -0x4000},
};
u16 g_light_pictures[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
s32 g_light_ways[4] = {0x1000, 0x2000, 0x6000, 0xe000};
s32 g_drop_sizes[8] = {0x999, 0xccc, 0x1000, 0x1199, 0xe66, 0x666, 0x1333, 0x1000};
s32 g_drop_places[4][2] = {{-0xd000, -0x3000}, {0x5000, -0xa000}, {-0x4000, -0xc000}, {0x9000, -0x5000}};
s32 g_drop_speeds[4] = {0x147, 0xa3, 0x266, 0x1c2};
u16 g_shot_pictures[4] = {2, 1, 0, 1};
FeatherStart g_feather_starts[6] = {
    {-0x3000, -0x28000}, {0x4000, -0x2b000}, {-0x5000, -0x26000}, {0x2000, -0x2f000}, {-0x6000, -0x23000}, {0x8000, -0x32000},
};

/* How long, which ring, which picture. */
u16 g_howl_steps[18] = {2, 6, 0, 4, 4, 0, 6, 2, 0, 5, 0, 2, 3, 0, 4, 1, 0, 6};
s32 g_blade_turns[6] = {0x2a0, 0xab0, 0x5a0, 0x0, 0x7e0, 0xde0};
s32 g_blade_places[3] = {-0x20000, -0x18000, -0x10000};
s32 g_blade_sizes[6] = {0x1800, 0x1900, 0x1b00, 0x1800, 0x1800, 0x1c00};
u16 g_shard_speeds[4] = {0, 1, 2, 0};
TexturedModel g_sparkle_model = {0, s_sparkle_verts, 4, s_square_shapes, 1, 0, s_square_a_faces, 0};
static Vertex s_death_ray_verts[4] = {{-32, 0, 0}, {0, -800, 0}, {0, -800, 0}, {32, 0, 0}};
static TexturedFace s_death_ray_faces[1] = {{0x1104, 0x42c, 0x808080}};
TexturedModel g_death_ray_model = {0, s_death_ray_verts, 4, s_square_shapes, 1, 0, s_death_ray_faces, 0};
u32 g_colors_done[2][2] = {0};
