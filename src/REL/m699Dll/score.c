#define _MATH_H
#include "REL/m699Dll/m699.h"
#include "game/esprite.h"
#include "game/mgdata.h"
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

static inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

#include "datadir_enum.h"


OMOBJ *lbl_1_bss_A60;

HuVecF lbl_1_data_EC8[2] = { { 60.0f, 60.0f, 0.0f }, { 516.0f, 60.0f, 0.0f } };
HuVecF lbl_1_data_EE0 = { 288.0f, 56.0f, 0.0f };
s32 lbl_1_data_EEC[11][4] = {
    { DATANUM(DATA_gamemes, 0x12), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x13), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x14), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x15), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x16), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x17), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x18), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x19), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x1A), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x1B), 0, 0, 0 },
    { DATANUM(DATA_gamemes, 0x50), 0, 0, 0 },
};

void fn_1_191B0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M699_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_1923C);
    lbl_1_bss_A60 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_SCOREWORK));
}

void fn_1_19238(void)
{
}

void fn_1_1923C(OMOBJ *obj)
{
    fn_1_192C8(obj);
    fn_1_195BC(obj);
    fn_1_1AF38(obj);
    obj->objFunc = fn_1_19288;
}

void fn_1_19288(OMOBJ *obj)
{
    fn_1_19434(obj);
    fn_1_19B94(obj);
    fn_1_1B2A0(obj);
}

void fn_1_192C8(OMOBJ *obj)
{
    MGSCORE *score;
    s32 i;
    M699_SCOREWORK *work = obj->data;
    s16 gid;

    for (i = 0; i < 2; i++) {
        work->team[i].boxId = gid = MgScoreBoxCreate(88, 40);
        MgScoreBoxPosSet(gid, lbl_1_data_EC8[i].x, lbl_1_data_EC8[i].y);
        MgScoreBoxDispSet(gid, FALSE);
        if (i == 0) {
            MgScoreBoxColorSet(gid, 160, 64, 64);
        } else {
            MgScoreBoxColorSet(gid, 64, 64, 160);
        }
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        work->team[i].disp = score;
        MgScoreMaxDigitSet(score, 3);
        MgScoreDispOff(score);
        MgScorePosSet(score, lbl_1_data_EC8[i].x - 20.0f, lbl_1_data_EC8[i].y);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
    }
}

void fn_1_19434(OMOBJ *obj)
{
    M699_SCOREWORK *work = obj->data;
    s32 i;
    MGSCORE *score;
    s32 value;
    s16 gid;

    switch (work->mode) {
        case 0:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->tpLvl = 0.0f;
            for (i = 0; i < 2; i++) {
                gid = work->team[i].boxId;
                MgScoreBoxDispSet(gid, TRUE);
                score = work->team[i].disp;
                MgScoreDispOn(score);
            }
        case 1:
            if ((work->tpLvl += 0.1) >= 1.0) {
                work->mode++;
            }
            for (i = 0; i < 2; i++) {
                gid = work->team[i].boxId;
                MgScoreBoxTPLvlSet(gid, work->tpLvl);
                score = work->team[i].disp;
                MgScoreTPLvlSet(score, work->tpLvl);
            }
            break;
        case 2:
            break;
    }
    for (i = 0; i < 2; i++) {
        value = work->team[i].score;
        if (value > 999) {
            value = 999;
        }
        score = work->team[i].disp;
        MgScoreValueSet(score, value);
    }
}

void fn_1_195BC(OMOBJ *obj)
{
    s32 j;
    M699_SCOREWORK *work = obj->data;
    M699_SCORECHANGE *change;
    s32 k;
    s32 i;

    change = &work->change;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 30; j++) {
            for (k = 0; k < 2; k++) {
                if (lbl_1_data_EEC[j % 10][k]) {
                    change->digit[i][j].sprId[k] = espEntry(lbl_1_data_EEC[j % 10][k], 49, 0);
                    espAttrSet(change->digit[i][j].sprId[k], HUSPR_ATTR_LINEAR);
                    espDispOff(change->digit[i][j].sprId[k]);
                } else {
                    change->digit[i][j].sprId[k] = -1;
                }
            }
        }
    }
    for (k = 0; k < 2; k++) {
        if (lbl_1_data_EEC[10][k]) {
            change->dash.sprId[k] = espEntry(lbl_1_data_EEC[10][k], 49, 0);
            espAttrSet(change->dash.sprId[k], HUSPR_ATTR_LINEAR);
            espDispOff(change->dash.sprId[k]);
        } else {
            change->dash.sprId[k] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 3; k++) {
            change->num[i].sprId[k] = -1;
        }
    }
    for (k = 0; k < 3; k++) {
        change->num[2].sprId[k] = -1;
        change->num[3].sprId[k] = -1;
    }
    HuDataDirClose(lbl_1_data_EEC[0][0]);
}

