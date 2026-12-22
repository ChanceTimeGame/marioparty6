/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: the 0.5 and 3.0 of sqrtf are pooled with the
   file's own constants (.rodata 0x70). */
#define _MATH_H
#include "REL/m607DLL/m607.h"
#include "string.h"

#include "datadir_enum.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double acos(double x);
double atan2(double y, double x);
double cos(double x);
double sin(double x);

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

static inline float sinf(float x)
{
    return (float)sin((double)x);
}

static inline float cosf(float x)
{
    return (float)cos((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

/* The angle of a direction on the ground */
static inline float M607AngleGet(float x, float z)
{
    return atan2f(x, z);
}

static inline s16 M607TimeGet(void)
{
    return GwMgTime;
}

/* .bss comes out in reverse definition order */
M607_PLAYER *lbl_1_bss_4C[M607_PLAYER_MAX];
M607_NPC *lbl_1_bss_24[M607_NPC_MAX];
M607_BOSS *lbl_1_bss_20;
s32 lbl_1_bss_10[M607_PLAYER_MAX]; /* result: 1 won, -1 lost, 0 nobody scored */
s32 lbl_1_bss_C; /* 1 once the opening camera has stopped */
s32 lbl_1_bss_8; /* what the result scene waits for: 6 when all is done */

/* The boss's motion speeds */
const float lbl_1_rodata_84[4] = { 1.0f, 2.2f, 1.0f, 1.0f };

const HuVecF lbl_1_rodata_94 = { -898.0f, 167.0f, -656.0f };

/* Day and night */
unsigned int lbl_1_data_28[2][4] = {
    { DATANUM(DATA_m607, 0x05), DATANUM(DATA_m607, 0x06), DATANUM(DATA_m607, 0x09), DATANUM(DATA_m607, 0x0A) },
    { DATANUM(DATA_m607, 0x07), DATANUM(DATA_m607, 0x08), DATANUM(DATA_m607, 0x09), DATANUM(DATA_m607, 0x0A) },
};

unsigned int lbl_1_data_48[M607_PLAYER_MOT_MAX] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x20),
    DATANUM(DATA_mario, 0x2C),
    DATANUM(DATA_mario, 0x2B),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    0,
};

/* The boss's motions */
unsigned int lbl_1_data_6C[4] = {
    DATANUM(DATA_m607, 0x01),
    DATANUM(DATA_m607, 0x02),
    DATANUM(DATA_m607, 0x03),
    DATANUM(DATA_m607, 0x04),
};

unsigned int lbl_1_data_7C[5] = {
    DATANUM(DATA_m607, 0x0F),
    DATANUM(DATA_m607, 0x10),
    DATANUM(DATA_m607, 0x11),
    DATANUM(DATA_m607, 0x12),
    DATANUM(DATA_m607, 0x13),
};

unsigned int lbl_1_data_90[5] = {
    DATANUM(DATA_m607, 0x14),
    DATANUM(DATA_m607, 0x15),
    DATANUM(DATA_m607, 0x16),
    DATANUM(DATA_m607, 0x17),
    DATANUM(DATA_m607, 0x18),
};

/* Start positions */
HuVecF lbl_1_data_A4[M607_PLAYER_MAX] = {
    { -300.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
    { -300.0f, 0.0f, 300.0f },
    { 300.0f, 0.0f, 300.0f },
};

/* Score box positions */
HuVecF lbl_1_data_D4[M607_PLAYER_MAX] = {
    { 55.0f, 59.0f, 0.0f },
    { 175.0f, 59.0f, 0.0f },
    { 401.0f, 59.0f, 0.0f },
    { 521.0f, 59.0f, 0.0f },
};

HuVecF lbl_1_data_104 = { 0.0f, 0.0f, -300.0f };

/* Result positions */
HuVecF lbl_1_data_110[M607_PLAYER_MAX] = {
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
};

/* Computer players, by difficulty: view angle, turning rate, speed */
float lbl_1_data_140[4] = { 10.0f, 30.0f, 60.0f, 90.0f };
float lbl_1_data_150[4] = { 0.04f, 0.06f, 0.09f, 0.12f };
float lbl_1_data_160[4] = { 8.0f, 9.0f, 10.0f, 10.0f };

/* @@PART1@@ */
float fn_1_364(float x)
{
    return acos(x > 1.0f ? 1.0f : (x < -1.0f ? -1.0f : x));
}

void fn_1_410(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_420(HuVecF *vec)
{
    return sqrtf(vec->x * vec->x + vec->y * vec->y + vec->z * vec->z);
}

float fn_1_540(HuVecF *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

float fn_1_570(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_5A0(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_5D8(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_610(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_648(HuVecF *out, HuVecF *in)
{
    float len = fn_1_420(in);
    float scale;

    if (len > 1.1920929e-7f) {
        scale = 1.0f / len;
        out->x = in->x * scale;
        out->y = in->y * scale;
        out->z = in->z * scale;
    } else {
        len = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
    }
    return len;
}

void fn_1_828(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

void fn_1_860(s16 *a, s16 *b)
{
    s16 temp = *a;

    *a = *b;
    *b = temp;
}

float fn_1_884(HuVecF *point, HuVecF *start, HuVecF *end)
{
    HuVecF diff;
    HuVecF dir;
    HuVecF temp;
    float t;
    float len;

    fn_1_610(&dir, end, start);
    fn_1_610(&diff, point, start);
    t = fn_1_570(&diff, &dir);
    if (t <= 0.0f) {
        t = 0.0f;
    } else {
        len = fn_1_540(&dir);
        if (t >= len) {
            t = 1.0f;
            fn_1_610(&diff, &diff, &dir);
        } else {
            t /= len;
            fn_1_828(&temp, &dir, t);
            fn_1_610(&diff, &diff, &temp);
        }
    }
    return fn_1_540(&diff);
}

M607_NPC *fn_1_9FC(s32 no)
{
    return lbl_1_bss_24[no];
}

M607_PLAYER *fn_1_A14(s32 no)
{
    return lbl_1_bss_4C[no];
}

M607_BOSS *fn_1_A2C(void)
{
    return lbl_1_bss_20;
}

void fn_1_A3C(s32 *order)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] == -1 || grpPlayer[3] == -1) {
        for (i = 0; i < 4; i++) {
            order[i] = i;
        }
    } else {
        for (i = 0; i < 4; i++) {
            order[i] = GwPlayerConf[i].grpNo;
        }
    }
}


void fn_1_B2C(OMOBJ *obj)
{
    M607_WORK *work = obj->data;
    s32 i;
    s32 order[4];

    lbl_1_bss_C = 0;
    work->streamNo = -1;
    work->seNo = -1;
    fn_1_A3C(order);
    fn_1_2BC(10, sizeof(M607_STAGE), fn_1_1180);
    fn_1_2BC(10, sizeof(M607_CAMERA), fn_1_1354);
    for (i = 0; i < M607_PLAYER_MAX; i++) {
        lbl_1_bss_4C[i] = fn_1_2BC(20, sizeof(M607_PLAYER), fn_1_6318);
        lbl_1_bss_4C[i]->no = i;
        lbl_1_bss_4C[i]->posNo = order[i];
    }
    lbl_1_bss_20 = fn_1_2BC(20, sizeof(M607_BOSS), fn_1_90E0);
    fn_1_2BC(30, 0xC10, fn_1_CEA8);
    fn_1_2BC(30, 0x1C28, fn_1_EA48);
    CharEffectLayerSet(5);
    fn_1_35C(obj, fn_1_D7C);
}

void fn_1_D7C(OMOBJ *obj)
{
    M607_WORK *work = obj->data;

    if (work->seNo == -1 && MgSeqModeGet() == 2) {
        s32 seId[2] = { 0x653, 0x654 };

        work->seNo = HuAudFXPlay(seId[M607TimeGet() ? 1 : 0]);
    }
    if (work->seNo != -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 1)) {
        HuAudFXFadeOut(work->seNo, 500);
        work->seNo = -1;
    }
    if (work->streamNo == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        work->streamNo = HuAudSStreamPlay(0x49);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_35C(obj, fn_1_EB4);
        return;
    }
}

void fn_1_EB4(OMOBJ *obj)
{
    M607_WORK *work = obj->data;

    if (MgSeqModeGet() == 6) {
        s32 i;
        s32 max = fn_1_A14(0)->score;
        s32 winner[4] = { -1, -1, -1, -1 };

        for (i = 1; i < M607_PLAYER_MAX; i++) {
            if (max < fn_1_A14(i)->score) {
                max = fn_1_A14(i)->score;
            }
        }
        for (i = 0; i < M607_PLAYER_MAX; i++) {
            lbl_1_bss_10[i] = (max == fn_1_A14(i)->score) ? 1 : -1;
            if (max == 0) {
                lbl_1_bss_10[i] = 0;
            }
        }
        for (i = 0; i < M607_PLAYER_MAX; i++) {
            if (lbl_1_bss_10[i] == 1) {
                s16 charNo = fn_1_A14(i)->charNo;

                winner[work->winnerNum++] = charNo;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = 10;
                }
            }
        }
        MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
        if (work->streamNo != -1) {
            HuAudSStreamFadeOut(work->streamNo, 100);
        }
        fn_1_35C(obj, fn_1_10C8);
        return;
    }
}

void fn_1_10C8(OMOBJ *obj)
{
    M607_WORK *work = obj->data;

    if (MgSeqModeGet() == 8) {
        fn_1_35C(obj, fn_1_1144);
        return;
    }
    if (lbl_1_bss_8 == 6) {
        MgSeqModeNext();
        fn_1_35C(obj, fn_1_1144);
        return;
    }
}

void fn_1_1144(OMOBJ *obj)
{
    M607_WORK *work = obj->data;

    fn_1_35C(obj, NULL);
}

void fn_1_1180(OMOBJ *obj)
{
    M607_STAGE *work = obj->data;
    s32 i;

    work->obj = omAddObjEx(lbl_1_bss_4, 0x7FDA, 4, 0, OM_GRP_NONE, NULL);
    for (i = 0; i < 4; i++) {
        work->obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_28[M607TimeGet() ? 1 : 0][i]);
    }
    Hu3DModelLightInfoSet(work->obj->mdlId[0], TRUE);
    Hu3DModelShadowMapSet(work->obj->mdlId[1]);
    Hu3DModelDispOff(work->obj->mdlId[2]);
    Hu3DModelDispOff(work->obj->mdlId[3]);
    MgActorColMapInit(&work->obj->mdlId[2], 2, 128);
    work->timer = 0;
    fn_1_35C(obj, fn_1_12CC);
}

void fn_1_12CC(OMOBJ *obj)
{
    M607_STAGE *work = obj->data;

    work->timer++;
    if (work->timer == 60) {
        HuAudFXPlay(0x650);
    } else if (work->timer == 120) {
        HuAudFXPlay(0x651);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_35C(obj, NULL);
        return;
    }
}

void fn_1_1354(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    work->endMotId = Hu3DMotionCreateData(DATANUM(DATA_m607, 0x0C));
    work->motId = Hu3DMotionCreateData(DATANUM(DATA_m607, 0x0B));
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    work->maxTime = Hu3DMotionMotionMaxTimeGet(work->motId);
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    Hu3DModelKill(work->mdlId);
    Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &target);
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    Hu3DCameraMotionStart(work->mdlId, HU3D_CAM0);
    fn_1_35C(obj, fn_1_144C);
}

void fn_1_144C(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 2) {
        MgSeqModeChangeOff();
        fn_1_35C(obj, fn_1_14A0);
        return;
    }
}

void fn_1_14A0(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;

    if (Hu3DMotionEndCheck(work->mdlId)) {
        HuVecF pos;
        HuVecF up;
        HuVecF target;
        HuVecF dir;

        Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
        fn_1_610(&dir, &target, &pos);
        fn_1_648(&dir, &dir);
        HuAudFXListnerSet(&pos, &dir, 3000.0f, 1000.0f);
        lbl_1_bss_C = 1;
        fn_1_35C(obj, fn_1_1720);
        return;
    }
}

void fn_1_1720(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;

    MgSeqModeChangeOn();
    fn_1_35C(obj, fn_1_1764);
}

void fn_1_1764(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;

    if (MgSeqModeGet() == 7) {
        Hu3DModelKill(work->mdlId);
        work->mdlId = Hu3DModelCameraCreate(work->endMotId, HU3D_CAM0);
        Hu3DCameraMotionStart(work->mdlId, HU3D_CAM0);
        fn_1_35C(obj, fn_1_17DC);
        return;
    }
}

void fn_1_17DC(OMOBJ *obj)
{
    M607_CAMERA *work = obj->data;

    if (Hu3DMotionEndCheck(work->mdlId)) {
        lbl_1_bss_8++;
        fn_1_35C(obj, NULL);
        return;
    }
}

void fn_1_184C(s32 playerNo, s32 npcNo)
{
    M607_PLAYER *player = fn_1_A14(playerNo);
    M607_NPC *npc = fn_1_9FC(npcNo);

    player->state = 1;
    player->npc = npc;
}

void fn_1_18B4(s32 playerNo)
{
    M607_PLAYER *player = fn_1_A14(playerNo);
    s32 point = (player->npc->no == 0 || player->npc->no == 1) ? 3 : 1;

    player->state = 2;
    player->score += point;
    if (player->score > 99) {
        player->score = 99;
    }
    MgScoreValueSet(player->scoreP, player->score);
}

s32 fn_1_1974(s32 playerNo)
{
    M607_PLAYER *player = fn_1_A14(playerNo);

    return player->state;
}

M607_NPC *fn_1_19A0(s32 playerNo)
{
    M607_PLAYER *player = fn_1_A14(playerNo);

    return player->npc;
}

/* The players' body contact hook */
int fn_1_19CC(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->paramB >= M607_PARAM_NPC && b->paramB < M607_PARAM_NPC + M607_NPC_MAX) {
        s32 npcNo = b->paramB - M607_PARAM_NPC;
        s32 playerNo = a->paramB;

        if (fn_1_D630(npcNo) == 2 && fn_1_1974(playerNo) == 0 && fn_1_19A0(playerNo) == NULL) {
            fn_1_184C(playerNo, npcNo);
            fn_1_D468(npcNo, playerNo);
        }
        return TRUE;
    }
    if (b->paramB == M607_PARAM_BOSS) {
        s32 playerNo = a->paramB;

        if (fn_1_19A0(playerNo) != NULL && fn_1_84C8() && fn_1_1974(playerNo) == 0) {
            HuVecF pos;
            HuVecF pos2D;
            float pan;
            s32 npcNo = fn_1_19A0(playerNo)->no;

            fn_1_18B4(playerNo);
            MgActorPosGet(fn_1_A14(playerNo)->player->actor, &pos);
            Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
            pan = 64.0f * (pos2D.x / 576.0f);
            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
            pan += 32.0f;
            if (fn_1_19A0(playerNo)->no == 0 || fn_1_19A0(playerNo)->no == 1) {
                HuAudFXPlayPan(0x656, pan);
            } else {
                HuAudFXPlayPan(0x655, pan);
            }
            fn_1_8474(playerNo);
        }
        return TRUE;
    }
    return TRUE;
}

