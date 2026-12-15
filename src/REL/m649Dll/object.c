#define _MATH_H
#include "REL/m649Dll/m649.h"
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
OMOBJ *lbl_1_bss_59C;
OMOBJ *lbl_1_bss_39C[128];
s32 lbl_1_bss_398;
OMOBJ *lbl_1_bss_368[12];
OMOBJ *lbl_1_bss_338[12];

M649_OBJDEF lbl_1_data_248[12] = {
    { 1, 0, 0, 0, 2, 0x40000001, 0, 4, NULL, NULL, 0.0f, fn_1_728C },
    { 1, 0, 0, 1, 1, 0x40000001, 2, 5, NULL, NULL, 0.0f, fn_1_7288 },
    { 16, 0, 1, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_7300 },
    { 1, 0, 2, 0, 2, 0x40000001, 0, 6, NULL, NULL, 0.0f, fn_1_7C94 },
    { 1, 0, 2, 1, 2, 0x40000001, 0, 7, NULL, NULL, 0.0f, fn_1_7C94 },
    { 2, 0, 3, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_7DD8 },
    { 12, 1, 4, 0, 2, 0x40000001, 0, 8, NULL, NULL, 0.0f, fn_1_7FD4 },
    { 12, 1, 5, 0, 2, 0x40000001, 0, 9, NULL, NULL, 0.0f, fn_1_7FD4 },
    { 8, 1, 6, 0, 5, 0, 0, 15, NULL, NULL, 0.0f, fn_1_80B4 },
    { 8, 1, 7, 0, 5, 0, 0, 16, NULL, NULL, 0.0f, fn_1_80B4 },
    { 4, 0, 8, 0, 4, 0, 0, 1, lbl_1_data_224, NULL, 0.0f, fn_1_8278 },
    { -1 },
};
char lbl_1_data_458[] = "inf_light1";
HuVecF lbl_1_data_464 = { 5.0f, 3.0f, -5.0f };
char lbl_1_data_470[] = "itemhook_L";
HuVecF lbl_1_data_47C[6] = {
    { -500.0f, 0.0f, -200.0f },
    { -300.0f, 0.0f, -200.0f },
    { -300.0f, 0.0f, 400.0f },
    { 500.0f, 0.0f, 50.0f },
    { 320.0f, 0.0f, 50.0f },
    { 320.0f, 0.0f, -500.0f },
};
M649_PATH lbl_1_data_4C4[3] = {
    { 180, { 0, 1, 2, -1 } },
    { 630, { 3, 4, 5, -1 } },
    { -1 },
};
s32 lbl_1_data_524[5] = { 0, 210, 480, 690, 0 };

void fn_1_6990(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M649_OBJMAN *work;
    M649_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_6A88);
    lbl_1_bss_59C = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_OBJMAN));
    work->side = frand() & 1;
    for (def = lbl_1_data_248; def->num != -1; def++) {
        fn_1_6A9C(objman, def);
    }
}

void fn_1_6A84(void)
{
}

void fn_1_6A88(OMOBJ *obj)
{
    obj->objFunc = fn_1_6A98;
}

void fn_1_6A98(OMOBJ *obj)
{
}

