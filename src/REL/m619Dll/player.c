/* m619's second retail file (text 0xA23C-0xC69C, .rodata 0x330-0x3D8, .data 0x118-0x138): the players
   and the COM. Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m619Dll/m619.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);
double atan2(double y, double x);

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

extern inline double fabs(double x)
{
    return __fabs(x);
}

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float AbsGet(float x)
{
    return (float)fabsf(x);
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

extern OMOBJ *lbl_1_bss_0;

s32 lbl_1_data_118[8] = { 0x8E0021, 0x93001A, 0x930022, 0x8E009F, 0x93001B, 0x930000, 0x930022, 0x930017 };

void fn_1_A23C(OMOBJ *obj)
{
    M619_PLAYER *player = obj->data;
    M619_WORK *work = lbl_1_bss_0->data;
    s32 i;
    HU3D_MOTIONID motId;

    for (i = 0; i < 4; i++) {
        if (work->player[i] == NULL) {
            work->player[i] = player;
            break;
        }
    }
    player->obj = obj;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->comF = GwPlayerConf[player->playerNo].type;
    player->comDif = GwPlayerConf[player->playerNo].comDif;
    obj->mdlId[0] = CharModelCreate(player->charNo, 4);
    player->mdlId = obj->mdlId[0];
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(player->charNo, lbl_1_data_118[i]);
        player->motId[i] = motId;
        obj->mtnId[i] = motId;
    }
    CharMotionSet(player->charNo, obj->mtnId[5]);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharMotionDataClose(player->charNo);
    CharModelVoiceFlagSet(player->charNo, FALSE);
    Hu3DModelLayerSet(player->mdlId, 3);
    fn_1_B3C0(&player->ring, player);
    player->mode = 4;
    player->moveF = 1;
    player->activeF = 0;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->walkTime = 0;
    player->limitF = 0;
    player->downTime = 0;
    player->blinkTime = 0;
    player->outF = 0;
    player->readyF = 0;
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    player->hookName[0] = CharModelItemHookGet(player->charNo, 4, 0);
    player->hookName[1] = CharModelItemHookGet(player->charNo, 4, 1);
    player->hookPos[0].x = 0.0f;
    player->hookPos[0].y = 0.0f;
    player->hookPos[0].z = 0.0f;
    player->hookPos[1].x = 0.0f;
    player->hookPos[1].y = 0.0f;
    player->hookPos[1].z = 0.0f;
    player->hookUpF[0] = 0;
    player->hookUpF[1] = 0;
    fn_1_C69C(&player->effect[0], &player->hookPos[0], &player->rot);
    fn_1_C69C(&player->effect[1], &player->hookPos[1], &player->rot);
    fn_1_55BC(&player->ripple, 1.5f, 0);
    fn_1_51EC(&player->ripple, &player->pos);
    fn_1_792C(&player->com, player);
    fn_1_C690(&player->ai);
    fn_1_9EEC(&player->splash, 0);
    obj->objFunc = fn_1_A614;
}

void fn_1_A614(OMOBJ *obj)
{
    M619_PLAYER *player = obj->data;

    if (player->activeF) {
        if (player->comF) {
            fn_1_A894(player);
        }
        else {
            fn_1_A674(player);
        }
    }
}

void fn_1_A674(M619_PLAYER *player)
{
    float stkX;
    float stkY;
    float power;

    stkX = HuPadStkX[player->padNo];
    stkY = -HuPadStkY[player->padNo];
    power = ((stkX < 0.0f) ? -stkX : stkX) + ((stkY < 0.0f) ? -stkY : stkY);
    if (power > 32.0f) {
        player->angle = (180.0f * AngleGet(stkX, stkY)) / M_PI;
    }
    if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
        player->walkTime = 60;
    }
}

void fn_1_A894(M619_PLAYER *player)
{
    s32 walkRate[4] = { 5, 8, 60, 100 };
    float dx;
    float dz;
    M619_AI *ai;
    M619_COM *com;
    float angle;

    com = &player->com;
    ai = &player->ai;
    switch (ai->mode) {
        case 0:
            dx = player->pos.x;
            dz = player->pos.z;
            angle = ((180.0f * AngleGet(dx, dz)) / M_PI) + (160.0f * ((s32)frandmod(10001) / 10000.0f)) - 80.0;
            ai->angle = angle;
            ai->turnTimeMax = frandmod(60) + 60;
            ai->turnTime = 0;
            ai->time = 0;
            ai->timeMax = frandmod(120) + 600;
            ai->mode++;
        case 1:
            com->pos.x = player->pos.x;
            com->pos.z = player->pos.z;
            if (com->hitF) {
                dx = player->pos.x;
                dz = player->pos.z;
                player->angle = ((180.0f * AngleGet(dx, dz)) / M_PI) - 10.0;
                ai->mode++;
            }
            else {
                player->angle = ai->angle;
                ai->time++;
                if (ai->time >= ai->timeMax) {
                    ai->mode++;
                }
                else {
                    ai->turnTime++;
                    if (ai->turnTime > ai->turnTimeMax) {
                        dx = player->pos.x;
                        dz = player->pos.z;
                        angle = ((180.0f * AngleGet(dx, dz)) / M_PI) + (160.0f * ((s32)frandmod(10001) / 10000.0f)) - 80.0;
                        ai->angle = angle;
                        ai->turnTimeMax = frandmod(60) + 60;
                        ai->turnTime = 0;
                    }
                }
            }
            if ((s32)frandmod(100) < walkRate[player->comDif]) {
                player->walkTime = 60;
            }
            break;
        case 2:
            if (com->hitF) {
                dx = player->pos.x;
                dz = player->pos.z;
                angle = ((180.0f * AngleGet(dx, dz)) / M_PI) - 10.0;
            }
            else {
                dx = com->pos.x - player->pos.x;
                dz = com->pos.z - player->pos.z;
                angle = (180.0f * AngleGet(dx, dz)) / M_PI;
            }
            player->angle = angle;
            if ((s32)frandmod(100) < walkRate[player->comDif]) {
                player->walkTime = 60;
            }
            break;
    }
}

void fn_1_AEE4(M619_PLAYER *player)
{
    float t;

    switch (player->mode) {
        case 0:
        case 1:
            if (player->walkTime) {
                player->walkTime--;
                t = player->walkTime / 60.0f;
                player->pos.x += 5.0f * t * t * sin(M_PI * player->rot.y / 180.0);
                player->pos.z += 5.0f * t * t * cos(M_PI * player->rot.y / 180.0);
                if (player->motId[1] != Hu3DMotionIDGet(player->mdlId) && player->motId[1] != Hu3DMotionShiftIDGet(player->mdlId)) {
                    CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                    CharMotionSpeedSet(player->charNo, 1.0f);
                    player->mode = 1;
                }
            }
            else {
                if (player->motId[0] != Hu3DMotionIDGet(player->mdlId) && player->motId[0] != Hu3DMotionShiftIDGet(player->mdlId)) {
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                    CharMotionSpeedSet(player->charNo, 1.0f);
                    player->mode = 0;
                }
                if (player->limitF) {
                    player->angle -= 0.6f;
                }
            }
            break;
        case 2:
            CharMotionSpeedSet(player->charNo, 0.3f);
            player->downTime++;
            if (player->downTime >= 110) {
                fn_1_E5B8(fn_1_C324, player);
                CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                CharMotionSpeedSet(player->charNo, 1.0f);
                player->mode = 0;
                if (player->limitF) {
                    player->activeF = 1;
                }
            }
        case 3:
            (void)0; /* keeps 3 and 4 apart in the compare tree; retail has no code here */
        case 4:
            break;
    }
    if (player->limitF) {
        fn_1_5794(&player->pos);
    }
}

