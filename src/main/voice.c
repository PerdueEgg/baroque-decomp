#define sound_play sound_play_elsewhere                 /* the other files think that it takes numbers of 32 bits */
#include "globals.h"
#include "story.h"
#undef sound_play
#include "file.h"
#include "sound_tables.h"

/* The sound effects. There are two kinds. Samples (numbers 0xbbnn: entry nn of bank bb) go straight to one of four voices
 * of the sound chip. Sequences (0xaann) are short pieces that Sony's library plays, in five places of their own.
 * Every sound that is running has a channel: 0 to 3 = the samples, 4 to 8 = the sequences. */

#define SAMPLES 4
#define SEQUENCES 5
#define CHANNELS 9
#define BANKS 6
#define VOICE 18                /* the first voice for samples; the library has the ones below it */

typedef struct {
    u16 sound;                  /* 0x00: 0 = free */
    Actor *from;                /* 0x04 */
    u16 flags;                  /* 0x08: 1 = stop it, 0x20 = new, 0x80 = start it, 0x200 = stays at x, z, 0x800 = likewise */
    s32 x, z;                   /* 0x0c */
    u16 side;                   /* 0x14: 0x40 = in the middle */
    s16 volume;                 /* 0x16: in 100 */
    u16 time;                   /* 0x18 */
} Channel;
typedef struct { s16 id, which, piece; } Sequence;      /* -1 = nothing */

extern Channel g_channels[CHANNELS];                    /* 0x800821a4 */
extern Sequence g_sequences[SEQUENCES];                 /* 0x80069b10 */
extern Effect g_effects[];                              /* 0x80061180: the sounds 0xaann */
extern u8 g_effect_times[];                             /* 0x80061474 */
extern __declspec(data) u8 g_sample_active[BANKS];      /* 0x8007c928 */
extern __declspec(data) u16 g_banks_wanted[BANKS];      /* 0x8007c930 */
extern __declspec(data) u32 g_sample_memory[BANKS];     /* 0x8007c93c: where the sound chip keeps bank 0 and the others */
extern __declspec(data) u8 g_bank_loaded[BANKS];        /* 0x8007c954 */
extern __declspec(data) u16 g_bank_ids[BANKS];          /* 0x8007c95c */
extern __declspec(data) u32 g_bank_offsets[BANKS - 1];  /* 0x8007c968 */
extern __declspec(data) u8 g_sample_priority[BANKS];    /* 0x8007c97c */
extern __declspec(data) Sample *g_bank_lists[BANKS];    /* 0x800822a0 */
extern __declspec(data) u16 g_bank_numbers[BANKS];      /* 0x800822b8 */
extern __declspec(data) BankFile g_bank_files[];        /* 0x8005f934 */
extern __declspec(data) CdTrack g_cd_tracks[];          /* 0x80061e48: from sound 0x28cd on */
extern u8 g_effect_volume, g_sample_volume, g_cd_volume, g_mono;
extern u8 g_cd_fading;
extern u16 g_cd_next;
extern s16 g_cd_fade, g_wind_timer;
extern u32 g_bank_free;
extern u16 g_cd_playing, g_sound_wanted;
extern s32 g_cd_start, g_cd_position, g_cd_end;
extern u8 g_music_setting;
extern s32 g_voices_kept;
extern __declspec(data) s16 g_shake_angle;              /* 0x800c0672: the way the camera looks */
extern __declspec(data) u16 g_ears_time;
extern __declspec(data) void *g_task;
extern __declspec(data) s32 g_game_flags;
extern s32 vector_distance(VECTOR *a, VECTOR *b);
extern void cd_music_stop(void);
extern void cd_music_restart(void);
extern s32 file_seek_fast(s32 file, u32 offset);
extern s32 file_read(u32 file, void *to);
extern void bzero(void *at, s32 size);
extern s32 direction_of_place(s32 x, s32 z);

void bank_load(u16 bank, u16 place);
void room_sounds_update(u16 region);
void sound_play(u16 sound, u16 how, s32 source);
s32 cd_music_play(u8 track);
void sound_banks_setup(s32 again);

#define SEQUENCE_OF(sound) g_sequences[g_effects[(sound) & 0xff].place]

void channel_clear(u16 n) {
    g_channels[n].from = 0;
    g_channels[n].sound = 0;
    g_channels[n].flags = 0;
    g_channels[n].time = 0;
}

s32 player_distance(s32 x, s32 z) {
    VECTOR player, place;
    place.vy = player.vy = 0;
    place.vx = x;
    place.vz = z;
    player.vx = g_player.x;
    player.vz = g_player.z;
    return vector_distance(&player, &place);
}

u16 direction_heard(s32 x, s32 z) {
    u16 way, camera;
    way = direction_of_place(x, z);
    camera = g_shake_angle >> 4;
    way -= camera;
    way &= 0xff;
    return way;
}

