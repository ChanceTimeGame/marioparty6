#include "REL/m651dll/m651.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/charman.h"

#include "datadir_enum.h"

/* rand8 is called unprototyped: game/frand.h stays out of this unit */

typedef struct M651Meteor_s {
    s32 mode; /* 0x00 */
    float speed; /* 0x04 */
    s32 hitF[5]; /* 0x08 */
    HU3D_MODELID kuriboMdlId; /* 0x1C */
    HU3D_MODELID shadowMdlId[5]; /* 0x1E */
    HU3D_MODELID hitMdlId[5]; /* 0x28 */
    HU3D_MODELID meteorMdlId[5]; /* 0x32 */
    HU3D_MOTIONID meteorMotId[5]; /* 0x3C */
    s16 timer[5]; /* 0x46 */
} M651_METEOR; /* size 0x50 */

typedef struct M651Stage_s {
    HU3D_MODELID skyMdlId; /* 0x00 */
    HU3D_MODELID cloudMdlId; /* 0x02 */
    HU3D_MODELID farMdlId; /* 0x04 */
    HU3D_MODELID kuriboMdlId; /* 0x06 */
    HU3D_MODELID bgMdlId; /* 0x08 */
    s32 unkC; /* 0x0C */
    float unk10; /* 0x10 */
    u32 unk14; /* 0x14 */
    float unk18; /* 0x18 */
    float unk1C; /* 0x1C */
    float unk20; /* 0x20 */
    float unk24; /* 0x24 */
    float unk28; /* 0x28 */
    float unk2C; /* 0x2C */
    float unk30; /* 0x30 */
    HU3D_MODELID cliffMdlId; /* 0x34 */
    float unk38; /* 0x38 */
    HU3D_MODELID unk3C; /* 0x3C */
    HU3D_MODELID unk3E; /* 0x3E */
    s32 unk40; /* 0x40 */
} M651_STAGE; /* size 0x44 */

typedef struct M651Player_s {
    s16 playerNo; /* 0x00 */
    s16 grpNo; /* 0x02 */
    s16 charNo; /* 0x04 */
    s16 padNo; /* 0x06 */
    HU3D_MODELID mdlId; /* 0x08 */
    HU3D_MOTIONID motId[5]; /* 0x0A */
    HuVecF pos; /* 0x14 */
    s16 unk20; /* 0x20 */
    s32 unk24; /* 0x24 */
    s32 unk28; /* 0x28 */
    s32 unk2C; /* 0x2C */
    HU3D_MODELID markMdlId; /* 0x30 */
    HU3D_MOTIONID markMotId; /* 0x32 */
    HuVecF startPos; /* 0x34 */
    HuVecF endPos; /* 0x40 */
    HuVecF unk4C; /* 0x4C */
    HuVecF dir; /* 0x58 */
    float unk64; /* 0x64 */
    s32 type; /* 0x68 */
    s16 comDif; /* 0x6C */
    s16 unk6E; /* 0x6E */
    s32 unk70; /* 0x70 */
} M651_PLAYER; /* size 0x74 */

/* .bss is laid out in reverse definition order */
M651_PLAYER lbl_1_bss_A8[2];
M651_STAGE lbl_1_bss_64;
M651_METEOR lbl_1_bss_14;
float lbl_1_bss_10;

unsigned int lbl_1_data_70[6] = {
    DATANUM(DATA_mario, 0x21),
    DATANUM(DATA_mariomot, 0x1A),
    DATANUM(DATA_mario, 0x76),
    DATANUM(DATA_mariomot, 0x1B),
    DATANUM(DATA_mariomot, 0x22),
    0
};
s32 lbl_1_data_88[4] = { 15, 10, 8, 6 };
float lbl_1_data_98 = 0.020000001f;
HuVecF lbl_1_data_9C = { 0.0f, 40.0f, 2300.0f };
float lbl_1_data_A8 = 1.0f;
s32 lbl_1_data_AC = -1;
s32 lbl_1_data_B0 = -0x2000;

void fn_1_4A0(void)
{
    lbl_1_data_98 += 0.016666668f;
    lbl_1_bss_14.speed += 0.02f;
    if (lbl_1_bss_14.speed > 2.6f) {
        lbl_1_bss_14.speed = 2.6f;
    }
    lbl_1_bss_64.unk38 += 0.002;
    if (lbl_1_bss_A8[0].unk24 == 1 || lbl_1_bss_A8[1].unk24 == 1) {
        lbl_1_bss_64.unk30 -= 0.01;
        if (lbl_1_bss_64.unk30 > 0.0f) {
            lbl_1_bss_64.unk30 = 0.0f;
        }
    }
    else {
        lbl_1_bss_64.unk30 += 0.0001;
        if (lbl_1_bss_64.unk30 > 1.2f) {
            lbl_1_bss_64.unk30 = 1.2f;
        }
    }
}

