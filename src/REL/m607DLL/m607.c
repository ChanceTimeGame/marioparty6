/* @@HEAD@@ */
#define _MATH_H
#include "REL/m607DLL/m607.h"
#include "datadir_enum.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double cos(double x);
double sin(double x);
double acos(double x);
double atan2(double y, double x);
int rand8(void);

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

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}


/* .bss comes out in reverse definition order */
M607_PLAYER *lbl_1_bss_4C[4];
M607_NPC *lbl_1_bss_24[10];
M607_BOSS *lbl_1_bss_20;
s32 lbl_1_bss_10[4];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;

unsigned int lbl_1_data_6C[4] = {
    DATANUM(DATA_m607, 1),
    DATANUM(DATA_m607, 2),
    DATANUM(DATA_m607, 3),
    DATANUM(DATA_m607, 4),
};

unsigned int lbl_1_data_7C[5] = {
    DATANUM(DATA_m607, 15),
    DATANUM(DATA_m607, 16),
    DATANUM(DATA_m607, 17),
    DATANUM(DATA_m607, 18),
    DATANUM(DATA_m607, 19),
};

unsigned int lbl_1_data_90[5] = {
    DATANUM(DATA_m607, 20),
    DATANUM(DATA_m607, 21),
    DATANUM(DATA_m607, 22),
    DATANUM(DATA_m607, 23),
    DATANUM(DATA_m607, 24),
};

HuVecF lbl_1_data_104 = { 0.0f, 0.0f, -300.0f };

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

/* The boss's motion speeds */
const float lbl_1_rodata_84[4] = { 1.0f, 2.2f, 1.0f, 1.0f };

/* Where the crowd flies from */
const HuVecF lbl_1_rodata_94 = { -898.0f, 167.0f, -656.0f };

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

void fn_1_1D80(M607_PLAYER *player, s32 motNo, float shift, u32 attr)
{
    if (player->motNo != motNo) {
        player->motNo = motNo;
        if (player->ovlF) {
            Hu3DMotionOverlayReset(player->player->actor->mdlId);
            player->ovlF = FALSE;
        }
        CharMotionShiftSet(player->charNo, player->player->omObj->mtnId[motNo], 0.0f, shift, attr);
        if (player->npc && (motNo == 0 || motNo == 1 || motNo == 2)) {
            Hu3DMotionOverlaySet(player->player->actor->mdlId, player->player->omObj->mtnId[5]);
            Hu3DModelAttrSet(player->player->actor->mdlId, HU3D_MOTATTR_OVL_LOOP);
            player->ovlF = TRUE;
        }
    }
}

/* @@PART1@@ */
/* @@PART2@@ */
/* A character of the crowd that flies across the stage (size 0x30) */
typedef struct M607Fly_s {
    HU3D_MODELID mdlId; /* 0x00 */
    HuVecF pos; /* 0x04 */
    float unk10; /* 0x10 */
    float velY; /* 0x14 */
    float unk18; /* 0x18 */
    float phase; /* 0x1C */
    float speed; /* 0x20 */
    float radius; /* 0x24 */
    float rotX; /* 0x28 */
    s32 timer; /* 0x2C */
} M607_FLY;

#define M607_FLY_MAX 150

/* The rising items' object (fn_1_EA48) (size 0x1C28) */
typedef struct M607FlyMan_s {
    M607_FLY fly[M607_FLY_MAX]; /* 0x0000 */
    s32 timer; /* 0x1C20 */
    HU3D_MODELID effMdlId; /* 0x1C24: particle */
} M607_FLYMAN;

/* The item object (fn_1_CEA8) (size 0xC10) */
typedef struct M607NpcMan_s {
    HuVecF pos[256]; /* 0x000: where an item may fall */
    s32 posNum; /* 0xC00 */
    s32 bigF[2]; /* 0xC04: a big item has been dropped */
    s32 unkC0C; /* 0xC0C */
} M607_NPCMAN;

void fn_1_8324(OMOBJ *obj);
void fn_1_93D8(OMOBJ *obj);
void fn_1_9590(OMOBJ *obj);
void fn_1_964C(OMOBJ *obj);
void fn_1_9F24(OMOBJ *obj);
void fn_1_AD60(OMOBJ *obj);
void fn_1_B248(OMOBJ *obj);
void fn_1_B998(OMOBJ *obj);
void fn_1_C004(OMOBJ *obj);
void fn_1_C0A8(OMOBJ *obj);
void fn_1_CACC(OMOBJ *obj);
void fn_1_D16C(OMOBJ *obj);
void fn_1_D1C4(OMOBJ *obj);
void fn_1_D464(OMOBJ *obj);
void fn_1_D59C(s32 no);
void fn_1_D83C(OMOBJ *obj);
void fn_1_DCCC(OMOBJ *obj);
void fn_1_DE2C(OMOBJ *obj);
void fn_1_E34C(OMOBJ *obj);
void fn_1_E4D0(OMOBJ *obj);
void fn_1_E544(OMOBJ *obj);
void fn_1_F08C(OMOBJ *obj);
void fn_1_F1D4(OMOBJ *obj);

