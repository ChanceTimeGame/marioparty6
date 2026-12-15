/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

OMOBJ *lbl_1_bss_C0;


typedef struct M646Com_s {
    /* 0x00 */ OMOBJ *obj;
    /* 0x04 */ s32 comF;
} M646COM;

typedef struct M646ComTarget_s {
    /* 0x00 */ M646TARGET *target;
    /* 0x04 */ s16 row;
    /* 0x08 */ float x;
    /* 0x0C */ float y;
} M646COMTARGET;

typedef struct M646ComWork_s {
    /* 0x000 */ M646COM *com[4];
    /* 0x010 */ s16 mode;
    /* 0x014 */ s32 timer;
    /* 0x018 */ M646COMTARGET target[17];
    /* 0x128 */ s32 targetNum;
    /* 0x12C */ M646COMTARGET *rowTarget[5][12];
    /* 0x21C */ s32 rowNum[5];
    /* 0x230 */ s32 lockNum;
    /* 0x234 */ s32 demoEndF;
    /* 0x238 */ s32 endF;
} M646COMWORK; /* size 0x23C */

typedef struct M646ComParam_s {
    /* 0x00 */ s16 rangeMul;
    /* 0x02 */ s16 wait;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
} M646COMPARAM;


void fn_1_9978(OMOBJ *obj);
void fn_1_99A4(OMOBJ *obj);
void fn_1_9CD8(OMOBJ *obj);
void fn_1_9E3C(OMOBJ *obj);
void fn_1_9F80(OMOBJ *obj);
void fn_1_A124(void);
void fn_1_A158(void);
s32 fn_1_A34C(M646COM *com);
void fn_1_A4E8(M646COM *com);
void fn_1_A85C(M646COM *com, M646COMTARGET *comTarget);
M646COMTARGET *fn_1_A8E0(M646COM *com);
M646COMTARGET *fn_1_ABB0(M646COM *com);
M646COMTARGET *fn_1_AE64(M646COM *com);
M646COMTARGET *fn_1_B07C(M646COM *com);
float fn_1_B2BC(M646COM *com);
int abs(int x);

M646COMPARAM lbl_1_data_1DC8[4] = { { 50, 40, 560, 0 }, { 60, 30, 720, 0 }, { 60, 10, 1661, 0 }, { 50, 5, 2350, 0 } };

void fn_1_98E0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646COMWORK *work;

    obj = lbl_1_bss_C0 = omAddObjEx(objman, 70, 0, 0, -1, fn_1_9978);
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COMWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M646COMWORK));
}

void fn_1_9978(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    work->mode = 0;
    obj->objFunc = fn_1_99A4;
}

#pragma dont_inline on
void fn_1_99A4(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    s16 i;
    HuVecF pos;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 2) {
                work->demoEndF = 0;
                work->mode++;
            }
            break;
        case 1:
            fn_1_1E4(0);
            for (i = 0; i < 4; i++) {
                fn_1_81FC(i, &pos);
                fn_1_59E0(i, &pos);
            }
            work->timer = 0;
            work->mode++;
            break;
        case 2:
            if (fn_1_2CC()) {
                work->mode++;
            }
            break;
        case 3:
            fn_1_5850(0);
            work->mode++;
            break;
        case 4:
            if (fn_1_57DC(0)) {
                fn_1_5964(0, 1);
                work->mode++;
            }
            break;
        case 5:
            fn_1_589C(0);
            work->timer = 0;
            work->mode++;
            break;
        case 6:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 7:
            fn_1_5850(1);
            work->mode++;
            break;
        case 8:
            if (fn_1_57DC(1)) {
                fn_1_5964(1, 1);
                work->mode++;
            }
            break;
        case 9:
            fn_1_589C(1);
            work->timer = 0;
            work->mode++;
            break;
        case 10:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 11:
            fn_1_5850(2);
            work->mode++;
            break;
        case 12:
            if (fn_1_57DC(2)) {
                fn_1_5964(2, 1);
                work->mode++;
            }
            break;
        case 13:
            fn_1_589C(2);
            work->timer = 0;
            work->mode++;
            break;
        case 14:
            if (work->timer > 22) {
                work->mode++;
            }
            break;
        case 15:
            fn_1_5850(3);
            work->mode++;
            break;
        case 16:
            if (fn_1_57DC(3)) {
                fn_1_5964(3, 1);
                work->mode++;
            }
            break;
        case 17:
            fn_1_589C(3);
            work->timer = 0;
            work->mode++;
            break;
        case 18:
            if (work->timer > 32) {
                work->mode++;
            }
            break;
        case 19:
            work->demoEndF = 1;
            work->mode++;
            break;
        case 20:
            if (MgSeqModeGet() == 3) {
                work->mode = 0;
                obj->objFunc = fn_1_9CD8;
            }
            break;
    }
    work->timer++;
}
#pragma dont_inline reset