/* Sets the side and the volume of a sequence, from where the sound comes. */
void sequence_place(u16 place, s32 x, s32 z, u16 fall) {
    s16 distance = player_distance(x, z) >> 12;
    u8 side;                    /* "distance" becomes the volume further down */
    if (place < 3 && distance > 0x212) {
        g_channels[place + 4].flags |= 1;
        return;
    }
    if (g_mono == 0) {
        side = direction_heard(x, z) + 0x40;
        if (place < 3) {
            if (side >= 0x80) {
                side = (side ^ 0xff) + 1;
                if (side == 0x80) {
                    side = 0x7f;
                }
            }
        } else {
            side >>= 1;
            if (side > 0x40) {
                side = (side ^ 0x7f) + 1;
            }
            side += 0x20;
        }
        g_channels[place + 4].side = side;
    } else {
        side = 0x40;
        g_channels[place + 4].side = side;
    }
    if (place == 3 || place == 4) {
        distance = 0x6b - distance / fall;
    } else {
        distance = 0x93 - distance / fall;
    }
    distance = distance * g_effect_volume / 100;
    if (distance > 0x7e) {
        distance = 0x7f;
    } else if (distance < 0) {
        distance = 1;
    }
    g_channels[place + 4].volume = distance;
}

/* The same for a sample. */
void sample_place(u16 n, s32 x, s32 z) {
    s32 fall = 2;
    s16 distance = player_distance(x, z) >> 12;
    s8 side;
    s32 to_the_right;
    s16 volume, left, right;
    if (g_channels[n].flags & 0x800) {
        fall = 0x20;
    } else if (distance > 0x212) {
        SpuSetKey(0, 1 << (n + VOICE));
        g_sample_active[n] &= ~1;
        channel_clear(n);
        return;
    }
    if (g_mono == 0) {
        side = direction_heard(x, z) + 0x40;
        if (side == -0x80) {
            side = 0x7f;
        }
        if (side < 0) {
            side = (side ^ 0xff) + 1;
        }
        side /= 4;
        if (side < 0) {
            side = 0;
        } else if (side > 0x1f) {
            side = 0x1f;
        }
    }
    distance = -(distance / fall) + 0x17c;
    if (distance > 0x15d) {
        volume = 0x15e;
    } else if (distance < 0) {
        volume = 0;
    } else {
        volume = distance;
    }
    volume = volume * 0x3fff / 350;
    volume = volume * g_sample_volume / 100;
    if (g_mono == 0) {
        to_the_right = side;
        left = (0x20 - to_the_right) * volume / 32;
        right = to_the_right * volume / 32;
    } else {
        left = volume;
        right = volume;
    }
    SpuSetVoiceVolume(n + VOICE, left, right);
}

/* Music from the CD fades out, and then the next one starts. */
void cd_music_fade(void) {
    s32 volume;
    if (g_cd_fading) {
        if (g_cd_fade > 0) {
            volume = g_cd_volume * g_cd_fade / 127;
            SsSetSerialVol(0, volume, volume);
            SsSetSerialAttr(0, 0, 1);
            g_cd_fade -= 10;
        } else {
            CdControlB(8, 0, 0);
            g_cd_playing = 0;
            volume = g_cd_volume * 0x7f / 127;
            SsSetSerialVol(0, volume, volume);
            SsSetSerialAttr(0, 0, 1);
            g_cd_fade = 0;
            g_cd_fading = 0;
            if (g_cd_next) {
                cd_music_play((g_cd_next >> 8) & 0xff);
                g_sound_wanted = g_cd_next;
            } else {
                g_sound_wanted = 0;
            }
        }
    }
}

s32 cd_music_play(u8 track) {
    u8 parameter[2];
    FileInfo *file;
    s32 volume;
    SsSetMVol(0x7f, 0x7f);
    volume = g_cd_volume * 0x7f / 127;
    SsSetSerialVol(0, volume, volume);
    SsSetSerialAttr(0, 0, 1);
    file = &g_file_table[g_cd_tracks[track - 0x28].file];
    parameter[0] = 1;
    parameter[1] = g_cd_tracks[track - 0x28].channel;
    CdControl(CdlSetfilter, parameter, 0);
    g_cd_position = g_cd_start = CdPosToInt(&file->pos);
    g_cd_end = g_cd_start + (file->size >> 11);
    g_cd_end -= 0x82;
    g_cd_playing = 1;
    file_seek_fast(g_cd_tracks[track - 0x28].file, 0);
    cd_music_restart();
    return 0;
}

/* Gives a sequence's place free, and closes the piece unless another place is still using it. */
#define SEQUENCE_STOP(n, k)                                                                                     \
    SsSepStop(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which);                     \
    for (k = 0; k < SEQUENCES; k++) {                                                                           \
        if (k != g_effects[g_channels[n].sound & 0xff].place                                                    \
            && g_sequences[k].piece == SEQUENCE_OF(g_channels[n].sound).piece) {                                \
            break;                                                                                              \
        }                                                                                                       \
    }                                                                                                           \
    if (k == SEQUENCES) {                                                                                       \
        SsSepClose(SEQUENCE_OF(g_channels[n].sound).id);                                                        \
    }
#define SEQUENCE_FREE(n)                                                                                        \
    SEQUENCE_OF(g_channels[n].sound).piece = -1;                                                                \
    SEQUENCE_OF(g_channels[n].sound).id = -1;                                                                   \
    SEQUENCE_OF(g_channels[n].sound).which = -1

