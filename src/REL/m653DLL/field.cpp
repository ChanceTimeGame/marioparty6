#include "REL/m653DLL/field.h"
#include "REL/m653DLL/plane.h"
#include <vector>

namespace m653 {

#define FIELD_MIN_X -658.2395f
#define FIELD_MAX_X 658.2395f
#define FIELD_MIN_Z -415.0903f
#define FIELD_MAX_Z 901.38855f
#define FIELD_HEIGHT 99.9593f
/* the field is this many blocks wide */
#define FIELD_DIV 10

enum { WALL_RIGHT, WALL_LEFT, WALL_BACK, WALL_FRONT, NUMBEROF_WALL };

static CPlane s_wall[NUMBEROF_WALL];

static float GetX(int no)
{
    return FIELD_MIN_X + (FIELD_MAX_X - FIELD_MIN_X) * no / FIELD_DIV;
}

static float GetZ(int no)
{
    return FIELD_MIN_Z + (FIELD_MAX_Z - FIELD_MIN_Z) * no / FIELD_DIV;
}

static void SetWallPos(CPlane *wall, float x, float z)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = x;
    pos.z = z;
    Vec normal = wall->m_normal;
    wall->set(&normal, &pos);
}

static void SetWallX(int no)
{
    s_wall[WALL_RIGHT].m_normal.x = -1.0f;
    s_wall[WALL_RIGHT].m_normal.y = 0.0f;
    s_wall[WALL_RIGHT].m_normal.z = 0.0f;
    s_wall[WALL_LEFT].m_normal.x = 1.0f;
    s_wall[WALL_LEFT].m_normal.y = 0.0f;
    s_wall[WALL_LEFT].m_normal.z = 0.0f;
    SetWallPos(&s_wall[WALL_LEFT], GetX(no), 0.0f);
    SetWallPos(&s_wall[WALL_RIGHT], GetX(FIELD_DIV - no), 0.0f);
}

static void SetWallZ(int no)
{
    s_wall[WALL_BACK].m_normal.x = 0.0f;
    s_wall[WALL_BACK].m_normal.y = 0.0f;
    s_wall[WALL_BACK].m_normal.z = 1.0f;
    s_wall[WALL_FRONT].m_normal.x = 0.0f;
    s_wall[WALL_FRONT].m_normal.y = 0.0f;
    s_wall[WALL_FRONT].m_normal.z = -1.0f;
    SetWallPos(&s_wall[WALL_BACK], 0.0f, GetZ(no));
    SetWallPos(&s_wall[WALL_FRONT], 0.0f, GetZ(FIELD_DIV - no));
}

static inline float Dot(const Vec &a, const Vec &b)
{
    return PSVECDotProduct(&a, &b);
}

static inline Vec &Add(Vec &a, const Vec &b)
{
    PSVECAdd(&b, &a, &a);
    return a;
}

static inline float GetWallDist(const CPlane &wall, const Vec &pos)
{
    return wall.m_d + Dot(wall.m_normal, pos);
}

void FieldInit()
{
    SetWallX(0);
    SetWallZ(0);
}

float FieldGetHeight(float x, float z)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = x;
    pos.z = z;
    for (int i = 0; i < NUMBEROF_WALL; i++) {
        if (GetWallDist(s_wall[i], pos) < 0.0f) {
            return -1000.0f;
        }
    }
    return FIELD_HEIGHT;
}

void FieldUpdate() {}

void FieldSetStage(int stage)
{
    switch (stage) {
        case 1:
            SetWallZ(1);
            break;
        case 2:
            SetWallX(1);
            break;
        case 3:
            SetWallZ(2);
            break;
        case 4:
            SetWallX(2);
            break;
    }
}

float FieldGetWall(float x, float z, Vec *normal)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = x;
    pos.z = z;
    normal->x = s_wall[0].m_normal.x;
    normal->y = s_wall[0].m_normal.y;
    normal->z = s_wall[0].m_normal.z;
    float min = GetWallDist(s_wall[0], pos);
    for (int i = 1; i < NUMBEROF_WALL; i++) {
        float dist = GetWallDist(s_wall[i], pos);
        if (min > dist) {
            min = dist;
            normal->x = s_wall[i].m_normal.x;
            normal->y = s_wall[i].m_normal.y;
            normal->z = s_wall[i].m_normal.z;
        }
    }
    return min;
}

bool FieldGetCorner(float x, float z, Vec *normal, float dist)
{
    Vec pos = { 0.0f, 0.0f, 0.0f };
    pos.x = x;
    pos.z = z;
    std::vector<Vec> normals;
    for (int i = 0; i < NUMBEROF_WALL; i++) {
        if (GetWallDist(s_wall[i], pos) > dist) {
            continue;
        }
        normals.push_back(s_wall[i].m_normal);
    }
    int num = normals.size();
    if (num < 2) {
        return false;
    }
    normal->x = 0.0f;
    normal->y = 0.0f;
    normal->z = 0.0f;
    for (int i = 0; i < num; i++) {
        Add(*normal, normals[i]);
    }
    PSVECNormalize(normal, normal);
    return true;
}

} // namespace m653
