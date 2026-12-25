/* ev_coins_stolen.cpp -- event 13. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_coins_stolen.h"
#include "REL/m677DLL/effect_man.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/sound3d.h"
#include <math.h>

namespace m677 {

#define DEG_TO_RAD(a) (3.141592653589793 * (a) / 180.0)

static const unsigned int s_motion[] = { 0x930006, 0x93000F, 0x930016, 0x930017, 0x930019, 0x930078 };
static const float s_area[] = { 40.0f, 20.0f, 340.0f, 320.0f }; /* not used */
static const Vec s_scale = { 0.8f, 0.8f, 0.8f };

/* where the ropes hang; the last is where the thieves leave to */
static Vec s_place[] = {
    { MeterToCm(-4.0f), 0.0f, MeterToCm(4.0f) },
    { MeterToCm(-1.35f), 0.0f, MeterToCm(4.0f) },
    { MeterToCm(1.35f), 0.0f, MeterToCm(4.0f) },
    { MeterToCm(4.0f), 0.0f, MeterToCm(4.0f) },
    { MeterToCm(0.0f), 0.0f, MeterToCm(12.0f) },
};
static float s_length[] = { MeterToCm(15.0f), MeterToCm(12.0f), MeterToCm(12.0f), MeterToCm(15.0f) };

static inline void AddCircle(Vec &pos, const float &angle, double r)
{
    pos.x += r * cos(DEG_TO_RAD(angle));
    pos.z += r * sin(DEG_TO_RAD(angle));
}

CEvCoinsStolen::CEvCoinsStolen()
    : m_proc(&CEvCoinsStolen::procStart), m_frame(0), m_dustF(false), m_coinNo(0), m_timer(0), m_dust(SecToFrame(0.2))
{
    int i;

    for (i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        SetVec(&coin.pos, 0.0, 0.0, 0.0);
        SetVec(&coin.rot, 0.0, CRandom::frandom(0.0f, 360.0f), 0.0);
        SetVec(&coin.vel, 0.0, 0.0, 0.0);
        coin.time = 0.0f;
        coin.delay = 0.06 * i;
        coin.moveF = true;
    }
}

CEvCoinsStolen::~CEvCoinsStolen()
{
}

bool CEvCoinsStolen::isEnd()
{
    if (!m_proc) {
        return true;
    }
    (this->*m_proc)();
    updateCoin();
    updateDust();
    return false;
}

void CEvCoinsStolen::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 6);
    for (int i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        coin.model.reset(new CModel(0x88002Cu));
        coin.model->setAttr(HU3D_ATTR_DISPOFF);
        coin.model->setShadow();
        coin.model->setScale(&s_scale);
        coin.moveF = true;
    }
    moveBombhey(BOMBHEY_INIT);
}

void CEvCoinsStolen::updateCoin()
{
    CPlayer &player = *CPlayer::getInstance();
    float height = player.getHeight();
    Vec hand = { 0.0f, 0.0f, 0.0f };
    int i;

    for (i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        switch (coin.mode) {
        case COIN_FALL:
            if (coin.moveF && SecToFrame(coin.delay) < m_frame) {
                coin.pos.y -= (float)(2.0 * 9.80665) * Square(coin.time);
                if (coin.pos.y <= height) {
                    CharEffectCoinGlowCreate(1, &coin.pos);
                    coin.model->setAttr(HU3D_ATTR_DISPOFF);
                    coin.pos.y = height;
                    coin.moveF = false;
                    PlaySe(7);
                }
                coin.time += 1.0 / 60.0;
            }
            break;
        case COIN_JUMP:
            if (coin.moveF) {
                jumpCoin(i);
            }
            break;
        case COIN_CARRY:
            if (coin.moveF) {
                m_bombhey[i].m_model->getObjPos("body", &hand);
                hand.y += 120.0;
                CopyVec(coin.pos, hand);
            }
            break;
        }
    }
    for (int j = 0; j < 20; j++) {
        CCoin &coin = m_coin[j];

        coin.rot.y += 12.0f;
        if (coin.rot.y >= 360.0f) {
            coin.rot.y -= 360.0f;
        }
        coin.model->setPos(&coin.pos);
        coin.model->setRot(&coin.rot);
    }
    m_frame++;
}

void CEvCoinsStolen::updateDust()
{
    if (m_dustF && m_dust.update()) {
        CPlayer &player = *CPlayer::getInstance();
        const Vec &playerPos = player.getPos();
        Vec pos = playerPos;
        CEffectMan &effect = *CEffectMan::getInstance();

        effect.createDust(&pos, 16, 0.5f, 2.0f, 1);
        PlaySe(0x3D5);
        m_dust.set(SecToFrame(0.2));
    }
}

