#include "creature.h"
#include "model.h"

/* The Koriels, number 53 ("Coliel" in the original source). They hang in chains, talk to the player, and can be freed with the
 * Angelic Rifle; then a crystal comes out of them. Which of the talks is held goes by how many have been freed. */

CREATURE(Koriel, u8 begun; u8 swing; u8 pad5a[2]; s32 size; u8 gun_seen; u8 pad61[3]; u8 shots; u8 told;)
CREATURE(Crystal, u8 pad58[4]; u8 wait; u8 pad5d[3]; u8 step;)
#define my ((Koriel *)self)

extern __declspec(data) Model g_koriel_model;
extern __declspec(data) s32 *g_koriel_scripts[12];
extern __declspec(data) u8 g_koriel_chain[], g_koriel_projection[];
extern __declspec(data) TexturedModel koriel_model[];
extern __declspec(data) Vec3 g_chain_places[6], g_chain_places_b[6];
typedef struct { s16 x, y, z; } Turn;
extern __declspec(data) Turn g_chain_turns[6], g_chain_turns_b[6];
extern __declspec(data) s16 g_chain_swings_1[], g_chain_swings_2[], g_chain_swings_3[];
extern __declspec(data) s16 g_koriel_talks;
extern __declspec(data) u8 g_koriels_freed;             /* 0x800bf794 */
extern __declspec(data) u8 g_koriel_free;               /* 0x800bf796: this one has just been freed */
extern __declspec(data) u8 g_koriel_waits;              /* 0x800bf797: for the shot; name not certain */
extern __declspec(data) u8 g_angelicus_end_step;
extern __declspec(data) Actor *g_angelicus_other_actor;
extern __declspec(data) u16 g_region;
extern __declspec(data) Pad g_pad;
extern void actor_animation_start(Actor *actor);
extern void item_make(void *item, u16 id);
extern void item_lie(Actor *item);
extern void item_show(Actor *actor);
extern void item_fly(Actor *item, Actor *unused);
extern void death_start();
extern void character_greet(Actor *actor);
extern Actor *carried_add(Actor *owner, void *part, void *update);
extern s32 model_show(void *view, void *model, SVec3 *turn, Vec3 *pos, void *scale, s16 picture, s32 page, s32 colors, u16 mode);
#define SHOOTS (g_game_flags & 2 && !(g_pad.pressed & g_state.buttons[0]))
void koriel(Actor *self);
void koriel_chain(Actor *self);
void koriel_free(Actor *self);
void koriel_crystal();
void koriel_item();
void koriel_look_at_gun(Actor *self);

/* ColielInit */
Actor *koriel_make(void) {
    Actor *self = actor_add(koriel, 1, 0);
    if (self == 0) {
        return 0;
    }
    actor_find_files(self, 53);
    actor_reset_info(self);
    self->model = &g_koriel_model;
    g_koriel_talks = 0;
    g_koriel_free = 0;
    g_koriel_waits = 0;
    return self;
}

/* Coliel */
void koriel(Actor *self) {
    Actor *chain;
    if (room_inside(self) == 0 && g_region == 0x10d) {
        actor_run_script(self, &g_koriel_scripts[11]);
        return;
    }
    self->y = 0xc000;
    character_greet(self);
    if (my->begun == 0) {
        self->scale_x = 0x1800;
        self->scale_y = 0x1800;
        chain = carried_add(self, g_koriel_chain, koriel_chain);
        if (chain) {
            chain->x = self->x;
            chain->y = self->y;
            chain->z = self->z;
            my->begun++;
        }
    }
    switch (g_koriels_freed) {
    case 1:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[1]);
        break;
    case 2:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[2]);
        break;
    case 3:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[3]);
        break;
    case 4:
        actor_run_script(self, &g_koriel_scripts[4]);
        break;
    case 5:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[5]);
        break;
    case 6:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[6]);
        break;
    case 7:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[7]);
        break;
    case 8:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[8]);
        break;
    case 9:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[9]);
        break;
    case 10:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[10]);
        break;
    case 11:
        actor_remove(self);
        break;
    case -1:
    default:
        koriel_look_at_gun(self);
        actor_run_script(self, &g_koriel_scripts[0]);
        break;
    }
}

