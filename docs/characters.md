# The characters and what the game remembers of them

Characters are the creatures with numbers from 50 to 78. For each of them the saved game has a record of 0x44 bytes (`g_talks`, from 0x800bf6c0 on):

    0x00  talks   how often one has talked with it; 0x8000 = the greeting is still to come
    0x02  part    how far the conversation has got (`PART` in the scripts)
    0x04  32 bytes: what has happened, free for each character to use
    0x24  the same 32 bytes as they were when the player died last (`talks_reset`)

So `g_eliza_told_05` is what has been said in this life, and `g_eliza_told_05_before` what had been said up to the last death. Most texts look at both: a
character goes on with its story only after the player has died and come back. `told_NN` are bytes in which every bit stands for one text (which one: search for
the name in `src/script`). A character often uses free bytes of another one's record; the names go by the record.

The names come from the code and from reading the conversations. Where nothing is said about a byte, its name says what it looks like, no more.

## 50 eliza: Eliza

- 0x08 `g_eliza_told_beside`: texts already said in this visit
- 0x09 `g_eliza_met_in_try`: the try in which one last met her in the tower
- 0x0a `g_eliza_mood`: 1 = the friendly one, 2 = changes sides from try to try
- 0x0b `g_eliza_turn`
- 0x0c `g_eliza_state`: 1 = has been given pure water, 0x40 = the scene of the end has begun, 0x80 = has become one with the player
- 0x20 `g_eliza_end_x`
- 0x22 `g_eliza_end_z`

## 51 alice: Alice

- 0x08 `g_alice_refusal`: what the player offered: 1 = any item, 2 = something spoilt, 3 = the brand, 4 = a parasite, 5 = his own crystal
- 0x09 `g_alice_has_given_back`
- 0x0a `g_alice_light_step`
- 0x0b `g_alice_leaving`
- 0x0c `g_alice_has_given`
- 0x0d `g_alice_state`: 2 = gone for good
- 0x0e `g_alice_seen`
- 0x0f `g_alice_pain_told`: one bit after the other as she speaks of the pain that has come back

## 52 archangel: the Archangel

- 0x04 `g_archangel_heard_on`: 2, 4: seen on the floors 10 and 6; 0x20 and up: texts
- 0x06 `g_archangel_told_06`
- 0x07 `g_archangel_told_07`
- 0x08 `g_archangel_told_08`
- 0x09 `g_archangel_told_09`
- 0x0a `g_archangel_told_0a`
- 0x0b `g_archangel_told_0b`
- 0x0c `g_archangel_told_0c`
- 0x0d `g_archangel_told_0d`
- 0x0e `g_archangel_told_0e`
- 0x0f `g_archangel_told_0f`
- 0x10 `g_archangel_order_number`
- 0x11 `g_archangel_order_given`
- 0x12 `g_archangel_goes`: 1 = sends the player down, 2 = is to go
- 0x13 `g_archangel_gun_given`
- 0x14 `g_archangel_speech`
- 0x16 `g_archangel_speech_try`: the try in which the last one was

## 53 koriel: the Koriels

- 0x04 `g_koriel_talked`
- 0x06 `g_koriel_told_06`
- 0x07 `g_koriel_told_07`
- 0x08 `g_koriel_which`

## 54 angelicus: 天導天使; belongs to those who made the Little, and is sorry for it

- 0x06 `g_angelicus_told_06`
- 0x07 `g_angelicus_has_given`
- 0x08 `g_angelicus_gifts_left`
- 0x09 `g_angelicus_end_step`: 0 = as ever, then through the scene in which she is changed
- 0x0a `g_angelicus_offer`: what the player offered: 1 = other things, 2 = culture fluid, 3 = the gun
- 0x0b `g_angelicus_changed_shown`
- 0x0c `g_angelicus_frames_near`
- 0x1c `g_angelicus_actor`
- 0x20 `g_angelicus_other_actor`

## 55 brother: the player's dead twin brother

- 0x08 `g_brother_met_flags`
- 0x09 `g_brother_seen`
- 0x0a `g_brother_texts_shown`: a bit for each of its scenes

## 56 worker: a working angel, BF04

- 0x04 `g_worker_told_04`
- 0x05 `g_worker_told_05`
- 0x08 `g_worker_told_08`
- 0x09 `g_worker_has_given_back`
- 0x0a `g_worker_offer`: what the player offered; each kind has its own answer
- 0x0b `g_worker_wait_said`
- 0x0c `g_worker_left_once`

## 57 worker_2: a working angel who looks for 天導天使; his story goes on from floor to floor

