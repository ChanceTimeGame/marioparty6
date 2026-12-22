#define _MATH_H
#include "REL/m626Dll/m626.h"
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

OMOBJ *lbl_1_bss_6C0;
OMOBJ *lbl_1_bss_4C0[128];
OMOBJ *lbl_1_bss_448[30];
M626_HIT lbl_1_bss_310[3];
s32 lbl_1_bss_30C;
s32 lbl_1_bss_308;

M626_PLAYERPARAM lbl_1_data_470[2] = {
    { 50.0f, 150.0f, 1.1f, 0.8f, 8.333333f, 36.666668f, 5.8333335f, 0, 2, 2.0f, 3, 1.0f, 10, 11, 2.0f, 12, 1.0f, 9, 8, 6, 0, 4, 5 },
    { 50.0f, 150.0f, 1.0f, 1.0f, 8.333333f, 36.666668f, 5.8333335f, 0, 2, 2.0f, 3, 1.0f, 10, 11, 2.0f, 12, 1.0f, 9, 8, 6, 0, 4, 5 },
};
M626_MOTDEF lbl_1_data_528[14] = {
    { 12, 0.2f, 0x40000001 },
    { -1, 0.0f, 0 },
    { 13, 0.2f, 0x40000001 },
    { 14, 0.2f, 0x40000001 },
    { 15, 0.2f, 0 },
    { 16, 0.2f, 0 },
    { 17, 0.2f, 0 },
    { 18, 0.2f, 0 },
    { 19, 0.2f, 0 },
    { 20, 0.2f, 0 },
    { 21, 0.2f, 0x40000001 },
    { 22, 0.2f, 0x40000001 },
    { 23, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
M626_MOTDEF lbl_1_data_5D0[15] = {
    { -1, 0.0f, 0 },
    { 5, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
M626_OBJDEF lbl_1_data_684[8] = {
    { 5, 1, 1, 0, 2, 0x40000001, 0, 10, NULL, NULL, 0.0f, fn_1_9974 },
    { 1, 0, 2, 0, 2, 0, 0, 1, NULL, NULL, 0.0f, fn_1_A2AC },
    { 1, 0, 0, 0, 2, 0x40000001, 0, 8, NULL, NULL, 0.0f, fn_1_9564 },
    { 1, 0, 0, 1, 2, 1, 0, 3, NULL, NULL, 0.0f, fn_1_97A8 },
    { 30, 1, 3, 0, 5, 0, 0, 9, NULL, NULL, 0.0f, fn_1_9E18 },
    { 4, 0, 4, 0, 1, 0, 1, 11, lbl_1_data_528, NULL, 0.0f, fn_1_A398 },
    { 5, 1, 5, 0, 0, 0, 0, 4, lbl_1_data_5D0, NULL, 0.0f, fn_1_9A84 },
    { -1 },
};

void fn_1_8C50(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M626_OBJMAN *work;
    M626_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_4C0, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_8D44);
    lbl_1_bss_6C0 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M626_OBJMAN));
    fn_1_9CD4(obj);
    for (def = lbl_1_data_684; def->num != -1; def++) {
        fn_1_8D7C(objman, def);
    }
}

void fn_1_8D40(void)
{
}

void fn_1_8D44(OMOBJ *obj)
{
    obj->objFunc = fn_1_8D54;
}

void fn_1_8D54(OMOBJ *obj)
{
    fn_1_9D24(obj);
}

void fn_1_8D7C(OMOBJMAN *objman, M626_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M626_OBJ *base;
    s32 j;
    s32 modelId;
    s32 dataNum;
    M626_MOTDEF *mot;
    M626_WORK *work;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 13, 0, def->func);
        fn_1_9020(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M626_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M626_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 13; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->loadF) {
            modelId = fn_1_3C94(fn_1_830(def->dataNum));
        } else {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_830(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 13; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_3D9C(modelId, fn_1_830(dataNum));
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

void fn_1_9020(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_4C0, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_9074(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    M626_WORK *work;
    s32 i;

    for (list = lbl_1_bss_4C0, i = 0; i < 128; i++, list++) {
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

void fn_1_90FC(OMOBJ *obj, s32 motNo)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    M626_MOTDEF *mot;
    s32 modelId;
    s32 motId;

    if (base->motNo != motNo && motNo < 13) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->shiftF = 0;
            return;
        }
        mot = &work->def->mot[motNo];
        modelId = obj->mdlId[0];
        if (base->motNo < 0 || 0.0 == mot->shift) {
            Hu3DMotionSet(modelId, motId);
            Hu3DModelAttrSet(modelId, mot->attr);
        } else {
            Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
        }
        base->motNo = motNo;
    }
}

BOOL fn_1_9208(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_9270(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_9074(type, index);
    M626_WORK *work;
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

void fn_1_93AC(OMOBJ *obj)
{
    fn_1_93E4(obj);
    fn_1_94B4(obj);
}

void fn_1_93E4(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    base->rot.x = base->rot.z = 0.0f;
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_94B4(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_9208(obj)) {
            base->shiftF = 0;
            base->unk16C = 0;
        }
    } else {
        base->unk16C = 0;
    }
    work->motCnt++;
}

void fn_1_9560(OMOBJ *obj)
{
}

HuVecF lbl_1_data_7E4 = { 0.0f, -1.0f, 0.0f };

void fn_1_9564(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    if (GWMgTimeGet() == 1) {
        fn_1_C94(modelId, "inf_light2_1_1", 1);
    } else {
        fn_1_C94(modelId, "inf_light2_3", 1);
    }
    fn_1_DD8(&lbl_1_data_7E4);
    fn_1_1ECC(&lbl_1_data_7E4);
    obj->objFunc = fn_1_9614;
}

HuVecF lbl_1_data_80C[3] = {
    { -390.0f, 42.0f, -820.0f },
    { 837.0f, 205.0f, -400.0f },
    { 880.0f, 390.0f, -432.0f },
};

void fn_1_9614(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    HuVecF *base;
    HuVecF pos;

    if (++work->effNo > 2) {
        work->effNo = 0;
    }
    base = &lbl_1_data_80C[work->effNo];
    pos.x = base->x + 40.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    pos.y = base->y + 10.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    pos.z = base->z + 40.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    fn_1_E068(&pos);
}

static const M626_HITMESH lbl_1_rodata_310 = { 1, 0x30, 3, 0, 12 };
static const M626_HITBOX lbl_1_rodata_354 = { 1, 4, 3, 1, 11, NULL, NULL, NULL, { -1000.0f, 0.0f, -1000.0f }, { -50.0f, 0.0f, 1000.0f } };
static const M626_HITBOX lbl_1_rodata_38C = { 1, 8, 3, 2, 11, NULL, NULL, NULL, { 50.0f, 0.0f, -1000.0f }, { 1000.0f, 0.0f, 1000.0f } };

void fn_1_97A8(OMOBJ *obj)
{
    M626_HIT *hit = lbl_1_bss_310;
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    memset(hit, 0, sizeof(lbl_1_bss_310));
    hit->mesh = lbl_1_rodata_310;
    fn_1_10A1C(&hit->mesh, modelId);
    fn_1_10AA8(&hit->mesh);
    fn_1_10610(hit++);
    hit->box = lbl_1_rodata_354;
    fn_1_10610(hit++);
    hit->box = lbl_1_rodata_38C;
    fn_1_10610(hit++);
    obj->objFunc = fn_1_9970;
}

void fn_1_9970(OMOBJ *obj)
{
}

void fn_1_9974(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DMotionTimeSet(modelId, 20.0 * work->index + 5.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000)));
    Hu3DMotionSpeedSet(modelId, 0.3f);
    obj->objFunc = fn_1_9A80;
}

void fn_1_9A80(OMOBJ *obj)
{
}

void fn_1_9A84(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    fn_1_90FC(obj, 1);
    obj->objFunc = fn_1_9BA0;
}

void fn_1_9BA0(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;

    fn_1_9270(1, work->index, "sphere1", &base->pos, &base->rot);
    fn_1_B494(obj);
}

void fn_1_9CD4(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 30; i++) {
        lbl_1_bss_448[i] = NULL;
    }
    lbl_1_bss_30C = 0;
}

void fn_1_9D24(OMOBJ *obj)
{
    M626_OBJMAN *work = obj->data;

    switch (work->unk0) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->unk0++;
            }
            break;
        case 1:
            if (MgSeqModeGet() != 5) {
                work->unk0++;
                lbl_1_bss_30C = 1;
            }
            break;
    }
}