void fn_1_19870(M699_SCORENUM *num)
{
    s32 i;
    float ofsX;
    float ofsY;

    for (i = 0; i < 3; i++) {
        if (num->sprId[i] < 0) {
            continue;
        }
        espDispOn(num->sprId[i]);
        ofsX = cos(M_PI * num->rotZ / 180.0) * (num->ofs[i] * num->scaleX);
        ofsY = sin(M_PI * num->rotZ / 180.0) * (num->ofs[i] * num->scaleX);
        espPosSet(num->sprId[i], num->x + ofsX, num->y + ofsY);
        espZRotSet(num->sprId[i], num->rotZ);
        espScaleSet(num->sprId[i], num->scaleX, num->scaleY);
        espTPLvlSet(num->sprId[i], num->tpLvl);
    }
}

void fn_1_199C8(M699_SCORESPR *digit, M699_SCORENUM *num, u32 value)
{
    u32 digit1;
    u32 digit2;
    u32 digit3;

    digit3 = value / 100;
    digit2 = (value % 100) / 10;
    digit1 = value % 10;
    if (value < 10) {
        num->sprId[0] = digit[digit1].sprId[0];
        num->sprId[1] = -1;
        num->sprId[2] = -1;
        num->ofs[0] = 0.0f;
    } else if (value < 100) {
        num->sprId[0] = digit[digit2 + 10].sprId[0];
        num->sprId[1] = digit[digit1].sprId[0];
        num->sprId[2] = -1;
        num->ofs[0] = -23.039999f;
        num->ofs[1] = 23.039999f;
    } else {
        num->sprId[0] = digit[digit3 + 20].sprId[0];
        num->sprId[1] = digit[digit2 + 10].sprId[0];
        num->sprId[2] = digit[digit1].sprId[0];
        num->ofs[0] = -46.079998f;
        num->ofs[1] = 0.0f;
        num->ofs[2] = 46.079998f;
    }
    num->x = num->y = 0.0f;
    num->velX = num->velY = 0.0f;
    num->scaleX = num->scaleY = 1.4f;
    num->tpLvl = 1.0f;
    num->rotZ = 0.0f;
}

