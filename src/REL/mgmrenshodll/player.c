/* text 0x927C-0xDC60, .rodata 0x150-0x1D0, .data 0x338-0x500, .bss 0x140-0x150: the player on the track
   (motions, the moves between two minigames, the win and lose poses). */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmrenshodll/mgmrensho.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#include "datadir_enum.h"

OMOBJ *lbl_1_bss_140[4];

s32 lbl_1_data_338[10] = {
    DATANUM(DATA_mariomot, 0), DATANUM(DATA_mariomot, 1), DATANUM(DATA_mariomot, 2), DATANUM(DATA_mariomot, 3),
    DATANUM(DATA_mariomot, 4), DATANUM(DATA_mariomot, 6), DATANUM(DATA_mariomot, 40), DATANUM(DATA_mariomot, 36),
    DATANUM(DATA_mariomot, 37), DATANUM(DATA_mariomot, 21),
};
s16 lbl_1_data_360 = -1; /* the human player's number */
float lbl_1_data_364 = 20.0f;
HuVecF lbl_1_data_368[2] = {
    { 30.0f, 0.0f, 760.0f },
    { 30.0f, 0.0f, 160.0f },
};
MGMRENSHO_MOTION lbl_1_data_380[11] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 4, 0.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 8, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
    { 9, 8.0f, HU3D_MOTATTR_LOOP, TRUE, 0 },
};

/* same as mgmtournamentdll fn_1_6278 */
void fn_1_927C(OMOBJ *obj, s16 no)
{
    MGMRENSHO_PLAYER *player = obj->data;
    s16 motNo;

    if (player->no < 0 || player->no >= 4 || no < 0 || no >= 11) {
        return;
    }
    if (player->motNo != no) {
        motNo = lbl_1_data_380[no].motNo;
        if (motNo != -1) {
            if (lbl_1_data_380[no].shiftTime <= 1.0f) {
                CharMotionSet(player->charNo, obj->mtnId[motNo]);
                Hu3DModelAttrReset(obj->mdlId[0], Hu3DModelMotionAttrGet(obj->mdlId[0]) | HU3D_MOTATTR);
                CharModelAttrSet(player->charNo, lbl_1_data_380[no].attr);
            } else {
                CharModelAttrSet(player->charNo, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(player->charNo, obj->mtnId[motNo], 0.0f, lbl_1_data_380[no].shiftTime, lbl_1_data_380[no].attr);
            }
            if (lbl_1_data_380[no].loopF) {
                Hu3DMotionAttrSet(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
            } else {
                Hu3DMotionAttrSet(obj->mtnId[motNo], HU3D_MOTATTR_LOOP);
            }
            CharModelVoiceFlagSet(player->charNo, lbl_1_data_380[no].voiceF);
        }
        player->motNo = no;
        if (player->motNo == 0) {
            player->motNo = 1;
        }
    }
}

/* same as mgmtournamentdll fn_1_74BC */
void fn_1_94A8(void)
{
    s32 i;
    s32 j;
    OMOBJ *obj;
    MGMRENSHO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_140[i] = obj = omAddObjEx(lbl_1_bss_158, 0x1100, 1, 10, OM_GRP_NONE, fn_1_AE08);
        obj->stat |= OM_STAT_MODELPAUSE;
        obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MGMRENSHO_PLAYER), HU_MEMNUM_OVL);
        memset(obj->data, 0, sizeof(MGMRENSHO_PLAYER));
        player = obj->data;
        player->no = i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->grpNo = GwPlayerConf[i].grpNo;
        player->type = GwPlayerConf[i].type;
        player->comDif = GwPlayerConf[i].comDif;
        player->mode = -1;
        lbl_1_data_360 = 0;
        if (lbl_1_data_360 != player->no) {
            GwPlayerConf[i].grpNo = i;
            GwPlayerConf[i].type = 1;
            GwPlayerConf[i].comDif = 1;
            player->grpNo = GwPlayerConf[i].grpNo;
            player->type = GwPlayerConf[i].type;
            player->comDif = GwPlayerConf[i].comDif;
        }
        if (lbl_1_data_360 == player->no) {
            obj->mdlId[0] = CharModelCreate(player->charNo, 2);
            for (j = 0; j < 10; j++) {
                obj->mtnId[j] = CharMotionCreate(player->charNo, lbl_1_data_338[j]);
            }
            CharMotionDataClose(player->charNo);
            player->motNo = -1;
            fn_1_927C(obj, 0);
            Hu3DModelCameraSet(obj->mdlId[0], 1);
            Hu3DModelLayerSet(obj->mdlId[0], 1);
            Hu3DModelShadowSet(obj->mdlId[0]);
            player->pos = lbl_1_data_368[0];
            Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
            player->rot.x = player->rot.y = player->rot.z = 0.0f;
            Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
            CharModelAttrSet(player->charNo, HU3D_ATTR_DISPOFF);
            CharMotionVoiceOnSet(player->charNo, lbl_1_data_338[7], FALSE);
            CharMotionVoiceOnSet(player->charNo, lbl_1_data_338[3], FALSE);
        }
    }
    CharEffectLayerSet(3);
}

