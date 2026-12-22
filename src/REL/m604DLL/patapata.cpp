/* patapata.cpp -- CPatapataSet and CPatapata: the flyers and the items in the four players' columns. */
#include "REL/m604DLL/patapata.h"
#include "REL/m604DLL/camera_obj.h"
#include "REL/m604DLL/player.h"
#include "REL/m604DLL/vec.h"

extern "C" {
#include "game/frand.h"
}

namespace m604 {

static const s16 s_camBit[4] = { 1, 2, 4, 8 };
static const int s_stateTbl[4] = { CPatapata::STATE_HOVER_R, CPatapata::STATE_HOVER_L, CPatapata::STATE_MOVE_L, CPatapata::STATE_MOVE_R };

#define ABS(x) (((x) < 0) ? -(x) : (x))

inline void AddVec(Vec *v, const Vec &a)
{
    PSVECAdd(v, &a, v);
}

/* where the segments ab and cd cross in the xy plane: 1 and the point in out, 0 when they are parallel, -1 when
 * their boxes are apart, -2 when the lines cross outside the segments */
int CrossSegment(const Vec *a, const Vec *b, const Vec *c, const Vec *d, Vec *out)
{
    Vec ab, cd, ca, ac;

    if (a->x >= b->x) {
        if ((a->x < c->x && a->x < d->x) || (b->x > c->x && b->x > d->x)) {
            return -1;
        }
    } else {
        if ((b->x < c->x && b->x < d->x) || (a->x > c->x && a->x > d->x)) {
            return -1;
        }
    }
    if (a->y >= b->y) {
        if ((a->y < c->y && a->y < d->y) || (b->y > c->y && b->y > d->y)) {
            return -1;
        }
    } else {
        if ((b->y < c->y && b->y < d->y) || (a->y > c->y && a->y > d->y)) {
            return -1;
        }
    }
    PSVECSubtract(b, a, &ab);
    PSVECSubtract(d, c, &cd);
    PSVECSubtract(a, c, &ca);
    PSVECSubtract(c, a, &ac);
    double den1 = cd.x * ab.y - cd.y * ab.x;
    double den2 = ab.x * cd.y - ab.y * cd.x;
    if (fabs(den1) < 1e-7) {
        return 0;
    }
    if (fabs(den2) < 1e-7) {
        return 0;
    }
    double t1 = (cd.x * ac.y - cd.y * ac.x) / den1;
    double t2 = (ab.x * ca.y - ab.y * ca.x) / den2;
    if (t1 < 0.0 || t1 > 1.0 || t2 < 0.0 || t2 > 1.0) {
        return -2;
    }
    out->x = c->x + cd.x * t2;
    out->y = c->y + cd.y * t2;
    return 1;
}







































CPatapataSet::CPatapataSet() : m_mot_id(), m_proc(&CPatapataSet::procIntro), m_model(0x3F0000U), m_itemModel(0), m_finish(false)
{
    static const unsigned int s_itemModel[2] = { 0x3F002D, 0x3F0016 };
    int night = GWMgTimeGet();

    m_itemModel.reset(new CModel(s_itemModel[night]));
    m_model.setAttr(HU3D_ATTR_DISPOFF);
    m_model.resetShadow();
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    addMotion(0x3F0001);
    addMotion(0x3F0002);
    assert(m_mot_id.size() == NUMBEROF_MOTION);
    m_itemModel->setAttr(HU3D_ATTR_DISPOFF);

    float range = 100.0f;
    if (night == 1) {
        range = 150.0f;
    }
    int step = 3;
    int next = 3;
    int prevState = 0;
    float prevSpeed = 0.0f;
    float prevX = 0.0f;
    for (int i = 0; i < NUMBEROF_ROW; i++) {
        int state = 0;
        int type = CPatapata::TYPE_PATAPATA;
        float speed = 0.0f;
        Vec pos;
        Vec rot;
        SetVec(&pos, 0.0f, 0.0f, 0.0f);
        SetVec(&rot, 0.0f, 0.0f, 0.0f);
        if (i % next == 0 && i != 0) {
            if (night == 0) {
                state = CPatapata::STATE_ITEM_C;
            } else {
                state = CPatapata::STATE_ITEM_L + (frand() & 1);
            }
            step++;
            if (night == 0) {
                next += step;
            } else {
                next += 4;
            }
        } else if (((i >> 2) & 1) == 0) {
            state = s_stateTbl[i & 3];
        } else {
            state = ABS(frand() & 3);
        }
        switch (state) {
            case CPatapata::STATE_HOVER_L:
            case CPatapata::STATE_MOVE_R:
                if (state == CPatapata::STATE_HOVER_L) {
                    if (night == 0) {
                        if (prevState != CPatapata::STATE_HOVER_L) {
                            pos.x = -range * (1.0f - 0.25f * (frand() & 2));
                        } else if (prevX != -range) {
                            pos.x = -range;
                        } else {
                            pos.x = 0.5f * -range;
                        }
                    } else {
                        pos.x = -range * (1.0f - 0.25f * (frand() & 3));
                    }
                } else {
                    pos.x = range * ((1.0f / 32768) * ((frand() & 0xFFFF) - 32768.0f));
                    if (prevState != CPatapata::STATE_MOVE_L && prevState != CPatapata::STATE_MOVE_R) {
                        if (night == 0) {
                            speed = 160.0f / 60.0f;
                        } else {
                            speed = 40.0f / 60.0f;
                        }
                    } else {
                        if (night == 0) {
                            speed = 160.0f / 60.0f;
                        } else if (40.0f / 60.0f != ABS(prevSpeed)) {
                            speed = 40.0f / 60.0f;
                        } else {
                            speed = 160.0f / 60.0f;
                        }
                    }
                }
                rot.y = 90.0f;
                break;
            case CPatapata::STATE_HOVER_R:
            case CPatapata::STATE_MOVE_L:
                if (state == CPatapata::STATE_HOVER_R) {
                    if (night == 0) {
                        if (prevState != CPatapata::STATE_HOVER_R) {
                            pos.x = range * (1.0f - 0.25f * (frand() & 2));
                        } else if (prevX != range) {
                            pos.x = range;
                        } else {
                            pos.x = 0.5f * range;
                        }
                    } else {
                        pos.x = range * (1.0f - 0.25f * (frand() & 3));
                    }
                } else {
                    pos.x = range * ((1.0f / 32768) * ((frand() & 0xFFFF) - 32768.0f));
                    if (prevState != CPatapata::STATE_MOVE_L && prevState != CPatapata::STATE_MOVE_R) {
                        if (night == 0) {
                            speed = -160.0f / 60.0f;
                        } else {
                            speed = -40.0f / 60.0f;
                        }
                    } else {
                        if (night == 0) {
                            speed = -160.0f / 60.0f;
                        } else if (40.0f / 60.0f != ABS(prevSpeed)) {
                            speed = -40.0f / 60.0f;
                        } else {
                            speed = -160.0f / 60.0f;
                        }
                    }
                }
                rot.y = -90.0f;
                break;
            case CPatapata::STATE_ITEM_L:
                pos.x = -200.0f;
                break;
            case CPatapata::STATE_ITEM_R:
                pos.x = 200.0f;
                break;
            case CPatapata::STATE_ITEM_C:
                pos.x = 0.0f;
                break;
        }
        pos.y = 300.0f + 4.0f * (i * 100);
        if (state >= CPatapata::STATE_ITEM_L && state < CPatapata::STATE_ITEM_C + 1) {
            type = CPatapata::TYPE_ITEM;
        } else {
            type = CPatapata::TYPE_PATAPATA;
        }
        for (int j = 0; j < 4; j++) {
            CPatapata::Row *row = &m_data[j][i];
            row->type = type;
            row->state = row->baseState = state;
            SetVec(&row->pos, SetVec(&row->basePos, pos));
            SetVec(&row->rot, SetVec(&row->baseRot, rot));
            row->hit = false;
            row->used = false;
            row->speed = speed;
        }
        prevX = pos.x;
        prevState = state;
        prevSpeed = speed;
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            new CPatapata(m_model, i, CPatapata::TYPE_PATAPATA);
        }
        for (int j = 0; j < 2; j++) {
            new CPatapata(*m_itemModel, i, CPatapata::TYPE_ITEM);
        }
        m_row[i] = 0;
    }
}