void CEvCoinsStolen::procStart()
{
    CPlayer &player = *CPlayer::getInstance();
    const Vec &pos = CPlayer::getInstance()->getPos();

    for (int i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        coin.model->resetAttr(HU3D_ATTR_DISPOFF);
        CopyVec(coin.pos, pos);
        coin.pos.x += CRandom::frandom(-30.0f, 30.0f);
        coin.pos.z += CRandom::frandom(-30.0f, 30.0f);
        coin.pos.y += 1000.0f;
        coin.mode = COIN_FALL;
    }
    player.shift(0x930019, 16.0f, 0.0f, 0);
    m_timer.set(SecToFrame(1.0));
    setProc(&CEvCoinsStolen::procFall);
}

void CEvCoinsStolen::procFall()
{
    CPlayer &player = *CPlayer::getInstance();

    if (m_timer.update()) {
        player.shift(0x930078, 30.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        setProc(&CEvCoinsStolen::procLand);
    }
}

void CEvCoinsStolen::procLand()
{
    if (!m_coin[19].moveF) {
        CPlayer &player = *CPlayer::getInstance();

        player.setVoice(false);
        player.shift(0x930006, 16.0f, 0.0f, 0);
        CharFXPlay(player.getCharNo(), 0x243);
        setProc(&CEvCoinsStolen::procShock);
    }
}

void CEvCoinsStolen::procShock()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isMotEnd()) {
        moveBombhey(BOMBHEY_COME);
        m_timer.set(SecToFrame(2.0));
        setProc(&CEvCoinsStolen::procCome);
    }
}

