#include "REL/m671DLL/boss.h"
#include "REL/m671DLL/event_func.h"
#include "REL/m671DLL/field.h"
#include "REL/m671DLL/random.h"
#include "REL/m671DLL/sound3d.h"
#include "REL/m671DLL/util.h"

namespace m671 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

static const int s_motion[] = { 0x82000C, 0x82000D, 0x82000E, 0x82000F, 0x820013, 0x820010, 0x820011, 0x820012 };

/* the speed of a throw from `from` to `to` that starts at velY */
Vec CalcThrowVel(const Vec &to, const Vec &from, float velY)
{
    float height = velY + (from.y - to.y);
    float time = 2.0f * height / s_gravity / FRAME_TIME;
    Vec vel = to;
    Subtract(vel, from);
    Scale(vel, 1.0f / time);
    vel.y = velY;
    return vel;
}

CBoss::CBoss(unsigned int dataNum, const Vec *pos, const Vec *rot)
    : CGameObj(4), CModelMotion(dataNum), m_pos(*pos), m_rot(*rot), m_base(new CModel(0x820008U)),
      m_shadow(new CModel(0x820008U)), m_endF(false), m_motionNo(-1), m_finishF(false), m_event(0), m_nextProc(NULL)
{
    setCamera(1);
    resetAttr(HU3D_MOTATTR_PAUSE);
    resetShadow();
    setMotTime(0.0f);
    setLayer(3);
    setPos(pos);
    setRot(rot);
    setScale(1.0f);
    m_ofs.x = 0.0f;
    m_ofs.y = 0.0f;
    m_ofs.z = 0.0f;
    Vec basePos = *pos;
    basePos.y -= 50.0f;
    m_base->setPos(&basePos);
    m_base->setLayer(3);
    m_shadow->setShadow();
    m_shadow->setAttr(8);
    Vec shadowPos = basePos;
    shadowPos.y = 50.0f;
    m_shadow->setPos(&shadowPos);
    addMotion(s_motion, 8);
    changeMotion(0x82000C, true);
    setAttr(HU3D_MOTATTR_LOOP);
    m_ballNo = 0;
    m_time = 0.0f;
    m_count = 0;
    createBall();
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onStart), this), 0);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onThrow), this), 2);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onResult), this), 7);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onFinish), this), 5);
    AddEventFunc(m_event, std::bind1st(std::mem_fun(&CBoss::onHit), this), 8);
    Vec lightPos = { 0.0f, 0.0f, 1000.0f };
    Vec lightDir = { 0.0f, 0.0f, -1.0f };
    GXColor color = { 200, 200, 200, 255 };
    HU3D_MODELID id = GetModelId(this);
    m_light = Hu3DLLightCreateV(id, &lightPos, &lightDir, &color);
    Hu3DLLightStaticSet(id, m_light, TRUE);
    Hu3DLLightInfinitytSet(id, m_light);
    setProc(&CBoss::procNone);
}

CBoss::~CBoss()
{
    Hu3DLLightKill(GetModelId(this), m_light);
}

void CBoss::createBall()
{
    for (int i = 0; i < NUMBEROF_BALL; i++) {
        CBall *ball = new CBall(0x820004, i);
        m_ball[i] = ball;
        m_ball[i]->hide();
        m_throwF[i] = false;
    }
}

void CBoss::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    if (m_motionNo != 0x82000D) {
        m_time += FRAME_TIME;
    }
}

void CBoss::changeMotion(unsigned int dataNum, bool loopF)
{
    if (m_motionNo != dataNum) {
        shiftMotion(dataNum, 8.0f, 0.0f, !loopF ? 0 : HU3D_MOTATTR_LOOP);
        m_motionNo = dataNum;
    }
}

void CBoss::procEnd()
{
    m_endF = true;
}

void CBoss::procNone() {}

void CBoss::swing(float rate)
{
    Vec pos = m_ball[m_ballNo]->getPos();
    m_ofs.y = 100.0 * (0.3f * -sin(M_PI * (180.0f * rate) / 180.0));
    m_pos.y = 400.0f + m_ofs.y;
    pos.x = m_pos.x;
    pos.z = m_pos.z;
    holdBall(&pos);
    setPos(&m_pos);
    Vec basePos = m_pos;
    basePos.y -= 50.0f;
    m_base->setPos(&basePos);
}

