/* text 0xBF3C-0x10548, .rodata 0x200-0x240, .data 0x848-0xA60, .bss 0xA70-0xAE0: the four players (models,
   motions, poses), the computer players' buttons, the choice of the number of lines and the result scenes. */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

OMOBJ *lbl_1_bss_ACC[4];
MGMBINGO_COMKEY lbl_1_bss_AA4[10];
ANIMDATA *lbl_1_bss_A84[8];
HUSPR_GROUPID lbl_1_bss_A82;
HUSPRID lbl_1_bss_A72[8];
s16 lbl_1_bss_A70; /* frames since the computer player's plan began */

s32 lbl_1_data_848[8] = {
    DATANUM(DATA_mariomot, 0), DATANUM(DATA_mariomot, 3), DATANUM(DATA_mariomot, 4), DATANUM(DATA_mariomot, 6),
    DATANUM(DATA_mariomot, 7), DATANUM(DATA_mariomot, 36), DATANUM(DATA_mariomot, 37), DATANUM(DATA_mario, 126),
};
HuVecF lbl_1_data_868[4] = {
    { -430.0f, 1060.0f, 0.0f },
    { 430.0f, 1060.0f, 0.0f },
    { -430.0f, 710.0f, 0.0f },
    { 430.0f, 710.0f, 0.0f },
};
HuVecF lbl_1_data_898[2] = {
    { 0.0f, 1900.0f, -700.0f },
    { 0.0f, 2240.0f, 50.0f },
};
MGMBINGO_MOTION lbl_1_data_8B0[10] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 1, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 2, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 4, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 7, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
};

/* same as mgmrenshodll fn_1_927C */
void fn_1_BF3C(OMOBJ *obj, s16 no)
{
    MGMBINGO_PLAYER *player = obj->data;
    s16 motNo;

    if (player->no < 0 || player->no >= 4 || no < 0 || no >= 10) {
        return;
    }
    if (player->motNo != no) {
        motNo = lbl_1_data_8B0[no].motNo;
        if (motNo != -1) {
            if (lbl_1_data_8B0[no].shiftTime <= 1.0f) {
                CharMotionSet(player->charNo, obj->mtnId[motNo]);
                Hu3DModelAttrReset(obj->mdlId[0], Hu3DModelMotionAttrGet(obj->mdlId[0]) | HU3D_MOTATTR);
                CharModelAttrSet(player->charNo, lbl_1_data_8B0[no].attr);
            } else {
                CharModelAttrSet(player->charNo, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(player->charNo, obj->mtnId[motNo], 0.0f, lbl_1_data_8B0[no].shiftTime, lbl_1_data_8B0[no].attr);
            }
            if (lbl_1_data_8B0[no].loopF) {
                Hu3DMotionAttrSet(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
            } else {
                Hu3DMotionAttrSet(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
            }
            CharModelVoiceFlagSet(player->charNo, lbl_1_data_8B0[no].voiceF);
        }
        player->motNo = no;
        if (player->motNo == 0) {
            player->motNo = 1;
        }
    }
}

void fn_1_C168(void)
{
    s32 i;
    s32 j;
    OMOBJ *obj;
    MGMBINGO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_ACC[i] = obj = omAddObjEx(lbl_1_bss_B00, 0x1100, 1, 8, OM_GRP_NONE, fn_1_D634);
        obj->stat |= OM_STAT_MODELPAUSE;
        obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MGMBINGO_PLAYER), HU_MEMNUM_OVL);
        memset(obj->data, 0, sizeof(MGMBINGO_PLAYER));
        player = obj->data;
        player->no = i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->grpNo = GwPlayerConf[i].grpNo;
        player->type = GwPlayerConf[i].type;
        player->comDif = GwPlayerConf[i].comDif;
        player->mode = -1;
        obj->mdlId[0] = CharModelCreate(player->charNo, 4);
        for (j = 0; j < 8; j++) {
            obj->mtnId[j] = CharMotionCreate(player->charNo, lbl_1_data_848[j]);
        }
        CharMotionDataClose(player->charNo);
        player->motNo = -1;
        fn_1_BF3C(obj, 8);
        CharModelAttrSet(player->charNo, HU3D_MOTATTR_PAUSE);
        Hu3DModelCameraSet(obj->mdlId[0], 1);
        Hu3DModelLayerSet(obj->mdlId[0], 1);
        Hu3DModelShadowSet(obj->mdlId[0]);
        Hu3DModelAttrSet(obj->mdlId[0], 0x4000);
        player->pos = lbl_1_data_868[i];
        player->pos.y -= 70.0f;
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_848[5], FALSE);
    }
    CharEffectLayerSet(2);
}

