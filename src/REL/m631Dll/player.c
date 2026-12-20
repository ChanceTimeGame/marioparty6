/* m631's second retail file (text 0x5284-0xAB4C, .rodata 0x290-0x490, .data 0x100-0x298):
   the players, the COM, the thrown objects. Retail keeps include/math.h out of this file: its
   .rodata has no sqrtf statics, and sqrtf's 0.5 and 3.0 are pooled with its own constants. */
#define _MATH_H
#include "REL/m631Dll/m631.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);
double atan2(double y, double x);

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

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

extern OMOBJ *lbl_1_bss_8;
extern M631_COLL *lbl_1_bss_10;

s32 lbl_1_data_100[8] = { 0x930000, 0x930001, 0x930002, 0x930037, 0x930014, 0x930018, 0x930027, 0x930028 };

void fn_1_5284(OMOBJ *obj)
{
    M631_PLAYER *player;
    s32 i;
    HU3D_MOTIONID motId;

    player = obj->data;
    player->obj = obj;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->comF = GwPlayerConf[player->playerNo].type;
    player->comDif = GwPlayerConf[player->playerNo].comDif;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    player->mdlId = obj->mdlId[0];
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(player->charNo, lbl_1_data_100[i]);
        player->motId[i] = motId;
        obj->mtnId[i] = motId;
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharMotionDataClose(player->charNo);
    CharModelVoiceFlagSet(player->charNo, TRUE);
    CharEffectLayerSet(6);
    CharModelStepSet(player->charNo, 0);
    Hu3DModelLayerSet(player->mdlId, 3);
    player->activeF = 0;
    player->outF = 0;
    player->unk158 = 0;
    player->unk15A = 0;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->angle = 0.0f;
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->unk15C = 0;
    player->unk15E = 0;
    player->unk128 = 0.0f;
    player->unk160 = 0;
    player->unk12C = 360.0f * ((s32)frandmod(10001) / 10000.0f);
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    fn_1_3B44(player);
    obj->objFunc = fn_1_55CC;
}

void fn_1_55CC(OMOBJ *obj)
{
    M631_PLAYER *player;

    player = obj->data;
    if (player->activeF) {
        if (player->teamNo) {
            if (player->outF == 0) {
                if (player->comF) {
                    fn_1_66DC(player);
                }
                else {
                    fn_1_636C(player);
                }
                fn_1_5F20(player);
                fn_1_5870(player);
                fn_1_3B7C(&player->pos);
            }
        }
        else {
            if (player->comF) {
                fn_1_6694(player);
            }
            else {
                fn_1_6090(player);
            }
            fn_1_5BBC(player);
            fn_1_5E5C(player);
            fn_1_56B0(player);
        }
    }
    else if (player->teamNo == 0) {
        fn_1_5E5C(player);
    }
}

void fn_1_56B0(M631_PLAYER *player)
{
    float diff;

    while (player->angle > 180.0f) {
        player->angle -= 360.0f;
    }
    while (player->angle < -180.0f) {
        player->angle += 360.0f;
    }
    while (player->rot.y > 180.0f) {
        player->rot.y -= 360.0f;
    }
    while (player->rot.y < -180.0f) {
        player->rot.y += 360.0f;
    }
    diff = player->angle - player->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        if (diff > 9.0f) {
            diff = 9.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -9.0f) {
            diff = -9.0f;
        }
    }
    player->rot.y += diff;
}

static inline float AngleGet(float x, float z)
{
    if (0.0f == z) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        else {
            return -1.5707964f;
        }
    }
    return atan2f(x, z);
}

void fn_1_5870(M631_PLAYER *player)
{
    float diff;

    while (player->angle > 180.0f) {
        player->angle -= 360.0f;
    }
    while (player->angle < -180.0f) {
        player->angle += 360.0f;
    }
    while (player->rot.y > 180.0f) {
        player->rot.y -= 360.0f;
    }
    while (player->rot.y < -180.0f) {
        player->rot.y += 360.0f;
    }
    diff = player->angle - player->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (player->comF) {
        if (diff > 12.0f) {
            if (diff > 6.0f) {
                diff = 6.0f;
            }
        }
        else if (diff < 0.0f) {
            if (diff < -6.0f) {
                diff = -6.0f;
            }
        }
    }
    else {
        if (diff > 0.0f) {
            if (diff > 12.0f) {
                diff = 12.0f;
            }
        }
        else if (diff < 0.0f) {
            if (diff < -12.0f) {
                diff = -12.0f;
            }
        }
    }
    player->rot.y += diff;
}