void fn_1_62C(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        Hu3DModelAttrSet(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_69C(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (Hu3DMotionEndCheck(lbl_1_bss_14.meteorMdlId[i]) == TRUE) {
            Hu3DModelAttrSet(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_72C(OMOBJ *obj)
{
    s32 i;
    s32 endNum;
    s32 time;
    Mtx mtx;
    HuVecF pos;
    HuVecF scale;

    endNum = 0;
    for (i = 0; i < 5; i++) {
        if (Hu3DMotionEndCheck(lbl_1_bss_14.meteorMdlId[i]) == TRUE) {
            if (lbl_1_bss_14.mode == 1) {
                endNum++;
                if (endNum == 5) {
                    obj->objFunc = fn_1_69C;
                    break;
                }
                continue;
            }
            Hu3DModelAttrSet(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[i], HU3D_ATTR_DISPOFF);
            lbl_1_bss_14.timer[i]--;
            if (lbl_1_bss_14.timer[i] == 0) {
                time = rand8() % 64;
                lbl_1_bss_14.hitF[i] = 0;
                if (i != 4) {
                    lbl_1_bss_14.timer[i] = (rand8() % 256) + 1;
                    Hu3DModelAttrReset(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_14.shadowMdlId[i], HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(lbl_1_bss_14.meteorMdlId[i], lbl_1_bss_14.speed);
                    Hu3DMotionTimeSet(lbl_1_bss_14.meteorMdlId[i], time);
                    Hu3DMotionSpeedSet(lbl_1_bss_14.shadowMdlId[i], lbl_1_bss_14.speed);
                    Hu3DMotionTimeSet(lbl_1_bss_14.shadowMdlId[i], time);
                }
            }
        }
        else {
            char *objName[5] = { "meteo-astreS", "meteo-astreM", "meteo-astreLL", "meteo-astreL", "kuriboo_null" };
            Hu3DModelObjMtxGet(lbl_1_bss_14.meteorMdlId[i], objName[i], mtx);
            Hu3DMtxTransGet(mtx, &pos);
            Hu3DMtxScaleGet(mtx, &scale);
            if (80.0f * lbl_1_bss_64.unk24 > pos.z && lbl_1_bss_14.hitF[i] == 0 && i != 4) {
                Hu3DModelAttrReset(lbl_1_bss_14.hitMdlId[i], HU3D_MOTATTR_PAUSE);
                Hu3DModelPosSetV(lbl_1_bss_14.hitMdlId[i], &pos);
                Hu3DModelScaleSet(lbl_1_bss_14.hitMdlId[i], 1.0f, 1.0f, 1.0f);
                Hu3DModelAttrSet(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[i], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_14.hitMdlId[i], 0.0f);
                lbl_1_bss_14.hitF[i] = 1;
            }
        }
        if (i == 4) {
            if ((lbl_1_bss_A8[0].pos.z < 1700.0f || lbl_1_bss_A8[1].pos.z < 1700.0f) && lbl_1_bss_64.unk40 == 0) {
                lbl_1_bss_64.unk40 = 1;
                if (rand8() % 100 < 40) {
                    Hu3DModelAttrReset(lbl_1_bss_14.meteorMdlId[4], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionSpeedSet(lbl_1_bss_14.meteorMdlId[4], lbl_1_bss_14.speed);
                }
            }
        }
    }
}

void fn_1_C20(s16 layerNo)
{
    s32 i;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;

    for (i = 0; i < 4; i++) {
        char *objName[5] = { "meteo-astreS", "meteo-astreM", "meteo-astreLL", "meteo-astreL", "kuriboo_null" };
        Hu3DModelObjMtxGet(lbl_1_bss_14.meteorMdlId[i], objName[i], mtx);
        Hu3DMtxTransGet(mtx, &pos);
        Hu3DMtxRotGet(mtx, &rot);
        Hu3DMtxScaleGet(mtx, &scale);
        Hu3DModelPosSetV(lbl_1_bss_14.shadowMdlId[i], &pos);
        Hu3DModelRotSetV(lbl_1_bss_14.shadowMdlId[i], &rot);
        Hu3DModelScaleSetV(lbl_1_bss_14.shadowMdlId[i], &scale);
    }
}

void fn_1_D28(void)
{
    s32 i;
    OMOBJ *obj;
    HU3D_MOTIONID motId;
    s32 meteorData[5] = {
        DATANUM(DATA_m651, 0x08), DATANUM(DATA_m651, 0x09), DATANUM(DATA_m651, 0x0A), DATANUM(DATA_m651, 0x0B), DATANUM(DATA_m651, 0x10)
    };
    s32 meteorMotData[5] = {
        DATANUM(DATA_m651, 0x12), DATANUM(DATA_m651, 0x13), DATANUM(DATA_m651, 0x14), DATANUM(DATA_m651, 0x15), DATANUM(DATA_m651, 0x11)
    };

    for (i = 0; i < 5; i++) {
        if (i == 0) {
            lbl_1_bss_14.shadowMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x0E), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_14.shadowMdlId[i] = Hu3DModelLink(lbl_1_bss_14.shadowMdlId[0]);
        }
        Hu3DModelLayerSet(lbl_1_bss_14.shadowMdlId[i], 6);
        Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DLayerHookSet(6, fn_1_C20);
    }
    for (i = 0; i < 5; i++) {
        if (i == 0) {
            lbl_1_bss_14.hitMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            lbl_1_bss_14.hitMdlId[i] = Hu3DModelLink(lbl_1_bss_14.hitMdlId[0]);
        }
        Hu3DModelLayerSet(lbl_1_bss_14.hitMdlId[i], 5);
        Hu3DModelAttrReset(lbl_1_bss_14.hitMdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_14.hitMdlId[i], HU3D_MOTATTR_PAUSE);
        lbl_1_bss_14.hitF[i] = 0;
    }
    lbl_1_bss_14.kuriboMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x0C), HU_MEMNUM_OVL, HEAP_MODEL));
    motId = Hu3DJointMotion(lbl_1_bss_14.kuriboMdlId, HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x0D), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_14.kuriboMdlId, motId);
    Hu3DModelAttrSet(lbl_1_bss_14.kuriboMdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_14.shadowMdlId[4], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_14.meteorMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(meteorData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelLayerSet(lbl_1_bss_14.meteorMdlId[i], 5);
        lbl_1_bss_14.meteorMotId[i] = Hu3DJointMotion(lbl_1_bss_14.meteorMdlId[i], HuDataSelHeapReadNum(meteorMotData[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_14.timer[i] = (rand8() % 4) + 1;
        Hu3DModelAttrReset(lbl_1_bss_14.meteorMdlId[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_14.meteorMdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_14.meteorMdlId[i], lbl_1_bss_14.meteorMotId[i]);
        Hu3DMotionTimeSet(lbl_1_bss_14.meteorMdlId[i], rand8() % 64);
    }
    Hu3DModelAttrSet(lbl_1_bss_14.meteorMdlId[4], HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(lbl_1_bss_14.meteorMdlId[4], HU3D_MOTATTR_LOOP);
    Hu3DModelHookSet(lbl_1_bss_14.meteorMdlId[4], "kuriboo_null", lbl_1_bss_14.kuriboMdlId);
    obj = omAddObjEx(fn_1_A0(), 0x150, 0, 0, 0, fn_1_72C);
    obj->data = &lbl_1_bss_14;
    lbl_1_bss_14.mode = 0;
    lbl_1_bss_14.speed = 1.0f;
}

void fn_1_1220(void)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraPosSet(HU3D_CAM0, 0.0f, 300.0f, 3100.0f, 0.0f, 1.0f, 0.0f, 0.0f, -100.0f, 0.0f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
}

void fn_1_1344(void)
{
    HU3D_LIGHTID lightId;

    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_18DC(OMOBJ *obj);

void fn_1_13D8(void)
{
    s32 unused = 0;
    s32 grpNo;
    s32 i;
    OMOBJ *obj;
    s32 markData[2] = { DATANUM(DATA_m651, 0x16), DATANUM(DATA_m651, 0x18) };
    s32 markMotData[2] = { DATANUM(DATA_m651, 0x17), DATANUM(DATA_m651, 0x19) };

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            fn_1_10C(i);
            lbl_1_bss_A8[grpNo].grpNo = grpNo;
            lbl_1_bss_A8[grpNo].playerNo = i;
            lbl_1_bss_A8[grpNo].charNo = GwPlayerConf[i].charNo;
            lbl_1_bss_A8[grpNo].padNo = GwPlayerConf[i].padNo;
            lbl_1_bss_A8[grpNo].mdlId = CharModelMotListCreate(lbl_1_bss_A8[grpNo].charNo, 1, lbl_1_data_70, lbl_1_bss_A8[grpNo].motId);
            CharMotionSet(lbl_1_bss_A8[grpNo].charNo, lbl_1_bss_A8[grpNo].motId[1]);
            Hu3DModelCameraSet(lbl_1_bss_A8[grpNo].mdlId, HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_A8[grpNo].mdlId, HU3D_MOTATTR_LOOP);
            lbl_1_bss_A8[grpNo].markMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(markData[grpNo], HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_A8[grpNo].markMotId = Hu3DJointMotion(lbl_1_bss_A8[grpNo].markMdlId, HuDataSelHeapReadNum(markMotData[grpNo], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(lbl_1_bss_A8[grpNo].markMdlId, lbl_1_bss_A8[grpNo].markMotId);
            Hu3DModelAttrReset(lbl_1_bss_A8[grpNo].markMdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_A8[grpNo].markMdlId, HU3D_MOTATTR_PAUSE);
            obj = omAddObjEx(fn_1_A0(), 0x190, 0, 0, 0, fn_1_18DC);
            obj->data = &lbl_1_bss_A8[grpNo];
            lbl_1_bss_A8[grpNo].pos.x = -100.0f + 200.0f * grpNo;
            lbl_1_bss_A8[grpNo].pos.y = 0.0f;
            lbl_1_bss_A8[grpNo].pos.z = 2000.0f;
            Hu3DModelPosSetV(lbl_1_bss_A8[grpNo].mdlId, &lbl_1_bss_A8[grpNo].pos);
            lbl_1_bss_A8[grpNo].unk20 = 0;
            lbl_1_bss_A8[grpNo].unk24 = 0;
            lbl_1_bss_A8[grpNo].unk28 = 0;
            lbl_1_bss_A8[grpNo].unk2C = 0;
            lbl_1_bss_A8[grpNo].unk64 = 0.0f;
            lbl_1_bss_A8[grpNo].type = GwPlayerConf[i].type;
            lbl_1_bss_A8[grpNo].comDif = GwPlayerConf[i].comDif;
            lbl_1_bss_A8[grpNo].unk6E = (rand8() % 2) - 1 + lbl_1_data_88[lbl_1_bss_A8[grpNo].comDif];
            lbl_1_bss_A8[grpNo].unk70 = -1;
        }
    }
}

void fn_1_192C(OMOBJ *obj);
void fn_1_2034(OMOBJ *obj);
void fn_1_23D4(OMOBJ *obj);
void fn_1_242C(OMOBJ *obj);
void fn_1_24BC(OMOBJ *obj);
void fn_1_29A4(OMOBJ *obj);
void fn_1_2D8C(OMOBJ *obj);

void fn_1_18EC(OMOBJ *obj);

void fn_1_18DC(OMOBJ *obj)
{
    obj->objFunc = fn_1_18EC;
}

void fn_1_18EC(OMOBJ *obj)
{
    if (MgSeqModeGet() == 5) {
        obj->objFunc = fn_1_192C;
    }
}

void fn_1_192C(OMOBJ *obj)
{
    M651_PLAYER *player;
    s32 jumpF;

    player = obj->data;
    jumpF = 0;
    if (player->type != 0) {
        player->unk6E--;
        if (player->unk6E == 0) {
            player->unk6E = (rand8() % 2) - 1 + lbl_1_data_88[player->comDif];
            jumpF = 1;
        }
    }
    else if (HuPadBtnDown[player->padNo] & PAD_BUTTON_A) {
        jumpF = 1;
    }
    if (jumpF == 1) {
        player->unk2C = 1;
        player->pos.z += 20.0f;
        if (player->pos.z < 1700.0f) {
            player->pos.z += 20.0f;
        }
        player->unk20 += 6;
        if (player->unk20 > 30) {
            player->unk20 = 30;
        }
    }
    if (player->unk20 > 0) {
        player->unk20--;
        Hu3DMotionSpeedSet(player->mdlId, 1.8f);
    }
    else {
        Hu3DMotionSpeedSet(player->mdlId, 1.0f);
    }
    player->pos.z -= lbl_1_data_98;
    if (player->pos.z > 2300.0f) {
        player->pos.z = 2300.0f;
    }
    if (player->pos.z < 1700.0f) {
        if (player->unk70 == -1) {
            player->unk70 = CharFXPlay(player->charNo, 0x245);
        }
        if (player->motId[2] != Hu3DMotionIDGet(player->mdlId) && Hu3DMotionShiftIDGet(player->mdlId) == HU3D_MOTIONID_NONE) {
            Hu3DMotionShiftSet(player->mdlId, player->motId[2], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        if (Hu3DMotionShiftIDGet(player->mdlId) != HU3D_MOTIONID_NONE) {
            player->pos.y -= 2.7f;
            if (player->pos.y < -81.0f) {
                player->pos.y = -81.0f;
            }
        }
    }
    if (player->pos.z > 1700.0f) {
        if (player->motId[1] != Hu3DMotionIDGet(player->mdlId) && Hu3DMotionShiftIDGet(player->mdlId) == HU3D_MOTIONID_NONE) {
            Hu3DMotionShiftSet(player->mdlId, player->motId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        if (Hu3DMotionShiftIDGet(player->mdlId) != HU3D_MOTIONID_NONE) {
            player->pos.y += 2.7f;
            if (player->pos.y > 0.0f) {
                player->pos.y = 0.0f;
            }
        }
    }
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    if (player->pos.z < 1000.0f && player->unk28 != 1) {
        player->unk24 = 1;
    }
    if (player->unk28 == 1) {
        if (player->unk24 == 1) {
            char *hookName[2] = { "P1", "P2" };
            Hu3DModelPosSet(player->mdlId, 0.0f, player->pos.y, 0.0f);
            Hu3DModelHookSet(player->markMdlId, hookName[player->grpNo], player->mdlId);
            Hu3DModelAttrReset(player->markMdlId, HU3D_MOTATTR_PAUSE);
            fn_1_B0(player->playerNo);
            CharFXPlay(player->charNo, 0x240);
            omVibrate(player->playerNo, 20, 20, 0);
        }
        else {
            HuVecF goal = lbl_1_data_9C;
            HuVecF pos = player->pos;
            PSVECSubtract(&goal, &pos, &player->dir);
            lbl_1_bss_10 = PSVECMag(&player->dir) / 120.0f;
            OSReport("winner speed %f\n", lbl_1_bss_10);
            PSVECNormalize(&player->dir, &player->dir);
            Hu3DMotionSpeedSet(player->mdlId, 0.8f);
            Hu3DMotionShiftSet(player->mdlId, player->motId[1], 0.0f, 60.0f, HU3D_MOTATTR_LOOP);
        }
        obj->objFunc = fn_1_2034;
    }
}

void fn_1_1E60(void)
{
    s32 winNo;

    if (lbl_1_bss_A8[0].unk28 == 1 || lbl_1_bss_A8[1].unk28 == 1) {
        return;
    }
    if (lbl_1_bss_A8[0].unk24 != 0 || lbl_1_bss_A8[1].unk24 != 0) {
        OSReport("finish.\n");
        lbl_1_bss_14.mode = 1;
        if (lbl_1_bss_A8[0].unk24 == 1 && lbl_1_bss_A8[1].unk24 == 1) {
            if (lbl_1_bss_A8[0].unk2C == 0 && lbl_1_bss_A8[1].unk2C == 0) {
                lbl_1_bss_A8[0].unk24 = 1;
                lbl_1_bss_A8[1].unk24 = 1;
                OSReport("draw.\n");
            }
            else {
                winNo = rand8() % 2;
                lbl_1_bss_A8[winNo].unk24 = 1;
                lbl_1_bss_A8[1 - winNo].unk24 = 0;
                OSReport("random.\n");
            }
        }
        OSReport("%d ( %d ) : %d ( %d )\n", lbl_1_bss_A8[0].grpNo, lbl_1_bss_A8[0].unk2C, lbl_1_bss_A8[1].grpNo, lbl_1_bss_A8[1].unk2C);
        lbl_1_bss_A8[0].unk28 = 1;
        lbl_1_bss_A8[1].unk28 = 1;
    }
}

void fn_1_2034(OMOBJ *obj)
{
    M651_PLAYER *player;

    player = obj->data;
    if (player->unk24 == 1) {
        if (player->pos.z > 0.0f) {
            char *hookName[2] = { "P1", "P2" };
            Hu3DModelObjPosGet(player->markMdlId, hookName[player->grpNo], &player->pos);
        }
        else {
            lbl_1_bss_64.unkC = 1;
            lbl_1_bss_64.unk14 = 0;
            lbl_1_bss_64.unk10 = lbl_1_bss_64.unk24 / 120.0f;
            OSReport("void : %f\n", lbl_1_bss_64.unk10);
            Hu3DModelAttrSet(player->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelHookReset(player->markMdlId);
            obj->objFunc = fn_1_242C;
            HuAudFXFadeOut(lbl_1_data_AC, 500);
            HuAudFXPlay(0x80A);
        }
    }
    else {
        HuVecF goal = lbl_1_data_9C;
        HuVecF pos = player->pos;
        PSVECSubtract(&goal, &pos, &player->dir);
        if (player->pos.x != lbl_1_data_9C.x || player->pos.y != lbl_1_data_9C.y || player->pos.z != lbl_1_data_9C.z) {
            PSVECNormalize(&player->dir, &player->dir);
        }
        player->pos.x += lbl_1_bss_10 * player->dir.x;
        player->pos.y += lbl_1_bss_10 * player->dir.y;
        player->pos.z += lbl_1_bss_10 * player->dir.z;
        if (player->pos.x < 1.0f + lbl_1_data_9C.x && player->pos.x > lbl_1_data_9C.x - 1.0f) {
            player->pos.x = lbl_1_data_9C.x;
        }
        if (player->pos.y < 1.0f + lbl_1_data_9C.y && player->pos.y > lbl_1_data_9C.y - 1.0f) {
            player->pos.y = lbl_1_data_9C.y;
        }
        if (player->pos.z < 1.0f + lbl_1_data_9C.z && player->pos.z > lbl_1_data_9C.z - 1.0f) {
            player->pos.z = lbl_1_data_9C.z;
        }
        Hu3DModelPosSetV(player->mdlId, &player->pos);
        if (MgSeqModeGet() == 6) {
            Hu3DMotionShiftSet(player->mdlId, player->motId[0], 0.0f, 40.0f, HU3D_MOTATTR_LOOP);
            obj->objFunc = fn_1_23D4;
        }
    }
}

void fn_1_23D4(OMOBJ *obj)
{
    M651_PLAYER *player;

    player = obj->data;
    if (Hu3DMotionEndCheck(player->mdlId)) {
        Hu3DMotionTimeSet(player->mdlId, 35.0f);
    }
}

void fn_1_242C(OMOBJ *obj)
{
    M651_PLAYER *player;

    player = obj->data;
    if (MgSeqModeGet() == 7 && player->unk24 == 1) {
        Hu3DMotionSet(player->mdlId, player->motId[4]);
        Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(player->mdlId, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(player->charNo, FALSE);
        obj->objFunc = fn_1_24BC;
    }
}

void fn_1_24BC(OMOBJ *obj)
{
    M651_PLAYER *player;

    player = obj->data;
    player->unk4C.x += 12.0f * player->dir.x;
    player->unk4C.y += 12.0f * player->dir.y;
    player->unk4C.z += 12.0f * player->dir.z;
    Hu3DModelPosSet(player->mdlId, player->unk4C.x, player->unk4C.y, player->unk4C.z);
    Hu3DModelRotSet(player->mdlId, 90.0f, 0.0f, player->unk64);
    Hu3DModelAttrReset(player->mdlId, HU3D_ATTR_DISPOFF);
    OSReport("pos : %f, %f, %f\n", player->dir.x, player->dir.y, player->dir.z);
}

void fn_1_25B0(void)
{
    OMOBJ *obj;

    lbl_1_bss_64.skyMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x00), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_64.skyMdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_64.farMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x02), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_64.farMdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_64.cloudMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x01), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_64.cloudMdlId, HU3D_MOTATTR_SHAPE_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_64.cloudMdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_64.kuriboMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x04), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_64.kuriboMdlId, HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(lbl_1_bss_64.kuriboMdlId, 2.0f);
    lbl_1_bss_64.bgMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x03), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrReset(lbl_1_bss_64.bgMdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_64.unk30 = 0.0f;
    lbl_1_bss_64.cliffMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x05), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_64.unk38 = 1.0f;
    Hu3DModelAttrSet(lbl_1_bss_64.cliffMdlId, HU3D_MOTATTR_LOOP);
    lbl_1_bss_64.unk3C = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_64.unk3E = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m651, 0x07), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_64.unk3C, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_64.unk3E, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_64.unk3E, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(lbl_1_bss_64.bgMdlId, 0);
    Hu3DModelLayerSet(lbl_1_bss_64.skyMdlId, 1);
    Hu3DModelLayerSet(lbl_1_bss_64.farMdlId, 2);
    Hu3DModelLayerSet(lbl_1_bss_64.cloudMdlId, 3);
    Hu3DModelLayerSet(lbl_1_bss_64.cliffMdlId, 4);
    Hu3DModelLayerSet(lbl_1_bss_64.unk3C, 4);
    Hu3DModelLayerSet(lbl_1_bss_64.unk3E, 4);
    obj = omAddObjEx(fn_1_A0(), 0x150, 0, 0, 0, fn_1_29A4);
    obj->data = &lbl_1_bss_64;
    lbl_1_bss_64.unk14 = 0;
    lbl_1_bss_64.unk18 = 0.0f;
    lbl_1_bss_64.unk1C = 0.0f;
    lbl_1_bss_64.unk20 = 0.0f;
    lbl_1_bss_64.unk24 = 0.0f;
    lbl_1_bss_64.unk28 = 0.0f;
    lbl_1_bss_64.unk2C = 1.0f;
    lbl_1_bss_64.unkC = 0;
    lbl_1_bss_64.unk40 = 0;
}

void fn_1_29A4(OMOBJ *obj)
{
    M651_STAGE *stage;

    stage = obj->data;
    if (lbl_1_bss_64.unk14 == 55) {
        HuAudFXPlay(0x805);
        HuAudFXPlay(0x806);
        lbl_1_data_AC = HuAudFXPlay(0x807);
        HuAudFXPitchSet(lbl_1_data_AC, lbl_1_data_B0);
    }
    lbl_1_bss_64.unk14++;
    if (lbl_1_bss_64.unk14 >= 80 && lbl_1_bss_64.unk14 < 200) {
        lbl_1_bss_64.unk1C += 0.00833;
        if (lbl_1_bss_64.unk1C > 1.0f) {
            lbl_1_bss_64.unk1C = 1.0f;
        }
    }
    lbl_1_bss_64.unk18 += 1.0f;
    Hu3DModelScaleSet(lbl_1_bss_64.skyMdlId, lbl_1_bss_64.unk1C, lbl_1_bss_64.unk1C, lbl_1_bss_64.unk1C);
    Hu3DModelRotSet(lbl_1_bss_64.skyMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk18);
    if (lbl_1_bss_64.unk14 < 120) {
        lbl_1_bss_64.unk24 += 0.00833;
        lbl_1_bss_64.unk28 += 0.00833;
        if (lbl_1_bss_64.unk24 > 1.0f) {
            lbl_1_bss_64.unk24 = 1.0f;
        }
        if (lbl_1_bss_64.unk28 > 1.0f) {
            lbl_1_bss_64.unk28 = 1.0f;
        }
    }
    lbl_1_bss_64.unk20 += 2.0f;
    Hu3DModelScaleSet(lbl_1_bss_64.cloudMdlId, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24);
    Hu3DModelRotSet(lbl_1_bss_64.cloudMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk20);
    Hu3DModelScaleSet(lbl_1_bss_64.farMdlId, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24);
    Hu3DModelRotSet(lbl_1_bss_64.farMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk20);
    if (Hu3DMotionEndCheck(lbl_1_bss_64.bgMdlId) == TRUE) {
        lbl_1_bss_64.unk2C -= 2.0f;
        Hu3DModelRotSet(lbl_1_bss_64.bgMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk2C);
    }
    if (MgSeqModeGet() == 5) {
        obj->objFunc = fn_1_2D8C;
    }
}

void fn_1_2D8C(OMOBJ *obj)
{
    M651_STAGE *stage;

    stage = obj->data;
    if (lbl_1_bss_64.unkC == 1) {
        Hu3DModelAttrSet(lbl_1_bss_64.bgMdlId, HU3D_MOTATTR_SHAPE_REV);
        lbl_1_bss_64.unk14++;
        lbl_1_bss_64.unk1C -= 0.00833;
        if (lbl_1_bss_64.unk1C < 0.0f) {
            lbl_1_bss_64.unk1C = 0.0f;
        }
        lbl_1_bss_64.unk24 -= lbl_1_bss_64.unk10;
        lbl_1_bss_64.unk28 -= lbl_1_bss_64.unk10;
        if (lbl_1_bss_64.unk24 < 0.0f) {
            lbl_1_bss_64.unk24 = 0.0f;
        }
        if (lbl_1_bss_64.unk28 < 0.0f) {
            lbl_1_bss_64.unk28 = 0.0f;
        }
        if (lbl_1_bss_64.unk24 < 0.2f) {
            Hu3DModelAttrReset(lbl_1_bss_64.kuriboMdlId, HU3D_MOTATTR_PAUSE);
        }
        if (90.0f == lbl_1_bss_64.unk14) {
            HuAudFXPlay(0x80B);
        }
        if (lbl_1_bss_64.unk14 > 120.0f) {
            fn_1_190();
            obj->objFunc = NULL;
        }
    }
    else {
        lbl_1_bss_64.unk24 += 0.004f;
        if (lbl_1_bss_64.unk24 > 3.0f) {
            lbl_1_bss_64.unk24 = 3.0f;
        }
        lbl_1_bss_64.unk28 += 0.004f;
        if (lbl_1_bss_64.unk28 > 1.5f) {
            lbl_1_bss_64.unk28 = 1.5f;
        }
        Hu3DMotionSpeedSet(lbl_1_bss_64.skyMdlId, lbl_1_data_A8);
        lbl_1_data_A8 += 0.05f;
        if (lbl_1_data_A8 > 4.0f) {
            lbl_1_data_A8 = 4.0f;
        }
        {
            float seTime[6] = { 405, 426, 494, 540, 590, 630 };
            s16 pan[6] = { 32, 32, 96, 32, 32, 96 };
            s32 i = 0;
            float time = Hu3DMotionTimeGet(lbl_1_bss_64.cliffMdlId);
            for (i = 0; i < 6; i++) {
                if (time == seTime[i]) {
                    HuAudFXPlayPan(0x80C, pan[i]);
                }
            }
        }
        {
            float seTime[19] = { 386, 490, 580, 666, 737, 760, 830, 870, 900, 932, 955, 1000, 1024, 1064, 1096, 1130, 1150, 1170, 1180 };
            s32 i = 0;
            float time = Hu3DMotionTimeGet(lbl_1_bss_64.cloudMdlId);
            for (i = 0; i < 19; i++) {
                if (time == seTime[i]) {
                    HuAudFXPlay(0x808);
                }
            }
        }
    }
    if (lbl_1_data_B0 != 0) {
        lbl_1_data_B0 += 10;
        if (lbl_1_data_B0 > 0) {
            lbl_1_data_B0 = 0;
        }
        HuAudFXPitchSet(lbl_1_data_AC, lbl_1_data_B0);
    }
    lbl_1_bss_64.unk18 += 1.0f + lbl_1_bss_64.unk30;
    Hu3DModelScaleSet(lbl_1_bss_64.skyMdlId, lbl_1_bss_64.unk1C, lbl_1_bss_64.unk1C, lbl_1_bss_64.unk1C);
    Hu3DModelRotSet(lbl_1_bss_64.skyMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk18);
    lbl_1_bss_64.unk20 += 2.0f + lbl_1_bss_64.unk30;
    Hu3DModelScaleSet(lbl_1_bss_64.cloudMdlId, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24, lbl_1_bss_64.unk24);
    Hu3DModelRotSet(lbl_1_bss_64.cloudMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk20);
    Hu3DModelScaleSet(lbl_1_bss_64.farMdlId, lbl_1_bss_64.unk28, lbl_1_bss_64.unk28, lbl_1_bss_64.unk28);
    Hu3DModelRotSet(lbl_1_bss_64.farMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk20);
    lbl_1_bss_64.unk2C -= 2.0f + lbl_1_bss_64.unk30;
    Hu3DModelRotSet(lbl_1_bss_64.bgMdlId, 0.0f, 0.0f, lbl_1_bss_64.unk2C);
    if (lbl_1_bss_A8[0].pos.z < 1700.0f || lbl_1_bss_A8[1].pos.z < 1700.0f) {
        Hu3DModelAttrReset(lbl_1_bss_64.unk3E, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_64.unk3E, HU3D_MOTATTR_LOOP);
    }
    else {
        Hu3DModelAttrReset(lbl_1_bss_64.unk3E, HU3D_MOTATTR_LOOP);
    }
    if (lbl_1_bss_A8[0].unk24 == 1 || lbl_1_bss_A8[1].unk24 == 1) {
        Hu3DModelAttrReset(lbl_1_bss_64.unk3E, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(lbl_1_bss_64.unk3C, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_64.cliffMdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_35D8(OMOBJ *obj)
{
    M651_PLAYER *player;

    player = obj->data;
}

void fn_1_35EC(M651_PLAYER *player, float startY, float endY, float startX, float endX)
{
    player->startPos.x = startX;
    player->startPos.y = startY;
    player->startPos.z = 1000.0f;
    player->endPos.x = endX;
    player->endPos.y = endY;
    player->endPos.z = 1000.0f;
    player->unk4C = player->startPos;
    PSVECSubtract(&player->endPos, &player->startPos, &player->dir);
    PSVECNormalize(&player->dir, &player->dir);
    Hu3DModelAttrReset(player->mdlId, HU3D_MOTATTR_LOOP);
    CharMotionSet(player->charNo, player->motId[0]);
    if (startX < endX) {
        player->unk64 = -90.0f;
    }
    else {
        player->unk64 = 90.0f;
    }
}

void fn_1_36F8(void)
{
    if (lbl_1_bss_A8[0].unk24 == 1 && lbl_1_bss_A8[1].unk24 == 1) {
        s32 no = rand8() % 2;
        s32 side = rand8() % 2;
        float posY[2] = { 250.0f, -250.0f };
        fn_1_35EC(&lbl_1_bss_A8[no], posY[side], posY[1 - side], -1600.0f, 1600.0f);
        fn_1_35EC(&lbl_1_bss_A8[1 - no], posY[side], posY[1 - side], 1600.0f, -1600.0f);
    }
    else {
        s32 winNo = (lbl_1_bss_A8[0].unk24 == 1) ? 1 : 0;
        HU3D_MODELID mdlId = lbl_1_bss_A8[winNo].mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(lbl_1_bss_A8[winNo].charNo, lbl_1_bss_A8[winNo].motId[3], 0.0f, 15.0f, 0);
        {
            s32 sideX = rand8() % 2;
            s32 sideY = rand8() % 2;
            float posY[2] = { 250.0f, -250.0f };
            float posX[2] = { -1600.0f, 1600.0f };
            fn_1_35EC(&lbl_1_bss_A8[1 - winNo], posY[sideY], posY[1 - sideY], posX[sideX], posX[1 - sideX]);
        }
    }
}

void fn_1_3F30(void)
{
    fn_1_1344();
    fn_1_1220();
    fn_1_13D8();
    fn_1_25B0();
    fn_1_D28();
}