void fn_1_82D4(OMOBJ *obj)
{
    M607_PLAYER *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_WINNER) {
        fn_1_35C(obj, fn_1_8324);
        return;
    }
}

void fn_1_8324(OMOBJ *obj)
{
    M607_PLAYER *player = obj->data;

    if (lbl_1_bss_10[player->no] == 1) {
        fn_1_1D80(player, 6, 4.0f, HU3D_MOTATTR_NONE);
    } else {
        fn_1_1D80(player, 7, 4.0f, HU3D_MOTATTR_NONE);
    }
}

void fn_1_8474(s32 no)
{
    M607_BOSS *boss = fn_1_A2C();

    boss->state = TRUE;
    boss->player = fn_1_A14(no);
}

BOOL fn_1_84C8(void)
{
    return lbl_1_bss_20->state == FALSE;
}

void fn_1_84E4(M607_BOSS *boss, s32 motNo, float shift, u32 attr)
{
    if (boss->motNo != motNo) {
        boss->motNo = motNo;
        Hu3DMotionShiftSet(boss->obj->mdlId[0], boss->obj->mtnId[motNo], 0.0f, shift, attr);
    }
}

int fn_1_8564(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->paramB >= 200) {
        return FALSE;
    }
    return TRUE;
}

s32 fn_1_8580(M607_BOSS *boss, float radius, s32 *list)
{
    HuVecF pos;
    HuVecF playerPos;
    HuVecF dir;
    s32 num = 0;
    s32 i;

    MgActorPosGet(boss->actor, &pos);
    for (i = 0; i < 4; i++) {
        MgActorPosGet(lbl_1_bss_4C[i]->player->actor, &playerPos);
        fn_1_610(&dir, &playerPos, &pos);
        if (fn_1_420(&dir) <= 40.0f + radius) {
            list[num] = i;
            num++;
        }
    }
    return num;
}

s32 fn_1_8774(M607_BOSS *boss, float radius, s32 *list)
{
    HuVecF pos;
    HuVecF dir;
    s32 near[4];
    HuVecF playerPos;
    HuVecF playerDir;
    float angle = M_PI * boss->actor->rotY / 180.0;
    s32 num = 0;
    s32 nearNum;
    s32 i;

    fn_1_410(&dir, sin(angle), 0.0f, cos(angle));
    MgActorPosGet(boss->actor, &pos);
    nearNum = fn_1_8580(boss, radius, near);
    for (i = 0; i < nearNum; i++) {
        s32 no = near[i];

        MgActorPosGet(lbl_1_bss_4C[i]->player->actor, &playerPos);
        fn_1_610(&playerDir, &playerPos, &pos);
        fn_1_648(&playerDir, &playerDir);
        if (fn_1_570(&playerDir, &dir) > 0.75f) {
            list[num] = no;
            num++;
        }
    }
    return num;
}

void fn_1_8C64(M607_BOSS *boss, float angle, float speed, float rate)
{
    float now = M_PI * (boss->actor->rotY / 180.0f);
    HuVecF dir;
    HuVecF nowDir;
    float diff;
    float cross;
    float next;

    fn_1_410(&dir, sin(angle), 0.0f, cos(angle));
    fn_1_410(&nowDir, sin(now), 0.0f, cos(now));
    diff = fn_1_364(fn_1_570(&dir, &nowDir));
    cross = dir.x * nowDir.z - dir.z * nowDir.x;
    next = now;
    if (cross >= 0.0f) {
        next += diff * rate;
    } else if (cross < 0.0f) {
        next -= diff * rate;
    }
    while (next > 2.0 * M_PI) {
        next -= 2.0 * M_PI;
    }
    while (next < -2.0 * M_PI) {
        next += 2.0 * M_PI;
    }
    boss->actor->rotY = 180.0f * next / M_PI;
    fn_1_410(&boss->actor->vel, 0.0f, 0.0f, speed);
    Hu3DMotionSpeedSet(boss->obj->mdlId[0], lbl_1_rodata_84[boss->motNo]);
}