void fn_1_5AAC(M631_PLAYER *player, s32 arg1, s32 arg2)
{
    player->idx = arg1;
    player->teamNo = arg2;
    if (arg2) {
        fn_1_AFF8(&player->coll, 50.0f, 2);
        fn_1_AF2C(&player->coll, player, fn_1_6C2C, fn_1_6C3C, fn_1_6D80, &player->pos);
        Hu3DModelShadowSet(player->mdlId);
        fn_1_3BF4(&player->effect);
    }
    else {
        fn_1_AFF8(&player->coll, fn_1_2528(), 0);
        fn_1_AF2C(&player->coll, player, fn_1_6724, fn_1_674C, fn_1_6A14, &player->pos);
        fn_1_228C(player->boatMdlId);
        CharMotionSet(player->charNo, player->motId[3]);
        player->man2 = fn_1_2E9C();
    }
    if (player->comF) {
        fn_1_75D0(player);
    }
}

void fn_1_5BBC(M631_PLAYER *player)
{
    M631_NODE2 *ball;

    if (player->vel.x > 5.0f) {
        player->vel.x = 5.0f;
    }
    if (player->vel.x < -5.0f) {
        player->vel.x = -5.0f;
    }
    if (player->vel.z > 5.0f) {
        player->vel.z = 5.0f;
    }
    if (player->vel.z < -5.0f) {
        player->vel.z = -5.0f;
    }
    player->pos.x += player->vel.x;
    player->pos.z += player->vel.z;
    player->vel.x *= 0.99f;
    player->vel.z *= 0.99f;
    if (player->unk158 == 0) {
        if (player->unk15A == 0) {
            if (player->unk160) {
                fn_1_AFF8(&player->coll, fn_1_2528(), 1);
                player->unk15A = 1;
            }
        }
        else {
            player->unk15A++;
            if (player->unk15A >= 10) {
                Hu3DModelAttrSet(player->boatMdlId[1], HU3D_ATTR_DISPOFF);
                ball = fn_1_31D8(player->man2);
                if (ball) {
                    omVibrate(player->playerNo, 20, 4, 4);
                    ball->pos.x = player->pos.x;
                    ball->pos.y = player->pos.y;
                    ball->pos.z = player->pos.z;
                    if (player->nightF) {
                        fn_1_AFF8(&ball->coll, 25.0f, 4);
                    }
                    else {
                        fn_1_AFF8(&ball->coll, 75.0f, 4);
                    }
                    fn_1_AF2C(&ball->coll, ball, fn_1_32C8, fn_1_37FC, fn_1_38E8, &ball->pos);
                    ball->mode = 0;
                    player->unk158 = 1;
                    fn_1_AFF8(&player->coll, fn_1_2528(), 0);
                    player->unk15A = 0;
                }
            }
            else {
                Hu3DModelPosSetV(player->boatMdlId[1], &player->pos);
                Hu3DModelRotSetV(player->boatMdlId[1], &player->rot);
                Hu3DModelAttrReset(player->boatMdlId[1], HU3D_ATTR_DISPOFF);
            }
        }
    }
    else {
        player->unk158++;
        if (player->unk158 >= 70) {
            player->unk158 = 0;
        }
    }
}

void fn_1_5E5C(M631_PLAYER *player)
{
    player->unk12C += 4.5f;
    while (player->unk12C > 180.0f) {
        player->unk12C -= 360.0f;
    }
    player->pos.y = 400.0 + 15.0 * sin(M_PI * player->unk12C / 180.0);
}

void fn_1_5F20(M631_PLAYER *player)
{
    if (player->unk15E) {
        if (player->unk128 < 0.25f) {
            if (player->motId[1] != Hu3DMotionIDGet(player->mdlId) && player->motId[1] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            }
        }
        else {
            if (player->motId[2] != Hu3DMotionIDGet(player->mdlId) && player->motId[2] != Hu3DMotionShiftIDGet(player->mdlId)) {
                CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            }
        }
    }
    else {
        if (player->motId[0] != Hu3DMotionIDGet(player->mdlId) && player->motId[0] != Hu3DMotionShiftIDGet(player->mdlId)) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
        }
    }
    player->unk15E = 0;
}

static inline void fn_1_PlayerMove(M631_PLAYER *player, float dx, float dz)
{
    float rate;

    player->unk15C++;
    if (player->unk15C > 120) {
        player->unk15C = 120;
    }
    rate = player->unk15C / 120.0f;
    player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
    player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
    player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
}

void fn_1_6090(M631_PLAYER *player)
{
    float stkX;
    float stkY;
    float mag;

    stkX = HuPadStkX[player->padNo];
    stkY = -HuPadStkY[player->padNo];
    mag = stkX * stkX + stkY * stkY;
    if (mag > 0.010000001f) {
        fn_1_PlayerMove(player, stkX, stkY);
    }
    else {
        player->unk15C = 0;
    }
    player->unk160 = 0;
    if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
        player->unk160 = 1;
    }
}

