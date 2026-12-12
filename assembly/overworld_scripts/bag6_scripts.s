.align 2
.thumb

.include "../xse_commands.s"
.include "../xse_defines.s"

.global EventScript_Bag6_PutAwayPocketName

EventScript_Bag6_PutAwayPocketName:
    compare LASTRESULT 0x1
    if TRUE _goto EventScript_Bag6_PutAway_Items
    compare LASTRESULT 0x2
    if TRUE _goto EventScript_Bag6_PutAway_KeyItems
    compare LASTRESULT 0x3
    if TRUE _goto EventScript_Bag6_PutAway_PokeBalls
    compare LASTRESULT 0x4
    if TRUE _goto EventScript_Bag6_PutAway_TMCase
    compare LASTRESULT 0x5
    if TRUE _goto EventScript_Bag6_PutAway_BerryPouch
    compare LASTRESULT 0x6
    if TRUE _goto EventScript_Bag6_PutAway_Medicine
    compare LASTRESULT 0x7
    if TRUE _goto EventScript_Bag6_PutAway_PowerUp
    compare LASTRESULT 0x8
    if TRUE _goto EventScript_Bag6_PutAway_Battle
    return

EventScript_Bag6_PutAway_Items:
    bufferstd 0x2 24
    return

EventScript_Bag6_PutAway_KeyItems:
    bufferstd 0x2 25
    return

EventScript_Bag6_PutAway_PokeBalls:
    bufferstd 0x2 26
    return

EventScript_Bag6_PutAway_TMCase:
    bufferstd 0x2 27
    return

EventScript_Bag6_PutAway_BerryPouch:
    bufferstd 0x2 28
    return

EventScript_Bag6_PutAway_Medicine:
    bufferstring 0x2 gText_Bag6_PutAway_Medicine
    return

EventScript_Bag6_PutAway_PowerUp:
    bufferstring 0x2 gText_Bag6_PutAway_PowerUp
    return

EventScript_Bag6_PutAway_Battle:
    bufferstring 0x2 gText_Bag6_PutAway_Battle
    return