void fn_1_6A9C(OMOBJMAN *objman, M649_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M649_WORK *work;
    M649_OBJ *base;
    s32 j;
    s32 modelId;
    M649_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 2, 0, def->func);
        fn_1_6D5C(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M649_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 2; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_48DC(fn_1_1210(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_1210(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        } else {
            modelId = -1;
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 2; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_49E4(modelId, fn_1_1210(dataNum));
                }
            }
        }
        if (def->pos != NULL) {
            base->pos = *def->pos;
        }
        work->startPos = base->pos;
        base->rot.y = def->rotY;
        if (modelId >= 0) {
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
}

void fn_1_6D5C(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_6DB0(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M649_WORK *work;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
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

void fn_1_6E38(OMOBJ *obj, s32 motNo)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId;
    s32 motId;
    M649_MOTDEF *mot;

    if (base->motNo != motNo && motNo < 2) {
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

BOOL fn_1_6F44(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6FAC(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_6DB0(type, index);
    M649_WORK *work;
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

void fn_1_70E8(OMOBJ *obj)
{
    fn_1_7120(obj);
    fn_1_71DC(obj);
}

void fn_1_7120(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_71DC(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_6F44(obj)) {
            base->shiftF = 0;
            base->unk88 = 0;
        }
    } else {
        base->unk88 = 0;
    }
    work->motCnt++;
}

void fn_1_7288(OMOBJ *obj)
{
}

/* Retail declares this with a third argument here; its definition takes two and never reads it. */
void fn_1_1664(s32 modelId, char *name, s32 flag);

void fn_1_728C(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    lbl_1_bss_398 = 0;
    fn_1_1664(modelId, lbl_1_data_458, 1);
    obj->objFunc = fn_1_72FC;
}

void fn_1_72FC(OMOBJ *obj)
{
}

#pragma dont_inline on
void fn_1_7300(OMOBJ *obj)
{
    OMOBJ *manObj = lbl_1_bss_59C;
    M649_OBJMAN *man = manObj->data;
    M649_WORK *work = obj->data;
    s32 index = work->index;
    s32 laneNo = (index >> 2) & 3;
    M649_LANE *lane;
    float x;
    float z;
    float speed;
    float first;
    s32 num;
    float y;
    float step;
    s32 i;
    M649_LANEENTRY *entry;
    s32 type;

    lane = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_LANE), HU_MEMNUM_OVL);
    work->lane = lane;
    memset(lane, 0, sizeof(M649_LANE));
    if ((index & 1) == 0) {
        x = -170.0f;
        if (man->side == 0) {
            speed = 4.1666665f;
            first = 1350.0f;
        } else {
            speed = 2.0f;
            first = 650.0f;
        }
        num = abs((s32)(1800.0f * speed / 400.0f));
    } else {
        x = 170.0f;
        if (man->side != 0) {
            speed = -4.1666665f;
            first = -1350.0f;
        } else {
            speed = -2.0f;
            first = -650.0f;
        }
        num = abs((s32)(1800.0f * speed / 400.0f)) + 1;
    }
    lane->type = index;
    lane->pos = 0.0f;
    lane->speed = 0.0f;
    lane->targetSpeed = speed;
    lane->laneNo = laneNo;
    lane->charNo = fn_1_6958(laneNo);
    lane->count = 0;
    if ((index & 3) >= 2) {
        lane->animNo = 0;
        y = 115.0f;
    } else {
        lane->animNo = -1;
        y = 105.0f;
    }
    z = 0.0f;
    if (speed > 0.0f) {
        step = 400.0f;
    } else {
        step = -400.0f;
    }
    for (i = 0; i < 64; i++) {
        entry = &lane->entry[i];
        entry->x = x;
        entry->y = y;
        entry->z = z;
        if (i < num) {
            if (lane->animNo == -1) {
                lane->count++;
                entry->active = 1;
                type = 0;
                if (i == 0) {
                    z += first;
                }
                if ((index & 1) == 0) {
                    if (i == 0) {
                        type = 1;
                    }
                } else {
                    if (i == 0) {
                        type = -1;
                    }
                    if (i == 1) {
                        type = 1;
                    }
                }
                if (i == num - 1) {
                    type = 1;
                }
                switch (type) {
                    case 0:
                        entry->z = z + 100.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                        break;
                    case 1:
                        entry->z = z;
                        break;
                }
            }
            if (type != -1) {
                z += step;
            }
        }
    }
    fn_1_A0BC(lane);
    obj->objFunc = fn_1_76DC;
}
#pragma dont_inline reset

void fn_1_76DC(OMOBJ *obj)
{
    OMOBJ *manObj = lbl_1_bss_59C;
    M649_OBJMAN *man = manObj->data;
    M649_WORK *work = obj->data;
    M649_LANE *lane = work->lane;

    switch (work->mode) {
        case 0:
            if (work->index == 0) {
                fn_1_78D0();
            }
            work->mode++;
            work->seNo[0] = work->seNo[1] = -1;
        case 1:
            if (!lbl_1_bss_398) {
                return;
            }
            work->mode++;
            lane->timer = 60;
        case 2:
            if (lane->timer != 0) {
                break;
            }
            if (work->index == 0) {
                if (man->side == 0) {
                    work->seNo[0] = HuAudFXPlayPan(0x7EA, 0x30);
                    work->seNo[1] = HuAudFXPlayPan(0x7EB, 0x50);
                } else {
                    work->seNo[0] = HuAudFXPlayPan(0x7EB, 0x30);
                    work->seNo[1] = HuAudFXPlayPan(0x7EA, 0x50);
                }
            }
            work->mode++;
    }
    if (lane->timer != 0) {
        lane->timer--;
        lane->speed = 0.0f;
    } else {
        lane->speed += 0.05 * (lane->targetSpeed - lane->speed);
        lane->pos += lane->speed;
    }
    if (MgSeqModeGet() == 9 && work->index == 0) {
        if (work->seNo[0] != -1) {
            HuAudFXFadeOut(work->seNo[0], 1000);
            work->seNo[0] = -1;
        }
        if (work->seNo[1] != -1) {
            HuAudFXFadeOut(work->seNo[1], 1000);
            work->seNo[1] = -1;
        }
    }
}

void fn_1_78D0(void)
{
    M649_LANE *laneA;
    M649_LANE *laneB;
    s32 i;
    OMOBJ *objA;
    OMOBJ *objB;
    M649_WORK *workA;
    M649_LANEENTRY *entA;
    float speedA;
    float baseA;
    M649_WORK *workB;
    M649_LANEENTRY *entB;
    float speedB;
    float baseB;
    s32 last;
    s32 timeA;
    s32 timeB;

    for (i = 0; i < 4; i++) {
        objA = fn_1_6DB0(1, i * 4);
        workA = objA->data;
        laneA = workA->lane;
        entA = laneA->entry;
        speedA = laneA->targetSpeed;
        if (0.0 == speedA) {
            speedA = 0.001f;
        }
        baseA = 30.0 * laneA->targetSpeed;
        objB = fn_1_6DB0(1, i * 4 + 1);
        workB = objB->data;
        laneB = workB->lane;
        entB = laneB->entry;
        speedB = laneB->targetSpeed;
        if (0.0 == speedB) {
            speedB = 0.001f;
        }
        baseB = 30.0 * laneB->targetSpeed;
        last = abs((s32)(entB->z / speedB));
        entB++;
        while (TRUE) {
            if (!entA->active) {
                break;
            }
            if (!entB->active) {
                break;
            }
            timeA = abs((s32)(entA->z / speedA));
            timeB = abs((s32)(entB->z / speedB));
            if (timeA < timeB) {
                if (timeA < 30.0 + last) {
                    entA->z = baseA + last * speedA;
                }
                last = timeA;
                entA++;
            } else {
                if (timeB < 30.0 + last) {
                    entB->z = baseB + last * speedB;
                }
                last = timeB;
                entB++;
            }
        }
    }
}

void fn_1_7C94(OMOBJ *obj)
{
    obj->objFunc = fn_1_7CA4;
}

void fn_1_7CA4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];
    s32 index = work->index & 1;
    OMOBJ *laneObj = fn_1_6DB0(1, index);
    M649_WORK *laneWork;
    M649_LANE *lane;
    float speed;

    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        speed = lane->speed / 2.3583333333333334;
        if (speed >= 0.0) {
            Hu3DModelAttrReset(modelId, 0x40000004);
            Hu3DMotionSpeedSet(modelId, speed);
        } else {
            Hu3DModelAttrSet(modelId, 0x40000004);
            Hu3DMotionSpeedSet(modelId, -speed);
        }
    }
}

