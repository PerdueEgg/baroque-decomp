# The names of the official English translation

The PlayStation 2 remake (Sting 2007, Atlus 2008) is another game, but it kept this one's people, creatures and items, and it was
translated by professionals. Read from the user's own disc (`SLUS-21714`) with `ps2.py`; the project
[Baroque-Decomp](https://github.com/Arch61s/Baroque-Decomp) showed how its files are built (nothing of its code is used here).

**All 242 items of this version are in the remake too**, under the same Japanese names; only what is called 精 here is 箱 (box) there. The official name
stands behind each item in `src/game/data_items.c` ("remake: ..."). Longer names than here: the remake shortens the parasites (`Aprsl` = appraisal,
`Disrm` = disarm, `Canbl` = cannibal, `Rez` = resurrection).

## Characters

The code uses these names since 2026-12-24 (before: Coriel, Neck Thing, Box Thing, Bag Thing, Horned Woman, Item Keeper, ...).

| Number | Japanese | here in the code | official |
| --- | --- | --- | --- |
| 50 | イライザ | eliza | Eliza |
| 51 | アリス | alice | Alice |
| 52 | 上級天使 | archangel | Archangel |
| 53 | コリエル | koriel | Koriel, No. 1 to 11 |
| 54 | 天導天使 | angelicus | Doctor Angelicus |
| 56, 57, 68, 69, 75 | 作業天使 | worker | Worker Angel ("Neophyte" in conversations) |
| 58 | 心読みの者 | mind_reader | Mind Reader |
| 59 | 警備天使 | sentry | Sentry Angel |
| 60 | カンオケ男 | coffin_man | Coffin Man |
| 61 | 箱の者 | boxbearer | Boxbearer |
| 62 | 首の者 | longneck | Longneck |
| 63 | 角女 | horned_girl | Horned Girl |
| 64 | 袋の者 | bagged_one | Bagged One |
| 65 | 研究天使 | researcher | Research Angel |
| 66 | 呪葬天使 | cursebringer | Cursebringer Angel |
| 67 | 創造維持神 | absolute_god | the Absolute God |
| 76, 77 | リトル | little | Little |
| 78 | 物の者 | collector | Collector |

## Creatures

The remake numbers them like this game and gives each a name of its own. This version never names them on screen, so these are the remake's:

| | | | |
| --- | --- | --- | --- |
| 1 Magician: Magician | 2 High Priestess: Johanna Kyon | 3 Empress: Bullger | 4 Emperor: Aries |
| 5 Hierophant: Festum | 6 Lovers: Nicl & Nicr | 7 Chariot: Galgal-Tank-Joe | 8 Strength: Liar |
| 9 Hermit: Jerryrom | 10 Wheel of Fortune: Kato | 11 Justice: Soconpo | 12 Hanged Man: Hungones |
| 13 Death: Death | 14 Temperance: Hana-nip | 15 Devil: Gliro | 16 Tower: Bubugel |
| 17 Star: Seventeen | 18 Moon: Moon | 19 Sun: Sun | 20 Judgement: Sin-Monis |
| 21 World: Or-huganous | 22 Fool: Cocteauhead | 23 (filth): Glue |  |

That confirms the cards behind the numbers (docs/floor-files.md): the remake sells a sword and a crystal for each, named after the card. Number 23, which is no card, is
グルー, "Glue"; so `GURU` is its picture file, as was guessed. The remake adds four more (Wands, Cups, Swords, Coins).

## Words

| Japanese | official |
| --- | --- |
| 神経塔 | Neuro Tower |
| 外界 | Outer World |
| 感覚球 | Consciousness Orb |
| 異形 | Meta-Being |
| 大熱波 | the Blaze |
| マルクト教団 | the Order of Malkuth |
| 偽翼 | Imitation Wings |
| 焼印 | Brand |
| 刑具 | Torturer |
| 文様 | Disk |
| 天使銃 | Angelic Rifle |
| 結晶 | Crystal |
| 浄化 | purify |
| まひ, 錯乱, 毒, 暗黒, 欲情, 脱力, 腹痛 | Paralysis, Confusion, Poison, Blindness, Lust, Lethargy, Stomachache |

## Conversations

Of this version's 983 different lines, 245 are in the remake letter for letter, and about 360 more nearly so. For those an official English
text exists. `ps2_lines.py` writes both next to each other into `assets/texts/` (not part of the project: it is the games' own text).