/* Starts a motion, with the carrying motion over it */
void fn_1_1D80(M607_PLAYER *player, s32 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        if (player->ovlF) {
            Hu3DMotionOverlayReset(player->player->actor->mdlId);
            player->ovlF = FALSE;
        }
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[motNo], 0.0f, shift, attr);
        if (player->npc != NULL) {
            switch (motNo) {
                case 0:
                case 1:
                case 2:
                    Hu3DMotionOverlaySet(player->player->actor->mdlId, player->player->omObj->mtnId[5]);
                    Hu3DModelAttrSet(player->player->actor->mdlId, HU3D_MOTATTR_OVL_LOOP);
                    player->ovlF = TRUE;
                    break;
            }
        }
    }
}

/* Turns a player towards an angle and walks */
void fn_1_1E90(M607_PLAYER *player, float angle, float speed)
{
    float rate = lbl_1_data_150[GwPlayerConf[player->no].comDif];
    float rot = M_PI * (player->player->actor->rotY / 180.0f);
    HuVecF goal;
    HuVecF dir;
    float diff;
    float cross;
    float newRot;

    fn_1_410(&goal, sinf(angle), 0.0f, cosf(angle));
    fn_1_410(&dir, sinf(rot), 0.0f, cosf(rot));
    diff = fn_1_364(fn_1_570(&goal, &dir));
    cross = (goal.x * dir.z) - (goal.z * dir.x);
    newRot = rot;
    if (cross >= 0.0f) {
        newRot += diff * rate;
    } else if (cross < 0.0f) {
        newRot -= diff * rate;
    }
    while (newRot > 2 * M_PI) {
        newRot -= 2 * M_PI;
    }
    while (newRot < -(2 * M_PI)) {
        newRot += 2 * M_PI;
    }
    player->player->actor->rotY = (180.0f * newRot) / M_PI;
    fn_1_410(&player->player->actor->vel, 0.0f, 0.0f, speed);
}