void fn_1_9CD8(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    M646COM **com = NULL;
    s32 i = 0;

    if (MgSeqModeGet() > 5) {
        work->mode = 0;
        obj->objFunc = fn_1_9E3C;
    }
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
            }
            break;
        case 1:
            fn_1_A124();
            fn_1_A158();
            work->mode++;
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_A34C(*com)) {
                    fn_1_A4E8(*com);
                }
            }
            work->mode++;
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_A34C(*com)) {
                    work->mode = 1;
                }
            }
            break;
    }
}

#pragma dont_inline on
void fn_1_9E3C(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    M646COM **com = NULL;
    s32 i;
    s32 num;

    switch (work->mode) {
        case 0:
            work->endF = 0;
            if (MgSeqModeGet() == 7) {
                for (i = 0; i < 4; i++) {
                    com = &work->com[i];
                    fn_1_5634((*com)->obj);
                }
                work->mode++;
            }
            break;
        case 1:
            num = 0;
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                if (!fn_1_5694((*com)->obj)) {
                    num++;
                }
            }
            if (num == 4) {
                work->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                com = &work->com[i];
                fn_1_5A64((*com)->obj, 0);
            }
            work->endF = 1;
            work->mode = 0;
            obj->objFunc = fn_1_9F80;
            break;
    }
}

void fn_1_9F80(OMOBJ *obj)
{
    M646COMWORK *work = obj->data;
    s32 i = 0;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 8) {
                if (!_CheckFlag(0x30002)) {
                    fn_1_55A0();
                    if (!fn_1_9380()) {
                        HuAudJinglePlay(67);
                    }
                    else {
                        HuAudJinglePlay(69);
                    }
                }
                work->mode++;
            }
            break;
        case 1:
            break;
    }
}
#pragma dont_inline reset

void fn_1_A028(OMOBJ *obj)
{
    M646PLAYERWORK *player = obj->data;
    s32 *comF = &player->type;
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COM **com = &work->com[player->playerNo];

    if (work->mode == 0) {
        *com != NULL;
        *com = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646COM), HU_MEMNUM_OVL);
        if (*com) {
            (*com)->obj = obj;
            (*com)->comF = *comF;
        }
    }
}

s32 fn_1_A0D4(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    return work->demoEndF;
}

s32 fn_1_A0FC(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    return work->endF;
}

void fn_1_A124(void)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    work->targetNum = 0;
    work->lockNum = 0;
}

void fn_1_A158(void)
{
    M646STAGEWORK *tgtWork = lbl_1_bss_80->data;
    M646STAGEPART *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    M646COLLCYL *coll = NULL;
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *comTarget = NULL;
    s32 loopF = TRUE;
    s16 grpNo;
    s32 row;
    s16 j;
    M646TARGET *target;

    memset(work->rowTarget, 0, sizeof(work->rowTarget));
    memset(work->rowNum, 0, sizeof(work->rowNum));
    while (loopF) {
        for (grpNo = 1; grpNo < 6; grpNo++) {
            grp = &tgtWork->part[grpNo];
            data = &lbl_1_data_1AB4[grp->type];
            for (row = 0; row < 5; row++) {
                rowData = &data->row[row];
                for (j = 0; j < grp->num[row]; j++) {
                    target = &grp->target[row][j];
                    if (target->hitCnt != 0 || target->lockF != 0) {
                        continue;
                    }
                    comTarget = &work->target[work->targetNum];
                    comTarget->target = target;
                    coll = &target->coll;
                    if (coll->xf.pos.y > 620.0f || coll->xf.pos.y < 176.0f) {
                        continue;
                    }
                    comTarget->row = row;
                    comTarget->target->lockF = 0;
                    work->targetNum++;
                    work->rowTarget[row][work->rowNum[row]] = comTarget;
                    work->rowNum[row]++;
                    if (work->targetNum >= 17) {
                        loopF = FALSE;
                        break;
                    }
                }
            }
        }
        loopF = FALSE;
    }
}

