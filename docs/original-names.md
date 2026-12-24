# Names from the original source

Twelve files on the disc have room at their end for variables that start out empty. The developers' linker did not clear it:
it still holds pieces of the debugging information (DWARF version 1) of their own build. That gives real names of functions,
structures and their fields, variables, and the register each variable was kept in.

The pieces are not about the files they are found in. Most come from the overlays that hold the enemies and characters, and
from the floors. Where a function has no address here, the address was already lost.

The pieces come from earlier builds, not the one that was sold: the addresses are close to the final ones but shifted
(`mapAngle` is given as `0x800f37f8`; the table that looks like it lies at `0x800f36e0`). Use them for the order and
size of things, never as addresses.

Names in the sources are ours unless it says otherwise; this list is for checking and for later renaming.

## Structures

### ACTEFCWK, 0x80 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `actAddr` | (structure or array) * |
| `0x4` | `angle` | (structure or array) |
| `0xc` | `point` | (structure or array) |
| `0x18` | `addpoint` | (structure or array) |
| `0x24` | `status` | unsigned long |
| `0x28` | `scale` | (structure or array) |
| `0x34` | `id` | unsigned short |
| `0x38` | `shape` | (structure or array) |
| `0x54` | `vertex` | (structure or array) * |
| `0x58` | `addr` | function * |
| `0x5c` | `work` | (structure or array) |
| `0x7c` | `count` | unsigned short |
| `0x7e` | `flg` | unsigned short |

### ACTSYSWK, 0x68 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `texture` | unsigned short |
| `0x4` | `texVramAddr` | (structure or array) * |
| `0x8` | `ptnNum` | unsigned short |
| `0xa` | `ptnWait` | unsigned short |
| `0xc` | `ptnDir` | unsigned short |
| `0x10` | `anmData` | (structure or array) * |
| `0x14` | `shape` | (structure or array) * |
| `0x18` | `chsDir` | unsigned short |
| `0x1a` | `breCnt` | unsigned short |
| `0x1c` | `breWait` | unsigned short |
| `0x1e` | `AItableNum` | unsigned short |
| `0x20` | `prm` | (structure or array) |
| `0x3c` | `keepItem` | (structure or array) |

### ANGLE3D, 0x6 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `x` | short |
| `0x2` | `y` | short |
| `0x4` | `z` | short |

### ATTR, 0x14 bytes (ours: `TexturedFace`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `ctrl` | unsigned short |
| `0x2` | `drawMode` | unsigned short |
| `0x4` | `color` | unsigned long |
| `0x8` | `texture` | unsigned short |
| `0xa` | `uv0` | (structure or array) |
| `0xc` | `uv1` | (structure or array) |
| `0xe` | `uv2` | (structure or array) |
| `0x10` | `uv3` | (structure or array) |

### CHARTBL, 0x28 bytes (ours: `ImagePlace`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `drawMode` | unsigned short |
| `0x2` | `hSize` | unsigned short |
| `0x4` | `vSize` | unsigned short |
| `0x6` | `vram_h` | unsigned short |
| `0x8` | `vram_v` | unsigned short |
| `0xa` | `ofs_h` | unsigned short |
| `0xc` | `ofs_v` | unsigned short |
| `0xe` | `ofs_bh` | unsigned short |
| `0x10` | `ofs_bv` | unsigned short |
| `0x12` | `alloc_h` | unsigned short |
| `0x14` | `alloc_v` | unsigned short |
| `0x16` | `alloc_w` | unsigned short |
| `0x18` | `allocWidth` | unsigned short |
| `0x1a` | `allocSize` | unsigned short |
| `0x1c` | `clut` | (structure or array) |
| `0x20` | `alias` | (structure or array) * |
| `0x24` | `realalias` | (structure or array) * |

### CLUDATA, 0x8 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `addr` | unsigned long |
| `0x4` | `count` | unsigned short |

### COLLS, 0x14 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `cDistance` | long |
| `0x4` | `vertex` | (structure or array) * |
| `0x8` | `vertexCnt` | unsigned short |
| `0xc` | `surface` | (structure or array) * |
| `0x10` | `surfaceCnt` | unsigned short |

