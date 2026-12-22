#define _MATH_H
#include "REL/m620Dll/m620.h"
#include "string.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double tan(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJ *lbl_1_bss_648;
OMOBJ *lbl_1_bss_448[128];
OMOBJ *lbl_1_bss_438[4];
OMOBJ *lbl_1_bss_3AC[35];
s32 lbl_1_bss_3A8;
s32 lbl_1_bss_3A4;
s32 lbl_1_bss_394[4];
HuVecF lbl_1_bss_388;
s32 lbl_1_bss_384;
s32 lbl_1_bss_380;
s32 lbl_1_bss_37C;
s32 lbl_1_bss_378;
M620_HIT lbl_1_bss_338[1];

HuVecF lbl_1_data_1F0 = { 0.0f, 0.0f, 0.0f };
M620_MOTDEF lbl_1_data_1FC[5] = {
    { 8, 0.2f, 0x40000001 },
    { 11, 0.2f, 0 },
    { 9, 0.2f, 0x40000001 },
    { 10, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
M620_MOTDEF lbl_1_data_238[5] = {
    { 13, 0.2f, 0x40000001 },
    { 16, 0.2f, 0 },
    { 14, 0.2f, 0x40000001 },
    { 15, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
HuVecF lbl_1_data_274 = { 0.0f, 0.0f, 0.0f };
M620_OBJDEF lbl_1_data_280[14] = {
    { 1, 0, 0, 0, 3, 0x40000001, 0, 24, NULL, NULL, 0.0f, fn_1_6DD0 },
    { 1, 0, 0, 1, 1, 0, 0, 25, NULL, NULL, 0.0f, fn_1_6EB4 },
    { 1, 0, 0, 2, 3, 0x40000002, 0, 26, NULL, NULL, 0.0f, fn_1_7008 },
    { 1, 0, 1, 0, 5, 0x40000002, 0, 1, NULL, NULL, 0.0f, fn_1_7130 },
    { 1, 0, 1, 1, 5, 0x40000002, 0, 2, NULL, NULL, 0.0f, fn_1_7130 },
    { 1, 0, 1, 2, 5, 0x40000002, 0, 3, NULL, NULL, 0.0f, fn_1_7130 },
    { 1, 0, 1, 3, 5, 0x40000002, 0, 4, NULL, NULL, 0.0f, fn_1_7130 },
    { 1, 0, 2, 0, 5, 0x40000002, 1, 5, NULL, NULL, 0.0f, fn_1_7868 },
    { 1, 0, 2, 1, 5, 0x40000002, 1, 6, NULL, NULL, 0.0f, fn_1_7868 },
    { 1, 0, 2, 2, 5, 0x40000002, 1, 5, NULL, NULL, 0.0f, fn_1_7868 },
    { 1, 0, 2, 3, 5, 0x40000002, 1, 6, NULL, NULL, 0.0f, fn_1_7868 },
    { 33, 1, 3, 0, 4, 0, 0, 7, lbl_1_data_1FC, NULL, 0.0f, fn_1_8B00 },
    { 2, 1, 3, 33, 4, 0, 0, 12, lbl_1_data_238, NULL, 0.0f, fn_1_8D4C },
    { -1 },
};
HuVecF lbl_1_data_4E8[2] = {
    { -932.0f, -20.0f, -475.0f },
    { -592.0f, -20.0f, -136.0f },
};
GXColor lbl_1_data_500 = { 0xFF, 0xFF, 0xFF, 0xFF };
float lbl_1_data_504[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } };
float lbl_1_data_51C[4] = { 20.0f, 340.0f, 20.0f, 340.0f };
HuVecF lbl_1_data_52C[4] = {
    { -275.0f, 1000.0f, -275.0f },
    { 275.0f, 1000.0f, -275.0f },
    { -275.0f, 1000.0f, 275.0f },
    { 275.0f, 1000.0f, 275.0f },
};
HuVecF lbl_1_data_55C[4] = {
    { -200.0f, 2000.0f, -200.0f },
    { 200.0f, 2000.0f, -200.0f },
    { -200.0f, 2000.0f, 200.0f },
    { 200.0f, 2000.0f, 200.0f },
};
HuVecF lbl_1_data_58C[4] = {
    { -350.0f, 900.0f, -350.0f },
    { 350.0f, 900.0f, -350.0f },
    { -350.0f, 900.0f, 350.0f },
    { 350.0f, 900.0f, 350.0f },
};
HuVecF lbl_1_data_5BC[4] = {
    { -450.0f, 100.0f, -450.0f },
    { 450.0f, 100.0f, -450.0f },
    { -450.0f, 100.0f, 450.0f },
    { 450.0f, 100.0f, 450.0f },
};
HuVecF lbl_1_data_5EC[4] = {
    { -280.0f, 0.0f, -200.0f },
    { 280.0f, 0.0f, -200.0f },
    { -280.0f, 0.0f, 400.0f },
    { 280.0f, 0.0f, 400.0f },
};
HuVecF lbl_1_data_61C[4] = {
    { -50.0f, 0.0f, -50.0f },
    { 50.0f, 0.0f, -50.0f },
    { -50.0f, 0.0f, 500.0f },
    { 50.0f, 0.0f, 500.0f },
};
HuVecF lbl_1_data_64C[5] = {
    { -350.0f, 0.0f, -300.0f },
    { -220.0f, 0.0f, -300.0f },
    { -350.0f, 0.0f, -450.0f },
    { -200.0f, 0.0f, -450.0f },
    { -400.0f, 0.0f, -400.0f },
};
HuVecF lbl_1_data_688[2] = {
    { -500.0f, 0.0f, 0.0f },
    { 500.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_6A0 = { 0.0f, 0.0f, -500.0f };

void fn_1_64A8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M620_OBJMAN *work;
    M620_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_448, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_65C4);
    lbl_1_bss_648 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_OBJMAN));
    lbl_1_bss_3A8 = 0;
    lbl_1_bss_3A4 = 0;
    fn_1_7090(obj);
    fn_1_7AB8(obj);
    for (def = lbl_1_data_280; def->num != -1; def++) {
        fn_1_65FC(objman, def);
    }
}

void fn_1_65C0(void)
{
}

void fn_1_65C4(OMOBJ *obj)
{
    obj->objFunc = fn_1_65D4;
}

void fn_1_65D4(OMOBJ *obj)
{
    fn_1_8374(obj);
}

void fn_1_65FC(OMOBJMAN *objman, M620_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M620_WORK *work;
    M620_OBJ *base;
    s32 j;
    s32 modelId;
    M620_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 4, 0, def->func);
        fn_1_68A0(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M620_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 4; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->loadF) {
            modelId = fn_1_4408(fn_1_FB8(def->dataNum));
        } else {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_FB8(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 4; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_4510(modelId, fn_1_FB8(dataNum));
                }
            }
        }
        if (def->pos != NULL) {
            base->pos = *def->pos;
        }
        work->startPos = base->pos;
        base->rot.y = def->rotY;
        Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(modelId, def->layer);
        Hu3DModelAttrSet(modelId, def->attr);
        switch (def->shadow) {
            case 1:
                Hu3DModelShadowSet(modelId);
                break;
            case 2:
                Hu3DModelShadowMapSet(modelId);
                break;
        }
    }
}