void fn_1_636C(M631_PLAYER *player)
{
    float stkX;
    float stkY;
    float mag;
    float angle;

    stkX = HuPadStkX[player->padNo];
    stkY = -HuPadStkY[player->padNo];
    mag = stkX * stkX + stkY * stkY;
    if (mag > 0.010000001f) {
        player->unk128 = sqrtf(mag) / 56.0f;
        if (player->unk128 > 1.0f) {
            player->unk128 = 1.0f;
        }
        angle = AngleGet(stkX, stkY);
        player->pos.x += 10.0f * player->unk128 * sin(angle);
        player->pos.z += 10.0f * player->unk128 * cos(angle);
        player->angle = (180.0f * angle) / M_PI;
        player->unk15E = 1;
    }
}

void fn_1_6694(M631_PLAYER *player)
{
    if (player->com.role == 0) {
        fn_1_7738(player);
    }
    else {
        fn_1_80F8(player);
    }
}

void fn_1_66DC(M631_PLAYER *player)
{
    if (player->com.role == 1) {
        fn_1_954C(player);
    }
    else {
        fn_1_9A70(player);
    }
}

void fn_1_6724(void *owner)
{
    M631_PLAYER *player = owner;

    player->com.hitF = 0;
    player->com.ballF = 0;
}

s32 fn_1_674C(void *owner)
{
    M631_PLAYER *player = owner;

    if (player->pos.x < -600.0f) {
        player->vel.x += 0.125f * (-600.0f - player->pos.x);
        player->pos.x += 0.125f * (-600.0f - player->pos.x);
    }
    if (player->pos.x > 600.0f) {
        player->vel.x += 0.125f * (600.0f - player->pos.x);
        player->pos.x += 0.125f * (600.0f - player->pos.x);
    }
    if (player->pos.z < -400.0f) {
        player->vel.z += 0.125f * (-400.0f - player->pos.z);
        player->pos.z += 0.125f * (-400.0f - player->pos.z);
    }
    if (player->pos.z > 400.0f) {
        player->vel.z += 0.125f * (400.0f - player->pos.z);
        player->pos.z += 0.125f * (400.0f - player->pos.z);
    }
    if (player->pos.x < -650.0f) {
        player->pos.x = -650.0f;
    }
    if (player->pos.x > 650.0f) {
        player->pos.x = 650.0f;
    }
    if (player->pos.z < -450.0f) {
        player->pos.z = -450.0f;
    }
    if (player->pos.z > 450.0f) {
        player->pos.z = 450.0f;
    }
    Hu3DModelPosSetV(player->boatMdlId[0], &player->pos);
    Hu3DModelRotSetV(player->boatMdlId[0], &player->rot);
    return 0;
}

void fn_1_6A14(M631_COLL *self, M631_COLL *other, float overlap)
{
    M631_PLAYER *player;
    float dx;
    float dz;
    float angle;

    player = self->owner;
    switch (other->type) {
        case 0:
            dz = other->posP->z - self->posP->z;
            dx = other->posP->x - self->posP->x;
            angle = AngleGet(dx, dz);
            self->vel.x -= 0.5f * overlap * sin(angle);
            self->vel.z -= 0.5f * overlap * cos(angle);
            player->vel.x -= 0.2f * overlap * sin(angle);
            player->vel.z -= 0.2f * overlap * cos(angle);
            player->com.hitF = 1;
            break;
        case 2:
            player->com.ballF = 1;
            break;
        case 6:
            break;
    }
}

void fn_1_6C2C(void *owner)
{
    M631_PLAYER *player = owner;
}