/* keeps the ball in front of the boss */
void CBoss::holdBall(const Vec *pos)
{
    Vec ofs = { 0.0f, 0.0f, 70.0f };
    Mtx m;
    PSMTXRotRad(m, 'y', MTXDegToRad(m_rot.y));
    PSMTXMultVec(m, &ofs, &ofs);
    PSVECAdd(&ofs, pos, &ofs);
    m_ball[m_ballNo]->setPos(&ofs);
}

/* the next ball comes up to the boss */
void CBoss::dropBall(const Vec *pos)
{
    Vec ofs = { 0.0f, 0.0f, 70.0f };
    Mtx m;
    PSMTXRotRad(m, 'y', MTXDegToRad(m_rot.y));
    PSMTXMultVec(m, &ofs, &ofs);
    PSVECAdd(&ofs, pos, &ofs);
    m_ball[m_ballNo]->drop(&ofs);
}

void CBoss::procHold()
{
    Vec pos = m_ball[m_ballNo]->getPos();
    pos.x = m_pos.x;
    pos.z = m_pos.z;
    holdBall(&pos);
    if (m_motionNo == 0x82000F && !Hu3DMotionEndCheck(GetModelId(this))) {
        changeMotion(0x820013, true);
    }
    if (m_time < 0.5f) {
        return;
    }
    if (m_time < 0.7f && m_ballNo != 0) {
        swing((m_time - 0.5f) / 0.2f);
    }
    float time = 0.8f;
    if (m_ballNo == 0) {
        time = 2.0f;
    }
    if (m_time < time) {
        return;
    }
    m_time = 0.0f;
    PlaySound3D(1, 0x89C, &pos);
    changeMotion(0x82000E, false);
    PlaySound3D(1, 0x3CE, &m_pos);
    setProc(&CBoss::procThrow);
}

/* not called */
Vec CBoss::getHandPos()
{
    Vec pos;
    Hu3DModelObjPosGet(GetModelId(this), "itemhook_R", &pos);
    return pos;
}

void CBoss::procThrow()
{
    if (m_time < 0.2) {
        float rate = m_time / 0.2;
        Vec pos = m_ball[m_ballNo]->getPos();
        m_ofs.y = 100.0 * (0.3f * -sin(M_PI * (180.0f * rate) / 180.0));
        m_pos.y = 400.0f + m_ofs.y;
        pos.x = m_pos.x;
        pos.z = m_pos.z;
        holdBall(&pos);
        return;
    }
    if (!m_throwF[m_ballNo]) {
        float range = 2.5f;
        if (m_ballNo == 0) {
            range = 1.5f;
        }
        Vec pos = m_ball[m_ballNo]->getPos();
        Vec target;
        SetVec(&target, 100.0f * CRandom::frandom(-range, range), 0.0f, 100.0f * CRandom::frandom(-range, range));
        Mtx m;
        PSMTXRotRad(m, 'Y', MTXDegToRad(45.0f));
        PSMTXMultVec(m, &target, &target);
        Vec vel = CalcThrowVel(target, pos, 33.333332f);
        float speed = Length(vel);
        m_ball[m_ballNo]->throwOut(&vel);
        m_ball[m_ballNo]->setSpeed(speed);
        m_throwF[m_ballNo] = true;
    }
    if (m_time < 1.5f) {
        return;
    }
    m_time = 0.0f;
    changeMotion(0x82000C, true);
    m_ballNo++;
    if (m_ballNo == NUMBEROF_BALL) {
        setProc(&CBoss::procEnd);
    } else if (m_finishF == true) {
        setProc(&CBoss::procEnd);
    } else {
        setProc(&CBoss::procWait);
    }
}

void CBoss::onStart(const CEvent *event)
{
    m_count = 0;
    m_time = 0.0f;
    setProc(&CBoss::procIntro);
}

void CBoss::onThrow(const CEvent *event)
{
    m_time = 0.0f;
    setProc(&CBoss::procHold);
}

void CBoss::onFinish(const CEvent *event)
{
    m_finishF = true;
    if (m_motionNo == 0x82000C) {
        changeMotion(0x82000C, true);
        setProc(&CBoss::procEnd);
    }
}

