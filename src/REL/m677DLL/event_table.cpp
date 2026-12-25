/* event_table.cpp */
#include "REL/m677DLL/event_table.h"
#include "REL/m677DLL/assert.h"
#include "REL/m677DLL/game.h"

namespace m677 {

static const CEventParam events[] = {
    { EVENT_GOLDEN_KOOPA, 2, { 0x460005, 0x460006 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev01: Golden Koopa" },
    { EVENT_STAGE_ROTATION, 2, { 0x460007, 0x460008 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev02: Stage rotation" },
    { EVENT_TARU, 2, { 0x460009, 0x46000A }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev03: Taru falls" },
    { EVENT_DOSSUN, 2, { 0x46000B, 0x46000C }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev04: Dossun falls" },
    { EVENT_JUMP_UP, 2, { 0x46000D, 0x46000E }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev05: Jump up!" },
    { EVENT_TARAI, 2, { 0x46000F, 0x460010 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev06: Tarai falls" },
    { EVENT_PITFALL, 2, { 0x460011, 0x460012 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev07: Pitfall" },
    { EVENT_TOGEZOH, 2, { 0x460013, 0x460014 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev08: Togezoh falls" },
    { EVENT_METEOR, 1, { 0x460015, 0x460015 }, 0x88000B, 0x880006, 0, -1, 0x3CF, 0x3CD,
        "Ev09: Meteoric fall" },
    { EVENT_BUBBLE, 2, { 0x460016, 0x460017 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev10: Bubble falls" },
    { EVENT_BOMBHEY, 2, { 0x460018, 0x460019 }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev11: Bomb-hey falls" },
    { EVENT_WANWAN, 2, { 0x46001A, 0x46001B }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev12: Wan-wan chase" },
    { EVENT_COINS_STOLEN, 2, { 0x46001C, 0x46001D }, 0x880005, 0x880005, 0, 0x3CB, 0x3CD, 0x3CB,
        "Ev13: Coins stolen" },
    { EVENT_COINS_GET, 2, { 0x46001E, 0x46001F }, 0x880008, 0x88000C, 0, 0x3CC, 0x3CD, 0x3CF,
        "Ev14: Coins get!" },
    { EVENT_KINOKO, 2, { 0x460020, 0x460021 }, 0x880008, 0x88000C, 0, 0x3CC, 0x3CD, 0x3CF,
        "Ev15: Kinoko get" },
    { EVENT_KOOPA, 1, { 0x460022, 0x460022 }, 0x880004, 0x880004, 100, -1, 0x3D2, -1,
        "Ev16: Koopa falls" },
    { EVENT_KOOPA_BOMB, 1, { 0x460023, 0x460023 }, 0x88000B, 0x880006, 0, -1, 0x3D2, 0x3CD,
        "Ev17: Koopa-bomb" },
};
static const int events_num = sizeof(events) / sizeof(events[0]);

static int current_event = -1;

const CEventParam *GetEventParam(int no)
{
    return &events[no];
}

const CEventParam *GetCurrentEventParam()
{
#line 50
    assert((current_event >= 0) && (current_event < events_num));
    return &events[current_event];
}

void SetCurrentEvent(int no)
{
    current_event = no;
}

} // namespace m677