CPatapataSet::~CPatapataSet()
{
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    CPatapata *p = set->begin();
    CLinkNode *end = set->end();
    while (p != end) {
        delete p;
        p = p->next();
    }
}

void CPatapataSet::addMotion(unsigned int dataNum)
{
    HU3D_MODELID id = m_model.id();
    s16 motion = Hu3DJointMotion(id, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    m_mot_id.push_back(motion);
}

void CPatapataSet::on_new_mode(int mode)
{
    switch (mode) {
        case 0:
            setProc(&CPatapataSet::procIntro);
            break;
        case 1:
            setProc(&CPatapataSet::procStart);
            break;
        case 2:
            break;
        case 3:
            setProc(&CPatapataSet::procFinish);
            break;
        case 4:
            break;
    }
}

void CPatapataSet::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    set->exec(&CPatapata::update);
    if (m_finish != true) {
        updateRow();
    }
}

void CPatapataSet::procIntro()
{
    m_execFlags &= ~1;
}

void CPatapataSet::procStart()
{
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    CPatapata *p = set->begin();
    CLinkNode *end = set->end();
    for (; p != end; p = p->next()) {
        p->fly();
    }
    m_execFlags &= ~2;
    setProc(&CPatapataSet::procPlay);
}

void CPatapataSet::procPlay() {}

