/* ev_coins_get.cpp -- event 14. The file name is ours: retail has no Id string here. */
#include "REL/m677DLL/ev_coins_get.h"
#include "REL/m677DLL/m677.h"
#include "REL/m677DLL/player.h"
#include "REL/m677DLL/random.h"
#include "REL/m677DLL/sound3d.h"

namespace m677 {

static const unsigned int s_motion[] = { 0x930006, 0x930019, 0x930078 };

CEvCoinsGet::CEvCoinsGet() : m_proc(&CEvCoinsGet::procStart), m_frame(0), m_timer(0)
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

CEvCoinsGet::~CEvCoinsGet()
{
}

bool CEvCoinsGet::isEnd()
{
    if (!m_proc) {
        return true;
    }
    (this->*m_proc)();
    updateCoin();
    return false;
}

void CEvCoinsGet::updateCoin()
{
    for (int i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        coin.rot.y += 12.0f;
        if (coin.rot.y >= 360.0f) {
            coin.rot.y -= 360.0f;
        }
        coin.model->setPos(&coin.pos);
        coin.model->setRot(&coin.rot);
    }
}

void CEvCoinsGet::init()
{
    CPlayer &player = *CPlayer::getInstance();

    player.add(s_motion, 3);
    for (int i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        coin.model.reset(new CModel(0x88002Cu));
        coin.model->setAttr(HU3D_ATTR_DISPOFF);
        coin.model->setShadow();
        coin.moveF = true;
    }
}

void CEvCoinsGet::procStart()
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
    setProc(&CEvCoinsGet::procGlad);
}

void CEvCoinsGet::procGlad()
{
    CPlayer &player = *CPlayer::getInstance();

    if (m_timer.update()) {
        player.shift(0x930078, 30.0f, 0.0f, HU3D_MOTATTR_LOOP | 1);
        setProc(&CEvCoinsGet::procFall);
    }
}

void CEvCoinsGet::procFall()
{
    CPlayer &player = *CPlayer::getInstance();
    float height = player.getHeight();

    for (int i = 0; i < 20; i++) {
        CCoin &coin = m_coin[i];

        if (coin.moveF && SecToFrame(coin.delay) < m_frame) {
            coin.pos.y -= (float)(2.0 * 9.80665) * Square(coin.time);
            if (coin.pos.y <= height) {
                CharEffectCoinGlowCreate(1, &coin.pos);
                coin.model->setAttr(HU3D_ATTR_DISPOFF);
                coin.moveF = false;
                PlaySe(7);
            }
            coin.time += 1.0 / 60.0;
        }
    }
    m_frame++;
    if (!m_coin[19].moveF) {
        player.shift(0x930006, 16.0f, 0.0f, 0);
        setProc(&CEvCoinsGet::procEnd);
    }
}

void CEvCoinsGet::procEnd()
{
    CPlayer &player = *CPlayer::getInstance();

    if (player.isMotEnd()) {
        setProc(0);
    }
}

} // namespace m677