void CBoss::onResult(const CEvent *event)
{
    bool *clearF = (bool *)event->data;
    if (*clearF == true) {
        changeMotion(0x820012, false);
        PlaySound3D(1, 0x3CF, &m_pos);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 65);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 90);
        PlaySeDelayPan(1, 0x3CC, &m_pos, 120);
    } else {
        changeMotion(0x820011, false);
        PlaySeDelayPan(1, 0x3CB, &m_pos, 30);
        PlaySeDelayPan(1, 0x3CD, &m_pos, 110);
    }
    setProc(&CBoss::procEnd);
}

/* a player has landed in its stand */
void CBoss::onHit(const CEvent *event)
{
    if (m_motionNo == 0x82000C) {
        PlaySeDelayPan(1, 0x3CB, &m_pos, 38);
        changeMotion(0x82000D, false);
        m_nextProc = m_proc;
        setProc(&CBoss::procHit);
    }
}

void CBoss::procHit()
{
    if (Hu3DMotionEndCheck(GetModelId(this))) {
        changeMotion(0x82000C, true);
        CField *field = CField::getInstance();
        bool deadF = true;
        for (int i = 0; i < CField::PLAYER_MAX; i++) {
            if (field->m_playerF[i]) {
                deadF = false;
                break;
            }
        }
        if (!deadF) {
            m_proc = m_nextProc;
        } else {
            setProc(&CBoss::procEnd);
        }
    }
}

void CBoss::procIntro()
{
    m_count++;
    if (60 * 1.5f == m_count) {
        dropBall(&m_pos);
        changeMotion(0x82000F, false);
    }
    if (m_motionNo == 0x82000F && !Hu3DMotionEndCheck(GetModelId(this))) {
        changeMotion(0x820013, true);
    }
    if (60 * 2.0f == m_count) {
        SendEvent(1, 0, 0.0f);
    }
    if (m_time >= 2.0f && m_time <= 2.2f) {
        float rate = (m_time - 2.0f) / 0.2f;
        swing(rate);
    }
    if (m_count > ToFrame(2.5f)) {
        /* backs away and turns to the stage */
        float rate = 1.0 / 36.0;
        m_rot.y -= 40.0 / 60.0;
        if (m_rot.y < -45.0f) {
            m_rot.y = -45.0f;
        }
        m_pos.x += (650.0f - m_pos.x) * rate;
        m_pos.z += (-250.0f - m_pos.z) * rate;
        setPos(&m_pos);
        setRot(&m_rot);
        Vec pos = m_pos;
        pos.y -= 50.0f;
        m_base->setPos(&pos);
        m_base->setRot(&m_rot);
        Vec shadowPos = pos;
        float height = 4.6666665f * (m_count - ToFrame(2.5f));
        shadowPos.y = 50.0f + height;
        m_shadow->setPos(&shadowPos);
        m_shadow->setRot(&m_rot);
        CopyVec(pos, m_ball[m_ballNo]->getPos());
        pos.x = m_pos.x;
        pos.z = m_pos.z;
        holdBall(&pos);
        m_ball[m_ballNo]->setRotY(m_rot.y);
    }
}

void CBoss::procWait()
{
    static const float s_wait[] = { 0.0f, 7.0f, 0.0f };

    if (m_ballNo == NUMBEROF_BALL) {
        return;
    }
    if (m_time < s_wait[m_ballNo]) {
        return;
    }
    if (m_ballNo == 1) {
        m_time = 0.0f;
        PlaySound3D(1, 0x3D1, &m_pos);
        PlaySeDelayPan(1, 0x3C9, &m_pos, 20);
        changeMotion(0x820010, false);
        setProc(&CBoss::procTurn);
    } else {
        dropBall(&m_pos);
        changeMotion(0x82000F, false);
        m_time = 0.0f;
        setProc(&CBoss::procHold);
    }
}

void CBoss::procTurn()
{
    m_time += FRAME_TIME;
    if (m_time < 1.5f) {
        return;
    }
    m_time = 0.0f;
    dropBall(&m_pos);
    changeMotion(0x82000F, false);
    setProc(&CBoss::procHold);
}

} // namespace m671
