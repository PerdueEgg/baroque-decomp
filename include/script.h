#ifndef SCRIPT_H
#define SCRIPT_H

/* What an enemy or a character does is a list of scripts, one for each state it can be in. A script is gone through from
 * the top once in every frame, until END or END_NEXT; actor_run_script in src/main/actor.c does it. The names are ours. */

#include "types.h"

/* The pictures of a creature. An animation is a list of these; 0xffff ends it, 0xff00 + n goes on with number n. */
typedef struct { u16 time; u16 unused_02; void *parts; s32 image; } AnimFrame;
#define FRAME(time, unused_02, parts, image) { time, unused_02, parts, image }
#define LAST_FRAME(unused_02, parts, image) { 0xffff, unused_02, parts, image }
#define MIRRORED(anim) ((void *)((char *)(anim) + 1))

typedef void *Word;                     /* numbers, and addresses of functions and tables */
#define P_(x) ((void *)(x))
#define N_(x) ((void *)(x))

/* ---- scripts ---- */
#define END N_(0xff)                        /* that is all for this frame */
#define END_NEXT N_(0xfe)                   /* the same, and with the next frame the next state begins */

/* what happens only in the first frame of a state; ONCE uses another flag, so that a state can have both */
#define NEW_PICTURE 0x100               /* the animation begins anew */
#define NEW_WALK 0x200                  /* so does the way it goes */
#define NEW_WAY 0x400
#define NEW_800 0x800
#define BEGIN(how) N_((how))
#define BEGIN_CALL(how, function) N_(0x20000000 | (how)), P_(function)
#define ONCE(how) N_(19 | (how))
#define ONCE_CALL(how, function) N_(0x20000000 | 19 | (how)), P_(function)

/* animations: LOOP goes on and on, PLAY does something when it is over. The ones with 8 have a list for each direction. */
#define LOOP_8(anims) N_(1), P_(anims)
#define PLAY_8(anims) N_(2), P_(anims)
#define PLAY_8_NEXT(anims) N_(0x2002), P_(anims)
#define PLAY_8_CALL(anims, function) N_(0x802), P_(anims), P_(function)
#define PLAY_8_CALL_NEXT(anims, function) N_(0x2802), P_(anims), P_(function)
#define LOOP(anim) N_(3), P_(anim)
#define PLAY(anim) N_(4), P_(anim)
#define PLAY_NEXT(anim) N_(0x2004), P_(anim)
#define PLAY_CALL(anim, function) N_(0x804), P_(anim), P_(function)
#define PLAY_CALL_NEXT(anim, function) N_(0x2804), P_(anim), P_(function)

/* waits until the player is there */
#define NEAR(reach) 0x200 | (reach)     /* so near; reach is a multiple of 0x10000 */
#define IN_ROOM 0x400                   /* in the same room */
#define IN_FRONT(width) 0x1000 | (width) << 4
#define NEXT 0x2000                     /* then the next state begins */
#define UNTIL(what) N_(5 | (what))
#define UNTIL_CALL(what, function) N_(0x800 | 5 | (what)), P_(function)

#define WALK_TO_PLAYER(speed, stop) N_(6), N_(speed), N_(stop)
#define FLEE(speed, turn) N_(7), N_(speed), N_(turn)
#define WANDER(speed, turn) N_(8), N_(speed), N_(turn)

/* does it notice the player? */
#define FREE 0x4000                     /* walls between them do not matter */
#define SEES(how, reach, view) N_(9 | (how)), N_(reach), N_(view)
#define SEES_CALL(how, reach, view, function) N_(0x800 | 9 | (how)), N_(reach), N_(view), P_(function)

#define FACE_PLAYER N_(10)
#define ATTACK(power, kind) N_(11), N_((kind) << 16 | (power))
#define FLAG_2_OFF N_(12)
#define FLAG_2_ON N_(13)
#define CALL(function) N_(14), P_(function)

/* texts: the first one whose conditions are met is shown */
#define TALK(talk) N_(15), P_(talk)
#define TALK_ALL N_(16)                     /* from here on, all whose conditions are met */
#define TALK_FIRST N_(17)
#define TALK_PICTURE N_(18)                 /* the picture that goes with the text; the script ends here if there is one */
#define HEIGHT_0 N_(20)
#define HEIGHT(x) N_(21), N_(x)

/* ---- a text and when it is shown ---- */
/* It begins with where the text is in the file of texts. Then the conditions, up to TELL. */
#define HAS 0x2000000                   /* how two numbers are to be compared */
#define HAS_NOT 0x3000000
#define IS 0x4000000
#define IS_NOT 0x5000000
#define AT_LEAST 0x6000000
#define AT_MOST 0x7000000
#define STAYS 0x80000000                /* only looked at before it is shown */
#define IF(kind, how, value) N_((u32)((kind) << 16 | (how) | (value)))
#define ALSO_LATER 0                    /* what follows is looked at while it is shown, too */
#define DISTANCE 1
#define LOOKED_AT 2
#define IF_FLAGS(how, flags) IF(3, how, 0), N_(flags)
#define TIMES 4                         /* how often one has talked with it */
#define PART 5                          /* how far the talks have got */
#define TRIES 6
#define IF_BYTE(how, value, at) IF(7, how, value), P_(at)
#define IF_HALF(how, value, at) IF(8, how, value), P_(at)
#define IF_WORD(how, low, value, at) IF(9, how, low), N_(value), P_(at)
#define IF_ASKED(word, function) IF(10, 0, word), P_(function)
#define UNMARK 11
/* what is done when it is shown */
#define TELL N_((-1))
#define SPEED(frames) N_((frames) << 16 | 12)
#define PAUSE(frames) N_((frames) << 16 | 13)
#define SHOW(way, x, y) N_((way) << 16 | 14), N_(((x) << 16 | (y)))
#define PICTURE(anim) N_(15), P_(anim)
#define PICTURE_FROM(function) N_(16), P_(function)
#define TELL_CALL(function) N_(10), P_(function)
#define WAIT_FOR(n) N_((n) << 16 | 17)
#define CHANGE_C(value, at) N_((value) << 16 | 18), P_(at)
#define CHANGE_7(at) N_(19), P_(at)
#define CHANGE_4(at) N_(20), P_(at)
#define CHANGE_LAST(value) N_((value) << 16 | 21)
/* the last word: what is changed when the text is over */
#define DONE(flags) N_((0xffff0000 | (flags)))

#endif