void fn_1_68A0(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_448, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_68F4(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M620_WORK *work;

    for (list = lbl_1_bss_448, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->def->type == type && work->index == index) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_697C(OMOBJ *obj, s32 motNo)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M620_MOTDEF *mot;

    if (base->motNo != motNo && motNo < 4) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->shiftF = 0;
        } else {
            mot = &work->def->mot[motNo];
            modelId = obj->mdlId[0];
            if (base->motNo < 0 || mot->shift == 0.0) {
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_6A88(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6AF0(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_68F4(type, index);
    M620_WORK *work;
    s32 modelId;
    HSF_OBJECT *hsfObj;

    if (obj == NULL) {
        return FALSE;
    }
    work = obj->data;
    modelId = obj->mdlId[0];
    hsfObj = Hu3DModelObjPtrGet(modelId, name);
    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.curr.pos.x;
        pos->y = hsfObj->mesh.curr.pos.y;
        pos->z = hsfObj->mesh.curr.pos.z;
        rot->x = hsfObj->mesh.curr.rot.x;
        rot->y = 90.0 + hsfObj->mesh.curr.rot.y;
        rot->z = hsfObj->mesh.curr.rot.z;
    }
    return !Hu3DMotionEndCheck(modelId);
}

void fn_1_6C2C(OMOBJ *obj)
{
    fn_1_6C64(obj);
    fn_1_6D20(obj);
}

void fn_1_6C64(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_6D20(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_6A88(obj)) {
            base->shiftF = 0;
            base->unkC8 = 0;
        }
    } else {
        base->unkC8 = 0;
    }
    work->motCnt++;
}

void fn_1_6DCC(OMOBJ *obj)
{
}

static const M620_HITCYL lbl_1_rodata_1B0 = { 1, 4, 2, 0, 11, NULL, 0, NULL, NULL, 0.0f, 0.0f, 580.0f, 580.0f, 1 };

void fn_1_6DD0(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_HIT *hit = lbl_1_bss_338;

    memset(hit, 0, sizeof(lbl_1_bss_338));
    hit->cyl = lbl_1_rodata_1B0;
    fn_1_FFCC(hit++);
    obj->objFunc = fn_1_6EB0;
}

void fn_1_6EB0(OMOBJ *obj)
{
}

void fn_1_6EB4(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_FB8(21), HU_MEMNUM_OVL, HEAP_MODEL));

    work->texX = work->texY = 0.0f;
    Hu3DWaterCreate(2, anim, NULL, NULL, FALSE, &lbl_1_data_4E8[0], &lbl_1_data_4E8[1]);
    Hu3DWaterPadYSet(-15.0f);
    Hu3DWaterGlowSet(8, &lbl_1_data_500);
    Hu3DWaterIndTexMtxSet(lbl_1_data_504);
    obj->objFunc = fn_1_6F84;
}

