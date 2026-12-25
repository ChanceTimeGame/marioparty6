#define _MATH_H
#include "REL/m699Dll/m699.h"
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
HuVecF lbl_1_bss_A1C[2];
Mtx lbl_1_bss_9BC[2];
OMOBJ *lbl_1_bss_9B8;
OMOBJ *lbl_1_bss_7B8[128];
M699_COL lbl_1_bss_4C4[7];
OMOBJ *lbl_1_bss_4C0;

M699_PLAYERPARAM lbl_1_data_688[2] = {
    { 70.0f, 180.0f, 13.333333f, 26.666666f, -2.5f, 11.666667f, 1.2f, 1.5f, 0.45f, 1.3f, 0.9f, -48.0f, 72.0f, 55.0f, 0.0f, 80.0f, 80.0f, 100.0f, 0, 4, 2.0f, 5, 2.0f, 8, 9, 2.0f, 10, 1.5f, 6, 7, 17, 16, 15, 11, 12, 13, 14, 18, 7 },
    { 100.0f, 250.0f, 9.166667f, 36.666668f, -4.1666665f, 26.666666f, 1.5f, 1.8f, 0.4f, 1.35f, 0.8f, -35.0f, 110.0f, 50.0f, 30.0f, 80.0f, 80.0f, 100.0f, 0, 4, 3.0f, 5, 1.5f, 8, 9, 3.0f, 10, 1.0f, 6, 7, 17, 16, 15, 11, 12, 13, 14, 18, 7 },
};
M699_MOTDEF lbl_1_data_7C0[20] = {
    { -1, 0.0f, 0 },
    { 18, 0.0f, 0 },
    { 19, 0.0f, 0 },
    { 20, 0.0f, 0 },
    { 21, 0.0f, 0 },
    { -2 },
};
M699_MOTDEF lbl_1_data_8B0[20] = {
    { 2, 0.2f, HU3D_MOTATTR_LOOP },
    { 5, 0.2f, 0 },
    { -1, 0.0f, 0 },
    { -1, 0.0f, 0 },
    { 3, 0.2f, HU3D_MOTATTR_LOOP },
    { 4, 0.2f, HU3D_MOTATTR_LOOP },
    { -2 },
};
M699_MOTDEF lbl_1_data_9A0[20] = {
    { 7, 0.2f, HU3D_MOTATTR_LOOP },
    { 8, 0.2f, HU3D_MOTATTR_LOOP },
    { -2 },
};
M699_MOTDEF lbl_1_data_A90[20] = {
    { 10, 0.2f, HU3D_MOTATTR_LOOP },
    { 11, 0.2f, HU3D_MOTATTR_LOOP },
    { -2 },
};
HuVecF lbl_1_data_B80[3] = {
    { 0.0f, 0.0f, 0.0f },
    { -500.0f, 0.0f, 0.0f },
    { 500.0f, 0.0f, 0.0f },
};
HuVecF lbl_1_data_BA4 = { 0.0f, 0.0f, -300.0f };
HuVecF lbl_1_data_BB0 = { 500.0f, 100.0f, 1000.0f };
M699_OBJDEF lbl_1_data_BBC[10] = {
    { 1, 0, 1, 0, 1, HU3D_MOTATTR_PAUSE, 0, 15, NULL, NULL, 0.0f, fn_1_10A58 },
    { 1, 0, 1, 1, 1, HU3D_MOTATTR_PAUSE, 0, 16, NULL, NULL, 0.0f, fn_1_10A58 },
    { 1, 0, 0, 0, 2, HU3D_MOTATTR_LOOP, 2, 13, NULL, NULL, 0.0f, fn_1_10EA4 },
    { 1, 0, 0, 1, 3, HU3D_MOTATTR_LOOP, 2, 14, NULL, NULL, 0.0f, fn_1_105C8 },
    { 1, 0, 0, 2, 1, 0, 0, 17, lbl_1_data_7C0, NULL, 0.0f, fn_1_105CC },
    { 1, 0, 2, 0, 5, 0, 1, 22, NULL, &lbl_1_data_BB0, 0.0f, fn_1_114A0 },
    { 1, 0, 4, 0, 4, 0, 1, 1, lbl_1_data_8B0, &lbl_1_data_BA4, 0.0f, fn_1_12574 },
    { 10, 1, 5, 0, 4, 0, 0, 6, lbl_1_data_9A0, NULL, 0.0f, fn_1_138FC },
    { 4, 0, 6, 0, 4, 0, 0, 9, lbl_1_data_A90, NULL, 0.0f, fn_1_138FC },
    { -1 },
};
s32 lbl_1_data_D74[4] = { 1, 2, 3, 4 };

