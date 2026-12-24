#include "creature.h"

/* The four sizes of the wide press (see bf14.c), and what it does to creatures. */

SmallEffect *bf14_wide_press_3_make(void);
SmallEffect *bf14_wide_press_2_make(void);
SmallEffect *bf14_wide_press_0_make(void);
SmallEffect *bf14_wide_press_1_make(void);
extern void bf14_wide_press_begin(SmallEffect *self);
extern void death_start(Actor *actor);
extern void sprite_draw(Actor *actor);
void enemy_flatten(Actor *self);

SmallEffect *bf14_wide_press_3_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf14_wide_press_begin);
    if (effect == 0) {
        return 0;
    }
    effect->power = 3;
    return effect;
}

SmallEffect *bf14_wide_press_2_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf14_wide_press_begin);
    if (effect == 0) {
        return 0;
    }
    effect->power = 2;
    return effect;
}

SmallEffect *bf14_wide_press_0_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf14_wide_press_begin);
    if (effect == 0) {
        return 0;
    }
    effect->power = 0;
    return effect;
}

SmallEffect *bf14_wide_press_1_make(void) {
    SmallEffect *effect;
    effect = small_effect_add(bf14_wide_press_begin);
    if (effect == 0) {
        return 0;
    }
    effect->power = 1;
    return effect;
}

void enemy_flatten(Actor *self) {
    self->scale_y -= 0x1eb;
    if (self->scale_y < 0x19a) {
        self->update = (void *)death_start;
        death_start(self);
    }
    sprite_draw(self);
}