s32 fn_1_6C3C(void *owner)
{
    M631_PLAYER *player = owner;

    if (player->pos.x < -625.0f) {
        player->pos.x = -625.0f;
    }
    if (player->pos.x > 625.0f) {
        player->pos.x = 625.0f;
    }
    if (player->pos.z < -450.0f) {
        player->pos.z = -450.0f;
    }
    if (player->pos.z > 450.0f) {
        player->pos.z = 450.0f;
    }
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    if (player->outF) {
        CharFXPlayPan(player->charNo, 0x240, fn_1_51D0(player->pos.x));
        fn_1_738C(player);
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_6D80(M631_COLL *self, M631_COLL *other, float overlap)
{
    M631_PLAYER *player;
    M631_NODE2 *ball;
    float dx2;
    float dz2;
    float dx3;
    float dz3;
    float dx4;
    float dz4;
    float dx5;
    float dz5;
    float angle;

    player = self->owner;
    switch (other->type) {
        case 2:
            dz2 = other->posP->z - self->posP->z;
            dx2 = other->posP->x - self->posP->x;
            angle = AngleGet(dx2, dz2);
            self->vel.x -= 0.5f * overlap * sin(angle);
            self->vel.z -= 0.5f * overlap * cos(angle);
            break;
        case 3:
            CharModelVoiceFlagSet(player->charNo, 0);
            dz3 = other->posP->z - self->posP->z;
            dx3 = other->posP->x - self->posP->x;
            angle = AngleGet(dx3, dz3);
            player->effect.pos.x = player->pos.x + overlap * sin(angle);
            player->effect.pos.y = 100.0f;
            player->effect.pos.z = 50.0f + player->pos.z;
            player->vel.x = -overlap * sin(angle);
            player->vel.y = 30.0f;
            player->vel.z = -overlap * cos(angle);
            player->outF = 1;
            break;
        case 4:
            ball = other->owner;
            if (ball->pos.y <= 150.0f) {
                dz4 = other->posP->z - self->posP->z;
                dx4 = other->posP->x - self->posP->x;
                angle = AngleGet(dx4, dz4);
                player->effect.pos.x = player->pos.x + overlap * sin(angle);
                player->effect.pos.y = 100.0f;
                player->effect.pos.z = 50.0f + player->pos.z;
                player->vel.x = -overlap * sin(angle);
                player->vel.y = 30.0f;
                player->vel.z = -overlap * cos(angle);
                if (!player->outF) {
                    HuAudFXPlayPan(0x735, fn_1_51D0(player->pos.x));
                }
                player->outF = 1;
            }
            break;
        case 5:
            dz5 = other->posP->z - self->posP->z;
            dx5 = other->posP->x - self->posP->x;
            angle = AngleGet(dx5, dz5);
            player->effect.pos.x = player->pos.x + overlap * sin(angle);
            player->effect.pos.y = 100.0f;
            player->effect.pos.z = 50.0f + player->pos.z;
            player->vel.x = -overlap * sin(angle);
            player->vel.y = 30.0f;
            player->vel.z = -overlap * cos(angle);
            if (!player->outF) {
                HuAudFXPlayPan(0x735, fn_1_51D0(player->pos.x));
            }
            player->outF = 1;
            break;
    }
}

void fn_1_738C(M631_PLAYER *player)
{
    fn_1_3BC4();
    omVibrate(player->playerNo, 20, 20, 0);
    fn_1_B0B8(fn_1_749C, player);
    CharMotionShiftSet(player->charNo, player->motId[4], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
    if (fn_1_B0B8(fn_1_7448, &player->effect)) {
        Hu3DModelAttrReset(player->effect.mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(player->effect.mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(player->effect.mdlId, &player->effect.pos);
    }
}

s32 fn_1_7448(void *arg)
{
    M631_EFFECT *effect = arg;

    if (Hu3DMotionEndCheck(effect->mdlId)) {
        Hu3DModelAttrSet(effect->mdlId, HU3D_ATTR_DISPOFF);
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_749C(void *arg)
{
    M631_PLAYER *player = arg;

    player->pos.x += player->vel.x;
    player->pos.y += player->vel.y;
    player->pos.z += player->vel.z;
    player->rot.y -= 1.0f;
    while (player->rot.y < -180.0f) {
        player->rot.y += 360.0f;
    }
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    if (player->pos.y > 1000.0f) {
        CharMotionSet(player->charNo, player->motId[0]);
        CharModelAttrSet(player->charNo, HU3D_ATTR_DISPOFF);
        CharModelAttrSet(player->charNo, HU3D_MOTATTR_PAUSE);
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_75D0(M631_PLAYER *player)
{
    float speedTbl[4] = { 0.5f, 0.7f, 0.8f, 0.9f };
    M631_COM *com;

    com = &player->com;
    if (player->teamNo) {
        com->pos = player->pos;
        fn_1_AFF8(&com->coll, 150.0f, 6);
        if (player->com.role == 1) {
            fn_1_AF2C(&com->coll, com, fn_1_A2F4, fn_1_A418, fn_1_A730, &com->pos);
            player->com.velScale = speedTbl[player->comDif];
        }
        else {
            fn_1_AF2C(&com->coll, com, fn_1_A2A4, fn_1_A334, fn_1_A4FC, &com->pos);
        }
        com->hitF = 0;
        com->time = 0;
        com->unk80 = 0;
        com->vel.x = 0.0f;
        com->vel.y = 0.0f;
        com->vel.z = 0.0f;
        com->mode = 0;
    }
    else {
        com->mode = 0;
    }
}

void fn_1_7738(M631_PLAYER *player)
{
    s32 shootChance[4] = { 30, 25, 10, 0 };
    s32 sideChance[4] = { 50, 50, 50, 50 };
    s32 rand;
    M631_PLAYER *target;
    float dx;
    float dz;
    float dist;
    float rate;

    player->unk160 = 0;
    switch (player->com.mode) {
        case 0:
            rand = frandmod(100);
            if (rand < shootChance[player->comDif]) {
                player->com.mode = 10;
                break;
            }
            target = fn_1_469C(player->pos);
            if (target) {
                dx = target->pos.x - player->pos.x;
                dz = target->pos.z - player->pos.z;
                dist = dx * dx + dz * dz;
                if (dist < 90000.0f) {
                    player->com.mode = 20;
                    player->com.target2 = target;
                    break;
                }
                rand = frandmod(100);
                if (player->pos.x > 350.0f && rand < sideChance[player->comDif]) {
                    player->com.mode = 30;
                    break;
                }
                player->com.mode = 40;
            }
            break;
        case 10:
            player->com.time = 0;
            player->com.mode++;
        case 11:
            player->com.time++;
            if (player->com.time >= 30) {
                player->com.mode = 0;
            }
            if (player->com.ballF) {
                player->unk160 = 1;
            }
            break;
        case 20:
            if (player->com.target2->outF) {
                player->com.mode = 0;
                break;
            }
            dx = player->com.target2->pos.x - player->pos.x;
            dz = player->com.target2->pos.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 160000.0f) {
                player->com.mode = 0;
            }
            else if (dist < 2500.0f) {
                player->unk15C = 0;
                player->com.mode = 0;
            }
            else {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
            }
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                player->unk160 = 1;
            }
            break;
        case 30:
            if (player->pos.z < 0.0f) {
                player->com.target.x = player->pos.x;
                player->com.target.z = 400.0f;
            }
            else {
                player->com.target.x = player->pos.x;
                player->com.target.z = -400.0f;
            }
            player->com.mode++;
        case 31:
            dx = player->com.target.x - player->pos.x;
            dz = player->com.target.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 2500.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
            }
            else {
                player->unk15C = 0;
                player->com.mode = 0;
            }
            if (!player->unk158 && !player->unk15A) {
                player->unk160 = 1;
            }
            break;
        case 40:
            target = fn_1_469C(player->pos);
            if (target) {
                player->com.target2 = target;
                player->com.target = target->pos;
                player->com.target.x += 50.0f;
                if (player->com.target.x > 600.0f) {
                    player->com.target.x = 600.0f;
                }
                player->com.mode++;
            }
            else {
                player->com.mode = 0;
                break;
            }
        case 41:
            if (player->com.target2->outF) {
                player->com.mode = 0;
                break;
            }
            dx = player->com.target.x - player->pos.x;
            dz = player->com.target.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 10000.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
            }
            else {
                player->unk15C = 0;
                player->com.mode = 0;
            }
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                player->unk160 = 1;
            }
            break;
    }
}

void fn_1_80F8(M631_PLAYER *player)
{
    s32 shootChance[4] = { 50, 45, 10, 0 };
    s32 chaseChance[4] = { 60, 70, 50, 70 };
    s32 sideChance[4] = { 95, 95, 80, 95 };
    s32 repeatChance[4] = { 10, 20, 50, 60 };
    s32 fireChance[4] = { 30, 50, 90, 100 };
    HuVecF dest;
    s32 rand;
    s16 count;
    M631_PLAYER *target;
    float dx;
    float dz;
    float dist;
    float rate;
    float angle;

    player->unk160 = 0;
    switch (player->com.mode) {
        case 0:
            rand = frandmod(100);
            if (rand < shootChance[player->comDif]) {
                player->com.mode = 10;
                break;
            }
            if (rand < chaseChance[player->comDif]) {
                if (player->comDif < 2) {
                    player->com.mode = 20;
                    break;
                }
                count = fn_1_50B4();
                switch (count) {
                    case 0:
                        player->com.mode = 20;
                        break;
                    case 1:
                        if ((s32)frandmod(100) < 20) {
                            player->com.mode = 20;
                        }
                        else {
                            player->com.mode = 50;
                        }
                        break;
                    case 2:
                        player->com.mode = 50;
                        break;
                    default:
                        player->com.mode = 30;
                        break;
                }
                break;
            }
            if (rand < sideChance[player->comDif]) {
                player->com.mode = 30;
                break;
            }
            player->com.mode = 40;
            break;
        case 10:
            player->com.time = 0;
            player->com.mode++;
        case 11:
            player->com.time++;
            if (player->com.time >= 30) {
                player->com.mode = 0;
                break;
            }
            if (player->com.hitF) {
                player->com.mode = 0;
            }
            if (player->com.ballF) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
            }
            break;
        case 20:
            target = fn_1_469C(player->pos);
            if (target == NULL) {
                player->com.mode = 0;
                break;
            }
            fn_1_5054();
            player->com.target2 = target;
            player->com.mode++;
        case 21:
            if (player->com.target2->outF) {
                fn_1_5084();
                player->com.mode = 0;
                break;
            }
            if (player->com.hitF) {
                fn_1_5084();
                player->com.mode = 0;
            }
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                fn_1_5084();
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            dx = player->com.target2->pos.x - player->pos.x;
            dz = player->com.target2->pos.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 2500.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
                break;
            }
            player->unk15C = 0;
            if (!player->unk158 && !player->unk15A) {
                fn_1_5084();
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            break;
        case 30:
            target = fn_1_469C(player->pos);
            if (target == NULL) {
                player->com.mode = 0;
                break;
            }
            player->com.target2 = target;
            player->com.mode++;
        case 31:
            if (player->com.target2->outF) {
                player->com.mode = 0;
                break;
            }
            if (player->com.hitF) {
                player->com.mode = 0;
            }
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            dx = player->com.target2->pos.x - player->pos.x;
            dz = player->com.target2->pos.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 40000.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
                break;
            }
            player->unk15C = 0;
            if (!player->unk158 && !player->unk15A) {
                player->unk160 = 1;
                if (player->com.mode != 0) {
                    if ((s32)frandmod(100) < repeatChance[player->comDif]) {
                        player->com.mode++;
                    }
                    else {
                        player->com.mode = 0;
                    }
                }
            }
            break;
        case 32:
            dist = 150.0f;
            angle = 2.0 * (M_PI * ((s32)frandmod(10001) / 10000.0f));
            player->com.target.x = player->pos.x + dist * sin(angle);
            player->com.target.z = player->pos.z + dist * cos(angle);
            if (player->com.target.x < -600.0f) {
                player->com.target.x = -600.0f;
            }
            if (player->com.target.x > 600.0f) {
                player->com.target.x = 600.0f;
            }
            if (player->com.target.z < -400.0f) {
                player->com.target.z = -400.0f;
            }
            if (player->com.target.z > 400.0f) {
                player->com.target.z = 400.0f;
            }
            player->com.mode++;
        case 33:
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            dx = player->com.target.x - player->pos.x;
            dz = player->com.target.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 2500.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
                break;
            }
            player->unk15C = 0;
            if (!player->unk158 && !player->unk15A) {
                player->unk160 = 1;
                if ((s32)frandmod(100) < repeatChance[player->comDif]) {
                    player->com.mode = 32;
                }
                else {
                    player->com.mode = 0;
                }
            }
            break;
        case 40:
            target = fn_1_469C(player->pos);
            if (target == NULL) {
                player->com.mode = 0;
                break;
            }
            dist = 300.0f;
            angle = 2.0 * (M_PI * ((s32)frandmod(10001) / 10000.0f));
            player->com.target.x = target->pos.x + dist * sin(angle);
            player->com.target.z = target->pos.z + dist * cos(angle);
            if (player->com.target.x < -600.0f) {
                player->com.target.x = -600.0f;
            }
            if (player->com.target.x > 600.0f) {
                player->com.target.x = 600.0f;
            }
            if (player->com.target.z < -400.0f) {
                player->com.target.z = -400.0f;
            }
            if (player->com.target.z > 400.0f) {
                player->com.target.z = 400.0f;
            }
            player->com.mode++;
        case 41:
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            dx = player->com.target.x - player->pos.x;
            dz = player->com.target.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 10000.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
            }
            else {
                player->unk15C = 0;
                player->com.mode = 0;
            }
            if (!player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
            }
            break;
        case 50:
            player->com.mode++;
        case 51:
            fn_1_50DC(&dest, 300.0f);
            if (dest.x < -600.0f) {
                dest.x = -600.0f;
            }
            if (dest.x > 600.0f) {
                dest.x = 600.0f;
            }
            if (dest.z < -400.0f) {
                dest.z = -400.0f;
            }
            if (dest.z > 400.0f) {
                dest.z = 400.0f;
            }
            if (player->com.ballF && !player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
                player->com.mode = 0;
            }
            dx = dest.x - player->pos.x;
            dz = dest.z - player->pos.z;
            dist = dx * dx + dz * dz;
            if (dist > 10000.0f) {
                player->unk15C++;
                if (player->unk15C > 120) {
                    player->unk15C = 120;
                }
                rate = player->unk15C / 120.0f;
                player->angle = (180.0f * AngleGet(dx, dz)) / M_PI;
                player->vel.x += 5.0f * rate * sin(M_PI * player->rot.y / 180.0);
                player->vel.z += 5.0f * rate * cos(M_PI * player->rot.y / 180.0);
            }
            else {
                player->unk15C = 0;
                player->com.mode = 0;
            }
            if (!player->unk158 && !player->unk15A) {
                if ((s32)frandmod(100) < fireChance[player->comDif]) {
                    player->unk160 = 1;
                }
            }
            break;
    }
}