/* Looks for something to pick up */
BOOL fn_1_21F8(M607_PLAYER *player, float viewAngle, M607_NPC **npc)
{
    HuVecF pos;
    HuVecF npcPos;
    HuVecF dir;
    HuVecF front;
    HuVecF otherPos;
    HuVecF bossPos;
    M607_NPC *best = NULL;
    float bestDist = 10000.0f;
    float rot;
    float dist;
    float angle;
    s32 i;
    s32 j;
    s32 firstF;
    s32 blockF;

    MgActorPosGet(player->player->actor, &pos);
    rot = M_PI * (player->player->actor->rotY / 180.0f);
    if (GwPlayerConf[player->no].comDif == 3) {
        u32 sec = (u32)MgSeqTimerValueGet() / 60;

        if (sec < 18 && sec > 15 && player->npc == NULL) {
            return FALSE;
        }
        if (sec < 8 && sec > 5 && player->npc == NULL && fn_1_9FC(0)->state != 2) {
            return FALSE;
        }
    }
    for (i = 0; i < M607_NPC_MAX; i++) {
        M607_NPC *npcP;

        firstF = FALSE;
        npcP = fn_1_9FC(i);
        if (npcP == NULL || (npcP->state != 2 && npcP->state != 1)) {
            continue;
        }
        MgActorPosGet(npcP->actor, &npcPos);
        npcPos.y = 0.0f;
        fn_1_610(&dir, &npcPos, &pos);
        dist = fn_1_648(&dir, &dir);
        front.x = sinf(rot);
        front.z = cosf(rot);
        front.y = 0.0f;
        fn_1_648(&front, &front);
        angle = fn_1_364(fn_1_570(&front, &dir));
        if (npcP->unk30 && (GwPlayerConf[player->no].comDif == 2 || GwPlayerConf[player->no].comDif == 3)) {
            firstF = TRUE;
        }
        if ((angle < (M_PI * viewAngle) / 180.0 && bestDist > dist) || firstF) {
            M607_BOSS *boss;

            blockF = FALSE;
            for (j = 0; j < M607_PLAYER_MAX; j++) {
                M607_PLAYER *other = fn_1_A14(j);

                if (other != player) {
                    MgActorPosGet(other->player->actor, &otherPos);
                    if (fn_1_884(&otherPos, &pos, &npcPos) <= 3600.0f) {
                        blockF = TRUE;
                        break;
                    }
                }
            }
            boss = fn_1_A2C();
            MgActorPosGet(boss->actor, &bossPos);
            if (fn_1_884(&bossPos, &pos, &npcPos) <= 3600.0f) {
                blockF = TRUE;
            }
            if (!blockF) {
                bestDist = dist;
                best = npcP;
                if (firstF) {
                    break;
                }
            }
        }
    }
    if (best == NULL) {
        return FALSE;
    }
    if (npc != NULL) {
        *npc = best;
    }
    return TRUE;
}

