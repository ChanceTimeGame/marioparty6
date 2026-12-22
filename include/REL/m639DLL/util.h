/* util.h -- small helpers of the game's files: units, minimum, squares, timers. */
#ifndef M639DLL_UTIL_H
#define M639DLL_UTIL_H

#include "REL/m639DLL/game.h"

template <class T>
T SecToFrame(T sec);

/* minigame.h defines the same template: a file that needs both includes minigame.h first */
#ifndef M639DLL_MINIGAME_H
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
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T>
inline T Square(const T &x)
{
    return x * x;
}

inline float Length(const Vec &v)
{
    return PSVECMag(&v);
}

inline void Copy(Vec &out, const Vec &in)
{
    out.x = in.x;
    out.y = in.y;
    out.z = in.z;
}

inline void AddTo(const Vec &move, Vec &pos)
{
    PSVECAdd(&move, &pos, &pos);
}

/* out = a - b */
inline Vec &Subtract(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return out;
}

/* also sets out to a - b */
inline float Distance(const Vec &a, const Vec &b, Vec &out)
{
    PSVECSubtract(&a, &b, &out);
    return Length(out);
}

inline Vec &Scale(Vec &v, float s)
{
    PSVECScale(&v, &v, s);
    return v;
}

/* counts a timer down; true on the frame that it reaches 0 */
inline bool CountDown(int &timer)
{
    bool end = false;
    if (timer > 0 && --timer == 0) {
        end = true;
    }
    return end;
}

inline bool IsCountEnd(const int &timer)
{
    return timer <= 0;
}

#endif
