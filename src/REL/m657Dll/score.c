#include "REL/m657Dll/m657.h"

typedef struct M657ScoreEntry_s {
    /* 0x00 */ HUSPR_GROUPID boxId;
    /* 0x04 */ MGSCORE *score;
    /* 0x08 */ MGSCORE *score2;
    /* 0x0C */ HUSPR_GROUPID grpId;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 time;
    /* 0x18 */ s32 activeF;
} M657_SCOREENTRY;

typedef struct M657ScoreWork_s {
    /* 0x00 */ s32 mode;
    /* 0x04 */ M657_SCOREENTRY entry[2];
    /* 0x3C */ s32 time;
} M657_SCOREWORK;

OMOBJ *lbl_1_bss_38[2];

void fn_1_3E1C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M657_SCOREWORK *work;
    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_4004);
    lbl_1_bss_38[0] = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M657_SCOREWORK));
}

void fn_1_3EA4(void)
{
}

void fn_1_3EA8(s16 no)
{
    M657_SCOREWORK *work = lbl_1_bss_38[0]->data;
    M657_SCOREENTRY *entry = &work->entry[no];
    entry->activeF = FALSE;
}

s32 fn_1_3EEC(s16 no)
{
    M657_SCOREWORK *work = lbl_1_bss_38[0]->data;
    M657_SCOREENTRY *entry = &work->entry[no];
    return entry->time;
}

s32 fn_1_3F2C(void)
{
    M657_SCOREWORK *work = lbl_1_bss_38[0]->data;
    return work->time;
}

void fn_1_3F54(void)
{
    M657_SCOREWORK *work = lbl_1_bss_38[0]->data;
    M657_SCOREENTRY *entry = NULL;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        entry = &work->entry[i];
        MgScoreBoxDispSet(entry->boxId, FALSE);
        MgScoreDispOff(entry->score);
        MgScoreDispOff(entry->score2);
        for (j = 0; j < 1; j++) {
            HuSprAttrSet(entry->grpId, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

float lbl_1_data_1E8[2][2] = { { 142.0f, 56.0f }, { 432.0f, 56.0f } };

void fn_1_4004(OMOBJ *obj)
{
    M657_SCOREWORK *work = obj->data;
    M657_SCOREENTRY *entry = NULL;
    ANIMDATA *anim = NULL;
    s32 grpNo;
    s32 j;
    s32 i;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo != 0 && grpNo != 1) {
            continue;
        }
        entry = &work->entry[grpNo];
        entry->boxId = MgScoreBoxCreate(104, 32);
        MgScoreBoxPosSet(entry->boxId, lbl_1_data_1E8[grpNo][0], lbl_1_data_1E8[grpNo][1]);
        MgScoreBoxDispSet(entry->boxId, FALSE);
        MgScoreBoxColorSet(entry->boxId, 64, 64, 64);
        entry->score = MgScoreCreate(DATANUM(DATA_mgconst, 0x30), -1, TRUE);
        MgScoreMaxDigitSet(entry->score, 2);
        MgScoreDispOff(entry->score);
        MgScorePosSet(entry->score, lbl_1_data_1E8[grpNo][0] - 32.0f, lbl_1_data_1E8[grpNo][1]);
        MgScoreColorSet(entry->score, 255, 216, 21);
        MgScorePriSet(entry->score, 10);
        entry->score2 = MgScoreCreate(DATANUM(DATA_mgconst, 0x30), -1, TRUE);
        MgScoreMaxDigitSet(entry->score2, 2);
        MgScoreDispOff(entry->score2);
        MgScorePosSet(entry->score2, 16.0f + lbl_1_data_1E8[grpNo][0], lbl_1_data_1E8[grpNo][1]);
        MgScoreColorSet(entry->score2, 255, 216, 21);
        MgScorePriSet(entry->score2, 10);
        entry->grpId = HuSprGrpCreate(1);
        HuSprGrpPosSet(entry->grpId, lbl_1_data_1E8[grpNo][0], lbl_1_data_1E8[grpNo][1]);
        anim = entry->score->digitAnim;
        HuSprGrpMemberSet(entry->grpId, 0, HuSprCreate(anim, 50, 11));
        HuSprPosSet(entry->grpId, 0, 0.0f, 0.0f);
        HuSprColorSet(entry->grpId, 0, 255, 255, 255);
        for (j = 0; j < 1; j++) {
            HuSprAttrSet(entry->grpId, j, HUSPR_ATTR_NOANIM);
            HuSprAttrSet(entry->grpId, j, HUSPR_ATTR_DISPOFF);
        }
        entry->activeF = TRUE;
        entry->time = 600;
    }
    work->time = 600;
    obj->objFunc = fn_1_42F4;
}

void fn_1_42F4(OMOBJ *obj)
{
    M657_SCOREWORK *work = obj->data;
    M657_SCOREENTRY *entry = NULL;
    s32 i;
    s32 value;
    s32 j;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->mode++;
                for (i = 0; i < 2; i++) {
                    entry = &work->entry[i];
                    MgScoreBoxDispSet(entry->boxId, TRUE);
                    MgScoreDispOn(entry->score);
                    MgScoreDispOn(entry->score2);
                    for (j = 0; j < 1; j++) {
                        HuSprAttrReset(entry->grpId, j, HUSPR_ATTR_DISPOFF);
                    }
                }
            } else {
                break;
            }
        case 1:
            work->time = 600;
            work->mode++;
            break;
        case 2:
            work->time--;
            if (work->time < -600) {
                work->time = -600;
            }
            break;
    }
    for (i = 0; i < 2; i++) {
        entry = &work->entry[i];
        if (!entry->activeF) {
            continue;
        }
        entry->time = work->time;
        if (entry->time < -600) {
            continue;
        }
        if (entry->time < 0) {
            MgScoreColorSet(entry->score, 255, 0, 0);
            MgScoreColorSet(entry->score2, 255, 0, 0);
        }
        value = entry->time % 60;
        value = abs(value);
        if (work->entry[0].activeF) {
            MgScoreValueSet(work->entry[0].score2, (value * 100) / 60);
        }
        if (work->entry[1].activeF) {
            MgScoreValueSet(work->entry[1].score2, (value * 100) / 60);
        }
        value = entry->time / 60;
        value = abs(value);
        if (work->entry[0].activeF) {
            MgScoreValueSet(work->entry[0].score, value);
        }
        if (work->entry[1].activeF) {
            MgScoreValueSet(work->entry[1].score, value);
        }
    }
}