void fn_1_C578(void)
{
    MGMBINGO_PLAYER *player;
    OMOBJ *obj;
    s16 i;

    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_ACC[i];
        player = obj->data;
        player->mode = 0;
        player->motNo = -1;
        fn_1_BF3C(obj, 0);
        player->pos = lbl_1_data_868[i];
        player->pos.z += 75.0f;
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
        player->rot.x = player->rot.z = player->rot.y = 0.0f;
        Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
    }
    for (i = 0; i < 2; i++) {
        obj = lbl_1_bss_ACC[i];
        player = obj->data;
        if (player->charNo == 2 || player->charNo == 5 || player->charNo == 6) {
            player->pos.y -= 30.0f;
        }
    }
}

void fn_1_C848(void)
{
    s16 i;
    MGMBINGO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_ACC[i]->data;
        player->grpNo = i;
        GwPlayerConf[i].grpNo = player->grpNo;
    }
}

/* the player's buttons while the cursor is on card square curNo; a computer player plans a way to its square */
u16 fn_1_C8B8(s16 playerNo, s16 curNo)
{
    s16 work[BINGO_SQUARE_MAX];
    MGMBINGO_PLAYER *player;
    s16 i;
    s16 no; /* never set when comDif is above 3 */
    s16 num;
    u16 btn;

    btn = 0;
    player = lbl_1_bss_ACC[playerNo]->data;
    if (player->type == 0) {
        btn = HuPadBtnDown[player->padNo] & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_TRIGGER_R);
        btn |= HuPadDStkRep[player->padNo];
    } else {
        if (lbl_1_bss_A70 == 0) {
            for (i = 0; i < 10; i++) {
                lbl_1_bss_AA4[i].time = 0;
                lbl_1_bss_AA4[i].btn = 0;
            }
            switch (player->comDif) {
                case 0:
                    fn_1_8BDC(playerNo, 4, work);
                    no = fn_1_901C(work);
                    break;
                case 1:
                    fn_1_8BDC(playerNo, 4, work);
                    no = fn_1_8FA8(work);
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 3, work);
                        no = fn_1_901C(work);
                    }
                    break;
                case 2:
                    fn_1_8BDC(playerNo, 4, work);
                    no = fn_1_8FA8(work);
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 3, work);
                        no = fn_1_8FA8(work);
                    }
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 2, work);
                        no = fn_1_8FA8(work);
                    }
                    break;
                case 3:
                    fn_1_8BDC(playerNo, 4, work);
                    no = fn_1_8FA8(work);
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 3, work);
                        no = fn_1_8FA8(work);
                    }
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 2, work);
                        no = fn_1_8FA8(work);
                    }
                    if (no < 0) {
                        fn_1_8BDC(playerNo, 1, work);
                        no = fn_1_901C(work);
                    }
                    break;
            }
            if (no < 0) {
                for (i = 0, num = 0; i < BINGO_SQUARE_MAX; i++) {
                    if (!(MgModeWork[101 + playerNo * BINGO_SQUARE_MAX + i] & BINGO_OPEN)) {
                        num++;
                    }
                }
                no = frandmod(num);
                for (i = 0, num = 0; i < BINGO_SQUARE_MAX; i++) {
                    if (!(MgModeWork[101 + playerNo * BINGO_SQUARE_MAX + i] & BINGO_OPEN)) {
                        if (no == num) {
                            no = i;
                        } else {
                            num++;
                        }
                    }
                }
            }
            i = 0;
            num = no / BINGO_LINE_MAX - curNo / BINGO_LINE_MAX;
            while (num < 0) {
                lbl_1_bss_AA4[i].time = i * 30 + 30;
                lbl_1_bss_AA4[i].btn = PAD_BUTTON_UP;
                num++;
                i++;
            }
            while (num > 0) {
                lbl_1_bss_AA4[i].time = i * 30 + 30;
                lbl_1_bss_AA4[i].btn = PAD_BUTTON_DOWN;
                num--;
                i++;
            }
            num = no % BINGO_LINE_MAX - curNo % BINGO_LINE_MAX;
            while (num < 0) {
                lbl_1_bss_AA4[i].time = i * 30 + 30;
                lbl_1_bss_AA4[i].btn = PAD_BUTTON_LEFT;
                num++;
                i++;
            }
            while (num > 0) {
                lbl_1_bss_AA4[i].time = i * 30 + 30;
                lbl_1_bss_AA4[i].btn = PAD_BUTTON_RIGHT;
                num--;
                i++;
            }
            lbl_1_bss_AA4[i].time = i * 30 + 30;
            lbl_1_bss_AA4[i].btn = PAD_BUTTON_A;
        } else {
            for (i = 0; i < 10; i++) {
                if (lbl_1_bss_A70 == lbl_1_bss_AA4[i].time) {
                    btn = lbl_1_bss_AA4[i].btn;
                }
            }
        }
        lbl_1_bss_A70++;
        if (btn & PAD_BUTTON_A) {
            lbl_1_bss_A70 = 0;
        }
    }
    return btn;
}

