/* cart.cpp -- the motion of the players' carts. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/util.h"
#include "REL/m610DLL/cart.h"
#include "REL/m610DLL/colli_draw.h"
#include "REL/m610DLL/sound3d.h"

/* debug.cpp: a line in the game's space */

namespace m610 {

/* of a place from a plane; under 0 behind it */
static inline float GetDistance(const CPlane &plane, const Vec &pos)
{
    return VecDot(&plane.m_normal, &pos) + plane.m_d;
}

static inline void ScaleVec(const Vec *v, Vec *out, float scale)
{
    PSVECScale(v, out, scale);
}

#define HEIGHT 40.0f /* the lower points are over the ground */

CCart::CCart(CTriColli *colli, CPlayerInfo *info) : m_colli(colli), m_info(info), m_hit(HIT_PLAYER, this), m_spinLerp(0.0f, 0)
{
    Vec pos;
    setPos(VecSet(&pos, 0.0f, 0.0f, 0.0f));
    updateAxis();
    for (int i = 0; i < POINT_NUM - 1; i++) {
        for (int j = i + 1; j < POINT_NUM; j++) {
            m_spring.push_back(CSpring(&m_point[i], &m_point[j]));
        }
    }
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].m_mass = i < GROUND_NUM ? 10 : 1;
        m_point[i].m_invMass = 1.0f / (i < GROUND_NUM ? 10 : 1);
    }
    m_groundF[0] = false;
    m_groundF[1] = false;
    m_groundF[2] = false;
    m_groundF[3] = false;
    m_spinF = false;
    m_hit.setRadius(Meter(1.5f));
    m_spin = 1.0f;
    m_rumble = -1;
    m_rumbleOld = -1;
    int no = m_info->getNo();
    m_engineMuteF = false;
    m_engineSe = PlaySe(0x67A + no);
    m_unk1F8 = -1;
}

/* out of a sphere that does not move */
void CCart::push(const CSphere *sphere)
{
    CSphere other = *sphere;
    CVector3 old = m_hit.m_pos;
    CVector3 way;

    HitPushSphere(&other, &m_hit, 0.0f, 1.0f);
    PSVECSubtract(&m_hit.m_pos, &old, &way);
    way.y = 0.0f;
    float len = way.length();
    if (len > 10.0f) {
        way.normalize();
        way *= 10.0f;
    }
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].m_pos += way;
    }
}

/* a sphere against the capsule from a to b; way: how the sphere gets out of it */
bool HitCapsule(const Vec *a, const Vec *b, float radius, const Vec *center, float centerRadius, Vec *way)
{
    Vec dir;
    Vec near;
    Vec diff;

    PSVECSubtract(b, a, &dir);
    PSVECNormalize(&dir, &dir);
    float ta = VecDot(&dir, a);
    float tb = VecDot(&dir, b);
    float t = VecDot(&dir, center);
    if (t + centerRadius < ta) {
        return false;
    }
    if (t - centerRadius > tb) {
        return false;
    }
    PSVECScale(&dir, &near, t - ta);
    PSVECAdd(a, &near, &near);
    PSVECSubtract(center, &near, &diff);
    float len = VecMag(&diff);
    if (len > radius + centerRadius) {
        return false;
    }
    if (t >= ta && t <= tb && len != 0.0f) {
        PSVECScale(&diff, way, (radius + centerRadius - len) / len);
        return true;
    }
    if (len < radius) {
        float middle = 0.5f * (ta + tb);
        float to = t < middle ? ta - centerRadius : tb + centerRadius;
        PSVECScale(&dir, way, to - t);
        return true;
    }
    PSVECScale(&diff, &diff, radius / len);
    PSVECAdd(t < ta ? a : b, &diff, &near);
    Vec rest;
    PSVECSubtract(center, &near, &rest);
    float restLen = VecMag(&rest);
    if (restLen > centerRadius) {
        return false;
    }
    if (restLen != 0.0f) {
        PSVECScale(&rest, way, (centerRadius - restLen) / restLen);
    }
    return true;
}