void CPatapataSet::procFinish()
{
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    CPatapata *p = set->begin();
    CLinkNode *end = set->end();
    for (; p != end; p = p->next()) {
        p->leave();
    }
    m_finish = true;
    m_execFlags &= ~8;
}

/* gives the rows near each camera to that player's idle objects */
void CPatapataSet::updateRow()
{
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    CPatapata *p = set->begin();
    CPatapata *begin = set->begin();
    CLinkNode *end = set->end();
    CCameraObj *camera = CCameraObj::getInstance();
    for (int i = 0; i < 4; i++) {
        Vec pos = camera->getPos(i);
        m_row[i] = (300.0f + pos.y) / 400.0f;
        if (m_row[i] > NUMBEROF_ROW - 1) {
            m_row[i] = NUMBEROF_ROW - 1;
        }
        for (int j = 0; j < 4; j++) {
            int no = m_row[i] - j;
            if (no < 0) {
                no = 0;
            }
            CPatapata::Row *row = &m_data[i][no];
            if (row->used == true) {
                continue;
            }
            for (p = begin; p != end; p = p->next()) {
                int playerNo = p->getPlayerNo();
                if (playerNo != i) {
                    continue;
                }
                bool active = p->isActive();
                if (active != true && row->type == p->getType()) {
                    CPatapata::Row data;
                    data.state = row->state;
                    data.baseState = row->baseState;
                    SetVec(&data.pos, row->pos);
                    SetVec(&data.basePos, row->basePos);
                    SetVec(&data.rot, row->rot);
                    SetVec(&data.baseRot, row->baseRot);
                    data.speed = row->speed;
                    data.hit = row->hit;
                    p->setRow(no, &data);
                    row->used = true;
                    break;
                }
            }
        }
    }
}

/* what of playerNo's the segment from-to meets: its type, the row and the point, or -1. kind 0 is a real hit, 1
 * only looks ahead */
int CPatapataSet::checkHit(int kind, int playerNo, int *row, const Vec *from, const Vec *to, Vec *hitPos)
{
    ASet<CPatapata> *set = ASet<CPatapata>::instance();
    CPatapata *p = set->begin();
    CLinkNode *end = set->end();
    *row = -1;
    for (; p != end; p = p->next()) {
        if (playerNo != p->getPlayerNo() || p->isActive() == false) {
            continue;
        }
        if (p->getType() == CPatapata::TYPE_PATAPATA) {
            float size = 60.000004f;
            if (kind == 1) {
                size = 50.0f;
            }
            Vec b = *to;
            Vec pos = p->getHitPos();
            Vec left = pos;
            left.x += -size;
            Vec right = pos;
            right.x += size;
            Vec bodyPos = p->getBodyPos();
            Vec a = *from;
            if (CrossSegment(&a, &b, &left, &right, hitPos) == 1) {
                hitPos->x = b.x;
                if (kind == 0) {
                    p->hit();
                }
                *row = p->getRow();
                int state = p->getState();
                if (state == CPatapata::STATE_MOVE_R || state == CPatapata::STATE_MOVE_L) {
                    float speed = p->m_speed;
                    hitPos->x += speed;
                }
                return CPatapata::TYPE_PATAPATA;
            }
            p->m_hit = false;
        } else {
            Vec b = *to;
            Vec pos = p->getHitPos();
            Vec left = pos;
            left.x += -300.0f;
            Vec right = pos;
            right.x += 300.0f;
            Vec a = *from;
            if (CrossSegment(&a, &b, &left, &right, hitPos) == 1) {
                hitPos->x = b.x;
                if (p->isHit() == false) {
                    p->hit();
                    if (kind == 0) {
                        p->m_hit = true;
                    }
                }
                *row = p->getRow();
                return CPatapata::TYPE_ITEM;
            }
            p->m_hit = false;
        }
    }
    return -1;
}