void effects_stop(void) {
    u16 n, k;
    for (n = 0; n < 5; n++) {
        if (g_sample_active[n] & 1) {
            if (n == 0) {
                SpuSetKey(0, 1 << (n + VOICE));
            } else if (n == 4) {
                cd_music_stop();
            } else {
                SpuSetKey(0, 1 << (n + VOICE));
            }
            g_sample_active[n] = 0;
        }
    }
    for (n = 4; n < CHANNELS; n++) {
        if (g_channels[n].sound) {
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SEQUENCE_STOP(n, k)
            }
            SEQUENCE_FREE(n);
            g_channels[n].sound = 0;
            g_channels[n].flags = 0;
            g_channels[n].from = 0;
        }
    }
}

/* The sizes of the samples, in the order in which they lie in their bank. */
extern u16 g_sample_sizes_0[];                          /* 0x80061c24: bank 1, which is always there */
extern u16 *g_sample_sizes[];                           /* 0x80061dac */

s32 sample_play(u16 sound, u16 n) {
    SpuVoiceAttr attr;
    u32 at = 0;
    u16 bank;
    long volume;
    long i;
    u16 *sizes;
    if ((sound & 0xff00) != 0x100) {
        for (bank = 1; bank < BANKS; bank++) {
            if ((sound & 0xff00) == g_bank_ids[bank]) {
                break;
            }
        }
        if (bank == BANKS) {
            return 1;
        }
        sizes = g_sample_sizes[((sound >> 8) & 0xff) - 1];
        for (i = 0; i < (sound & 0xff); i++) {
            at += sizes[i];
        }
        attr.mask = 0xff93;
        attr.pitch = 0x800;
        attr.a_mode = attr.s_mode = 1;
        attr.r_mode = 3;
        attr.ar = attr.dr = attr.sr = attr.sl = 0;
        attr.rr = 8;
        attr.volume.left = g_sample_volume * 0x3fff / 100;
        attr.volume.right = g_sample_volume * 0x3fff / 100;
        attr.voice = 1 << (n + VOICE);
        attr.addr = at + ((u32)g_sample_memory[1] + g_bank_offsets[bank - 1]);
        SpuSetKeyOnWithAttr(&attr);
    } else {
        for (i = 0; i <= (sound & 0xff); i++) {
            at += g_sample_sizes_0[i];
        }
        attr.mask = 0xff90;
        attr.pitch = 0x400;
        attr.a_mode = attr.s_mode = 1;
        attr.r_mode = 3;
        attr.ar = attr.dr = attr.sr = attr.sl = 0;
        attr.rr = 8;
        attr.voice = 1 << (n + VOICE);
        attr.addr = (u32)g_sample_memory[0] + at;
        SpuSetKeyOnWithAttr(&attr);
    }
    return 0;
}

/* First time (0): finds memory for the banks and loads the one that is always there. Later: forgets samples that have
 * run out. */
void sound_banks_setup(s32 again) {
    SpuVoiceAttr attr;
    u16 n;
    if (again == 0) {
        attr.mask = 0xff93;
        attr.ar = attr.dr = attr.sr = attr.rr = 0;
        g_bank_loaded[0] = g_bank_loaded[1] = g_bank_loaded[2] = g_bank_loaded[3] = g_bank_loaded[4] = g_bank_loaded[5] = 0;
        attr.sl = 15;
        attr.pitch = 0x800;
        attr.a_mode = attr.s_mode = 1;
        attr.r_mode = 3;
        g_sample_memory[0] = SpuMalloc(0x29da0);
        g_sample_memory[1] = SpuMalloc(0x24000);
        if (g_sample_memory[1] != -1) {
            attr.volume.left = 0x3fff;
            attr.volume.right = 0x3fff;
            attr.voice = 0x80000;
            attr.addr = g_sample_memory[1];
            SpuSetVoiceAttr(&attr);
        }
        for (n = 0; n < BANKS; n++) {
            g_banks_wanted[n] = 0;
        }
        bank_load(0x100, 0);
    } else {
        for (n = 0; n < SAMPLES; n++) {
            if ((g_sample_active[n] & 1) && !(g_channels[n].flags & 0x80) && n != 0 && n != 4 && !(g_voices_kept & (1 << (n + 19)))) {
                g_sample_active[n] = 0;
            }
        }
    }
}

void bank_load(u16 bank, u16 place) {
    u16 n;
    s32 size;
    BankFile *file;
    if (bank) {
        file = &g_bank_files[bank >> 8];
        if ((bank & 0xff) == 0xcd) {
            cd_music_play((bank >> 8) & 0xff);
            return;
        }
        if (place) {
            for (n = 1; n < BANKS; n++) {
                if (g_bank_loaded[n] == 0) {
                    break;
                }
            }
            place = n;
        }
        if (g_bank_loaded[place] == 0) {
            if (place == 0) {
                size = file_read(file->file, (void *)0x80151800);
                SpuSetTransferStartAddr(g_sample_memory[0]);
                SpuWrite((void *)0x80151800, size);
                SpuIsTransferCompleted(1);
                bzero((void *)0x80151800, size);
            } else {
                g_bank_offsets[place - 1] = g_bank_free;
                size = file_read(file->file, (void *)0x801e4800);
                bzero((void *)(size + 0x801e4800), 0xe000 - size);
                SpuSetTransferStartAddr(g_sample_memory[1] + g_bank_free);
                SpuWrite((void *)0x801e4800, size);
                SpuIsTransferCompleted(1);
                g_bank_free += (size + 0x3f) & ~0x3f;
            }
            g_bank_ids[place] = bank;
            g_bank_numbers[place] = bank & 0xff00;
            g_bank_lists[place] = file->list;
            g_bank_loaded[place] = 1;
        }
    } else {
        if (place) {
            place = 1;
        }
        for (n = place; n < BANKS; n++) {
            if (g_bank_loaded[n]) {
                g_bank_loaded[n] = 0;
                g_bank_ids[place] = 0;
            }
        }
    }
}