void fn_1_8FC8(M607_BOSS *boss, HuVecF *pos)
{
    HuVecF dir;
    HuVecF effPos = *pos;

    effPos.y += 150.0f;
    dir.x = sin(M_PI * (180.0f + boss->actor->rotY) / 180.0);
    dir.y = 0.8f;
    dir.z = cos(M_PI * (180.0f + boss->actor->rotY) / 180.0);
    CharEffectCryCreate(1, &effPos, &dir, 1.0f);
}

void fn_1_90E0(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    MGACTOR_PARAM param = { 0 };
    s32 i;

    boss->state = FALSE;
    boss->obj = omAddObjEx(lbl_1_bss_4, 40, 1, 4, -1, NULL);
    boss->obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m607, 0));
    omSetStatBit(boss->obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 4; i++) {
        boss->obj->mtnId[i] = Hu3DJointMotionData(boss->obj->mdlId[0], lbl_1_data_6C[i]);
    }
    fn_1_84E4(boss, 1, 4.0f, HU3D_MOTATTR_LOOP);
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = 100;
    param.type = 6;
    param.narrowHook = fn_1_8564;
    param.attr = 0;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    boss->actor = MgActorCreate(&param, boss->obj->mdlId[0]);
    boss->actor->gravity = 100.0f;
    boss->npcObj = omAddObjEx(lbl_1_bss_4, 40, 1, 1, -1, NULL);
    boss->npcObj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_m607, 25));
    boss->npcObj->mtnId[0] = Hu3DJointMotionData(boss->npcObj->mdlId[0], DATANUM(DATA_m607, 25));
    Hu3DMotionSpeedSet(boss->npcObj->mdlId[0], 1.0f);
    Hu3DModelHookSet(boss->npcObj->mdlId[0], "607dotabata-npcMOV", boss->obj->mdlId[0]);
    Hu3DModelShadowSet(boss->obj->mdlId[0]);
    Hu3DModelShadowSet(boss->npcObj->mdlId[0]);
    fn_1_35C(obj, fn_1_93D8);
}

void fn_1_93D8(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF pos;

    Hu3DModelObjPosGet(boss->npcObj->mdlId[0], "607dotabata-npcMOV", &pos);
    fn_1_8FC8(boss, &pos);
    Hu3DMotionSpeedSet(boss->obj->mdlId[0], lbl_1_rodata_84[boss->motNo]);
    boss->timer++;
    if (Hu3DMotionEndCheck(boss->npcObj->mdlId[0])) {
        Hu3DModelHookReset(boss->npcObj->mdlId[0]);
        Hu3DModelAttrSet(boss->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        fn_1_35C(obj, fn_1_9590);
        return;
    }
}

void fn_1_9590(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;

    boss->timer++;
    if (boss->timer == 250) {
        Hu3DModelAttrReset(boss->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        {
            HuVecF startPos = { 300.0f, 0.0f, 0.0f };

            MgActorPosSet(boss->actor, &startPos);
        }
        boss->actor->rotY = 360.0f * frandf();
        fn_1_35C(obj, fn_1_964C);
        return;
    }
}

void fn_1_964C(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF target;
    HuVecF pos;
    HuVecF dir;
    HuVecF targetDir;
    float dist;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_C004);
        return;
    }
    MgActorPosGet(boss->actor, &pos);
    fn_1_610(&dir, &pos, &center);
    fn_1_648(&dir, &dir);
    fn_1_828(&target, &dir, 500.0f);
    fn_1_610(&targetDir, &target, &pos);
    dist = fn_1_648(&targetDir, &targetDir);
    fn_1_8C64(boss, atan2f(targetDir.x, targetDir.z), 12.0f, 0.1f);
    fn_1_8FC8(boss, &pos);
    if (dist <= 10.0f) {
        boss->side = (rand8() % 2 == 0) ? 1 : -1;
        boss->timer = 0;
        fn_1_35C(obj, fn_1_9F24);
        return;
    }
    if (boss->state == TRUE) {
        boss->timer = 0;
        fn_1_35C(obj, fn_1_B998);
        return;
    }
}