/* Bends an angle away from a player that is near */
float fn_1_2BEC(M607_PLAYER *player, float angle)
{
    float rot = angle;
    HuVecF pos;
    HuVecF front;
    HuVecF otherPos;
    HuVecF dir;
    s32 i;

    MgActorPosGet(player->player->actor, &pos);
    front.x = sinf(angle);
    front.z = cosf(angle);
    front.y = 0.0f;
    for (i = 0; i < M607_PLAYER_MAX; i++) {
        M607_PLAYER *other = fn_1_A14(i);

        if (other != player) {
            float dist;

            MgActorPosGet(other->player->actor, &otherPos);
            fn_1_610(&dir, &otherPos, &pos);
            dist = fn_1_648(&dir, &dir);
            if (dist < 100.0f) {
                float diff = fn_1_364(fn_1_570(&dir, &front));
                float cross = (front.x * dir.z) - (front.z * dir.x);

                if (cross >= 0.0f) {
                    rot += 0.5f * diff;
                } else {
                    rot -= 0.5f * diff;
                }
                if (rot > 2 * M_PI || rot < -(2 * M_PI)) {
                    rot = 0.0f;
                }
                break;
            }
        }
    }
    return rot;
}

/* Walks to random places */
void fn_1_3048(M607_PLAYER *player)
{
    HuVecF pos;
    HuVecF dir;
    HuVecF otherPos;
    HuVecF away;
    HuVecF otherDir;
    float dist;
    float otherDist;
    s32 i;

    MgActorPosGet(player->player->actor, &pos);
    fn_1_610(&dir, &player->targetPos, &pos);
    dist = fn_1_648(&dir, &dir);
    for (i = 0; i < M607_PLAYER_MAX; i++) {
        M607_PLAYER *other = fn_1_A14(i);

        if (other != player) {
            MgActorPosGet(other->player->actor, &otherPos);
            fn_1_610(&otherDir, &other->targetPos, &otherPos);
            fn_1_610(&away, &otherPos, &pos);
            otherDist = fn_1_648(&away, &away);
            if (otherDist < 100.0f) {
                fn_1_828(&dir, &dir, 10.0f);
                fn_1_828(&away, &away, 0.5f * -(100.0f - otherDist));
                fn_1_5D8(&dir, &dir, &away);
                fn_1_648(&dir, &dir);
            }
        }
    }
    fn_1_1E90(player, M607AngleGet(dir.x, dir.z), player->speed);
    if (dist < 200.0f) {
        float angle = 180.0f * frandf();
        float radius = 600.0f * frandf();

        player->targetPos.x = radius * sin((2 * M_PI * angle) / 180.0);
        player->targetPos.y = 0.0f;
        player->targetPos.z = radius * cos((2 * M_PI * angle) / 180.0);
    }
}

