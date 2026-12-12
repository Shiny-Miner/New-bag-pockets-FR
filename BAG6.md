# Vanilla FireRed bag with 6 pockets

The original FireRed bag screen (same layout, bag picture, animations, context menus) now has 6 pockets:

    ITEMS  |  MEDICINE  |  POKE BALLS  |  POWER-UP  |  BATTLE ITEMS  |  KEY ITEMS      (L / R to switch)

TM Case and Berry Pouch stay where they are (opened from KEY ITEMS), like in vanilla FireRed.

| Pocket       | Contents                                                                              |
|--------------|---------------------------------------------------------------------------------------|
| MEDICINE     | Potion ... Sacred Ash (HP, PP, status, revives, flutes, juice)                        |
| POWER-UP     | HP Up ... PP Max (vitamins, Rare Candy, PP Up/Max), stones, King's Rock, Metal Coat, Dragon Scale, Up-Grade, Deep Sea Tooth/Scale |
| BATTLE ITEMS | Guard Spec., Dire Hit, X items, Poke Doll, Fluffy Tail + every other item with a hold effect |

Edit `sPocketRanges` in `src/bag6/bag6_pockets.c` to move items.

## How it works
The pocket count is hard-coded in the vanilla bag code, so this is the decomp's own `item_menu.c` compiled with 6 pockets
(`src/bag6/item_menu.c`, headers in `include/bag6`), hooked in at the vanilla entry points (`hooks`, 16 functions; the 4-argument
`DisplayItemMessageInBag` uses the stub in `bytereplacement` + `routinepointers`). Pocket pointers: the 21 references to the vanilla
pocket table are repointed to an 8-entry RAM table `gBagPocketsRam` (0x203FC40), filled by the hooked `SetBagPocketsPointers`
from `gSaveBlock1Ptr` (FireRed moves the save blocks by a random offset on every boot, so pocket addresses can never be constants) (`repoints`). `ItemId_GetPocket`, `ClearBag`,
`ApplyNewEncryptionKeyToBagItems` and `SetBagPocketsPointers` are replaced (`src/bag6/bag6_pockets.c`).
Animations: `Bag6MaleTiles/Bag6FemaleTiles` (graphics/Bag6) are 7 frames (closed + 6 pockets); `sAnims_Bag6` maps pocket -> frame.
Everything outside the bag (items, shops, PC, Pokedude...) goes through the same vanilla functions as before.
All ROM addresses/symbols were generated from / checked against `pokefirered.sym` (BPRE 1.0).

## Save data
Vanilla pockets are untouched. The new pockets live in SaveBlock1 bytes the retail game never uses (already inside the save, no save code patched):
`0x348C` (unused_348C, 400 bytes) = MEDICINE 42 + BATTLE ITEMS 58 slots, `0x2F18` (oldMan + dewfordTrends, 104 bytes) = POWER-UP 26 slots.
Items an old save keeps in the ITEMS pocket are moved to their pocket when the bag opens. Change the `*_OFFSET` / `*_SLOTS` values in
`bag6_pockets.c` / `bag6_defs.h` if another patch uses those bytes.

## Fixed after testing on a real build
- Save blocks move by a random offset on every boot: pocket table is now a RAM table filled at runtime.
- `SpriteCB_BagVisualSwitchingPockets` (vanilla, static in the decomp) was linked without its Thumb bit: `BPRE.ld` entry now ends with `| 1`.
- The bag picture used a recompiled affine animation table. agbcc (vanilla) stores each `AffineAnimCmd` in 8 bytes, a modern gcc build of the decomp header uses 6, so the engine read garbage and drew a zoomed/sheared bag. `sAffineAnimTable_Bag` (vanilla, in `BPRE.ld`) is used instead. (Found from a savestate: gOamMatrices[0] was (10,0,0,11) instead of (256,0,0,256).)
- "<PLAYER> put the <ITEM> in the <POCKET>": the ROM script that names the pocket only knew pockets 1-5. It is patched to jump to `EventScript_Bag6_PutAwayPocketName` (assembly/overworld_scripts/bag6_scripts.s, byte patch + pointer in `bytereplacement` / `routinepointers`), which knows all 8 (MEDICINE POCKET, POWER-UP POCKET, BATTLE ITEMS POCKET).
- `Bag6_FixPockets` read the save's encryption key through a struct field whose offset differs between agbcc (0xF20, real) and a modern gcc build of the decomp header (0xF1C), so every quantity decoded to garbage and the bag-open fixup deleted every item. The key is read at the real offset 0xF20 now. (Found by running AddBagItem + the fixup in an emulator on a savestate.)
- Corrupted USE/GIVE/TOSS menu frame and message box border: the 2-entry `BgTemplate` table was placed at a 2-byte aligned address (modern gcc packs it as 16-bit fields) but the vanilla engine (agbcc) reads it with 32-bit loads, which rotate on unaligned addresses, so `baseTile` came out as 8 and every window frame tile loaded 8 tiles too late. Both template tables are now `aligned(4)`. (Found by tracing LoadBgTiles in an emulator.)
- Item list buffers are sized for 58 entries (BATTLE ITEMS) instead of vanilla's 42.

## Test NPC (eventscripts)
`eventscripts` hooks `EventScript_Bag6_Test` (assembly/overworld_scripts/bag6_test.s) onto Pallet Town person event 1
(`npc 3 0 1 ...`; change the numbers to use another NPC). Talk to the NPC:
1. **YES** to the first question: 68 test items are put in the bag (6 ITEMS, 15 MEDICINE, 19 POWER-UP, 16 BATTLE ITEMS, 5 POKE BALLS, 5 KEY ITEMS, plus a TM and a berry for the TM Case / Berry Pouch). Press START > BAG and look at every pocket.
2. **NO**, then **YES** to the second question: `Bag6_Test_CheckBag` (src/bag6/bag6_test.c) checks that every test item is stored once, in the right pocket. Run it again after saving and reloading to test that the new pockets persist, and after loading an old save to test the migration.
3. **NO, NO**, then **YES**: empties all 8 pockets so you can start over.
The first question also gives a Potion, a Rare Candy and an X Attack through the normal item message, so you can read the "put in the ... POCKET" text for each new pocket.
Things to try: switch pockets with L/R and D-pad, use / toss / give / register items from each pocket, sell in a shop, deposit to the PC, open the bag in battle, Old Man / Pokedude tutorials.
Needs `xse_commands.s` / `xse_defines.s` at the repo root (included).

## Not done / check
- NOT built or run (no ARM toolchain here). Both C files pass a host syntax check against the decomp headers; build with `python scripts/make.py`.
- Frames 4-6 of the bag picture (MEDICINE, POWER-UP, BATTLE ITEMS) are mirrored copies of the vanilla pocket frames: placeholder art.
- The Old Man tutorial gives a Potion: it now lands in MEDICINE, so ITEMS is empty in that tutorial.
- Pocket names are drawn in a 72 px wide box: "BATTLE ITEMS" would not fit, so it says BATTLE (`strings/bag6.string`).
- `sBagCursorPos` / `sBagItemsAbove` use 24 bytes at 0x203FC10 and the pocket table 64 bytes at 0x203FC40 (free EWRAM past the last static in pokefirered.sym).
- Test: open the bag from the menu / battle / shop sell / PC deposit / give item, switch all 6 pockets, use/toss/register, save + reload, load an old save, Old Man + Pokedude tutorials.
