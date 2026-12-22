#include "REL/m622DLL/minigame.h"
#include "REL/m622DLL/player.h"
#include "REL/m622DLL/belt.h"
#include "REL/m622DLL/random.h"
#include "REL/m622DLL/score.h"
#include "REL/m622DLL/sound3d.h"

namespace m622 {

static int s_unused; /* never read; it keeps the .bss layout */
static bool s_coinSeF;
static bool s_bagSeF;
TLinkList<CPlayer> CPlayer::list;

static const Vec s_startPos[4] = {
    { 210.0f, 0.0f, -655.0f },
    { 210.0f, 0.0f, -375.0f },
    { 210.0f, 0.0f, -85.0f },
    { 210.0f, 0.0f, 205.0f },
};

void CPlayer::GetStartPos(Vec *pos, int no)
{
    SetVec(pos, s_startPos[no].x - 2000.0f, s_startPos[no].y, s_startPos[no].z - 50.0f);
}

void CPlayer::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

CPlayer::CPlayer(int no)
    : m_rotY(90.0f), m_model(GwPlayerConf[no].charNo, 2), m_vibrateBomb(0), m_vibratePunch(0), m_score(0), m_chest(0)
{
    insertBack(&list);
    m_playerNo = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_comDif = GwPlayerConf[no].comDif;
    m_padNo = (GwPlayerConf[no].type != 0) ? -1 : GwPlayerConf[no].padNo;
    m_motion = -1;
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x930000);
    addMotion(0x930001);
    addMotion(0x930002);
    addMotion(0x8E00A7);
    addMotion(0x93000F);
    addMotion(0x930015);
    addMotion(0x930026);
    addMotion(0x930028);
#line 102
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    CScore::getInstance()->create(m_playerNo, m_charNo);
    CScore::getInstance()->setScore(m_playerNo, 0);
    GetStartPos(&m_pos, m_playerNo);
    initCom();
    setMotion(0, false);
    setProc(&CPlayer::procIntro);
}

CPlayer::~CPlayer() {}

s16 CPlayer::addMotion(unsigned int dataNum)
{
    s16 id = CharMotionCreate(m_charNo, dataNum);
    m_mot_id.push_back(id);
    return id;
}

void CPlayer::UpdateAll()
{
    s_coinSeF = false;
    s_bagSeF = false;
    TLinkList<CPlayer>::exec(&list, Update);
    CPlayer *player = list.begin();
    if (player != list.end()) {
        player->unlink();
        player->insertBack(&list);
    }
}

void CPlayer::FinishAll() {}

void CPlayer::startIdle()
{
    setMotion(0, false);
}

void CPlayer::procIntro()
{
    m_pos.x += 11.666667f;
    if (m_pos.x > 210.0f) {
        m_pos.x = 210.0f;
        setProc(&CPlayer::procTurn);
    }
    setMotion(2, false);
}

bool CPlayer::ResultAll()
{
    s16 charNo[4];
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    bool draw = true;
    int num = 0;
    while (player != end) {
        charNo[num++] = player->m_charNo;
        if (player->m_score > 0) {
            player->startWin();
            draw = false;
        } else {
            player->startLose();
        }
        GWMgCoinSet(player->m_playerNo, player->m_score);
        player = player->next();
    }
    return draw;
}

void CPlayer::startWin()
{
    setProc(&CPlayer::procWin);
}

void CPlayer::procWin()
{
    setMotion(6, true);
}

void CPlayer::startLose()
{
    setProc(&CPlayer::procLose);
}

void CPlayer::procLose()
{
    setMotion(7, true);
}

void CPlayer::Update(CPlayer *player)
{
    (player->*player->m_proc)();
    player->updateVibrate();
    player->updateModel();
    player->m_frame++;
}

void CPlayer::updateModel()
{
    Vec rot = { 0.0f, 0.0f, 0.0f };
    rot.y = m_rotY;
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

void CPlayer::updateVibrate()
{
    int type = 0;
    if (m_vibratePunch > 0) {
        type = 2;
        m_vibratePunch--;
    }
    if (m_vibrateBomb > 0) {
        type = 1;
        m_vibrateBomb--;
    }
    if (m_padNo >= 0 && type > 0) {
        if (type == 1) {
            omVibrate(m_playerNo, 20, 7, 3);
        } else {
            omVibrate(m_playerNo, 20, 20, 0);
        }
    }
}

void CPlayer::setMotion(int no, bool once)
{
    HU3D_MODELID id = m_model.id();
    s16 &ref = m_mot_id.at(no);
    s16 motion = ref;
    if (m_motion != no) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, motion, 0.0f, 8.0f, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
    }
}