s16 fn_1_CEF0(s16 playerNo)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;
    s16 charNo = player->charNo;
    return charNo;
}

s16 fn_1_CF30(s16 playerNo)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;
    s16 type = player->type;
    return type;
}

s16 fn_1_CF74(s16 playerNo)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;
    return player->padNo;
}

void fn_1_CFA8(void)
{
    s16 i;
    MGMBINGO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_ACC[i]->data;
        player->mode = 1;
    }
}

void fn_1_D000(void)
{
    s16 i;
    MGMBINGO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_ACC[i]->data;
        player->mode = 4;
    }
}

void fn_1_D058(s16 playerNo, s16 winF)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;

    if (winF) {
        player->mode = 7;
    } else {
        player->mode = 10;
    }
}

void fn_1_D0A8(s16 playerNo, s16 winF)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;

    if (winF) {
        player->mode = 13;
    } else {
        player->mode = 16;
    }
}

/* the no-th of winNum winners jumps onto the stage */
void fn_1_D0F8(s16 playerNo, s16 winNum, s16 no)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;

    player->mode = 19;
    if (winNum <= 1) {
        player->pos = lbl_1_data_898[0];
        player->pos.x = 0.0f;
        player->targetPos = lbl_1_data_898[1];
        player->targetPos.x = player->pos.x;
    } else if (winNum <= 2) {
        player->pos.x = no * 140 - 70;
        player->pos.y = lbl_1_data_898[0].y;
        player->pos.z = lbl_1_data_898[0].z;
        player->targetPos = lbl_1_data_898[1];
        player->targetPos.x = player->pos.x;
    } else if (winNum <= 3) {
        player->pos.x = no * 140 - 140;
        player->pos.y = lbl_1_data_898[0].y;
        player->pos.z = lbl_1_data_898[0].z;
        player->targetPos = lbl_1_data_898[1];
        player->targetPos.x = player->pos.x;
    } else {
        player->pos.x = no * 100 - 150;
        player->pos.y = lbl_1_data_898[0].y;
        player->pos.z = lbl_1_data_898[0].z + -100.0f * (1 - no % 2);
        player->targetPos = lbl_1_data_898[1];
        player->targetPos.x = player->pos.x;
        player->targetPos.z += -100.0f * (1 - no % 2);
    }
}

void fn_1_D3D4(s16 playerNo)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;

    if (player->mode == 7 || player->mode == 8 || player->mode == 9 || player->mode == 13 || player->mode == 14
        || player->mode == 15) {
        player->mode = 0;
    } else if (player->mode == 10 || player->mode == 11 || player->mode == 12 || player->mode == 16 || player->mode == 17
        || player->mode == 18) {
        player->mode = 0;
    }
}

/* TRUE while the player stands still */
s16 fn_1_D4A8(s16 playerNo)
{
    MGMBINGO_PLAYER *player = lbl_1_bss_ACC[playerNo]->data;

    if (player->mode == -1 || player->mode == 0 || player->mode == 9 || player->mode == 12 || player->mode == 15
        || player->mode == 18 || player->mode == 6) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_D538(void)
{
    s16 i;
    s16 waitF;

    waitF = TRUE;
    while (waitF) {
        waitF = FALSE;
        for (i = 0; i < 4; i++) {
            if (!fn_1_D4A8(i)) {
                waitF = TRUE;
            }
        }
        HuPrcVSleep();
    }
}

#define MOTION_END_CHECK() \
    (CharMotionShiftIDGet(player->charNo) < 0 \
        && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo))

