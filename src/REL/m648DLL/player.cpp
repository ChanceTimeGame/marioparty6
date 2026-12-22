#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/player.h"
#include "REL/m648DLL/button.h"
#include "REL/m648DLL/camera_obj.h"
#include "REL/m648DLL/random.h"
#include "REL/m648DLL/score.h"
#include "REL/m648DLL/sound3d.h"
#include "REL/m648DLL/target.h"

extern "C" {
#include "game/hsfex.h"
}

namespace m648 {

static CPlayer *s_winner;
TLinkList<CPlayer> CPlayer::list;

void CPlayer::GetStartPos(Vec *pos, int no)
{
    pos->x = no * 260 - 390;
    pos->y = 0.0f;
    pos->z = 0.0f;
}

void CPlayer::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CPlayer::InitModel(HU3D_MODELID id, bool disp)
{
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    if (disp) {
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
}

/* the hammers; meant for the 15 characters, but indexed by player number */
static const unsigned int s_itemData[15] = {
    0x6B0012, 0x6B0012, 0x6B0013, 0x6B0012, 0x6B0012, 0x6B0013, 0x6B0012, 0x6B0014,
    0x6B0012, 0x6B0015, 0x6B0014, 0x6B0015, 0x6B0015, 0x6B0015, 0x6B0015,
};

CPlayer::CPlayer(int no, int type, bool day)
    : m_finishF(false),
      m_model(GwPlayerConf[no].charNo, 2),
      m_itemModel(s_itemData[no]),
      m_itemScale(1.0f),
      m_clearF(false),
      m_winF(false),
      m_clearTime(MAX_TIME),
      m_vibrate(0),
      m_vibrateMiss(0),
      m_time(0),
      m_score(0),
      m_rotY(-90.0f),
      m_startF(false)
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
    addMotion(0x8E0099);
    addMotion(0x8E0098);
    addMotion(0x930006);
    addMotion(0x930028);
    addMotion(0x930001);
#line 133
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    InitModel(m_model.id(), true);
    InitModel(m_itemModel.id(), true);
    char *hook = CharModelItemHookGet(m_charNo, 4, 0);
    Hu3DModelHookSet(m_model.id(), hook, m_itemModel.id());
    GetStartPos(&m_pos, no);
    CScore::getInstance()->create(m_playerNo, m_charNo);
    CScore::getInstance()->setScore(m_playerNo, 0);
    m_buttonObj = new CButton(no, m_comDif);
    Vec pos;
    pos.x = m_pos.x - 84.0f;
    pos.y = 0.0f;
    pos.z = 10.0f + m_pos.z;
    m_target = new CTarget(&pos);
    setMotion(1, false);
    setProc(&CPlayer::procIntro);
}

CPlayer::~CPlayer() {}

/* the shortest time of the winners who are not computer players */
int CPlayer::GetBestTime()
{
    int best = MAX_TIME;
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->m_winF && player->m_padNo >= 0 && player->m_clearTime < best) {
            best = player->m_clearTime;
        }
        player = player->next();
    }
    return best;
}

void CPlayer::GetAllPos(Vec *pos)
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int i = 0;
    while (player != end) {
        pos[i].x = player->m_pos.x;
        pos[i].y = player->m_pos.y;
        pos[i].z = player->m_pos.z;
        player = player->next();
        i++;
    }
}

s16 CPlayer::addMotion(unsigned int dataNum)
{
    s16 id = CharMotionCreate(m_charNo, dataNum);
    m_mot_id.push_back(id);
    return id;
}

void CPlayer::UpdateAll()
{
    TLinkList<CPlayer>::exec(&list, Update);
    CPlayer *player = list.begin();
    if (player != list.end()) {
        player->unlink();
        player->insertBack(&list);
    }
}

bool CPlayer::IsClear()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->m_clearF) {
            return true;
        }
        player = player->next();
    }
    return false;
}

void CPlayer::SetAllScore()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        GWMgScoreSet(player->m_playerNo, player->m_score);
        player = player->next();
    }
}