void CCart::hitCapsule(const Vec *a, const Vec *b, float radius)
{
    CVector3 way;

    way.clear();
    if (HitCapsule(a, b, radius, &m_hit.m_pos, m_hit.radius(), &way)) {
        way.y = 0.0f;
        for (int i = 0; i < POINT_NUM; i++) {
            m_point[i].m_pos += way;
        }
        setRumble(CPlayerInfo::RUMBLE_MIDDLE);
        playSe(0x66E);
    }
}

void CCart::hit(CCart *other)
{
    CVector3 old = m_hit.m_pos;
    CVector3 otherOld = other->m_hit.m_pos;

    if (HitPushSphere(&m_hit, &other->m_hit, 0.5f, 1.0f)) {
        setRumble(CPlayerInfo::RUMBLE_MIDDLE);
        other->setRumble(CPlayerInfo::RUMBLE_MIDDLE);
        CVector3 way;
        PSVECSubtract(&m_hit.m_pos, &old, &way);
        CVector3 otherWay;
        PSVECSubtract(&other->m_hit.m_pos, &otherOld, &otherWay);
        for (int i = 0; i < POINT_NUM; i++) {
            m_point[i].m_pos += way;
            other->m_point[i].m_pos += otherWay;
        }
    }
}

void CCart::hitWall()
{
    std::vector<CTriHit> hits;
    CVector3 way;

    way.clear();
    m_colli->checkSphere(&m_hit.m_pos, &m_hit.m_pos, 0.8f * m_hit.radius(), &hits);
    int num = hits.size();
    for (int i = 0; i < num; i++) {
        CPlane &plane = hits[i].m_plane;
        float dist = GetDistance(plane, m_hit.m_pos);
        if (dist >= 0.0f) {
            continue;
        }
        Vec out;
        ScaleVec(&plane.m_normal, &out, -dist);
        PSVECAdd(&out, &way, &way);
    }
    way.y = 0.0f;
    way *= 0.98f;
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].m_pos += way;
    }
}

void CCart::resetHeight()
{
    m_point[0].m_pos.y = 0.0f;
    m_point[1].m_pos.y = 0.0f;
    m_point[2].m_pos.y = 0.0f;
    m_point[3].m_pos.y = 0.0f;
    m_point[4].m_pos.y = 130.0f;
    m_point[5].m_pos.y = 130.0f;
    m_point[6].m_pos.y = 130.0f;
    m_point[7].m_pos.y = 130.0f;
}

void CCart::setPos(const Vec &pos)
{
    float x = pos.x;
    float y = pos.y;
    float z = pos.z;

    y += HEIGHT;
    VecSet(&m_point[0].m_pos, -100.0f + x, y, -100.0f + z);
    VecSet(&m_point[1].m_pos, 100.0f + x, y, -100.0f + z);
    VecSet(&m_point[2].m_pos, -100.0f + x, y, 100.0f + z);
    VecSet(&m_point[3].m_pos, 100.0f + x, y, 100.0f + z);
    VecSet(&m_point[4].m_pos, -100.0f + x, 130.0f + y, -100.0f + z);
    VecSet(&m_point[5].m_pos, 100.0f + x, 130.0f + y, -100.0f + z);
    VecSet(&m_point[6].m_pos, -100.0f + x, 130.0f + y, 100.0f + z);
    VecSet(&m_point[7].m_pos, 100.0f + x, 130.0f + y, 100.0f + z);
    stop();
}

/* the half belongs to the second difference only (retail) */
void CCart::updateAxis()
{
    m_side = Add(Subtract(m_point[1].m_pos, m_point[0].m_pos), Scale(Subtract(m_point[3].m_pos, m_point[2].m_pos), 0.5f)).getNormal();
    m_up = Add(Subtract(m_point[4].m_pos, m_point[0].m_pos), Scale(Subtract(m_point[5].m_pos, m_point[1].m_pos), 0.5f)).getNormal();
    m_front = Add(Subtract(m_point[0].m_pos, m_point[2].m_pos), Scale(Subtract(m_point[1].m_pos, m_point[3].m_pos), 0.5f)).getNormal();
    m_hit.m_pos.x = (m_point[0].m_pos.x + m_point[3].m_pos.x) / 2.0f;
    m_hit.m_pos.y = (m_point[0].m_pos.y + m_point[3].m_pos.y) / 2.0f;
    m_hit.m_pos.z = (m_point[0].m_pos.z + m_point[3].m_pos.z) / 2.0f;
}