/* Starts a sound. how: 0, 4 = the music on the CD changes, 0x100 = stop it, 0x200 = it stays where "from" is now, 0x800 =
 * it comes from one certain place. from: an Actor, or 0. Sound 0 = silence. */
void sound_play(u16 sound, u16 how, s32 source) {
    Actor *from = (Actor *)source;
    u16 number = sound & 0xff;
    u16 bank = sound & 0xff00;
    u16 n, k, old, voice;
    u32 index;
    Sample *sample;
    switch (how) {
    case 0x100:
        for (n = 0; n < CHANNELS; n++) {
            if (sound == g_channels[(u32)n].sound) {
                if (n < SAMPLES) {
                    if (n == 0) {
                        SpuSetKey(0, 1 << VOICE);
                    }
                    g_sample_active[(u32)n] = 0;
                    channel_clear(n);
                    return;
                }
                g_channels[(u32)n].flags = 1;
                return;
            }
        }
        return;
    case 4:
        if (g_ears_time == 0) {
            g_cd_fade = 0x7f;
        } else {
            g_cd_fade = 0x50;
        }
        g_cd_next = sound;
        g_cd_fading = 1;
        return;
    }
    if (sound == 0) {
        effects_stop();
        return;
    }
    if (g_next_program == 0 && !g_task && g_ears_time != 0 && (sound & 0xff) != 0xcd) {
        return;
    }
    if (from && player_distance(from->x, from->z) > 0x1f4000) {
        return;
    }
    if (bank == 0) {
        return;
    }
    if (bank == 0xaa00) {
        old = g_channels[g_effects[number].place + 4].sound;
        index = number;
        if (old && g_effects[number].place < 3 && g_effects[old & 0xff].priority < g_effects[number].priority) {
            return;
        }
        if (old) {
            if (SEQUENCE_OF(old).id != -1) {
                SsSepStop(SEQUENCE_OF(old).id, SEQUENCE_OF(old).which);
                for (k = 0; k < SEQUENCES; k++) {
                    if (k != g_effects[old & 0xff].place && g_sequences[k].piece == SEQUENCE_OF(old).piece) {
                        break;
                    }
                }
                if (k == SEQUENCES) {
                    SsSepClose(SEQUENCE_OF(old).id);
                }
                SEQUENCE_OF(old).piece = -1;
                SEQUENCE_OF(old).which = -1;
                SEQUENCE_OF(old).id = -1;
            }
        }
        g_channels[g_effects[number].place + 4].from = from;
        g_channels[g_effects[number].place + 4].sound = sound;
        g_channels[g_effects[number].place + 4].time = g_effect_times[index];
        if (g_channels[g_effects[number].place + 4].time != 0xff) {
            g_channels[g_effects[number].place + 4].time += 2;
        }
        g_channels[g_effects[number].place + 4].flags = 0;
        if (how == 0x200) {
            g_channels[g_effects[number].place + 4].x = from->x;
            g_channels[g_effects[number].place + 4].z = from->z;
            g_channels[g_effects[number].place + 4].flags |= 0x200;
        } else if (from) {
            sequence_place(g_effects[number].place, from->x, from->z, 4);
        }
        g_channels[g_effects[number].place + 4].flags |= 0xa0;
        return;
    }
    n = 0;
    if (number == 0xcd) {
        if (g_music_setting) {
            bank_load(sound, 1);
        }
    } else {
        for (; n < BANKS; n++) {
            if (bank == g_bank_numbers[n]) {
                break;
            }
        }
        if (n == BANKS) {
            return;
        }
        sample = &g_bank_lists[n][number];
        voice = sample->voice;
        if ((g_sample_active[voice] & 1) && g_sample_priority[voice] < sample->priority) {
            return;
        }
        if ((g_sample_active[voice] & 1) && sound == g_channels[voice].sound) {
            if (SpuGetKeyStatus(1 << (voice + VOICE)) == 1) {
                SpuSetKey(0, 1 << (voice + VOICE));
            }
        }
        g_sample_priority[voice] = sample->priority;
        g_sample_active[voice] |= 1;
        g_channels[voice].from = from;
        g_channels[voice].sound = sound;
        if (how == 0x800) {
            g_channels[voice].x = 0xff900000;
            g_channels[voice].z = 0x1040000;
        } else if (from) {
            g_channels[voice].x = from->x;
            g_channels[voice].z = from->z;
        } else {
            g_channels[voice].x = 0;
            g_channels[voice].z = 0;
        }
        g_channels[voice].flags = how | 0x80;
        if (from) {
            if (g_channels[voice].flags & 0xa00) {
                sample_place(voice, g_channels[voice].x, g_channels[voice].z);
            } else {
                sample_place(voice, from->x, from->z);
            }
        }
    }
}

