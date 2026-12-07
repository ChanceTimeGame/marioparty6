#include "REL/m657Dll/m657.h"

s32 lbl_1_data_1F8[4][3] = { { 30, 60, 17 }, { 37, 30, 17 }, { 41, 24, 7 }, { 58, 30, 10 } };

typedef struct M657Com_s {
    /* 0x00 */ OMOBJ *obj;
    /* 0x04 */ s32 comF;
} M657_COM;

typedef struct M657ComWork_s {
    /* 0x00 */ M657_COM *com[2];
    /* 0x08 */ s16 mode;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} M657_COMWORK;

OMOBJ *lbl_1_bss_40[2];

void fn_1_4570(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M657_COMWORK *work;
    obj = lbl_1_bss_40[0] = omAddObjEx(objman, 70, 0, 0, -1, fn_1_4608);
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657_COMWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M657_COMWORK));
}

void fn_1_4608(OMOBJ *obj)
{
    M657_COMWORK *work = obj->data;
    work->mode = 0;
    work->unkC = 0;
    obj->objFunc = fn_1_463C;
}

BOOL fn_1_4910(M657_COM *com);
void fn_1_4964(M657_COM *com);
void fn_1_4A80(M657_COM *com);

void fn_1_463C(OMOBJ *obj)
{
    M657_COMWORK *work = obj->data;
    M657_COM **com = NULL;
    s32 i = 0;

    if (MgSeqModeGet() > 5) {
        work->mode = 0;
        work->unkC = 0;
        obj->objFunc = fn_1_47A8;
    }
    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
            }
            break;
        case 1:
            work->mode++;
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_4910(*com)) {
                    fn_1_4A80(*com);
                }
            }
            work->mode++;
            break;
        case 3:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF) {
                    fn_1_4964(*com);
                    if (fn_1_4910(*com)) {
                        work->mode = 2;
                    }
                }
            }
            break;
    }
}

void fn_1_47A8(OMOBJ *obj)
{
    M657_COMWORK *work = obj->data;
    s32 i = 0;
    obj->objFunc = fn_1_47D0;
}

void fn_1_47D0(OMOBJ *obj)
{
    M657_COMWORK *work = obj->data;
    s32 i = 0;
}

void M657ComPlayerSet(OMOBJ *obj)
{
    M657PLAYERWORK *player = obj->data;
    M657_COMWORK *work = lbl_1_bss_40[0]->data;
    M657_COM **com = &work->com[player->grpNo];

    if (work->mode == 0) {
        if (*com != NULL) {
            OSReport("Error: M657ComPlayerSet() - !*com != NULL\n");
        }
        *com = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657_COM), HU_MEMNUM_OVL);
        if (*com) {
            (*com)->obj = obj;
            (*com)->comF = player->type;
        } else {
            OSReport("Error: M657ComPlayerSet() - !omMalloc()\n");
        }
    }
}

s32 fn_1_48C0(void)
{
    M657_COMWORK *work = lbl_1_bss_40[0]->data;
    return work->unk10;
}

s32 fn_1_48E8(void)
{
    M657_COMWORK *work = lbl_1_bss_40[0]->data;
    return work->unk14;
}

BOOL fn_1_4910(M657_COM *com)
{
    M657_COMWORK *work = lbl_1_bss_40[0]->data;
    M657PLAYERWORK *player;
    if (com->comF) {
        player = com->obj->data;
        if (!player->comActF) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_4964(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    switch (player->comMode) {
        case 0:
            player->comTime = 0;
            player->comMode++;
        case 1:
            if (player->comTime >= player->comWait) {
                player->comMode++;
            }
            break;
        case 2:
            player->comTime = 0;
            player->comMode++;
        case 3:
            if (player->comTime < player->comHold) {
                break;
            }
            player->comMode++;
        case 4:
            player->comActF = FALSE;
            player->comMode = 0;
            player->comTime = 0;
            player->comWait = 0;
            player->comHold = 0;
            break;
    }
    player->comTime++;
}

void fn_1_4A48(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    player->comHold = lbl_1_data_1F8[player->comDif][1];
}

void fn_1_4B10(M657_COM *com);
void fn_1_4BA4(M657_COM *com);
void fn_1_4C78(M657_COM *com);
void fn_1_4D4C(M657_COM *com);

void fn_1_4A80(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    switch (player->comDif) {
        case 0:
            fn_1_4B10(com);
            break;
        case 1:
            fn_1_4BA4(com);
            break;
        case 2:
            fn_1_4C78(com);
            break;
        case 3:
            fn_1_4D4C(com);
            break;
    }
}

void fn_1_4B10(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    player->comWait = frand() % 54;
    player->comHold = frand() % 120;
    player->comActF = TRUE;
    player->comMode = 0;
}

void fn_1_4BA4(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    s32 extra = frand() % lbl_1_data_1F8[player->comDif][2];
    player->comWait = frand() % lbl_1_data_1F8[player->comDif][0];
    player->comHold = extra + (frand() % lbl_1_data_1F8[player->comDif][1]);
    player->comActF = TRUE;
    player->comMode = 0;
}

void fn_1_4C78(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    s32 extra = frand() % lbl_1_data_1F8[player->comDif][2];
    player->comWait = frand() % lbl_1_data_1F8[player->comDif][0];
    player->comHold = extra + (frand() % lbl_1_data_1F8[player->comDif][1]);
    player->comActF = TRUE;
    player->comMode = 0;
}

void fn_1_4D4C(M657_COM *com)
{
    M657PLAYERWORK *player = com->obj->data;
    s32 extra = frand() % lbl_1_data_1F8[player->comDif][2];
    if (frand() % 100 == 0) {
        player->comWait = 420;
        player->comHold = 600;
    } else {
        player->comWait = extra + (frand() % lbl_1_data_1F8[player->comDif][0]);
        player->comHold = frand() % lbl_1_data_1F8[player->comDif][1];
    }
    player->comActF = TRUE;
    player->comMode = 0;
}