s32 fn_1_A34C(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646PLAYERWORK *player;

    if (com->comF) {
        player = com->obj->data;
        if (!player->comAimF && !player->comMoveF) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_A3AC(M646COM *com, M646COMTARGET *comTarget)
{
    M646PLAYERWORK *player = com->obj->data;
    s32 range;

    comTarget->target = NULL;
    comTarget->row = 0;
    range = 813;
    comTarget->x = frand() % range;
    comTarget->x += -404.0f;
    range = 412;
    comTarget->y = frand() % range;
    comTarget->y += 192.0f;
    player->comWait = lbl_1_data_1DC8[player->comDif].wait;
    player->comOfsX = player->comOfsY = 0.0f;
    player->comRange = 10.0f;
}

void fn_1_A4E8(M646COM *com)
{
    M646COMTARGET *result = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COMTARGET local = { 0 };
    s16 n;

    switch (player->comDif) {
        case 0:
            if (player->comWait > 0) {
                player->comWait--;
                result = NULL;
            }
            n = player->comShotNum % 5;
            if (n == 0) {
                fn_1_A3AC(com, &local);
                result = &local;
            }
            else {
                result = fn_1_A8E0(com);
            }
            break;
        case 1:
            if (player->comWait > 0) {
                player->comWait--;
                result = NULL;
            }
            n = player->comShotNum % 3;
            if (n == 0) {
                fn_1_A3AC(com, &local);
                result = &local;
            }
            else {
                result = fn_1_ABB0(com);
            }
            break;
        case 2:
            result = fn_1_AE64(com);
            break;
        case 3:
            result = fn_1_B07C(com);
            break;
    }
    if (result) {
        fn_1_A85C(com, result);
    }
}

void fn_1_A85C(M646COM *com, M646COMTARGET *comTarget)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646PLAYERWORK *player = com->obj->data;
    M646TARGET *target = comTarget->target;

    player->comTarget = comTarget->target;
    player->comAimF = 1;
    player->comMoveF = 1;
    player->comX = comTarget->x;
    player->comY = comTarget->y;
    if (target) {
        target->lockF = 1;
    }
    work->lockNum++;
}

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_A8E0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    s16 odd = player->comShotNum % 2;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
    for (row = 0; row < 4; row++) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = frand() % 50;
            player->comOfsY = frand() % 40;
            return best;
        }
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_ABB0(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    if (player->comWait > 0) {
        return NULL;
    }
    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
    for (row = 0; row < 4; row++) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = frand() % 30;
            player->comOfsY = frand() % 30;
            return best;
        }
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_AE64(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    s16 row = 0;
    s16 j = 0;
    M646COLLCYL *coll = NULL;
    double minDist = 10000.0;
    M646COMTARGET *comTarget;
    HuVecF pos;
    double dist;

    if (player->comWait > 0) {
        player->comWait--;
        if (player->comWait < 0) {
            player->comWait = 0;
        }
        return NULL;
    }
    for (row = 3; row >= 0; row--) {
        for (j = 0; j < work->rowNum[row]; j++) {
            comTarget = work->rowTarget[row][j];
            if (comTarget->target->lockF == 0) {
                coll = &comTarget->target->coll;
                pos.x = coll->xf.pos.x;
                pos.y = coll->xf.pos.y;
                pos.z = coll->xf.pos.z;
                dist = fn_1_2968(pos, zero);
                if (dist < minDist) {
                    minDist = dist;
                    best = comTarget;
                }
            }
        }
    }
    if (best) {
        player->comRange = fn_1_B2BC(com);
        player->comWait = lbl_1_data_1DC8[player->comDif].wait;
        player->comOfsX = 0.0f;
        player->comOfsY = 0.0f;
        return best;
    }
    return NULL;
}
#pragma pop

#pragma push
#pragma dont_inline on
M646COMTARGET *fn_1_B07C(M646COM *com)
{
    M646COMWORK *work = lbl_1_bss_C0->data;
    M646COMTARGET *best = NULL;
    M646PLAYERWORK *player = com->obj->data;
    M646COLLCYL *coll = NULL;
    s16 row = 0;
    s16 j = 0;
    double minDist = 10000.0;
    s16 k;
    s16 num = 0;
    M646COMTARGET *list[12];
    HuVecF aim;
    HuVecF pos;
    double dist;

    aim.x = player->pos.x;
    aim.y = player->pos.y;
    aim.z = player->pos.z;
    for (row = 3; row >= 0; row--) {
        best = NULL;
        for (j = 0; j < work->rowNum[row]; j++) {
            list[num] = work->rowTarget[row][j];
            if (list[num]->target->lockF == 0) {
                num++;
            }
        }
        for (k = 0; k < num; k++) {
            coll = &list[k]->target->coll;
            pos.x = coll->xf.pos.x;
            pos.y = coll->xf.pos.y;
            pos.z = coll->xf.pos.z;
            dist = fn_1_2968(pos, aim);
            if (dist < minDist) {
                minDist = dist;
                best = list[k];
            }
        }
        if (best) {
            player->comRange = fn_1_B2BC(com);
            player->comWait = lbl_1_data_1DC8[player->comDif].wait;
            player->comOfsX = 0.0f;
            player->comOfsY = 0.0f;
            return best;
        }
    }
    return NULL;
}
#pragma pop

float fn_1_B2BC(M646COM *com)
{
    M646PLAYERWORK *player = com->obj->data;
    s32 rnd;
    float range;
    float rate;

    rnd = abs(frand());
    rnd = rnd % 10;
    rate = 0.1f * rnd;
    range = rate * lbl_1_data_1DC8[player->comDif].rangeMul;
    return range;
}