void CPlayer::procTurn()
{
    m_rotY -= 3.0f;
    if (m_rotY < 0.0f) {
        m_rotY = 0.0f;
        setMotion(0, false);
    } else {
        setMotion(1, false);
    }
    if (CGameObject::GetUpdateMode() == 2) {
        m_rotY = 0.0f;
        setProc(&CPlayer::procPlay);
    }
}

bool CPlayer::isPush()
{
    int button = HuPadBtnDown[m_padNo];
    return (button & PAD_BUTTON_A) != 0;
}

void CPlayer::updateStunMotion()
{
    if (!m_motionEnd) {
        if (CharMotionShiftIDGet(m_charNo) < 0 && CharMotionEndCheck(m_charNo)) {
            m_motionEnd = true;
        }
    } else {
        setMotion(5, false);
    }
}

void CPlayer::procPunch()
{
    m_stunTimer++;
    updateStunMotion();
    if (m_stunTimer > 102.0f) {
        setProc(&CPlayer::procPlay);
        return;
    }
}

void CPlayer::procBomb()
{
    m_stunTimer++;
    if (!m_blast) {
        if (m_chest->isMoving()) {
            m_vibrateBomb = 30;
            m_blast = true;
            m_motionEnd = false;
            setMotion(4, true);
        }
        return;
    } else {
        updateStunMotion();
        if (m_stunTimer > 162.0f) {
            setProc(&CPlayer::procPlay);
            return;
        }
    }
}

void CPlayer::procHit()
{
    m_timer++;
    if (m_timer > 45.0f) {
        m_timer = 0;
        initCom();
        m_chest = 0;
        setMotion(0, false);
        setProc(&CPlayer::procHitEnd);
    } else if (m_chest && m_timer == 14) {
        if (m_chest->open(m_model.id(), m_charNo)) {
            int item = m_chest->startItem();
            switch (item) {
                case 0:
                    m_score += 1;
                    if (!s_coinSeF) {
                        PlaySound3D(1, 7, &m_pos);
                        s_coinSeF = true;
                    }
                    CScore::getInstance()->setScore(m_playerNo, m_score);
                    break;
                case 1:
                    m_score += 5;
                    if (!s_bagSeF) {
                        PlaySound3D(1, 0x13, &m_pos);
                        s_bagSeF = true;
                    }
                    CScore::getInstance()->setScore(m_playerNo, m_score);
                    break;
                case 2:
                    m_vibratePunch = 30;
                    m_stunTimer = 0;
                    m_motionEnd = false;
                    setMotion(4, true);
                    setProc(&CPlayer::procPunch);
                    break;
                case 3:
                    m_stunTimer = 0;
                    m_blast = false;
                    setProc(&CPlayer::procBomb);
                    break;
            }
        }
    }
}

void CPlayer::procHitEnd()
{
    if (m_timer++ > 9.0f) {
        setProc(&CPlayer::procPlay);
        return;
    }
}

inline void CPlayer::startHit()
{
    setMotion(3, true);
    m_chest = CChest::Find(m_playerNo);
    m_timer = 0;
    setProc(&CPlayer::procHit);
}

inline bool CPlayer::getInput()
{
    if (m_padNo < 0) {
        return isPushCom();
    } else {
        return isPush();
    }
}

void CPlayer::procPlay()
{
    if (CGameObject::GetUpdateMode() != 2) {
        setMotion(0, false);
        return;
    }
    bool push = getInput();
    if (push) {
        startHit();
    } else {
        startIdle();
    }
}

void CPlayer::initCom()
{
    switch (m_comDif) {
        case 0:
        case 1:
        case 2:
        case 3:
            break;
    }
}

bool CPlayer::isPushCom()
{
    int item = CChest::GetItemType(m_playerNo);
    if (item < 0) {
        m_comWait = 0;
        return false;
    }
    if (CRandom::irandom() & 7) {
        return false;
    }
    if (m_comWait != 0) {
        return false;
    }
    m_comWait = 1;
    switch (m_comDif) {
        case 0:
            if (item >= 2) {
                if ((CRandom::irandom() & 1) == 0) {
                    return true;
                }
            } else {
                if ((CRandom::irandom() & 3) == 0) {
                    return true;
                }
            }
            break;
        case 1:
            if ((CRandom::irandom() & 1) == 0) {
                return true;
            }
            break;
        case 2:
            if ((CRandom::irandom() & 1) == 0) {
                return true;
            }
            if ((CRandom::irandom() & 7) == 0) {
                return false;
            }
            if (item < 2) {
                return true;
            }
            break;
        case 3:
            if ((CRandom::irandom() & 7) == 0) {
                return true;
            }
            if ((CRandom::irandom() & 15) == 0) {
                return false;
            }
            if (item < 2) {
                return true;
            }
            break;
    }
    return false;
}

} // namespace m622