void fn_1_9978(void)
{
    OMOBJ *obj = lbl_1_bss_140[lbl_1_data_360];
    MGMRENSHO_PLAYER *player = obj->data;

    player->mode = 0;
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    player->pos = lbl_1_data_368[1];
    Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
    player->rot.x = player->rot.z = 0.0f;
    player->rot.y = 180.0f;
    Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
    player = lbl_1_bss_140[lbl_1_data_360]->data;
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
}

void fn_1_9A70(void)
{
    s16 charTbl[4];
    MGMRENSHO_PLAYER *player;
    s16 charNo;

    charNo = fn_1_9BCC();
    charTbl[0] = fn_1_A01C(0);
    charTbl[1] = fn_1_A01C(2);
    charTbl[2] = fn_1_A01C(3);
    charTbl[3] = fn_1_A01C(1);
    CharMotionDefrag(charTbl);
    CharDataClose(fn_1_A01C(1));
    CharMotionInit(charNo);
    player = lbl_1_bss_140[2]->data;
    GwPlayerConf[1].charNo = player->charNo;
    player = lbl_1_bss_140[3]->data;
    GwPlayerConf[2].charNo = player->charNo;
    GwPlayerConf[3].charNo = charNo;
    player = lbl_1_bss_140[1]->data;
    player->charNo = GwPlayerConf[1].charNo;
    player = lbl_1_bss_140[2]->data;
    player->charNo = GwPlayerConf[2].charNo;
    player = lbl_1_bss_140[3]->data;
    player->charNo = GwPlayerConf[3].charNo;
}

void fn_1_9B9C(void)
{
    while (HuARDMACheck()) {
        HuPrcVSleep();
    }
}

s16 fn_1_9BCC(void)
{
    s16 charTbl[14];
    s16 i;
    s16 num;
    MGMRENSHO_PLAYER *player;

    for (i = 0; i < 14; i++) {
        charTbl[i] = 1;
    }
    charTbl[11] = 0;
    charTbl[12] = 0;
    charTbl[13] = 0;
    if (!GWBankFlagGet(2)) {
        charTbl[10] = 0;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_140[i]->data;
        charTbl[player->charNo] = 0;
    }
    num = 0;
    for (i = 0; i < 14; i++) {
        if (charTbl[i]) {
            num++;
        }
    }
    num = frandmod(num);
    for (i = 0; i < 14; i++) {
        if (charTbl[i]) {
            num--;
            if (num < 0) {
                break;
            }
        }
    }
    return i;
}

void fn_1_9D2C(void)
{
    s16 i;

    MgModeWorkInt[0] = 0;
    for (i = 0; i < 4 && MgModeWorkInt[0] != 0; i++) {
        if (MgModeScore[i] >= 10) {
            break;
        }
    }
    if (i >= 4) {
        MgModeWorkInt[0] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (i == lbl_1_data_360 && MgModeScore[lbl_1_data_360] >= 10) {
            MgModeWorkInt[0] = 1;
        }
    }
}

/* computer players' difficulty by tens of minigames played */
s16 lbl_1_data_45C[3][10] = {
    { 0, 1, 1, 1, 2, 2, 2, 3, 3, 3 },
    { 0, 0, 1, 1, 1, 2, 2, 2, 3, 3 },
    { 0, 0, 0, 1, 1, 1, 2, 2, 2, 3 },
};