/* the most hits, then the shortest time; a tie is drawn by lot. Nobody wins when nobody has finished. */
void CPlayer::SetWinner()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    CPlayer *players[4];
    int value[4];
    int order[4] = { 0, 1, 2, 3 };
    int winNum = 0; /* not used */
    int num = 0;
    int loseNum = 0;
    while (player != end) {
        players[num] = player;
        int time = player->m_clearF ? player->m_clearTime : MAX_TIME * 2;
        value[num] = time + (MAX_SCORE - player->m_score) * (MAX_TIME * 2);
        if (!player->m_clearF) {
            loseNum++;
        }
        num++;
        player = player->next();
    }
    if (loseNum != 4) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (value[j] > value[j + 1]) {
                    int a, b;
                    a = value[j];
                    b = value[j + 1];
                    value[j] = b;
                    value[j + 1] = a;
                    a = order[j];
                    b = order[j + 1];
                    order[j] = b;
                    order[j + 1] = a;
                }
            }
        }
        int rank = 0;
        int tieNum = 0;
        for (num = 0; num < 4; num++) {
            if (rank == 0) {
                tieNum++;
            }
            if (num < 3 && value[num] != value[num + 1]) {
                rank++;
            }
        }
        int no = (tieNum * (CRandom::irandom() & 0xFFFF)) >> 16;
        players[order[no]]->m_winF = true;
        CMinigameCore::AddWinner(players[order[no]]->m_playerNo);
        s_winner = players[order[no]];
        CCameraObj::getInstance()->startWinnerZoom(s_winner);
    }
}

void CPlayer::FinishAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->m_finishF = true;
        player = player->next();
    }
}

void CPlayer::startIdle() {}

/* the frames between the players' first hits */
static inline float StartStep() { return 12.0f; }

/* the players hit once, one after the other */
void CPlayer::StartAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->m_startF = true;
        player->m_startWait = player->m_playerNo * StartStep();
        player = player->next();
    }
}

void CPlayer::procIntro()
{
    if (m_startF && --m_startWait < 0) {
        setMotion(2, true);
        setProc(&CPlayer::procIntroHit);
        m_timer = 0;
    } else {
        setMotion(1, false);
    }
}

void CPlayer::procIntroHit()
{
    if (CharMotionShiftIDGet(m_charNo) < 0 && CharMotionEndCheck(m_charNo)) {
        setProc(&CPlayer::procReady);
    }
    if (m_timer == 38) {
        PlaySound3D(1, 0x7DC, &m_pos);
    }
    if (m_timer == 44) {
        m_target->hit(false);
    }
    m_timer++;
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
        if (player->m_winF) {
            player->startWin();
            draw = false;
        } else {
            player->startLose();
        }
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
    setMotion(3, true);
}

void CPlayer::startLose()
{
    setProc(&CPlayer::procLose);
}

void CPlayer::procLose()
{
    setMotion(4, true);
}

/* puts the hammer away and turns to the camera */
void CPlayer::procFinish()
{
    m_itemScale -= 0.1;
    if (m_itemScale > 0.0f) {
        Hu3DModelScaleSet(m_itemModel.id(), m_itemScale, m_itemScale, m_itemScale);
    } else {
        m_itemScale = 0.0f;
        Hu3DModelAttrSet(m_itemModel.id(), HU3D_ATTR_DISPOFF);
    }
    if ((m_rotY += 3.0f) > 0.0f) {
        m_rotY = 0.0f;
        setMotion(0, false);
    } else {
        setMotion(5, false);
    }
}

