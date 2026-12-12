# Vanilla FireRed bag with 6 pockets



https://github.com/user-attachments/assets/f03b1796-bda1-455a-b5b1-21eb6bf4ea6d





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

## Credits
Shiny Miner
