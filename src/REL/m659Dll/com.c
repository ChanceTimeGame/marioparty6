/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m659Dll/m659.h"

OMOBJ *lbl_1_bss_60;

s32 lbl_1_data_1D8[4] = { 5, 3, 2, 2 };

void fn_1_5944(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_COMWORK *work;
    obj = lbl_1_bss_60 = omAddObjEx(objman, 70, 0, 0, -1, fn_1_59E0);
    obj->stat |= OM_STAT_MODELPAUSE;
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COMWORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(M659_COMWORK));
}

void fn_1_59DC(void)
{
}

void fn_1_59E0(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    work->mode = 0;
    work->unkC = 0;
    obj->objFunc = fn_1_5A14;
}

void fn_1_5A14(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    M659_COM **com;
    s32 i;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() >= 2) {
                work->unk10 = 0;
                work->mode++;
            }
            break;
        case 1:
            work->mode++;
            break;
        case 2:
            work->mode++;
            break;
        case 3:
            work->mode++;
            break;
        case 4:
            work->mode++;
            break;
        case 5:
            work->mode++;
            break;
        case 6:
            work->unk10 = 1;
            obj->objFunc = fn_1_5B58;
            work->mode = 0;
            work->unkC = 0;
            com = NULL;
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF) {
                    fn_1_5E9C(*com);
                }
            }
            break;
    }
    work->unkC++;
}

void fn_1_5B58(OMOBJ *obj)
{
    M659_COMWORK *work = obj->data;
    M659_COM **com = NULL;
    s32 i = 0;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
            }
            work->unkC = 0;
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF && fn_1_5DB4(*com)) {
                    fn_1_64B0(*com);
                }
            }
            work->mode++;
            break;
        case 2:
            for (i = 0; i < 2; i++) {
                com = &work->com[i];
                if ((*com)->comF) {
                    fn_1_5E08(*com);
                    if (fn_1_5DB4(*com)) {
                        work->mode = 1;
                    }
                }
            }
            break;
    }
    work->unkC++;
}

void fn_1_5C9C(OMOBJ *obj)
{
    obj->objFunc = fn_1_5CAC;
}

void fn_1_5CAC(OMOBJ *obj)
{
}

void fn_1_5CB0(OMOBJ *obj)
{
    M659PLAYERWORK *player = obj->data;
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659_COM **com = &work->com[player->grpNo];

    if (work->mode == 0) {
        if (*com != NULL) {
            OSReport("Error: M659ComPlayerSet() - !*com != NULL\n");
        }
        *com = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_COM), HU_MEMNUM_OVL);
        player->com.rowNo = -1;
        if (*com) {
            (*com)->obj = obj;
            (*com)->comF = player->com.type;
        } else {
            OSReport("Error: M659ComPlayerSet() - !omMalloc()\n");
        }
    }
}

s32 fn_1_5D8C(void)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    return work->unk10;
}