void fn_1_954C(M631_PLAYER *player)
{
    s32 waitChance[4] = { 75, 50, 25, 0 };
    s32 followChance[4] = { 20, 50, 100, 100 };
    s32 waitTime[4] = { 60, 60, 30, 30 };
    float followMin[4] = { 10000.0f, 10000.0f, 0.01f, 0.01f };
    float angle;
    float velX;
    float velZ;
    float mag;
    float rotY;

    if (player->com.vel.x > 1000.0f) {
        player->com.vel.x = 1000.0f;
    }
    if (player->com.vel.x < -1000.0f) {
        player->com.vel.x = -1000.0f;
    }
    if (player->com.vel.z > 1000.0f) {
        player->com.vel.z = 1000.0f;
    }
    if (player->com.vel.z < -1000.0f) {
        player->com.vel.z = -1000.0f;
    }
    velX = player->com.vel.x;
    velZ = player->com.vel.z;
    player->com.anglePrev = player->angle;
    mag = velX * velX + velZ * velZ;
    if (mag > followMin[player->comDif] && (s32)frandmod(100) < followChance[player->comDif]) {
        player->unk128 = 1.0f;
        angle = AngleGet(velX, velZ);
        player->pos.x += 10.0f * player->unk128 * sin(angle);
        player->pos.z += 10.0f * player->unk128 * cos(angle);
        rotY = (180.0f * angle) / M_PI;
        player->angle = 0.5f * (rotY + player->com.anglePrev);
        player->unk15E = 1;
        player->com.mode = 0;
    }
    else {
        switch (player->com.mode) {
            case 0:
                player->com.time = 0;
                if ((s32)frandmod(100) < waitChance[player->comDif]) {
                    player->unk128 = 0.0f;
                    player->com.mode = 2;
                    break;
                }
                player->unk128 = 1.0f;
                player->angle = 10.0f * (s32)frandmod(36) - 180.0f;
                player->com.mode = 1;
            case 1:
                player->com.time++;
                if (player->com.time >= 30) {
                    player->com.mode = 0;
                }
                angle = M_PI * player->angle / 180.0;
                player->pos.x += 10.0f * player->unk128 * sin(angle);
                player->pos.z += 10.0f * player->unk128 * cos(angle);
                player->unk15E = 1;
                break;
            case 2:
                player->com.time++;
                if (player->com.time >= waitTime[player->comDif]) {
                    player->com.mode = 0;
                }
                break;
        }
    }
    player->com.pos = player->pos;
}

