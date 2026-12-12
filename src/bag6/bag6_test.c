#include "global.h"
#include "item.h"
#include "constants/items.h"
#include "bag6_defs.h"

extern u16 gSpecialVar_Result;
extern u16 gSpecialVar_0x8004;
extern u16 gSpecialVar_0x8005;

struct TestItem
{
    u16 item;
    u8 pocket;
};

static const struct TestItem sTestItems[] =
{
    {86, 1},
    {83, 1},
    {84, 1},
    {85, 1},
    {110, 1},
    {111, 1},
    {13, 6},
    {22, 6},
    {21, 6},
    {20, 6},
    {19, 6},
    {24, 6},
    {25, 6},
    {14, 6},
    {18, 6},
    {23, 6},
    {34, 6},
    {36, 6},
    {44, 6},
    {45, 6},
    {39, 6},
    {68, 7},
    {63, 7},
    {64, 7},
    {65, 7},
    {66, 7},
    {67, 7},
    {70, 7},
    {69, 7},
    {71, 7},
    {95, 7},
    {97, 7},
    {96, 7},
    {98, 7},
    {94, 7},
    {93, 7},
    {187, 7},
    {199, 7},
    {201, 7},
    {218, 7},
    {75, 8},
    {76, 8},
    {77, 8},
    {78, 8},
    {79, 8},
    {73, 8},
    {74, 8},
    {80, 8},
    {81, 8},
    {200, 8},
    {183, 8},
    {196, 8},
    {198, 8},
    {219, 8},
    {179, 8},
    {180, 8},
    {4, 3},
    {3, 3},
    {2, 3},
    {1, 3},
    {5, 3},
    {262, 2},
    {263, 2},
    {264, 2},
    {260, 2},
    {261, 2},
    {289, 4},
    {139, 5}
};

void Bag6_Test_CheckBag(void)
{
    u32 t, p, i;
    u16 bad = 0, found = 0, firstBad = 0;

    for (t = 0; t < ARRAY_COUNT(sTestItems); t++)
    {
        u16 item = sTestItems[t].item;
        u8 where = 0, copies = 0;

        for (p = 0; p < BAG6_NUM_POCKET_IDS; p++)
        {
            for (i = 0; i < gBagPockets[p].capacity; i++)
            {
                if (gBagPockets[p].itemSlots[i].itemId == item)
                {
                    where = p + 1;
                    copies++;
                }
            }
        }

        if (copies == 0)
            continue;

        found++;
        if (copies != 1 || where != sTestItems[t].pocket)
        {
            if (bad == 0)
                firstBad = item;
            bad++;
        }
    }

    gSpecialVar_0x8004 = firstBad;
    gSpecialVar_0x8005 = found;
    gSpecialVar_Result = bad;
}