void fn_1_9F24(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF dir;
    HuVecF moveDir;
    HuVecF sideDir;
    HuVecF up;
    s32 list[4];
    float dist;
    float angle;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_C004);
        return;
    }
    MgActorPosGet(boss->actor, &pos);
    fn_1_610(&dir, &center, &pos);
    dist = fn_1_648(&dir, &dir);
    fn_1_410(&up, 0.0f, boss->side, 0.0f);
    fn_1_5A0(&moveDir, &up, &dir);
    sideDir = moveDir;
    fn_1_828(&dir, &dir, (500.0f - dist) / 12.0f);
    fn_1_828(&dir, &dir, -1.0f);
    fn_1_5D8(&moveDir, &moveDir, &dir);
    fn_1_648(&moveDir, &moveDir);
    angle = atan2f(moveDir.x, moveDir.z);
    fn_1_8C64(boss, angle, 12.0f, 0.1f);
    fn_1_8FC8(boss, &pos);
    if (fn_1_8774(boss, 200.0f, list) && rand8() % 20 == 0) {
        s32 type = rand8() % 3;

        if (type == 0) {
            boss->side = -boss->side;
            boss->timer = 0;
            boss->angle = atan2f(-sideDir.x, -sideDir.z);
            fn_1_35C(obj, fn_1_AD60);
            return;
        } else if (type == 1) {
            fn_1_610(&boss->dir, &center, &pos);
            fn_1_648(&boss->dir, &boss->dir);
            boss->timer = 0;
            fn_1_35C(obj, fn_1_B248);
            return;
        }
    } else if (boss->timer++ >= 60) {
        s32 type = rand8() % 3;

        boss->timer = 0;
        if (type == 0) {
            boss->side = -boss->side;
            boss->angle = atan2f(-sideDir.x, -sideDir.z);
            fn_1_35C(obj, fn_1_AD60);
            return;
        } else if (type == 1) {
            fn_1_610(&boss->dir, &center, &pos);
            fn_1_648(&boss->dir, &boss->dir);
            boss->timer = 0;
            fn_1_35C(obj, fn_1_B248);
            return;
        }
    }
    if (boss->state == TRUE) {
        boss->timer = 0;
        fn_1_35C(obj, fn_1_B998);
        return;
    }
}

void fn_1_AD60(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF pos;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_C004);
        return;
    }
    MgActorPosGet(boss->actor, &pos);
    fn_1_8C64(boss, boss->angle, 0.0f, 0.1f);
    fn_1_8FC8(boss, &pos);
    if (boss->timer++ >= 10) {
        boss->timer = 0;
        fn_1_35C(obj, fn_1_9F24);
        return;
    }
    if (boss->state == TRUE) {
        boss->timer = 0;
        fn_1_35C(obj, fn_1_B998);
        return;
    }
}

void fn_1_B248(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF dir;
    s32 list[4];
    float dist;
    float angle;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_C004);
        return;
    }
    MgActorPosGet(boss->actor, &pos);
    fn_1_610(&dir, &center, &pos);
    dist = fn_1_648(&dir, &dir);
    angle = atan2f(dir.x, dir.z);
    fn_1_8C64(boss, angle, 12.0f, 0.1f);
    fn_1_8FC8(boss, &pos);
    if (fn_1_8774(boss, 200.0f, list) && rand8() % 20 == 0) {
        fn_1_35C(obj, fn_1_964C);
        return;
    }
    if (fn_1_570(&boss->dir, &dir) < 0.0f) {
        fn_1_35C(obj, fn_1_964C);
        return;
    }
    if (boss->state == TRUE) {
        boss->timer = 0;
        fn_1_35C(obj, fn_1_B998);
        return;
    }
}

void fn_1_B998(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF dir;
    HuVecF playerPos;
    HuVecF pos;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_C004);
        return;
    }
    fn_1_84E4(boss, 2, 4.0f, HU3D_MOTATTR_LOOP);
    MgActorPosGet(boss->actor, &pos);
    MgActorPosGet(boss->player->player->actor, &playerPos);
    fn_1_610(&dir, &playerPos, &pos);
    fn_1_648(&dir, &dir);
    fn_1_8C64(boss, atan2f(dir.x, dir.z), 0.0f, 0.2f);
    if (boss->timer++ >= 30) {
        boss->state = FALSE;
        fn_1_84E4(boss, 1, 4.0f, HU3D_MOTATTR_LOOP);
        fn_1_D59C(boss->npc->no);
        fn_1_35C(obj, fn_1_964C);
        return;
    }
}

void fn_1_C004(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;

    fn_1_84E4(boss, 0, 4.0f, HU3D_MOTATTR_LOOP);
    if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
        fn_1_35C(obj, fn_1_C0A8);
        return;
    }
}