void CPlayer::Update(CPlayer *player)
{
    (player->*player->m_proc)();
    if (CGameObject::GetUpdateMode() == 2) {
        player->updateVibrate();
    }
    player->updateModel();
    if (CGameObject::GetUpdateMode() != 2 || player->m_clearF == true) {
        return;
    }
    player->m_time++;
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
    if (m_vibrateMiss > 0) {
        type = 2;
        m_vibrateMiss--;
    }
    if (m_vibrate > 0) {
        type = 1;
        m_vibrate--;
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

void CPlayer::procReady()
{
    setMotion(1, false);
    if (CGameObject::GetUpdateMode() == 2) {
        initCom();
        setProc(&CPlayer::procPlay);
    }
}

void CPlayer::procHit()
{
    if (CharMotionShiftIDGet(m_charNo) < 0 && CharMotionEndCheck(m_charNo)) {
        if (m_clearF || m_finishF) {
            setProc(&CPlayer::procFinish);
        } else {
            initCom();
            m_buttonObj->setNext();
            setProc(&CPlayer::procPlay);
        }
    }
    if (m_timer == 38) {
        PlaySound3D(1, 0x7DC, &m_pos);
    }
    if (m_timer == 44) {
        if (m_buttonObj->isRight(m_button) && !m_finishF) {
            m_score++;
            CScore::getInstance()->setScore(m_playerNo, m_score);
            if (m_score >= MAX_SCORE && !_CheckFlag(FLAG_INST_DECA)) {
                CGameTimer::getInstance()->stop();
                m_clearTime = m_time;
                m_clearF = true;
                m_buttonObj->finish();
                m_target->hit(true);
            } else {
                m_buttonObj->hit();
                m_target->hit(false);
            }
        } else {
            m_vibrateMiss = 12;
            m_target->miss();
        }
    }
    m_timer++;
}

/* A, B, X, Y, L or R */
int CPlayer::getButton()
{
    int no = -1;
    u32 button = HuPadBtnDown[m_padNo];
    if (button & PAD_BUTTON_A) {
        no = 0;
    }
    if (button & PAD_BUTTON_B) {
        no = 1;
    }
    if (button & PAD_BUTTON_X) {
        no = 2;
    }
    if (button & PAD_BUTTON_Y) {
        no = 3;
    }
    if (button & PAD_TRIGGER_L) {
        no = 4;
    }
    if (button & PAD_TRIGGER_R) {
        no = 5;
    }
    if (button & PAD_BUTTON_TRIGGER_L) {
        no = 4;
    }
    if (button & PAD_BUTTON_TRIGGER_R) {
        no = 5;
    }
    return no;
}

void CPlayer::procPlay()
{
    if (m_finishF) {
        setProc(&CPlayer::procFinish);
        return;
    }
    if (m_buttonObj->isReady() && m_target->isReady()) {
        int button = (m_padNo < 0) ? getButtonCom() : getButton();
        m_button = button;
        if (button >= 0) {
            setMotion(2, true);
            setProc(&CPlayer::procHit);
            m_timer = 0;
        } else {
            setMotion(1, false);
        }
    }
}

/* meant to be true when every human player has finished, but the loop tests this player each time */
bool CPlayer::isComOnly()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int playNum = 0;
    int comNum = 0;
    while (player != end) {
        if (m_padNo >= 0) {
            if (!m_clearF) {
                playNum++;
            }
        } else {
            comNum++;
        }
        player = player->next();
    }
    return comNum < 4 ? playNum == 0 : false;
}

static inline float Sec(float sec)
{
    return 60.0f * sec;
}

/* draws the frames until the computer player's next hit */
void CPlayer::initCom()
{
    int dif = m_comDif;
    if (isComOnly()) {
        dif = 4;
    }
    float r = CRandom::randomMantissa();
    float range[5] = { 2.5f, 1.5f, 1.0f, 0.5f, 0.1f };
    float base[5] = { 1.0f, 0.5f, 0.25f, 0.1f, 0.0f };
    m_comWait = Sec(r * range[dif]) + Sec(base[dif]);
}

int CPlayer::getButtonCom()
{
    int dif = m_comDif;
    if (isComOnly()) {
        dif = 3;
        if (m_comWait > 6.0f) {
            m_comWait = 6;
        }
    }
    if (--m_comWait > 0) {
        return -1;
    }
    m_comWait = 0;
    int button = ((CRandom::irandom() & 0xFFFF) * 6) >> 16;
    int mask[4] = { 1, 3, 7, 15 };
    return (mask[dif] & CRandom::irandom()) == 0 ? button : m_buttonObj->getButton();
}

} // namespace m648
