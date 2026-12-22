#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/player.h"
#include "REL/m603DLL/random.h"
#include "REL/m603DLL/score.h"
#include "REL/m603DLL/shutter.h"
#include "REL/m603DLL/ufo.h"
#include "REL/m603DLL/zako.h"

namespace m603 {

static CPlayer *s_winner;
TLinkList<CPlayer> CPlayer::list;

void CPlayer::GetStartPos(Vec *pos)
{
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = -250.0f;
}

void CPlayer::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

CPlayer::CPlayer(int no, bool day)
    : m_stopF(true),
      m_playerNo(no),
      m_charNo(GwPlayerConf[no].charNo),
      m_padNo((GwPlayerConf[no].type != 0) ? -1 : GwPlayerConf[no].padNo),
      m_comDif(GwPlayerConf[no].comDif),
      m_frame(1),
      m_model(GwPlayerConf[no].charNo, 0),
      m_itemModel(day ? 0x3E0008U : 0x3E0009U),
      m_unk4C(false),
      m_winF(false),
      m_shotF(false),
      m_score(0),
      m_unk54(60),
      m_comWait(0),
      m_comStick(0.0f),
      m_day(day)
{
    insertBack(&list);
    m_motion = -1;
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x930000);
    addMotion(0x930017);
    addMotion(0x930006);
    addMotion(0x930028);
#line 96
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
    Hu3DMotionAttrSet(getMotionID(0), 1);
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 4);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_SHAPE_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_SHIFT_PAUSE);
    Hu3DModelAttrSet(id, HU3D_ATTR_NOCULL);
    GetStartPos(&m_pos);
    m_rotY = 0.0f;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = -300.0f;
    Vec rot;
    rot.x = 0.0f;
    rot.y = 180.0f;
    rot.z = 0.0f;
    m_model.setPos(&m_pos);
    m_model.setRot(&rot);
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    pos.x -= 50.0f;
    pos.z -= 100.0f;
    m_itemModel.setPos(&pos);
    m_itemModel.setRot(&rot);
    if (no == 0) {
        id = m_model.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
        id = m_itemModel.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
    } else {
        id = m_model.id();
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
        id = m_itemModel.id();
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    }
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
    TLinkList<CPlayer>::exec(&list, Update);
    CPlayer *player = list.begin();
    if (player != list.end()) {
        player->unlink();
        player->insertBack(&list);
    }
}

/* the highest score wins, and every player who has it; true (a draw) when nobody has scored */
bool CPlayer::SetWinner()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    s_winner = NULL;
    CPlayer *players[4];
    int value[4];
    int order[4] = { 0, 1, 2, 3 };
    int winNum = 0; /* not used */
    int num = 0;
    while (player != end) {
        players[num] = player;
        value[num] = CScore::getInstance()->getScore(player->m_playerNo);
        printf("chk %d %d\n", num, value[num]);
        num++;
        player = player->next();
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (value[j] < value[j + 1]) {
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
    int tieNum = 1;
    for (int i = 1; i < 4; i++) {
        if (value[0] == value[i]) {
            tieNum++;
        }
    }
    if (tieNum == 4 && value[0] == 0) {
        return true;
    }
    if (tieNum == 1) {
        s_winner = players[order[0]];
    }
    for (int i = 0; i < tieNum; i++) {
        players[order[i]]->m_winF = true;
        CMinigameCore::AddWinner(players[order[i]]->m_playerNo);
    }
    return false;
}

bool CPlayer::IsLoaded()
{
    return true;
}

bool CPlayer::IsAllShot()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int num = 0;
    while (player != end) {
        if (player->m_shotF) {
            num++;
        }
        player = player->next();
    }
    return num == 4;
}

/* does nothing: the characters it collects are not used */
void CPlayer::ResultDraw()
{
    s16 charNo[4];
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int num = 0;
    while (player != end) {
        charNo[num++] = player->m_charNo;
        player = player->next();
    }
}

void CPlayer::StartAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->m_stopF = false;
        player = player->next();
    }
}

void CPlayer::CreateScore()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        CScore::getInstance()->create(player->m_playerNo, player->m_charNo);
        player = player->next();
    }
}

void CPlayer::ShowAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        HU3D_MODELID id = player->m_model.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
        id = player->m_itemModel.id();
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(id);
        Hu3DModelShadowDispOn(id);
        player->setProc(&CPlayer::procShow);
        player = player->next();
    }
}

void CPlayer::ResultAll()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        player->setProc(&CPlayer::procResult);
        player = player->next();
    }
}

void CPlayer::GetCameraPos(int no, Vec *target, Vec *pos)
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->m_playerNo == no) {
            pos->x = 0.0f;
            pos->y = 120.0f;
            pos->z = 0.0f;
            Vec dir = { 0.0f, 120.0f, -100.0f };
            Mtx m;
            MTXRotRad(m, 'y', 0.017453292f * -player->m_rotY);
            MTXMultVecSR(m, &dir, target);
        }
        player = player->next();
    }
}

