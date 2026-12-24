#include "REL/m611DLL/treasure.h"
#include "REL/m611DLL/angle.h"
#include "REL/m611DLL/minigame.h"
#include "REL/m611DLL/random.h"

namespace m611 {

static inline void SubVec(Vec *a, Vec *b, Vec *dst)
{
    PSVECSubtract(a, b, dst);
}

static inline float Mag(const Vec *v)
{
    return PSVECMag(v);
}

static inline void CopyVec(Vec *dst, const Vec *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static inline void AddVecXZ(Vec *dst, const Vec *src)
{
    dst->x += src->x;
    dst->z += src->z;
}

void CTreasure::GetStartPos(Vec *pos)
{
    pos->x = 0.7 * (100.0 * (11.0 * (2.0f * (CRandom::randomMantissa() - 0.5f))));
    pos->y = 0.0f;
    pos->z = 0.6 * (100.0 * (11.0 * (2.0f * (CRandom::randomMantissa() - 0.5f))));
}

static const int s_type[CTreasure::NUMBEROF_TREASURE] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 2, 2 };

CTreasure::CTreasure() : CModel(Hook)
{
    setHookData(this);
    setLayer(4);
    for (int i = 0; i < NUMBEROF_TREASURE; i++) {
        m_type[i] = s_type[i];
        GetStartPos(&m_pos[i]);
    }
    printf("Takara\n");
    scatter();
}

void CTreasure::calcPush(Vec *a, Vec *b, Vec *pushA, Vec *pushB)
{
    static double s_dist = 360.0;
    double dx = b->x - a->x;
    double dz = b->z - a->z;
    double d = sqrt(dx * dx + dz * dz);
    if (d > s_dist) {
        pushA->x = 0.0f;
        pushA->y = 0.0f;
        pushA->z = 0.0f;
        pushB->x = 0.0f;
        pushB->y = 0.0f;
        pushB->z = 0.0f;
    } else if (d < 1.0) {
        float angle = 360.0f * CRandom::randomMantissa() - 180.0f;
        float x = s_dist * cos(DEG_TO_RAD(angle));
        float z = s_dist * sin(DEG_TO_RAD(angle));
        pushA->x = x;
        pushA->z = z;
        pushB->x = -x;
        pushB->z = -z;
    } else {
        double s = 0.5 * s_dist / d;
        pushA->x = s * (a->x - b->x);
        pushA->z = s * (a->z - b->z);
        pushB->x = s * (b->x - a->x);
        pushB->z = s * (b->z - a->z);
        printf("%f %f /  %f %f\n", pushA->x, pushA->x, pushB->x, pushB->x);
    }
}

void CTreasure::scatter()
{
    Vec start[4];
    Vec pushA;
    Vec pushB;
    for (int i = 0; i < 4; i++) {
        float angle[4] = { 0.0f, 90.0f, 270.0f, 180.0f };
        float deg = 45.0f + (180.0f + angle[i]);
        float rad = DEG_TO_RAD(deg);
        SetVec(&start[i], 800.0 * cos(rad), 0.0f, 800.0 * sin(rad));
    }
    for (int n = 0; n < 10; n++) {
        for (int i = 0; i < NUMBEROF_TREASURE; i++) {
            for (int j = 0; j < NUMBEROF_TREASURE; j++) {
                calcPush(&m_pos[i], &m_pos[j], &pushA, &pushB);
                AddVecXZ(&m_pos[i], &pushA);
                AddVecXZ(&m_pos[j], &pushB);
            }
            for (int k = 0; k < 4; k++) {
                calcPush(&m_pos[i], &start[k], &pushA, &pushB);
                AddVecXZ(&m_pos[i], &pushA);
                AddVecXZ(&m_pos[i], &pushA);
            }
        }
    }
}

int CTreasure::getNearestPos(Vec *out, Vec *pos, int skip)
{
    Vec nearest = { 0.0f, 0.0f, 0.0f };
    int no = -1;
    float min = 2200.0f;
    for (int i = 0; i < NUMBEROF_TREASURE; i++) {
        if (m_type[i] >= 0 && i != skip) {
            Vec dir;
            SubVec(pos, &m_pos[i], &dir);
            float dist = Mag(&dir);
            if (min > dist) {
                CopyVec(&nearest, &m_pos[i]);
                min = dist;
                no = i;
            }
        }
    }
    CopyVec(out, &nearest);
    return no;
}

int CTreasure::getNearest(Vec *pos)
{
    Vec nearest = { 0.0f, 0.0f, 0.0f };
    int no = -1;
    float min = 2200.0f;
    for (int i = 0; i < NUMBEROF_TREASURE; i++) {
        if (m_type[i] >= 0) {
            Vec dir;
            SubVec(pos, &m_pos[i], &dir);
            float dist = Mag(&dir);
            if (min > dist) {
                CopyVec(&nearest, &m_pos[i]);
                min = dist;
                no = i;
            }
        }
    }
    return no;
}

int CTreasure::take(Vec *pos)
{
    int type = TYPE_NONE;
    int no = getNearest(pos);
    if (no >= 0) {
        Vec dir;
        SubVec(pos, &m_pos[no], &dir);
        float dist = Mag(&dir);
        if (dist < 175.0f) {
            type = m_type[no];
            m_type[no] = TYPE_NONE;
        }
    }
    return type;
}

int CTreasure::check(Vec *pos)
{
    int type = TYPE_NONE;
    int no = getNearest(pos);
    if (no >= 0) {
        Vec dir;
        SubVec(pos, &m_pos[no], &dir);
        float dist = Mag(&dir);
        if (dist < 175.0f) {
            type = m_type[no];
        }
    }
    return type;
}

int CTreasure::getType(int no)
{
    int type = TYPE_NONE;
    if (no >= 0 && no < NUMBEROF_TREASURE) {
        type = m_type[no];
    }
    return no;
}

/* a treasure that is gone can come out too */
int CTreasure::getRandomPos(Vec *out)
{
    int no = ((CRandom::irandom() & 0xFFFF) * NUMBEROF_TREASURE) >> 16;
    CopyVec(out, &m_pos[no]);
    return no;
}

void CTreasure::on_update() {}

void CTreasure::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

void CTreasure::Hook(HU3D_MODEL *modelP, Mtx *mtx) {}

/* a coloured ring where each one is */
void CTreasure::draw(Mtx *mtx)
{
    float x[80];
    float z[80];
    int i;
    int j;
    int num;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    num = 0;
    for (int i = 0; i < 33; i++) {
        float angle = 360.0f * ((i & 31) / 32.0f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        float rad = DEG_TO_RAD(angle);
        x[num] = 175.0 * cos(rad);
        z[num] = 175.0 * sin(rad);
        num++;
        x[num] = 140.0 * cos(rad);
        z[num] = 140.0 * sin(rad);
        num++;
    }
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    for (i = 0; i < NUMBEROF_TREASURE; i++) {
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, num);
        for (j = 0; j < num; j++) {
            GXPosition3f32(m_pos[i].x + x[j], 5.0f, m_pos[i].z + z[j]);
            switch (m_type[i]) {
                case TYPE_0:
                    GXColor4u8(0, 0, 255, 255);
                    break;
                case TYPE_1:
                    GXColor4u8(0, 255, 0, 255);
                    break;
                case TYPE_BOMB:
                    GXColor4u8(255, 0, 0, 255);
                    break;
                default:
                    GXColor4u8(0, 0, 0, 255);
                    break;
            }
        }
    }
}

CTreasure::~CTreasure() {}

} // namespace m611
