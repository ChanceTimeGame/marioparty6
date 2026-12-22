/* util.h -- small helpers of the game's files: units, clamping, interpolation. */
#ifndef M652DLL_UTIL_H
#define M652DLL_UTIL_H

#include "REL/m652DLL/game.h"
#include "REL/m652DLL/cangle.h"

template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first, or defines
 * M652DLL_MINIGAME_AFTER when its constants come after m652.h's */
#if !defined(M652DLL_MINIGAME_H) && !defined(M652DLL_MINIGAME_AFTER)
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

template <class T>
T MinToFrame(T min)
{
    return SecToFrame(60 * min);
}

/* a speed per second to a speed per frame */
template <class T>
T SpeedToFrame(T speed)
{
    return 1.0 / 60.0 * speed;
}

/* cm per second squared to cm per frame squared */
inline double AccelToFrame(double accel)
{
    return accel / 60.0 / 60.0;
}

template <class T>
inline T MeterToCm(T m)
{
    return 100 * m;
}

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

template <class T>
inline T Clamp(T x, T min, T max)
{
    if (x < min) {
        return min;
    }
    if (x > max) {
        return max;
    }
    return x;
}

template <class T>
inline T Lerp(T a, T b, double t)
{
    return (1.0 - t) * a + t * b;
}

inline Vec &SetVec(Vec *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    return *v;
}

inline float Length(const Vec &v)
{
    return PSVECMag(&v);
}

inline float Dot(const Vec &a, const Vec &b)
{
    return PSVECDotProduct(&a, &b);
}

inline Vec &Normalize(Vec &v)
{
    PSVECNormalize(&v, &v);
    return v;
}

inline Vec &Scale(Vec &v, float s)
{
    PSVECScale(&v, &v, s);
    return v;
}

/* counts a timer down; true on the frame that it reaches 0 */
inline bool CountDown(int &timer)
{
    return timer > 0 && --timer == 0;
}

/* such a timer. Size 0x4 */
class CCountDown {
public:
    CCountDown(int frame) : m_frame(frame) {}
    void set(int frame) { m_frame = frame; }
    bool update() { return CountDown(m_frame); }

    int m_frame; /* 0x0 */
};

#endif
