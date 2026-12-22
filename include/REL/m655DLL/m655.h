/* m655.h -- the game's constants and small helpers. Every file that includes this header has its own copy of the
 * constants. A file that needs minigame.h too includes that first (it defines SecToFrame). */
#ifndef M655DLL_M655_H
#define M655DLL_M655_H

#include "REL/m655DLL/game.h"
#include "REL/m655DLL/angle.h"
#include "REL/m655DLL/ctrl_point.h"
#include <vector>

#ifndef M655DLL_MINIGAME_H
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

/* a speed per second to a speed per frame */
template <class T>
T SpeedToFrame(T speed)
{
    return 1.0 / 60.0 * speed;
}

/* an acceleration per second squared to one per frame squared */
inline float AccelToFrame(float accel)
{
    return accel / (60.0f * 60.0f);
}

/* a at 0, b at 1 */
template <class T>
inline T Lerp(T a, T b, double t)
{
    return (1.0 - t) * a + t * b;
}

inline Vec &LerpVec(Vec &v, const Vec &a, const Vec &b, double t)
{
    v.x = Lerp(a.x, b.x, t);
    v.y = Lerp(a.y, b.y, t);
    v.z = Lerp(a.z, b.z, t);
    return v;
}

inline float Length(const Vec &v)
{
    return PSVECMag(&v);
}

/* counts a timer down; true on the frame that it reaches 0 */
inline bool CountDown(int &timer)
{
    return timer > 0 && --timer == 0;
}

/* the bytes of a texture buffer */
inline void *GetData(std::vector<s8> &v)
{
    return v.begin();
}

/* the radius of a control point */
inline void SetRadius(CCtrlPoint &point, float radius)
{
    point.w = radius;
}

static int s_maxTime = SecToFrame(10); /* of the game */
static float s_gravity = AccelToFrame(980.665f);

#endif
