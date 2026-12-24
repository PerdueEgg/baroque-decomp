#include "globals.h"

/* Music from the CD, sound effects and their volumes. Not finished: most of this file's functions are still missing. */

extern u16 g_cd_playing;            /* 0x80068db8 */
extern s16 g_vab;                   /* 0x80068dba */
extern s32 g_cd_start, g_cd_position;   /* 0x80068dc0, dc4 */
extern s16 g_cd_fade;
extern u8 g_mono;                   /* 0x80068dd3; name not certain */
extern u8 g_cd_volume;              /* 0x80068dd7 */
extern s32 *g_sound_room_set;
extern s32 g_sound_rooms;
extern __declspec(data) u16 g_ears_time;
extern __declspec(data) u8 g_vab_header[0x5820];
extern u8 g_effect_volume, g_sample_volume;
extern u8 g_effects_setting, g_music_setting;
extern __declspec(data) u8 g_effect_volumes[], g_sample_volumes[], g_cd_volumes[];
extern void cd_music_check(void);
extern void pad_update_more(void);
extern void SsSetMono(void);
extern void SsSetStereo(void);

void sound_stop(void) {
    if (g_cd_playing != 0) {
        cd_music_check();
    }
    pad_update_more();
}

s32 vab_load(void) {
    memcpy(g_vab_header, (void *)0x80151800, 0x5820);
    g_vab = SsVabOpenHead(g_vab_header, -1);
    if (g_vab == -1) {
        return 1;
    }
    if (SsVabTransBody((void *)0x80157020, g_vab) == -1) {
        g_vab = -1;
        return 1;
    }
    SsVabTransCompleted(1);
    return 0;
}

void cd_music_restart(void) {
    CdlLOC pos;
    CdIntToPos(g_cd_start, &pos);
    if (CdControlF(CdlReadS, (u8 *)&pos) == 1) {
        g_cd_position = g_cd_start;
    }
}

void sound_nothing(void) {
}

void cd_music_stop(void) {
    u8 mode[4];
    CdControl(8, 0, 0);
    g_cd_playing = 0;
    mode[0] = 0x80;
    CdControlB(CdlSetmode, mode, 0);
}

s32 room_sound_record(s32 index) {
    return (u32)*g_sound_room_set + index * 0x24;
}

void sound_set_stereo(void) {
    g_mono = 0;
}

void sound_apply_mono(void) {
    if (g_mono == 0) {
        SsSetStereo();
    } else {
        SsSetMono();
    }
}

void cd_volume_low(void) {
    if (g_cd_fade == 0) {
        s32 volume = g_cd_volume * 80 / 127;
        SsSetSerialVol(0, volume, volume);
        SsSetSerialAttr(0, 0, 1);
    }
}

void cd_volume_normal(void) {
    if (g_cd_fade == 0 && g_ears_time == 0) {
        s32 volume = g_cd_volume * 127 / 127;
        SsSetSerialVol(0, volume, volume);
        SsSetSerialAttr(0, 0, 1);
    }
}

void sound_set_rooms(s32 *a0, s32 a1) {
    g_sound_room_set = a0;
    g_sound_rooms = a1;
}

/* Takes the volumes that go with the settings from the tables. */
void sound_settings_apply(s32 quiet) {
    g_effect_volume = g_effect_volumes[g_effects_setting];
    g_sample_volume = g_sample_volumes[g_effects_setting];
    g_cd_volume = g_cd_volumes[g_music_setting];
    if (quiet == 0) {
        s32 volume = g_cd_volume * 127 / 127;
        SsSetSerialVol(0, volume, volume);
        SsSetSerialAttr(0, 0, 1);
    }
}
