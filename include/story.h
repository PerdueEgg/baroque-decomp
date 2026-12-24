#ifndef STORY_H
#define STORY_H

/* g_story_flags: how far the story has got. It is part of the saved game (GameState.story_flags, Progress.flags are the same word).
 * Where there are two of a kind, the second is for a player who has fired the angel gun at the god at the bottom
 * (g_absolute_god_shot); the first for one who has walked into it. The numbers of the films are 0x200 + the flag. */
#define STORY_END_1            0x1       /* the film after the first descent */
#define STORY_END_1_DEATH      0x2       /* the one after dying in it */
#define STORY_END_2            0x4       /* the bottom reached a second time */
#define STORY_END_2_SHOT       0x8       /* the same, after shooting the god there */
#define STORY_END_3            0x10
#define STORY_END_3_SHOT       0x20
#define STORY_END_4            0x40      /* the last one: the deep dungeon has 100 floors now */
#define STORY_END_4_SHOT       0x80
#define STORY_END_2_ODD        0x100     /* changes with every STORY_END_2 */
#define STORY_CAME_AGAIN       0x1000    /* has entered the tower after a death or a film */
#define STORY_BEEN_BELOW       0x2000    /* has been in the deep dungeon */
#define STORY_BEEN_TO_300      0x4000    /* has been to region 0x300 */
#define STORY_LIFT_DOWN        0x8000    /* has gone down with the lift */
#define STORY_DIED             0x10000   /* since the last film */
#define STORY_FLOOR_FALLEN     0x20000   /* the floor is the one above the bottom */
#define STORY_FLOOR_BOTTOM     0x40000   /* the floor is the bottom */
#define STORY_FLOOR_GOAL       0x80000   /* the floor is the last one of the deep dungeon */

/* In g_game_flags: the player has fired the angel gun in this try. */
#define GUN_FIRED 0x800000

#endif