void fn_1_9DB8(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 30; i++) {
        if (lbl_1_bss_448[i] == NULL) {
            lbl_1_bss_448[i] = obj;
            break;
        }
    }
}

HuVecF lbl_1_data_838[2] = {
    { 0.0f, 1.0f, 0.0f },
    { 0.0f, -1.0f, 0.0f },
};
HuVecF lbl_1_data_850 = { 0.0f, 0.0f, 0.0f };

void fn_1_9E18(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    M626_HITCAP *hit;

    hit = &base->hit.cap;
    hit->type = 0;
    hit->mask = 0;
    hit->kind = 1;
    hit->no = work->index;
    hit->attr = 0;
    hit->obj = obj;
    hit->hook = fn_1_93AC;
    hit->hitHook = fn_1_A218;
    hit->pos = &base->pos;
    hit->vel = &base->vel;
    hit->oldPos = lbl_1_data_850;
    hit->mtx = NULL;
    hit->end[0] = lbl_1_data_838[0];
    hit->end[1] = lbl_1_data_838[1];
    hit->radius = 40.0f;
    hit->weight = 1.0f;
    fn_1_10598((M626_HIT *)hit);
    work->shadow.dispF = 0;
    work->shadow.radius = 30.0f;
    work->shadow.pos = &base->pos;
    fn_1_E1D8(&work->shadow);
    fn_1_9DB8(obj);
    Hu3DModelScaleSet(modelId, 1.5f, 1.5f, 1.5f);
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    obj->objFunc = fn_1_9FF8;
}