- 0x04 `g_worker_2_told_04`
- 0x06 `g_worker_2_stories`: a bit for each floor on which he has told his part of the story
- 0x07 `g_worker_2_refused`
- 0x08 `g_worker_2_has_given`
- 0x09 `g_worker_2_gave_sword`

## 58 mind_reader: 心読みの者, BF03

- 0x02 `g_mind_reader_voice`
- 0x04 `g_mind_reader_told_04`
- 0x05 `g_mind_reader_told_05`
- 0x06 `g_mind_reader_told_06`
- 0x07 `g_mind_reader_told_07`
- 0x08 `g_mind_reader_told_08`
- 0x09 `g_mind_reader_told_09`
- 0x0a `g_mind_reader_told_0a`
- 0x0c `g_mind_reader_gifts_left`
- 0x0d `g_mind_reader_offer`
- 0x0e `g_mind_reader_reads`
- 0x0f `g_mind_reader_shown`
- 0x10 `g_mind_reader_gifts_owed`
- 0x11 `g_mind_reader_gift_step`
- 0x12 `g_mind_reader_asked`
- 0x14 `g_mind_reader_met_in_try`
- 0x16 `g_mind_reader_left_in_try`

## 59 sentry: the Sentry Angel in the town

- 0x04 `g_sentry_told_04`
- 0x08 `g_sentry_state`: 0x80 = has left the door, 4 = hurt, 1 = the second one is there
- 0x09 `g_sentry_crystal_shown`: has been shown the Longneck's crystal

## 60 coffin_man: the Coffin Man; training dungeon

- 0x08 `g_coffin_man_told_08`
- 0x09 `g_coffin_man_told_09`
- 0x0a `g_coffin_man_told_0a`
- 0x0b `g_coffin_man_lesson`
- 0x0c `g_coffin_man_gift`
- 0x0d `g_coffin_man_wait_a`
- 0x0e `g_coffin_man_wait_b`

## 61 boxbearer: the Boxbearer, BF05; mourns his daughter and trades in boxes

- 0x07 `g_boxbearer_can_take`
- 0x08 `g_boxbearer_offer`: what the player offered; each kind has its own answer
- 0x09 `g_boxbearer_state`: 1 = has met the player, 4 = came to the second place, 8 = has been visited on another day
- 0x0a `g_boxbearer_has_given_back`
- 0x0b `g_boxbearer_second_made`
- 0x0c `g_boxbearer_tears_shown`: 0x80 = has been shown the daughter's tears
- 0x0d `g_boxbearer_waits`
- 0x0e `g_boxbearer_met_in_try`
- 0x10 `g_boxbearer_noted_in_try`

## 62 longneck: the Longneck

- 0x04 `g_longneck_told_04`
- 0x07 `g_longneck_told_07`
- 0x08 `g_longneck_told_08`
- 0x0a `g_longneck_buried`: not 0 = has buried himself in the ground
- 0x0b `g_longneck_fluid_shown`: has been shown the culture fluid
- 0x0c `g_longneck_crystal_taken`: 0x80 = his crystal is out of the ground, 1 = has been given something
- 0x0e `g_longneck_buried_in_try`

## 63 horned_girl: the Horned Girl; speaks the thoughts of whoever stands before her

- 0x04 `g_horned_girl_told_04`
- 0x09 `g_horned_girl_crystal_shown`: 1 = has been shown the Longneck's crystal, 0x80 = has become a crystal
- 0x0a `g_horned_girl_crystal_out`
- 0x0b `g_horned_girl_holds`: 0 = nothing; 3 = is about to throw an item back, 1 = has done so

## 64 bagged_one: the Bagged One; repeats what others have said

- 0x04 `g_bagged_one_told_04`
- 0x09 `g_bagged_one_crystal`: 0x80 = has become a crystal
- 0x0a `g_bagged_one_crystal_out`
- 0x0b `g_bagged_one_knows_noda`: the player has been near the place in the tower that she speaks about
- 0x0c `g_bagged_one_crystal_shown`: has been shown the Longneck's crystal

## 65 researcher: the research angel in the laboratory

- 0x05 `g_researcher_state`: 1 = has seen the player, 2 = has closed the laboratory, 0x80 = the alarm
- 0x06 `g_researcher_freed`: 1 = Eliza has been hit; 8, 0x10, 0x20 = the bonds that are off

## 66 cursebringer: 呪葬天使; makes one item out of two