/* Walks between a random place and the boss */
void fn_1_3A8C(M607_PLAYER *player)
{
    HuVecF pos;
    HuVecF dir;
    HuVecF bossPos;
    HuVecF bossDir;
    HuVecF otherPos;
    HuVecF away;
    HuVecF otherDir;
    float dist;
    float otherDist;
    s32 i;

    MgActorPosGet(fn_1_A2C()->actor, &bossPos);
    MgActorPosGet(player->player->actor, &pos);
    fn_1_610(&bossDir, &bossPos, &pos);
    fn_1_648(&bossDir, &bossDir);
    fn_1_610(&dir, &player->targetPos, &pos);
    dist = fn_1_648(&dir, &dir);
    fn_1_5D8(&dir, &dir, &bossDir);
    fn_1_648(&dir, &dir);
    for (i = 0; i < M607_PLAYER_MAX; i++) {
        M607_PLAYER *other = fn_1_A14(i);

        if (other != player) {
            MgActorPosGet(other->player->actor, &otherPos);
            fn_1_610(&otherDir, &other->targetPos, &otherPos);
            fn_1_610(&away, &otherPos, &pos);
            otherDist = fn_1_648(&away, &away);
            if (otherDist < 100.0f) {
                fn_1_828(&dir, &dir, 10.0f);
                fn_1_828(&away, &away, 0.5f * -(100.0f - otherDist));
                fn_1_5D8(&dir, &dir, &away);
                fn_1_648(&dir, &dir);
            }
        }
    }
    fn_1_1E90(player, M607AngleGet(dir.x, dir.z), player->speed);
    if (dist < 200.0f) {
        float angle = 180.0f * frandf();
        float radius = 600.0f * frandf();

        player->targetPos.x = radius * sin((2 * M_PI * angle) / 180.0);
        player->targetPos.y = 0.0f;
        player->targetPos.z = radius * cos((2 * M_PI * angle) / 180.0);
    }
}