void fn_1_6F84(OMOBJ *obj)
{
    M620_WORK *work = obj->data;

    work->texX += 0.001;
    work->texY += 0.0003;
    Hu3DWaterTexPosSet(work->texX, work->texY, 0.0f);
}

void fn_1_7008(OMOBJ *obj)
{
    obj->objFunc = fn_1_7018;
}

void fn_1_7018(OMOBJ *obj)
{
    M620_WORK *work = obj->data;

    if (work->mode == 0 && MgSeqModeGet() == 7) {
        s32 modelId = obj->mdlId[0];

        Hu3DModelAttrReset(modelId, 0x40000002);
        work->mode++;
    }
}

void fn_1_7090(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_438[i] = NULL;
    }
}

void fn_1_70D0(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_438[i] == NULL) {
            lbl_1_bss_438[i] = obj;
            break;
        }
    }
}

void fn_1_7130(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 no = work->index & 3;
    s32 modelId = obj->mdlId[0];
    M620_HITCYL *hit;
    HuVecF pos;

    base->pos = lbl_1_data_52C[no];
    base->rot.y = lbl_1_data_51C[no];
    work->rope[0] = lbl_1_data_55C[no];
    pos = base->pos;
    pos.y += 260.0;
    work->ropeId[0] = fn_1_E570(&pos, &work->rope[0], 800.0f, no, 1, no);
    work->rope[1] = lbl_1_data_58C[no];
    pos = lbl_1_data_5BC[no];
    work->ropeId[1] = fn_1_E570(&work->rope[1], &pos, 800.0f, no, 0, -1);
    hit = &base->hit.cyl;
    hit->type = 1;
    hit->mask = 8;
    hit->kind = 3;
    hit->no = no;
    hit->attr = 10;
    hit->obj = obj;
    hit->hook = NULL;
    hit->pos = &base->pos;
    hit->bottom = -10.0f;
    hit->height = 260.0 - hit->bottom;
    hit->radius = 170.0f;
    hit->range = 40.0f;
    fn_1_FFCC((M620_HIT *)hit);
    fn_1_70D0(obj);
    obj->objFunc = fn_1_73A0;
}

void fn_1_73A0(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 no = work->index & 3;
    HuVecF pos;
    HuVecF end;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            fn_1_E6D0(work->ropeId[0], &work->rope[0], &end);
            fn_1_63A0(work->index & 3, &pos);
            fn_1_E6D0(work->ropeId[1], &pos, &end);
            fn_1_E8A8(work->ropeId[1], 0.2f);
            if (!work->state) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->rope[1].y += 50.0;
            fn_1_EB28(work->ropeId[0], 100.0f);
        case 2:
            if (MgSeqModeGet() == 2) {
                work->rope[1].y += 30.0;
                if (++work->time < 21) {
                    break;
                }
            }
            work->mode++;
            work->time = 0;
            work->seF = 0;
        case 3:
            work->rope[1].y += 30.0;
            base->vel.y -= 2.0 * (980.665 / 3600.0);
            base->pos.y += base->vel.y;
            if (!work->seF && base->pos.y < 700.0) {
                HuAudFXPlay(1769);
                work->seF = 1;
            }
            if (base->pos.y > 0.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->pos.y = 0.0f;
            base->vel.y = 0.0f;
            work->state = 0;
            fn_1_B24();
            fn_1_DD18(&base->pos, 200.0f, 40);
            fn_1_6434(no);
            HuAudFXPlay(1770);
        case 4:
            if (++work->time < 18) {
                break;
            }
            work->stateNo = 1;
            if (lbl_1_bss_3A8) {
                s32 modelId = obj->mdlId[0];

                Hu3DModelAttrReset(modelId, 0x40000002);
                work->mode++;
                work->time = 0;
                if (no == 0) {
                    HuAudFXPlay(1771);
                }
            }
            if (work->state) {
                work->mode = 1;
                work->time = 0;
                work->state = 0;
                work->stateNo = 0;
                base->pos = lbl_1_data_52C[no];
                work->rope[0] = lbl_1_data_55C[no];
                work->rope[1] = lbl_1_data_58C[no];
            }
        case 5:
            break;
    }
    pos = base->pos;
    pos.y += 260.0;
    fn_1_E640(work->ropeId[0], &pos);
    fn_1_E640(work->ropeId[1], &work->rope[1]);
    fn_1_6C2C(obj);
}