/* Its six chains. They swing when it has been freed. On two floors it hangs the other way round. Chain */
void koriel_chain(Actor *self) {
    u16 n;
    u16 picture;
    if (my->begun == 0) {
        self->dx = self->x;
        self->dy = self->y;
        self->dz = self->z;
        self->scale_y = 0x1800;
        actor_animation_start(self);
        my->begun++;
    }
    for (n = 0; n < 6; n++) {
        if ((g_region & 0xff) == 22 || (g_region & 0xff) == 28) {
            self->x = self->dx + g_chain_places_b[n].x;
            self->y = self->dy + g_chain_places_b[n].y;
            self->z = self->dz + g_chain_places_b[n].z;
            self->turn.x = g_chain_turns_b[n].x;
            self->turn.y = g_chain_turns_b[n].y;
            self->turn.z = g_chain_turns_b[n].z;
            if (g_koriel_free) {
                self->turn.y = 0;
                switch (n) {
                case 0:
                    self->turn.z = g_chain_swings_1[my->swing];
                    self->z -= g_chain_swings_1[my->swing] / 8;
                    self->y += g_chain_swings_1[my->swing] / 8;
                    break;
                case 1:
                    self->turn.z = g_chain_swings_2[my->swing];
                    self->z -= g_chain_swings_2[my->swing] / 8;
                    self->y += g_chain_swings_2[my->swing] / 8;
                    break;
                case 2:
                    self->turn.z = g_chain_swings_3[my->swing];
                    self->z -= g_chain_swings_3[my->swing] / 8;
                    self->y += g_chain_swings_3[my->swing] / 8;
                    break;
                case 3:
                    self->turn.z = -g_chain_swings_1[my->swing];
                    self->z += g_chain_swings_1[my->swing] / 8;
                    self->y += g_chain_swings_1[my->swing] / 8;
                    break;
                case 4:
                    self->turn.z = -g_chain_swings_2[my->swing];
                    self->z += g_chain_swings_2[my->swing] / 8;
                    self->y += g_chain_swings_2[my->swing] / 8;
                    break;
                case 5:
                    self->turn.z = -g_chain_swings_3[my->swing];
                    self->z += g_chain_swings_3[my->swing] / 8;
                    self->y += g_chain_swings_3[my->swing] / 8;
                    break;
                }
            }
        } else {
            self->x = self->dx + g_chain_places[n].x;
            self->y = self->dy + g_chain_places[n].y;
            self->z = self->dz + g_chain_places[n].z;
            self->turn.x = g_chain_turns[n].x;
            self->turn.y = g_chain_turns[n].y;
            self->turn.z = g_chain_turns[n].z;
            if (g_koriel_free) {
                self->turn.y = 0;
                switch (n) {
                case 0:
                    self->turn.z = g_chain_swings_1[my->swing];
                    self->x -= g_chain_swings_1[my->swing] / 8;
                    self->y += g_chain_swings_1[my->swing] / 8;
                    break;
                case 1:
                    self->turn.z = g_chain_swings_2[my->swing];
                    self->x -= g_chain_swings_2[my->swing] / 8;
                    self->y += g_chain_swings_2[my->swing] / 8;
                    break;
                case 2:
                    self->turn.z = g_chain_swings_3[my->swing];
                    self->x -= g_chain_swings_3[my->swing] / 8;
                    self->y += g_chain_swings_3[my->swing] / 8;
                    break;
                case 3:
                    self->turn.z = -g_chain_swings_1[my->swing];
                    self->x += g_chain_swings_1[my->swing] / 8;
                    self->y += g_chain_swings_1[my->swing] / 8;
                    break;
                case 4:
                    self->turn.z = -g_chain_swings_2[my->swing];
                    self->x += g_chain_swings_2[my->swing] / 8;
                    self->y += g_chain_swings_2[my->swing] / 8;
                    break;
                case 5:
                    self->turn.z = -g_chain_swings_3[my->swing];
                    self->x += g_chain_swings_3[my->swing] / 8;
                    self->y += g_chain_swings_3[my->swing] / 8;
                    break;
                }
            }
        }
        if (n < 3) {
            self->scale_x = 0x1800;
        } else {
            self->scale_x = -0x1800;
        }
        picture = self->own6c;
        model_show(0, &koriel_model[1], &self->turn, (Vec3 *)&self->x, &self->scale_x, picture & 0x3ff, picture >> 10, 0, 0);
    }
    if (g_koriel_free && my->swing < 14) {
        my->swing++;
    }
    self->x = self->dx;
    self->y = self->dy;
    self->z = self->dz;
    self->turn.x = 0;
    self->turn.y = 0;
    self->turn.z = 0;
}

/* ColFlgOn00 */
void koriel_be_freed(Actor *self) {
    koriel_free(self);
}

/* It dies, and leaves the crystal. ColPurify */
void koriel_free(Actor *self) {
    s32 angle = ((direction_to(self, g_actors) + 0x20) & 0xc0) << 4;
    Actor *crystal = actor_add(koriel_crystal, 15, 0);
    if (crystal) {
        item_make(crystal, 0xe03);
        crystal->x = self->x;
        crystal->y = -0x28000;
        crystal->z = self->z;
        item_lie(crystal);
        crystal->update = koriel_crystal;
        crystal->scale_x = 0;
        crystal->scale_y = 0;
        crystal->scale_z = 0;
        ((Crystal *)crystal)->wait = 20;
        actor_set_speed(0x4000, 0, angle, crystal);
        crystal->dy = -0x5000;
        sound_play(0xaa0e, 0, 0);
    }
    g_koriels_freed++;
    self->flags |= 0x1000;
    self->update = death_start;
    g_koriel_free = 1;
}