void fn_1_FD3C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    OMOBJ **list;
    M699_OBJMAN *work;
    M699_OBJDEF *def;
    s32 i;

    for (list = lbl_1_bss_7B8, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_FE70);
    lbl_1_bss_9B8 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_OBJMAN));
    work->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_10B8(25), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(work->mdlId, 4);
    for (def = lbl_1_data_BBC; def->num != -1; def++) {
        fn_1_FED4(objman, def);
    }
    lbl_1_bss_4C0 = fn_1_10190(2, 0);
}

void fn_1_FE6C(void)
{
}

void fn_1_FE70(OMOBJ *obj)
{
    M699_OBJMAN *work = obj->data;

    work->unk0 = 0;
    work->cheerTime = 0;
    obj->objFunc = fn_1_FEA4;
}

void fn_1_FEA4(OMOBJ *obj)
{
    M699_OBJMAN *work = obj->data;

    if (work->cheerTime != 0) {
        work->cheerTime--;
    }
}

void fn_1_FED4(OMOBJMAN *objman, M699_OBJDEF *def)
{
    M699_OBJ *base;
    M699_MOTDEF *mot;
    s32 dataNum;
    s32 modelId;
    M699_WORK *work;
    OMOBJ *obj;
    s32 j;
    s32 i;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 19, 0, def->func);
        fn_1_1013C(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M699_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 19; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_4CB0(fn_1_10B8(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_10B8(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        } else {
            modelId = -1;
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 19; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_4DB8(modelId, fn_1_10B8(dataNum));
                }
            }
        }
        if (def->pos != NULL) {
            base->pos = *def->pos;
        }
        work->startPos = base->pos;
        base->rot.y = def->rotY;
        if (modelId >= 0) {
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

void fn_1_1013C(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_7B8, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_10190(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    M699_WORK *work;
    s32 i;

    for (list = lbl_1_bss_7B8, i = 0; i < 128; i++, list++) {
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

void fn_1_10218(OMOBJ *obj, s32 motNo)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    u32 attr;
    s32 modelId;
    s32 motId;
    M699_MOTDEF *mot;

    if (motNo == -1) {
        base->motNo = -1;
        base->motLockF = 0;
    } else if (base->motNo != motNo && motNo < 19) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->motNo = -1;
            base->motLockF = 0;
        } else {
            mot = &work->def->mot[motNo];
            attr = mot->attr;
            modelId = obj->mdlId[0];
            if (base->motNo < 0 || mot->shift == 0.0) {
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, attr);
            }
            if (attr & HU3D_MOTATTR_REV) {
                Hu3DMotionTimeSet(modelId, Hu3DMotionMotionMaxTimeGet(motId));
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_10370(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    if (base->motNo == -1) {
        return TRUE;
    }
    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_10404(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    base->rot.x = base->rot.z = 0.0f;
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
    if (base->motLockF && fn_1_10370(obj)) {
        base->motLockF = 0;
    }
    work->motCnt++;
}

void fn_1_10540(char *name, HuVecF *pos, float *rotY)
{
    OMOBJ *obj = lbl_1_bss_9B8;
    M699_OBJMAN *work = obj->data;
    HSF_OBJECT *hsfObj = Hu3DModelObjPtrGet(work->mdlId, name);

    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.base.pos.x;
        pos->y = hsfObj->mesh.base.pos.y;
        pos->z = hsfObj->mesh.base.pos.z;
        *rotY = hsfObj->mesh.base.rot.y;
    }
}

void fn_1_105C8(OMOBJ *obj)
{
}

void fn_1_105CC(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];

    Hu3DModelAttrSet(modelId, HU3D_ATTR_NOCULL);
    work->count = 0;
    work->seNo = -1;
    work->vol = 0.0f;
    obj->objFunc = fn_1_10648;
}

void fn_1_10648(OMOBJ *obj)
{
    s32 pan;
    M699_WORK *work = obj->data;
    s32 volMax;
    M699_OBJ *base = &work->obj;
    HSF_OBJECT *hsfObj;
    s32 num = 4;
    s32 no;
    s32 modelId = obj->mdlId[0];
    HuVecF pos;
    s32 vol;
    HuVecF pos2D;
    s32 dispF;

    if (base->motNo != -1 && fn_1_10370(obj)) {
        base->motNo = -1;
    }
    if (base->motNo == -1) {
        no = work->count++;
        if (work->count >= num) {
            work->count = 0;
        }
        fn_1_10218(obj, lbl_1_data_D74[no]);
        Hu3DMotionSpeedSet(modelId, 0.5f);
    }
    dispF = FALSE;
    pan = 64;
    vol = volMax = 96;
    hsfObj = Hu3DModelObjPtrGet(modelId, "bus");
    if (hsfObj != NULL) {
        pos.x = hsfObj->mesh.curr.pos.x;
        pos.y = hsfObj->mesh.curr.pos.y;
        pos.z = hsfObj->mesh.curr.pos.z;
        pan = fn_1_39D8(&pos);
        if (pos.y > -100.0) {
            Hu3D3Dto2D(&pos, 1, &pos2D);
            if (pos2D.x >= -150.0 && pos2D.x <= 726.0) {
                dispF = TRUE;
            }
        }
    }
    if (dispF) {
        work->vol += 0.05 * (volMax - work->vol);
    } else {
        work->vol += 0.05 * -work->vol;
    }
    vol = work->vol;
    if (vol <= 1) {
        vol = 0;
    }
    if (vol > volMax) {
        vol = volMax;
    }
    if (work->seNo == -1) {
        if (vol != 0) {
            work->seNo = HuAudFXPlayVolPan(2342, vol, pan);
        }
    } else {
        HuAudFXPanning(work->seNo, pan);
        HuAudFXVolSet(work->seNo, vol);
    }
}

void fn_1_10A58(OMOBJ *obj)
{
    static const M699_FIELDRING ring = { 1, 8, 5, 0, 14, NULL, NULL, NULL, 0, NULL, 42.0f, 5.0f, 0 };
    M699_WORK *work = obj->data;
    M699_FIELDRING *field = (M699_FIELDRING *)&work->obj;

    fn_1_10E10(obj);
    fn_1_18300(work->index);
    work->goalPos = lbl_1_bss_A1C[work->index];
    work->goalPos.x = 0.0f;
    *field = ring;
    field->no = work->index;
    field->pos = &lbl_1_bss_A1C[work->index];
    fn_1_1D734(field);
    obj->objFunc = fn_1_10B88;
}

void fn_1_10B88(OMOBJ *obj)
{
    M699_OBJMAN *man = lbl_1_bss_9B8->data;
    M699_WORK *work = obj->data;
    M699_FIELDRING *field = (M699_FIELDRING *)&work->obj;
    HuVecF ballPos;
    HuVecF pos;
    s32 team;
    s32 point;
    float x;
    float limit;

    if (work->count == 0) {
        if (field->passF) {
            team = work->index ^ 1;
            point = fn_1_14EF0();
            fn_1_1B5A0(team, point);
            fn_1_14F38(team);
            if (fn_1_14FC8() == 0) {
                if (point == 1) {
                    fn_1_10E0(3);
                } else {
                    fn_1_10E0(4);
                }
            } else {
                pos = *fn_1_14778(work->index);
                fn_1_18038(&pos);
                fn_1_10E0(5);
                HuAudFXPlay(2341);
            }
            fn_1_14EB0(2);
            man->cheerTime = 180;
            work->count = 60;
        }
    } else {
        work->count--;
    }
    fn_1_14ACC(&ballPos, NULL);
    x = lbl_1_bss_A1C[work->index].x;
    if (MgSeqModeGet() == 5) {
        limit = (0.0f == work->goalPos.x) ? 200.0 : 300.0;
        if (x < 0.0f) {
            if (ballPos.x > limit) {
                x = 0.0f;
            }
        } else if (ballPos.x < -limit) {
            x = 0.0f;
        }
    }
    if (work->goalPos.x < x) {
        work->goalPos.x += 15.0;
        if (work->goalPos.x > x) {
            work->goalPos.x = x;
        }
    }
    if (work->goalPos.x > x) {
        work->goalPos.x -= 15.0;
        if (work->goalPos.x < x) {
            work->goalPos.x = x;
        }
    }
    fn_1_75C(work->goalPos.x, work->goalPos.y, work->goalPos.z, 100.0f);
    fn_1_10E10(obj);
}

char lbl_1_data_D88[2][8] = { "null_GL", "null_GR" };

void fn_1_10E10(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    s32 no = work->index;
    s32 modelId = obj->mdlId[0];
    Mtx *mtx = &lbl_1_bss_9BC[no];
    HuVecF *pos;

    Hu3DModelObjMtxGet(modelId, lbl_1_data_D88[no], *mtx);
    pos = &lbl_1_bss_A1C[no];
    pos->x = (*mtx)[0][3];
    pos->y = (*mtx)[1][3];
    pos->z = (*mtx)[2][3];
}

void fn_1_10EA4(OMOBJ *obj)
{
    static const M699_FIELDBOX court = { 1, 4, 4, 0, 13, NULL, NULL, NULL, 0, { -950.0f, 0.0f, -570.0f }, { 950.0f, 0.0f, 570.0f } };
    static const M699_FIELDCYL post = { 0, 4, 4, 1, 10, NULL, NULL, NULL, 0, { -198.0f, -200.0f, 0.0f }, 20.0f, 580.0f };
    static const M699_FIELDBOX board = { 1, 4, 4, 3, 12, NULL, NULL, NULL, 0, { -70.0f, 270.0f, -180.0f }, { -50.0f, 480.0f, 180.0f } };
    static const M699_FIELDBOX arm = { 1, 4, 4, 5, 12, NULL, NULL, NULL, 0, { -70.0f, -20.0f, -15.0f }, { -42.0f, 0.0f, 15.0f } };
    M699_COL *list = lbl_1_bss_4C4;

    memset(list, 0, sizeof(lbl_1_bss_4C4));
    *(M699_FIELDBOX *)list = court;
    fn_1_1D734(list++);
    *(M699_FIELDCYL *)list = post;
    ((M699_FIELDCYL *)list)->pos.x = lbl_1_bss_A1C[0].x + post.pos.x;
    fn_1_1D734(list++);
    *(M699_FIELDCYL *)list = post;
    ((M699_FIELDCYL *)list)->no++;
    ((M699_FIELDCYL *)list)->pos.x = lbl_1_bss_A1C[1].x - post.pos.x;
    fn_1_1D734(list++);
    *(M699_FIELDBOX *)list = board;
    ((M699_FIELDBOX *)list)->min.x = lbl_1_bss_A1C[0].x + board.min.x;
    ((M699_FIELDBOX *)list)->max.x = lbl_1_bss_A1C[0].x + board.max.x;
    fn_1_1D734(list++);
    *(M699_FIELDBOX *)list = board;
    ((M699_FIELDBOX *)list)->no++;
    ((M699_FIELDBOX *)list)->min.x = lbl_1_bss_A1C[1].x - board.max.x;
    ((M699_FIELDBOX *)list)->max.x = lbl_1_bss_A1C[1].x - board.min.x;
    fn_1_1D734(list++);
    *(M699_FIELDBOX *)list = arm;
    ((M699_FIELDBOX *)list)->min.x = lbl_1_bss_A1C[0].x + arm.min.x;
    ((M699_FIELDBOX *)list)->max.x = lbl_1_bss_A1C[0].x + arm.max.x;
    ((M699_FIELDBOX *)list)->min.y = lbl_1_bss_A1C[0].y + arm.min.y;
    ((M699_FIELDBOX *)list)->max.y = lbl_1_bss_A1C[0].y + arm.max.y;
    fn_1_1D734(list++);
    *(M699_FIELDBOX *)list = arm;
    ((M699_FIELDBOX *)list)->no++;
    ((M699_FIELDBOX *)list)->min.x = lbl_1_bss_A1C[1].x - arm.max.x;
    ((M699_FIELDBOX *)list)->max.x = lbl_1_bss_A1C[1].x - arm.min.x;
    ((M699_FIELDBOX *)list)->min.y = lbl_1_bss_A1C[1].y + arm.min.y;
    ((M699_FIELDBOX *)list)->max.y = lbl_1_bss_A1C[1].y + arm.max.y;
    fn_1_1D734(list++);
    obj->objFunc = fn_1_105C8;
}

void fn_1_114A0(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    M699_COL *col;

    work->dispF = 1;
    work->point = 2;
    work->seF = 0;
    work->quat.x = 0.0f;
    work->quat.y = 0.0f;
    work->quat.z = 0.0f;
    work->quat.w = 1.0f;
    col = &base->col;
    col->flag = 0;
    col->mask = 28;
    col->type = 1;
    col->no = 0;
    col->shape = 0;
    col->obj = obj;
    col->func = fn_1_12194;
    col->hook = fn_1_120C4;
    col->pos = &base->pos;
    col->vel = &base->vel;
    col->oldPos = base->pos;
    col->radius = 30.0f;
    col->bottom = -30.0f;
    col->top = 30.0f;
    col->moveF = 1.0f;
    fn_1_1D6BC(col);
    obj->objFunc = fn_1_11604;
}

void fn_1_11604(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    M699_OBJ *other;
    M699_OBJ *owner;
    M699_WORK *otherWork;
    OMOBJ *otherObj;
    M699_PLAYERPARAM *param;
    float dx;
    float dz;
    float angle;
    float speed;
    float dist;
    HuVecF goalPos;
    HuVecF homePos;

    switch (work->mode) {
        case 0:
            if (++work->time < 18.0) {
                break;
            }
            otherObj = fn_1_10190(4, 0);
            if (otherObj != NULL) {
                otherWork = otherObj->data;
                other = &otherWork->obj;
                angle = fn_1_5098(&base->pos, &other->pos);
                speed = 20.0f;
                base->vel.x = speed * sin(M_PI * angle / 180.0);
                base->vel.y = 25.0f;
                base->vel.z = speed * cos(M_PI * angle / 180.0);
                work->mode++;
                work->time = 0;
            }
            break;
        case 1:
            if (++work->time < 30.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->seF = 1;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            base->col.flag |= 1;
        case 3:
            if (MgSeqModeGet() != 5) {
                work->dribbleF = 0;
            }
            break;
    }
    owner = work->owner;
    if (owner != NULL) {
        work->ownerTime++;
    }
    if (work->dribbleF) {
        if (owner != NULL) {
            param = &owner->param;
            base->pos.y = 15.0 + fabs(param->ballOfsY * sin(M_PI * owner->dribbleAngle / 180.0));
            base->vel.x = base->vel.y = base->vel.z = 0.0f;
            base->col.moveF = 1.0f;
            angle = 150.0f;
            if (work->dribbleAngle < angle && owner->dribbleAngle >= angle) {
                fn_1_435C(2338, &base->pos);
            }
            angle = 330.0f;
            if (work->dribbleAngle < angle && owner->dribbleAngle >= angle) {
                fn_1_435C(2338, &base->pos);
            }
            work->dribbleAngle = owner->dribbleAngle;
        }
    } else {
        other = work->homeWork;
        if (other != NULL) {
            angle = other->rot.y;
            dist = 75.0f;
            speed = 3.0f;
            homePos.x = other->pos.x + dist * sin(M_PI * angle / 180.0) + other->vel.x * speed;
            homePos.y = other->pos.y;
            homePos.z = other->pos.z + dist * cos(M_PI * angle / 180.0) + other->vel.z * speed;
            angle = fn_1_5098(&base->pos, &homePos);
            dx = base->vel.x;
            dz = base->vel.z;
            if (fabs(fn_1_4FE4(angle, 180.0 * (atan2(dx, dz) / M_PI))) < 90.0) {
                speed = sqrtf(dx * dx + dz * dz);
                dx = speed * sin(M_PI * angle / 180.0);
                dz = speed * cos(M_PI * angle / 180.0);
                base->vel.x += 0.1 * (dx - base->vel.x);
                base->vel.z += 0.1 * (dz - base->vel.z);
            }
        }
        base->vel.y -= 1.0896277777777779;
        PSVECAdd(&base->pos, &base->vel, &base->pos);
        if (base->pos.y < 30.0) {
            base->pos.y = 30.0f;
            if (base->vel.y < 0.0) {
                base->vel.y = 0.7 * -base->vel.y;
                if (base->vel.y < 5.0) {
                    work->homeWork = NULL;
                }
                if (base->vel.y < 1.6666666666666667) {
                    base->vel.x *= 0.98;
                    base->vel.z *= 0.98;
                } else {
                    base->vel.x *= 0.7;
                    base->vel.z *= 0.7;
                }
                if (base->vel.y < 0.8333333333333334) {
                    base->vel.y = 0.0f;
                }
                if (work->seF && base->vel.y > 1.3333333333333333) {
                    fn_1_435C(2338, &base->pos);
                }
                work->point = 2;
                base->col.moveF = 1.0f;
            }
        }
    }
    if (PSVECMag(&base->vel) > 16.666666666666668) {
        fn_1_17EB0(&base->pos, &base->vel);
    }
    if (work->seWait) {
        work->seWait--;
    }
    if (0.0 == base->col.moveF) {
        work->owner = NULL;
        work->ownerTime = 0;
        work->dribbleF = 0;
        base->col.flag |= 1;
        work->dispF = 1;
        switch (work->stopMode) {
            case 0:
                work->stopMode++;
                work->stopTime = 0;
            case 1:
                goalPos = *fn_1_14778((base->pos.x < 0.0) ? 0 : 1);
                dist = fn_1_5230(&base->pos, &goalPos);
                if (dist < 100.0) {
                    base->pos.x = goalPos.x;
                    base->pos.z = goalPos.z;
                    if (base->vel.y > 0.0) {
                        base->vel.y *= 0.3;
                    }
                    if (work->stopTime == 0) {
                        base->col.oldPos.x = base->pos.x;
                        base->col.oldPos.z = base->pos.z;
                    }
                    if (++work->stopTime < 6.0) {
                        break;
                    }
                }
                work->stopMode++;
                work->stopTime = 0;
                break;
            case 2:
                break;
        }
    } else {
        work->stopMode = 0;
        work->stopTime = 0;
    }
}

s32 fn_1_120C4(M699_COL *col, M699_COL *other)
{
    OMOBJ *obj;
    M699_WORK *work;
    M699_OBJ *base;

    if (other->shape != 0) {
        obj = col->obj;
        work = obj->data;
        base = &work->obj;
        if (work->seWait == 0 && PSVECMag(&base->vel) > 0.8333333333333334) {
            switch (other->shape) {
                case 12:
                    fn_1_435C(2340, &base->pos);
                    break;
                case 14:
                    fn_1_435C(2341, &base->pos);
                    break;
                default:
                    fn_1_435C(2338, &base->pos);
                    break;
            }
            work->seWait = 6;
        }
    }
}

void fn_1_12194(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    float dx = base->pos.x - base->col.oldPos.x;
    float dy = base->pos.y - base->col.oldPos.y;
    float dz = base->pos.z - base->col.oldPos.z;
    float dist;
    Quaternion quat;
    HuVecF axis;
    HuVecF up;
    HuVecF dir;

    dy = 0.5 * fabs(dy);
    dx += dy * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    dz += dy * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
    dist = sqrtf(dx * dx + dz * dz);
    if (dist > 0.0) {
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        dir.x = dx;
        dir.y = 0.0f;
        dir.z = dz;
        PSVECNormalize(&dir, &dir);
        PSVECCrossProduct(&up, &dir, &axis);
        C_QUATRotAxisRad(&quat, &axis, dist / 60.0);
        PSQUATMultiply(&quat, &work->quat, &work->quat);
        PSQUATNormalize(&work->quat, &work->quat);
        PSMTXQuat(work->mtx, &work->quat);
        PSMTXCopy(work->mtx, Hu3DData[modelId].mtx);
    }
    Hu3DModelPosSetV(modelId, &base->pos);
    if (MgSeqModeGet() == 5) {
        fn_1_75C(base->pos.x, 30.0f, base->pos.z, 30.0f);
    }
    if (work->dispF) {
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_12574(OMOBJ *obj)
{
    fn_1_10218(obj, 0);
    obj->objFunc = fn_1_126A8;
}

HuVecF lbl_1_data_D98 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_DA4 = { 0.0f, 36.666668f, 3.3333333f };
HuVecF lbl_1_data_DB0 = { 0.0f, 0.0f, -750.0f };

void fn_1_126A8(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    HuVecF ballPos;
    HuVecF ballVel;
    M699_OBJ *owner = fn_1_14ACC(&ballPos, &ballVel);
    float value;

    switch (work->mode) {
        case 0:
            if (fn_1_5230(&base->pos, &ballPos) > 150.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            owner = fn_1_14B68(NULL, 1.0f, NULL, base);
            fn_1_14D50(base, 0);
        case 1:
            if (++work->time < 48.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_10E0(1);
            break;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_10218(obj, 1);
            base->motLockF = 1;
        case 3:
            if (++work->time < 12.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            ballVel = lbl_1_data_DA4;
            owner = fn_1_14B68(NULL, 1.0f, &ballVel, NULL);
            fn_1_435C(2344, &ballPos);
        case 4:
            if (base->motLockF) {
                break;
            }
            work->mode++;
            work->time = 0;
            fn_1_10218(obj, 4);
        case 5:
            if (base->motLockF) {
                break;
            }
            value = -6.6666665f;
            base->vel.z += 0.1 * (value - base->vel.z);
            if (base->pos.z > lbl_1_data_DB0.z) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 6:
            base->vel.z *= 0.1;
            if (++work->time < 12.0) {
                break;
            }
            work->mode++;
            work->time = 0;
            base->vel.z = 0.0f;
        case 7:
            value = base->pos.x - ballPos.x;
            if (fabs(value) < 50.0) {
                value = 0.0f;
                fn_1_10218(obj, 4);
            } else {
                if (value > 0.0) {
                    value = -5.0f;
                } else {
                    value = 5.0f;
                }
                fn_1_10218(obj, 5);
            }
            base->vel.x += 0.05 * (value - base->vel.x);
            value = fn_1_5098(&base->pos, &ballPos);
            base->rot.y = fn_1_4EC8(base->rot.y, value, 0.2f);
            break;
    }
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    if (fn_1_10C0() == 1 && base != owner && (owner != NULL || (ballVel.y < 0.0f && ballPos.y < 150.0))) {
        fn_1_10E0(2);
    }
    if (base == owner) {
        ballPos.x = base->pos.x;
        ballPos.y = 60.0 + base->pos.y;
        ballPos.z = 100.0 + base->pos.z;
        owner = fn_1_14B68(&ballPos, 0.1f, &lbl_1_data_D98, base);
        fn_1_14D50(base, 0);
    }
    fn_1_10404(obj);
}

void fn_1_1317C(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    M699_PLAYERPARAM *param = &base->param;
    s32 no = work->index & 1;
    s32 modelId = obj->mdlId[0];
    M699_COL *col;

    obj->work[0] = no + 4;
    base->teamNo = no;
    base->memberNo = 2;
    base->posNo = base->teamNo + 4;
    base->comF = 1;
    base->comDif = no + 4;
    base->comMode = 0;
    base->itemF = 0;
    if (no == 0) {
        base->itemMdlId = fn_1_4CB0(fn_1_10B8(22));
        Hu3DModelHookSet(modelId, "c005m1-itemhook-r", base->itemMdlId);
    } else {
        base->itemMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_10B8(22), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelLayerSet(base->itemMdlId, 5);
    base->param = lbl_1_data_688[no];
    fn_1_6154(base);
    base->shadowF = 1;
    col = &base->col;
    col->flag = 0;
    col->mask = 23;
    col->type = 2;
    col->no = no;
    col->shape = 0;
    col->obj = obj;
    col->func = fn_1_137A4;
    col->hook = fn_1_AA54;
    col->pos = &base->pos;
    col->vel = &base->vel;
    col->oldPos = base->pos;
    col->radius = param->radius;
    col->bottom = 0.0f;
    col->top = base->param.height;
    col->moveF = 0.0f;
    fn_1_1D6BC(col);
    fn_1_10218(obj, 0);
    obj->objFunc = fn_1_13460;
}

void fn_1_13460(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 no = work->index & 1;
    s32 modelId = obj->mdlId[0];

    base->col.moveF = 1.0f;
    fn_1_F70C(base);
    fn_1_760C(base);
    switch (work->mode) {
        case 0:
            if (fn_1_6990(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 1:
            if (fn_1_6B10(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 2:
            if (fn_1_6C74(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 3:
            if (fn_1_717C(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
        case 4:
            if (fn_1_739C(base)) {
                work->mode++;
                base->mode = 0;
            }
            break;
    }
    fn_1_AD3C(base);
    fn_1_AEF4(base);
    fn_1_13628(obj);
    PSVECAdd(&base->pos, &base->vel, &base->pos);
    if (no == 0) {
        Hu3DModelObjPosGet(modelId, "c005m1-itemhook-r", &base->itemPos);
    } else {
        Hu3DModelObjPosGet(modelId, "g000m0-itemhook_R", &base->itemPos);
        Hu3DModelPosSetV(base->itemMdlId, &base->itemPos);
    }
}

void fn_1_13628(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;

    if (base->nextMotNo != -1) {
        fn_1_10218(obj, base->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], base->nextMotSpeed);
    }
}

void fn_1_137A4(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    fn_1_F740(base, modelId);
    fn_1_10404(obj);
}

char lbl_1_data_E00[10][8] = {
    "kuri01",
    "kuri02",
    "kuri03",
    "kuri04",
    "kuri05",
    "kuri06",
    "kuri07",
    "kuri08",
    "kuri09",
    "kuri10",
};
char lbl_1_data_E50[5][8] = { "kame01", "kame02", "kame03", "kame04", "kame05" };

void fn_1_138FC(OMOBJ *obj)
{
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    switch (work->def->type) {
        case 5:
            fn_1_10540(lbl_1_data_E00[work->index], &base->pos, &base->rot.y);
            break;
        case 6:
            fn_1_10540(lbl_1_data_E50[work->index], &base->pos, &base->rot.y);
            break;
    }
    fn_1_10218(obj, 1);
    Hu3DMotionTimeSet(modelId, ((1.0 / 65536.0) * (float)(s32)(u16)frand()) * (Hu3DMotionMaxTimeGet(modelId) - 1.0));
    obj->objFunc = fn_1_13BB4;
}

void fn_1_13BB4(OMOBJ *obj)
{
    M699_OBJMAN *man = lbl_1_bss_9B8->data;
    M699_WORK *work = obj->data;
    M699_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];
    float speed;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 120.0 + (s32)(180.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        case 1:
            if (--work->time > 0) {
                break;
            }
            work->mode++;
            work->time = 60.0 + (s32)(600.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
            fn_1_10218(obj, 0);
        case 2:
            if (--work->time <= 0) {
                work->mode++;
                work->time = 1;
                break;
            }
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = (work->index & 7) * 5;
            }
            if (man->cheerTime == 0) {
                break;
            }
            work->mode++;
            work->time = (work->index & 7) * 5;
        case 3:
            if (--work->time > 0) {
                break;
            }
            fn_1_10218(obj, 1);
            work->mode++;
            work->time = 120;
        case 4:
            if (MgSeqModeGet() != 5 || --work->time > 0) {
                break;
            }
            work->mode++;
            if (man->cheerTime == 0) {
                work->mode = 2;
                work->time = 60.0 + (s32)(600.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
                fn_1_10218(obj, 0);
                break;
            }
        case 5:
            if (man->cheerTime != 0) {
                break;
            }
            work->mode++;
            work->time = 30.0 + (s32)(120.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        case 6:
            if (MgSeqModeGet() == 5 && --work->time <= 0) {
                work->mode = 2;
                work->time = 120.0 + (s32)(600.0 * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
                fn_1_10218(obj, 0);
            }
            break;
    }
    if (base->motNo == 0) {
        speed = 1.0f;
    } else {
        switch (work->def->type) {
            case 5:
                speed = (man->cheerTime != 0) ? 1.0 : 0.7;
                break;
            case 6:
                speed = (man->cheerTime != 0) ? 2.0 : 1.0;
                break;
            default:
                speed = 1.0f;
                break;
        }
    }
    Hu3DMotionSpeedSet(modelId, speed);
    fn_1_10404(obj);
}

HuVecF *fn_1_14778(s32 no)
{
    return &lbl_1_bss_A1C[no & 1];
}

Mtx *fn_1_14790(s32 no)
{
    return &lbl_1_bss_9BC[no & 1];
}

BOOL fn_1_147A8(HuVecF *pos, float angle, float range, float dist)
{
    M699_WORK *work;
    M699_OBJ *base;
    float dx;
    float dy;
    float dz;
    float value;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        base = &work->obj;
        dx = base->pos.x - pos->x;
        dy = base->pos.y - pos->y;
        dz = base->pos.z - pos->z;
        if (range < 180.0) {
            value = 180.0 * (atan2(dx, dz) / M_PI);
            value = fmodf(value - angle, 360.0);
            if (value < 0.0f) {
                value += 360.0f;
            }
            if (value > range && value < 360.0f - range) {
                return FALSE;
            }
        }
        value = sqrtf(dx * dx + dy * dy + dz * dz);
        if (value > dist) {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

M699_OBJ *fn_1_14ACC(HuVecF *pos, HuVecF *vel)
{
    M699_WORK *work;
    M699_OBJ *base;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        base = &work->obj;
        if (pos != NULL) {
            *pos = base->pos;
        }
        if (vel != NULL) {
            *vel = base->vel;
        }
        return work->owner;
    }
    return NULL;
}

M699_OBJ *fn_1_14B68(HuVecF *pos, float rate, HuVecF *vel, M699_OBJ *owner)
{
    M699_WORK *work;
    M699_OBJ *base;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        base = &work->obj;
        if (pos != NULL) {
            base->pos.x += rate * (pos->x - base->pos.x);
            base->pos.y += rate * (pos->y - base->pos.y);
            base->pos.z += rate * (pos->z - base->pos.z);
        }
        if (vel != NULL) {
            base->vel = *vel;
            if (PSVECMag(vel) > 0.0) {
                base->col.oldPos = base->pos;
            }
        }
        if (owner != NULL) {
            if (work->owner != owner && (work->owner == NULL || work->ownerTime > 5)) {
                work->owner = owner;
                work->ownerTime = 0;
                base->col.flag &= ~1;
                work->point = 2;
                work->unk37C = 0;
                work->dispF = 1;
                work->dribbleAngle = 0.0f;
                work->homeWork = NULL;
            }
        } else {
            work->owner = NULL;
            work->ownerTime = 0;
            work->dribbleF = 0;
            base->col.flag |= 1;
            work->dispF = 1;
        }
        return work->owner;
    }
    return NULL;
}

void fn_1_14D50(M699_OBJ *owner, s32 dribbleF)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        if (owner != NULL && work->owner == owner) {
            work->dribbleF = dribbleF;
        }
    }
}

void fn_1_14DA8(M699_OBJ *owner, s32 no)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        if (owner != NULL && work->owner == owner) {
            work->unk37C = no;
        }
    }
}

void fn_1_14E00(M699_OBJ *owner, s32 dispF)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        if (owner != NULL && work->owner == owner) {
            work->dispF = dispF;
        }
    }
}

void fn_1_14E58(M699_OBJ *owner, M699_OBJ *homeWork)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        if (owner != NULL && work->owner == owner) {
            work->homeWork = homeWork;
        }
    }
}

void fn_1_14EB0(s32 point)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        work->point = point;
    }
}

s32 fn_1_14EF0(void)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        return work->point;
    }
    return 0;
}

void fn_1_14F38(s32 team)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        work->lastTeam = team;
        work->unk380 = work->unk37C;
    }
}

s32 fn_1_14F80(void)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        return work->lastTeam;
    }
    return 0;
}

s32 fn_1_14FC8(void)
{
    M699_WORK *work;

    if (lbl_1_bss_4C0 != NULL) {
        work = lbl_1_bss_4C0->data;
        return work->unk380;
    }
    return 0;
}