void fn_1_7868(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    Hu3DModelAttrSet(modelId, 8);
    obj->objFunc = fn_1_78C0;
}

void fn_1_78C0(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    OMOBJ *blockObj = fn_1_68F4(1, work->index);

    if (blockObj != NULL) {
        M620_WORK *blockWork = blockObj->data;
        M620_OBJ *block = &blockWork->obj;

        base->pos = block->pos;
        base->pos.y *= 0.5;
        fn_1_6C2C(obj);
    }
}

void fn_1_7AB8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 35; i++) {
        lbl_1_bss_3AC[i] = NULL;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_394[i] = 0;
    }
    lbl_1_bss_384 = 0;
    lbl_1_bss_380 = 0;
    lbl_1_bss_37C = 0;
    lbl_1_bss_378 = 0;
}

void fn_1_7B64(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 35; i++) {
        if (lbl_1_bss_3AC[i] == NULL) {
            lbl_1_bss_3AC[i] = obj;
            break;
        }
    }
}

void fn_1_7BC4(void)
{
    s32 i;
    s32 j;
    HuVecF *blockPos[4];
    float range;
    M620_HIT *hit;
    M620_HITCYL *cyl;
    OMOBJ *obj;
    M620_WORK *work;
    M620_OBJ *base;
    HuVecF *pos;
    HuVecF *block;
    s32 nearF;
    s32 modelId;
    float dx;
    float dz;
    float dist;

    for (i = 0; i < 4; i++) {
        hit = fn_1_10118(3, i);
        if (hit == NULL) {
            return;
        }
        cyl = &hit->cyl;
        blockPos[i] = cyl->pos;
        if (i == 0) {
            range = 40.0 + (cyl->radius + cyl->range);
        }
    }
    for (j = 0; j < 35; j++) {
        obj = lbl_1_bss_3AC[j];
        if (obj != NULL) {
            work = obj->data;
            base = &work->obj;
            pos = &base->pos;
            nearF = FALSE;
            modelId = obj->mdlId[0];
            for (i = 0; i < 4; i++) {
                block = blockPos[i];
                dx = pos->x - block->x;
                dz = pos->z - block->z;
                dist = sqrtf(dx * dx + dz * dz);
                if (dist < range) {
                    nearF = TRUE;
                }
            }
            if (nearF) {
                if (!work->shadowMapF) {
                    Hu3DModelShadowMapSet(modelId);
                    work->shadowMapF = TRUE;
                }
            } else {
                if (work->shadowMapF) {
                    Hu3DModelShadowMapReset(modelId);
                    work->shadowMapF = FALSE;
                }
            }
        }
    }
}

void fn_1_7E98(void)
{
    s32 i;
    s32 j;
    OMOBJ *obj;
    M620_WORK *work;
    M620_OBJ *base;
    OMOBJ *blockObj;
    M620_WORK *blockWork;
    M620_OBJ *block;
    float range;
    float dx;
    float dz;

    for (i = 0; i < 35; i++) {
        obj = lbl_1_bss_3AC[i];
        if (obj != NULL) {
            work = obj->data;
            base = &work->obj;
            work->state = -1;
            for (j = 0; j < 4; j++) {
                if (fn_1_B534(j)) {
                    blockObj = lbl_1_bss_438[j];
                    if (blockObj != NULL) {
                        blockWork = blockObj->data;
                        block = &blockWork->obj;
                        range = block->hit.cyl.radius + 0.5 * block->hit.cyl.range;
                        dx = base->pos.x - block->pos.x;
                        dz = base->pos.z - block->pos.z;
                        if (sqrtf(dx * dx + dz * dz) < range) {
                            work->state = 0;
                            work->stateNo = j;
                            break;
                        }
                    }
                }
            }
        }
    }
}