/* The crystal: grows, falls a little, and floats. ColItemIdea */
void koriel_crystal(Actor *self) {
#undef my
#define my ((Crystal *)self)
    if (my->step && self->scale_x != 0x1000) {
        self->scale_x += 0x80;
        self->scale_y += 0x80;
        self->scale_z += 0x80;
    }
    switch (my->step) {
    case 1:
        self->dy += 0x4cc;
        self->x += self->dx;
        self->y += self->dy;
        self->z += self->dz;
        if (self->y > -0x1e000) {
            self->dy = 0x1000;
            my->step++;
        }
        break;
    case 2:
        if (self->y > -0x1e000) {
            self->dy -= 0x199;
        } else {
            self->dy += 0x199;
        }
        self->y += self->dy;
        break;
    default:
        my->wait--;
        if (my->wait == 0) {
            my->step++;
        }
        return;
    }
    item_show(self);
#undef my
#define my ((Koriel *)self)
}

/* 0 = the player shoots the Angelic Rifle in this room. ColChkGun */
s32 koriel_is_shot(Actor *self) {
    if (SHOOTS && ITEM_KIND(g_weapon) == RIFLE && same_room(self, g_actors) != 0xffff) {
        return 0;
    }
    return 1;
}

/* 0 = the player has struck it with something else: once with bare hands, or four times. ColiPuriChk */
s32 koriel_is_struck(Actor *self) {
    if (my->told) {
        return 0;
    }
    if (g_koriel_waits == 0) {
        return 1;
    }
    if (ITEM_KIND(g_weapon) == RIFLE) {
        return 1;
    }
    if (SHOOTS) {
        if (g_weapon == 0) {
            sound_play(0xaa23, 0, 0);
            my->told++;
            return 0;
        }
        if (my->shots == 0) {
            my->shots = 4;
        }
        my->shots--;
        if (my->shots == 0) {
            sound_play(0x113, 0, 0);
            my->told++;
            return 0;
        }
        return 1;
    }
    return 1;
}

/* Gives the player what it holds. ColiItemReq */
s32 koriel_give_item(Actor *self) {
    ActorInfo *info = actor_info(self);
    ActorInfo *theirs;
    u16 n;
    Actor *item = actor_add(koriel_item, 15, 0);
    if (item) {
        item_make(item, info->item.id);
        self->flags |= 0x220;
        item->x = self->x;
        item->y = self->y - 0x46000;
        item->z = self->z;
        theirs = actor_info(item);
        for (n = 0; n < sizeof(Item); n++) {
            ((u8 *)&theirs->item)[n] = ((u8 *)&info->item)[n];
        }
        ((Koriel *)item)->begun = 1;
    }
    return 1;
}

/* ColiItem */
void koriel_item(Actor *self, Actor *other) {
    if (my->begun) {
        my->begun--;
        if (my->begun == 0) {
            actor_set_speed(0x8000, 0, (u8)((direction_to(self, g_actors) + 0x20) & 0xc0) << 4, self);
            item_lie(self);
            self->update = koriel_item;
            self->dy = -0x3000;
        }
    } else {
        self->dy += 0x666;
        self->y += self->dy;
        self->x += self->dx;
        self->z += self->dz;
        my->swing++;
        if (my->swing == 20) {
            self->update = item_fly;
        }
        item_show(self);
    }
}

/* A picture thrown through the air: nine copies in a row, two of them left out in turn. JProjection */
void koriel_projection(Actor *self) {
    s32 x;
    s32 z;
    s32 next;
    s32 y;
    s32 scale_x;
    u16 gap;
    s32 scale_y;
    s32 scale_z;
    u16 n;
    g_angelicus_other_actor = self;
    self->model = 0;
    self->flags |= 0x1000;
    if (g_angelicus_end_step == 1) {
        x = self->x;
        y = self->y;
        z = self->z;
        scale_x = self->scale_x;
        scale_y = self->scale_y;
        scale_z = self->scale_z;
        n = 0;
        my->gun_seen++;
        if (my->gun_seen >= 9) {
            my->gun_seen = 0;
        }
        gap = my->gun_seen;
        next = gap + 2;
        for (my->size = 0; my->size < 0xe66; my->size += 0x199) {
            self->scale_x = self->scale_y = my->size;
            self->x += my->size * 4;
            self->z -= 0x1800;
            self->y = y - (0x14000 - my->size * 30);
            if (gap == n || next == n) {
                if (n == 9) {
                    actor_animate(self, (s32)g_koriel_projection);
                }
            } else {
                actor_animate(self, (s32)g_koriel_projection);
            }
            n++;
        }
        self->x = x;
        self->y = y;
        self->z = z;
        self->scale_x = scale_x;
        self->scale_y = scale_y;
        self->scale_z = scale_z;
    }
}

/* Its talk begins anew when the player takes out the rifle, or puts it away. ColielGunChk */
void koriel_look_at_gun(Actor *self) {
    if (g_weapon == (RIFLE | 1)) {
        if (my->gun_seen == 0) {
            g_koriel_talks = 0;
            my->gun_seen = 1;
        }
    } else if (my->gun_seen) {
        g_koriel_talks = 0;
        my->gun_seen = 0;
    }
}
