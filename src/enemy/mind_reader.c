#include "creature.h"

/* Number 58: 心読みの者, the one who reads minds. It twitches: wider for a moment, then narrow again. */

CREATURE(MindReader, u8 count; u8 rests;)
#define my ((MindReader *)self)

extern void character_stand(Actor *self);
extern void item_collect(Actor *self, s16 squares);
extern __declspec(data) Model mind_reader_body;
extern __declspec(data) u8 g_mind_reader_offer;
extern __declspec(data) u8 g_mind_reader_reads;
void mind_reader_collect(Actor *self);
void mind_reader_remove(Actor *self);
void mind_reader_twitch(Actor *self);
Actor *mind_reader_make(void);

void mind_reader_collect(Actor *self) {
    item_collect(self, 0x20);
}

void mind_reader_remove(Actor *self) {
    actor_remove(self);
}

void mind_reader_twitch(Actor *self) {
    if (my->count == 0) {
        self->scale_x = 0x10cc;
        self->scale_y = 0x1051;
    }
    my->count++;
    self->scale_x -= 0x51;
    self->scale_y -= 0x28;
    if (self->scale_x < 0x1001) {
        self->scale_x = 0x1000;
    }
    if (self->scale_y < 0x1001) {
        self->scale_y = 0x1000;
    }
    if (my->rests) {
        if (my->count >= 31) {
            my->count = 0;
            my->rests = 0;
        }
    } else if (my->count >= 3) {
        my->count = 0;
        my->rests = 1;
    }
    if (actor_distance(self, g_actors) >= 0x8c001) {
        g_mind_reader_reads |= 0x10;
    }
}

Actor *mind_reader_make(void) {
    Actor *self = actor_add(character_stand, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 58);
    actor_reset_info(self);
    self->model = &mind_reader_body;
    g_mind_reader_offer = 0;
    g_mind_reader_reads = 0;
    self->y += 0x4000;
    return self;
}