s32 fn_1_80F8(void)
{
    s32 ret = FALSE;
    s32 i;
    s32 j;
    OMOBJ *obj;
    M620_WORK *work;
    M620_WORK *near;
    float nearDist;
    float dist;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_394[i]) {
            lbl_1_bss_394[i]--;
            ret = TRUE;
        } else if (fn_1_B534(i)) {
            near = NULL;
            nearDist = 100000.0f;
            for (j = 0; j < 35; j++) {
                obj = lbl_1_bss_3AC[j];
                if (obj != NULL) {
                    work = obj->data;
                    if (work->state == 0 && work->stateNo == i) {
                        dist = fn_1_488C(&work->obj.pos, &lbl_1_data_5EC[i]);
                        if (dist < nearDist) {
                            nearDist = dist;
                            near = work;
                        }
                    }
                }
            }
            if (near != NULL) {
                near->state = 1;
                lbl_1_bss_394[i] = near->score - 1;
                ret = TRUE;
            }
        }
    }
    return ret;
}

void fn_1_8270(void)
{
    s32 i;
    s32 num = 0;
    OMOBJ *obj;
    M620_WORK *work;
    M620_OBJ *base;

    for (i = 0; i < 35; i++) {
        obj = lbl_1_bss_3AC[i];
        if (obj != NULL) {
            work = obj->data;
            base = &work->obj;
            if (num == 0) {
                lbl_1_bss_388 = base->pos;
            } else {
                lbl_1_bss_388.x = 0.5 * (lbl_1_bss_388.x + base->pos.x);
                lbl_1_bss_388.z = 0.5 * (lbl_1_bss_388.z + base->pos.z);
            }
            num++;
        }
    }
}

void fn_1_8374(OMOBJ *obj)
{
    M620_OBJMAN *work = obj->data;

    switch (work->mode) {
        case 0:
            work->mode++;
        case 1:
            if (!fn_1_FD0()) {
                break;
            }
            fn_1_7E98();
            work->mode++;
            work->time = 60;
        case 2:
            if (--work->time > 0) {
                break;
            }
            work->mode++;
            work->time = 48;
            lbl_1_bss_3A8 = 1;
        case 3:
            if (--work->time > 0) {
                break;
            }
            work->time = 72;
            if (fn_1_80F8()) {
                break;
            }
            work->mode++;
            work->time = 120;
        case 4:
            if (--work->time > 0) {
                break;
            }
            work->mode++;
            lbl_1_bss_3A4 = 1;
            break;
    }
    fn_1_7BC4();
    fn_1_8270();
    if (lbl_1_bss_384) {
        lbl_1_bss_384--;
    }
    if (lbl_1_bss_380) {
        lbl_1_bss_380--;
    }
    if (lbl_1_bss_37C) {
        lbl_1_bss_37C--;
    }
    if (lbl_1_bss_378) {
        lbl_1_bss_378--;
    }
}

void fn_1_89BC(M620_OBJ *work)
{
    if (lbl_1_bss_384 == 0) {
        lbl_1_bss_384 = 12;
        fn_1_35E0(979, &work->pos);
    }
}

void fn_1_8A10(M620_OBJ *work)
{
    if (lbl_1_bss_380 == 0) {
        lbl_1_bss_380 = 6;
        fn_1_35E0(980, &work->pos);
    }
}

void fn_1_8A64(OMOBJ *obj)
{
    M620_WORK *work = obj->data;

    if (work->score == 1) {
        if (lbl_1_bss_37C == 0) {
            lbl_1_bss_37C = 45;
            HuAudFXPlay(981);
        }
    } else {
        if (lbl_1_bss_378 == 0) {
            lbl_1_bss_378 = 45;
            HuAudFXPlay(1773);
        }
    }
}

void fn_1_8B00(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    M620_HITBALL *hit;

    work->score = 1;
    work->effTime = 0.0f;
    hit = &base->hit.ball;
    hit->type = 0;
    hit->mask = -1;
    hit->kind = 1;
    hit->no = index;
    hit->attr = 0;
    hit->obj = obj;
    hit->hook = fn_1_B254;
    hit->hitHook = fn_1_B3A0;
    hit->pos = &base->pos;
    hit->vel = &base->vel;
    hit->oldPos = *hit->pos;
    hit->radius = 40.0f;
    hit->unk3C = 1.0f;
    fn_1_FF54((M620_HIT *)hit);
    work->shadow.dispF = 1;
    work->shadow.type = 0;
    work->shadow.radius = 45.0f;
    work->shadow.pos = &base->pos;
    fn_1_E4E0(&work->shadow);
    fn_1_697C(obj, 2);
    fn_1_7B64(obj);
    obj->objFunc = fn_1_8FC8;
}