void CEvCoinsStolen::procCome()
{
    CPlayer &player = *CPlayer::getInstance();

    if (m_timer.update()) {
        player.shift(0x930000, 16.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        m_timer.set(SecToFrame(100.0));
    }
    if (m_bombhey[0].isArrived()) {
        player.setVoice(true);
        player.shift(0x930017, 16.0f, 0.0f, 0);
        m_timer.set(SecToFrame(2.0));
        setProc(&CEvCoinsStolen::procGather);
    }
}

void CEvCoinsStolen::procGather()
{
    CPlayer &player = *CPlayer::getInstance();

    if (m_timer.update()) {
        moveBombhey(BOMBHEY_WAIT);
        m_dustF = true;
        setProc(&CEvCoinsStolen::procFight);
    }
}

void CEvCoinsStolen::procFight()
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos = player.getPos();
    static CCountDown timer(0);

    if (m_bombhey[0].isArrived()) {
        player.shift(0x93000F, 60.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        m_timer.set(SecToFrame(1.0));
        setProc(&CEvCoinsStolen::procTake);
    }
}

/* one coin for every bombhey */
void CEvCoinsStolen::procTake()
{
    if (m_timer.update()) {
        CPlayer::getInstance()->rumble(CPlayerInfo::RUMBLE_MIDDLE, SecToFrame(0.1));

        float angle = DEG_TO_RAD(m_bombhey[m_coinNo].m_side);
        CCoin &coin = m_coin[m_coinNo];

        SetVec(&coin.vel, cos(angle), 1.0, sin(angle));
        coin.moveF = true;
        coin.mode = COIN_JUMP;
        coin.model->resetAttr(HU3D_ATTR_DISPOFF);
        m_coinNo++;
        m_timer.set(SecToFrame(0.2));
        if (m_coinNo >= 6) {
            m_timer.set(SecToFrame(1.0));
            m_dustF = false;
            setProc(&CEvCoinsStolen::procLeave);
        }
    }
}

void CEvCoinsStolen::procLeave()
{
    CPlayer &player = *CPlayer::getInstance();

    if (m_timer.update()) {
        moveBombhey(BOMBHEY_LEAVE);
        player.shift(0x930016, 16.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        setProc(&CEvCoinsStolen::procEnd);
    }
}

void CEvCoinsStolen::procEnd()
{
    if (m_bombhey[0].isArrived()) {
        setProc(0);
    }
}

void CEvCoinsStolen::moveBombhey(int mode)
{
    CPlayer &player = *CPlayer::getInstance();

    for (int i = 0; i < 6; i++) {
        CBombhey &bombhey = m_bombhey[i];

        switch (mode) {
        case BOMBHEY_INIT: {
            Vec pos;

            CopyVec(pos, bombhey.getPos());
            bombhey.m_side = 60 * i;
            AddCircle(pos, bombhey.m_side, 150.0);
            bombhey.setPos(pos);
            break;
        }
        case BOMBHEY_COME:
            comeBombhey(bombhey, i);
            break;
        case BOMBHEY_WAIT:
            bombhey.setProc(&CBombhey::procCharge);
            break;
        case BOMBHEY_TAKE:
            m_coin[i].vel.x = 2.0 * cos(DEG_TO_RAD(bombhey.m_side));
            m_coin[i].vel.y = 1.0f;
            m_coin[i].vel.z = 2.0 * sin(DEG_TO_RAD(bombhey.m_side));
            m_coin[i].moveF = true;
            m_coin[i].mode = COIN_JUMP;
            break;
        case BOMBHEY_LEAVE:
            leaveBombhey(bombhey, i);
            break;
        }
    }
}

/* the coin jumps from the player to the bombhey of its number */
void CEvCoinsStolen::jumpCoin(int no)
{
    CCoin &coin = m_coin[no];
    Vec hand;
    Vec a;
    Vec b;
    float way;

    m_bombhey[no].m_model->getObjPos("body", &hand);
    coin.vel.x *= 0.95;
    coin.vel.y -= 0.1;
    coin.vel.z *= 0.95;
    SetVec(&a, hand.x, 0.0, 0.0);
    SetVec(&b, coin.pos.x, 0.0, 0.0);
    way = coin.vel.x * MeterToCm(0.1);
    if (Square(PSVECSquareDistance(&a, &b)) >= way) {
        coin.pos.x += way;
    }
    SetVec(&a, 0.0, 0.0, hand.z);
    SetVec(&b, 0.0, 0.0, coin.pos.z);
    way = coin.vel.z * MeterToCm(0.1);
    if (Square(PSVECSquareDistance(&a, &b)) >= way) {
        coin.pos.z += way;
    }
    coin.pos.y += coin.vel.y * MeterToCm(0.2);
    if (coin.pos.y <= hand.y + MeterToCm(1.2) && coin.vel.y <= 0.0f) {
        coin.mode = COIN_CARRY;
        hand.y += MeterToCm(1.2);
        CopyVec(coin.pos, hand);
        PlaySe(0x8CC);
        PlaySe(0x12);
    }
}

/* to the player's rope; 4 and 5 first go around the others */
void CEvCoinsStolen::comeBombhey(CBombhey &bombhey, int no)
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos;
    Vec way;
    float r;

    CopyVec(pos, s_place[player.getRope()]);
    if (player.getRope() == 3) {
        bombhey.m_pos.x -= 150.0;
        bombhey.m_pos.z -= 150.0;
    }
    if (no == 5) {
        if (player.getRope() <= 1) {
            r = 150.0f;
        } else {
            r = 100.0f;
        }
        CopyVec(way, pos);
        AddCircle(way, m_bombhey[0].m_side, r);
        bombhey.addPath(way, bombhey.m_chargeSpeed);
    }
    if (no == 4) {
        if (player.getRope() >= 2) {
            r = 150.0f;
        } else {
            r = 100.0f;
        }
        CopyVec(way, pos);
        AddCircle(way, m_bombhey[no - 1].m_side, r);
        bombhey.addPath(way, bombhey.m_chargeSpeed);
    }
    AddCircle(pos, bombhey.m_side, 150.0);
    bombhey.addPath(pos, bombhey.m_chargeSpeed);
    bombhey.setProc(&CBombhey::procTurn);
}

void CEvCoinsStolen::leaveBombhey(CBombhey &bombhey, int no)
{
    CPlayer &player = *CPlayer::getInstance();
    Vec pos = s_place[4];
    Vec way;

    if (no == 5) {
        CopyVec(way, m_bombhey[0].getPos());
        bombhey.addPath(way, bombhey.m_chargeSpeed);
    }
    if (no == 4) {
        CopyVec(way, m_bombhey[no - 1].getPos());
        bombhey.addPath(way, bombhey.m_chargeSpeed);
    }
    if (player.getRope() == 3) {
        Vec side = { 0.0f, 0.0f, 0.0f };

        side.x = -150.0f;
        side.z = 1050.0f;
        AddCircle(side, bombhey.m_side, 150.0);
        bombhey.addPath(side, bombhey.m_chargeSpeed);
    }
    AddCircle(pos, bombhey.m_side, 150.0);
    bombhey.addPath(pos, bombhey.m_chargeSpeed);
}

} // namespace m677