void fn_1_9E20(void)
{
    s16 comNo = 0;
    s16 i;
    MGMRENSHO_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_140[i]->data;
        if (lbl_1_data_360 == i) {
            player->grpNo = 0;
            player->type = 0;
        } else {
            if (MgDataTbl[MgModeWork[MgModePlayNum]].type == MG_TYPE_4P || MgDataTbl[MgModeWork[MgModePlayNum]].type == MG_TYPE_KETTOU) {
                player->grpNo = i;
            }
            if (MgDataTbl[MgModeWork[MgModePlayNum]].type == MG_TYPE_1VS3) {
                player->grpNo = 1;
            }
            player->type = 1;
            player->comDif = lbl_1_data_45C[comNo][MgModePlayNum / 10];
            comNo++;
        }
        GwPlayerConf[i].grpNo = player->grpNo;
        GwPlayerConf[i].type = player->type;
        GwPlayerConf[i].comDif = player->comDif;
    }
}

s16 fn_1_A00C(void)
{
    return lbl_1_data_360;
}

s16 fn_1_A01C(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;
    s16 charNo = player->charNo;
    return charNo;
}

s16 fn_1_A05C(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;
    return player->type;
}

s16 fn_1_A094(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;
    return player->padNo;
}

void fn_1_A0C8(void)
{
}

void fn_1_A0CC(void)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[lbl_1_data_360]->data;
    s16 moveF;

    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    player->mode = 0;
    HuPrcSleep(20);
    player->mode = -1;
    fn_1_927C(lbl_1_bss_140[lbl_1_data_360], 3);
    HuPrcVSleep();
    moveF = TRUE;
    while (moveF) {
        moveF = FALSE;
        player->pos.z -= 10.0f;
        if (player->pos.z > lbl_1_data_368[1].z) {
            moveF = TRUE;
        } else {
            player->pos.z = lbl_1_data_368[1].z;
        }
        HuPrcVSleep();
    }
    player->mode = 0;
    HuPrcVSleep();
}

void fn_1_A348(void)
{
}

#define MOVE_WAIT() \
    waitF = TRUE; \
    while (waitF) { \
        waitF = FALSE; \
        if (!fn_1_AD78(lbl_1_data_360)) { \
            waitF = TRUE; \
        } \
        HuPrcVSleep(); \
    }

void fn_1_A34C(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;
    s16 waitF;
    float dist;

    if (MgModePlayNum == 4 || MgModePlayNum == 16 || MgModePlayNum == 24 || MgModePlayNum == 32 || MgModePlayNum == 34
        || MgModePlayNum == 73 || MgModePlayNum == 88) {
        player->mode = 1;
        player->moveDist = 900.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = 1420.0f;
        MOVE_WAIT();
        player->mode = 1;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 36 || MgModePlayNum == 53 || MgModePlayNum == 56) {
        player->mode = 1;
        player->moveDist = 900.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = 1100.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 38 || MgModePlayNum == 54 || MgModePlayNum == 58) {
        player->mode = 4;
        player->moveDist = 1200.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = 1050.0f;
        MOVE_WAIT();
        player->mode = 1;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 37 || MgModePlayNum == 57) {
        player->mode = 4;
        player->moveDist = 1500.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 61) {
        player->mode = 1;
        player->moveDist = 1500.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 82) {
        player->mode = 4;
        player->moveDist = 1600.0f;
        MOVE_WAIT();
        player->mode = 1;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else if (MgModePlayNum == 91) {
        player->mode = 1;
        player->moveDist = 900.0f;
        MOVE_WAIT();
        player->mode = 4;
        player->moveDist = 1550.0f;
        MOVE_WAIT();
        player->mode = 1;
        player->moveDist = fn_1_4A2C() - fn_1_4ADC();
        MOVE_WAIT();
    } else {
        player->mode = 1;
        dist = fn_1_4A2C() - fn_1_4ADC();
        player->moveDist = dist;
        MOVE_WAIT();
    }
    HuPrcVSleep();
}

void fn_1_AB9C(s16 no, s16 winF)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;

    if (winF) {
        player->mode = 10;
    } else {
        player->mode = 13;
    }
}

void fn_1_ABEC(s16 no, s16 winF)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;

    if (winF) {
        player->mode = 16;
    } else {
        player->mode = 19;
    }
}