void fn_1_B200(M619_PLAYER *player)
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
        if (diff > 3.0f) {
            diff = 3.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -3.0f) {
            diff = -3.0f;
        }
    }
    player->rot.y += diff;
}

void fn_1_B3C0(M619_RING *ring, M619_PLAYER *player)
{
    ring->posP = &player->pos;
    ring->rotP = &player->rot;
    ring->angle = 0.0f;
    ring->time = 0.0f;
    ring->mdlId = -1;
}

void fn_1_B3FC(M619_RING *ring, s32 upF)
{
    float t;
    float val;
    float ofsX;
    float ofsZ;

    ring->angle -= 0.6f;
    if (ring->angle < -180.0f) {
        ring->angle += 360.0f;
    }
    Hu3DModelRotSet(ring->mdlId, 0.0f, ring->angle, 0.0f);
    if (upF) {
        ring->time += 1.0f;
        if (ring->time > 15.0f) {
            ring->time = 15.0f;
        }
    }
    else {
        ring->time -= 1.0f;
        if (ring->time < 0.0f) {
            ring->time = 0.0f;
        }
    }
    t = ring->time / 15.0f;
    val = 0.85f + (0.15f * t);
    Hu3DModelScaleSet(ring->mdlId, val, val, val);
    val = 0.5f + (0.5f * t);
    Hu3DMotionSpeedSet(ring->mdlId, val);
    val = 15.0f * t;
    ofsX = val * sin(M_PI * ring->rotP->y / 180.0);
    ofsZ = val * cos(M_PI * ring->rotP->y / 180.0);
    Hu3DModelPosSet(ring->mdlId, ring->posP->x + ofsX, ring->posP->y, ring->posP->z + ofsZ);
}

