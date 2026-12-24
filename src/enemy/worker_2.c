#include "creature.h"

/* Number 57: 作業天使, a working angel ("SagyoB" in the original source). Made from the drafts: most names and all "unk" words are still to be worked out. */

extern __declspec(data) s32 *worker_2_scripts[], *worker_2_scripts_2[], *worker_2_scripts_3[], *worker_2_scripts_4[], *worker_2_scripts_5[], *worker_2_scripts_6[], *worker_2_scripts_7[], *worker_2_scripts_8[];
extern __declspec(data) u8 g_worker_2_stories, g_worker_2_stories_before;
extern __declspec(data) u16 g_region;
extern void character_greet(Actor *actor);
extern __declspec(data) Model worker_2_body;
extern __declspec(data) u8 g_worker_2_refused;
extern void worker_2(Actor *self);
Actor *worker_2_make(void);

/* SagyobInit */
Actor *worker_2_make(void) {
    Actor *self = actor_add(worker_2, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 0x39);
    actor_reset_info(self);
    g_worker_2_refused = 0;
    self->model = &worker_2_body;
    return self;
}

void worker_2(Actor *self) {
    if (g_region == 0x102 && (g_worker_2_stories & 2)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts);
        return;
    }
    if (g_region == 0x106 && (g_worker_2_stories & 4) && !(g_worker_2_stories_before & 2)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_2);
        return;
    }
    if (g_region == 0x107 && (g_worker_2_stories & 8) && !(g_worker_2_stories_before & 4)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_3);
        return;
    }
    if (g_region == 0x108 && (g_worker_2_stories & 0x10) && !(g_worker_2_stories_before & 8)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_4);
        return;
    }
    if (g_region == 0x10b && (g_worker_2_stories & 0x20) && !(g_worker_2_stories_before & 0x10)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_5);
        return;
    }
    if (g_region == 0x10e && (g_worker_2_stories & 0x40) && !(g_worker_2_stories_before & 0x20)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_6);
        return;
    }
    if (g_region == 0x110 && (g_worker_2_stories & 0x80) && !(g_worker_2_stories_before & 0x40)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_7);
        return;
    }
    if (g_region == 0x114 && !(g_worker_2_stories_before & 0x80)) {
        character_greet(self);
        actor_run_script(self, worker_2_scripts_8);
        return;
    }
    actor_remove(self);
}