### COLLSR, 0xc bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `collsFlg` | unsigned short |
| `0x2` | `anglex` | short |
| `0x4` | `angley` | short |
| `0x8` | `distance` | long |

### DATATBL, 0x48 bytes (ours: the floor's table (`g_floor`))

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `cluData` | unsigned long |
| `0x4` | `cluCount` | unsigned short |
| `0x8` | `texSet` | (structure or array) * |
| `0xc` | `texCount` | unsigned short |
| `0x10` | `object` | (structure or array) * |
| `0x14` | `objectPasg` | (structure or array) * |
| `0x18` | `colls` | (structure or array) ** |
| `0x1c` | `collsPasg` | (structure or array) ** |
| `0x20` | `map` | (structure or array) * |
| `0x24` | `floorInit` | function * |
| `0x28` | `roomSetCount` | unsigned short * |
| `0x2c` | `mapObj` | function * |
| `0x30` | `mapAct` | (structure or array) * |
| `0x34` | `mapActCount` | unsigned short |
| `0x38` | `mapEmySelect` | unsigned short * |
| `0x3c` | `mapEmyCount` | unsigned short * |
| `0x40` | `mapEmyTimeAppear` | unsigned short * |
| `0x44` | `mapItemCount` | unsigned short * |

### EXCACTWK, 0x14 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `actAddr` | (structure or array) * |
| `0x4` | `work` | (structure or array) |

### MAPACT, 0x10 bytes (ours: `SpawnEntry`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `number` | unsigned short |
| `0x4` | `cluData` | (structure or array) * |
| `0x8` | `actAddr` | function * |
| `0xc` | `status` | unsigned short |

### MAPSTRUCT, 0x10 bytes (ours: `RoomSet`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `room` | (structure or array) * |
| `0x4` | `roomCount` | unsigned short |
| `0x8` | `gourChg` | (structure or array) **** |
| `0xc` | `gourBuf` | (structure or array) **** |

### OBJECT, 0x10 bytes (ours: `ModelPart`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `shape` | (structure or array) * |
| `0x4` | `point` | (structure or array) |
| `0xa` | `angle` | (structure or array) |

### OBJECTCNT, 0x8 bytes (ours: `FloorModels`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `object` | (structure or array) * |
| `0x4` | `linkCnt` | unsigned char |

### PRMEMY, 0x1c bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `hp` | short |
| `0x2` | `recover` | unsigned short |
| `0x4` | `atcOffs` | short |
| `0x6` | `defOffs` | short |
| `0x8` | `luckOffs` | short |
| `0xa` | `paraTime` | unsigned short |
| `0xc` | `confTime` | unsigned short |
| `0xe` | `poisTime` | unsigned short |
| `0x10` | `darkTime` | unsigned short |
| `0x12` | `stomTime` | unsigned short |
| `0x14` | `loveTime` | unsigned short |
| `0x16` | `pwdnTime` | unsigned short |
| `0x18` | `allResUpTime` | unsigned short |
| `0x1a` | `mutekiTime` | unsigned short |

### ROOMACT, 0x8 bytes (ours: `RoomThing`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `type` | unsigned short |
| `0x4` | `addr` | function * |

### ROOMNPC, 0xc bytes (ours: `RoomSpot`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `status` | unsigned long |
| `0x4` | `number` | unsigned short |
| `0x6` | `x` | unsigned short |
| `0x8` | `y` | unsigned short |
| `0xa` | `z` | unsigned short |

### ROOMPASG, 0x4 bytes (ours: `Doorway`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `status` | unsigned short |
| `0x2` | `x` | unsigned char |
| `0x3` | `y` | unsigned char |

### ROOMSTRUCT, 0x24 bytes (ours: `Room`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `status` | unsigned short |
| `0x4` | `roomStruct` | unsigned char * |
| `0x8` | `rotation` | unsigned char * |
| `0xc` | `passage` | (structure or array) * |
| `0x10` | `pasgCount` | unsigned short |
| `0x14` | `zoneStruct` | unsigned char * |
| `0x18` | `zoneCount` | unsigned short |
| `0x1c` | `action` | (structure or array) * |
| `0x20` | `actCount` | unsigned short |