void fn_1_8D4C(OMOBJ *obj)
{
    M620_WORK *work = obj->data;

    fn_1_8B00(obj);
    work->score = 3;
    work->shadow.type = 1;
    work->shadow.radius *= 1.6;
}

void fn_1_8FC8(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    float dx;
    float dz;
    float speed;
    float angle;
    HuVecF pos;

    switch (work->mode) {
        case 0:
            if (fn_1_9AB4(obj)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 1:
            if (!fn_1_9F88(obj)) {
                break;
            }
            work->mode++;
            base->mode = 0;
        case 2:
            base->vel.x *= 0.9;
            base->vel.z *= 0.9;
            switch (work->state) {
                case 0:
                    break;
                case -1:
                    work->mode = 3;
                    base->mode = 0;
                    break;
                case 1:
                    work->mode = 4;
                    base->mode = 0;
                    break;
            }
            break;
        case 3:
            if (fn_1_A618(obj)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 4:
            if (fn_1_A95C(obj)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    dx = base->vel.x;
    dz = base->vel.z;
    speed = sqrtf(dx * dx + dz * dz);
    angle = 180.0 * (atan2(dx, dz) / M_PI);
    base->rot.y = fn_1_4620(base->rot.y, angle, 0.05 * speed);
    if (!base->shiftF) {
        if (base->motNo == 0) {
            if (speed > 5.0 / 60.0) {
                if (speed < 100.0 / 60.0) {
                    fn_1_697C(obj, 2);
                } else {
                    fn_1_697C(obj, 3);
                }
            }
        } else if (speed < 2.0 / 60.0) {
            fn_1_697C(obj, 0);
        } else if (base->motNo == 2) {
            if (speed > 2.0) {
                fn_1_697C(obj, 3);
            }
        } else {
            if (speed < 100.0 / 60.0) {
                fn_1_697C(obj, 2);
            }
        }
    }
    if (PSVECMag(&base->pos) < 1200.0) {
        if (base->motNo == 2) {
            base->moveDist += PSVECMag(&base->vel);
            if (base->moveDist > 30.0) {
                base->moveDist -= 30.0;
                fn_1_89BC(base);
            }
        }
        if (base->motNo == 3) {
            base->moveDist += PSVECMag(&base->vel);
            if (base->moveDist > 100.0) {
                base->moveDist -= 100.0;
                fn_1_8A10(base);
            }
        }
    }
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    if (work->score != 1) {
        if ((work->effTime += 0.7) >= 1.0) {
            work->effTime -= 1.0;
            if (!(Hu3DModelAttrGet(modelId) & 1)) {
                pos = base->pos;
                pos.y += 50.0;
                pos.y += 40.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                fn_1_E1F4(&pos, 40.0f, 1);
            }
        }
    }
}

/* @@PART2@@ */
s32 fn_1_9AB4(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    BOOL endF = FALSE;
    s32 index = work->index;
    s32 no;
    s32 modelId = obj->mdlId[0];
    float speed;
    float angle;
    float x;
    float z;

    switch (base->mode) {
        case 0:
            if (index >= 3 && index < 34) {
                work->shadow.dispF = 0;
                Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
                endF = TRUE;
                break;
            }
            base->mode++;
            base->time = 0;
            if (index < 3) {
                no = index;
            } else {
                no = 3;
            }
            base->pos = lbl_1_data_64C[no];
            base->vel.z = 1.1666666f;
        case 1:
            if (++base->time < 87) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_697C(obj, 1);
            base->shiftF = 1;
            base->vel.z = 0.0f;
        case 2:
            if (base->shiftF) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_697C(obj, 0);
        case 3:
            if (++base->time < 6) {
                break;
            }
            base->mode++;
            base->time = 0;
        case 4:
            angle = fn_1_47F0(&lbl_1_data_64C[4], &base->pos);
            speed = 16.666666f;
            x = speed * sin(M_PI * angle / 180.0);
            z = speed * cos(M_PI * angle / 180.0);
            base->vel.x += 0.3 * (x - base->vel.x);
            base->vel.z += 0.3 * (z - base->vel.z);
            if (++base->time < 18) {
                break;
            }
            base->mode++;
            base->time = 0;
        case 5:
            base->vel.x *= 0.95;
            base->vel.z *= 0.95;
            if (++base->time < 30) {
                break;
            }
            base->mode++;
            base->time = 0;
        default:
            endF = TRUE;
            break;
    }
    return endF;
}

s32 fn_1_9F88(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    BOOL endF = FALSE;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    float angle;
    float dist;
    float x;
    float z;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
        case 1:
            if (!fn_1_FC0()) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->pos.x = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            base->pos.z = 450.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            base->hit.ball.type |= 1;
            work->shadow.dispF = 1;
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
            break;
        case 2:
            base->mode++;
            base->time = 0;
            if (work->score != 1) {
                base->hit.ball.unk3C = 0.0f;
            }
            if ((index & 1) == 0) {
                work->unk1E8 = 90.0 + 5.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            } else {
                work->unk1E8 = -90.0 + 5.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            }
            work->unk1EC = 2.5 + (5.0 / 6.0) * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
        case 3:
            if (work->score == 1) {
                angle = 2.0f;
            } else {
                angle = 5.0f;
            }
            work->unk1E8 = fmodf(work->unk1E8 + angle * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)), 360.0);
            work->unk1EC += (1.0 / 6.0) * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
            if (work->unk1EC < 2.0) {
                work->unk1EC = 2.0f;
            }
            if (work->unk1EC > 5.0) {
                work->unk1EC = 5.0f;
            }
            dist = fn_1_488C(&base->pos, &lbl_1_data_1F0);
            if (dist < 150.0) {
                angle = fmodf(work->unk1E8, 360.0);
                if (angle < 0.0) {
                    angle += 360.0;
                }
                if (angle < 180.0) {
                    angle = 135.0f;
                } else {
                    angle = -135.0f;
                }
                work->unk1E8 = fn_1_4620(work->unk1E8, angle, 0.1f);
            }
            angle = fn_1_47F0(&base->pos, &lbl_1_data_1F0);
            angle += work->unk1E8;
            x = work->unk1EC * sin(M_PI * angle / 180.0);
            z = work->unk1EC * cos(M_PI * angle / 180.0);
            base->vel.x += 0.05 * (x - base->vel.x);
            base->vel.z += 0.05 * (z - base->vel.z);
            if (MgSeqModeGet() != 6) {
                break;
            }
            base->mode++;
            base->time = 0;
        default:
            endF = TRUE;
            break;
    }
    return endF;
}

s32 fn_1_A618(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    BOOL endF = FALSE;
    float maxSpeed = 25.0f;
    float speed = 0.0f;
    float x = 0.0f;
    float z = 0.0f;
    HuVecF *pos;
    float angle;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            base->hit.ball.unk3C = 1.0f;
        case 1:
            if (base->pos.z > 300.0 || base->pos.z < -300.0) {
                speed = maxSpeed;
                if (base->pos.x < -100.0) {
                    x = speed;
                }
                if (base->pos.x > 100.0) {
                    x = -speed;
                }
                z = (base->pos.z < 0.0f) ? speed : -speed;
                break;
            }
            base->mode++;
            base->time = 0;
        case 2:
            pos = &lbl_1_data_688[(base->pos.x < 0.0f) ? 0 : 1];
            if (fn_1_488C(&base->pos, pos) > 100.0) {
                angle = fn_1_47F0(&base->pos, pos);
                speed = maxSpeed;
                x = speed * sin(M_PI * angle / 180.0);
                z = speed * cos(M_PI * angle / 180.0);
                break;
            }
            base->mode++;
            base->time = 0;
            base->hit.ball.mask &= ~4;
        case 3:
            speed = maxSpeed;
            x = (base->pos.x < 0.0f) ? -speed : speed;
            break;
        default:
            endF = TRUE;
            break;
    }
    base->vel.x += 0.2 * (x - base->vel.x);
    base->vel.z += 0.2 * (z - base->vel.z);
    return endF;
}

