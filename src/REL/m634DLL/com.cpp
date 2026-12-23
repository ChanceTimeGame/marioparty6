/* com.cpp -- what steers a player: a pad or the computer. The names are guesses. */
#include "REL/m634DLL/com.h"
#include "REL/m634DLL/act_player.h"
#include "REL/m634DLL/com_info.h"
#include "REL/m634DLL/random.h"
#include "REL/m634DLL/util.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

namespace m634 {

static inline void Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
}

/* cm per frame */
#define SPEED_MAX (560.0f / 60.0f)

/* from a toward b, the short way around */
static float LerpAngle(float a, float b, float t)
{
    float diff = fmod(b - a, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    float angle = fmod(a + t * diff, 360.0);
    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

/* the angle around y, in degrees */
static float VecToAngle(const Vec &v)
{
    return 180.0 * atan2(v.x, v.z) / M_PI;
}

void CInput::update()
{
    m_data.x = 0.0f;
    m_data.y = 0.0f;
    m_data.btnDown = 0;
    m_data.mag = 0.0f;
    on_update(&m_data);
}

CPadInput::CPadInput(CActPlayer *player) : CInput(player)
{
    m_padNo = GwPlayerConf[player->getPlayerNo()].padNo;
}

void CPadInput::on_update(CInputData *data)
{
    int padNo = m_padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    double mag = sqrt(x * x + y * y);

    data->x = x;
    data->y = y;
    data->mag = mag;
    data->btnDown = HuPadBtnDown[padNo];
    data->btn = HuPadBtn[padNo];
}

CComInput1::CComInput1(CActPlayer *player, int level) : CInput(player), m_pad(HU3D_CAM1, 0.0f), m_level(level)
{
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = 0.0f;
    m_target = 0;
    m_unk54 = 0;
    m_frame = 0;
    m_wait = 0;
    setProc(&CComInput1::procIdle);
}

CComInput1::~CComInput1() {}

void CComInput1::on_start()
{
    setProc(&CComInput1::procSelect);
}

void CComInput1::unused() {}

void CComInput1::on_update(CInputData *data)
{
    if (m_proc) {
        (this->*m_proc)(data);
    }
    m_pad.apply(m_player->getPlayer());
    m_frame++;
}

void CComInput1::procIdle(CInputData *data) {}

/* walks to the furniture that it goes for */
void CComInput1::procMove(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    Vec dir;
    Subtract(m_goal, m_player->getPos(), dir);
    dir.y = 0.0f;
    float dist = Length(dir);
    float speed = SPEED_MAX;
    speed *= 100.0f * (dist / 2);
    if (speed > 560.0 / 60.0) {
        speed = SPEED_MAX;
    }
    if (speed < 10.0 / 60.0) {
        speed = 10.0f / 60.0f;
    }
    data->mag = speed / (560.0 / 60.0);
    Normalize(dir);
    Scale(dir, speed);
    m_pad.steer(&dir, 0.2f);
    bool brokenF = info->isBroken1(m_target);
    if (brokenF == true) {
        setProc(&CComInput1::procSelect);
    } else if (!(dist > 40.0f)) {
        setProc(&CComInput1::procAttack);
    }
}

/* takes any furniture that is not broken */
void CComInput1::procSelect(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    int num = info->getFurnitureNum1();
    int no = m_player->getNo();
    m_unk54 = 0;
    int list[4];
    int listNum = 0;
    for (int i = 0; i < num; i++) {
        if (info->isBroken1(i) != true) {
            list[listNum] = i;
            listNum++;
        }
    }
    m_target = list[ABS(CRandom::irandom() % listNum)];
    info->setTarget(no, m_target);
    CopyVec(m_goal, info->getGoal1(m_target));
    Vec pos = m_player->getPos();
    setProc(&CComInput1::procMove);
}

void CComInput1::procAttack(CInputData *data)
{
    /* the frames between two hits */
    static const int s_wait[4] = { 40, 25, 20, 18 };

    CComInfo *info = CComInfo::getInstance();
    Vec pos = m_player->getPos();
    Vec goal = info->getGoal1(m_target);
    Vec dir;
    PSVECSubtract(&goal, &pos, &dir);
    dir.y = 0.0f;
    if (Length(dir) > 80.0f) {
        setProc(&CComInput1::procMove);
    }
    turn();
    int wait = m_wait + s_wait[m_level];
    if (m_frame % wait == 0) {
        m_pad.pressDown(PAD_BUTTON_A);
        data->btnDown |= PAD_BUTTON_A;
        m_wait = CRandom::irandom() & 3;
    }
    bool brokenF = info->isBroken1(m_target);
    if (brokenF) {
        setProc(&CComInput1::procSelect);
    }
}

/* toward the furniture */
void CComInput1::turn()
{
    CComInfo *info = CComInfo::getInstance();
    Vec pos = m_player->getPos();
    Vec target = info->getFurniturePos1(m_target);
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    dir.y = 0.0f;
    float rotY = m_player->getRotY();
    float angle = VecToAngle(dir);
    rotY = LerpAngle(rotY, angle, 0.4f);
    m_player->setRotY(rotY);
}

CComInput3::CComInput3(CActPlayer *player, int level) : CInput(player), m_pad(HU3D_CAM1, 0.0f), m_level(level)
{
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = 0.0f;
    m_target = 0;
    m_unk5C = 0;
    m_turnNum = 0;
    setProc(&CComInput3::procIdle);
}

CComInput3::~CComInput3() {}

void CComInput3::on_start()
{
    setProc(&CComInput3::procSelect);
}

void CComInput3::unused() {}

void CComInput3::on_update(CInputData *data)
{
    if (m_proc) {
        (this->*m_proc)(data);
    }
    m_pad.apply(m_player->getPlayer());
}

void CComInput3::procIdle(CInputData *data) {}

/* the last part of the way to the furniture that it goes for */
void CComInput3::procMove(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    Vec dir;
    Subtract(m_goal, m_player->getPos(), dir);
    dir.y = 0.0f;
    float dist = Length(dir);
    float speed = SPEED_MAX;
    speed *= 100.0f * (dist / 2);
    if (speed > 560.0 / 60.0) {
        speed = SPEED_MAX;
    }
    if (speed < 10.0 / 60.0) {
        speed = 10.0f / 60.0f;
    }
    data->mag = speed / (560.0 / 60.0);
    Normalize(dir);
    Scale(dir, speed);
    m_pad.steer(&dir, 0.2f);
    int no = m_player->getNo();
    if (m_player->getTouchNum() >= no * 10) {
        m_player->resetTouch();
        setProc(&CComInput3::procRoute);
    }
    bool brokenF = info->isBroken3(m_target);
    if (brokenF == true) {
        setProc(&CComInput3::procSelect);
    } else if (!(dist > 40.0f)) {
        setProc(&CComInput3::procAttack);
    }
}

/* walks from node to node; one that is stuck at another player turns back */
void CComInput3::procRoute(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    float dist = 0.0f;
    int no = m_player->getNo();
    Vec pos = m_player->getPos();
    int node = info->getNode(m_route, &m_index);
    Vec dir;
    Vec nodePos = info->getNodePos(node);
    PSVECSubtract(&nodePos, &pos, &dir);
    dir.y = 0.0f;
    dist = Length(dir);
    if (dist < 50.0f) {
        m_index++;
    }
    if (m_player->getTouchNum() >= no * 10) {
        info->nextRoute(&m_route, &m_index, node);
        m_player->resetTouch();
        m_turnNum++;
    }
    if (m_turnNum > 3) {
        setProc(&CComInput3::procSelect);
        return;
    }
    float speed = SPEED_MAX;
    speed *= 100.0f * dist;
    if (speed > 560.0 / 60.0) {
        speed = SPEED_MAX;
    }
    if (speed < 1.0 / 60.0) {
        speed = 1.0f / 60.0f;
    }
    data->mag = speed / (560.0 / 60.0);
    Normalize(dir);
    Scale(dir, speed);
    m_pad.steer(&dir, 0.2f);
    PSVECSubtract(&m_goal, &pos, &dir);
    dir.y = 0.0f;
    dist = Length(dir);
    if (dist > 140.0f) {
        return;
    }
    setProc(&CComInput3::procMove);
}

/* the better it is, the more it takes near furniture that the others do not go for */
void CComInput3::procSelect(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    int num = info->getFurnitureNum3();
    int no = m_player->getNo();
    m_unk5C = 0;
    int num2 = info->getFurnitureNum3();
    int others[2];
    int otherNum = 0;
    for (int i = 0; i < 4; i++) {
        if (no != i && i != 0) {
            int target = info->getTarget(i);
            others[otherNum] = target;
            otherNum++;
        }
    }
    Vec pos = m_player->getPos();
    int list[12];
    int listNum = 0;
    info->findFurniture(&pos, list, &listNum);
    if (listNum == 0) {
        return;
    }
    switch (m_level) {
        case 0:
            m_target = list[ABS(CRandom::irandom() % listNum)];
            break;
        case 1:
            if (listNum >= 3) {
                m_target = list[ABS(CRandom::irandom() % 3)];
            } else {
                m_target = list[0];
            }
            break;
        case 2: {
            int start = CRandom::irandom() & 1;
            for (int i = 0; i < listNum; i++) {
                int target = list[ABS((i + start) % listNum)];
                if (listNum < 3 || (others[0] != target && others[1] != target)) {
                    m_target = target;
                    break;
                }
            }
            break;
        }
        case 3: {
            int start = CRandom::irandom() & 1;
            for (int i = 0; i < listNum; i++) {
                int index = i;
                if (listNum >= 9) {
                    index = ABS((start + i) % listNum);
                }
                int target = list[index];
                if (listNum < 3 || (others[0] != target && others[1] != target)) {
                    m_target = target;
                    break;
                }
            }
            break;
        }
    }
    info->setTarget(no, m_target);
    CopyVec(m_goal, info->getGoal3(m_target));
    int node = info->findRoute(&pos, &m_route, &m_index, m_target);
    if (m_level == 3 && listNum >= 3) {
        int next = info->getNode(m_route, &m_index);
        if (!info->isRouteOk(m_route, m_index, node)) {
            info->nextRoute(&m_route, &m_index, next);
        }
    }
    m_turnNum = 0;
    setProc(&CComInput3::procRoute);
}

void CComInput3::procAttack(CInputData *data)
{
    CComInfo *info = CComInfo::getInstance();
    Vec pos = m_player->getPos();
    Vec goal = info->getGoal3(m_target);
    Vec dir;
    PSVECSubtract(&goal, &pos, &dir);
    dir.y = 0.0f;
    if (Length(dir) > 80.0f) {
        setProc(&CComInput3::procRoute);
    }
    turn();
    m_pad.pressDown(PAD_BUTTON_A);
    data->btnDown |= PAD_BUTTON_A;
    bool brokenF = info->isBroken3(m_target);
    if (brokenF) {
        setProc(&CComInput3::procSelect);
    }
}

/* toward the furniture */
void CComInput3::turn()
{
    CComInfo *info = CComInfo::getInstance();
    Vec pos = m_player->getPos();
    Vec target = info->getFurniturePos3(m_target);
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    dir.y = 0.0f;
    float rotY = m_player->getRotY();
    float angle = VecToAngle(dir);
    rotY = LerpAngle(rotY, angle, 0.4f);
    m_player->setRotY(rotY);
}

} // namespace m634
