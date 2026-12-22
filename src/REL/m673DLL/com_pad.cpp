/* com_pad.cpp -- CComPad: the pad of a computer player. */
#include "REL/m673DLL/com_pad.h"

CComPad::CComPad(u16 camBit, float yaw) : m_camBit(camBit & 0xFFFF), m_angle(-3.1415927f, 3.1415927f, yaw)
{
    m_x = 0.0f;
    m_y = 0.0f;
    m_btnDown = 0;
    m_btn = 0;
}

CComPad::~CComPad() {}

void CComPad::reset(float yaw)
{
    m_angle.set(yaw);
    m_x = 0.0f;
    m_y = 0.0f;
    m_btnDown = 0;
    m_btn = 0;
}

void CComPad::press(unsigned int btn)
{
    m_btn |= btn;
}

void CComPad::pressDown(unsigned int btn)
{
    m_btnDown |= btn;
}

void CComPad::pressDownB()
{
    m_btnDown |= PAD_BUTTON_B;
}

void CComPad::pressDownA()
{
    m_btnDown |= PAD_BUTTON_A;
}

void CComPad::pressA()
{
    m_btn |= PAD_BUTTON_A;
}

static inline float ClampRate(float v)
{
    if (v < 0.1f) {
        return 0.1f;
    }
    if (v > 1.0f) {
        return 1.0f;
    }
    return v;
}

static inline double FAbs(float v)
{
    return fabs(v);
}

static inline float VecMag(const Vec *v)
{
    return PSVECMag(v);
}

/* the stick is full when it points along dir already, zero when it points the other way */
void CComPad::steer(const Vec *dir, float rate)
{
    Mtx m;
    Vec v = { 0.0f, 0.0f, 0.0f };
    Vec pos;
    Vec up;
    Vec target;

    v.x = dir->x;
    v.z = dir->z;
    Hu3DCameraPosGet(m_camBit, &pos, &up, &target);
    target.y = pos.y;
    MTXLookAt(m, &pos, &up, &target);
    MTXMultVecSR(m, &v, &v);
    float angle = atan2(v.x, v.z);
    float power = 1.0 - FAbs(m_angle.diff(angle) / 2.0f) / M_PI;
    float len = power * VecMag(&v);
    m_angle.approach(angle, ClampRate(rate));
    m_x = len * sin(m_angle.get());
    m_y = -len * cos(m_angle.get());
}

static inline float ClampStick(float v)
{
    if (v < -1.0f) {
        return -1.0f;
    }
    if (v > 1.0f) {
        return 1.0f;
    }
    return v;
}

void CComPad::apply(MGPLAYER *player)
{
    int x = 56.0f * ClampStick(m_x / 10.0f);
    int y = 56.0f * ClampStick(m_y / 10.0f);
    MgPlayerPadSet(player, x, y, m_btnDown, m_btn | m_btnDown);
    clear();
}

void CComPad::clear()
{
    m_x *= 0.9;
    m_y *= 0.9;
    m_btnDown = 0;
    m_btn = 0;
}
