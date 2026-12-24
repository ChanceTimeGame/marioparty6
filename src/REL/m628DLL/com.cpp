/* com.cpp -- who moves the players. */
#include "REL/m628DLL/com.h"
#include "REL/m628DLL/com_info.h"
#include "REL/m628DLL/light_com.h"
#include "REL/m628DLL/light_player.h"
#include "REL/m628DLL/player.h"
#include "REL/m628DLL/random.h"
#include "REL/m628DLL/util.h"

namespace m628 {

/* where two segments cross on the floor: 1 and the point; else 0 (parallel), -1 or -2 */
int CrossSegment(const Vec *a, const Vec *b, const Vec *c, const Vec *d, Vec *out)
{
    Vec ab, cd, ca, ac;

    if (a->x >= b->x) {
        if ((a->x < c->x && a->x < d->x) || (b->x > c->x && b->x > d->x)) {
            return -1;
        }
    } else {
        if ((b->x < c->x && b->x < d->x) || (a->x > c->x && a->x > d->x)) {
            return -1;
        }
    }
    if (a->z >= b->z) {
        if ((a->z < c->z && a->z < d->z) || (b->z > c->z && b->z > d->z)) {
            return -1;
        }
    } else {
        if ((b->z < c->z && b->z < d->z) || (a->z > c->z && a->z > d->z)) {
            return -1;
        }
    }
    PSVECSubtract(b, a, &ab);
    PSVECSubtract(d, c, &cd);
    PSVECSubtract(a, c, &ca);
    PSVECSubtract(c, a, &ac);
    double den1 = cd.x * ab.z - cd.z * ab.x;
    double den2 = ab.x * cd.z - ab.z * cd.x;
    if (fabs(den1) < 1e-7) {
        return 0;
    }
    if (fabs(den2) < 1e-7) {
        return 0;
    }
    double t1 = (cd.x * ac.z - cd.z * ac.x) / den1;
    double t2 = (ab.x * ca.z - ab.z * ca.x) / den2;
    if (t1 < 0.0 || t1 > 1.0 || t2 < 0.0 || t2 > 1.0) {
        return -2;
    }
    out->x = c->x + cd.x * t2;
    out->z = c->z + cd.z * t2;
    return 1;
}

void CCom::update()
{
    m_pad.x = 0.0f;
    m_pad.y = 0.0f;
    m_pad.btnDown = 0;
    m_pad.len = 0.0f;
    on_update(&m_pad);
}

void CLightCom::update()
{
    m_pad.x = 0.0f;
    m_pad.y = 0.0f;
    m_pad.btnDown = 0;
    m_pad.len = 0.0f;
    on_update(&m_pad);
}

CLightHuman::CLightHuman(CLightPlayer *player) : CLightCom(player) {}

CLightCom::~CLightCom() {}

void CLightHuman::on_update(CPadInput *pad)
{
    int padNo = m_player->getPadNo();
    float x = HuPadStkXf[padNo];
    float y = HuPadSubStkYf[padNo];
    double len = sqrt(x * x + y * y);

    pad->x = x;
    pad->y = y;
    pad->len = len;
    pad->btnDown = HuPadBtnDown[padNo];
    pad->btn = HuPadBtn[padNo];
}

CComHuman::CComHuman(CPlayer *player) : CCom(player)
{
    m_padNo = GwPlayerConf[player->getNo()].padNo;
}

void CComHuman::on_update(CPadInput *pad)
{
    int padNo = m_padNo;
    float x = HuPadStkXf[padNo];
    float y = HuPadStkYf[padNo];
    double len = sqrt(x * x + y * y);

    pad->x = x;
    pad->y = y;
    pad->len = len;
    pad->btnDown = HuPadBtnDown[padNo];
    pad->btn = HuPadBtn[padNo];
}

CComPlayer::CComPlayer(CPlayer *player, int level) : CCom(player), m_level(level)
{
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = 0.0f;
    setProc(&CComPlayer::procMove);
    CComInfo *info = CComInfo::getInstance();
    m_area = info->calcArea(m_player->getPos());
    m_goalArea = m_area;
    m_frame = 0;
    m_time = 0.0f;
}

CComPlayer::~CComPlayer() {}

void CComPlayer::on_start()
{
    static const int s_area[] = { 3, 3, 2, 1 };
    CComInfo *info = CComInfo::getInstance();
    int order = m_player->getOrder();
    int area = 0;

    for (int i = 0; i < 10; i++) {
        area = CRandom::irandom() & 3;
        if (area != s_area[order]) {
            break;
        }
    }
    CopyVec(m_goal, info->getCorner(area));
}

void CComPlayer::on_update(CPadInput *pad)
{
    CComInfo *info = CComInfo::getInstance();
    Vec pos = m_player->getPos();

    m_area = info->calcArea(pos);
    if (m_player->isMove()) {
        m_comPad.apply(m_player->getPlayer());
        if (m_proc) {
            (this->*m_proc)(pad);
        }
        m_frame++;
        m_time += 1.0 / 60.0;
    }
}

void CComPlayer::procMove(CPadInput *pad)
{
    Vec dir;
    Vec pos = m_player->getPos();

    PSVECSubtract(&m_goal, &pos, &dir);
    float dist = Length(dir);
    CComInfo *info = CComInfo::getInstance();
    int num = info->getNum(m_area);
    Vec center = info->getPos(0);
    Vec d;
    PSVECSubtract(&center, &pos, &d);
    d.y = 0.0f;
    float centerDist = Length(d);
    if (num >= 2 && dist < 200.0f) {
        CopyVec(m_goal, findGoal());
    }
    if (dist < 100.0f) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    } else {
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, SpeedToFrame(560.0f));
    }
    m_comPad.steer(&dir, 0.4f);
    if (isJump()) {
        m_comPad.pressDownA();
    }
}

