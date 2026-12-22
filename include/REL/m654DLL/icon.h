/* icon.h -- icon.cpp: m654::CIcon, one textured quad on the screen, and the fade of the score boxes.
 * m654::CLerp<T>: a value that goes from one number to another in n + 1 steps. */
#ifndef M654DLL_ICON_H
#define M654DLL_ICON_H

#include "REL/m654DLL/game.h"

namespace m654 {

/* Size 0x14 for float */
template <class T>
class CLerp {
public:
    CLerp(T to, int n) { Set(to, n); }
    void Set(T to, int n); /* from the present value */
    void Set(T from, T to, int n);
    T Update();
    double Get() const { return m_value; }

    int m_n;     /* 0x00 */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

template <class T>
T CLerp<T>::Update()
{
    T v = m_value;
    if (m_count <= m_n) {
        double num = ++m_count;
        double t = num / (m_n + 1);
        v = m_from * (1.0 - t) + m_to * t;
        m_value = v;
    }
    return v;
}

template <class T>
void CLerp<T>::Set(T from, T to, int n)
{
    m_n = n;
    m_count = 0;
    if (n == 0) {
        m_value = to;
        m_from = to;
        m_to = to;
    } else {
        m_value = from;
        m_from = from;
        m_to = to;
    }
}

template <class T>
void CLerp<T>::Set(T to, int n)
{
    Set(m_value, to, n);
}

/* Size 0x1C */
class CIcon {
public:
    CIcon(ANIMDATA *anim);
    CIcon &operator=(const CIcon &src);
    static void SetupGX();
    void draw();

    float m_w;        /* 0x00 half the width */
    float m_h;        /* 0x04 half the height */
    float m_x;        /* 0x08 the centre */
    float m_y;        /* 0x0C */
    float m_scale;    /* 0x10 */
    float m_tpLvl;    /* 0x14 */
    ANIMDATA *m_anim; /* 0x18 */
};

extern CLerp<float> g_scoreTPLvl; /* of every score box and icon */

} // namespace m654

#endif