s32 fn_1_A95C(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;
    BOOL endF = FALSE;
    float walkSpeed = 8.333333f;
    float runSpeed = 16.666666f;
    float speed = 0.0f;
    float x = 0.0f;
    float z = 0.0f;
    HuVecF *pos;
    float angle;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            base->hit.ball.unk3C = 0.0f;
        case 1:
            pos = &lbl_1_data_5EC[work->stateNo];
            if (fn_1_488C(&base->pos, pos) > 30.0) {
                angle = fn_1_47F0(&base->pos, pos);
                speed = walkSpeed;
                x = speed * sin(M_PI * angle / 180.0);
                z = speed * cos(M_PI * angle / 180.0);
                break;
            }
            base->mode++;
            base->time = 0;
            base->hit.ball.mask &= ~8;
        case 2:
            pos = &lbl_1_data_61C[work->stateNo];
            if (fn_1_488C(&base->pos, pos) > 30.0) {
                angle = fn_1_47F0(&base->pos, pos);
                speed = walkSpeed;
                x = speed * sin(M_PI * angle / 180.0);
                z = speed * cos(M_PI * angle / 180.0);
                break;
            }
            if (work->score == 1) {
                fn_1_8A64(obj);
            }
            fn_1_EFF4(work->stateNo, work->score);
            base->hit.ball.mask |= 8;
            base->hit.ball.unk3C = 1.0f;
            base->mode++;
            base->time = 0;
        case 3:
            if (work->stateNo < 2 && ++base->time < 12) {
                break;
            }
            if (work->score == 1) {
                base->mode = 7;
                base->time = 0;
                break;
            }
            base->mode++;
            base->time = 0;
            base->hit.ball.unk3C = 0.0f;
        case 4:
            if (++base->time < 12) {
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_697C(obj, 1);
            base->shiftF = 1;
            fn_1_8A64(obj);
        case 5:
            base->rot.y = fn_1_4620(base->rot.y, 0.0f, 0.05f);
            if (base->shiftF) {
                break;
            }
            if (++base->time < 4) {
                base->motNo = -1;
                fn_1_697C(obj, 1);
                base->shiftF = 1;
                break;
            }
            base->mode++;
            base->time = 0;
            fn_1_697C(obj, 0);
        case 6:
            if (++base->time < 12) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->hit.ball.unk3C = 1.0f;
        case 7:
            pos = &lbl_1_data_6A0;
            if (fn_1_488C(&base->pos, pos) > 100.0) {
                angle = fn_1_47F0(&base->pos, pos);
                speed = runSpeed;
                x = speed * sin(M_PI * angle / 180.0);
                z = speed * cos(M_PI * angle / 180.0);
                break;
            }
            base->mode++;
            base->time = 0;
            base->hit.ball.mask &= ~4;
        case 8:
            speed = runSpeed;
            z = -speed;
            if (base->pos.z < -500.0) {
                x = speed * (-0.0015 * (base->pos.z - -500.0));
            }
            break;
        default:
            endF = TRUE;
            break;
    }
    base->vel.x += 0.2 * (x - base->vel.x);
    base->vel.z += 0.2 * (z - base->vel.z);
    return endF;
}