void fn_1_9A70(M631_PLAYER *player)
{
    s32 waitChance[4] = { 50, 30, 10, 0 };
    HuVecF ballPos;
    float angle;
    float velX;
    float velZ;
    float mag;
    float rotY;

    if (player->com.vel.x > 1000.0f) {
        player->com.vel.x = 1000.0f;
    }
    if (player->com.vel.x < -1000.0f) {
        player->com.vel.x = -1000.0f;
    }
    if (player->com.vel.z > 1000.0f) {
        player->com.vel.z = 1000.0f;
    }
    if (player->com.vel.z < -1000.0f) {
        player->com.vel.z = -1000.0f;
    }
    velX = player->com.vel.x;
    velZ = player->com.vel.z;
    player->com.anglePrev = player->angle;
    mag = velX * velX + velZ * velZ;
    if (mag > 0.01f) {
        player->unk128 = 1.0f;
        angle = AngleGet(velX, velZ);
        player->pos.x += 10.0f * player->unk128 * sin(angle);
        player->pos.z += 10.0f * player->unk128 * cos(angle);
        rotY = (180.0f * angle) / M_PI;
        player->angle = 0.5f * (rotY + player->com.anglePrev);
        player->unk15E = 1;
        player->com.mode = 0;
    }
    else {
        switch (player->com.mode) {
            case 0:
                player->com.time = 0;
                player->unk128 = 1.0f;
                if ((s32)frandmod(100) < waitChance[player->comDif]) {
                    player->com.mode = 2;
                    break;
                }
                if (player->pos.x < -350.0f) {
                    if ((s32)frandmod(15) == 0) {
                        player->angle = 45.0f * (s32)(frandmod(3) + 5);
                    }
                    else {
                        player->angle = 45.0f * (s32)frandmod(5);
                    }
                }
                else {
                    if ((s32)frandmod(5) == 0) {
                        player->angle = 45.0f * (s32)(frandmod(3) + 5);
                    }
                    else {
                        player->angle = 45.0f * (s32)frandmod(5);
                    }
                }
                player->com.mode = 1;
            case 1:
                player->com.time++;
                if (player->com.time >= 30) {
                    player->com.mode = 0;
                }
                fn_1_5014(&ballPos);
                if (ballPos.x > 0.0f && player->pos.x > 0.0f) {
                    if ((ballPos.z > 0.0f && player->pos.z > 0.0f) || (ballPos.z < 0.0f && player->pos.z < 0.0f)) {
                        player->angle = (180.0f * AngleGet(-ballPos.x, -ballPos.z)) / M_PI;
                    }
                }
                else if (ballPos.x < 0.0f && player->pos.x < 0.0f) {
                    if ((ballPos.z > 0.0f && player->pos.z > 0.0f) || (ballPos.z < 0.0f && player->pos.z < 0.0f)) {
                        player->angle = (180.0f * AngleGet(-ballPos.x, -ballPos.z)) / M_PI;
                    }
                }
                angle = M_PI * player->angle / 180.0;
                player->pos.x += 10.0f * player->unk128 * sin(angle);
                player->pos.z += 10.0f * player->unk128 * cos(angle);
                player->unk15E = 1;
                break;
            case 2:
                player->com.time++;
                if (player->com.time >= 30) {
                    player->com.mode = 0;
                }
                break;
        }
    }
    player->com.pos = player->pos;
}