void fn_1_D634(OMOBJ *obj)
{
    HuVecF pos;
    MGMBINGO_PLAYER *player = obj->data;

    switch (player->mode) {
        case 0:
            fn_1_BF3C(obj, 1);
            break;
        case 1:
            CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
            if (CharMotionShiftIDGet(player->charNo) < 0) {
                player->mode = 2;
            }
            break;
        case 2:
            player->pos.y += 10.0f;
            if ((player->no == 0 || player->no == 1) && (player->charNo == 2 || player->charNo == 5 || player->charNo == 6)) {
                if (player->pos.y >= lbl_1_data_868[player->no].y - 30.0f) {
                    player->mode = 3;
                    player->pos.y = lbl_1_data_868[player->no].y;
                    player->pos.y -= 30.0f;
                }
            } else if (player->pos.y >= lbl_1_data_868[player->no].y) {
                player->mode = 3;
                player->pos.y = lbl_1_data_868[player->no].y;
            }
            if (MOTION_END_CHECK()) {
                fn_1_BF3C(obj, 1);
            }
            break;
        case 3:
            if (MOTION_END_CHECK()) {
                fn_1_BF3C(obj, 1);
                player->mode = 0;
            }
            break;
        case 4:
            fn_1_BF3C(obj, 9);
            player->mode = 5;
            break;
        case 5:
            if (CharMotionShiftIDGet(player->charNo) < 0) {
                player->mode = 6;
            }
            break;
        case 6:
            Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            break;
        case 7:
            fn_1_BF3C(obj, 4);
            player->mode = 8;
            break;
        case 8:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                player->mode = 9;
            }
            break;
        case 9:
            break;
        case 10:
            fn_1_BF3C(obj, 5);
            player->mode = 11;
            break;
        case 11:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                player->mode = 12;
            }
            break;
        case 12:
            break;
        case 13:
            fn_1_BF3C(obj, 6);
            _CharFXPlay(player->charNo, 579, 0);
            player->mode = 14;
            break;
        case 14:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                player->mode = 15;
            }
            break;
        case 15:
            break;
        case 16:
            fn_1_BF3C(obj, 7);
            player->mode = 17;
            break;
        case 17:
            if (MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                player->mode = 18;
            }
            break;
        case 18:
            break;
        case 19:
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            fn_1_BF3C(obj, 2);
            player->vel.y = 20.0f;
            player->mode = 20;
            pos = player->pos;
            pos.y += 100.0f;
            fn_1_AAC8(pos);
            break;
        case 20:
            if (player->motNo == 2 && MOTION_END_CHECK()) {
                Hu3DModelAttrSet(obj->mdlId[0], BINGO_MOTATTR_PAUSE_ALL);
            }
            player->pos.z += 10.0f;
            if (player->pos.z >= player->targetPos.z) {
                player->pos.z = player->targetPos.z;
            }
            player->pos.y += player->vel.y;
            player->vel.y -= 0.4f;
            if (player->pos.y < player->targetPos.y && player->vel.y < 0.0f) {
                player->vel.y = 0.0f;
                player->pos = player->targetPos;
                Hu3DModelAttrReset(obj->mdlId[0], BINGO_MOTATTR_PAUSE_ALL);
                fn_1_BF3C(obj, 3);
                player->mode = 21;
            }
            break;
        case 21:
            if (MOTION_END_CHECK()) {
                player->mode = 0;
                fn_1_BF3C(obj, 1);
            }
            break;
    }
    if (player->pos.x <= -200.0f) {
        player->rot.y = 20.0f;
    } else if (200.0f <= player->pos.x) {
        player->rot.y = -20.0f;
    } else {
        player->rot.y = 0.0f;
    }
    Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
    Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
}

void fn_1_EE18(s16 grpId, s16 no, float *x, float *y)
{
    HUSPRITE *sp = &HuSprData[HuSprGrpData[grpId].sprId[no]];

    *x = sp->pos.x;
    *y = sp->pos.y;
}

s32 lbl_1_data_9D0[8] = {
    DATANUM(DATA_mgmbingo, 20), DATANUM(DATA_mgmbingo, 21), DATANUM(DATA_mgmbingo, 19), DATANUM(DATA_mgmbingo, 22),
    DATANUM(DATA_mgmbingo, 23), DATANUM(DATA_mgmbingo, 24), DATANUM(DATA_mgmbingo, 25), DATANUM(DATA_mgmbingo, 26),
};
HuVecF lbl_1_data_9F0 = { 288.0f, 122.0f, 0.0f };
HuVecF lbl_1_data_9FC[8] = {
    { -116.0f, 0.0f, 0.0f },
    { 116.0f, 0.0f, 0.0f },
};

