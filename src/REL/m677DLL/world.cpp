/* world.cpp -- creates the game's objects */
#include "REL/m677DLL/world.h"
#include "REL/m677DLL/camera_obj.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/event_table.h"
#include "REL/m677DLL/game_event.h"
#include "REL/m677DLL/host.h"
#include "REL/m677DLL/map.h"
#include "REL/m677DLL/message.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/rope.h"
#include "REL/m677DLL/util.h"
#include "REL/m677DLL/rope_select.h"
#include "REL/m677DLL/ev_bombhey.h"
#include "REL/m677DLL/ev_bubble.h"
#include "REL/m677DLL/ev_coins_get.h"
#include "REL/m677DLL/ev_coins_stolen.h"
#include "REL/m677DLL/ev_dossun.h"
#include "REL/m677DLL/ev_golden_koopa.h"
#include "REL/m677DLL/ev_jump_up.h"
#include "REL/m677DLL/ev_kinoko.h"
#include "REL/m677DLL/ev_koopa.h"
#include "REL/m677DLL/ev_koopa_bomb.h"
#include "REL/m677DLL/ev_meteor.h"
#include "REL/m677DLL/ev_pitfall.h"
#include "REL/m677DLL/ev_stage_rotation.h"
#include "REL/m677DLL/ev_tarai.h"
#include "REL/m677DLL/ev_taru.h"
#include "REL/m677DLL/ev_togezoh.h"
#include "REL/m677DLL/ev_wanwan.h"
#include <vector>

namespace m677 {

CWorld::CWorld()
{
}

CWorld::~CWorld()
{
    delete CGameEvent::getInstancePtr();
    delete CHost::getInstancePtr();
}

void CWorld::createCamera()
{
    new CCameraObj;
}

void CWorld::createMap()
{
    new CMap;
}

void CWorld::createHost()
{
    static Vec pos = { 0.0f, 0.0f, -MeterToCm(3.85) };
    new CHost(&pos);
}

/* the one human against the three */
void CWorld::createPlayer()
{
    static Vec pos = { 0.0f, 0.0f, MeterToCm(6.67) };
    for (int i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            new CPlayer(i, &pos);
            CMessage::SetPlayer(i);
            break;
        }
    }
}

/* four ropes that hang over the player, each a little to a side */
void CWorld::createRope()
{
    struct CRopeParam {
        Vec pos;
        unsigned int dataNum;
    };
    static CRopeParam s_rope[] = {
        { { -MeterToCm(4.0), 0.0f, MeterToCm(3.5) }, 0x88000F },
        { { -MeterToCm(1.35), 0.0f, MeterToCm(3.5) }, 0x880010 },
        { { MeterToCm(1.35), 0.0f, MeterToCm(3.5) }, 0x880011 },
        { { MeterToCm(4.0), 0.0f, MeterToCm(3.5) }, 0x880012 },
    };
    CPlayer *player = CPlayer::getInstance();
    float y = 0.6 * player->getHeight();
    float len = 580.0f;
    for (int i = 0; i < 4; i++) {
        const CRopeParam &param = s_rope[i];
        float angle = CRandom::frandom(2 * (float)M_PI);
        float r = len * CRandom::frandom(0.1f, 0.2f);
        Vec start = param.pos;
        Vec end = param.pos;
        start.y = y + len;
        end.y = start.y + 0.6 * len;
        end.x += r * sin(angle);
        end.z += r * cos(angle);
        new CRope(i, &start, &end, len, param.dataNum);
    }
}

int CWorld::createEvent(int no, int mess)
{
    new CRopeSelect;
    int event = no;
    if (event < 0 || event >= NUMBEROF_EVENT) {
        std::vector<int> list(NUMBEROF_EVENT * 2U, 0);
        list.clear();
        for (int i = 0; i < NUMBEROF_EVENT; i++) {
            const CEventParam *param = GetEventParam(i);
            for (int j = 0; j < param->messNum; j++) {
                list.push_back(i);
            }
        }
        event = list.at(CRandom::irandom(list.size()));
    }
    SetCurrentEvent(event);
    const CEventParam *param = GetEventParam(event);
    int type = param->type;
    int messNo = no < 0 ? CRandom::irandom(param->messNum) : Clamp(mess, 0, param->messNum - 1);
    switch (type) {
        case EVENT_GOLDEN_KOOPA: new CEvGoldenKoopa; break;
        case EVENT_STAGE_ROTATION: new CEvStageRotation; break;
        case EVENT_TARU: new CEvTaru; break;
        case EVENT_DOSSUN: new CEvDossun; break;
        case EVENT_JUMP_UP: new CEvJumpUp; break;
        case EVENT_TARAI: new CEvTarai; break;
        case EVENT_PITFALL: new CEvPitfall; break;
        case EVENT_TOGEZOH: new CEvTogezoh; break;
        case EVENT_METEOR: new CEvMeteor; break;
        case EVENT_BUBBLE: new CEvBubble; break;
        case EVENT_BOMBHEY: new CEvBombhey; break;
        case EVENT_WANWAN: new CEvWanwan; break;
        case EVENT_COINS_STOLEN: new CEvCoinsStolen; break;
        case EVENT_COINS_GET: new CEvCoinsGet; break;
        case EVENT_KINOKO: new CEvKinoko; break;
        case EVENT_KOOPA: new CEvKoopa; break;
        case EVENT_KOOPA_BOMB: new CEvKoopaBomb; break;
    }
    CGameEvent *ev = CGameEvent::getInstancePtr();
    if (ev) {
        ev->init();
    }
    return param->mess[messNo];
}

void CWorld::createEffect()
{
    new CEffectMan;
}

} // namespace m677