void fn_1_9FF8(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    switch (work->mode) {
        case 0:
            break;
        case 1:
            work->mode++;
            base->hit.cap.type |= 1;
            base->hit.cap.mask = (base->team == 0) ? 0x60 : 0xA0;
            work->shadow.dispF = 1;
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        case 2:
            if (lbl_1_bss_30C) {
                fn_1_A17C(obj, 20);
                break;
            }
            if (base->pos.y < 20.0) {
                fn_1_A17C(obj, 10);
                break;
            }
            base->vel.x *= 0.99;
            base->vel.y -= 0.5448138888888889;
            base->vel.z *= 0.99;
            PSVECAdd(&base->pos, &base->vel, &base->pos);
            if (PSVECMag(&base->vel) > 33.333333333333336) {
                fn_1_DBC0(&base->pos, &base->vel);
            }
            break;
    }
}

void fn_1_A17C(OMOBJ *obj, s32 num)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    work->mode = 0;
    base->hit.cap.type &= ~1;
    work->shadow.dispF = 0;
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    fn_1_DD48(20, 30.0f, &base->pos);
    fn_1_3340(1802, &base->pos);
}

BOOL fn_1_A218(M626_HIT *hit, M626_HIT *other)
{
    fn_1_A17C(hit->cap.obj, 20);
    return TRUE;
}

void fn_1_A2AC(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    lbl_1_bss_308 = 0;
    Hu3DModelAttrSet(modelId, HU3D_MOTATTR_PAUSE);
    obj->objFunc = fn_1_A318;
}

void fn_1_A318(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    if (work->time == 90) {
        Hu3DModelAttrReset(modelId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionSpeedSet(modelId, 2.0f);
    }
    work->time++;
}

HuVecF lbl_1_data_85C[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 100.0f, 0.0f },
};

