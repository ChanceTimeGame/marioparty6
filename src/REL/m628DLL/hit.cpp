/* hit.cpp -- finds the players that a beam or another player touches. The file name is ours: retail has no Id string
 * here. */
#include "REL/m628DLL/hit.h"
#include "REL/m628DLL/util.h"

namespace m628 {

std::vector<CHitObj *> CHitObj::s_list;

bool HitCheck(const CHitSphere *a, const CHitSphere *b)
{
    Vec posA = a->m_pos;
    Vec posB = b->m_pos;
    float radiusA = a->getRadius();
    float radiusB = b->getRadius();
    Vec d;

    PSVECSubtract(&posA, &posB, &d);
    if (Length(d) > radiusA + radiusB) {
        return false;
    }
    return true;
}

bool HitCheck(const CHitSphere *sphere, const CHitCylinder *beam)
{
    Vec pos = sphere->m_pos;
    Vec beamPos = beam->m_pos;
    float radius = sphere->getRadius();
    float beamRadius = beam->getRadius();
    float width = beam->getLength();
    float range = radius + width;
    Mtx *mtx = sphere->getMtx(); /* not used */
    Mtx *beamMtx = beam->getMtx();
    Mtx m;

    PSVECSubtract(&pos, &beamPos, &pos);
    PSMTXTranspose(*beamMtx, m);
    PSMTXMultVec(m, &pos, &pos);
    pos.z -= 660.0f;
    if (pos.z > range) {
        return false;
    }
    pos.z = 0.0f;
    float dist = Length(pos); /* not used */
    if (Length(pos) > radius + beamRadius) {
        return false;
    }
    return true;
}

void HitCheckAll()
{
    int num = CHitObj::s_list.size();

    for (int i = 0; i < num; i++) {
        CHitObj *obj = CHitObj::s_list.at(i);
        if (obj->isEnable() == false) {
            continue;
        }
        obj->m_hit = HIT_NONE;
        int shape = obj->getShape();
        if (shape != CHitObj::SHAPE_SPHERE) {
            continue;
        }
        for (int j = 0; j < num; j++) {
            CHitObj *other = CHitObj::s_list.at(j);
            int otherShape = other->getShape();
            int otherType = other->getType();
            if (i == j) {
                continue;
            }
            if (otherType != 0) {
                continue;
            }
            if (otherShape != CHitObj::SHAPE_SPHERE) {
                continue;
            }
            if (HitCheck((CHitSphere *)obj, (CHitSphere *)other)) {
                obj->m_hit = HIT_SPHERE;
            }
        }
    }
    for (int i = 0; i < num; i++) {
        int hit = HIT_NONE; /* not used */
        CHitObj *obj = CHitObj::s_list.at(i);
        if (obj->isEnable() == false) {
            continue;
        }
        if (obj->getHit() != HIT_NONE) {
            continue;
        }
        obj->m_hit = HIT_NONE;
        int shape = obj->getShape();
        if (shape != CHitObj::SHAPE_SPHERE) {
            continue;
        }
        for (int j = 0; j < num; j++) {
            CHitObj *other = CHitObj::s_list.at(j);
            int otherShape = other->getShape();
            if (i == j) {
                continue;
            }
            if (otherShape == CHitObj::SHAPE_SPHERE) {
                continue;
            }
            if (HitCheck((CHitSphere *)obj, (CHitCylinder *)other)) {
                obj->m_hit = HIT_BEAM;
            }
        }
    }
}

} // namespace m628