void fn_1_B254(OMOBJ *obj)
{
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;

    base->hit.ball.oldPos = *base->hit.ball.pos;
    fn_1_6C2C(obj);
}

BOOL fn_1_B3A0(M620_HIT *hit, M620_HIT *other)
{
    OMOBJ *obj = hit->ball.obj;
    M620_WORK *work = obj->data;
    M620_OBJ *base = &work->obj;

    if (MgSeqModeGet() == 5 && (other->ball.attr != 0 || work->score == 1)) {
        if ((work->index & 1) == 0) {
            work->unk1E8 += 5.0;
        } else {
            work->unk1E8 -= 5.0;
        }
        base->vel.x *= 0.9;
        base->vel.z *= 0.9;
    }
    return TRUE;
}

void fn_1_B48C(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_438[playerNo & 3];
    M620_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        work->state = 1;
    }
}

s32 fn_1_B4D8(void)
{
    s32 num = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_1_B534(i)) {
            num++;
        }
    }
    return num;
}

BOOL fn_1_B534(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_438[playerNo & 3];
    M620_WORK *work;

    if (obj != NULL) {
        work = obj->data;
        if (work->stateNo) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 fn_1_B590(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_438[playerNo & 3];
    s32 num = 0;
    M620_WORK *work;
    M620_OBJ *base;
    float radius;
    M620_OBJ *otherBase;
    s32 i;
    OMOBJ *otherObj;
    M620_WORK *otherWork;
    float x;
    float z;

    if (obj != NULL) {
        work = obj->data;
        base = &work->obj;
        radius = base->hit.cyl.radius + 0.5 * base->hit.cyl.range;
        for (i = 0; i < 35; i++) {
            otherObj = lbl_1_bss_3AC[i];
            if (otherObj != NULL) {
                otherWork = otherObj->data;
                otherBase = &otherWork->obj;
                x = otherBase->pos.x - base->pos.x;
                z = otherBase->pos.z - base->pos.z;
                if (sqrtf(x * x + z * z) < radius) {
                    num++;
                }
            }
        }
    }
    return num;
}

s32 fn_1_B7C4(void)
{
    return lbl_1_bss_3A4;
}
/* @@END@@ */