/* Once a frame: starts, moves and forgets the samples. */
void samples_update(void) {
    u16 n;
    Actor *from;
    s32 volume;
    cd_music_fade();
    for (n = 0; n < SAMPLES; n++) {
        from = g_channels[n].from;
        if (g_channels[n].flags & 0x80) {
            sample_play(g_channels[n].sound, n);
            g_channels[n].flags ^= 0x80;
            if (from) {
                if (g_channels[n].flags & 0xa00) {
                    sample_place(n, g_channels[n].x, g_channels[n].z);
                } else {
                    sample_place(n, from->x, from->z);
                }
            } else {
                volume = g_sample_volume * 0x3fff / 100;
                SpuSetVoiceVolume(n + VOICE, volume, volume);
            }
        } else if (g_channels[n].sound) {
            if ((g_channels[n].sound & 0xff00) != 0x100) {
                if (SpuGetKeyStatus(1 << (n + VOICE)) != 3) {
                    if (from) {
                        if (g_channels[n].flags & 0xa00) {
                            sample_place(n, g_channels[n].x, g_channels[n].z);
                        } else {
                            sample_place(n, from->x, from->z);
                        }
                    }
                } else {
                    if (SpuGetKeyStatus(1 << (n + VOICE)) == 3) {
                        SpuSetKey(0, 1 << (n + VOICE));
                    }
                    g_sample_active[n] = 0;
                    channel_clear(n);
                }
            } else {
                if (SpuGetKeyStatus(1 << (n + VOICE)) == 3) {
                    SpuSetKey(0, 1 << (n + VOICE));
                    g_sample_active[n] = 0;
                    channel_clear(n);
                } else if (from && !(g_channels[n].flags & 0x200)) {
                    sample_place(n, from->x, from->z);
                } else if (g_channels[n].x || g_channels[n].z) {
                    sample_place(n, g_channels[n].x, g_channels[n].z);
                } else {
                    volume = g_sample_volume * 0x3fff / 100;
                    SpuSetVoiceVolume(n + VOICE, volume, volume);
                }
            }
        }
    }
}

/* In region 0: the wind, every 200 frames. */
void wind_update(u16 region) {
    if (region == 0 && --g_wind_timer <= 0) {
        g_wind_timer = 200;
        sound_play(0x2500, 0x800, (s32)g_actors);
    }
}

extern u16 g_room_sounds[2];                            /* 0x800684f8: the two being played */
extern u16 g_room_sound_pair;                           /* 0x80068dac */

void effects_clear(void) {
    u16 n;
    for (n = 0; n < BANKS; n++) {
        g_sample_memory[n] = 0;
        g_sample_priority[n] = 0;
        g_sample_active[n] = 0;
        g_bank_lists[n] = 0;
        g_bank_numbers[n] = 0;
        g_bank_ids[n] = 0;
        g_banks_wanted[n] = 0;
    }
    for (n = 0; n < SEQUENCES; n++) {
        g_sequences[n].piece = -1;
        g_sequences[n].which = -1;
        g_sequences[n].id = -1;
    }
    for (n = 0; n < sizeof(g_channels); n++) {
        ((u8 *)g_channels)[n] = 0;
    }
    g_cd_fade = 0;
    g_cd_next = 0;
    g_wind_timer = 0;
    sound_banks_setup(0);
    effects_stop();
    bank_load(0, 1);
}

void sound_end(void) {
    s32 n, k;
    for (n = 4; n < CHANNELS; n++) {
        if (g_channels[n].sound) {
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SEQUENCE_STOP(n, k)
                SEQUENCE_FREE(n);
            }
            g_channels[n].sound = 0;
            g_channels[n].flags = 0;
            g_channels[n].from = 0;
        }
    }
    SpuFree(g_sample_memory[0]);
    SpuFree(g_sample_memory[1]);
    SpuFree(g_sample_memory[4]);
    SpuFree(g_sample_memory[5]);
    g_room_sounds[0] = g_room_sound_pair = g_wind_timer = g_room_sounds[1] = 0;
}

/* The bank lists of a region: four banks for every floor. Region 2 has lists for each stretch of ten floors. */
extern u16 *g_region_banks[];                           /* 0x80061bb4 */

void banks_choose(u16 region) {
    u16 kind = region >> 8;
    u16 *list;
    u16 n, k, bank;
    region &= 0xff;                                     /* now only the floor */
    if (kind == 1) {
        if (g_progress.flags & STORY_FLOOR_BOTTOM) {
            region = 0x20;
        } else if (g_progress.flags & STORY_FLOOR_FALLEN) {
            if (g_progress.region == 0x115) {
                region = 0x21;
            } else if (g_progress.region == 0x124) {
                region = 0x1f;
            } else {
                region = 0x22;
            }
        } else if (region > 12 && region < 17 && !(g_game_flags & 0x400000)) {
            region = region + 22;
        }
    }
    g_bank_free = 0;
    if (kind == 2) {
        if (g_progress.flags & STORY_END_4) {
            list = g_region_banks[kind];
            if (region < 10) {
                list += 3 * 4;
            } else if (region < 20) {
                list += 4 * 4;
            } else if (region < 30) {
                list += 5 * 4;
            } else if (region < 40) {
                list += 6 * 4;
            } else if (region < 50) {
                list += 7 * 4;
            } else if (region < 60) {
                list += 8 * 4;
            } else if (region < 70) {
                list += 9 * 4;
            } else if (region < 80) {
                list += 10 * 4;
            } else if (region < 90) {
                list += 11 * 4;
            } else {
                list += 12 * 4;
            }
        } else {
            switch (g_progress.visit) {
            case 0: list = g_region_banks[kind]; break;
            case 1: list = g_region_banks[kind] + 1 * 4; break;
            case 2: list = g_region_banks[kind] + 2 * 4; break;
            }
        }
    } else {
        list = g_region_banks[kind] + region * 4;
    }
    for (n = 0; n < 4; n++) {
        if (list[n] == 0) {
            break;
        }
        bank = list[n];
        for (k = 0; k < BANKS; k++) {
            if (g_banks_wanted[k] == 0) {
                g_banks_wanted[k] = bank;
                break;
            }
        }
    }
    for (n = 0; n < BANKS; n++) {
        if (g_banks_wanted[n]) {
            bank_load(g_banks_wanted[n], 1);
        }
    }
}

