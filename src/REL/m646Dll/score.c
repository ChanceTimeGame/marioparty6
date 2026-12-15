/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

OMOBJ *lbl_1_bss_B8;


typedef struct M646ScoreEntry_s {
    /* 0x00 */ s32 score;
    /* 0x04 */ HUSPR_GROUPID boxId;
    /* 0x08 */ MGSCORE *scoreP;
    /* 0x0C */ s16 charNo;
    /* 0x10 */ s32 espId;
    /* 0x14 */ s32 unk14;
} M646SCOREENTRY; /* size 0x18 */

typedef struct M646ScoreWork_s {
    /* 0x00 */ s32 mode;
    /* 0x04 */ float tpLvl;
    /* 0x08 */ s32 best;
    /* 0x0C */ u16 winMask;
    /* 0x10 */ s32 total;
    /* 0x14 */ s32 newF;
    /* 0x18 */ M646SCOREENTRY entry[5];
} M646SCOREWORK; /* size 0x90 */

typedef struct M646Rank_s {
    s32 no;
    s32 score;
    s32 rank;
} M646RANK;


void fn_1_93E0(OMOBJ *obj);
void fn_1_9764(OMOBJ *obj);

float lbl_1_data_1D68[5][2] = { { 70.0f, 60.0f }, { 186.0f, 60.0f }, { 384.0f, 60.0f }, { 500.0f, 60.0f }, { 290.0f, 422.0f } };
u32 lbl_1_data_1D90[14] = { DATANUM(DATA_mgconst, 0x20), DATANUM(DATA_mgconst, 0x21), DATANUM(DATA_mgconst, 0x22), DATANUM(DATA_mgconst, 0x23),
    DATANUM(DATA_mgconst, 0x24), DATANUM(DATA_mgconst, 0x25), DATANUM(DATA_mgconst, 0x26), DATANUM(DATA_mgconst, 0x28), DATANUM(DATA_mgconst, 0x27),
    DATANUM(DATA_mgconst, 0x29), DATANUM(DATA_mgconst, 0x2A), DATANUM(DATA_mgconst, 0x2B), DATANUM(DATA_mgconst, 0x2C), DATANUM(DATA_mgconst, 0x2D) };

void fn_1_8E78(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646SCOREWORK *work;

    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_93E0);
    lbl_1_bss_B8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646SCOREWORK));
}

void fn_1_8F00(void) { }

void fn_1_8F04(s32 no, s32 score)
{
    M646SCOREWORK *work;
    M646SCOREENTRY *entry;
    if (no < 4) {
        work = lbl_1_bss_B8->data;
        entry = &work->entry[no];
        score += entry->score;
        if (score > 9999) {
            score = 9999;
        }
        entry->score = score;
    }
}

void fn_1_8F5C(s32 no)
{
    M646SCOREWORK *work;
    M646SCOREENTRY *entry;
    if (no < 4) {
        work = lbl_1_bss_B8->data;
        entry = &work->entry[no];
        entry->score = 0;
    }
}

s32 fn_1_8FA4(s32 no)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->entry[no].score;
}

u16 fn_1_8FD4(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->winMask;
}

s32 fn_1_8FFC(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    return work->total;
}

s32 fn_1_9024(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    s32 i;
    s32 score;

    for (i = 0; i < 4; i++) {
        score = fn_1_8FA4(i);
        if (score >= work->best && score > 0) {
            if (score == work->best) {
                work->winMask |= (1 << i);
            }
            else {
                work->winMask = (1 << i);
                work->newF = 0;
            }
            work->best = score;
        }
    }
    if (work->newF) {
        work->total = work->entry[4].score = work->best;
        MgScoreValueSet(work->entry[4].scoreP, work->entry[4].score);
    }
    return work->newF;
}