void fn_1_19B94(OMOBJ *obj)
{
    float t;
    float ofsX;
    float velX;
    s32 i;
    s32 j;
    s32 k;
    M699_SCORECHANGE *change;
    M699_SCORESPR *spr;
    M699_SCOREWORK *work;
    M699_SCORENUM *num;
    float radius;

    work = obj->data;
    change = &work->change;
    velX = 2.88f;
    if (change->team == 0) {
        num = &change->num[0];
    } else {
        num = &change->num[1];
        velX *= -1.0f;
    }
    switch (change->mode) {
        case 0:
            break;

        case 1:
            fn_1_199C8(&change->digit[0][0], &change->num[0], change->oldScore[0]);
            fn_1_199C8(&change->digit[1][0], &change->num[1], change->oldScore[1]);
            fn_1_199C8(&change->dash, &change->num[2], 0);
            fn_1_199C8(&change->digit[2][0], &change->num[3], change->score[change->team]);
            ofsX = -48.0f;
            change->num[0].x = 144.0f;
            change->num[0].y = 360.0f - ofsX;
            change->num[1].x = 432.0f;
            change->num[1].y = 360.0f - ofsX;
            change->num[2].x = 288.0f;
            change->num[2].y = 360.0f - ofsX;
            change->num[0].tpLvl = change->num[1].tpLvl = change->num[2].tpLvl = 0.0f;
            ofsX = ofsX / 19.199999f;
            change->num[0].velY = ofsX;
            change->num[1].velY = ofsX;
            change->num[2].velY = ofsX;
            change->num[3].x = 806.39996f;
            change->num[3].y = 144.0f;
            change->num[3].scaleX += 0.5f;
            change->num[3].scaleY -= 0.5f;
            change->num[3].velX = (432.0f - change->num[3].x) / 24.0f;
            change->num[3].velY = (360.0f - change->num[3].y) / 24.0f;
            if (change->team == 0) {
                change->num[3].x = -230.40001f;
                change->num[3].velX *= -1.0f;
            }
            change->mode++;
            change->time = 0;
            break;

        case 2:
            t = change->num[0].tpLvl;
            t += 0.055555556f;
            if (t > 0.95f) {
                t = 1.0f;
            }
            change->num[2].tpLvl = t;
            change->num[1].tpLvl = t;
            change->num[0].tpLvl = t;
            change->num[0].y += change->num[0].velY;
            change->num[1].y += change->num[1].velY;
            change->num[2].y += change->num[2].velY;
            change->num[3].x += change->num[3].velX;
            change->num[3].y += change->num[3].velY;
            if (change->time >= 19.199999f) {
                num->velX = velX;
                num->velY = -16.0f;
                change->mode++;
                change->flipTime = 0;
                }
            break;

        case 3:
            if (change->time <= 24.0f) {
                change->num[3].x += change->num[3].velX;
                change->num[3].y += change->num[3].velY;
            }
            if (change->flipTime < 24.0f) {
                change->flipTime++;
                t = 33.75f * change->flipTime;
                radius = 0.041666668f * change->flipTime;
                radius = 0.5f * (1.0f - (radius * radius));
                if (change->flipTime == 24.0f) {
                    radius = 0.0f;
                }
                change->num[3].scaleX = 1.4f + (radius * cos(M_PI * t / 180.0));
                change->num[3].scaleY = 1.4f + (radius * sin(M_PI * (t - 90.0f) / 180.0));
            }
            num->scaleX = change->num[3].scaleY;
            num->scaleY = change->num[3].scaleX;
            num->x += num->velX;
            num->y += num->velY;
            num->velY += 0.8;
            num->rotZ += 8.333333333333334;
            num->tpLvl -= 0.01783333420753479;
            if (num->tpLvl < 0.0f) {
                num->tpLvl = 0.0f;
            }
            if (change->time >= 102.0f) {
                change->mode++;
                change->time = 0;
            }
            break;

        case 4:
            t = change->num[3].tpLvl;
            t -= 0.055555556f;
            if (t < 0.05f) {
                t = 0.0f;
                change->mode++;
                change->time = 0;
            }
            change->num[3].tpLvl = t;
            change->num[2].tpLvl = t;
            change->num[1].tpLvl = t;
            change->num[0].tpLvl = t;
            break;

        default:
            for (i = 0; i < 2; i++) {
                for (k = 0; k < 3; k++) {
                    change->num[i].sprId[k] = -1;
                }
            }
            for (k = 0; k < 3; k++) {
                change->num[2].sprId[k] = -1;
                change->num[3].sprId[k] = -1;
            }
            change->mode = 0;
            break;
    }
    for (i = 0; i < 3; i++) {
        spr = &change->digit[i][0];
        for (j = 0; j < 20; j++, spr++) {
            if (spr->sprId[0] >= 0) {
                espDispOff(spr->sprId[0]);
            }
            if (spr->sprId[1] >= 0) {
                espDispOff(spr->sprId[1]);
            }
        }
    }
    spr = &change->dash;
    if (spr->sprId[0] >= 0) {
        espDispOff(spr->sprId[0]);
    }
    if (spr->sprId[1] >= 0) {
        espDispOff(spr->sprId[1]);
    }
    fn_1_19870(&change->num[0]);
    fn_1_19870(&change->num[1]);
    fn_1_19870(&change->num[2]);
    fn_1_19870(&change->num[3]);
    change->time++;
}

void fn_1_1AEDC(u32 score0, u32 score1, u32 team)
{
    OMOBJ *obj;
    M699_SCOREWORK *work;
    M699_SCORECHANGE *change;

    obj = lbl_1_bss_A60;
    work = obj->data;
    change = &work->change;
    change->mode = 1;
    change->oldScore[0] = change->score[0];
    change->oldScore[1] = change->score[1];
    change->score[0] = score0;
    change->score[1] = score1;
    change->team = team;
}