void fn_1_A2A4(void *owner)
{
    M631_COM *com = owner;

    com->vel.x *= 0.5f;
    com->vel.z *= 0.5f;
    com->hitF = 0;
}

void fn_1_A2F4(void *owner)
{
    M631_COM *com = owner;

    com->vel.x *= com->velScale;
    com->vel.z *= com->velScale;
    com->hitF = 0;
}

s32 fn_1_A334(void *owner)
{
    M631_COM *com = owner;

    if (com->pos.x < -600.0f) {
        com->vel.x += 100.0f;
    }
    else if (com->pos.x > 600.0f) {
        com->vel.x -= 100.0f;
    }
    if (com->pos.z < -400.0f) {
        com->vel.z += 100.0f;
    }
    else if (com->pos.z > 400.0f) {
        com->vel.z -= 100.0f;
    }
    return 0;
}

s32 fn_1_A418(void *owner)
{
    M631_COM *com = owner;

    if (com->pos.x < -600.0f) {
        com->vel.x += 100.0f;
    }
    else if (com->pos.x > 600.0f) {
        com->vel.x -= 100.0f;
    }
    if (com->pos.z < -400.0f) {
        com->vel.z += 100.0f;
    }
    else if (com->pos.z > 400.0f) {
        com->vel.z -= 100.0f;
    }
    return 0;
}