void fn_1_C0A8(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;
    HuVecF pos;
    HuVecF dir;
    HuVecF playerPos;
    HuVecF playerDir;
    float dist;
    float speed;
    s32 i;

    MgActorPosGet(boss->actor, &pos);
    fn_1_610(&dir, &lbl_1_data_104, &pos);
    dist = fn_1_648(&dir, &dir);
    if (dist < 30.0f) {
        lbl_1_bss_8++;
        MgActorPosSetRaw(boss->actor, &lbl_1_data_104);
        fn_1_35C(obj, fn_1_CACC);
        return;
    }
    for (i = 0; i < 4; i++) {
        M607_PLAYER *player = fn_1_A14(i);
        float playerDist;

        MgActorPosGet(player->player->actor, &playerPos);
        fn_1_610(&playerDir, &playerPos, &pos);
        playerDist = fn_1_648(&playerDir, &playerDir);
        if (playerDist < 100.0f) {
            fn_1_828(&dir, &dir, 10.0f);
            fn_1_828(&playerDir, &playerDir, -(100.0f - playerDist));
            fn_1_5D8(&dir, &dir, &playerDir);
            fn_1_648(&dir, &dir);
        }
    }
    speed = (9.0f > dist) ? dist : 9.0f;
    fn_1_84E4(boss, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_8C64(boss, atan2f(dir.x, dir.z), speed, 0.3f);
}

void fn_1_CACC(OMOBJ *obj)
{
    M607_BOSS *boss = obj->data;

    fn_1_84E4(boss, 3, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_8C64(boss, 0.0f, 0.0f, 0.1f);
}

void fn_1_CEA8(OMOBJ *obj)
{
    M607_NPCMAN *work = obj->data;
    HuVecF pos = { -500.0f, 0.0f, -500.0f };
    void *data;
    s32 i;
    s32 j;

    work->bigF[0] = work->bigF[1] = FALSE;
    work->posNum = 0;
    for (i = 0; i < 16; i++) {
        pos.x = -500.0f;
        for (j = 0; j < 16; j++) {
            if (fn_1_420(&pos) < 500.0f) {
                work->pos[work->posNum] = pos;
                work->posNum++;
            }
            pos.x += 62.5f;
        }
        pos.z += 62.5f;
    }
    data = HuDataReadNum(DATANUM(DATA_effect, 0), HU_MEMNUM_OVL);
    for (i = 0; i < 10; i++) {
        lbl_1_bss_24[i] = fn_1_2BC(20, sizeof(M607_NPC), fn_1_D83C);
        lbl_1_bss_24[i]->no = i;
        lbl_1_bss_24[i]->data = data;
    }
    fn_1_35C(obj, fn_1_D16C);
}

void fn_1_D16C(OMOBJ *obj)
{
    M607_NPCMAN *work = obj->data;

    if (lbl_1_bss_C) {
        fn_1_35C(obj, fn_1_D1C4);
        return;
    }
}

void fn_1_D1C4(OMOBJ *obj)
{
    M607_NPCMAN *work = obj->data;
    u32 sec = MgSeqTimerValueGet() / 60u;
    s32 i;

    for (i = 2; i < 10; i++) {
        if (lbl_1_bss_24[i]->state == 0) {
            s32 no = rand8() % work->posNum;

            lbl_1_bss_24[i]->state = 1;
            lbl_1_bss_24[i]->pos.x = work->pos[no].x;
            lbl_1_bss_24[i]->pos.y = 1000.0f;
            lbl_1_bss_24[i]->pos.z = work->pos[no].z;
            break;
        }
    }
    if (!work->bigF[0] && sec == 15) {
        s32 no = rand8() % work->posNum;

        work->bigF[0] = TRUE;
        lbl_1_bss_24[0]->state = 1;
        lbl_1_bss_24[0]->pos.x = work->pos[no].x;
        lbl_1_bss_24[0]->pos.y = 1000.0f;
        lbl_1_bss_24[0]->pos.z = work->pos[no].z;
    } else if (!work->bigF[1] && sec == 5) {
        s32 no = rand8() % work->posNum;

        work->bigF[1] = TRUE;
        lbl_1_bss_24[1]->state = 1;
        lbl_1_bss_24[1]->pos.x = work->pos[no].x;
        lbl_1_bss_24[1]->pos.y = 1000.0f;
        lbl_1_bss_24[1]->pos.z = work->pos[no].z;
    }
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        for (i = 0; i < 10; i++) {
            Hu3DModelAttrSet(lbl_1_bss_24[i]->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        }
        fn_1_35C(obj, fn_1_D464);
        return;
    }
}

void fn_1_D464(OMOBJ *obj)
{
}

void fn_1_D468(s32 no, s32 playerNo)
{
    M607_NPC *npc = fn_1_9FC(no);

    npc->player = fn_1_A14(playerNo);
    npc->state = 4;
}

void fn_1_D4C4(s32 no)
{
    M607_NPC *npc = fn_1_9FC(no);
    M607_PLAYER *player = npc->player;

    Hu3DModelHookReset(player->player->actor->mdlId);
    Hu3DModelPosSet(npc->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(fn_1_A2C()->obj->mdlId[0], "itemhook_R", npc->obj->mdlId[0]);
    fn_1_A2C()->npc = npc;
}

void fn_1_D59C(s32 no)
{
    M607_NPC *npc = fn_1_9FC(no);

    npc->player = NULL;
    npc->state = 0;
    Hu3DModelHookReset(fn_1_A2C()->obj->mdlId[0]);
    Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
}

s32 fn_1_D630(s32 no)
{
    return fn_1_9FC(no)->state;
}

int fn_1_D65C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    return FALSE;
}

void fn_1_D664(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->vel.x = 8.0f * frandf() - 4.0f;
            data->vel.y = 2.0f * frandf();
            data->vel.z = 8.0f * frandf() - 4.0f;
            data->pos.x += 8.0f * frandf() - 4.0f;
            data->pos.z += 8.0f * frandf() - 4.0f;
            data->color.r = 255;
            data->color.g = 128;
            data->color.b = 128;
            data->color.a = 128;
            data->scale = 5.0f;
        }
        if (data->time == 1) {
            s32 alpha;

            fn_1_5D8(&data->pos, &data->pos, &data->vel);
            data->scale *= 1.02f;
            alpha = data->color.a - 2;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

void fn_1_D83C(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;
    MGACTOR_PARAM param = { 0 };
    s32 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 j;

    npc->obj = omAddObjEx(lbl_1_bss_4, 40, 2, 5, -1, NULL);
    omSetStatBit(npc->obj, OM_STAT_MODELPAUSE);
    npc->bigF = (npc->no == 0 || npc->no == 1) ? TRUE : FALSE;
    npc->obj->mdlId[0] = Hu3DModelCreateData(npc->bigF ? DATANUM(DATA_m607, 14) : DATANUM(DATA_m607, 13));
    npc->obj->mdlId[1] = Hu3DParticleCreate(HuSprAnimRead(npc->data), 256);
    particle = Hu3DData[npc->obj->mdlId[1]].hookData;
    Hu3DParticleBlendModeSet(npc->obj->mdlId[1], HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleHookSet(npc->obj->mdlId[1], fn_1_D664);
    Hu3DModelLayerSet(npc->obj->mdlId[1], 5);
    Hu3DModelPosSet(npc->obj->mdlId[1], 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (j = 0; j < particle->maxCnt; j++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
    param.height = 10.0f;
    param.radius = sqrtf(92.0f);
    param.param = npc->no + 200;
    param.type = 7;
    param.narrowHook = fn_1_D65C;
    param.attr = 0;
    param.correctHookParam = 0;
    param.correctHook = NULL;
    npc->actor = MgActorCreate(&param, npc->obj->mdlId[0]);
    npc->actor->gravity = 1.0f;
    for (i = 0; i < 5; i++) {
        npc->obj->mtnId[i] = Hu3DJointMotionData(npc->obj->mdlId[0], npc->bigF ? lbl_1_data_90[i] : lbl_1_data_7C[i]);
    }
    Hu3DMotionShiftSet(npc->obj->mdlId[0], npc->obj->mtnId[1], 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(npc->actor->mdlId);
    npc->state = 0;
    MgPlayerColDisable(npc->actor);
    Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
    npc->timer = 0;
    npc->seNo = -1;
    fn_1_35C(obj, fn_1_DCCC);
}

void fn_1_DCCC(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_E544);
        return;
    }
    if (npc->state == 1) {
        npc->actor->rotY = 360.0f * frandf();
        npc->actor->velY = 0.0f;
        MgPlayerColEnable(npc->actor, &npc->pos);
        Hu3DModelAttrReset(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        npc->swingTo = (rand8() % 2 == 0) ? 1.0f : -1.0f;
        npc->swing = frandf();
        npc->rotSpeed = 8.0f * frandf() - 4.0f;
        if (npc->bigF) {
            npc->seNo = HuAudFXEmiterPlay(0x64F, &npc->pos);
        }
        fn_1_35C(obj, fn_1_DE2C);
        return;
    }
}

void fn_1_DE2C(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;
    HuVecF pos;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        if (npc->timer % 2 == 0) {
            Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrReset(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        }
        if (npc->timer++ >= 90) {
            Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
            fn_1_35C(obj, NULL);
            return;
        }
    }
    npc->swing += (npc->swingTo - npc->swing) / 15.0f;
    if (fabsf(npc->swing - npc->swingTo) < 0.01f) {
        npc->swingTo = -npc->swingTo;
    }
    fn_1_410(&npc->actor->vel, 10.0f * npc->swing, 2.0f + 15.0f * -fabsf(npc->swing), 0.0f);
    npc->actor->rotY += npc->rotSpeed;
    if (npc->swing > 0.0f) {
        float maxTime;
        float time;

        Hu3DMotionSet(npc->obj->mdlId[0], npc->obj->mtnId[2]);
        maxTime = Hu3DMotionMaxTimeGet(npc->obj->mdlId[0]);
        time = maxTime * fabsf(npc->swing);
        time = (time > maxTime) ? time : ((time < 0.0f) ? 0.0f : time);
        Hu3DMotionTimeSet(npc->obj->mdlId[0], time);
    } else {
        float maxTime;
        float time;

        Hu3DMotionSet(npc->obj->mdlId[0], npc->obj->mtnId[3]);
        maxTime = Hu3DMotionMaxTimeGet(npc->obj->mdlId[0]);
        time = maxTime * fabsf(npc->swing);
        time = (time > maxTime) ? time : ((time < 0.0f) ? 0.0f : time);
        Hu3DMotionTimeSet(npc->obj->mdlId[0], time);
    }
    MgActorPosGet(npc->actor, &pos);
    if (pos.y <= 10.0f) {
        npc->state = 2;
        Hu3DMotionSet(npc->obj->mdlId[0], npc->obj->mtnId[0]);
        fn_1_35C(obj, fn_1_E34C);
        return;
    }
    if (npc->bigF) {
        HuAudFXEmiterUpDate(npc->seNo, (HuVecF *)&npc->actor);
    }
    if (npc->bigF) {
        HU3D_MODELID mdlId = npc->obj->mdlId[1];
        HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
        HU3D_PARTICLE_DATA *data = particle->data;
        s32 num = 0;
        s32 i;

        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = pos;
                if (num++ >= 2) {
                    break;
                }
            }
        }
    }
}

void fn_1_E34C(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_E544);
        return;
    }
    if (npc->state == 3) {
        MgPlayerColDisable(npc->actor);
        Hu3DModelHookSet(npc->player->player->actor->mdlId, CharModelItemHookGet(npc->player->charNo, 2, 0), npc->obj->mdlId[0]);
        if (npc->player->charNo == 8) {
            Hu3DModelPosSet(npc->obj->mdlId[0], 0.0f, 0.0f, -18.0f);
        } else {
            Hu3DModelPosSet(npc->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
        }
        Hu3DModelRotSet(npc->obj->mdlId[0], 0.0f, 0.0f, 0.0f);
        Hu3DMotionSet(npc->obj->mdlId[0], npc->obj->mtnId[4]);
        fn_1_35C(obj, fn_1_E4D0);
        return;
    }
}

void fn_1_E4D0(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        fn_1_35C(obj, fn_1_E544);
        return;
    }
    if (npc->state == 0) {
        fn_1_35C(obj, fn_1_DCCC);
        return;
    }
}

void fn_1_E544(OMOBJ *obj)
{
    M607_NPC *npc = obj->data;

    if (npc->timer % 2 == 0) {
        Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
    }
    npc->timer++;
    if (npc->timer >= 90 || npc->player) {
        Hu3DModelAttrSet(npc->obj->mdlId[0], HU3D_ATTR_DISPOFF);
        fn_1_35C(obj, NULL);
        return;
    }
}

void fn_1_E608(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    s32 i;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time++;
            data->vel.x = 16.0f * frandf() - 8.0f;
            data->vel.y = 1.0f + 2.0f * frandf();
            data->vel.z = 16.0f * frandf() - 8.0f;
            fn_1_828(&data->vel, &data->vel, 2.0f);
            data->pos.x += 600.0f * frandf() - 300.0f - 100.0f;
            data->pos.z += 100.0f + (600.0f * frandf() - 300.0f);
            data->color.r = 224;
            data->color.g = 224;
            data->color.b = 224;
            data->color.a = 255;
            data->scale = 200.0f;
        }
        if (data->time == 1) {
            s32 alpha;
            float speed;

            fn_1_5D8(&data->pos, &data->pos, &data->vel);
            speed = fn_1_648(&data->vel, &data->vel);
            speed += -speed / 20.0f;
            fn_1_828(&data->vel, &data->vel, speed);
            data->scale *= 1.01f;
            alpha = data->color.a - 2;
            if (alpha < 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

static inline void M607FlyInit(M607_FLY *fly)
{
    fly->unk10 = 6.0f * frandf() - 3.0f;
    fly->velY = 12.0f;
    fly->unk18 = 0.0f;
    fly->phase = (2.0 * M_PI / 60.0) * (60.0f * frandf());
    fly->timer = -(rand8() % 30);
    fly->speed = 1.0f + (12.0f * frandf() - 6.0f);
    fly->rotX = 35.0f + 20.0f * frandf();
    Hu3DModelRotSet(fly->mdlId, 45.0f, 0.0f, 0.0f);
    Hu3DModelPosSetV(fly->mdlId, &fly->pos);
    Hu3DModelScaleSet(fly->mdlId, 1.5f, 1.5f, 1.5f);
}

void fn_1_EA48(OMOBJ *obj)
{
    M607_FLYMAN *work = obj->data;
    M607_FLY *fly = work->fly;
    s32 i;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s32 j;

    fly->mdlId = Hu3DModelCreateData(DATANUM(DATA_m607, 13));
    fly->pos = lbl_1_rodata_94;
    M607FlyInit(fly);
    fly++;
    fly->mdlId = Hu3DModelCreateData(DATANUM(DATA_m607, 14));
    fly->pos = lbl_1_rodata_94;
    M607FlyInit(fly);
    fly++;
    for (i = 2; i < M607_FLY_MAX; i++) {
        if (i % 10 == 0) {
            fly->mdlId = Hu3DModelLink(work->fly[1].mdlId);
        } else {
            fly->mdlId = Hu3DModelLink(work->fly[0].mdlId);
        }
        fly->pos = work->fly[0].pos;
        M607FlyInit(fly);
        fly++;
    }
    work->effMdlId = Hu3DParticleCreate(HuSprAnimRead(HuDataReadNum(DATANUM(DATA_effect, 2), HU_MEMNUM_OVL)), 256);
    particle = Hu3DData[work->effMdlId].hookData;
    Hu3DParticleBlendModeSet(work->effMdlId, HU3D_PARTICLE_BLEND_NORMAL);
    Hu3DParticleHookSet(work->effMdlId, fn_1_E608);
    Hu3DModelLayerSet(work->effMdlId, 3);
    Hu3DModelPosSet(work->effMdlId, 0.0f, 0.0f, 0.0f);
    data = particle->data;
    for (j = 0; j < particle->maxCnt; j++, data++) {
        data->time = -1;
        data->scale = 0.0f;
    }
    work->timer = 0;
    fn_1_35C(obj, fn_1_F08C);
}

void fn_1_F08C(OMOBJ *obj)
{
    M607_FLYMAN *work = obj->data;

    work->timer++;
    if (work->timer == 210) {
        HuAudFXPlay(0x652);
    } else if (work->timer >= 210) {
        HU3D_MODELID mdlId = work->effMdlId;
        HU3D_PARTICLE *particle = Hu3DData[mdlId].hookData;
        HU3D_PARTICLE_DATA *data = particle->data;
        s32 num = 0;
        s32 j;

        for (j = 0; j < particle->maxCnt; j++, data++) {
            if (data->time < 0) {
                data->time = 0;
                data->pos = lbl_1_rodata_94;
                data->pos.y += 400.0f;
                if (num++ >= 12) {
                    break;
                }
            }
        }
    }
    if (work->timer >= 215) {
        s32 i;

        for (i = 0; i < 4; i++) {
            omVibrate(i, 30, 30, 0);
        }
        fn_1_35C(obj, fn_1_F1D4);
        return;
    }
}

void fn_1_F1D4(OMOBJ *obj)
{
    M607_FLYMAN *work = obj->data;
    M607_FLY *fly = work->fly;
    s32 i;

    for (i = 0; i < M607_FLY_MAX; i++, fly++) {
        if (fly->timer == 0) {
            fly->pos = lbl_1_rodata_94;
            fly->unk10 = 6.0f * frandf() - 3.0f;
            fly->velY = 128.0f;
            fly->unk18 = 0.0f;
            fly->phase = (2.0 * M_PI / 60.0) * (60.0f * frandf());
            fly->radius = 0.0f;
            fly->speed = 1.0f + (12.0f * frandf() - 6.0f);
            fly->speed *= 2.0f;
            fly->radius = 150.0f * frandf();
        } else if (fly->timer > 0) {
            float angle = fly->phase + (M_PI / 60.0) * (0.5f * fly->timer);

            fly->radius += 4.0f * fly->speed;
            fly->pos.x = lbl_1_rodata_94.x + fly->radius * sin(angle);
            fly->pos.y += fly->velY;
            fly->pos.z = lbl_1_rodata_94.z + fly->radius * cos(angle);
            Hu3DModelRotSet(fly->mdlId, fly->rotX, 180.0f * angle / M_PI, 0.0f);
        }
        Hu3DModelPosSetV(fly->mdlId, &fly->pos);
        fly->timer = (fly->timer + 1) % 100;
    }
    if (work->timer++ >= 290) {
        for (i = 0; i < M607_FLY_MAX; i++) {
            Hu3DModelAttrSet(work->fly[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        fn_1_35C(obj, NULL);
        return;
    }
}
/* @@END@@ */