### SPOINT3D, 0x6 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `x` | short |
| `0x2` | `y` | short |
| `0x4` | `z` | short |

### SURFACE, 0xc bytes (ours: `FaceShape`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `normVec` | (structure or array) |
| `0x8` | `vertNum` | (structure or array) |

### TEXSET, 0x8 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `addr` | unsigned char * |
| `0x4` | `sizeH` | unsigned char |
| `0x5` | `sizeV` | unsigned char |

### TRIGGER, 0x12 bytes

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `trg` | unsigned short |
| `0x2` | `edg` | unsigned short |
| `0x4` | `rel` | unsigned short |
| `0x6` | `ANL_X` | unsigned char |
| `0x7` | `ANL_Y` | unsigned char |
| `0x8` | `ANL_L` | unsigned char |
| `0x9` | `ANL_R` | unsigned char |
| `0xa` | `ANL_trg` | unsigned short |
| `0xc` | `ANL_edg` | unsigned short |
| `0xe` | `ANL_rel` | unsigned short |
| `0x10` | `id` | unsigned char |

### XSHAPE, 0x24 bytes (ours: `TexturedModel`)

| At | Name | Type |
| --- | --- | --- |
| `0x0` | `distance` | long |
| `0x4` | `vertex` | (structure or array) * |
| `0x8` | `vertexCnt` | unsigned short |
| `0xc` | `surface` | (structure or array) * |
| `0x10` | `surfaceCnt` | unsigned short |
| `0x14` | `attr` | (structure or array) * |
| `0x18` | `gourData` | (structure or array) ** |
| `0x1c` | `vNorm` | (structure or array) * |
| `0x20` | `lReflect` | long * |

## Variables

| Address in that build | Name |
| --- | --- |
| `0x80068e70` | `Hiero_Pow` |
| `0x80068e76` | `Power_Pow` |
| `0x80068e88` | `Death_Pow` |
| `0x80068e8e` | `Devil_Pow` |
| `0x80068e90` | `Tower_Pow` |
| `0x8006908a` | `MainCount` |
| `0x800690d4` | `ActCount` |
| `0x800bddc8` | `padData` |
| `0x800bf6ac` | `collsRez` |
| `0x800c36fc` | `matwk` |
| `0x800c6cbc` | `excAct` |
| `0x800e513c` | `ITEM_Throw` |
| `0x800f05f0` | `Enemy_Death_Efc` |
| `0x800f37f8` | `mapAngle` |
| `0x800f9804` | `Baku_xpdata_0` |
| `0x800f9838` | `Baku_xpdata_01` |
| `0x800f986c` | `BLxpdata_0` |
| `0x800f989c` | `BLxpdata_1` |
| `0x800f9ac8` | `Thu_xpdata_0` |

## Functions

Addresses are inside the overlay that was loaded there; "found in" is only where the piece lies on the disc.

Found in `BF01.BIN`:

| Address in that build | Size | Name | Its variables |
| --- | --- | --- | --- |
| ? | 336 | `HaikiInit` | mwp (s0), ewp3 (s1), ewp2 (s1), ewp1 (s1), ewp0 (s1) |
| ? | 180 | `HaikiInit2` | ewp (a0), mwp (a1) |
| ? | 1392 | `Haiki` | ewp (s0), wait (sp+0x34) |
| ? | 56 | `FanInit` | mwp (v1) |
| ? | 224 | `Fan` | mwp (a0) |
| ? | 56 | `FanInit_m0` | mwp (v1) |
| ? | 420 | `Fan_m0` | mwp (s0), status (s2) |
| ? | 56 | `FanInit_m2` | mwp (v1) |
| ? | 380 | `Fan_m2` | mwp (s0), status (s2) |
| ? | 56 | `FanInit_m5` | mwp (v1) |
| ? | 548 | `Fan_m5` | mwp (s0), status (s2) |
| `0x8010e0d0` | 60 | `LastPipeInitL_L` | mwp (v1) |
| `0x8010e10c` | 64 | `LastPipeInitL_R` | mwp (a0) |
| `0x8010e18c` | 64 | `LastPipeInitR_L` | mwp (a0) |
| `0x8010e14c` | 64 | `LastPipeInitR_R` | mwp (a0) |
| `0x8010f54c` | 532 | `LastPipe` | mwp (v0) |
| `0x8010e400` | 264 | `LastMes00` | ewp (s0) |
| `0x8010e280` | 384 | `RevSnowMaster` | ewp (s0), ewp1 (sp+0x18) |
| `0x8010f760` | 664 | `RevSnow` | ewp (s0) |
| ? | 56 | `SteamICEInit` | mwp (v1) |
| ? | 88 | `SteamICE` | mwp (s0) |
| ? | 8 | `NF_NearItemGet` | awp (v0) |
| ? | 8 | `NF_NearItemGet64` | awp (v0) |
| ? | 304 | `_NearItemGet` | awp (s2), r (s0), tsp (s1), twp (s0) |
| ? | 8 | `ItemTorare` | awp (v0) |