void fn_1_1AF38(OMOBJ *obj)
{
    M699_SCOREWORK *work = obj->data;
    s32 i;
    s16 grpId;
    MGSCORE *score;
    s32 time;
    ANIMDATA *anim;
    s16 gid;

    switch (MgGameNo) {
        case 1:
            time = 3600;
            break;
        case 2:
            time = 10800;
            break;
        case 3:
            time = 18000;
            break;
        default:
            time = 10800;
            break;
    }
    work->timer = time;
    work->timerBoxId = gid = MgScoreBoxCreate(136, 32);
    MgScoreBoxPosSet(gid, lbl_1_data_EE0.x, lbl_1_data_EE0.y);
    MgScoreBoxDispSet(gid, FALSE);
    score = MgScoreCreate(DATANUM(DATA_mgconst, 0x30), -1, TRUE);
    work->minScore = score;
    MgScoreMaxDigitSet(score, 1);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_EE0.x - 48.0f, lbl_1_data_EE0.y);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    score = MgScoreCreate(DATANUM(DATA_mgconst, 0x30), -1, TRUE);
    work->secScore = score;
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_EE0.x - 16.0f, lbl_1_data_EE0.y);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    score = MgScoreCreate(DATANUM(DATA_mgconst, 0x30), -1, TRUE);
    work->subSecScore = score;
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 32.0f + lbl_1_data_EE0.x, lbl_1_data_EE0.y);
    MgScoreColorSet(score, 255, 255, 255);
    MgScorePriSet(score, 10);
    grpId = HuSprGrpCreate(2);
    work->timerGrpId = grpId;
    HuSprGrpPosSet(grpId, lbl_1_data_EE0.x, lbl_1_data_EE0.y);
    anim = work->minScore->digitAnim;
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 10));
    HuSprPosSet(grpId, 0, -32.0f, 0.0f);
    HuSprColorSet(grpId, 0, 255, 255, 255);
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(anim, 50, 11));
    HuSprPosSet(grpId, 1, 16.0f, 0.0f);
    HuSprColorSet(grpId, 1, 255, 255, 255);
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(grpId, i, HUSPR_ATTR_NOANIM);
        HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_1B2A0(OMOBJ *obj)
{
    M699_SCOREWORK *work = obj->data;
    s32 i;
    s32 value;
    s32 time;
    s16 grpId;

    switch (work->timerMode) {
        case 0:
            if (MgSeqModeGet() != 3) {
                break;
            }
            work->timerMode++;
            work->timerTpLvl = 0.0f;
            MgScoreBoxDispSet(work->timerBoxId, TRUE);
            MgScoreDispOn(work->minScore);
            MgScoreDispOn(work->secScore);
            MgScoreDispOn(work->subSecScore);
            grpId = work->timerGrpId;
            for (i = 0; i < 2; i++) {
                HuSprAttrReset(grpId, i, HUSPR_ATTR_DISPOFF);
            }
        case 1:
            if ((work->timerTpLvl += 0.1) < 1.0) {
                break;
            }
            work->timerMode++;
            work->timerTpLvl = 1.0f;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->timerMode++;
        case 3:
            if (--work->timer > 0) {
                break;
            }
            work->timerMode++;
        case 4:
            if ((work->timerTpLvl -= 0.1) <= 0.0) {
                work->timerMode++;
                work->timerTpLvl = 0.0f;
                MgScoreBoxDispSet(work->timerBoxId, FALSE);
                MgScoreDispOff(work->minScore);
                MgScoreDispOff(work->secScore);
                MgScoreDispOff(work->subSecScore);
                grpId = work->timerGrpId;
                for (i = 0; i < 2; i++) {
                    HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
                }
            }
            break;
        case 5:
            break;
    }
    MgScoreBoxTPLvlSet(work->timerBoxId, work->timerTpLvl);
    MgScoreTPLvlSet(work->minScore, work->timerTpLvl);
    MgScoreTPLvlSet(work->secScore, work->timerTpLvl);
    MgScoreTPLvlSet(work->subSecScore, work->timerTpLvl);
    grpId = work->timerGrpId;
    for (i = 0; i < 2; i++) {
        HuSprTPLvlSet(grpId, i, work->timerTpLvl);
    }
    time = work->timer;
    value = time / 3600;
    time -= value * 3600;
    MgScoreValueSet(work->minScore, value);
    value = time / 60;
    MgScoreValueSet(work->secScore, value);
    value = time % 60;
    MgScoreValueSet(work->subSecScore, value * 100 / 60);
}

void fn_1_1B5A0(s32 team, s32 point)
{
    M699_SCOREWORK *work = lbl_1_bss_A60->data;
    M699_SCORETEAM *t = &work->team[team];

    point += t->score;
    if (point > 999) {
        point = 999;
    }
    t->score = point;
    fn_1_1AEDC(work->team[0].score, work->team[1].score, team);
    HuAudFXPlay(2343);
}

s32 fn_1_1B650(s32 team)
{
    OMOBJ *obj;
    M699_SCOREWORK *work;

    obj = lbl_1_bss_A60;
    work = obj->data;
    return work->team[team].score;
}

s32 fn_1_1B688(void)
{
    return 0;
}

s32 fn_1_1B690(void)
{
    OMOBJ *obj;
    M699_SCOREWORK *work;

    obj = lbl_1_bss_A60;
    work = obj->data;
    if (MgSeqModeGet() == 6) {
        work->timer = 0;
    }
    return work->timer;
}