void fn_1_7DD8(OMOBJ *obj)
{
    obj->objFunc = fn_1_7DE8;
}

void fn_1_7DE8(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s32 i;
    OMOBJ *laneObj;
    M649_WORK *laneWork;
    M649_LANE *lane;
    OMOBJ **list;
    OMOBJ *markObj;
    s32 num;
    s32 j;
    M649_LANEENTRY *entry;
    float z;
    s32 modelId;

    for (i = 0; i < 4; i++) {
        laneObj = fn_1_6DB0(1, work->index + i * 4);
        if (laneObj != NULL) {
            laneWork = laneObj->data;
            lane = laneWork->lane;
            num = 0;
            if (work->index == 0) {
                list = &lbl_1_bss_368[i * 3];
            } else {
                list = &lbl_1_bss_338[i * 3];
            }
            for (j = 0; j < 64; j++) {
                entry = &lane->entry[j];
                if (entry->active) {
                    z = entry->z - lane->pos;
                    if (!(z < -480.0) && !(z > 480.0)) {
                        markObj = *list++;
                        modelId = markObj->mdlId[0];
                        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
                        Hu3DModelPosSet(modelId, entry->x, entry->y, z);
                        if (++num >= 3) {
                            break;
                        }
                    }
                }
            }
            for (; num < 3; num++) {
                markObj = *list++;
                modelId = markObj->mdlId[0];
                Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_7FD4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->camNo = work->index / 3;
    Hu3DModelCameraSet(modelId, fn_1_1218(base->camNo));
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    if (work->def->type == 4) {
        lbl_1_bss_368[work->index] = obj;
    } else {
        lbl_1_bss_338[work->index] = obj;
    }
    obj->objFunc = fn_1_80B0;
}

void fn_1_80B0(OMOBJ *obj)
{
}

void fn_1_80B4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->camNo = work->index / 2;
    Hu3DModelCameraSet(modelId, fn_1_1218(base->camNo));
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, 0x40000002);
    obj->objFunc = fn_1_8154;
}

void fn_1_8154(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    switch (work->mode) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId, 0x40000002);
            Hu3DMotionTimeSet(modelId, 0.0f);
            work->mode++;
        case 2:
            base->pos.z -= *work->speed;
            Hu3DModelPosSetV(modelId, &base->pos);
            if (fn_1_6F44(obj)) {
                Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(modelId, 0x40000002);
                work->mode = 0;
            }
    }
}

