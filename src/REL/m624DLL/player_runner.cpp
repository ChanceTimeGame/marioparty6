#include "REL/m624DLL/param.h"
#include "REL/m624DLL/minigame.h"
#include "REL/m624DLL/player.h"
#include "REL/m624DLL/angle.h"
#include "REL/m624DLL/map.h"
#include "REL/m624DLL/sound3d.h"

namespace m624 {

static inline float Sqr(const float &x)
{
    return x * x;
}

template <class T>
static inline T Clamp(T x, T min, T max)
{
    if (x < min) {
        return min;
    } else if (x > max) {
        return max;
    } else {
        return x;
    }
}

static inline Vec *Normalize(Vec *v)
{
    PSVECNormalize(v, v);
    return v;
}

static inline void Scale(Vec *src, Vec *dst, float scale)
{
    PSVECScale(src, dst, scale);
}

static inline float Mag(Vec *v)
{
    return PSVECMag(v);
}

CPlayerRunner::CPlayerRunner(int no, const Vec *pos)
    : CPlayerBase(no), m_fallF(false), m_finishF(false), m_winF(false), m_startPos(*pos), m_pos(*pos), m_scale(-1.0f),
      m_colObj(NULL), m_colRot(-1.0f), m_wait(0),
      m_input(m_padNo >= 0 ? (CInput *)new CInputPad(this) : (CInput *)new CInputCom(this)), m_touchF(false)
{
    MGACTOR_PARAM param = { 0.0f, 0.0f, 0, 0, NarrowHook, 0, 0, NULL };
    param.height = CharModelHeightGet(m_charNo);
    param.radius = 42.0f;
    param.param = no;
    m_mgPlayer = MgPlayerCreate(no, &param, 8, 1, 0x23, NULL);
    MgPlayerAttrSet(m_mgPlayer, 1);
    MgPlayerDespawn(m_mgPlayer);
    createMotion();
    HU3D_MODELID id = m_mgPlayer->actor->mdlId;
    Hu3DModelLayerSet(id, 4);
    setVisible(false);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    MgActorPosSet(m_mgPlayer->actor, &m_startPos);
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    MgActorRotYSet(m_mgPlayer->actor, m_rot.y);
}

CPlayerRunner::~CPlayerRunner()
{
    MgActorKill(m_mgPlayer->actor);
}

int CPlayerRunner::CountGrounded()
{
    CPlayerBase *player = list.begin();
    CLinkNode *end = list.end();
    int num = 0;
    while (player != end) {
        if (player->getGroup() < 2) {
            CPlayerRunner *runner = static_cast<CPlayerRunner *>(player);
            if (runner->isGrounded()) {
                num++;
            }
        }
        player = player->next();
    }
    return num;
}

void CPlayerRunner::updateInput()
{
    m_input->update();
}

void CPlayerRunner::ready()
{
    m_fallF = false;
    MgPlayerSpawn(m_mgPlayer, &m_startPos);
    MgPlayerVibrateCreate(m_mgPlayer);
    MgPlayerComStkOn(m_mgPlayer);
    setVisible(true);
    shadowOn();
    CMapMan::getInstance()->openDoor();
    setProc(&CPlayerRunner::procEnter);
}

void CPlayerRunner::procEnter()
{
    Vec pos = m_startPos;
    pos.z += 400.0f;
    if (MgPlayerVecChase(m_mgPlayer, &pos, PerSec(Meter(2.3)), 10.0f)) {
        setProc(&CPlayerBase::main);
    }
}

void CPlayerRunner::go()
{
    MgPlayerComStkOff(m_mgPlayer);
    setProc(&CPlayerRunner::procRun);
}

void CPlayerRunner::procRun()
{
    if (m_finishF) {
        startWait();
    } else {
        limitPos();
        updateColMask();
        updateShadow();
        if (checkFall()) {
            return;
        }
        if (checkGoal()) {
            return;
        }
    }
}

void CPlayerRunner::limitPos()
{
    Vec pos;
    MgActorPosGet(m_mgPlayer->actor, &pos);
    float min = -860.0f;
    if (pos.z < min) {
        pos.z = min;
        MgActorPosSetRaw(m_mgPlayer->actor, &pos);
    }
}

/* the second collision map, the gears, counts only in front of the door */
void CPlayerRunner::updateColMask()
{
    Vec pos;
    MgActorPosGet(m_mgPlayer->actor, &pos);
    int mask = 1;
    if (pos.z > Meter(-6.5)) {
        mask |= 2;
    }
    MgActorColMaskSet(m_mgPlayer->actor, mask);
}

/* below the edge of a gear the runner is squashed (only character 6 changes size), then falls */
bool CPlayerRunner::checkFall()
{
    static const Vec s_axis[2] = { { -163.86f, 215.07f, -12.11f }, { 136.7f, 252.7f, 5.27f } };
    Vec pos;
    MgActorPosGet(m_mgPlayer->actor, &pos);
    for (int i = 0; i < 2; i++) {
        const Vec *axis = &s_axis[i];
        if (pos.y >= axis->y) {
            continue;
        }
        if (sqrt(Sqr(pos.x - axis->x) + Sqr(pos.z - axis->z)) > Meter(1)) {
            continue;
        }
        float y = axis->y - pos.y;
        float height = 2.0 * CharModelHeightGet(m_charNo);
        float scale = Clamp<double>(1.0 - y / height, 0.0, 1.0);
        m_scale = m_charNo == 6 ? scale : -1.0f;
        if (scale <= 0.0f) {
            m_scale = 1.0f;
            draw();
            m_scale = -1.0f;
            setVisible(false);
            startFall();
            return true;
        }
    }
    if (pos.y < -300.0f) {
        startFall();
        return true;
    }
    return false;
}

bool CPlayerRunner::checkGoal()
{
    u32 code = 0;
    if (!MgActorColCodeGet(m_mgPlayer->actor, &code)) {
        return false;
    }
    if (code & 2) {
        if (s_winnerNum < 1) {
            CMinigameCore::AddWinner(m_playerNo);
            m_winF = true;
            s_winnerNum++;
            startGoal();
        } else {
            startWait();
        }
        return true;
    }
    return false;
}

void CPlayerRunner::knock()
{
    Vec center = { 701.0f, 0.0f, 87.0f };
    Vec dir;
    PSVECSubtract(&m_fallPos, &center, &dir);
    float angle = Clamp<double>(atan2(dir.x, dir.z), DEG_TO_RAD(-40.0), DEG_TO_RAD(-10.0));
    SetVec(&dir, sin(angle), 1.0, cos(angle));
    Scale(Normalize(&dir), &m_vel, PerSec(Meter(48)));
    m_rot.y = RAD_TO_DEG(M_PI + atan2(m_vel.x, m_vel.z));
    startFall();
    vibrate(1);
}

void CPlayerRunner::startFall()
{
    SetVec(&m_fallPos, m_pos.x, 0.0, m_pos.z);
    m_input->reset();
    m_fallF = true;
    MgPlayerDespawn(m_mgPlayer);
    MgPlayerVibrateKill(m_mgPlayer);
    setMotion(0, true);
    setProc(&CPlayerRunner::procFall);
}

void CPlayerRunner::procFall()
{
    m_rot.x -= PerSec(60.0);
    bool underF = m_pos.y < -2000.0f;
    Vec dir;
    SetVec(&dir, m_pos.x - m_fallPos.x, 0.0, m_pos.z - m_fallPos.z);
    bool farF = Mag(&dir) > 3000.0f;
    if (underF || farF) {
        setVisible(false);
        CharModelVoiceFlagSet(m_charNo, FALSE);
        if (underF) {
            vibrate(2);
        }
        int wait = SecToFrame(2);
        m_wait = wait;
        setProc(&CPlayerRunner::procRespawn);
    }
}

void CPlayerRunner::procRespawn()
{
    if (!m_finishF) {
        bool done = false; /* not used */
        if (m_wait > 0 && --m_wait == 0) {
            done = true;
        }
        if (m_wait <= 0 && CMapMan::getInstance()->openDoor()) {
            m_fallF = false;
            MgPlayerSpawn(m_mgPlayer, &m_startPos);
            MgPlayerVibrateCreate(m_mgPlayer);
            MgPlayerPosSet(m_mgPlayer, &m_startPos);
            MgActorVelYSet(m_mgPlayer->actor, 0.0f);
            MgPlayerComStkOn(m_mgPlayer);
            setVisible(true);
            shadowOn();
            setProc(&CPlayerRunner::procReturn);
        }
    }
}

void CPlayerRunner::procReturn()
{
    float dist = 400.0f;
    float speed = PerSec(Meter(2.3));
    Vec pos = m_startPos;
    pos.z += dist;
    m_pos.z += speed;
    MgActorPosSetRaw(m_mgPlayer->actor, &m_pos);
    if (MgPlayerVecChase(m_mgPlayer, &pos, speed, 10.0f) || m_pos.z > pos.z) {
        MgPlayerComStkOff(m_mgPlayer);
        if (!m_finishF) {
            setProc(&CPlayerRunner::procRun);
        } else {
            startWait();
        }
        CharModelVoiceFlagSet(m_charNo, TRUE);
    }
}

void CPlayerRunner::finish()
{
    MgPlayerAttrSet(m_mgPlayer, 1);
    m_finishF = true;
}

void CPlayerRunner::startGoal()
{
    MgPlayerComStkOn(m_mgPlayer);
    setProc(&CPlayerRunner::procGoal);
}

void CPlayerRunner::procGoal()
{
    MGACTOR *actor = m_mgPlayer->actor;
    Vec pos;
    MgActorPosGet(actor, &pos);
    if (pos.y < m_startPos.y) {
        pos.y = m_startPos.y;
        MgActorPosSet(actor, &pos);
        actor->colGroundAttr |= 2;
    }
    Vec goal;
    SetVec(&goal, Meter(8.0), m_startPos.y, m_startPos.z + Meter(4.0f));
    if (MgPlayerVecChase(m_mgPlayer, &goal, PerSec(Meter(2.0)), 10.0f)) {
        startWait();
    }
}

void CPlayerRunner::startWait()
{
    MgPlayerAttrSet(m_mgPlayer, 1);
    setProc(&CPlayerRunner::procWait);
}

/* turns to the camera */
void CPlayerRunner::procWait()
{
    Vec cameraPos;
    Vec dummy;
    Hu3DCameraPosGet(1, &cameraPos, &dummy, &dummy);
    Vec *pos = &m_mgPlayer->actor->pos;
    float angle = RAD_TO_DEG(atan2(cameraPos.x - pos->x, cameraPos.z - pos->z));
    float rotY;
    MgActorRotYGet(m_mgPlayer->actor, &rotY);
    CAngle rot(0.0f, 360.0f, rotY);
    MgActorRotYSet(m_mgPlayer->actor, rot.approach(angle, 0.2));
}

void CPlayerRunner::result()
{
    setMotion(m_winF ? 1 : 2, false);
    setProc(&CPlayerBase::main);
}

void CPlayerRunner::draw()
{
    HU3D_MODELID id = m_mgPlayer->actor->mdlId;
    if (!m_fallF) {
        Vec oldPos = m_pos;
        MgActorPosGet(m_mgPlayer->actor, &m_pos);
        PSVECSubtract(&m_pos, &oldPos, &m_vel);
        updateColRot();
        MgActorRotYGet(m_mgPlayer->actor, &m_rot.y);
        m_rot.x = 0.0f;
        m_rot.z = 0.0f;
        m_motion = -1;
        if (m_scale >= 0.0f) {
            Hu3DModelScaleSet((int)id, m_scale, m_scale, m_scale);
        }
        SetVoicePan(1, m_charNo, &m_pos);
    } else {
        PSVECAdd(&m_vel, &m_pos, &m_pos);
        m_vel.y -= s_gravity;
        Hu3DModelPosSetV((int)id, &m_pos);
        SetVoicePan(1, m_charNo, &m_pos);
        Hu3DModelRotSetV((int)id, &m_rot);
    }
}

void CPlayerRunner::setVisible(bool visible)
{
    if (visible) {
        CharModelAttrReset(m_charNo, HU3D_ATTR_DISPOFF);
    } else {
        CharModelAttrSet(m_charNo, HU3D_ATTR_DISPOFF);
    }
}

void CPlayerRunner::shock()
{
    if (isGrounded()) {
        vibrate(0);
    }
}

bool CPlayerRunner::isGrounded()
{
    if (m_fallF) {
        return false;
    }
    u32 code = 0;
    MgActorColCodeGet(m_mgPlayer->actor, &code);
    return (bool)((code & 0x407F) != 0);
}

void CPlayerRunner::shadowOn()
{
    Hu3DModelShadowSet(getModel());
}

void CPlayerRunner::shadowOff()
{
    Hu3DModelShadowReset(getModel());
}

/* no shadow in the air when there is a floor above or below the runner */
void CPlayerRunner::updateShadow()
{
    Vec *pos = &m_mgPlayer->actor->pos;
    if (pos->y < 0.0f) {
        shadowOff();
        return;
    }
    if (isGrounded()) {
        shadowOn();
        return;
    }
    for (int i = 0; i < 3; i++) {
        float z = Meter(0.8 * (i - 1));
        Vec top;
        Vec bottom;
        MGACTOR_COLMAP_POLY poly;
        SetVec(&top, pos->x, pos->y + Meter(30.0f), pos->z + z);
        SetVec(&bottom, pos->x, pos->y, pos->z + z);
        if (MgActorColMapPolyGet(&top, &bottom, 3, &poly)) {
            shadowOff();
            return;
        }
    }
    shadowOn();
}

/* a runner touched the other runner (type 0) or an obstacle (type 1) */
int CPlayerRunner::NarrowHook(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    CPlayerRunner *player = static_cast<CPlayerRunner *>(Find(a->paramB));
    if (!player) {
        return 0;
    }
    if (b->type == 0) {
        CPlayerRunner *other = static_cast<CPlayerRunner *>(Find(b->paramB));
        player->m_touchPos.x = other->m_pos.x;
        player->m_touchPos.y = other->m_pos.y;
        player->m_touchPos.z = other->m_pos.z;
        player->m_touchF = true;
        return 1;
    }
    if (b->type != 1) {
        return 0;
    }
    player->knock();
    PlaySound3D(1, 0x702, &player->m_pos);
    return 1;
}

/* turns the runner with the gear he stands on */
void CPlayerRunner::updateColRot()
{
    HSF_OBJECT *obj = m_mgPlayer->actor->colObj;
    if (obj && obj == m_colObj) {
        float rot = obj->mesh.curr.rot.y;
        CAngle angle(0.0f, 360.0f, 0.0f);
        if (m_colRot >= 0.0f) {
            float diff = angle.diff(m_colRot, rot);
            float rotY;
            MgActorRotYGet(m_mgPlayer->actor, &rotY);
            MgActorRotYSet(m_mgPlayer->actor, rotY += diff);
        }
        m_colObj = obj;
        m_colRot = angle.wrap(rot);
    } else {
        m_colObj = obj;
        m_colRot = -1.0f;
    }
}

void CPlayerRunner::createMotion()
{
    m_motion_id.clear();
    addMotion(0x930022);
    addMotion(0x930006);
    addMotion(0x930028);
#line 611
    assert(m_motion_id.size() == NUMBEROF_MOTION);
    CharMotionDataClose(m_charNo);
}

float CAngle::diff(float a, float b)
{
    float d = wrap(b) - wrap(a);
    float dist = d < 0.0f ? -d : d;
    return dist < m_range / 2.0f ? d : (m_range - dist) * (d < 0.0f ? 1 : -1);
}

float CAngle::approach(float value, double rate)
{
    return m_value = wrap(m_value + rate * diff(value));
}

float CAngle::wrap(float value)
{
    if (value < m_min) {
        return m_max - (float)fmod(m_min - value, m_range);
    }
    if (value >= m_max) {
        return m_min + (float)fmod(value - m_max, m_range);
    }
    return value;
}

template <class T>
static inline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T>
static inline T Max(T a, T b)
{
    return a > b ? a : b;
}

CAngle::CAngle(float a, float b, float value)
{
    m_min = Min(a, b);
    m_max = Max(a, b);
    m_range = m_max - m_min;
    m_value = wrap(value);
}

float CAngle::diff(float value)
{
    return diff(m_value, value);
}

} // namespace m624
