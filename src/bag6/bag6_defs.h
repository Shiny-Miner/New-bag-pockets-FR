#ifndef BAG6_DEFS_H
#define BAG6_DEFS_H

#define NUM_BAG_PAGES            6

#define BAG6_POCKET_ITEMS        1
#define BAG6_POCKET_KEY_ITEMS    2
#define BAG6_POCKET_POKE_BALLS   3
#define BAG6_POCKET_TM_CASE      4
#define BAG6_POCKET_BERRY_POUCH  5
#define BAG6_POCKET_MEDICINE     6
#define BAG6_POCKET_POWER_UP     7
#define BAG6_POCKET_BATTLE_ITEMS 8
#define BAG6_NUM_POCKET_IDS      8

#define BAG6_SCREEN_KEY          5

static const u8 sScreenToPocketId[NUM_BAG_PAGES] =
{
    BAG6_POCKET_ITEMS, BAG6_POCKET_MEDICINE, BAG6_POCKET_POKE_BALLS, BAG6_POCKET_POWER_UP, BAG6_POCKET_BATTLE_ITEMS, BAG6_POCKET_KEY_ITEMS
};
#define BAG6_POCKET_ID(screen)    (sScreenToPocketId[screen])
#define BAG6_POCKET_INDEX(screen) (sScreenToPocketId[screen] - 1)

static const u8 sScreenKind[NUM_BAG_PAGES] = {0, 0, 2, 0, 0, 1};

static const u8 sOpenArgToScreen[3] = {0, BAG6_SCREEN_KEY, 2};

#define BAG6_MEDICINE_SLOTS      42
#define BAG6_POWERUP_SLOTS       26
#define BAG6_BATTLE_SLOTS        58

#define BAG6_MAX_POCKET_SLOTS    58

extern u16 sBagCursorPos[NUM_BAG_PAGES];
extern u16 sBagItemsAbove[NUM_BAG_PAGES];

void Bag6_FixPockets(void);

extern const u8 gText_Bag6_Medicine[];
extern const u8 gText_Bag6_PowerUp[];
extern const u8 gText_Bag6_Battle[];
extern const u8 Bag6MaleTiles[];
extern const u8 Bag6FemaleTiles[];

#endif