void fn_1_EE74(void)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        lbl_1_bss_A84[i] = HuSprAnimDataRead(lbl_1_data_9D0[i]);
    }
    lbl_1_bss_A82 = HuSprGrpCreate(8);
    for (i = 0; i < 8; i++) {
        lbl_1_bss_A72[i] = HuSprCreate(lbl_1_bss_A84[i], i, 0);
        HuSprGrpMemberSet(lbl_1_bss_A82, i, lbl_1_bss_A72[i]);
        HuSprPosSet(lbl_1_bss_A82, i, lbl_1_data_9FC[i].x, lbl_1_data_9FC[i].y);
    }
    HuSprGrpPosSet(lbl_1_bss_A82, lbl_1_data_9F0.x, lbl_1_data_9F0.y);
    HuSprGrpScaleSet(lbl_1_bss_A82, 0.0f, 0.0f);
}

/* choose how many lines win (MgGameNo, 1 to 5); TRUE when the player quits */
s16 fn_1_F018(void)
{
    s16 i;
    MGMBINGO_PLAYER *player;
    s16 oldNum;
    s16 cancelF;
    s16 loopF;
    s16 playerNo;
    u16 rep;
    u16 btn;
    float time;
    float scale;

    cancelF = FALSE;
    i = 0;
    playerNo = 0;
    loopF = TRUE;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_ACC[i]->data;
        if (player->type == 0) {
            playerNo = i;
            break;
        }
    }
    player = lbl_1_bss_ACC[playerNo]->data;
    HuPrcVSleep();
    fn_1_1C14();
    do {
        HuSprGrpScaleSet(lbl_1_bss_A82, 0.0f, 0.0f);
        for (i = 0; i < 5; i++) {
            HuSprScaleSet(lbl_1_bss_A82, i + 3, 0.0f, 0.0f);
        }
        HuSprScaleSet(lbl_1_bss_A82, MgGameNo + 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_A82, 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_A82, 0, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_A82, 1, 1.0f, 1.0f);
        HuAudFXPlay(1212);
        for (time = 0.0f; time < 1.0f; time += 0.1f) {
            HuSprGrpScaleSet(lbl_1_bss_A82, time, time);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_A82, 1.0f, 1.0f);
        fn_1_1D1C();
        loopF = TRUE;
        oldNum = MgGameNo;
        while (loopF) {
            rep = btn = 0;
            if (playerNo >= 0) {
                rep = HuPadDStkRep[player->padNo];
                btn = HuPadBtnDown[player->padNo];
            }
            if (oldNum != MgGameNo) {
                HuSprGrpScaleSet(lbl_1_bss_A82, 1.0f, 1.0f);
                HuSprScaleSet(lbl_1_bss_A82, oldNum + 2, 0.0f, 0.0f);
                HuSprScaleSet(lbl_1_bss_A82, MgGameNo + 2, 1.0f, 1.0f);
                for (time = 0.0f; time < 1.0f; time += 0.1f) {
                    if (time >= 1.0f) {
                        time = 1.0f;
                    }
                    scale = 1.0f + (1.0f - time) * (1.0f - time);
                    if ((MgGameNo < oldNum && (oldNum < 5 || MgGameNo > 1)) || (oldNum == 1 && MgGameNo > 2)) {
                        HuSprScaleSet(lbl_1_bss_A82, 0, scale, scale);
                    } else {
                        HuSprScaleSet(lbl_1_bss_A82, 1, scale, scale);
                    }
                    HuPrcVSleep();
                }
                HuSprScaleSet(lbl_1_bss_A82, 0, 1.0f, 1.0f);
                HuSprScaleSet(lbl_1_bss_A82, 1, 1.0f, 1.0f);
                HuPrcVSleep();
                oldNum = MgGameNo;
            } else if (btn & PAD_BUTTON_A) {
                HuAudFXPlay(1216);
                loopF = FALSE;
                cancelF = FALSE;
            } else if (btn & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                loopF = FALSE;
                cancelF = TRUE;
            } else if (rep & PAD_BUTTON_LEFT) {
                HuAudFXPlay(1211);
                MgGameNo--;
                if (MgGameNo < 1) {
                    MgGameNo = 5;
                }
            } else if (rep & PAD_BUTTON_RIGHT) {
                HuAudFXPlay(1211);
                MgGameNo++;
                if (MgGameNo > 5) {
                    MgGameNo = 1;
                }
            }
            HuPrcVSleep();
        }
        fn_1_1D70();
        HuAudFXPlay(1212);
        time = 1.0f;
        while (time > 0.0f) {
            time -= 0.1f;
            if (time <= 0.0f) {
                time = 0.0f;
            }
            HuSprGrpScaleSet(lbl_1_bss_A82, time, time);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_A82, 0.0f, 0.0f);
        HuPrcVSleep();
    } while (cancelF && fn_1_1DA4());
    HuPrcVSleep();
    return cancelF;
}