bool CComPlayer::isJump()
{
    static int s_interval[] = { 5, 10, 40, 80 };
    int order = m_player->getOrder();

    if (m_frame % s_interval[m_level] == 0) {
        return false;
    }
    if (!m_frame % (order * 5)) {
        return false;
    }
    CComInfo *info = CComInfo::getInstance();
    float len = SpeedToFrame(20.0f * 560.0f);
    float unused = m_player->get98(); /* never used */
    Vec pos = m_player->getPos();
    Vec next, dir, cross, a, b;
    pos.y = 0.0f;
    Vec center = info->getPos(0);
    PSVECSubtract(&m_goal, &pos, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    PSVECScale(&dir, &dir, len);
    PSVECAdd(&dir, &pos, &next);
    SetVec(&a, center.x, 0.0, -600.0);
    SetVec(&b, center.x, 0.0, 600.0);
    if (CrossSegment(&pos, &next, &a, &b, &cross) == 1) {
        return true;
    }
    SetVec(&a, -600.0, 0.0, center.z);
    SetVec(&b, 600.0, 0.0, center.z);
    if (CrossSegment(&pos, &next, &a, &b, &cross) == 1) {
        return true;
    }
    if (m_player->isAC() == true) {
        return true;
    }
    return false;
}

Vec CComPlayer::findGoal()
{
    static const int s_opposite[] = { 3, 2, 1, 0 };
    CComInfo *info = CComInfo::getInstance();
    int min = 99;
    int area = 0;

    for (int i = 0; i < 4; i++) {
        int num = info->getNum(i);
        if (i != s_opposite[m_area] && min > num) {
            min = num;
            area = i;
        }
    }
    m_goalArea = area;
    return info->getCorner(area);
}

CLightComPlayer::CLightComPlayer(CLightPlayer *player, int level) : CLightCom(player)
{
    m_time = 0.0f;
    m_level = level;
    m_speed = 1.0f;
    m_target = 0;
    m_count = 0;
    m_wait = 0.0f;
    m_stick.x = 0.0f;
    m_stick.y = 0.0f;
    m_stick.z = 0.0f;
    setProc(&CLightComPlayer::procSelect);
}

CLightComPlayer::~CLightComPlayer() {}

void CLightComPlayer::on_update(CPadInput *pad)
{
    if (m_proc) {
        (this->*m_proc)(pad);
    }
}

void CLightComPlayer::procSelect(CPadInput *pad)
{
    pad->x = m_stick.x;
    pad->y = m_stick.y;
    pad->len = m_stick.z;
    selectTarget();
    setProc(&CLightComPlayer::procFollow);
}

void CLightComPlayer::procFollow(CPadInput *pad)
{
    const Vec &pos = m_player->getLightPos();
    Vec target = getTargetPos();
    Vec dir;
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    pad->len = m_speed;
    pad->x = dir.x * m_speed;
    pad->y = -dir.z * m_speed;
    SetVec(&m_stick, pad->x, pad->y, pad->len);
    m_time += 1.0 / 60.0;
    if (m_time < m_wait) {
        return;
    }
    setProc(&CLightComPlayer::procSelect);
}

void CLightComPlayer::selectTarget()
{
    static int s_reverse[] = { 2, 3, 4, 5 };
    static const float s_wait[] = { 1.0f, 3.0f, 4.0f, 5.0f };
    CComInfo *info = CComInfo::getInstance();

    if (m_count % s_reverse[m_level] == 0 && m_level != 3) {
        for (int i = 2; i >= 0; i--) {
            if (info->isOut(i + 1) != true) {
                m_target = i + 1;
                break;
            }
        }
    } else {
        for (int i = 0; i < 3; i++) {
            if (info->isOut(i + 1) != true) {
                m_target = i + 1;
                break;
            }
        }
    }
    m_time = 0.0f;
    m_wait = CRandom::frandom(1.0f, s_wait[m_level]);
    if (m_level < 2) {
        m_speed = CRandom::frandom(0.5f, 1.0f);
    } else {
        m_speed = 1.0f;
    }
    m_count++;
}

Vec CLightComPlayer::getTargetPos()
{
    Vec pos;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    CComInfo *info = CComInfo::getInstance();
    if (info->isOut(m_target)) {
        setProc(&CLightComPlayer::procSelect);
    } else {
        CopyVec(pos, info->getPos(m_target));
    }
    return pos;
}

} // namespace m628