/* The way from one place to another, in 256 steps. The angle within an eighth of a circle comes from a table. */
typedef union { s16 value; s8 part[2]; } Split;
extern s16 g_angle_steps[32];                           /* 0x80061e5c */
#define UNITS(x) (((x) >> 12) + 1 + 0x7fff)

s32 direction_of_place(s32 x, s32 z) {
    Split across, along;
    u16 way;
    u16 n;                 /* n is also used for swapping the two */
    way = 0x40;
    across.value = UNITS(x) - UNITS(g_player.x);
    if (across.value < 0) {
        across.value = -across.value;
        way = 0x80;
    }
    along.value = UNITS(g_player.z) - UNITS(z);
    if (along.value < 0) {
        along.value = -along.value;
        way ^= 0x40;
    }
    if (!(way & 0x40)) {
        n = across.value;
        across.value = along.value;
        along.value = n;
    }
    if (along.value >= across.value) {
        way |= 0x20;
        if (across.value == along.value) {
            return way;
        }
        n = across.value;
        across.value = along.value;
        along.value = n;
    }
    while (across.part[1] | along.part[1]) {
        across.value >>= 1;
        along.value >>= 1;
    }
    across.value = (along.value << 8) / across.value;
    n = 0;
    while (across.value >= g_angle_steps[(u32)n]) {
        n++;
        if (n >= 32) {
            if ((long)way & 0x20) {
                return way;
            }
            way = ((long)way + n) & 0xff;
            return way;
        }
    }
    if (way & 0x20) {
        n = (n ^ 0x1f) + 1;
    }
    way = (way + n) & 0xff;
    return way;
}

/* Stops what sounds in rooms, when the floor changes. */
void sound_change_region(u16 region) {
    u16 n, k;
    g_bank_loaded[1] = g_bank_loaded[2] = g_bank_loaded[3] = g_bank_loaded[4] = g_bank_loaded[5] = 0;
    for (n = 1; n < BANKS; n++) {
        g_banks_wanted[n] = 0;
    }
    banks_choose(region);
    for (n = 7; n < CHANNELS; n++) {
        if (g_channels[n].sound) {
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SsSepStop(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which);
                for (k = 0; k < SEQUENCES; k++) {
                    if (k != g_effects[g_channels[n].sound & 0xff].place && g_sequences[k].piece == SEQUENCE_OF(g_channels[n].sound).piece) {
                        break;
                    }
                }
            }
            if (k == SEQUENCES && SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SsSepClose(SEQUENCE_OF(g_channels[n].sound).id);
            }
            SEQUENCE_FREE(n);
            g_channels[n].sound = 0;
            g_channels[n].flags = 0;
            g_channels[n].from = 0;
        }
    }
    g_room_sounds[0] = g_room_sound_pair = g_wind_timer = g_room_sounds[1] = 0;
    g_cd_next = g_cd_fade = 0;
}

void sound_leave_region(void) {
    u16 n, k;
    g_bank_loaded[1] = g_bank_loaded[2] = g_bank_loaded[3] = g_bank_loaded[4] = g_bank_loaded[5] = 0;
    for (n = 1; n < BANKS; n++) {
        g_banks_wanted[n] = 0;
    }
    for (n = 7; n < CHANNELS; n++) {
        if (g_channels[n].sound) {
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SsSepStop(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which);
                for (k = 0; k < SEQUENCES; k++) {
                    if (k != g_effects[g_channels[n].sound & 0xff].place && g_sequences[k].piece == SEQUENCE_OF(g_channels[n].sound).piece) {
                        break;
                    }
                }
            }
            if (k == SEQUENCES && SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SsSepClose(SEQUENCE_OF(g_channels[n].sound).id);
            }
            SEQUENCE_FREE(n);
            g_channels[n].sound = 0;
            g_channels[n].flags = 0;
            g_channels[n].from = 0;
        }
    }
}

/* Once a frame: starts, moves and ends the sequences. */
extern u8 g_sequence_data[];                            /* 0x80069b30 */
extern s32 g_piece_offsets[];                           /* 0x80061bec: where a piece is in it */
extern u8 g_piece_counts[];                             /* 0x80061bdc: how many sequences it has */
extern s16 g_vab;