void CCart::unk89A4() {}

void CCart::move()
{
    if (isSpin()) {
        stop();
    }
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].move();
    }
}

/* not used */
void CCart::drawSpring()
{
    int num = m_spring.size();
    for (int i = 0; i < num; i++) {
        CSpring &spring = m_spring[i];
        CColliDraw::Cylinder(&spring.getA()->m_pos, &spring.getB()->m_pos, 5.0f, 0xCCCCFFFF);
    }
}

void CCart::setRumble(int type)
{
    m_rumble = type;
}

/* once for each new contact */
void CCart::updateRumble()
{
    if (m_rumbleOld < m_rumble && m_rumble >= 0) {
        m_info->rumble(m_rumble, 20);
    }
    m_rumbleOld = m_rumble;
    m_rumble = -1;
}

void CCart::update()
{
    updateRumble();
    for (int n = 10; n != 0; n--) {
        int num = m_spring.size();
        for (int i = 0; i < num; i++) {
            m_spring[i].update();
        }
    }
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].m_pos.y += -980.665 / (60.0 * 60.0);
    }
    /* no way to the side */
    for (int i = 0; i < GROUND_NUM; i++) {
        if (!m_groundF[i]) {
            CVector3 way = m_point[i].getMove();
            float side = VecDot(&way, &m_side);
            way = m_side * -side * 1.0f;
            way.y = 0.0f;
            m_point[i].push(way);
        }
    }
    updateAxis();
    int num = POINT_NUM;
    for (int i = 0; i < num; i++) {
        m_point[i].update();
    }
    hitFloor();
    if (isSpin()) {
        if (m_spin <= 0.1f) {
            setRumble(CPlayerInfo::RUMBLE_HEAVY);
        }
        if (m_spinLerp.m_count > m_spinLerp.m_n) {
            m_spin += 1.0f / SecToFrame(0.9f);
            if (m_spin >= 1.0f) {
                m_spin = 1.0f;
                m_spinF = false;
            }
        } else {
            m_spin = m_spinLerp.update();
        }
    }
}

/* returns the number of the planes that a point touches; way: how it gets out of them */
int CCart::checkFloor(const Vec *from, const Vec *to, Vec *way)
{
    std::vector<CTriHit> hits;

    way->x = 0.0f;
    way->y = 0.0f;
    way->z = 0.0f;
    m_colli->checkSphere(from, to, HEIGHT, &hits);
    int num = hits.size();
    for (int i = 0; i < num; i++) {
        CPlane &plane = hits[i].m_plane;
        float dist = GetDistance(plane, *to);
        if (dist >= 0.0f) {
            continue;
        }
        Vec out;
        ScaleVec(&plane.m_normal, &out, -dist);
        PSVECAdd(&out, way, way);
    }
    return num;
}

/* the points stay on the floor, and the middles of the front and of the back outside of its walls */
void CCart::hitFloor()
{
    CVector3 way;

    hitWall();
    for (int i = 0; i < GROUND_NUM; i++) {
        int num = checkFloor(&m_point[i].getPrev(), &m_point[i].m_pos, &way);
        PSVECAdd(&way, &m_point[i].m_pos, &m_point[i].m_pos);
        m_point[i].m_pos.y = HEIGHT;
        if (num != 0) {
            playSe(0x66A);
        }
    }
    CVector3 front = (m_point[0].m_pos + m_point[1].m_pos) * 0.5f;
    checkFloor(&front, &front, &way);
    m_point[0].m_pos += way;
    m_point[1].m_pos += way;
    CVector3 back = (m_point[2].m_pos + m_point[3].m_pos) * 0.5f;
    checkFloor(&back, &back, &way);
    m_point[2].m_pos += way;
    m_point[3].m_pos += way;
}

