#include "global.h"
#include "item.h"
#include "load_save.h"
#include "constants/items.h"
#include "bag6_defs.h"

#define MEDICINE_OFFSET  0x348C
#define BATTLE_OFFSET    (MEDICINE_OFFSET + BAG6_MEDICINE_SLOTS * 4)
#define POWERUP_OFFSET   0x2F18

_Static_assert(BAG6_MEDICINE_SLOTS + BAG6_BATTLE_SLOTS <= 100, "unused_348C is 400 bytes = 100 slots");
_Static_assert(BAG6_POWERUP_SLOTS <= 26, "oldMan + dewfordTrends is 104 bytes = 26 slots");

#define SB1_SLOTS(off) ((struct ItemSlot *) ((u8 *) gSaveBlock1Ptr + (off)))

void Bag6_SetBagPocketsPointers(void)
{
    gBagPocketsRam[BAG6_POCKET_ITEMS - 1].itemSlots       = gSaveBlock1Ptr->bagPocket_Items;
    gBagPocketsRam[BAG6_POCKET_ITEMS - 1].capacity        = BAG_ITEMS_COUNT;
    gBagPocketsRam[BAG6_POCKET_KEY_ITEMS - 1].itemSlots   = gSaveBlock1Ptr->bagPocket_KeyItems;
    gBagPocketsRam[BAG6_POCKET_KEY_ITEMS - 1].capacity    = BAG_KEYITEMS_COUNT;
    gBagPocketsRam[BAG6_POCKET_POKE_BALLS - 1].itemSlots  = gSaveBlock1Ptr->bagPocket_PokeBalls;
    gBagPocketsRam[BAG6_POCKET_POKE_BALLS - 1].capacity   = BAG_POKEBALLS_COUNT;
    gBagPocketsRam[BAG6_POCKET_TM_CASE - 1].itemSlots     = gSaveBlock1Ptr->bagPocket_TMHM;
    gBagPocketsRam[BAG6_POCKET_TM_CASE - 1].capacity      = BAG_TMHM_COUNT;
    gBagPocketsRam[BAG6_POCKET_BERRY_POUCH - 1].itemSlots = gSaveBlock1Ptr->bagPocket_Berries;
    gBagPocketsRam[BAG6_POCKET_BERRY_POUCH - 1].capacity  = BAG_BERRIES_COUNT;

    gBagPocketsRam[BAG6_POCKET_MEDICINE - 1].itemSlots     = SB1_SLOTS(MEDICINE_OFFSET);
    gBagPocketsRam[BAG6_POCKET_MEDICINE - 1].capacity      = BAG6_MEDICINE_SLOTS;
    gBagPocketsRam[BAG6_POCKET_POWER_UP - 1].itemSlots     = SB1_SLOTS(POWERUP_OFFSET);
    gBagPocketsRam[BAG6_POCKET_POWER_UP - 1].capacity      = BAG6_POWERUP_SLOTS;
    gBagPocketsRam[BAG6_POCKET_BATTLE_ITEMS - 1].itemSlots = SB1_SLOTS(BATTLE_OFFSET);
    gBagPocketsRam[BAG6_POCKET_BATTLE_ITEMS - 1].capacity  = BAG6_BATTLE_SLOTS;
}

struct PocketRange
{
    u16 first;
    u16 last;
    u8 pocket;
};

static const struct PocketRange sPocketRanges[] =
{
    {ITEM_POTION,          ITEM_SACRED_ASH,      BAG6_POCKET_MEDICINE},
    {ITEM_HP_UP,           ITEM_PP_MAX,          BAG6_POCKET_POWER_UP},
    {ITEM_SUN_STONE,       ITEM_LEAF_STONE,      BAG6_POCKET_POWER_UP},
    {ITEM_KINGS_ROCK,      ITEM_KINGS_ROCK,      BAG6_POCKET_POWER_UP},
    {ITEM_DEEP_SEA_TOOTH,  ITEM_DEEP_SEA_SCALE,  BAG6_POCKET_POWER_UP},
    {ITEM_METAL_COAT,      ITEM_METAL_COAT,      BAG6_POCKET_POWER_UP},
    {ITEM_DRAGON_SCALE,    ITEM_DRAGON_SCALE,    BAG6_POCKET_POWER_UP},
    {ITEM_UP_GRADE,        ITEM_UP_GRADE,        BAG6_POCKET_POWER_UP},
    {ITEM_GUARD_SPEC,      ITEM_FLUFFY_TAIL,     BAG6_POCKET_BATTLE_ITEMS},
};

extern const struct Item gItems[];
extern u16 SanitizeItemId(u16 itemId);

u8 Bag6_ItemId_GetPocket(u16 itemId)
{
    u32 i;
    const struct Item *item;

    itemId = SanitizeItemId(itemId);
    item = &gItems[itemId];

    if (item->pocket != BAG6_POCKET_ITEMS || itemId == ITEM_NONE)
        return item->pocket;

    for (i = 0; i < ARRAY_COUNT(sPocketRanges); i++)
    {
        if (itemId >= sPocketRanges[i].first && itemId <= sPocketRanges[i].last)
            return sPocketRanges[i].pocket;
    }

    if (item->holdEffect != 0)
        return BAG6_POCKET_BATTLE_ITEMS;

    return BAG6_POCKET_ITEMS;
}

void Bag6_ClearBag(void)
{
    u32 i;
    for (i = 0; i < BAG6_NUM_POCKET_IDS; i++)
        ClearItemSlots(gBagPocketsRam[i].itemSlots, gBagPocketsRam[i].capacity);
}

void Bag6_ApplyNewEncryptionKeyToBagItems(u32 key)
{
    u32 i, j;
    for (i = 0; i < BAG6_NUM_POCKET_IDS; i++)
    {
        for (j = 0; j < gBagPocketsRam[i].capacity; j++)
            ApplyNewEncryptionKeyToHword(&gBagPocketsRam[i].itemSlots[j].quantity, key);
    }
}

void Bag6_FixPockets(void)
{
    u32 p, i;
    u16 key = (u16) *(u32 *) ((u8 *) gSaveBlock2Ptr + 0xF20);

    for (p = 0; p < BAG6_NUM_POCKET_IDS; p++)
    {
        const struct BagPocket *pocket = &gBagPocketsRam[p];

        for (i = 0; i < pocket->capacity; i++)
        {
            struct ItemSlot *slot = &pocket->itemSlots[i];
            u16 item = slot->itemId;
            u16 qty;
            u8 dest;

            if (item == ITEM_NONE)
                continue;

            qty = slot->quantity ^ key;
            dest = (item < ITEMS_COUNT) ? Bag6_ItemId_GetPocket(item) : 0;
            if (dest == p + 1 && qty > 0 && qty <= 999)
                continue;

            slot->itemId = ITEM_NONE;
            slot->quantity = key;

            if (dest != 0 && qty > 0 && qty <= 999)
                AddBagItem(item, qty);
        }
    }
}