/* The computer players' step */
void fn_1_4878(M607_PLAYER *player)
{
    HuVecF pos;

    if (GwPlayerConf[player->no].comDif == 0) {
        fn_1_3048(player);
        return;
    }
    MgActorPosGet(player->player->actor, &pos);
    if (player->npc == NULL) {
        M607_NPC *npc;

        if (fn_1_21F8(player, player->viewAngle, &npc)) {
            HuVecF dir;
            HuVecF npcPos;
            float angle;

            MgActorPosGet(npc->actor, &npcPos);
            fn_1_610(&dir, &npcPos, &pos);
            fn_1_648(&dir, &dir);
            angle = M607AngleGet(dir.x, dir.z);
            fn_1_1E90(player, angle, player->speed);
        } else {
            player->player->actor->rotY += 2.0f + (2.0f * GwPlayerConf[player->no].comDif);
            fn_1_1E90(player, M_PI * (player->player->actor->rotY / 180.0f),
                0.5f * lbl_1_data_160[GwPlayerConf[player->no].comDif]);
        }
    } else if (GwPlayerConf[player->no].comDif == 1) {
        fn_1_3A8C(player);
    } else if (GwPlayerConf[player->no].comDif == 3) {
        M607_BOSS *boss = fn_1_A2C();
        HuVecF bossPos;

        MgActorPosGet(boss->actor, &bossPos);
        if (boss->state == 1) {
            HuVecF dir;

            fn_1_610(&dir, &bossPos, &pos);
            fn_1_648(&dir, &dir);
            fn_1_1E90(player, M607AngleGet(dir.x, dir.z), player->speed);
        } else {
            HuVecF dir;
            HuVecF goal;
            HuVecF front;
            HuVecF goalDir;
            float dist;
            float rot;

            fn_1_610(&dir, &bossPos, &pos);
            dist = fn_1_648(&dir, &dir);
            rot = M_PI * (boss->actor->rotY / 180.0f);
            front.x = sinf(rot);
            front.y = 0.0f;
            front.z = cosf(rot);
            fn_1_828(&front, &front, dist);
            fn_1_5D8(&goal, &bossPos, &front);
            fn_1_610(&goalDir, &goal, &pos);
            fn_1_648(&goalDir, &goalDir);
            fn_1_1E90(player, M607AngleGet(goalDir.x, goalDir.z), player->speed);
        }
    } else {
        HuVecF bossPos;
        HuVecF dir;

        MgActorPosGet(fn_1_A2C()->actor, &bossPos);
        fn_1_610(&dir, &bossPos, &pos);
        fn_1_648(&dir, &dir);
        fn_1_1E90(player, M607AngleGet(dir.x, dir.z), player->speed);
    }
}

