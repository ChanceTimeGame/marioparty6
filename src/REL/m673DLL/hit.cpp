/* hit.cpp -- finds the players that touch the boss or an attack. This file includes math.h itself: sqrtf's two static
 * constants open its .rodata (see game.h). They stay apart from sound3d.cpp's in retail, so sqrtf has C++ linkage here. */
#define M673DLL_MATH_H
#include <math.h>
#include "REL/m673DLL/hit.h"
#include "REL/m673DLL/game_object_man.h"
#include <vector>

namespace m673 {

/* a sphere is never taken off it */
static std::vector<CHitSphere *> s_list;

bool HitCheck(const CHitSphere *a, const CHitSphere *b)
{
    Vec posA = a->m_pos;
    Vec posB = b->m_pos;
    float radiusA = a->getRadius();
    float radiusB = b->getRadius();
    Vec dir;

    PSVECSubtract(&posA, &posB, &dir);
    if (0.0f == dir.x && 0.0f == dir.z) {
        return false;
    }
    float dist = Length(dir);
    if (dist >= radiusA + radiusB) {
        return false;
    }
    return true;
}

void HitCheckAll()
{
    int num = s_list.size();

    for (int i = 0; i < num; i++) {
        CHitSphere *player = s_list.at(i);
        int type = player->getType();
        if (player->isActive() == false) {
            continue;
        }
        if (player->getHit() != HIT_NONE) {
            continue;
        }
        if (type != HIT_PLAYER) {
            continue;
        }
        for (int j = 0; j < num; j++) {
            if (i == j) {
                continue;
            }
            CHitSphere *obj = s_list.at(j);
            int objType = obj->getType();
            if (objType != HIT_BOSS && objType != HIT_ATTACK) {
                continue;
            }
            if (obj->isActive() == false) {
                continue;
            }
            if (HitCheck(obj, player)) {
                player->m_hit = objType;
                obj->m_hit = type;
                break;
            }
        }
    }
}

void CHitSphere::Update()
{
    HitCheckAll();
}

CHitSphere::CHitSphere(float radius) : m_radius(radius)
{
    s_list.push_back(this);
}

} // namespace m673