void sequences_update(void) {
    u16 n;
    u16 k;
    Actor *from;
    s16 left;
    s16 right;
    for (n = 4; n < CHANNELS; n++) {
        from = g_channels[n].from;
        if (g_channels[n].flags & 1) {
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SEQUENCE_STOP(n, k)
                SEQUENCE_FREE(n);
            }
            g_channels[n].sound = 0;
            g_channels[n].flags = 0;
            g_channels[n].from = 0;
            return;
        }
        if (from || (n >= 7 && g_room_sounds[n - 7])) {
            left = (s16)((0x7f - g_channels[n].side) * (g_channels[n].volume * 0x7f / 100)) / 100;
            right = (s16)(g_channels[n].side * (g_channels[n].volume * 0x7f / 100)) / 100;
            if (SEQUENCE_OF(g_channels[n].sound).id != -1) {
                SsSepSetVol(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which, left, right);
            }
        }
        if (g_channels[n].flags & 0x80) {
            for (k = 0; k < SEQUENCES; k++) {
                if (g_sequences[k].piece == g_effects[g_channels[n].sound & 0xff].piece) {
                    SEQUENCE_OF(g_channels[n].sound).id = g_sequences[k].id;
                    break;
                }
            }
            if (k == SEQUENCES) {
                for (k = 0; k < SEQUENCES; k++) {
                    if (g_sequences[k].piece == -1) {
                        break;
                    }
                }
                if (k == SEQUENCES) {
                    return;
                }
                SEQUENCE_OF(g_channels[n].sound).id = SsSepOpen(&g_sequence_data[g_piece_offsets[g_effects[g_channels[n].sound & 0xff].piece]], g_vab, g_piece_counts[g_effects[g_channels[n].sound & 0xff].piece]);
                if (SEQUENCE_OF(g_channels[n].sound).id == -1) {
                    SEQUENCE_FREE(n);
                    g_channels[n].sound = 0;
                    g_channels[n].flags = 0;
                    g_channels[n].from = 0;
                    return;
                }
            }
            SEQUENCE_OF(g_channels[n].sound).piece = g_effects[g_channels[n].sound & 0xff].piece;
            SEQUENCE_OF(g_channels[n].sound).which = g_effects[g_channels[n].sound & 0xff].which;
            if (!from && n != 4 && n < 7) {
                left = g_effect_volume * 0x7f / 100;
                SsSepSetVol(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which, left, left);
            } else if (n == 4) {
                left = g_effect_volume * 0x7f / 100;
                SsSepSetVol(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which, left, left);
            } else {
                SsSepSetVol(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which, 0, 0);
            }
            SsSepPlay(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which, 1, 1);
            g_channels[n].flags ^= 0x80;
        }
    }
}

/* The same, less often: ends the sequences that have run out, moves the others. */
void sequences_follow(u16 region) {
    u16 n;
    Actor *from;
    for (n = 4; n < 7; n++) {
        from = g_channels[n].from;
        if (g_channels[n].sound && !(g_channels[n].flags & 0x80) && g_channels[n].time != 0xff) {
            if (SsIsEos(SEQUENCE_OF(g_channels[n].sound).id, SEQUENCE_OF(g_channels[n].sound).which) == 0) {
                sound_play(g_channels[n].sound, 0x100, 0);
            } else if (from) {
                if (g_channels[n].flags & 0x20) {
                    g_channels[n].flags ^= 0x20;
                } else if (!(g_channels[n].flags & 0x80)) {
                    if ((g_channels[n].flags & 0xff00) == 0x200) {
                        sequence_place(n - 4, g_channels[n].x, g_channels[n].z, 4);
                    } else {
                        sequence_place(n - 4, from->x, from->z, 4);
                    }
                } else {
                    channel_clear(n);
                }
            }
        }
    }
    if (region != 0xffff) {
        room_sounds_update(region);
    }
}

/* The music: goes back to the start at the end of the piece. */
void cd_music_check(void) {
    u8 result[8];
    CdlLOC pos;
    s32 now;
    now = CdSync(1, result);
    if (now == CdlDiskError) {
        cd_music_restart();
    } else if (now == CdlComplete) {
        if (g_cd_position > g_cd_end || g_cd_position < g_cd_start - 300) {
            cd_music_restart();
        } else {
            if (CdLastCom() == CdlGetlocP) {
                now = CdPosToInt((CdlLOC *)&result[5]);
                if (now > 0) {
                    g_cd_position = now;
                }
            }
            CdControlF(CdlGetlocP, 0);
        }
    }
}

/* The sounds of the room that the player stands in: up to two, which come from a line along which water runs or the like. */
extern u8 *g_region_room_sounds[];                      /* 0x80061774: 16 bytes for every floor */
extern u8 g_room_sound_pairs[][2];                      /* 0x80061e9c */
extern RoomSound g_room_sound_list[];                   /* 0x80061784 */
extern s32 room_sound_at(Actor *actor);
extern Room *room_sound_record(s32 n);