void fn_1_6318(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;
    MGACTOR_PARAM param = { 0 };
    float angle;
    float radius;

    work->timer = 0;
    work->charNo = GwPlayerConf[work->no].charNo;
    work->state = 0;
    work->npc = NULL;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_19CC;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, CHAR_MODEL1, HU3D_CAM0, MGPLAYER_ACTFLAG_WALK, lbl_1_data_48);
    MgPlayerComStkOn(work->player);
    memcpy(work->motId, work->player->omObj->mtnId, sizeof(work->motId));
    Hu3DModelShadowSet(work->player->actor->mdlId);
    MgActorPosSet(work->player->actor, &lbl_1_data_A4[work->posNo]);
    fn_1_1D80(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelDispOff(work->player->actor->mdlId);
    work->boxId = MgScoreBoxCreateChar(96, 48, work->charNo);
    MgScoreBoxPosSet(work->boxId, lbl_1_data_D4[work->posNo].x, lbl_1_data_D4[work->posNo].y);
    MgScoreBoxDispSet(work->boxId, FALSE);
    work->scoreP = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
    MgScoreMaxDigitSet(work->scoreP, 2);
    MgScoreDispOff(work->scoreP);
    MgScorePosSet(work->scoreP, 7.0f + lbl_1_data_D4[work->posNo].x, lbl_1_data_D4[work->posNo].y);
    MgScoreColorSet(work->scoreP, 255, 216, 21);
    MgScoreValueSet(work->scoreP, 0);
    angle = 180.0f * frandf();
    radius = 300.0f * frandf();
    work->targetPos.x = radius * sin((M_PI * angle) / 180.0);
    work->targetPos.y = 0.0f;
    work->targetPos.z = radius * cos((M_PI * angle) / 180.0);
    fn_1_35C(obj, fn_1_6728);
}

void fn_1_6728(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 2) {
        work->timer = 0;
        fn_1_35C(obj, fn_1_6784);
        return;
    }
}

void fn_1_6784(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    work->timer++;
    if (work->timer == 240) {
        Hu3DModelDispOn(work->player->actor->mdlId);
        return;
    }
    if (MgSeqModeGet() == 5) {
        MgScoreBoxDispSet(work->boxId, TRUE);
        MgScoreDispOn(work->scoreP);
        work->timer = 0;
        fn_1_35C(obj, fn_1_6828);
        return;
    }
}

void fn_1_6828(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (GwPlayerConf[work->no].type != 0) {
        work->viewAngle = lbl_1_data_140[GwPlayerConf[work->no].comDif];
        work->speed = lbl_1_data_160[GwPlayerConf[work->no].comDif];
        fn_1_35C(obj, fn_1_69D4);
    } else {
        MgPlayerComStkOff(work->player);
        fn_1_35C(obj, fn_1_6908);
    }
}

/* A human player */
void fn_1_6908(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_35C(obj, fn_1_74DC);
        return;
    }
    if (work->state == 1) {
        MgPlayerComStkOn(work->player);
        work->timer = 0;
        fn_1_35C(obj, fn_1_6A90);
        return;
    }
    if (work->state == 2) {
        MgPlayerComStkOn(work->player);
        work->timer = 0;
        fn_1_35C(obj, fn_1_6FC4);
        return;
    }
}

/* A computer player */
void fn_1_69D4(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgActorColAttrSet(work->player->actor, 4);
        fn_1_35C(obj, fn_1_74DC);
        return;
    }
    if (work->state == 1) {
        work->timer = 0;
        fn_1_35C(obj, fn_1_6A90);
        return;
    }
    if (work->state == 2) {
        work->timer = 0;
        fn_1_35C(obj, fn_1_6FC4);
        return;
    }
    fn_1_4878(work);
}

/* Picking up */
void fn_1_6A90(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    fn_1_1D80(work, 3, 4.0f, HU3D_MOTATTR_LOOP);
    if (work->timer == 0) {
        HuVecF dir;
        HuVecF pos;
        HuVecF npcPos;

        MgActorPosGet(work->player->actor, &pos);
        MgActorPosGet(work->npc->actor, &npcPos);
        fn_1_610(&dir, &npcPos, &pos);
        fn_1_648(&dir, &dir);
        work->player->actor->rotY = (180.0f * M607AngleGet(dir.x, dir.z)) / M_PI;
    }
    fn_1_410(&work->player->actor->vel, 0.0f, 0.0f, 0.0f);
    work->timer++;
    if (work->timer == 15) {
        work->npc->state = 3;
        omVibrate(work->no, 12, 7, 3);
        return;
    }
    if (Hu3DMotionMotionMaxTimeGet(work->player->omObj->mtnId[3]) <= work->timer) {
        work->state = 0;
        fn_1_1D80(work, 0, 0.0f, HU3D_MOTATTR_LOOP);
        if (GwPlayerConf[work->no].type != 0) {
            fn_1_35C(obj, fn_1_69D4);
        } else {
            MgPlayerComStkOff(work->player);
            fn_1_35C(obj, fn_1_6908);
            return;
        }
    }
}

