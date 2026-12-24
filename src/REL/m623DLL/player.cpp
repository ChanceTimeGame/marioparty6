/* player.cpp -- The file name is ours: retail has no Id string here. */
#include "REL/m623DLL/lerp.h"
#include "REL/m623DLL/minigame.h"
#include "REL/m623DLL/player.h"
#include "REL/m623DLL/camera_obj.h"
#include "REL/m623DLL/coin.h"
#include "REL/m623DLL/gameobject.h"
#include "REL/m623DLL/effect.h"
#include "REL/m623DLL/m623.h"
#include "REL/m623DLL/random.h"
#include "REL/m623DLL/score.h"
#include "REL/m623DLL/sound3d.h"
#include "REL/m623DLL/util.h"

#define RAD_TO_DEG(rad) (180.0 * ((rad) / M_PI))

float SubAngleMax(float a, float b, float max);


namespace m623 {

static void GetStartPos(Vec *pos)
{
    pos->x = -4859.523f;
    pos->z = 4735.523f;
    pos->y = GetGroundY(pos->x, pos->z);
}

/* holds the motion at a part of its length */
static void SetMotRate(CPlayerChara *chara, float rate)
{
    float end = chara->getMaxTime();
    float start = 0.0f;
    rate *= end - start;
    chara->setTime(rate);
    chara->CModel::setAttr(0x40000002);
}

static const unsigned int s_motion[] = { 0x930071, 0x93003B };

CPlayer::CPlayer(int playerNo, int charNo, int no)
    : CGameObj(1), m_info(playerNo), m_stun(0), m_body(new CBody(no == 0)), m_chara(new CPlayerChara(playerNo, 3)),
      m_point(0), m_pointHigh(0), m_shake(0.0f, 0), m_shadow(NULL)
{
    bool teamF = no >= 1;
    Vec pos;
    GetStartPos(&pos);
    m_side = teamF ? 1 : 0;
    m_chara->add(s_motion, 2);
    if (teamF) {
        m_chara->setCamera(HU3D_CAM1);
        m_point.setId(1);
        m_pointHigh.setId(1);
        pos.z += GetLineupX(no - 1, 3, 250.0f);
        m_chara->resetShadow();
        m_shadow = CShadowMan::Create(1);
        m_shadow->setRadius(90.0f);
        m_shadow->setTPLvl(0.62f);
    } else {
        m_chara->setCamera(HU3D_CAM0);
        m_point.setId(0);
        m_pointHigh.setId(0);
        m_board.reset(new CModel(0x52001CU));
        m_board->setRotY(90.0f);
        m_board->setCamera(HU3D_CAM0);
        m_board->setLayer(5);
        m_board->setShadow();
        m_chara->resetShadow();
    }
    m_goalRotY = m_rotY = 90.0f;
    m_chara->setRotY(m_rotY);
    m_chara->setLayer(5);
    if (teamF) {
        m_chara->set(0x93003B);
        float weight = 225.0f;
        m_point.setW(weight);
    } else {
        m_chara->set(0x930071);
        float weight = 270.0f;
        m_point.setW(weight);
    }
    m_motRate = 0.5f;
    SetMotRate(m_chara.get(), 0.5f);
    m_body->setPos(&pos);
    m_dieF = false;
    m_pointHigh.setW(m_point.getW());
    m_pointHigh.deactivate();
    m_seNo = -1;
}

CPlayer::~CPlayer()
{
    CShadowMan::Kill(m_shadow);
}

void CPlayer::on_update()
{
    if (CGameObject::GetUpdateMode() == 2 && !m_dieF) {
        if (m_info.isCom()) {
            updateCom();
        } else {
            move(m_info.getStkX(), m_info.getStkY());
        }
    }
    updateModel();
    updateHit();
    bool endF = false; /* not used */
    if (m_stun > 0 && --m_stun == 0) {
        endF = true;
    }
}

void CPlayer::updateModel()
{
    CBody *body = m_body.get();
    if (body != NULL) {
        float stick = body->getStick();
        float rate = 0.5f + -stick / 2.0f;
        m_motRate += 0.2f * (rate - m_motRate);
        rate = m_motRate;
        SetMotRate(m_chara.get(), rate);
        Vec pos = body->getPos();
        if (m_side == 0) {
            g_soloY = pos.y;
            g_soloZ = pos.z;
        }
        m_point.setPos(pos);
        m_pointHigh.setPos(pos);
        m_pointHigh.y += 600.0f;
        float shake = UpdateLerp(m_shake);
        if (shake > 0.0f) {
            pos.x += CRandom::frandom(-shake, shake);
            pos.z += CRandom::frandom(-shake, shake);
        }
        float rotY;
        if (CGameObject::GetUpdateMode() == 2) {
            const Vec &move = body->getMove();
            float speed = Length(move);
            rotY = RAD_TO_DEG(atan2(move.x, move.z));
            if (0.0f == move.x && 0.0f == move.z) {
                rotY = 90.0f;
            }
            m_goalRotY = rotY;
            m_rotY += SubAngleMax(m_goalRotY, m_rotY, 2.0f);
            if (m_seNo == -1) {
                if (m_side == 0) {
                    m_seNo = HuAudFXPlayPan(0x6FB, 80);
                } else {
                    m_seNo = HuAudFXPlayPan(0x6FC, 48);
                }
                HuAudFXVolSet(m_seNo, 96);
            } else {
                speed = (speed - 13.0f) / 53.0f;
                speed = Clamp(speed, 0.0f, 1.0f);
                SetSePitch(m_seNo, -8192.0f + 8192.0f * speed);
            }
        }
        if (CGameObject::GetUpdateMode() == 3 && m_seNo != -1) {
            HuAudFXFadeOut(m_seNo, 100);
            m_seNo = -1;
        }
        rotY = m_rotY;
        if (m_side == 0) {
            pos.y -= MeterToCm(0.6f);
            m_board->setPos(&pos);
            m_board->setRotY(rotY);
            pos.y += MeterToCm(1.2f);
        } else {
            Vec shadowPos = pos;
            shadowPos.x -= 50.0;
            m_shadow->setPos(shadowPos);
            pos.y -= 100.0f;
        }
        new CRunEffect(&pos, m_side);
        m_chara->setPos(&pos);
        m_chara->setRotY(rotY);
    }
}

void CPlayer::move(float x, float y)
{
    CBody *body = m_body.get();
    if (body != NULL && m_stun <= 0) {
        body->move(x, y);
    }
}

void CPlayer::updateHit()
{
    if (m_dieF) {
        return;
    }
    CBody *body = m_body.get();
    if (body == NULL) {
        return;
    }
    bool soloF = m_side == 0;
    Vec pos = body->getPos();
    Vec coinPos;
    float radius;
    if (soloF) {
        radius = 200.0f;
    } else {
        radius = 100.0f;
    }
    int type = CCoinMan::Get(m_side, &pos, radius, &coinPos);
    switch (type) {
        case COIN_NONE:
            break;
        case COIN_COIN:
            CScore::Add(m_side, 1);
            HuAudFXPlayPan(7, m_side ? 80 : 40);
            break;
        case COIN_DOLLAR:
            CScore::Add(m_side, 5);
            HuAudFXPlayPan(19, m_side ? 80 : 40);
            break;
        case COIN_TOGEZO:
            m_info.rumble(CPlayerInfo::RUMBLE_HEAVY, SecToFrame(1.0f));
            if (m_side) {
                HuAudFXPlayPan(0x6FA, 80);
                HuAudFXPlayPan(0x6FE, 80);
                die();
            } else {
                HuAudFXPlayPan(0x6F9, 48);
                HuAudFXPlayPan(0x6FD, 48);
                int stun = SecToFrame(1.0f);
                m_stun = stun;
                m_shake.set(40.0f, 0.0f, SecToFrame(1.0f));
            }
            break;
    }
}

void CPlayer::die()
{
    m_dieF = true;
    m_body->jump();
    m_point.disable();
    m_pointHigh.disable();
    CCameraObj::StartChange();
    if (m_seNo != -1) {
        HuAudFXFadeOut(m_seNo, 100);
        m_seNo = -1;
    }
}

/* the players do not go through each other */
void CPlayer::PostUpdate()
{
    for (int n = 0; n < 8; n++) {
        for (int i = 0; i < 2; i++) {
            CPlayer *a = g_player[i];
            for (int j = i + 1; j < 3; j++) {
                CPlayer *b = g_player[j];
                if (!a->m_dieF && !b->m_dieF) {
                    CBody::Push(a->m_body.get(), b->m_body.get());
                }
            }
        }
    }
}

} // namespace m623