void CPlayer::GetFrontCameraPos(int no, Vec *target, Vec *pos)
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    while (player != end) {
        if (player->m_playerNo == no) {
            pos->x = 0.0f;
            pos->y = 120.0f;
            pos->z = 0.0f;
            target->x = 0.0f;
            target->y = 120.0f;
            target->z = -1000.0f;
        }
        player = player->next();
    }
}

void CPlayer::Update(CPlayer *player)
{
    (player->*player->m_proc)();
    player->m_frame++;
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

void CPlayer::procIntro()
{
    HU3D_MODELID id = m_model.id(); /* not used */
    if (!m_stopF) {
        m_model.setAttr(HU3D_ATTR_DISPOFF);
        m_itemModel.setAttr(HU3D_ATTR_DISPOFF);
        setProc(&CPlayer::procPlay);
        setMotion(0, false);
        return;
    }
    setMotion(1, false);
}

void CPlayer::procReady()
{
    if (!m_stopF) {
        m_model.setAttr(HU3D_ATTR_DISPOFF);
        m_itemModel.setAttr(HU3D_ATTR_DISPOFF);
        setProc(&CPlayer::procPlay);
    }
    setMotion(0, false);
}

void CPlayer::setResultPos()
{
    m_pos.x = m_playerNo * 180 - 270;
    m_pos.y = 0.0f;
    m_pos.z = -400.0f;
    m_model.setPos(&m_pos);
    Vec rot = { 0.0f, 0.0f, 0.0f };
    m_model.setRot(&rot);
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    pos.z += 150.0f;
    m_itemModel.setPos(&pos);
    m_itemModel.setRot(&rot);
}

void CPlayer::procShow()
{
    setResultPos();
    setMotion(0, false);
}

void CPlayer::procResult()
{
    setResultPos();
    if (m_winF) {
        setMotion(2, true);
    } else {
        setMotion(3, true);
    }
}

void CPlayer::procPlay()
{
    play();
    if (m_rotY > 23.0f) {
        m_rotY = 23.0f;
    }
    if (m_rotY < -23.0f) {
        m_rotY = -23.0f;
    }
}

float CPlayer::getStickCom(bool *shot)
{
    float ret = 0.0f;
    if (--m_comWait < 0) {
        m_comWait = (CRandom::irandom() & 63) + 8;
        m_comStick = 2.0 * (CRandom::randomMantissa() - 0.5);
    }
    if (fabs(m_comStick) < 0.3) {
        ret = 0.0f;
    } else {
        ret = m_comStick;
    }
    int num = CZako::GetHitNum(m_playerNo, false);
    if (GWMgTimeGet() != 0) {
        num += CUfo::GetHitNum(m_playerNo, false, num);
    }
    switch (m_comDif) {
        case 0:
            *shot = (CRandom::irandom() & 0xFF) == 0;
            break;
        case 1:
        case 2:
        case 3:
            if (num >= m_comDif) {
                int mask[4] = { 0, 63, 31, 7 };
                *shot = (CRandom::irandom() & mask[m_comDif]) == 0;
            }
            if ((CRandom::irandom() & 0x3FF) == 0) {
                *shot = true;
            }
            break;
    }
    return ret;
}

float CPlayer::getStick(bool *shot)
{
    unsigned int btn = HuPadBtn[m_padNo];
    if (btn & PAD_BUTTON_A) {
        *shot = true;
    }
    return HuPadStkXf[m_padNo];
}

void CPlayer::setShot()
{
    m_shotF = true;
}

void CPlayer::play()
{
    int mode = CGameObject::GetUpdateMode();
    if (mode == 0 || mode != 2 || m_shotF == true) {
        return;
    }
    float stick = 0.0f;
    bool shot = false;
    if (m_padNo < 0) {
        stick = getStickCom(&shot);
    } else {
        stick = getStick(&shot);
        if (shot) {
            omVibrate(m_playerNo, 20, 7, 3);
        }
    }
    if (shot) {
        static const int shutterSe[4] = { 0x62C, 0x62D, 0x62E, 0x62F };
        HuAudFXPlay(shutterSe[m_playerNo]);
        if (!m_day) {
            static const int flashSe[4] = { 0x630, 0x631, 0x632, 0x633 };
            HuAudFXPlay(flashSe[m_playerNo]);
        }
        setShot();
        CZako::StopAll(m_playerNo);
        int score = CZako::GetHitNum(m_playerNo, true);
        if (GWMgTimeGet() != 0) {
            CUfo::StopAll(m_playerNo);
            score += CUfo::GetHitNum(m_playerNo, true, score);
        }
        m_score = score;
        new CShutter(m_playerNo);
    }
    m_rotY += 2.0f * stick;
}

void CPlayer::CreateNamePlate()
{
    CPlayer *player = list.begin();
    CLinkNode *end = list.end();
    int charNo[4];
    int num = 0;
    while (player != end) {
        charNo[num++] = player->m_charNo;
        player = player->next();
    }
    new CNamePlate(charNo);
}

} // namespace m603