void fn_1_8278(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    M649_SHADOW *shadow = &work->shadow;
    s32 modelId = obj->mdlId[0];
    u32 camBit;

    base->camNo = work->index & 3;
    camBit = fn_1_1218(base->camNo);
    Hu3DModelCameraSet(modelId, camBit);
    work->itemMdlId = fn_1_48DC(fn_1_1210(14));
    Hu3DModelCameraSet(work->itemMdlId, camBit);
    Hu3DModelLayerSet(work->itemMdlId, 4);
    Hu3DModelHookSet(modelId, lbl_1_data_470, work->itemMdlId);
    Hu3DModelPosSet(work->itemMdlId, 0.0f, 25.0f, 0.0f);
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, 0x40000002);
    shadow->dispF = 0;
    shadow->camNo = base->camNo;
    shadow->radius = 50.0f;
    shadow->pos = &base->pos;
    shadow->ofs = &lbl_1_data_464;
    fn_1_A018(shadow);
    obj->objFunc = fn_1_83BC;
}

void fn_1_83BC(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    float speed = 5.0f;
    s32 modelId = obj->mdlId[0];
    M649_PATH *path;
    s32 *node;
    HuVecF *target;
    float angle;
    float dist;
    float velX;
    float velZ;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = lbl_1_data_524[base->camNo];
        case 1:
            for (path = lbl_1_data_4C4; path->time >= 0; path++) {
                if (path->time == work->time) {
                    work->mode++;
                    work->node = path->node;
                    break;
                }
            }
            break;
        case 2:
            work->mode++;
            node = work->node;
            base->pos = lbl_1_data_47C[*node];
            base->vel.x = base->vel.z = 0.0f;
            base->rot.y = 0.0f;
            node++;
            work->node = node;
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId, 0x40000002);
            fn_1_6E38(obj, 1);
            work->shadow.dispF = 1;
        case 3:
            node = work->node;
            target = &lbl_1_data_47C[*node];
            angle = fn_1_4CC4(&base->pos, target);
            dist = fn_1_4D60(&base->pos, target);
            base->rot.y = fn_1_4AF4(base->rot.y, angle, 0.1f);
            velX = speed * sin(M_PI * angle / 180.0);
            velZ = speed * cos(M_PI * angle / 180.0);
            base->vel.x += 0.2 * (velX - base->vel.x);
            base->vel.z += 0.2 * (velZ - base->vel.z);
            PSVECAdd(&base->pos, &base->vel, &base->pos);
            if (dist > 20.0) {
                fn_1_70E8(obj);
            } else {
                node++;
                if (*node >= 0) {
                    work->node = node;
                } else {
                    work->mode = 1;
                    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(modelId, 0x40000002);
                    work->shadow.dispF = 0;
                }
            }
    }
    if (fn_1_1234() == 0) {
        if (++work->time > 900) {
            work->time = 0;
        }
    }
}