/* after a minigame: its winner opens a square of the card */
void fn_1_F704(void)
{
    s16 i;
    s16 winNo;
    s16 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (MgModeScore[i] > 0) {
            num++;
            winNo = i;
        }
    }
    if (num > 0) {
        if (num == 1) {
            fn_1_2DB4();
        } else {
            if (num > 1) {
                fn_1_2B10();
                fn_1_9554();
                fn_1_2C20();
                fn_1_A2A4();
            }
            num = 0;
            for (i = 0; i < 4; i++) {
                if (MgModeScore[i] > 0) {
                    num++;
                    winNo = i;
                }
            }
        }
        fn_1_D0A8(winNo, TRUE);
        fn_1_D538();
        if (winNo == 0) {
            fn_1_108C(2, 50);
            fn_1_10A64(1, 30);
        } else if (winNo == 1) {
            fn_1_108C(3, 50);
            fn_1_10A64(2, 30);
        } else if (winNo == 2) {
            fn_1_108C(4, 50);
            fn_1_10A64(3, 30);
        } else {
            fn_1_108C(5, 50);
            fn_1_10A64(4, 30);
        }
        HuPrcSleep(50);
        fn_1_109FC(TRUE);
        fn_1_D3D4(winNo);
        HuPrcSleep(8);
        fn_1_311C(winNo);
        fn_1_70AC(winNo);
        fn_1_347C();
        if (MgModeWorkInt[15] / 5 >= 1 && MgModeWorkInt[15] % 5 == 0) {
            fn_1_32CC(winNo);
            fn_1_70AC(winNo);
            fn_1_347C();
        }
        fn_1_109FC(FALSE);
        fn_1_108C(1, 50);
        fn_1_10A64(0, 30);
        HuPrcSleep(51);
        fn_1_54FC(winNo);
        HuPrcSleep(100);
    } else {
        fn_1_2DB4();
        for (i = 0; i < 4; i++) {
            fn_1_D0A8(i, FALSE);
        }
        fn_1_D538();
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            fn_1_D3D4(i);
        }
        HuPrcSleep(8);
    }
}

void fn_1_FCF4(void)
{
    fn_1_2114();
}

/* the winners' scene */
void fn_1_FD14(void)
{
    s32 winF[4];
    s16 charNo[4];
    s16 i;
    s16 winNum;
    s16 no;

    for (i = 0, winNum = 0; i < 4; i++) {
        winF[i] = FALSE;
        if (MgModeWorkInt[i] >= MgGameNo) {
            winNum++;
            winF[i] = TRUE;
        }
    }
    fn_1_34B0();
    fn_1_D000();
    fn_1_D538();
    fn_1_50B4();
    fn_1_10A64(5, 180);
    fn_1_108C(0, 180);
    HuPrcSleep(120);
    fn_1_BDB4();
    HuPrcSleep(60);
    fn_1_10A64(6, 30);
    HuAudFXPlay(1266);
    fn_1_B498();
    HuAudSStreamFadeOut(lbl_1_data_AC8, 200);
    HuAudFXPlay(1262);
    for (i = 0, no = 0; i < 4; i++) {
        if (winF[i]) {
            fn_1_D0F8(i, winNum, no);
            no++;
        }
    }
    fn_1_D538();
    for (i = 0; i < 4; i++) {
        charNo[i] = -1;
        if (winF[i]) {
            charNo[i] = fn_1_CEF0(i);
        }
    }
    GameMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3]);
    lbl_1_data_AD4 = HuAudJinglePlay(62);
    fn_1_10970(TRUE);
    for (i = 0; i < 4; i++) {
        if (winF[i]) {
            fn_1_D058(i, TRUE);
        }
    }
    fn_1_D538();
    if (lbl_1_data_AD4 >= 0) {
        i = TRUE;
        while (i) {
            if (HuAudSStreamStatGet(lbl_1_data_AD4) == 0) {
                i = FALSE;
            }
            HuPrcVSleep();
        }
    }
    lbl_1_data_ACC = HuAudSStreamPlay(63);
}