void CPatapataSet::setRow(int playerNo, int row, const CPatapata::Row &data, bool used)
{
    CPatapata::Row *dst = &m_data[playerNo][row];
    dst->state = data.state;
    dst->baseState = data.baseState;
    SetVec(&dst->pos, data.pos);
    SetVec(&dst->basePos, data.basePos);
    SetVec(&dst->rot, data.rot);
    SetVec(&dst->baseRot, data.rot);
    SetVec(&dst->baseRot, data.baseRot);
    dst->speed = data.speed;
    dst->hit = data.hit;
    dst->used = used;
}

CPatapata::CPatapata(const CModel &model, int playerNo, int type)
    : m_model(0), m_motion(-1), m_unk44(-1), m_type(type), m_unk4C(0), m_time(0.0f), m_playerNo(playerNo), m_active(false),
      m_state(-1), m_row(-1), m_hit(false), m_motionOn(false), m_frame(0), m_eff(0)
{
    if (m_type == TYPE_PATAPATA) {
        m_model.reset(new CModel(0x3F0000U));
    } else {
        m_model.reset(new CModel(model));
    }
    insertBack(ASet<CPatapata>::instance());
    SetVec(&m_pos, 0.0f, 0.0f, 0.0f);
    SetVec(&m_rot, 0.0f, 0.0f, 0.0f);
    m_speed = 0.0f;
    m_model->setCamera(s_camBit[playerNo]);
    m_model->setAttr(HU3D_ATTR_DISPOFF);
    m_model->setLayer(3);
    m_model->resetShadow();
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    SetVec(&m_basePos, 0.0f, 0.0f, 0.0f);
    if (m_type == TYPE_ITEM) {
        m_eff.reset(new CSplash(playerNo));
    } else {
        setMotion(0, false, 16.0f);
    }
    setProc(&CPatapata::procIdle);
}

CPatapata::~CPatapata() {}

void CPatapata::setMotion(int no, bool once, float shift)
{
    CPatapataSet *set = CPatapataSet::getInstance();
    HU3D_MODELID id = m_model->id();
    s16 motion = set->m_mot_id.at(no);
    if (m_motion != no) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(id, motion, 0.0f, shift, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
    }
}

void CPatapata::startMotion()
{
    m_model->resetAttr(HU3D_MOTATTR_PAUSE);
    m_model->setMotTime(0.0f);
    m_motionOn = true;
}

void CPatapata::stopMotion()
{
    m_model->setAttr(HU3D_MOTATTR_PAUSE);
    m_motionOn = false;
}

void CPatapata::procIdle() {}

void CPatapata::procFly()
{
    int night = GWMgTimeGet();
    float range = 100.0f;

    if (night == 1) {
        range = 150.0f;
    }
    switch (m_state) {
        case STATE_HOVER_L:
        case STATE_HOVER_R:
            break;
        case STATE_MOVE_R:
            m_pos.x += m_speed;
            if (m_pos.x > range) {
                m_state = STATE_TURN_L;
                m_pos.x = range;
            }
            break;
        case STATE_MOVE_L:
            m_pos.x += m_speed;
            if (m_pos.x < -range) {
                m_state = STATE_TURN_R;
                m_pos.x = -range;
            }
            break;
        case STATE_ITEM_L:
        case STATE_ITEM_R:
        case STATE_ITEM_C:
            if (!m_motionOn) {
                m_pos.y = m_basePos.y + 20.0 * sin(M_PI * (360.0f * m_time) / 180.0);
                m_time += 1.0 / 60.0;
            } else if (Hu3DMotionEndCheck(m_model->id()) == TRUE) {
                stopMotion();
            }
            break;
        case 7:
            break;
        case STATE_TURN_L:
            m_rot.y -= 2.0f;
            if (m_rot.y < -90.0f) {
                m_rot.y = -90.0f;
                m_state = STATE_MOVE_L;
                m_speed = -m_speed;
            }
            break;
        case STATE_TURN_R:
            m_rot.y += 2.0f;
            if (m_rot.y > 90.0f) {
                m_rot.y = 90.0f;
                m_state = STATE_MOVE_R;
                m_speed = -m_speed;
            }
            break;
        case STATE_HIT:
            m_frame++;
            if (m_frame > 47.0f) {
                setMotion(0, false, 16.0f);
                SetVec(&m_pos, m_basePos);
                SetVec(&m_rot, m_baseRot);
                m_state = m_baseState;
            }
            break;
        case STATE_FALL:
            if (m_pos.x > 0.0f) {
                m_pos.x += 800.0 / 60.0;
                m_pos.y += -500.0 / 60.0;
            } else {
                m_pos.x += -800.0 / 60.0;
                m_pos.y += -500.0 / 60.0;
            }
            m_time += 1.0 / 60.0;
            if (m_time < 1.0f) {
                break;
            }
            m_state = STATE_RETURN;
            m_time = 0.0f;
            if (m_pos.x > 0.0f) {
                m_rot.y = -90.0f;
            } else {
                m_rot.y = 90.0f;
            }
            /* fall through */
        case STATE_RETURN:
            m_pos.x += (m_basePos.x - m_pos.x) / 4.0f;
            m_pos.y += (m_basePos.y - m_pos.y) / 4.0f;
            m_time += 1.0 / 60.0;
            if (m_time < 1.0f) {
                break;
            }
            SetVec(&m_pos, m_basePos);
            SetVec(&m_rot, m_baseRot);
            m_state = m_baseState;
            m_time = 0.0f;
            break;
    }
}

