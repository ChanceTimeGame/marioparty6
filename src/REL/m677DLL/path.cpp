/* path.cpp */
#include "REL/m677DLL/path.h"
#include "REL/m677DLL/util.h"

namespace m677 {

CPath::CPath()
    : m_speed(0.0f), m_angle(0.0f)
{
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
}

CPath::CPath(const Vec *pos, float speed)
    : m_pos(*pos), m_angle(0.0f)
{
    setSpeed(speed);
}

void CPath::setSpeed(float speed)
{
    m_speed = SpeedToFrame(MeterToCm(speed));
}

float CPath::getAngle()
{
    return m_angle;
}

bool CPath::isEnd()
{
    return m_goal.empty();
}

void CPath::add(const Vec *pos)
{
    add(std::vector<Vec>(1, *pos));
}

void CPath::add(const std::vector<Vec> &pos)
{
    m_goal.insert(m_goal.end(), pos.begin(), pos.end());
}

static inline Vec &AddTo(const Vec &add, Vec &v)
{
    return Add(add, v, v);
}

double CPath::Approach(Vec *pos, const Vec *goal, double way)
{
    Vec dir;
    double len = Distance(*goal, *pos, dir);
    double step = Min(way, len);
    AddTo(Scale(dir, step / len), *pos);
    return Max(0.0, way - len);
}

static inline float Atan2(float y, float x)
{
    return atan2(y, x);
}

bool CPath::update()
{
    if (m_goal.empty()) {
        return true;
    }
    Vec way = m_pos;
    double rest = m_speed;
    while (rest > 0.0) {
        const Vec &goal = m_goal.front();
        Vec dir;
        double len = Distance(goal, m_pos, dir);
        double step = Min(rest, len);
        PSVECScale(&dir, &dir, step / len);
        AddTo(dir, m_pos);
        rest = Max(0.0, rest - len);
        if (rest > 0.0) {
            m_goal.pop_front();
        }
        if (m_goal.empty()) {
            break;
        }
    }
    PSVECSubtract(&m_pos, &way, &way);
    m_angle = MTXRadToDeg(Atan2(way.x, way.z));
    return m_goal.empty();
}

} // namespace m677