static const s32 lbl_1_rodata_2C8[4] = { 0x7E2, 0x7E3, 0x7E4, 0x7E5 };
static const s32 lbl_1_rodata_2D8[4] = { 0x7E6, 0x7E7, 0x7E8, 0x7E9 };

void fn_1_88FC(s32 playerNo, s32 side)
{
    s32 index = playerNo * 4 + side + 2;
    s32 hitF = FALSE;
    s32 hit = FALSE;
    OMOBJ *laneObj;
    M649_WORK *laneWork;
    M649_LANE *lane;
    M649_LANEENTRY *entry;
    float pos;
    HuVecF hitPos;
    float *speed;
    s32 i;
    float z;

    if (lbl_1_bss_398 != 0 || playerNo == 0) {
        HuAudFXPlay(lbl_1_rodata_2C8[playerNo]);
    }
    laneObj = fn_1_6DB0(1, index);
    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        lane->timer = 0;
        if (lane->count >= 64) {
            lane->count = 0;
        }
        entry = &lane->entry[lane->count++];
        entry->active = 1;
        entry->z = pos = lane->pos;
        hitPos.x = entry->x;
        hitPos.y = entry->y;
        hitPos.z = 0.0f;
        speed = &lane->speed;
        laneObj = fn_1_6DB0(1, index - 2);
        if (laneObj != NULL) {
            laneWork = laneObj->data;
            lane = laneWork->lane;
            lane->timer = 0;
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active && !entry->hit) {
                    z = entry->z - pos;
                    if (z > -35.0 && z < 35.0) {
                        hitF = TRUE;
                        hit = TRUE;
                        entry->hit = 1;
                        if (lbl_1_bss_398 != 0 || playerNo == 0) {
                            HuAudFXPlay(lbl_1_rodata_2D8[playerNo]);
                        }
                    }
                    if (hit) {
                        fn_1_A5A4(playerNo, hit);
                        break;
                    }
                }
            }
        }
        fn_1_8C2C(hitF, playerNo, &hitPos, speed);
        if (hitF == TRUE) {
            fn_1_A168(playerNo, &hitPos, speed, 6);
        }
    }
    if (playerNo == 0) {
        lbl_1_bss_398 = 1;
    }
}

void fn_1_8C2C(s32 hitF, s32 playerNo, HuVecF *pos, float *speed)
{
    OMOBJ *effObj;
    s32 type = hitF + 6;
    s32 index = playerNo * 2;
    s32 i;
    M649_WORK *effWork;

    for (i = 0; i < 2; i++, index++) {
        effObj = fn_1_6DB0(type, index);
        if (effObj != NULL) {
            effWork = effObj->data;
            if (effWork->mode == 0) {
                effWork->mode++;
                effWork->obj.pos = *pos;
                effWork->speed = speed;
                return;
            }
        }
    }
}

s32 fn_1_8D20(u32 playerNo, s32 side, s32 time)
{
    s32 index = side + playerNo * 4;
    OMOBJ *laneObj = fn_1_6DB0(1, index);
    M649_WORK *laneWork;
    M649_LANE *lane;
    float target;
    s32 i;
    M649_LANEENTRY *entry;
    float z;
    float ratio;

    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        target = lane->pos + lane->speed * time;
        if (0.0 == lane->speed) {
            return 0;
        }
        if (lane->speed < 0.0) {
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active) {
                    z = entry->z;
                    if (z < target) {
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active) {
                    z = entry->z;
                    if (z > target) {
                        break;
                    }
                }
            }
        }
        if (i >= 64) {
            return -600;
        }
        ratio = fabs((z - lane->pos) / lane->speed);
        return 0.5 + ratio;
    }
    return 0;
}