void fn_1_A398(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    M626_PLAYERPARAM *param = &base->param;
    s32 index = work->index;
    s32 modelId = obj->mdlId[0];
    M626_HITCAP *hit;

    obj->work[0] = index + 4;
    base->team = 0;
    base->teamNo = index + 1;
    base->posNo = index + 4;
    base->comF = 1;
    base->comDif = 4;
    base->comMode = 0;
    base->itemId = fn_1_3C94(fn_1_830(9));
    Hu3DModelLayerSet(base->itemId, 5);
    Hu3DModelHookSet(modelId, "itemhook_R", base->itemId);
    base->itemF = 0;
    if (GWMgTimeGet() == 1) {
        *param = lbl_1_data_470[1];
        base->comDif++;
    } else {
        *param = lbl_1_data_470[0];
    }
    hit = &base->hit.cap;
    hit->type = 0;
    hit->mask = 0x35;
    hit->kind = 2;
    hit->no = index;
    hit->attr = 0;
    hit->obj = obj;
    hit->hook = fn_1_B494;
    hit->hitHook = fn_1_7050;
    hit->pos = &base->pos;
    hit->vel = &base->vel;
    hit->mtx = &base->mtx;
    hit->end[0] = lbl_1_data_85C[0];
    hit->end[1] = lbl_1_data_85C[1];
    hit->radius = param->radius;
    hit->weight = 1.0f;
    fn_1_10598((M626_HIT *)hit);
    fn_1_4CE4(base);
    fn_1_90FC(obj, 0);
    obj->objFunc = fn_1_A680;
}