/* gives the point that speed in the direction, on the ground */
void CCart::SetSpeed(CMassPoint &point, const CVector3 &dir, float speed)
{
    CVector3 move = point.getMove();
    float old = VecDot(&dir, &move);
    CVector3 way = dir * (speed - old);
    way.y = 0.0f;
    point.push(way);
}

void CCart::addLeftSpeed(float speed)
{
    if (isSpin()) {
        return;
    }
    if (!m_groundF[0]) {
        SetSpeed(m_point[0], m_front, speed);
    }
    if (!m_groundF[2]) {
        SetSpeed(m_point[2], m_front, speed);
    }
}

void CCart::addRightSpeed(float speed)
{
    if (isSpin()) {
        return;
    }
    if (!m_groundF[1]) {
        SetSpeed(m_point[1], m_front, speed);
    }
    if (!m_groundF[3]) {
        SetSpeed(m_point[3], m_front, speed);
    }
}

void CCart::stop()
{
    for (int i = 0; i < POINT_NUM; i++) {
        m_point[i].stop();
    }
}

void CCart::damp(float rate)
{
    for (int i = 0; i < GROUND_NUM; i++) {
        m_point[i].damp(rate);
    }
}

void CCart::playFallSe()
{
    playSe(0x676);
}

/* se: the first player's sound effect. Retail compares with the status of a paused one, so a sound that still plays
 * starts again */
void CCart::playSe(int se)
{
    int status = HuAudFXStatusGet(m_seList[se]);

    if (status != MSM_SE_PAUSEIN) {
        Vec pos;
        getPos(&pos);
        m_seList[se] = PlaySound3D(1, se + m_info->getNo(), &pos);
    }
}

void CCart::setEngine(float pitch)
{
    if (m_engineMuteF != false) {
        m_engineMuteF = false;
    }
    HuAudFXVolSet(m_engineSe, 127);
    HuAudFXPitchSet(m_engineSe, 8191.0f * pitch);
}

void CCart::stopEngine()
{
    if (m_engineMuteF != true) {
        m_engineMuteF = true;
        HuAudFXVolSet(m_engineSe, 0);
    }
}

/* the bounce of a flat cart that rises: t 0 to 1 */
void GetSwing(float t, float *width, float *height)
{
    float angle = 9.0f * ((float)M_PI * (t * t));
    float swing = (1.0f - t) * sin(angle);

    if (angle < (float)M_PI) {
        swing *= 2.0f;
    }
    *height = t + 1.4f * swing;
    *width = 1.0f + 0.3f * (1.0f - *height);
    if (*height > 1.0f) {
        *height -= 1.0f;
        *height *= 2.0f / 3.0f;
        *height += 1.0f;
    }
}

void CCart::getMtx(Mtx mtx)
{
    const CVector3 &base = m_point[0].getPos();
    const CVector3 &upper = m_point[4].getPos();
    const CVector3 &rear = m_point[2].getPos();
    CVector3 up = upper - base;
    CVector3 back = rear - base;
    Vec pos;

    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    C_MTXLookAt(mtx, &pos, &up, &back);
    PSMTXTranspose(mtx, mtx);
    getPos(&pos);
    MtxTransApply(mtx, pos);
    if (isSpin()) {
        float width;
        float height;
        if (m_spinLerp.m_count > m_spinLerp.m_n) {
            GetSwing(m_spin, &width, &height);
        } else {
            width = 1.0f;
            height = m_spin;
        }
        if (width < 0.05f) {
            width = 0.05f;
        }
        if (height < 0.05f) {
            height = 0.05f;
        }
        Mtx scale;
        PSMTXScale(scale, width, height, width);
        PSMTXConcat(mtx, scale, mtx);
    }
}

static inline void CopyVec(Vec *out, const Vec &v)
{
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

/* on the ground */
void CCart::getPos(Vec *pos)
{
    CopyVec(pos, Scale(Add(m_point[0].getPos(), m_point[3].getPos()), 0.5f));
    pos->y -= HEIGHT;
}

} // namespace m610
