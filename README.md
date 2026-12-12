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

## Save data
Vanilla pockets are untouched. The new pockets live in SaveBlock1 bytes the retail game never uses (already inside the save, no save code patched):
`0x348C` (unused_348C, 400 bytes) = MEDICINE 42 + BATTLE ITEMS 58 slots, `0x2F18` (oldMan + dewfordTrends, 104 bytes) = POWER-UP 26 slots.
Items an old save keeps in the ITEMS pocket are moved to their pocket when the bag opens. Change the `*_OFFSET` / `*_SLOTS` values in
`bag6_pockets.c` / `bag6_defs.h` if another patch uses those bytes.


## Test NPC (eventscripts)
`eventscripts` hooks `EventScript_Bag6_Test` (assembly/overworld_scripts/bag6_test.s) onto Pallet Town person event 1
(`npc 3 0 1 ...`; change the numbers to use another NPC). Talk to the NPC:
1. **YES** to the first question: 68 test items are put in the bag (6 ITEMS, 15 MEDICINE, 19 POWER-UP, 16 BATTLE ITEMS, 5 POKE BALLS, 5 KEY ITEMS, plus a TM and a berry for the TM Case / Berry Pouch). Press START > BAG and look at every pocket.
2. **NO**, then **YES** to the second question: `Bag6_Test_CheckBag` (src/bag6/bag6_test.c) checks that every test item is stored once, in the right pocket. Run it again after saving and reloading to test that the new pockets persist, and after loading an old save to test the migration.
3. **NO, NO**, then **YES**: empties all 8 pockets so you can start over.
The first question also gives a Potion, a Rare Candy and an X Attack through the normal item message, so you can read the "put in the ... POCKET" text for each new pocket.
Things to try: switch pockets with L/R and D-pad, use / toss / give / register items from each pocket, sell in a shop, deposit to the PC, open the bag in battle, Old Man / Pokedude tutorials.

## Credits
Shiny Miner