BOOL fn_1_5DB4(M659_COM *com)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659PLAYERWORK *player;
    if (com->comF) {
        player = com->obj->data;
        if (!player->com.comInputF) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_5E08(M659_COM *com)
{
    M659PLAYERWORK *player = com->obj->data;

    switch (player->com.unkAC) {
        case 0:
            player->com.unkAC++;
        case 1:
            player->com.unkAC++;
            break;
        case 2:
            player->com.unkAC++;
        case 3:
            player->com.unkAC++;
            break;
        case 4:
            player->com.comInputF = 0;
            player->com.unkAC = 0;
            break;
    }
}

void fn_1_5E9C(M659_COM *com)
{
    M659PLAYERWORK *player = com->obj->data;
    M659PLAYERCOM *info = &player->com;
    M659_STAGEWORK *stage = lbl_1_bss_4C->data;
    M659_ROW *curRow = &stage->row[stage->rowNo];
    s32 lastCol = 3;
    HuVecF start = { 0.0f, 0.0f, 5950.0f };
    M659_ROW *row;
    M659COMSTEP *step;
    s32 unk14;
    s16 i;
    s32 num;
    s16 j;
    double dist;
    double distTbl[3];
    s32 colTbl[3];
    HuVecF posTbl[3];
    s32 range;
    s16 wait;
    s32 sel;
    s32 lo;
    s32 hi;
    s32 k;

    if (info->type) {
        for (i = 0; i < 22; i++) {
            row = &stage->row[i];
            step = &info->step[i];
            unk14 = 0;
            num = 0;
            step->dist = 10000.0;
            distTbl[0] = 100000.0;
            distTbl[1] = 100000.0;
            distTbl[2] = 100000.0;
            colTbl[0] = 20;
            colTbl[1] = 20;
            colTbl[2] = 20;
            for (j = 0; j < 7; j++) {
                HuVecF *prev = NULL;
                HuVecF pos = { 0.0f, 0.0f, 0.0f };
                pos.x = lbl_1_data_70[j];
                pos.z = 9000.0f + 3050.0f * i;
                if (row->part[j] == NULL) {
                    if (i == 0) {
                        prev = &start;
                    } else {
                        prev = &info->step[i - 1].pos;
                    }
                    dist = fn_1_4ABC(pos, *prev);
                    distTbl[num] = dist;
                    colTbl[num] = j;
                    posTbl[num] = pos;
                    num++;
                }
            }
            switch (info->comDif) {
                case 0:
                    range = 3;
                    wait = rand8() % lbl_1_data_1D8[0] + 1;
                    break;
                case 1:
                    range = 2;
                    wait = rand8() % lbl_1_data_1D8[1] + 1;
                    break;
                case 2:
                    range = 1;
                    wait = rand8() % lbl_1_data_1D8[2];
                    break;
                case 3:
                    range = 1;
                    wait = rand8() % lbl_1_data_1D8[3];
                    break;
            }
            dist = 10000.0;
            sel = rand8() % num;
            lo = lastCol - range;
            hi = lastCol + range;
            if (lo < 0) {
                lo = 0;
            }
            if (hi > 7) {
                hi = 7;
            }
            if (lo <= colTbl[0] && colTbl[num] <= hi) {
                wait = rand8() % 10 + 1;
            } else {
                for (k = 0; k < num; k++) {
                    switch (info->comDif) {
                        case 0:
                            if (distTbl[k] < dist && rand8() % 100 < 50) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 1:
                            if (distTbl[k] < dist && rand8() % 100 < 70) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 2:
                            if (distTbl[k] < dist && rand8() % 100 < 80) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                        case 3:
                            if (distTbl[k] < dist) {
                                sel = k;
                                dist = distTbl[k];
                            }
                            break;
                    }
                }
            }
            step->dist = distTbl[sel];
            step->lane = colTbl[sel];
            step->pos = posTbl[sel];
            if (abs(lastCol - colTbl[sel]) <= 1) {
                wait = rand8() % 10 + 1;
            }
            step->wait = wait;
            lastCol = colTbl[sel];
        }
    }
}

void fn_1_64B0(M659_COM *com)
{
    M659_COMWORK *work = lbl_1_bss_60->data;
    M659PLAYERWORK *player = com->obj->data;
    M659SHIP *ship = &player->ship;
    M659_STAGEWORK *stage = lbl_1_bss_4C->data;
    s32 unk18 = 0;
    s32 unk14 = 0;
    s32 unk10 = 0;
    M659_COM **comP = &work->com[player->grpNo];
    s16 level = player->com.comDif;
    float unkC = 1500.0f;
    s16 rowNo = fn_1_33B0();

    if (rowNo != player->com.rowNo) {
        (*comP)->wait = player->com.step[rowNo].wait;
        player->com.rowNo = rowNo;
    }
    if (rowNo < 22) {
        if ((*comP)->wait != 0) {
            (*comP)->wait--;
        } else if (ship->moveF == 0) {
            if (player->com.step[rowNo].lane > ship->lane) {
                if (rowNo == 0 || stage->row[rowNo - 1].part[ship->lane + 1] == NULL) {
                    fn_1_6714(com, 1);
                } else if (stage->row[rowNo - 1].part[ship->lane + 1]->pos.z < 0.0f) {
                    fn_1_6714(com, 1);
                }
            } else if (player->com.step[rowNo].lane < ship->lane) {
                if (rowNo == 0 || stage->row[rowNo - 1].part[ship->lane - 1] == NULL) {
                    fn_1_6714(com, 0);
                } else if (stage->row[rowNo - 1].part[ship->lane - 1]->pos.z < 0.0f) {
                    fn_1_6714(com, 0);
                }
            }
        }
    }
}

void fn_1_6714(M659_COM *com, s16 dir)
{
    M659PLAYERWORK *player = com->obj->data;
    player->com.comInput = dir;
    player->com.comInputF = 1;
    player->com.unkAC = 0;
}
