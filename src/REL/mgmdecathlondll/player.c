/* The four players: models, motions and movement (0x90DC to 0xBC00) */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double acos(double x);
double atan2(double y, double x);
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"

OMOBJ *lbl_1_bss_A8[4];

s32 lbl_1_data_4A8[8] = {
    0x930000, 0x930001, 0x930002, 0x930006, 0x930028, 0x930024, 0x930025, 0x930039,
};
HuVecF lbl_1_data_4C8[4] = {
    { -280.0f, 0.0f, 0.0f },
    { -120.0f, 0.0f, 0.0f },
    { 120.0f, 0.0f, 0.0f },
    { 280.0f, 0.0f, 0.0f },
};
MGD_MOTION lbl_1_data_4F8[9] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 4, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
};

void fn_1_90DC(OMOBJ *obj, s16 motNo)
{
    MGD_PLAYER *player = obj->data;
    s16 motId;

    if (player->no < 0 || player->no >= 4 || motNo < 0 || motNo >= 9) {
        return;
    }
    if (player->motNo != motNo) {
        motId = lbl_1_data_4F8[motNo].motNo;
        if (motId != -1) {
            if (lbl_1_data_4F8[motNo].shiftTime <= 1.0f) {
                CharMotionSet(player->charNo, obj->mtnId[motId]);
                Hu3DModelAttrReset(obj->mdlId[0], Hu3DModelMotionAttrGet(obj->mdlId[0]) | HU3D_MOTATTR);
                CharModelAttrSet(player->charNo, lbl_1_data_4F8[motNo].attr);
            } else {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(player->charNo, obj->mtnId[motId], 0.0f, lbl_1_data_4F8[motNo].shiftTime, lbl_1_data_4F8[motNo].attr);
            }
            CharModelVoiceFlagSet(player->charNo, lbl_1_data_4F8[motNo].voiceF);
        }
        player->motNo = motNo;
        if (player->motNo == 0) {
            player->motNo = 1;
        }
    }
}

void fn_1_92B8(void)
{
    s32 i;
    s32 j;
    OMOBJ *obj;
    MGD_PLAYER *player;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_A8[i] = obj = omAddObjEx(lbl_1_bss_C0, 0x1300, 1, 8, OM_GRP_NONE, fn_1_9F30);
        obj->stat |= OM_STAT_MODELPAUSE;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MGD_PLAYER), HU_MEMNUM_OVL);
        memset(obj->data, 0, sizeof(MGD_PLAYER));
        player = obj->data;
        player->no = i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->grpNo = GwPlayerConf[i].grpNo;
        player->type = GwPlayerConf[i].type;
        player->comDif = GwPlayerConf[i].comDif;
        player->mode = 0;
        obj->mdlId[0] = CharModelCreate(player->charNo, 2);
        for (j = 0; j < 8; j++) {
            obj->mtnId[j] = CharMotionCreate(player->charNo, lbl_1_data_4A8[j]);
        }
        CharMotionDataClose(player->charNo);
        player->motNo = -1;
        fn_1_90DC(obj, 0);
        Hu3DModelCameraSet(obj->mdlId[0], 1);
        Hu3DModelLayerSet(obj->mdlId[0], 3);
        Hu3DModelShadowSet(obj->mdlId[0]);
        player->height = CharModelHeightGet(player->charNo);
        player->pos = lbl_1_data_4C8[i];
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
        Hu3DLLightCreate(obj->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.7f, -0.7f, 192, 192, 192);
    }
    CharEffectLayerSet(4);
}

void fn_1_9688(void)
{
    s16 i;
    OMOBJ *obj;
    MGD_PLAYER *player;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_A8[i];
        player = obj->data;
        player->pos = lbl_1_data_4C8[i];
        player->pos.x -= 1000.0f;
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
    }
}

s16 fn_1_9744(s16 playerNo)
{
    MGD_PLAYER *player = lbl_1_bss_A8[playerNo]->data;
    s16 charNo = player->charNo;
    return charNo;
}

s16 fn_1_9784(s16 playerNo)
{
    MGD_PLAYER *player = lbl_1_bss_A8[playerNo]->data;
    return player->type;
}

s16 fn_1_97BC(s16 playerNo)
{
    MGD_PLAYER *player = lbl_1_bss_A8[playerNo]->data;
    return player->padNo;
}

void fn_1_97F0(void)
{
    MGD_PLAYER *player;
    s16 i;
    s16 waitF;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        player->targetPos = player->pos;
        player->targetPos.x -= 1000.0f;
        player->mode = 1;
    }
    HuPrcVSleep();
    waitF = TRUE;
    while (waitF) {
        waitF = FALSE;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_A8[i]->data;
            if (player->mode != 0) {
                waitF = TRUE;
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_98F4(void)
{
    MGD_PLAYER *player;
    s16 i;
    s16 waitF;
    s16 pan;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        player->targetPos = lbl_1_data_4C8[i];
        player->mode = 1;
    }
    HuPrcVSleep();
    waitF = TRUE;
    while (waitF) {
        waitF = FALSE;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_A8[i]->data;
            if (player->mode != 0) {
                waitF = TRUE;
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        pan = i * 21 + 32;
        HuAudFXPlayPan(lbl_1_data_C98[player->charNo], pan);
    }
}

void fn_1_9A5C(s16 playerNo, s16 winF)
{
    MGD_PLAYER *player = lbl_1_bss_A8[playerNo]->data;

    if (winF) {
        player->mode = 7;
    } else {
        player->mode = 10;
    }
}

void fn_1_9AAC(s16 playerNo, s16 winF)
{
    MGD_PLAYER *player = lbl_1_bss_A8[playerNo]->data;

    if (winF) {
        player->mode = 13;
    } else {
        player->mode = 16;
    }
}

void fn_1_9AFC(void)
{
    s16 charNo[4];
    s16 i;
    s16 maxScore;

    maxScore = 0;
    for (i = 0; i < 4; i++) {
        if (maxScore < MgModeScore[i]) {
            maxScore = MgModeScore[i];
        }
    }
    for (i = 0; i < 4; i++) {
        if (maxScore <= MgModeScore[i]) {
            fn_1_9A5C(i, TRUE);
            fn_1_65A0(i);
            charNo[i] = fn_1_9744(i);
            if (!fn_1_9784(i)) {
                omVibrate(i, 20, 20, 0);
            }
        } else {
            fn_1_9A5C(i, FALSE);
            charNo[i] = -1;
        }
    }
    GameMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3]);
    lbl_1_data_C94 = HuAudJinglePlay(62);
}