Found in `GAME.BIN`:

| Address in that build | Size | Name | Its variables |
| --- | --- | --- | --- |
| `0x8010e9e4` | 12 | `Power` | awp (v0) |
| `0x8010f058` | 328 | `AttackmPower` | awp (s0), ewp (v0), cwp (s1) |
| `0x8010f1a0` | 516 | `Heart_Beam` | awp (s1), cwp (s0), ewp (v0) |
| `0x8010f3a4` | 1028 | `Heart` | ewp (s0), flg (s1), pos (sp+0x3c), spd (s2), dir (s1) |
| `0x8010e9f0` | 780 | `Baku_Thunder` | ewp (s1), pos (sp+0x54), awp (s0), poly (s2), ptn (s5), j (s6), i (s0) |
| `0x8010e3d8` | 116 | `DeathInit` | awp (s0) |
| `0x8010f7b4` | 16 | `Put_Blade` | awp (v0) |
| `0x8010f7c4` | 188 | `found` | awp (s0), room (s1) |
| `0x8010f880` | 124 | `HandanDeath` | awp (s0), R (v0) |
| `0x8010f8fc` | 68 | `Handan1Death` | awp (v0) |
| `0x8010f940` | 64 | `Returns` | awp (s0) |
| `0x8010f980` | 124 | `Re_Handan` | awp (s0) |
| `0x8010f7a8` | 12 | `Death` | awp (v0) |
| `0x8010f9fc` | 388 | `Attack_Kama` | awp (s1), i (s0), dir (s2), ewp (v0), cwp (s0) |
| `0x8010ff00` | 980 | `Death_Bl` | ewp (s0), dir (v1), xyz (sp+0x34), poly (a2) |
| `0x8010fcb4` | 588 | `Blade_Bl` | ewp (s0), awp (s1), ewp1 (v0), pos (sp+0x3c) |
| `0x801102d4` | 360 | `Pota` | ewp (s0), off (s1) |
| `0x8010fb80` | 308 | `Attack_Tume` | awp (s0), cwp (s1) |
| `0x8011043c` | 144 | `Tume_Hit` | awp (s2), ang (s0), i (s1), ewp (v0) |
| `0x801104cc` | 708 | `Tume_Hit1` | ewp (s0), off (a1), pos1 (sp+0x3c), awp (s1) |
| `0x8010e368` | 112 | `TowerInit` | awp (s0) |
| `0x8011079c` | 148 | `SetAngle` | awp (s0), blkData (v0) |
| `0x80110830` | 112 | `AT_initTower` | awp (s0) |
| `0x801108a0` | 8 | `Tw_init` | awp (a0) |
| `0x801108a8` | 20 | `Tw_init1` | awp (a0) |
| `0x801108bc` | 72 | `AT_end` | awp (s0) |
| `0x80110904` | 64 | `wait` | awp (s0) |
| `0x80110c1c` | 244 | `atc_checkTower` | awp (s0) |
| `0x80110790` | 12 | `Tower` | awp (v0) |
| `0x80110944` | 36 | `Tower_put` | awp (a1) |
| `0x80110d10` | 156 | `Tower_wait` | awp (s0) |
| `0x80110dac` | 316 | `Tower_flip` | awp (s0), dir (v1), cwp (s1) |
| `0x80110ee8` | 512 | `Tower_Attackm` | awp (sp+0x20), cwp (s0), ewp1 (v0) |
| `0x801110e8` | 720 | `Face_Thunder` | ewp (s1), poly (s8), ptn (sp+0x54), j (sp+0x50), i (s4) |
| `0x80110968` | 692 | `hokori` | ewp (s0), dir (s1), pos (sp+0x3c), awp (s1) |
| `0x8010e2c0` | 168 | `Tendo6Init` | awp (s0) |
| `0x80111470` | 12 | `TendoItemClr` | AItalk_tt0n (0x8013877c), AItalk_tt7 (0x801387cc), AItalk_tt6 (0x80138834), AItalk_tt3 (0x80138878), AItalk_tt4q (0x801388f0), AItalk_tt4r (0x80138928), AItalk_tt4s (0x80138958), AItalk_tt4t (0x80138988), AItalk_tt4u (0x801389b8), AItalk_tt4v (0x801389e8), AItalk_tt5 (0x80138a28), AItalk_tt5b (0x80138a70), AItalk_tt5b2 (0x80138ab4), AItalk_tt1c (0x80138b00), AItalk_tt2 (0x80138b54), AItalk_tt1c2 (0x80138b94), AItalk_tt10 (0x80138bfc), AItalk_tt1l (0x80138c4c), AItalk_tt1 (0x80138c9c), AItalk_tt1i (0x80138d00), AItalk_tt1h (0x80138d58), AItalk_tt1i2 (0x80138db0), AItalk_Item_ (0x80138df0), AItalk_Item00 (0x80138e28), AItalk_Item01 (0x80138e58), AItalk_I_tt1j (0x80138e8c), AItalk_I_tt1g (0x80138ed0), AItalk_I_tt1d1 (0x80138f20), AItalk_I_tt1b (0x80138f80), AItalk_DamageA (0x80138fe0), AItalk_Damage (0x8013901c), AItalk_Damage2Tendo6 (0x80139070), AItalk_END47 (0x801390bc) |
| `0x80111538` | 104 | `FlgChk_tt5` | awp (v0) |
| `0x80111764` | 100 | `Disapear` | awp (v1) |
| `0x801115d0` | 48 | `ItemChk_GUN` |  |
| `0x801115a0` | 48 | `ItemChk_GUNr` |  |
| `0x801117c8` | 68 | `ItemChk_GUNget` | awp (v0), asp (v0) |
| `0x8011180c` | 12 | `TendoFlgSet00` | TendoItemAct (0x80111818) |
| `0x80111964` | 224 | `ItemChk_REDr` | awp (s2), ap_i (s0), asp (s1) |
| `0x80111818` | 332 | `TendoItemAct` | awp (s0) |
| `0x8011147c` | 188 | `TendoChk_EVENT` | awp (s0) |
| `0x80111ab4` | 300 | `Tendo6_04` | aw2 (s1), awp (s0), mwp (s0) |
| `0x80111be0` | 456 | `Tendo6_05` | awp (s0), mwp (s0) |
| `0x80111e54` | 440 | `Tendo6_05_` | aw2 (s1), awp (s0), mwp (s0) |
| `0x8011200c` | 1136 | `Tendo6_06` | i (s0), aw2 (s2), awp (s1), mwp (s0) |
| `0x8011247c` | 436 | `Tendo6_07_` | aw2 (s1), awp (s0), mwp (s0) |
| `0x80112630` | 252 | `Tendo6_07` | awp (s0), mwp (s0) |
| `0x80111da8` | 120 | `Tendo6LoopIn` |  |
| `0x80111e20` | 52 | `Tendo6LoopOut` | AItalk (0x801390fc), AIdisap (0x801391fc), AIoutin (0x80139214), AIeventAft (0x80139228) |
| `0x80112968` | 660 | `TendoEvent` | awp (s1), scl (s2), i (s0), offer (s8) |
| `0x80112918` | 80 | `Float` | awp (a0) |
| `0x801113b8` | 184 | `Tendo6` | awp (s0) |
| `0x8011272c` | 336 | `ItemChkMsg00` | awp (s0), asp (v0) |
| `0x80112bfc` | 224 | `ItemChk_GUNbefore` | awp (s2), ap_i (s0), asp (s1) |
| `0x80112cdc` | 208 | `TendoItemAct2` | awp (s0) |
| ? | 8 | `SetGunFLG` | TendoItemAct3 (0x80112dac) |
| `0x80111600` | 356 | `ItemChk_GUNafter` | awp (s3), ap_i (s0), asp_i (s1), asp (s2) |
| `0x80112dac` | 208 | `TendoItemAct3` | awp (s0) |
| `0x8011287c` | 156 | `Toritori` | awp (s2), tsp (v0), twp (s0) |
| ? | 260 | `ItemLift` | awp (s0), aw2 (s1) |
| `0x8010e244` | 124 | `ColielInit` | awp (s0) |
| `0x801130f0` | 2812 | `Chain` | awp (s0), i (s3) |
| `0x80113bec` | 8 | `ColFlgOn00` | awp (v0) |
| `0x80113bf4` | 300 | `ColPurify` | awp (s1), angle (s2), aip (s0) |
| `0x80113d20` | 392 | `ColItemIdea` | awp (a0) |
| `0x80113ea8` | 136 | `ColChkGun` | awp (v0) |