void fn_1_9118(void)
{
    M646SCOREWORK *work = lbl_1_bss_B8->data;
    M646RANK rank[4];
    s32 i;
    s32 k;
    s32 j;
    s32 score;
    s32 rankNo;
    s32 no;
    s32 rankPlayer;
    s16 rankS;
    s32 mgPlayer;
    s32 mgScore;

    for (k = 0; k < 4; k++) {
        rank[k].no = k;
        rank[k].score = fn_1_8FA4(k);
        rank[k].rank = 3;
    }
    for (i = 0; i < 4; i++) {
        for (j = i; j < 4; j++) {
            if (i != j && rank[i].score < rank[j].score) {
                no = rank[i].no;
                score = rank[i].score;
                rank[i] = rank[j];
                rank[j].no = no;
                rank[j].score = score;
            }
        }
    }
    if (rank[0].score > 0) {
        rankNo = 0;
        score = -1;
        for (i = 0; i < 4; i++) {
            if (score > rank[i].score) {
                rankNo++;
            }
            rank[i].rank = rankNo;
            score = rank[i].score;
        }
    }
    for (i = 0; i < 4; i++) {
        rankS = rank[i].rank;
        rankPlayer = rank[i].no;
        if (!_CheckFlag(FLAG_MG_PRACTICE)) {
            GwPlayer[rankPlayer].mgCoinBonus = rankS;
        }
        if (_CheckFlag(0x30002)) {
            mgScore = rank[i].score;
            mgPlayer = rank[i].no;
            GwPlayer[mgPlayer].mgScore = mgScore;
        }
    }
}

s32 fn_1_9380(void)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        if (fn_1_8FA4(i)) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_93E0(OMOBJ *obj)
{
    M646SCOREWORK *work = obj->data;
    float scale = 0.7f;
    s32 i;
    M646SCOREENTRY *entry;
    HUSPR_GROUPID boxId;
    MGSCORE *score;
    float digitW;

    for (i = 0; i < 5; i++) {
        entry = &work->entry[i];
        if (i < 4) {
            entry->charNo = GwPlayerConf[i].charNo;
            boxId = MgScoreBoxCreateChar(108, 40, entry->charNo);
            entry->boxId = boxId;
            MgScoreBoxPosSet(boxId, lbl_1_data_1D68[i][0], lbl_1_data_1D68[i][1]);
            MgScoreBoxColorSet(boxId, 64, 64, 64);
            MgScoreBoxDispSet(boxId, FALSE);
            score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
            entry->scoreP = score;
            MgScoreMaxDigitSet(score, 4);
            MgScoreDispOff(score);
            MgScorePosSet(score, lbl_1_data_1D68[i][0] - 3.0f, 1.0f + lbl_1_data_1D68[i][1]);
            MgScoreColorSet(score, 255, 216, 21);
            MgScorePriSet(score, 10);
            MgScoreDigitWidthGet(score, &digitW);
            MgScoreDigitWidthSet(score, digitW * scale);
            MgScoreDigitScaleSet(score, scale, 1.0f);
        }
        else {
            entry->charNo = -1;
            boxId = MgScoreBoxCreate(158, 40);
            entry->boxId = boxId;
            MgScoreBoxPosSet(boxId, lbl_1_data_1D68[i][0], lbl_1_data_1D68[i][1]);
            MgScoreBoxColorSet(boxId, 64, 64, 64);
            score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
            entry->scoreP = score;
            MgScoreMaxDigitSet(score, 4);
            work->total = entry->score = 0;
            MgScoreValueSet(score, entry->score);
            MgScorePosSet(score, lbl_1_data_1D68[i][0] - 19.0f, lbl_1_data_1D68[i][1]);
            MgScoreColorSet(score, 66, 255, 122);
            MgScorePriSet(score, 10);
            work->entry[i].espId = espEntry(DATANUM(DATA_mgconst, 0x45), 0, 0);
            espAttrSet(entry->espId, HUSPR_ATTR_NOANIM);
            espBankSet(entry->espId, 0);
            espPosSet(entry->espId, lbl_1_data_1D68[i][0] - 41.0f, lbl_1_data_1D68[i][1]);
            MgScoreBoxDispSet(boxId, FALSE);
            espDispOff(entry->espId);
            MgScoreDispOff(score);
        }
    }
    obj->objFunc = fn_1_9764;
}

void fn_1_9764(OMOBJ *obj)
{
    M646SCOREWORK *work = obj->data;
    s32 i;
    M646SCOREENTRY *entry;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->tpLvl = 0.0f;
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                MgScoreBoxDispSet(entry->boxId, TRUE);
                MgScoreDispOn(entry->scoreP);
            }
        case 1:
            if ((work->tpLvl += 0.1) >= 1.0) {
                work->mode++;
            }
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                MgScoreBoxTPLvlSet(entry->boxId, work->tpLvl);
                MgScoreTPLvlSet(entry->scoreP, work->tpLvl);
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        if (entry->score > 9999) {
            entry->score = 9999;
        }
        MgScoreValueSet(entry->scoreP, entry->score);
    }
}