void fn_1_9CD0(void)
{
    s16 i;
    MGD_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        if (player->mode == 7 || player->mode == 8) {
            player->mode = 9;
        }
        if (player->mode == 10 || player->mode == 11) {
            player->mode = 12;
        }
        if (player->mode == 13 || player->mode == 14) {
            player->mode = 15;
        }
        if (player->mode == 16 || player->mode == 17) {
            player->mode = 18;
        }
    }
}

void fn_1_9DA0(void)
{
    s16 i;
    MGD_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        player->mode = 4;
    }
}

void fn_1_9DF8(void)
{
    s16 i;
    MGD_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        player->mode = 6;
    }
}

void fn_1_9E50(HuVecF *pos)
{
    s16 i;
    MGD_PLAYER *player;

    pos->x = pos->y = pos->z = 0.0f;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_A8[i]->data;
        pos->x += player->pos.x;
        pos->y += player->pos.y;
        pos->z += player->pos.z;
    }
    pos->x *= 0.25f;
    pos->y *= 0.25f;
    pos->z *= 0.25f;
}

#define MOTION_END_CHECK() \
    (CharMotionShiftIDGet(player->charNo) < 0 \
        && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo))

/* turn towards dir by 10 degrees a frame; mode nextMode once it is reached */
#define PLAYER_TURN(nextMode) \
    angle = VECDotProduct(&vec, &dir); \
    if (angle >= 0.0f) { \
        vec.x = 1.0f; \
        vec.y = vec.z = 0.0f; \
        fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec); \
        angle = VECDotProduct(&vec, &dir); \
    if (angle >= 0.0f) { \
            player->rot.y += 10.0f; \
        } else { \
            player->rot.y -= 10.0f; \
        } \
        vec.x = vec.y = 0.0f; \
        vec.z = 1.0f; \
        fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec); \
        angle = fn_1_FD44(vec, dir); \
        if (-10.0f < angle && angle < 10.0f) { \
            vec.x = vec.y = 0.0f; \
            vec.z = 1.0f; \
            angle = fn_1_FD44(vec, dir); \
            if (player->rot.y < 0.0f) { \
                player->rot.y = -angle; \
            } else if (player->rot.y > 0.0f) { \
                player->rot.y = angle; \
            } \
            player->mode = nextMode; \
        } \
    } else { \
        vec.x = 1.0f; \
        vec.y = vec.z = 0.0f; \
        fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec); \
        angle = VECDotProduct(&vec, &dir); \
    if (angle >= 0.0f) { \
            player->rot.y += 10.0f; \
        } else { \
            player->rot.y -= 10.0f; \
        } \
    }

void fn_1_9F30(OMOBJ *obj)
{
    HuVecF vec;
    HuVecF dir;
    MGD_PLAYER *player = obj->data;
    float angle;

    switch (player->mode) {
        case 0:
            fn_1_90DC(obj, 1);
            break;
        case 1:
            fn_1_90DC(obj, 2);
            VECSubtract(&player->targetPos, &player->pos, &vec);
            fn_1_FB2C(&vec, &dir);
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec);
            PLAYER_TURN(2);
            break;
        case 2:
            fn_1_90DC(obj, 3);
            VECSubtract(&player->targetPos, &player->pos, &vec);
            if (VECSquareMag(&vec) <= 36.0f) {
                player->pos = player->targetPos;
                player->mode = 3;
            } else {
                vec.x = vec.y = 0.0f;
                vec.z = 6.0f;
                fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec);
                dir = player->pos;
                VECAdd(&vec, &dir, &player->pos);
            }
            break;
        case 3:
            fn_1_90DC(obj, 2);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_FC84(0.0f, player->rot.y, 0.0f, vec, &vec);
            PLAYER_TURN(0);
            break;
        case 4:
            fn_1_90DC(obj, 8);
            player->mode = 5;
            break;
        case 5:
            break;
        case 6:
            fn_1_90DC(obj, 1);
            player->mode = 0;
            break;
        case 7:
            fn_1_90DC(obj, 4);
            player->mode = 8;
            break;
        case 8:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 9:
            fn_1_90DC(obj, 1);
            player->mode = 0;
            break;
        case 10:
            fn_1_90DC(obj, 5);
            player->mode = 11;
            break;
        case 11:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 12:
            fn_1_90DC(obj, 1);
            player->mode = 0;
            break;
        case 13:
            fn_1_90DC(obj, 6);
            player->mode = 14;
            break;
        case 14:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 15:
            fn_1_90DC(obj, 1);
            player->mode = 0;
            break;
        case 16:
            fn_1_90DC(obj, 7);
            player->mode = 17;
            break;
        case 17:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 18:
            fn_1_90DC(obj, 1);
            player->mode = 0;
            break;
    }
    Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
    Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
}