void fn_1_A4FC(M631_COLL *self, M631_COLL *other, float overlap)
{
    M631_COM *com;
    float dx;
    float dz;
    float angle;

    com = self->owner;
    switch (other->type) {
        case 3:
        case 4:
        case 5:
        case 7:
            dx = other->posP->x - self->posP->x;
            dz = other->posP->z - self->posP->z;
            angle = AngleGet(other->posP->x - self->posP->x, other->posP->z - self->posP->z);
            if (dx > -25.0f - other->radius) {
                if (dz < 0.0f) {
                    angle += M_PI / 2;
                }
                else {
                    angle -= M_PI / 2;
                }
            }
            com->vel.x -= overlap * sin(angle);
            com->vel.z -= overlap * cos(angle);
            break;
    }
}

void fn_1_A730(M631_COLL *self, M631_COLL *other, float overlap)
{
    M631_COM *com;
    float dx;
    float dz;
    float angle;

    com = self->owner;
    switch (other->type) {
        case 1:
        case 3:
        case 4:
        case 5:
            dx = other->posP->x - self->posP->x;
            dz = other->posP->z - self->posP->z;
            angle = AngleGet(other->posP->x - self->posP->x, other->posP->z - self->posP->z);
            com->vel.x -= overlap * sin(angle);
            com->vel.z -= overlap * cos(angle);
            break;
    }
}

void fn_1_A8F0(M631_PLAYER *player)
{
    fn_1_B0B8(fn_1_A920, player);
}

s32 fn_1_A920(void *arg)
{
    M631_PLAYER *player = arg;
    M631_NODE2 *ball;

    player->unk15A++;
    if (player->unk15A >= 10) {
        Hu3DModelAttrSet(player->boatMdlId[1], HU3D_ATTR_DISPOFF);
        ball = fn_1_31D8(player->man2);
        if (ball) {
            omVibrate(player->playerNo, 20, 4, 4);
            ball->pos.x = player->pos.x;
            ball->pos.y = player->pos.y;
            ball->pos.z = player->pos.z;
            if (player->nightF) {
                fn_1_AFF8(&ball->coll, 25.0f, 4);
            }
            else {
                fn_1_AFF8(&ball->coll, 75.0f, 4);
            }
            fn_1_AF2C(&ball->coll, ball, fn_1_32C8, fn_1_37FC, fn_1_38E8, &ball->pos);
            ball->mode = 0;
            player->unk158 = 0;
            fn_1_AFF8(&player->coll, fn_1_2528(), 0);
            player->unk15A = 0;
            return 1;
        }
    }
    else {
        Hu3DModelPosSetV(player->boatMdlId[1], &player->pos);
        Hu3DModelRotSetV(player->boatMdlId[1], &player->rot);
        Hu3DModelAttrReset(player->boatMdlId[1], HU3D_ATTR_DISPOFF);
    }
    return 0;
}

void fn_1_AA78(M631_PLAYER *player)
{
    CharMotionShiftSet(player->charNo, player->motId[5], 0.0f, 5.0f, 0);
    fn_1_B0B8(fn_1_AAD8, player);
}

s32 fn_1_AAD8(void *arg)
{
    M631_PLAYER *player = arg;

    if (Hu3DMotionEndCheck(player->mdlId)) {
        CharMotionSet(player->charNo, player->motId[0]);
        CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
        CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
        return 1;
    }
    else {
        return 0;
    }
}