Found in `GROUND00.BIN`:

| Address in that build | Size | Name | Its variables |
| --- | --- | --- | --- |
| `0x8010e208` | 124 | `LoverInit` | awp (s0) |
| `0x8010f584` | 768 | `move_init` | awp (s1), room (s6), flg (s2), qq (v0), leng (s4), asp (v0), rep (s3), twp (s0) |
| `0x8010f884` | 468 | `chaceLover` | awp (s0), asp (v0), cwp (s1) |
| `0x8010fca4` | 60 | `esc` | awp (s0) |
| `0x8010fa58` | 588 | `AT_init_LOVE` | awp (s1), room (s3), tex (s2), asp (v0), cwp (s0), dmy (s0) |
| `0x8010fd44` | 136 | `Hisyo_Check` | awp (s0) |
| `0x8010fdcc` | 700 | `Woo` | awp (s0), count (sp+0x18), dmy (v1), cwp (v0) |
| `0x80110088` | 112 | `Hanare_init` | awp (s0), dir (v0) |
| `0x801103d4` | 320 | `Hanare` | awp (s0), ewp (v0), dmy (a0) |
| `0x80110514` | 16 | `Stop_init` | awp (a0) |
| `0x80110524` | 64 | `stop` | awp (v1) |

Found in `GROUND04.BIN`:

| Address in that build | Size | Name | Its variables |
| --- | --- | --- | --- |
| `0x8010e8f4` | 272 | `PoleCheck` | awp (s2), col (v1), Size (s5), Pole (s6), dir (s4), flg (s1), i (s0) |
| `0x8010ea04` | 52 | `Dir_set` | awp (s0) |
| `0x8010ea38` | 52 | `chace_init` | awp (s0) |
| `0x8010ea6c` | 144 | `Hiero_Chace` | awp (s0) |
| `0x8010e8e8` | 12 | `Hiero` | awp (v0) |
| `0x8010ebec` | 16 | `FloatingInit_Hie` | awp (a0) |
| `0x8010eafc` | 84 | `Floating_Hie` | awp (a0) |
| `0x8010eb50` | 156 | `Roll` | awp (s0), room (s1) |
| `0x8010ebfc` | 80 | `Icereq` | awp (s0), ewp (v0) |
| `0x8010f774` | 276 | `Born_Hahen` | awp (s1), flg (s4), i (s2) |
| `0x8010f3cc` | 936 | `Ice_Hahen` | ewp (s0), flg (s1), po (sp+0x44), sc (sp+0x38), dir (s2) |
| `0x8010ec4c` | 1920 | `At_Closs` | awp (s0), off (s2), i (s1), ang (sp+0x70), tmp (sp+0x64), pos1 (sp+0x58), pos (sp+0x4c), cwp (s1), awp1 (s1), sc (sp+0x40) |

Found in `MOVIE.BIN`:

| Address in that build | Size | Name | Its variables |
| --- | --- | --- | --- |
| `0x8010e22c` | 100 | `PowerInit` | awp (s0) |
| `0x8010fcdc` | 120 | `AT_initPower` | awp (s0), ewp (v0) |
| `0x8010fd54` | 272 | `PoleCheckPower` | awp (s2), col (v1), Size (s5), Pole (s6), dir (s4), flg (s1), i (s0) |
| `0x8010fe64` | 52 | `AT_init1Power` | awp (a0) |
| `0x8010fe98` | 16 | `Put_Body` | awp (v0) |
| `0x8010fea8` | 220 | `HandanPower` | awp (s0), R (v0) |
| `0x8010ff84` | 172 | `findPower` | awp (s0), room (s1) |
| `0x80110030` | 8 | `Chece_Init` | awp (a0) |
| `0x8010f9c4` | 12 | `Power` | awp (v0) |
| `0x80110038` | 328 | `AttackmPower` | awp (s0), ewp (v0), cwp (s1) |
| `0x80110180` | 516 | `Heart_Beam` | awp (s1), cwp (s0), ewp (v0) |
| `0x80110384` | 1028 | `Heart` | ewp (s0), flg (s1), pos (sp+0x3c), spd (s2), dir (s1) |
| `0x8010f9d0` | 780 | `Baku_Thunder` | ewp (s1), pos (sp+0x54), awp (s0), poly (s2), ptn (s5), j (s6), i (s0) |
| `0x8010e1ac` | 128 | `DevilInit` | awp (s0) |
| `0x80110794` | 172 | `findDevil` | awp (s0), room (s1) |
| `0x80110788` | 12 | `Devil` | awp (v0) |
| `0x80110840` | 1264 | `Move` | awp (s0), y (s1), speed (a0), j (v1), i (a0) |
| `0x80110d30` | 56 | `AttackInitDevil` | awp (s0) |
| `0x80110d68` | 316 | `AttackDevil` | awp (s0), cwp (s1) |
| `0x80110ea4` | 88 | `AttackMove` | awp (s0) |
| `0x80110fec` | 104 | `StealInit` | awp (s0) |
| `0x80110efc` | 240 | `Steal` | awp (s0), point (sp+0x1c) |
| `0x80111054` | 72 | `RunAwayInit` | awp (s0) |
| `0x8010e130` | 124 | `ColielInit` | awp (s0) |
| `0x80111310` | 2812 | `Chain` | awp (s0), i (s3) |
| `0x80111e0c` | 8 | `ColFlgOn00` | awp (v0) |
| `0x80111e14` | 300 | `ColPurify` | awp (s1), angle (s2), aip (s0) |
| `0x80111f40` | 392 | `ColItemIdea` | awp (a0) |
| `0x801120c8` | 136 | `ColChkGun` | awp (v0) |
| ? | 92 | `ColCntChk201` | awp (s0) |
| ? | 32 | `ColiPuri3` | awp (v0) |
| `0x80112150` | 336 | `ColiPuriChk` | awp (s0) |
| `0x801122a0` | 232 | `ColiItemReq` | awp (s1), i (a0) |
| `0x80112388` | 284 | `ColiItem` | awp (s0), dir (v0) |
| `0x8011109c` | 628 | `Coliel` | awp (s0), efp (v0) |
| `0x80112670` | 92 | `ColielGunChk` | awp (a0) |
| `0x801124a4` | 460 | `JProjection` | awp (s1), i (s0), offer (sp+0x3c) |
| `0x8010e0c4` | 108 | `SagyobInit` | awp (s0) |
| `0x801129ac` | 12 | `SagyoBItemClr` | AItalk_st1 (0x80132b7c), AItalk_st1b (0x80132bb8), AItalk_st2 (0x80132bf0), AItalk_st3 (0x80132c38), AItalk_st4 (0x80132c80), AItalk_st5 (0x80132ccc), AItalk_st6 (0x80132d14), AItalk_st7 (0x80132d5c), AItalk_st7b (0x80132da4), AItalk_st8a (0x80132dec), AItalk_st8b (0x80132e3c), AItalk_I_stk3 (0x80132e78), AItalk_D_stk2c (0x80132eb4), AItalk_D_stk2 (0x80132ef4), AItalk_D_stk2b (0x80132f44), AItalk_D_stk2d (0x80132f94) |
| `0x80112ab4` | 80 | `GunATK_GET` | awp (s0), asp (v0) |
| ? | 68 | `FlgSet_st1` |  |
| `0x80112a80` | 52 | `FlgSet_st8b` |  |
| `0x801129b8` | 32 | `FlgSet_st1b` | awp (v0) |
| `0x801129d8` | 28 | `FlgSet_st2` |  |
| `0x801129f4` | 28 | `FlgSet_st3` |  |
| `0x80112a10` | 28 | `FlgSet_st4` |  |
| `0x80112a2c` | 28 | `FlgSet_st5` |  |
| `0x80112a48` | 28 | `FlgSet_st6` |  |
| `0x80112a64` | 28 | `FlgSet_st7` |  |
| ? | 28 | `FlgSet_st7c` |  |
| `0x80112c74` | 12 | `SagyobFlgSet00` |  |
| `0x80112c80` | 248 | `SagyobItemAct` | awp (s0) |
| `0x80112d78` | 212 | `ItemChk` | awp (s1), ap_i (s0), asp (s2) |
| `0x80112ebc` | 76 | `TalkChk` | awp (v0) |
| `0x801126cc` | 736 | `Sagyob` | awp (s0) |
| `0x80112f08` | 132 | `ItemChkMsg00Sagyob` | awp (s0), asp (s1) |
| `0x80112b04` | 368 | `ItemGive` | awp (s3), ap_i (s1), asp_i (s0), asp (s2) |
| `0x80112f94` | 208 | `SagyobItemAct2` | awp (s0) |
| `0x80112e4c` | 112 | `NF_ItemExchange` | awp (v0), twp (s0), asp (v0), keepItemT (a2), keepItem (s1), i (a1) |
| ? | 220 | `MapActSprite` | mwp (s0), z (v0), x (a2) |
| ? | 56 | `SteamInit` | mwp (v1) |
| ? | 2548 | `Steam` | mwp (s0), status (s6), twp (s1), ewp (v1) |
| ? | 1100 | `StAct00` | ewp (s0), wait (sp+0x34) |
| ? | 336 | `HaikiInit` | mwp (s0), ewp3 (s1), ewp2 (s1), ewp1 (s1), ewp0 (s1) |
| ? | 180 | `HaikiInit2` | ewp (a0), mwp (a1) |
| ? | 1392 | `Haiki` | ewp (s0), wait (sp+0x34) |
| ? | 56 | `FanInit` | mwp (v1) |
| ? | 224 | `Fan` | mwp (a0) |
| ? | 56 | `FanInit_m0` | mwp (v1) |
| ? | 420 | `Fan_m0` | mwp (s0), status (s2) |
| ? | 56 | `FanInit_m2` | mwp (v1) |
| ? | 380 | `Fan_m2` | mwp (s0), status (s2) |
| ? | 56 | `FanInit_m5` | mwp (v1) |
| ? | 548 | `Fan_m5` | mwp (s0), status (s2) |
| ? | 60 | `LastPipeInitL_L` | mwp (v1) |
| ? | 64 | `LastPipeInitL_R` | mwp (a0) |
| ? | 64 | `LastPipeInitR_L` | mwp (a0) |
| ? | 64 | `LastPipeInitR_R` | mwp (a0) |
| ? | 532 | `LastPipe` | mwp (v0) |
| ? | 264 | `LastMes00` | ewp (s0) |
| ? | 384 | `RevSnowMaster` | ewp (s0), ewp1 (sp+0x18) |
| ? | 664 | `RevSnow` | ewp (s0) |
| ? | 56 | `SteamICEInit` | mwp (v1) |
| ? | 88 | `SteamICE` | mwp (s0) |
| `0x80112f8c` | 8 | `NF_NearItemGet` | awp (v0) |
| ? | 8 | `NF_NearItemGet64` | awp (v0) |
| `0x80113064` | 304 | `_NearItemGet` | awp (s2), r (s0), tsp (s1), twp (s0) |
| `0x80113194` | 8 | `ItemTorare` | awp (v0) |