void room_sounds_update(u16 region) {
    u8 *entry;
    u16 at, n, number, wanted;  /* n is first the floor; at and number are later the room's place on the map */
    s16 corner_x, corner_z, player_x, player_z, x, z, x1, z1, x2, z2;
    u8 *place;
    u16 found;
    RoomSound *sound;
    if (g_ears_time) {
        if (g_room_sounds[0]) {
            sound_play(g_room_sounds[0], 0x100, 0);
            g_room_sounds[0] = 0;
        }
        if (g_room_sounds[1]) {
            sound_play(g_room_sounds[1], 0x100, 0);
            g_room_sounds[1] = 0;
        }
        return;
    }
    at = room_sound_at(g_actors);
    if (at == 0xff) {
        entry = 0;
    } else {
        entry = g_region_room_sounds[(region & 0xff00) >> 8];
        if ((region & 0xff00) == 0x200) {
            n = 0;
        } else {
            n = region & 0xff;
        }
        if ((region & 0xff00) == 0x100) {
            if (g_progress.flags & STORY_FLOOR_BOTTOM) {
                n = 0x20;
            } else if (g_progress.flags & STORY_FLOOR_FALLEN) {
                n = 0x1f;
            }
        }
        entry += (n << 4) + (at & 0xf);
    }
    if (at >= 16 || entry == 0 || *entry == 0) {
        if (g_room_sound_pair) {
            sound_play(g_room_sounds[0], 0x100, 0);
            sound_play(g_room_sounds[1], 0x100, 0);
            g_room_sounds[1] = g_room_sound_pair = g_room_sounds[0] = 0;
        }
        return;
    }
    place = room_sound_record(at)->place;
    number = *place & 0xf8;
    at = (*place & 7) * 8;
    corner_x = ((at << 19) + (s32)0xff000000) >> 12;
    corner_z = -((number << 19) + (s32)0xff000000) >> 12;
    player_x = g_player.x >> 12;
    player_z = g_player.z >> 12;
    for (n = 0; n < 2; n++) {
        number = found = g_room_sound_pairs[*entry - 1][n];
        if (found) {
            number--;
            sound = &g_room_sound_list[number];
            if (!(sound->fall & 0x8000) || ((sound->fall & 0x8000) && (g_game_flags & 0x400000))) {
                wanted = 1;
            } else {
                wanted = 0;
            }
            if (wanted) {
                if (sound->sound != g_room_sounds[n]) {
                    sound_play(sound->sound, 0, 0);
                    g_room_sounds[n] = sound->sound;
                    g_channels[n + 7].flags ^= 0x20;
                } else {
                    x1 = corner_x + sound->x1;
                    z1 = corner_z + sound->z1;
                    x2 = corner_x + sound->x2;
                    z2 = corner_z + sound->z2;
                    if (x1 == x2) {
                        x = x1;
                        if (player_z < z1) {
                            z = z1;
                        } else if (player_z > z2) {
                            z = z2;
                        } else {
                            z = player_z;
                        }
                    } else {
                        z = z1;
                        if (player_x < x1) {
                            x = x1;
                        } else if (player_x > x2) {
                            x = x2;
                        } else {
                            x = player_x;
                        }
                    }
                    sequence_place(n + 3, x << 12, z << 12, sound->fall & 0x7f);
                }
            } else if (g_room_sounds[n]) {
                sound_play(g_room_sounds[n], 0x100, 0);
                g_room_sounds[n] = 0;
            }
        }
    }
    g_room_sound_pair = *entry;
}

/* Once, when the program starts. */
extern __declspec(data) u8 g_spu_table[], g_sequence_table[];   /* 0x8007c820, 0x80079800: room for Sony's library */
extern s32 g_voices_unused;
extern s32 vab_load(void);
extern void sound_stop(void);
extern void SpuInitMalloc(s32 count, void *table);
extern void SsSetTableSize(void *table, s16 ids, s16 sequences);
extern void SsSetReservedVoice(s32 a0);
extern void SsSetTickMode(s32 a0);
extern void SpuReserveReverbWorkArea(s32 a0);
extern void SpuSetReverb(s32 a0);
extern void SsUtSetReverbType(s32 a0);
extern void SsUtReverbOn(void);
extern void SpuSetNoiseVoice(s32 a0, s32 a1);
extern void SpuSetTransferMode(s32 a0);
extern void SsStart(void);
extern void SsUtSetReverbDepth(s16 left, s16 right);
extern void VSyncCallback(void (*function)(void));

void sound_start(s32 a0) {
    s32 n;
    SsInit();
    SpuInitMalloc(32, g_spu_table);
    SsSetTableSize(g_sequence_table, 5, 14);
    SsSetReservedVoice(0x11);
    SsSetTickMode(2);
    SpuReserveReverbWorkArea(1);
    SpuSetReverb(1);
    SsUtSetReverbType(1);
    SsUtReverbOn();
    SpuSetNoiseVoice(0, 0);
    g_voices_unused = 0;
    g_voices_kept = 0;
    SpuSetTransferMode(0);
    file_read(0xa2, (void *)0x80151800);
    vab_load();
    file_read(0xa1, (void *)0x80151800);
    memcpy(g_sequence_data, (void *)0x80151800, 0xfcd0);
    SsStart();
    SsSetMVol(0x7f, 0x7f);
    for (n = 0; n < SEQUENCES; n++) {
        g_sequences[n].piece = -1;
        g_sequences[n].which = -1;
        g_sequences[n].id = -1;
    }
    SsUtSetReverbDepth(0x2a, 0x2a);
    g_cd_playing = 0;
    VSyncCallback(sound_stop);
}

extern u8 *g_sound_rooms;                               /* 0x80068ddc: 8 a line; which part of the floor each square belongs to */

s32 room_sound_at(Actor *actor) {
    u16 x, y;
    x = (u16)((s16)(actor->x >> 22) + 4);
    y = (u16)(3 - (s16)(actor->z >> 22));
    return *(g_sound_rooms + ((y << 3) + x)) & 0xffff;
}