- 0x05 `g_cursebringer_says`: which of the texts
- 0x06 `g_cursebringer_work_step`
- 0x07 `g_cursebringer_work_count`
- 0x08 `g_cursebringer_hits`: 1, 2 = has been hit once, twice
- 0x09 `g_cursebringer_made_once`
- 0x0a `g_cursebringer_done`
- 0x0b `g_cursebringer_called`
- 0x0e `g_cursebringer_item`: what is in the work
- 0x10 `g_cursebringer_turn`
- 0x1a `g_cursebringer_count`
- 0x20 `g_cursebringer_distance`

## 67 absolute_god: the god at the bottom

- 0x02 `g_absolute_god_part_now`
- 0x06 `g_absolute_god_shot`: has been hit by the angel gun; decides which of two films comes and what is said afterwards
- 0x07 `g_absolute_god_view`
- 0x08 `g_absolute_god_sound_made`
- 0x09 `g_absolute_god_view_made`
- 0x0a `g_absolute_god_near_told`
- 0x0b `g_absolute_god_steps_on`
- 0x0c `g_absolute_god_end_told`

## 68 worker_3: a working angel, BF08

- 0x04 `g_worker_3_told_04`
- 0x05 `g_worker_3_has_given_back`
- 0x06 `g_worker_3_offer`
- 0x18 `g_worker_3_player_x`
- 0x1c `g_worker_3_player_y`
- 0x20 `g_worker_3_player_z`

## 69 worker_4: a working angel, BF14; his record also holds what happens at the core on BF15

- 0x04 `g_worker_4_told_04`
- 0x05 `g_worker_4_told_05`
- 0x06 `g_worker_4_has_given_back`
- 0x07 `g_worker_4_offer`
- 0x08 `g_worker_4_unused_08`
- 0x09 `g_worker_4_core_stage`
- 0x0a `g_worker_4_no_shooting`: the gun does not work here now
- 0x0b `g_worker_4_way_opened`
- 0x0c `g_worker_4_core_broken`
- 0x0d `g_worker_4_pushed_back`
- 0x0e `g_worker_4_pieces`: of character 77 that are there
- 0x10 `g_worker_4_speech_try`

## 70 clone_1: the copies of the player in the laboratory (70 to 74); all is kept in the first record

- 0x04 `g_clone_1_told_04`
- 0x06 `g_clone_1_laboratory_found`
- 0x07 `g_clone_1_dead`: of the five in the glass vessels
- 0x08 `g_clone_1_dead_which`
- 0x09 `g_clone_1_crystal`: 1 = has given the player his own crystal, 2 = has been seen
- 0x0a `g_clone_1_gives`

## 75 worker_5: a working angel, BF14

- 0x04 `g_worker_5_told_04`
- 0x05 `g_worker_5_offer`
- 0x06 `g_worker_5_has_given_back`

## 76 little: the Little

- 0x04 `g_little_core_near`
- 0x08 `g_little_scenes`: which scenes of TURO have been shown
- 0x0a `g_little_text`
- 0x0b `g_little_picture`
- 0x0c `g_little_made`
- 0x0d `g_little_scene_try`
- 0x0e `g_little_talk`
- 0x0f `g_little_speech`: 1, 2, 4: how far the speech at the core is; 0x10 = to its end, 8 = heard in an earlier visit
- 0x10 `g_little_crystal_taken`: the Little's crystal at the core

## 77 little_swarm: the Little on BF15; nothing is kept

## 78 collector: 物の者; keeps items

- 0x04 `g_collector_answers`: what is said and done at the ten places
  8 = he has been hit; nothing takes it away. Scene 100 of the scene list (text 0xdc06) needs three tries, no 8, and fewer than 20 items known (`ground_knows_20_items`). The known items lie
  with the scores, not in the saved game, so the scene can be missed for good.
- 0x08 `g_collector_full`
- 0x1c `g_collector_floor_100`: has been down to floor 100
- 0x20 `g_last_region`: the last floor reached in the deep dungeon after the fourth end; the Coffin Man speaks of it

## How the story goes on

`include/story.h` has the bits of `g_story_flags`. After a film the player begins anew; what comes next is decided in `stage_leave` (`src/main/stage.c`):

1. First try: the bottom is floor 5.
2. Then floor 17, until Eliza's scene there (`g_eliza_state` 0x80); then 22, until the Little's crystal is taken (`g_little_crystal_taken`); then 24, until Alice is
   gone for good (`g_alice_state` 2); then 32.
3. After the fourth end the deep dungeon has 100 floors instead of 7.

## A slip in the original

When a character is made, about a dozen of them mean to clear their count of talks, but count the records backwards (`50 - n` in place of `n - 50`). They write a
zero in front of the table instead (`g_alice_talks_missed` and the like, up to 0x660 bytes before it). Eliza, number 50, is the only one that can be right this way.
Kept as it is; a port should leave these writes out.