/* Handing over to the boss */
void fn_1_6FC4(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;
    M607_BOSS *boss;
    HuVecF dir;
    HuVecF pos;
    HuVecF bossPos;

    work->motNo = -1;
    fn_1_1D80(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    boss = fn_1_A2C();
    MgActorPosGet(work->player->actor, &pos);
    MgActorPosGet(boss->actor, &bossPos);
    fn_1_610(&dir, &bossPos, &pos);
    fn_1_648(&dir, &dir);
    work->player->actor->rotY = (180.0f * M607AngleGet(dir.x, dir.z)) / M_PI;
    work->timer++;
    if (work->timer == 15) {
        s32 npcNo = work->npc->no;

        fn_1_D4C4(npcNo);
        omVibrate(work->no, 20, 7, 3);
        return;
    }
    if (work->timer >= 30) {
        work->npc = NULL;
        work->state = 0;
        work->motNo = -1;
        fn_1_1D80(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        if (GwPlayerConf[work->no].type != 0) {
            fn_1_35C(obj, fn_1_69D4);
        } else {
            MgPlayerComStkOff(work->player);
            fn_1_35C(obj, fn_1_6908);
            return;
        }
    }
}

void fn_1_74DC(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (work->npc != NULL) {
        Hu3DModelDispOff(work->npc->obj->mdlId[0]);
        work->npc = NULL;
        work->motNo = -1;
        fn_1_1D80(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    }
    fn_1_35C(obj, fn_1_761C);
}

void fn_1_761C(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 7) {
        MgPlayerComStkOn(work->player);
        fn_1_1D80(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
        fn_1_35C(obj, fn_1_7740);
        return;
    }
}

/* Walks to the result position */
void fn_1_7740(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;
    HuVecF goal = lbl_1_data_110[work->posNo];
    HuVecF pos;
    HuVecF dir;
    float dist;
    s32 i;

    if (lbl_1_bss_10[work->no] == 1) {
        goal.z = 200.0f;
    }
    MgActorPosGet(work->player->actor, &pos);
    fn_1_610(&dir, &goal, &pos);
    dist = fn_1_648(&dir, &dir);
    if (dist < 30.0f) {
        work->player->actor->rotY = 0.0f;
        lbl_1_bss_8++;
        MgActorPosSetRaw(work->player->actor, &goal);
        fn_1_35C(obj, fn_1_82D4);
        return;
    }
    for (i = 0; i < M607_PLAYER_MAX; i++) {
        M607_PLAYER *other = fn_1_A14(i);

        if (other != work) {
            HuVecF otherPos;
            HuVecF away;
            HuVecF otherDir;
            float otherDist;

            MgActorPosGet(other->player->actor, &otherPos);
            fn_1_610(&otherDir, &lbl_1_data_110[work->posNo], &otherPos);
            fn_1_610(&away, &otherPos, &pos);
            if (fn_1_420(&away) > dist) {
                continue;
            }
            otherDist = fn_1_648(&away, &away);
            if (otherDist < 100.0f) {
                fn_1_828(&dir, &dir, 10.0f);
                fn_1_828(&away, &away, 0.5f * -(100.0f - otherDist));
                fn_1_5D8(&dir, &dir, &away);
                fn_1_648(&dir, &dir);
            }
        }
    }
    {
        float angle = M607AngleGet(dir.x, dir.z);
        float rot = M_PI * (work->player->actor->rotY / 180.0f);
        HuVecF goalDir;
        HuVecF front;
        float diff;
        float cross;
        float newRot;
        float speed;

        fn_1_410(&goalDir, sinf(angle), 0.0f, cosf(angle));
        fn_1_410(&front, sinf(rot), 0.0f, cosf(rot));
        diff = fn_1_364(fn_1_570(&goalDir, &front));
        cross = (goalDir.x * front.z) - (goalDir.z * front.x);
        newRot = rot;
        if (cross >= 0.0f) {
            newRot += 0.2f * diff;
        } else if (cross < 0.0f) {
            newRot -= 0.2f * diff;
        }
        while (newRot > 2 * M_PI) {
            newRot -= 2 * M_PI;
        }
        while (newRot < -(2 * M_PI)) {
            newRot += 2 * M_PI;
        }
        work->player->actor->rotY = (180.0f * newRot) / M_PI;
        speed = (10.0f > dist) ? dist : 10.0f;
        fn_1_410(&work->player->actor->vel, 0.0f, 0.0f, speed);
    }
}

/* @@PART2@@ */
/* @@END@@ */
