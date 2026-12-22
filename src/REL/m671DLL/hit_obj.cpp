/* hit_obj.cpp -- the touch test. The file name is ours: retail has no Id string here. */
#define M671DLL_MATH_H
#include <math.h>
#include "REL/m671DLL/game_object_man.h"
#include "REL/m671DLL/ball.h"
#include "REL/m671DLL/hit_obj.h"
#include "REL/m671DLL/sound3d.h"
#include "REL/m671DLL/util.h"
#include <vector>

namespace m671 {

static std::vector<CHitObj *> s_list;

/* do the two touch on the ground? */
bool CheckHitSphere(const CHitSphere *a, const CHitSphere *b)
{
    Vec posA = a->m_pos;
    Vec posB = b->m_pos;
    float radiusA = a->getRadius();
    float radiusB = b->getRadius();
    Vec d;

    PSVECSubtract(&posA, &posB, &d);
    if (0.0f == d.x && 0.0f == d.z) {
        return false;
    }
    float dist = Length(d);
    if (dist >= radiusA + radiusB) {
        return false;
    }
    return true;
}

/* tells the players and the balls that touch */
void CheckHit()
{
    int num = s_list.size();

    for (int i = 0; i < num; i++) {
        CHitSphere *a = (CHitSphere *)s_list.at(i);
        int typeA = a->getType();
        if (a->isEnable() == false) {
            continue;
        }
        if (a->getHit() != HIT_NONE) {
            continue;
        }
        if (typeA != HIT_PLAYER) {
            continue;
        }
        for (int j = 0; j < num; j++) {
            if (i == j) {
                continue;
            }
            CHitSphere *b = (CHitSphere *)s_list.at(j);
            int typeB = b->getType();
            if (typeB != HIT_BALL) {
                continue;
            }
            if (b->isEnable() == false) {
                continue;
            }
            if (!CheckHitSphere(b, a)) {
                continue;
            }
            a->m_hit = typeB;
            b->m_hit = typeA;
            break;
        }
    }
}

/* mirrors v at a wall with the normal n */
void Reflect(const Vec *n, Vec *v)
{
    Vec t;
    float s = -2.0f * Dot(*n, *v);

    PSVECScale(n, &t, s);
    PSVECAdd(v, &t, &t);
    v->x = t.x;
    v->y = t.y;
    v->z = t.z;
}

inline Vec &ReflectVec(Vec &v, const Vec &n)
{
    Reflect(&n, &v);
    return v;
}

/* the balls bounce off each other */
void CheckHitBall()
{
    std::vector<CGameObj *> list;
    CGameObjMan::GetObjs(1, list);
    int num = list.size();
    bool doneF[4];

    for (int i = 0; i < num; i++) {
        doneF[i] = false;
    }
    for (int i = 0; i < num; i++) {
        CBall *a = static_cast<CBall *>(list[i]);
        if (doneF[i] == true) {
            continue;
        }
        if (a->isEnable() == false) {
            continue;
        }
        Vec posA = a->getPos();
        Vec velA = a->getVel();
        velA.y = 0.0f;
        for (int j = 0; j < num; j++) {
            if (i == j) {
                continue;
            }
            CBall *b = static_cast<CBall *>(list[j]);
            if (b->isEnable() == false) {
                continue;
            }
            Vec posB = b->getPos();
            Vec velB = b->getVel();
            velB.y = 0.0f;
            Vec moveA, moveB, push, d;
            PSVECSubtract(&posA, &posB, &d);
            float dist = Length(d);
            if (dist >= 200.0f) {
                continue;
            }
            doneF[j] = true;
            PSVECScale(&d, &push, (200.0f - dist) / dist);
            PSVECScale(&push, &moveA, 0.55f);
            PSVECScale(&push, &moveB, -0.55f);
            PSVECAdd(&moveA, &posA, &posA);
            PSVECAdd(&moveB, &posB, &posB);
            if (0.0f == d.x && 0.0f == d.z) {
                d.z = 1.0f;
            }
            Vec n = d;
            n.y = 0.0f;
            PSVECNormalize(&n, &n);
            if (posA.y <= 100.0f && posB.y <= 100.0f) {
                if (a->isStop() == false) {
                    PSVECNormalize(&velA, &velA);
                    PSVECScale(&velA, &velA, SpeedToFrame(400.0f));
                }
                if (b->isStop() == false) {
                    PSVECNormalize(&velB, &velB);
                    PSVECScale(&velB, &velB, SpeedToFrame(400.0f));
                }
                ReflectVec(velA, n);
                Vec m = n;
                PSVECScale(&m, &m, -1.0f);
                ReflectVec(velB, m);
            } else {
                PSVECScale(&n, &velA, SpeedToFrame(400.0f));
                PSVECScale(&n, &velB, -SpeedToFrame(400.0f));
            }
            a->setVel(&velA);
            b->setVel(&velB);
            a->setPos(&posA);
            b->setPos(&posB);
            Vec pos = d;
            PSVECScale(&pos, &pos, -0.5f);
            Vec rot = pos;
            PSVECAdd(&posA, &pos, &pos);
            PSVECNormalize(&rot, &rot);
            SetVec(&rot, rot.z, 0.0, -rot.x);
            CharEffectHitCreate(1, &pos, &rot);
            PlaySound3D(1, 0x89E, &pos);
        }
    }
}

void UpdateHit()
{
    CheckHit();
    CheckHitBall();
}

CHitSphere::CHitSphere(float radius) : m_radius(radius)
{
    s_list.push_back(this);
}

} // namespace m671