void fn_1_AC3C(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;

    player->mode = 22;
}

void fn_1_AC74(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;

    if (player->mode == 10 || player->mode == 11 || player->mode == 12 || player->mode == 16 || player->mode == 17
        || player->mode == 18) {
        player->mode = 0;
    } else if (player->mode == 13 || player->mode == 14 || player->mode == 15 || player->mode == 19 || player->mode == 20
        || player->mode == 21) {
        player->mode = 0;
    } else if (player->mode == 7 || player->mode == 8 || player->mode == 9) {
        player->mode = 0;
    }
}

/* TRUE while the player stands still */
s16 fn_1_AD78(s16 no)
{
    MGMRENSHO_PLAYER *player = lbl_1_bss_140[no]->data;

    if (player->mode == -1 || player->mode == 0 || player->mode == 12 || player->mode == 15 || player->mode == 18
        || player->mode == 21 || player->mode == 9) {
        return TRUE;
    }
    return FALSE;
}

#define MOTION_END_CHECK() \
    (CharMotionShiftIDGet(player->charNo) < 0 \
        && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo))

void fn_1_AE08(OMOBJ *obj)
{
    HuVecF dir;
    s16 landF;
    float speed;
    MGMRENSHO_PLAYER *player = obj->data;

    if (player->no == lbl_1_data_360) {
        switch (player->mode) {
            case 0:
                if (165.0f < player->rot.y && player->rot.y < 195.0f) {
                    player->rot.y = 180.0f;
                    fn_1_927C(obj, 1);
                } else if ((CharMotionShiftIDGet(player->charNo) < 0 && (player->motNo == 2 || player->motNo == 1))
                    || (CharMotionShiftIDGet(player->charNo) >= 0 && player->motNo == 2)) {
                    if (player->rot.y < 180.0f) {
                        player->rot.y += 15.0f;
                    }
                    if (player->rot.y > 180.0f) {
                        player->rot.y += 15.0f;
                    }
                    lbl_1_data_380[2].shiftTime = 4.0f;
                    fn_1_927C(obj, 2);
                    lbl_1_data_380[2].shiftTime = 8.0f;
                } else {
                    fn_1_927C(obj, 1);
                }
                break;
            case 1:
                fn_1_927C(obj, 3);
                player->mode = 2;
                break;
            case 2:
                speed = 0.1f * player->moveDist;
                if (speed >= lbl_1_data_364) {
                    speed = lbl_1_data_364;
                }
                if (speed < 1.0f) {
                    speed = 1.0f;
                }
                if (player->moveDist < 1.0f) {
                    fn_1_4F0C(player->moveDist);
                    player->moveDist = 0.0f;
                    player->mode = 3;
                } else {
                    fn_1_4F0C(speed);
                    player->moveDist -= speed;
                }
                break;
            case 3:
                player->mode = 0;
                break;
            case 4:
                fn_1_927C(obj, 4);
                _CharFXPlay(player->charNo, 593, 0);
                player->mode = 5;
                player->time = 0;
                player->maxTime = player->moveDist / lbl_1_data_364;
                break;
            case 5:
                if (player->motNo == 4 && MOTION_END_CHECK()) {
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000492);
                }
                if (player->moveDist <= lbl_1_data_364) {
                    fn_1_4F0C(player->moveDist);
                    player->moveDist = 0.0f;
                } else {
                    fn_1_4F0C(lbl_1_data_364);
                    player->moveDist -= lbl_1_data_364;
                }
                player->time++;
                player->pos.y = HuSin(180.0f / player->maxTime * player->time);
                player->pos.y *= 400.0f;
                if (player->pos.y < 0.0f) {
                    player->pos.y = 0.0f;
                }
                if (player->time >= player->maxTime) {
                    player->time = player->maxTime = 0;
                    player->vel.y = player->pos.y = 0.0f;
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000492);
                    fn_1_927C(obj, 5);
                    player->mode = 6;
                }
                break;
            case 6:
                landF = FALSE;
                if (player->motNo != 1 && MOTION_END_CHECK()) {
                    fn_1_927C(obj, 1);
                    landF = TRUE;
                } else if (player->motNo == 1) {
                    landF = TRUE;
                }
                if (player->moveDist <= lbl_1_data_364) {
                    fn_1_4F0C(player->moveDist);
                    player->moveDist = 0.0f;
                    if (landF) {
                        player->mode = 0;
                    }
                } else {
                    fn_1_4F0C(lbl_1_data_364);
                    player->moveDist -= lbl_1_data_364;
                }
                break;
            case 7:
                fn_1_927C(obj, 5);
                if (CharMotionShiftIDGet(player->charNo) < 0) {
                    player->mode = 8;
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000492);
                    player->vel.x = player->vel.y = player->vel.z = 0.0f;
                }
                break;
            case 8:
                player->vel.y -= 0.4f;
                player->pos.y += player->vel.y;
                if (player->pos.y < 0.0f) {
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000492);
                    if (player->motNo == 5
                        && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                        fn_1_927C(obj, 10);
                        player->mode = 9;
                    }
                    player->vel.x = player->vel.y = player->vel.z = 0.0f;
                    player->pos.y = 0.0f;
                }
                break;
            case 9:
                break;
            case 10:
                fn_1_102C(&dir);
                VECScale(&dir, &dir, -1.0f);
                speed = HuAtan(dir.x, dir.z);
                player->rot.y -= 10.0f;
                if (player->rot.y <= speed) {
                    player->rot.y = speed;
                    player->mode = 11;
                }
                break;
            case 11:
                fn_1_927C(obj, 6);
                if (MOTION_END_CHECK()) {
                    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                    player->mode = 12;
                }
                break;
            case 12:
                break;
            case 13:
                fn_1_927C(obj, 7);
                player->mode = 14;
                CharFXPlay(player->charNo, 574);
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
                fn_1_102C(&dir);
                VECScale(&dir, &dir, -1.0f);
                speed = HuAtan(dir.x, dir.z);
                player->rot.y -= 10.0f;
                if (player->rot.y <= speed) {
                    player->rot.y = speed;
                    player->mode = 17;
                }
                break;
            case 17:
                if (player->motNo != 8) {
                    _CharFXPlay(player->charNo, 579, 0);
                }
                fn_1_927C(obj, 8);
                if (MOTION_END_CHECK()) {
                    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                    player->mode = 18;
                }
                break;
            case 18:
                break;
            case 19:
                fn_1_927C(obj, 9);
                player->mode = 20;
                break;
            case 20:
                if (MOTION_END_CHECK()) {
                    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                    player->mode = 21;
                }
                break;
            case 21:
                break;
            case 22:
                fn_1_927C(obj, 4);
                player->time = player->maxTime = 0;
                player->vel.y = 21.0f;
                player->mode = 23;
                break;
            case 23:
                if (player->motNo == 4 && MOTION_END_CHECK()) {
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000492);
                }
                player->pos.x -= 3.0f;
                player->pos.z -= 18.0f;
                if (player->pos.z <= -3000.0f) {
                    player->pos.z = -3000.0f;
                }
                player->pos.y += player->vel.y;
                player->vel.y -= 0.4f;
                if (player->pos.y < 225.0f && player->vel.y < 0.0f) {
                    player->vel.y = 0.0f;
                    player->pos.y = 225.0f;
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000492);
                    fn_1_927C(obj, 5);
                    player->mode = 24;
                }
                break;
            case 24:
                if (MOTION_END_CHECK()) {
                    player->mode = 0;
                    fn_1_927C(obj, 1);
                }
                break;
        }
        Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
    }
}