/* the end of the game: everything still on screen flies off to the side */
void CPatapata::procLeave()
{
    if (!m_active) {
        return;
    }
    if (m_type == TYPE_ITEM) {
        m_pos.x += (-500.0f - m_pos.x) / 60.0f;
    } else if (m_pos.x > 0.0f) {
        m_rot.y += (90.0f - m_rot.y) / 30.0f;
        m_pos.x += (500.0f - m_pos.x) / 72.0f;
    } else {
        m_rot.y += (-90.0f - m_rot.y) / 30.0f;
        m_pos.x += (-500.0f - m_pos.x) / 72.0f;
    }
    if (ABS(m_pos.x) > 460.0f) {
        m_model->setAttr(HU3D_ATTR_DISPOFF);
        m_active = false;
    }
}

void CPatapata::update()
{
    CPatapataSet *set = CPatapataSet::getInstance();
    if (m_proc) {
        (this->*m_proc)();
    }
    m_model->setPos(&m_pos);
    m_model->setRot(&m_rot);
    if (m_active) {
        checkDisp();
        Vec pos = m_pos;
        if (m_type == TYPE_ITEM) {
            SetVec(&pos, m_basePos);
        }
        Row data;
        data.state = m_state;
        data.baseState = m_baseState;
        SetVec(&data.pos, pos);
        SetVec(&data.basePos, m_basePos);
        SetVec(&data.rot, m_rot);
        SetVec(&data.baseRot, m_baseRot);
        data.speed = m_speed;
        data.hit = m_hit;
        set->setRow(m_playerNo, m_row, data, m_active);
    }
}

/* active only near the player's camera */
void CPatapata::checkDisp()
{
    CCameraObj *camera = CCameraObj::getInstance();
    Vec pos = camera->getPos(m_playerNo);
    Vec dir;
    PSVECSubtract(&pos, &m_pos, &dir);
    if (ABS(dir.y) > 750.0f) {
        m_active = false;
        m_model->setAttr(HU3D_ATTR_DISPOFF);
    } else {
        m_active = true;
        m_model->resetAttr(HU3D_ATTR_DISPOFF);
    }
}

void CPatapata::setRow(int row, const Row *data)
{
    m_row = row;
    m_state = data->state;
    m_baseState = data->baseState;
    SetVec(&m_pos, data->pos);
    SetVec(&m_basePos, data->basePos);
    SetVec(&m_rot, data->rot);
    SetVec(&m_baseRot, data->baseRot);
    m_speed = data->speed;
    m_hit = data->hit;
    m_active = true;
}

Vec CPatapata::getBodyPos() const
{
    HU3D_MODELID id = m_model->id();
    HSF_OBJECT *obj = Hu3DModelObjPtrGet(id, "noko_body");
    Vec pos = *(Vec *)&obj->mesh.curr.pos;
    return pos;
}

Vec CPatapata::getHitPos() const
{
    Vec pos = m_pos;
    if (m_type == TYPE_PATAPATA) {
        AddVec(&pos, getBodyPos());
    }
    return pos;
}

void CPatapata::hit()
{
    if (m_type == TYPE_PATAPATA) {
        if (m_hit == true) {
            return;
        }
        m_hit = true;
        SetVec(&m_basePos, m_pos);
        SetVec(&m_baseRot, m_rot);
        m_baseState = m_state;
        m_time = 0.0f;
        m_state = STATE_HIT;
        m_frame = 0;
        setMotion(1, true, 16.0f);
    } else {
        startMotion();
        m_eff->start(&m_pos);
    }
}

} // namespace m604