void fn_1_A680(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;

    fn_1_8570(base);
    fn_1_6120(base);
    switch (work->mode) {
        case 0:
            if (fn_1_A87C(obj)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 1:
            if (fn_1_57A8(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5C20(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5E88(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_B288(obj);
    if (!base->unk174) {
        if (base->motNo == 2) {
            base->moveDist += PSVECMag(&base->vel);
            if (base->moveDist > 80.0) {
                base->moveDist -= 80.0;
                fn_1_3340(958, &base->pos);
            }
        }
        if (base->motNo == 3) {
            base->moveDist += PSVECMag(&base->vel);
            if (base->moveDist > 180.0) {
                base->moveDist -= 180.0;
                fn_1_3340(959, &base->pos);
            }
        }
    }
    PSVECAdd(&base->pos, &base->vel, &base->pos);
}

char lbl_1_data_87F[4][8] = { "heyho_a", "heyho_b", "heyho_c", "heyho_d" };

s32 fn_1_A87C(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    M626_PLAYERPARAM *param = &base->param;
    BOOL endF = FALSE;
    float angle;
    float speed;
    HuVecF dustPos;

    switch (base->mode) {
        case 0:
            base->mode++;
            base->time = 0;
            work->unk25C = base->pos;
            fn_1_90FC(obj, 2);
        case 1:
            fn_1_9270(2, 0, lbl_1_data_87F[work->index], &base->pos, &base->rot);
            base->pos.y -= 50.0;
            if (++base->time < 6) {
                work->unk268 = base->pos;
            }
            if (fn_1_4118(&base->pos, &work->unk268) < 1.0) {
                break;
            }
            base->mode++;
            base->time = 0;
            work->unk268 = base->pos;
            break;
        case 2:
            fn_1_9270(2, 0, lbl_1_data_87F[work->index], &base->pos, &base->rot);
            base->pos.y -= 50.0;
            if (fn_1_4118(&base->pos, &work->unk268) > 1.0) {
                work->unk268 = base->pos;
                break;
            }
            base->mode++;
            base->time = 0;
            break;
        case 3:
            angle = fn_1_407C(&base->pos, &work->unk25C);
            base->rot.y = fn_1_3EAC(base->rot.y, angle, 0.2f);
            if (++base->time < 12) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->unk174 = 1;
            base->vel.y = 33.333332f;
            fn_1_90FC(obj, 7);
            fn_1_3340(993, &base->pos);
            break;
        case 4:
            if (++base->time < 2) {
                break;
            }
            base->mode++;
            base->time = 0;
            speed = 0.04 * fn_1_4118(&base->pos, &work->unk25C);
            base->vel.x = speed * sin(M_PI * base->rot.y / 180.0);
            base->vel.z = speed * cos(M_PI * base->rot.y / 180.0);
            break;
        case 5:
            base->rot.y = fn_1_3EAC(base->rot.y, 90.0f, 0.05f);
            base->vel.x *= 0.98;
            base->vel.y -= 1.6344416666666668;
            base->vel.z *= 0.98;
            if (base->vel.y > 0.0f || base->pos.y > 0.0f) {
                break;
            }
            base->mode++;
            base->time = 0;
            base->pos.y = 0.0f;
            base->vel.x = 0.0f;
            base->vel.y = 0.0f;
            base->vel.z = 0.0f;
            base->unk174 = 0;
            fn_1_90FC(obj, 0);
            dustPos = base->pos;
            dustPos.y += 10.0;
            CharEffectDustCreate(-1, 1.0f, &dustPos);
            base->hit.cap.type |= 1;
            lbl_1_bss_308++;
            fn_1_3340(187, &base->pos);
        case 6:
            if (MgSeqModeGet() != 5) {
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

void fn_1_B288(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;

    if (base->hitF) {
        fn_1_90FC(obj, 6);
        return;
    }
    if (base->nextMotNo != -1) {
        fn_1_90FC(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_B494(OMOBJ *obj)
{
    M626_WORK *work = obj->data;
    M626_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_85A4(base, modelId);
    fn_1_94B4(obj);
}

/* Throws a free ball (fn_1_9FF8) */
void fn_1_B55C(u32 team, HuVecF *pos, HuVecF *vel, OMOBJ *skipObj)
{
    s32 i;
    OMOBJ *obj;
    M626_WORK *work;
    M626_OBJ *base;

    if (lbl_1_bss_30C) {
        return;
    }
    for (i = 0; i < 30; i++) {
        obj = lbl_1_bss_448[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work->mode != 0) {
            continue;
        }
        base = &work->obj;
        base->team = team;
        base->pos = *pos;
        base->vel = *vel;
        base->hit.cap.skipObj = skipObj;
        work->mode++;
        break;
    }
}

/* The nearest flying ball of a team. Retail bug: a ball outside the view range ends the search with 0. */
s32 fn_1_B62C(u32 team, HuVecF *pos, float rotY, float range, float dist)
{
    M626_OBJ *base;
    s32 i;
    OMOBJ *obj;
    M626_WORK *work;
    float min = 100000.0f;
    s32 ret = -1;
    float dx;
    float dy;
    float dz;
    float value;

    for (i = 0; i < 30; i++) {
        obj = lbl_1_bss_448[i];
        if (obj == NULL) {
            continue;
        }
        work = obj->data;
        if (work->mode == 0) {
            continue;
        }
        base = &work->obj;
        if (base->team != team) {
            continue;
        }
        dx = base->pos.x - pos->x;
        dy = base->pos.y - pos->y;
        dz = base->pos.z - pos->z;
        if (range < 180.0) {
            value = 180.0 * (atan2(dx, dz) / M_PI);
            value = fmodf(value - rotY, 360.0);
            if (value < 0.0f) {
                value += 360.0f;
            }
            if (value > range && value < 360.0f - range) {
                return 0;
            }
        }
        value = sqrtf(dx * dx + dy * dy + dz * dz);
        if (value > dist) {
            continue;
        }
        if (value < min) {
            min = value;
            ret = i;
        }
    }
    return ret;
}

M626_WORK *fn_1_B998(s32 no)
{
    OMOBJ *obj;
    M626_WORK *work;

    if (no < 0 || no >= 30) {
        return NULL;
    }
    obj = lbl_1_bss_448[no];
    if (obj == NULL) {
        return NULL;
    }
    work = obj->data;
    if (work->mode == 0) {
        return NULL;
    }
    return work;
}

s32 fn_1_BA10(void)
{
    return lbl_1_bss_308 >= 4;
}