void fn_1_B678(void *arg)
{
    M619_PLAYER *player = arg;

    if (player->moveF) {
        fn_1_B200(player);
        fn_1_AEE4(player);
        fn_1_B3FC(&player->ring, player->mode == 1);
    }
}

s32 fn_1_BADC(void *arg)
{
    M619_PLAYER *player = arg;

    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    return 0;
}

void fn_1_BB4C(M619_COLL *coll, M619_COLL *other, float dist)
{
    M619_PLAYER *player = coll->owner;
    M619_PLAYER *player2;
    float angle;
    float diff;

    switch (other->type) {
        case M619_COLL_LEG:
            omVibrate(player->playerNo, 20, 7, 3);
            angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
            coll->vel.x -= dist * sin(angle);
            coll->vel.z -= dist * cos(angle);
            break;
        case M619_COLL_PLAYER:
            player2 = other->owner;
            diff = player->rot.y - player2->rot.y;
            while (diff > 180.0f) {
                diff -= 360.0f;
            }
            while (diff < -180.0f) {
                diff += 360.0f;
            }
            diff = fabsf(diff);
            if (diff >= 180.0f) {
                angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
                coll->vel.x -= 0.5f * dist * sin((M_PI / 180.0) + angle);
                coll->vel.z -= 0.5f * dist * cos((M_PI / 180.0) + angle);
            }
            else {
                angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
                coll->vel.x -= 0.5f * dist * sin(angle);
                coll->vel.z -= 0.5f * dist * cos(angle);
            }
            break;
        case M619_COLL_OBJ:
            omVibrate(player->playerNo, 20, 7, 3);
            angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
            coll->vel.x -= 0.5f * dist * sin(angle);
            coll->vel.z -= 0.5f * dist * cos(angle);
            break;
        case 2:
        case M619_COLL_COM:
            break;
    }
    if (other->type == M619_COLL_OBJ || other->type == M619_COLL_LEG) {
        if (player->mode != 2 && player->blinkTime == 0) {
            CharFXPlay(player->charNo, 0x246);
            CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->mode = 2;
            player->activeF = 0;
            player->walkTime = 0;
            player->downTime = 0;
        }
    }
}

void fn_1_C194(M619_PLAYER *player)
{
    player->activeF = 0;
    player->outF = 1;
    player->walkTime = 0;
    omVibrate(player->playerNo, 60, 20, 0);
}

void fn_1_C1E8(M619_PLAYER *player, float rotY)
{
    player->moveF = 0;
    player->blinkTime = 30;
    fn_1_E4A4(&player->coll);
    Hu3DModelAttrSet(player->ring.mdlId, HU3D_ATTR_DISPOFF);
    fn_1_5780(&player->ripple);
    CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = rotY;
    player->rot.z = 0.0f;
    player->angle = rotY;
    player->limitF = 0;
    player->mode = 3;
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
}

s32 fn_1_C324(void *arg)
{
    M619_PLAYER *player = arg;

    player->blinkTime++;
    if (player->blinkTime & 1) {
        Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
    }
    if (player->blinkTime >= 30) {
        player->blinkTime = 0;
        Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

s32 fn_1_C3B4(void *arg)
{
    M619_PLAYER *player = arg;

    if (Hu3DMotionEndCheck(player->mdlId) && player->motId[4] == Hu3DMotionIDGet(player->mdlId)) {
        Hu3DMotionTimeSet(player->mdlId, 35.0f);
    }
    return 0;
}

s32 fn_1_C420(void *arg)
{
    s32 result = 0;
    M619_PLAYER *player = arg;
    float dx;
    float dz;
    float angle;
    float distSq;
    float diff;

    dx = player->target.x - player->pos.x;
    dz = player->target.z - player->pos.z;
    angle = AngleGet(dx, dz);
    distSq = (dx * dx) + (dz * dz);
    if (distSq > 100.0f) {
        player->angle = (180.0f * angle) / M_PI;
        diff = player->rot.y - player->angle;
        if (AbsGet(diff) > 3.0f) {
            player->walkTime = 0;
        }
        else {
            player->walkTime = 60;
        }
    }
    else {
        player->angle = 0.0f;
        player->readyF = 1;
        player->walkTime = 0;
        result = 1;
    }
    return result;
}

void fn_1_C628(M619_PLAYER *player)
{
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
}

void fn_1_C690(M619_AI *ai)
{
    ai->mode = 0;
}
