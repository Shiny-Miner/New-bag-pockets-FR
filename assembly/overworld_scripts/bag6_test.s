.align 2
.thumb

.include "../xse_commands.s"
.include "../xse_defines.s"

.global EventScript_Bag6_Test

EventScript_Bag6_Test:
    lock
    faceplayer
    msgbox gText_Bag6Test_AskGive MSG_YESNO
    compare LASTRESULT FALSE
    if TRUE _goto EventScript_Bag6_Test_AskCheck

    additem 86 5
    additem 83 3
    additem 84 3
    additem 85 2
    additem 110 1
    additem 111 2

    additem 13 5
    additem 22 3
    additem 21 2
    additem 20 1
    additem 19 2
    additem 24 2
    additem 25 1
    additem 14 3
    additem 18 2
    additem 23 2
    additem 34 1
    additem 36 1
    additem 44 1
    additem 45 1
    additem 39 1

    additem 68 10
    additem 63 2
    additem 64 1
    additem 65 1
    additem 66 1
    additem 67 1
    additem 70 1
    additem 69 2
    additem 71 1
    additem 95 1
    additem 97 1
    additem 96 1
    additem 98 1
    additem 94 1
    additem 93 1
    additem 187 1
    additem 199 1
    additem 201 1
    additem 218 1

    additem 75 3
    additem 76 3
    additem 77 3
    additem 78 2
    additem 79 2
    additem 73 2
    additem 74 2
    additem 80 1
    additem 81 1
    additem 200 1
    additem 183 1
    additem 196 1
    additem 198 1
    additem 219 1
    additem 179 1
    additem 180 1

    additem 4 10
    additem 3 5
    additem 2 3
    additem 1 1
    additem 5 2

    additem 262 1
    additem 263 1
    additem 264 1
    additem 260 1
    additem 261 1

    additem 289 1

    additem 139 3

    msgbox gText_Bag6Test_Given MSG_NORMAL

    giveitem 13 1 MSG_OBTAIN
    giveitem 68 1 MSG_OBTAIN
    giveitem 75 1 MSG_OBTAIN
    release
    end

EventScript_Bag6_Test_AskCheck:
    msgbox gText_Bag6Test_AskCheck MSG_YESNO
    compare LASTRESULT FALSE
    if TRUE _goto EventScript_Bag6_Test_AskClear
    callasm Bag6_Test_CheckBag
    compare 0x8005 0x0
    if TRUE _goto EventScript_Bag6_Test_NothingFound
    compare LASTRESULT 0x0
    if TRUE _goto EventScript_Bag6_Test_AllGood
    buffernumber 0x0 LASTRESULT
    getitemname 0x1 0x8004
    msgbox gText_Bag6Test_Wrong MSG_NORMAL
    release
    end

EventScript_Bag6_Test_AllGood:
    buffernumber 0x0 0x8005
    msgbox gText_Bag6Test_Good MSG_NORMAL
    release
    end

EventScript_Bag6_Test_NothingFound:
    msgbox gText_Bag6Test_Nothing MSG_NORMAL
    release
    end

EventScript_Bag6_Test_AskClear:
    msgbox gText_Bag6Test_AskClear MSG_YESNO
    compare LASTRESULT FALSE
    if TRUE _goto EventScript_Bag6_Test_Bye
    callasm Bag6_ClearBag
    msgbox gText_Bag6Test_Cleared MSG_NORMAL
    release
    end

EventScript_Bag6_Test_Bye:
    msgbox gText_Bag6Test_Bye MSG_NORMAL
    release
    end