void fn_1_D2BC(void)
{
    if (MgModeWorkInt[0] != 0) {
        fn_1_ABEC(fn_1_A00C(), TRUE);
        fn_1_7D08(TRUE);
        if (MgModePlayNum == 78) {
            fn_1_8B1C(TRUE);
        }
        if (MgModePlayNum == 80) {
            fn_1_8B1C(TRUE);
        }
    } else {
        fn_1_AB9C(fn_1_A00C(), FALSE);
    }
}

void fn_1_D3A8(void)
{
    s16 waitF;

    waitF = TRUE;
    while (waitF) {
        waitF = FALSE;
        if (!fn_1_AD78(fn_1_A00C())) {
            waitF = TRUE;
        }
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    fn_1_AC74(fn_1_A00C());
    fn_1_7D08(FALSE);
    HuPrcSleep(30);
}

void fn_1_D5A0(void)
{
    s16 waitF;

    if (MgModePlayNum == 82) {
        fn_1_4D58();
    }
    waitF = TRUE;
    while (waitF) {
        waitF = FALSE;
        if (!fn_1_4E58()) {
            waitF = TRUE;
        }
        HuPrcVSleep();
    }
    if (MgModePlayNum == 46) {
        fn_1_4C4C();
        fn_1_4C70();
    }
    if (MgModePlayNum == 47) {
        fn_1_4C84();
        fn_1_4CA8();
    }
    if (MgModePlayNum == 69) {
        fn_1_4D24();
    }
    if (MgModePlayNum == 74) {
        fn_1_4CF0();
    }
    if (MgModePlayNum == 61) {
        fn_1_4CBC();
    }
    if (MgModePlayNum == 90) {
        fn_1_4D8C();
    }
    if (MgModePlayNum == 31) {
        HuAudSStreamFadeOut(lbl_1_data_500, 1000);
        lbl_1_data_504 = HuAudJinglePlay(61);
        HuAudSStreamParamSet(lbl_1_data_504, 0, 0);
        HuAudSStreamParamSet(lbl_1_data_504, 127, 1000);
    }
    if (MgModePlayNum == 41) {
        HuAudSStreamFadeOut(lbl_1_data_504, 1000);
        lbl_1_data_508 = HuAudJinglePlay(57);
        HuAudSStreamParamSet(lbl_1_data_508, 0, 0);
        HuAudSStreamParamSet(lbl_1_data_508, 127, 1000);
    }
    if (MgModePlayNum == 61) {
        HuAudSStreamFadeOut(lbl_1_data_508, 1000);
        lbl_1_data_50C = HuAudJinglePlay(58);
        HuAudSStreamParamSet(lbl_1_data_50C, 0, 0);
        HuAudSStreamParamSet(lbl_1_data_50C, 127, 1000);
    }
    if (MgModePlayNum == 81) {
        HuAudSStreamFadeOut(lbl_1_data_50C, 1000);
        lbl_1_data_510 = HuAudJinglePlay(59);
        HuAudSStreamParamSet(lbl_1_data_510, 0, 0);
        HuAudSStreamParamSet(lbl_1_data_510, 127, 1000);
    }
    fn_1_7E34();
    if (MgModePlayNum == 4 || MgModePlayNum == 24 || MgModePlayNum == 34 || MgModePlayNum == 88) {
        fn_1_7D94(1, 40);
    }
    fn_1_A34C(fn_1_A00C());
    fn_1_7D94(0, 30);
    fn_1_7E5C();
    if (MgModePlayNum == 78) {
        fn_1_8B1C(FALSE);
    }
    if (MgModePlayNum == 80) {
        fn_1_8B1C(FALSE);
    }
    HuPrcSleep(30);
    if (MgModePlayNum == 90) {
        waitF = TRUE;
        while (waitF) {
            waitF = FALSE;
            if (!fn_1_4E00()) {
                waitF = TRUE;
            }
            HuPrcVSleep();
        }
    }
}

void fn_1_D964(void)
{
    s16 waitF;

    if (MgModeWorkInt[0] != 0 && MgModePlayNum >= MgGameNo) {
        fn_1_AC3C(fn_1_A00C());
        CharFXPlay(fn_1_A01C(fn_1_A00C()), 579);
        fn_1_7D94(4, 40);
        fn_1_106C(3);
        waitF = TRUE;
        while (waitF) {
            waitF = FALSE;
            if (!fn_1_AD78(fn_1_A00C())) {
                waitF = TRUE;
            }
            HuPrcVSleep();
        }
        lbl_1_data_518 = HuAudSStreamPlay(60);
        fn_1_AB9C(fn_1_A00C(), TRUE);
        fn_1_7D08(TRUE);
        waitF = TRUE;
        while (waitF) {
            waitF = FALSE;
            if (!fn_1_AD78(fn_1_A00C())) {
                waitF = TRUE;
            }
            HuPrcVSleep();
        }
        fn_1_4E24();
        waitF = TRUE;
        while (waitF) {
            waitF = FALSE;
            if (!fn_1_4E58()) {
                waitF = TRUE;
            }
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        fn_1_7D08(FALSE);
    } else {
        HuPrcVSleep();
    }
}
