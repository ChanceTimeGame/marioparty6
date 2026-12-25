/* @@HEAD@@ */
/* called without a prototype in this file */
#define Hu3D3Dto2D Hu3D3Dto2D_proto
#include "REL/m632dll/m632.h"
#include "humath.h"
#include "math.h"
#undef Hu3D3Dto2D
void Hu3D3Dto2D();

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

M632_WORK lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_21C,
    fn_1_5A8,
    fn_1_173C,
    fn_1_17C0,
    fn_1_2368,
    fn_1_2574,
    fn_1_2E04,
    fn_1_2F88,
    fn_1_2F8C,
};

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

s32 fn_1_A0(s32 streamNo, s32 bgmNo)
{
    s32 result = streamNo;
    if (result == -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & GAMEMES_STAT_FXPLAY)) {
        result = HuAudBGMPlay(bgmNo);
    }
    return result;
}

void fn_1_104(s32 streamNo)
{
    if (streamNo != -1) {
        HuAudSStreamFadeOut(streamNo, 100);
    }
}

void fn_1_140(s32 playerNo, s32 camNo)
{
    s32 pan;
    HuVecF pos;
    HuVecF pos2D;

    pos = lbl_1_bss_0.player[playerNo]->actor->pos;
    Hu3D3Dto2D(&pos, (s16)camNo, &pos2D);
    pan = pos2D.x;
    pan /= 5;
    if (pan < 32) {
        pan = 32;
    } else if (pan > 96) {
        pan = 96;
    }
    CharModelVoicePanSet(lbl_1_bss_0.charNo[playerNo], pan);
}

void fn_1_21C(s16 mode, s16 frameNo)
{
    MgActorExec();
    MgSeqModeNext();
}

void fn_1_240(OMOBJ *obj)
{
    MGPLAYER *player;
    s32 no;
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;
    HuVecF hookPos;

    player = (MGPLAYER *)obj->work[0];
    no = obj->work[1];
    Hu3DModelObjMtxGet(lbl_1_bss_0.unk024[no], lbl_1_data_108[no], mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DMtxScaleGet(mtx, &scale);
    Hu3DModelPosSetV(player->actor->mdlId, &pos);
    Hu3DModelRotSetV(player->actor->mdlId, &rot);
    Hu3DModelScaleSetV(player->actor->mdlId, &scale);
    Hu3DModelObjMtxGet(lbl_1_bss_0.unk024[no], lbl_1_data_108[no], mtx);
    Hu3DMtxTransGet(mtx, &hookPos);
    if (hookPos.y >= 2.0f) {
        CharModelVoiceFlagSet(lbl_1_bss_0.player[no]->charNo, FALSE);
    }
    if (Hu3DMotionEndCheck(lbl_1_bss_0.unk024[no])) {
        Hu3DModelAttrSet(player->actor->mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_0.unk1F0 &= ~(s32)(1 << no);
        obj->objFunc = NULL;
    }
}

void fn_1_3E0(OMOBJ *obj)
{
    MGPLAYER *player;
    HU3D_MODELID mdlId;
    s32 no;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    player = (MGPLAYER *)obj->work[0];
    no = obj->work[1];
    Hu3DModelObjPosGet(lbl_1_bss_0.unk024[no], lbl_1_data_108[no], &pos);
    Hu3DModelPosSetV(player->actor->mdlId, &pos);
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    target = pos;
    pos.y = -2600.0f;
    target.y = 100.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
    if (Hu3DMotionEndCheck(lbl_1_bss_0.unk024[no])) {
        mdlId = player->actor->mdlId;
        Hu3DMotionOverlayReset(mdlId);
        Hu3DMotionSet(mdlId, player->omObj->mtnId[12]);
        Hu3DMotionTimeSet(mdlId, 39.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DSubMotionSet(mdlId, player->omObj->mtnId[14], 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_SHIFT_PAUSE);
        lbl_1_bss_0.unk1F0 &= ~(s32)(1 << no);
        obj->objFunc = NULL;
    }
}

void fn_1_5A8(s16 mode, s16 frameNo)
{
    float t;
    float vpW;
    float vpX1;
    float vpX2;
    float scissorX;
    s32 i;
    MGPLAYER *player;
    s32 n;
    s32 seId;
    s32 doneF;
    OMOBJ *obj;
    OMOBJ *obj2;
    s32 charNo;
    char *hookName;
    s32 seNo;

    if (frameNo == 0) {
        MgSeqModeChangeOff();
        Hu3DCameraMotionStart(lbl_1_bss_0.unk016[0], 1);
        n = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            MgPlayerDespawn(player);
            Hu3DMotionTimeSet(lbl_1_bss_0.unk024[i], 0.0f);
            if (lbl_1_bss_0.unk0F4[i] == 0) {
                CharMotionSet(player->charNo, player->omObj->mtnId[1]);
                Hu3DMotionOverlaySet(player->actor->mdlId, player->omObj->mtnId[13]);
                Hu3DModelAttrSet(player->actor->mdlId, HU3D_MOTATTR_OVL_LOOP);
                hookName = CharModelItemHookGet(player->charNo, 2, 0);
                Hu3DModelHookSet(player->actor->mdlId, hookName, lbl_1_bss_0.unk0C0);
                obj = omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, 0, fn_1_3E0);
                obj->work[0] = (u32)player;
                obj->work[1] = 0;
            } else {
                CharMotionSet(player->charNo, player->omObj->mtnId[5]);
                obj2 = omAddObjEx(lbl_1_bss_0.objman, 0x7FDA, 0, 0, 0, fn_1_240);
                obj2->work[0] = (u32)player;
                obj2->work[1] = n + 1;
                n++;
            }
            Hu3DModelCameraSet(player->actor->mdlId, 1);
        }
        lbl_1_bss_0.unk1F0 = 0xF;
        lbl_1_bss_0.mode = 1;
        lbl_1_bss_0.time = 0;
    }
    switch (lbl_1_bss_0.mode) {
        case 1:
            doneF = TRUE;
            for (i = 0; i < 4; i++) {
                doneF = lbl_1_bss_0.unk1F0 == 0;
            }
            if (lbl_1_bss_0.time == 98) {
                seNo = HuAudFXPlay(0x738);
            }
            if (lbl_1_bss_0.time == 20) {
                unsigned int seTbl[GW_CHARA_MAX] = {
                    MSM_SE_CHAR_MARIO, MSM_SE_CHAR_LUIGI, MSM_SE_CHAR_PEACH, MSM_SE_CHAR_YOSHI, MSM_SE_CHAR_WARIO,
                    MSM_SE_CHAR_DAISY, MSM_SE_CHAR_WALUIGI, MSM_SE_CHAR_KINOPIO, MSM_SE_CHAR_TERESA, MSM_SE_CHAR_MINIKOOPAR,
                    MSM_SE_CHAR_KINOPIKO, MSM_SE_CHAR_MINIKOOPAR, MSM_SE_CHAR_MINIKOOPAG, MSM_SE_CHAR_MINIKOOPAB
                };
                unsigned int voiceTbl[GW_CHARA_MAX] = {
                    MSM_SE_CHARVOICE_MARIO, MSM_SE_CHARVOICE_LUIGI, MSM_SE_CHARVOICE_PEACH, MSM_SE_CHARVOICE_YOSHI, MSM_SE_CHARVOICE_WARIO,
                    MSM_SE_CHARVOICE_DAISY, MSM_SE_CHARVOICE_WALUIGI, MSM_SE_CHARVOICE_KINOPIO, MSM_SE_CHARVOICE_TERESA, MSM_SE_CHARVOICE_MINIKOOPAR,
                    MSM_SE_CHARVOICE_KINOPIKO, MSM_SE_CHARVOICE_MINIKOOPAR, MSM_SE_CHARVOICE_MINIKOOPAG, MSM_SE_CHARVOICE_MINIKOOPAB
                };
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        charNo = lbl_1_bss_0.charNo[i];
                        seId = MSM_SE_CHARVOICE_MARIO + 8;
                        if (seId < MSM_SE_CHARVOICE_MARIO) {
                            seId -= MSM_SE_CHAR_MARIO;
                            seId += seTbl[charNo];
                        } else {
                            seId -= MSM_SE_CHARVOICE_MARIO;
                            seId += voiceTbl[charNo];
                        }
                        seNo = HuAudFXPlay(seId);
                    }
                }
            }
            if (lbl_1_bss_0.time == 112) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        CharFXPlay(lbl_1_bss_0.charNo[i], 0x240);
                    }
                }
            }
            if (doneF) {
                Hu3DCameraMotionStart(lbl_1_bss_0.unk016[2], 2);
                Hu3DModelAttrReset(lbl_1_bss_0.unk02E[1], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_0.unk02E[2], HU3D_ATTR_DISPOFF);
                n = 0;
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_0.player[i];
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        MgActorPosSet((MGACTOR *)lbl_1_bss_0.player[i], &lbl_1_bss_0.unk1A0[n]);
                        MgActorPosSetRaw((MGACTOR *)lbl_1_bss_0.player[i], &lbl_1_bss_0.unk1A0[n]);
                        Hu3DModelPosSetV(player->actor->mdlId, &lbl_1_bss_0.unk1A0[n]);
                        {
                            Mtx mtx;
                            HuVecF farPos = { 100000.0f, 0.0f, 0.0f };
                            HuVecF rot = { 0.0f, 0.0f, 0.0f };
                            HuVecF scale = { 1.0f, 1.0f, 1.0f };
                            PSMTXIdentity(mtx);
                            Hu3DModelMtxSet(player->actor->mdlId, &mtx);
                            Hu3DModelRotSetV(player->actor->mdlId, &rot);
                            Hu3DModelScaleSetV(player->actor->mdlId, &scale);
                        }
                        Hu3DModelAttrReset(player->actor->mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DModelShadowReset(lbl_1_bss_0.player[i]->actor->mdlId);
                        Hu3DModelCameraSet(player->actor->mdlId, 2);
                        player->camBit = 2;
                        n++;
                    }
                }
                lbl_1_bss_0.mode = 2;
                lbl_1_bss_0.time = 0;
            } else {
                lbl_1_bss_0.time++;
            }
            break;
        case 2: {
            HuVecF camPos;
            HuVecF up;
            HuVecF target;

            t = lbl_1_bss_0.time / 60.0f;
            scissorX = 640.0f + (-430.0f * t);
            vpW = 640.0f * t;
            vpX1 = (640.0f + (-414.0f * t)) / 2.0f - 320.0f;
            vpX2 = 640.0f - ((3.0f * vpW) / 4.0f) - 8.0f * t;
            camPos.x = camPos.z = 0.0f;
            up.x = up.y = 0.0f;
            up.z = 1.0f;
            target.x = target.z = 0.0f;
            target.y = 100.0f;
            camPos.y = -2600.0f + (1600.0f * lbl_1_bss_0.time) / 60.0f;
            Hu3DShadowMultiPosSet(&camPos, &up, &target, 1);
            Hu3DCameraViewportSet(1, vpX1, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            if (scissorX > 2.0f) {
                Hu3DCameraScissorSet(1, 0, 0, (u32)scissorX - 2, 480);
            } else {
                Hu3DCameraScissorSet(1, 0, 0, 0, 480);
            }
            if (lbl_1_bss_0.time >= 1) {
                Hu3DCameraViewportSet(2, vpX2, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
                if (scissorX > 2.0f) {
                    Hu3DCameraScissorSet(2, (u32)scissorX + 2, 0, 638 - (u32)scissorX, 480);
                } else {
                    Hu3DCameraScissorSet(2, 0, 0, 0, 480);
                }
            }
            lbl_1_bss_0.time++;
            if (lbl_1_bss_0.time >= 60) {
                n = 0;
                for (i = 0; i < 4; i++) {
                    player = lbl_1_bss_0.player[i];
                    Hu3DModelHookReset(lbl_1_bss_0.unk024[i]);
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        CharModelVoiceFlagSet(lbl_1_bss_0.player[i]->charNo, TRUE);
                        MgActorPosSet((MGACTOR *)lbl_1_bss_0.player[i], &lbl_1_bss_0.unk1A0[n]);
                        MgActorPosSetRaw((MGACTOR *)lbl_1_bss_0.player[i], &lbl_1_bss_0.unk1A0[n]);
                        Hu3DModelPosSetV(player->actor->mdlId, &lbl_1_bss_0.unk1A0[n]);
                        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 0.0f, 0.0f, HU3D_MOTATTR_NONE);
                        Hu3DModelShadowSet(lbl_1_bss_0.player[i]->actor->mdlId);
                        n++;
                    }
                }
                lbl_1_bss_0.unk1F0 = 0xF;
                lbl_1_bss_0.mode = 3;
                lbl_1_bss_0.time = 0;
            }
            break;
        }
        case 3: {
            HuVecF pos;

            doneF = TRUE;
            if (lbl_1_bss_0.time == 30) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        CharModelVoiceFlagSet(lbl_1_bss_0.charNo[i], FALSE);
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk0F4[i] == 1) {
                    player = lbl_1_bss_0.player[i];
                    Hu3DModelPosGet(player->actor->mdlId, &pos);
                    pos.y -= 46.0f;
                    if (pos.y <= 0.0f) {
                        pos.y = 0.0f;
                    }
                    MgActorPosSet((MGACTOR *)player, &pos);
                    Hu3DModelPosSetV(player->actor->mdlId, &pos);
                    if (pos.y <= 0.0f) {
                        if (lbl_1_bss_0.unk1F0 & (1 << i)) {
                            lbl_1_bss_0.unk1F0 &= ~(s32)(1 << i);
                            CharModelLandDustCreate(lbl_1_bss_0.charNo[i], &pos);
                            CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 0.0f, 6.0f, HU3D_MOTATTR_LOOP);
                        }
                    } else {
                        doneF = FALSE;
                    }
                }
            }
            if (doneF) {
                lbl_1_bss_0.unk1F0 = 0;
                for (i = 0; i < 4; i++) {
                    omVibrate(i, 20, 4, 4);
                    if (lbl_1_bss_0.unk0F4[i] == 1) {
                        lbl_1_bss_0.unk1F0 |= (1 << i);
                        CharModelVoiceFlagSet(lbl_1_bss_0.charNo[i], TRUE);
                    }
                }
                lbl_1_bss_0.mode = 4;
                lbl_1_bss_0.time = 0;
            } else {
                lbl_1_bss_0.time++;
            }
            break;
        }
        case 4:
            if (lbl_1_bss_0.time == 60) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_0.unk1F0 & (1 << i)) {
                        player = lbl_1_bss_0.player[i];
                        CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 6.0f, HU3D_MOTATTR_LOOP);
                    }
                }
                MgSeqModeChangeOn();
                lbl_1_bss_0.mode = 5;
                lbl_1_bss_0.time = 0;
            } else {
                lbl_1_bss_0.time++;
            }
            break;
    }
    MgActorExec();
    for (i = 0; i < 4; i++) {
        switch (lbl_1_bss_0.mode) {
            case 2:
            case 3:
            case 4:
                if (lbl_1_bss_0.unk0F4[i] == 0) {
                    fn_1_140(i, 1);
                } else {
                    fn_1_140(i, 2);
                }
                break;
            default:
                fn_1_140(i, 1);
                break;
        }
    }
}

void fn_1_173C(s16 mode, s16 frameNo)
{
    lbl_1_bss_0.streamNo = fn_1_A0(lbl_1_bss_0.streamNo, 0x49);
    MgActorExec();
}

void fn_1_17C0(s16 mode, s16 frameNo)
{
    float angle;
    float maxTime;
    float rate;
    float maxMag;
    float rotYTarget;
    s32 i;
    s32 pan;
    s32 pan2;
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    MGPLAYER *lastPlayer;
    HU3D_MODELID mdlId;
    MGACTOR *actor;
    s32 seNo;
    s32 seNo2;
    HuVecF playerPos;
    HuVecF rot;
    HuVecF maxRot;
    HuVecF center;
    HuVecF pos;
    HuVecF pos2D;
    HuVecF pos2;
    HuVecF pos2D2;
    float rotY;

    if (frameNo == 0) {
        lbl_1_bss_0.unk1F0 = 0xF;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_0.player[i];
            Hu3DModelPosGet(player->actor->mdlId, &playerPos);
            player = lbl_1_bss_0.player[i];
            if (lbl_1_bss_0.unk0F4[i] == 1) {
                MgPlayerSpawn(player, &playerPos);
            } else {
                lbl_1_bss_0.unk1F0 &= ~(s32)(1 << i);
            }
            CharModelVoiceFlagSet(player->charNo, TRUE);
        }
        lbl_1_bss_0.unk1DC.x = 0.0f;
        lbl_1_bss_0.unk1DC.y = 0.0f;
        lbl_1_bss_0.unk1DC.z = 0.0f;
        MgTimerParamSet(lbl_1_bss_0.timer, 1800, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_0.timer, 1);
        MgTimerRecordDispOn(lbl_1_bss_0.timer);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.unk0F4[i] == 0) {
            if (GwPlayerConf[i].type == 1) {
                stkX = lbl_1_bss_0.unk194;
                stkY = lbl_1_bss_0.unk198;
            } else {
                stkX = HuPadStkX[lbl_1_bss_0.padNo[i]] / 2;
                stkY = HuPadStkY[lbl_1_bss_0.padNo[i]] / 2;
            }
            lastPlayer = lbl_1_bss_0.player[i];
            stkX -= stkX / 3;
            stkY -= stkY / 3;
            lbl_1_bss_0.unk1D0.x = -stkY;
            lbl_1_bss_0.unk1D0.z = -stkX;
        }
    }
    lbl_1_bss_0.unk1DC.x += (lbl_1_bss_0.unk1D0.x - lbl_1_bss_0.unk1DC.x) / 30.0f;
    lbl_1_bss_0.unk1DC.z += (lbl_1_bss_0.unk1D0.z - lbl_1_bss_0.unk1DC.z) / 30.0f;
    Hu3DModelRotSet(lbl_1_bss_0.unk03C[0], lbl_1_bss_0.unk1DC.x, 0.0f, lbl_1_bss_0.unk1DC.z);
    Hu3DModelRotSet(lbl_1_bss_0.unk02E[1], lbl_1_bss_0.unk1DC.x, 0.0f, lbl_1_bss_0.unk1DC.z);
    angle = 360.0 - (180.0 + HuAtan(lbl_1_bss_0.unk1DC.z, -lbl_1_bss_0.unk1DC.x));
    mdlId = lastPlayer->actor->mdlId;
    rot = lbl_1_bss_0.unk1DC;
    maxTime = 80.0f;
    maxRot.x = 13.0f;
    maxRot.y = 0.0f;
    maxRot.z = 13.0f;
    maxMag = VECMag(&maxRot);
    rate = VECMag(&rot) / maxMag;
    Hu3DMotionShiftTimeSet(mdlId, (maxTime * angle) / 360.0f);
    Hu3DSubMotionTimeSet(mdlId, rate);
    for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
        actor = lbl_1_bss_0.unk054[i];
        rotYTarget = lbl_1_bss_0.unk098[i];
        MgActorRotYGet(actor, &rotY);
        MgActorRotYSet(actor, rotY + (rotYTarget - rotY) / 10.0f);
    }
    fn_1_535C();
    MgActorExec();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.unk0F4[i] == 0) {
            fn_1_140(i, 1);
        } else {
            fn_1_140(i, 2);
        }
    }
    fn_1_2F90();
    if (lbl_1_bss_0.unk3F8 == 0 && lbl_1_bss_0.unk3FC == 1 && lbl_1_bss_0.unk400 >= 30) {
        center.x = center.y = center.z = 0.0f;
        for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
            pos = lbl_1_bss_0.unk054[i]->pos;
            center.x += pos.x;
            center.y += pos.y;
            center.z += pos.z;
        }
        center.x /= lbl_1_bss_0.unk07C;
        center.y /= lbl_1_bss_0.unk07C;
        center.z /= lbl_1_bss_0.unk07C;
        seNo = HuAudFXPlay(0x736);
        Hu3D3Dto2D(&center, 2, &pos2D);
        pan = pos2D.x;
        pan /= 5;
        if (pan < 32) {
            pan = 32;
        } else if (pan > 96) {
            pan = 96;
        }
        HuAudFXPanning(seNo, pan);
        lbl_1_bss_0.unk400 = 0;
    }
    lbl_1_bss_0.unk3F8 = lbl_1_bss_0.unk3FC;
    lbl_1_bss_0.unk3FC = 0;
    lbl_1_bss_0.unk400++;
    for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
        if (lbl_1_bss_0.unk404[i].unk0 == 0 && lbl_1_bss_0.unk404[i].unk4 == 1 && lbl_1_bss_0.unk454[i] >= 30) {
            seNo2 = HuAudFXPlay(0x736);
            pos2 = lbl_1_bss_0.unk054[i]->pos;
            Hu3D3Dto2D(&pos2, 2, &pos2D2);
            pan2 = pos2D2.x;
            pan2 /= 5;
            if (pan2 < 32) {
                pan2 = 32;
            } else if (pan2 > 96) {
                pan2 = 96;
            }
            HuAudFXPanning(seNo2, pan2);
            lbl_1_bss_0.unk454[i] = 0;
        }
        lbl_1_bss_0.unk404[i].unk0 = lbl_1_bss_0.unk404[i].unk4;
        lbl_1_bss_0.unk404[i].unk4 = 0;
        lbl_1_bss_0.unk454[i]++;
    }
    if (lbl_1_bss_0.unk1F0 == 0 || MgTimerDoneCheck(lbl_1_bss_0.timer)) {
        if (lbl_1_bss_0.unk1F0 == 0) {
            lbl_1_bss_0.unk1EC = 0;
        } else {
            lbl_1_bss_0.unk1EC = 1;
        }
        if (!MgTimerDoneCheck(lbl_1_bss_0.timer)) {
            MgTimerRecordDispOff(lbl_1_bss_0.timer);
        }
        MgSeqModeNext();
    }
}

void fn_1_2368(s16 mode, s16 frameNo)
{
    s32 i;
    MGACTOR *actor;
    MGACTOR *actor2;
    HuVecF dir;
    HuVecF pos;

    if (frameNo == 0) {
        fn_1_104(lbl_1_bss_0.streamNo);
        for (i = 0; i < 4; i++) {
            MgPlayerAttrSet(lbl_1_bss_0.player[i], MGPLAYER_ATTR_COMSTK);
        }
        CharEffectLayerSet(5);
        for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
            actor = lbl_1_bss_0.unk054[i];
            pos = actor->pos;
            dir.x = 100.0f;
            dir.y = 1750.0f;
            dir.z = 1100.0f;
            VECSubtract(&dir, &pos, &dir);
            VECNormalize(&dir, &dir);
            pos.x += 100.0f * dir.x;
            pos.y += 100.0f * dir.y;
            pos.z += 100.0f * dir.z;
            CharEffectLayerSet(5);
            CharEffectSmokeCreateScale(2, &pos, 2.5f);
            CharEffectLayerSet(5);
        }
    }
    if (frameNo == 8) {
        for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
            actor2 = lbl_1_bss_0.unk054[i];
            Hu3DModelAttrSet(actor2->mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    MgActorExec();
    fn_1_2F90();
}

void fn_1_2574(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;
    s32 n;
    MGACTOR *actor;
    s16 winner[4] = { -1, -1, -1, -1 };
    s16 coin[4] = { 0, 0, 0, 0 };

    MgActorExec();
    if (lbl_1_bss_0.unk1EC == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0.unk0F4[i] == 0) {
                winner[0] = lbl_1_bss_0.charNo[i];
                coin[i] = 10;
                break;
            }
            fn_1_140(i, 1);
        }
    } else {
        n = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0.unk0F4[i] == 1) {
                winner[n++] = lbl_1_bss_0.charNo[i];
                coin[i] = 10;
            }
            fn_1_140(i, 2);
        }
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
    for (i = 0; i < 4; i++) {
        GWMgCoinBonusSet(i, coin[i]);
    }
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        MgPlayerDespawn(lbl_1_bss_0.player[i]);
        Hu3DMotionOverlayReset(lbl_1_bss_0.player[i]->actor->mdlId);
    }
    if (lbl_1_bss_0.unk1EC == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0.unk0F4[i] == 1) {
                player = lbl_1_bss_0.player[i];
                Hu3DModelShadowReset(player->actor->mdlId);
            }
        }
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_0.unk0F4[i] == 0) {
                n = i;
                player = lbl_1_bss_0.player[i];
                break;
            }
        }
        Hu3DCameraScissorSet(1, 0, 0, 640, 480);
        Hu3DCameraScissorSet(2, 0, 0, 0, 0);
        Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraMotionStart(lbl_1_bss_0.unk016[3], 1);
        Hu3DModelAttrSet(lbl_1_bss_0.unk0C0, HU3D_ATTR_DISPOFF);
        Hu3DSubMotionReset(player->actor->mdlId);
        CharMotionSet(lbl_1_bss_0.charNo[n], player->omObj->mtnId[0]);
        Hu3DModelAttrSet(player->actor->mdlId, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DCameraScissorSet(2, 0, 0, 640, 480);
        Hu3DCameraScissorSet(1, 0, 0, 0, 0);
        Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraMotionStart(lbl_1_bss_0.unk016[4], 2);
        Hu3DModelRotSet(lbl_1_bss_0.unk02E[1], 0.0f, 0.0f, 0.0f);
        {
            char **hookName;
            s32 winNum = 0;
            char *hook1[1] = { "EDpattern1P2" };
            char *hook2[2] = { "EDpattern2P2", "EDpattern2P3" };
            char *hook3[3] = { "EDpattern3P2", "EDpattern3P3", "EDpattern3P4" };
            HuVecF pos;

            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk0F4[i] == 1 && (lbl_1_bss_0.unk1F0 & (1 << i))) {
                    winNum++;
                }
            }
            switch (winNum) {
                case 1:
                    hookName = hook1;
                    break;
                case 2:
                    hookName = hook2;
                    break;
                case 3:
                    hookName = hook3;
                    break;
            }
            n = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk0F4[i] != 0 && lbl_1_bss_0.unk104[i] == 0) {
                    player = lbl_1_bss_0.player[i];
                    Hu3DModelObjPosGet(lbl_1_bss_0.unk02C, hookName[n], &pos);
                    Hu3DModelAttrSet(player->actor->mdlId, HU3D_MOTATTR_LOOP);
                    CharMotionSet(player->charNo, player->omObj->mtnId[0]);
                    Hu3DModelPosSetV(player->actor->mdlId, &pos);
                    Hu3DModelRotSet(player->actor->mdlId, 0.0f, 0.0f, 0.0f);
                    n++;
                }
            }
        }
    }
    for (i = 0; i < lbl_1_bss_0.unk094; i++) {
        Hu3DModelAttrSet(lbl_1_bss_0.unk080[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
        actor = lbl_1_bss_0.unk054[i];
        Hu3DModelAttrSet(actor->mdlId, HU3D_ATTR_DISPOFF);
    }
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    MgSeqModeNext();
}

void fn_1_2E04(s16 mode, s16 frameNo)
{
    s32 i;
    MGPLAYER *player;

    if (frameNo == 0) {
        if (lbl_1_bss_0.unk1EC == 0) {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk0F4[i] == 0) {
                    player = lbl_1_bss_0.player[i];
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[8], 0.0f, 6.0f, HU3D_MOTATTR_NONE);
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_0.unk0F4[i] == 1 && lbl_1_bss_0.unk104[i] == 0) {
                    player = lbl_1_bss_0.player[i];
                    CharMotionShiftSet(lbl_1_bss_0.charNo[i], player->omObj->mtnId[8], 0.0f, 6.0f, HU3D_MOTATTR_NONE);
                }
            }
        }
    }
    MgActorExec();
}

void fn_1_2F88(s16 mode, s16 frameNo)
{
}

void fn_1_2F8C(s16 mode, s16 frameNo)
{
}

void fn_1_2F90(void)
{
    float angle;
    float sinVal;
    s32 i;
    s32 j;
    MGPLAYER *player;
    HuVecF pos;
    HuVecF dir;
    HuVecF pos3;
    HuVecF dir3;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.unk0F4[i] == 0) {
            continue;
        }
        player = lbl_1_bss_0.player[i];
        switch (lbl_1_bss_0.unk104[i]) {
            case 0:
                break;
            case 1:
                MgPlayerDespawn(player);
                omVibrate(player->playerNo, 20, 20, 0);
                CharMotionSet(player->charNo, player->omObj->mtnId[6]);
                lbl_1_bss_0.unk104[i] = 2;
                break;
            case 2:
                dir = lbl_1_bss_0.unk114[i];
                Hu3DModelPosGet(player->actor->mdlId, &pos);
                if (pos.y >= 1200.0f) {
                    angle = frandmod(180);
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_0.unk0F4[j] == 0) {
                            break;
                        }
                    }
                    pos = lbl_1_bss_0.player[j]->actor->pos;
                    switch (lbl_1_bss_0.player[j]->charNo) {
                        case 6:
                            pos.y += 95.0f;
                            pos.z += 60.0f;
                            break;
                        default:
                            pos.y += 60.0f;
                            pos.z += 20.0f;
                            break;
                    }
                    Hu3DModelCameraSet(player->actor->mdlId, 1);
                    Hu3DModelPosSet(player->actor->mdlId, pos.x, pos.y, pos.z);
                    Hu3DModelScaleSet(player->actor->mdlId, 0.2f, 0.2f, 0.2f);
                    dir.x = HuCos(angle) - HuSin(angle);
                    dir.y = 5.0f;
                    dir.z = HuSin(angle) + HuCos(angle);
                    VECNormalize(&dir, &dir);
                    lbl_1_bss_0.unk114[i] = dir;
                    lbl_1_bss_0.unk104[i] = 3;
                } else {
                    pos.x += 40.0f * dir.x;
                    pos.y += 40.0f * dir.y;
                    pos.z += 40.0f * dir.z;
                    Hu3DModelPosSetV(player->actor->mdlId, &pos);
                }
                break;
            case 3:
                dir3 = lbl_1_bss_0.unk114[i];
                Hu3DModelPosGet(player->actor->mdlId, &pos3);
                pos3.x += 20.0f * dir3.x;
                pos3.y += 10.0f * dir3.y;
                pos3.z += 20.0f * dir3.z;
                Hu3DModelPosSetV(player->actor->mdlId, &pos3);
                if (VECMag(&pos3) >= 500.0f) {
                    lbl_1_bss_0.unk104[i] = 4;
                    Hu3DModelShadowReset(player->actor->mdlId);
                    Hu3DModelAttrSet(player->actor->mdlId, HU3D_ATTR_DISPOFF);
                }
                break;
        }
    }
}

/* Retail: the tables below follow fn_1_2574's "EDpattern" strings in .data, so they are defined after it
   (the end of the first retail source file; fn_1_3510 starts the next) */
unsigned int lbl_1_data_78[5] = {
    DATANUM(DATA_m632, 0x00), DATANUM(DATA_m632, 0x02), DATANUM(DATA_m632, 0x02), DATANUM(DATA_m632, 0x03),
    DATANUM(DATA_m632, 0x04),
};
s32 lbl_1_data_8C[5] = { 0, 0, 1, 0, 1 };
unsigned int lbl_1_data_A0[4] = {
    DATANUM(DATA_m632, 0x15), DATANUM(DATA_m632, 0x16), DATANUM(DATA_m632, 0x17), DATANUM(DATA_m632, 0x18),
};
unsigned int lbl_1_data_B0[3] = { DATANUM(DATA_m632, 0x05), DATANUM(DATA_m632, 0x07), DATANUM(DATA_m632, 0x08) };
char *lbl_1_data_108[4] = { "632hakoniwa-PC01st", "632hakoniwa-PC02st", "632hakoniwa-PC03st", "632hakoniwa-PC04st" };
s32 lbl_1_data_118[4] = {
    DATANUM(DATA_m632, 0x0A),
    DATANUM(DATA_m632, 0x0B),
    DATANUM(DATA_m632, 0x0C),
    DATANUM(DATA_m632, 0x0D),
};
HuVecF lbl_1_data_128[4] = {
    { -400.0f, 1200.0f, 0.0f },
    { 400.0f, 1200.0f, 0.0f },
    { 0.0f, 1200.0f, -400.0f },
    { 0.0f, 1200.0f, 400.0f },
};
unsigned int lbl_1_data_158[16] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x23),
    DATANUM(DATA_mariomot, 0x22),
    DATANUM(DATA_mariomot, 0x18),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x28),
    DATANUM(DATA_mariomot, 0x18),
    DATANUM(DATA_mariomot, 0x15),
    DATANUM(DATA_mariomot, 0x20),
    DATANUM(DATA_mario, 0x2C),
    DATANUM(DATA_mario, 0xC8),
    0,
};
s32 lbl_1_data_198[4] = { 128, 80, 40, 32 };
/* Stage layouts, 8x8 cells: 1 = block actor, 2/3 = hook wall (rotated -45/45), 4-6 = start positions */
s8 lbl_1_data_1A8[64] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 0, 6, 0,
    0, 0, 2, 0, 0, 3, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 1, 0, 0, 0,
    0, 0, 3, 0, 0, 2, 0, 0,
    0, 4, 0, 0, 0, 0, 5, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
s8 lbl_1_data_1E8[64] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 3, 0, 0, 6, 0, 2, 0,
    0, 0, 5, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 1, 0, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
s8 lbl_1_data_228[64] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 3, 0, 0, 2, 0, 0,
    0, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 6, 0,
    0, 0, 2, 0, 0, 3, 0, 0,
    0, 1, 0, 0, 5, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
s8 lbl_1_data_268[64] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 0, 5, 0, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 4, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 6, 0, 0,
    0, 3, 1, 0, 0, 0, 2, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
s8 *lbl_1_data_2A8[4] = { lbl_1_data_1A8, lbl_1_data_1E8, lbl_1_data_228, lbl_1_data_268 };

void fn_1_3510(MGACTOR *actorP, int param)
{
    if (actorP->colGroundAttr & 0x80) {
        lbl_1_bss_0.unk404[param].unk4 = 1;
    }
}

int fn_1_353C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    float velY;
    s32 pan;
    MGPLAYER *player;
    MGACTOR *actor;
    s32 seNo;
    MGACTOR_COLMAP_POLY poly;
    HuVecF ballDir;
    HuVecF norm;
    HuVecF actorPos;
    HuVecF playerPos;
    HuVecF dir;
    HuVecF polyPos;
    HuVecF pos;
    HuVecF pos2D;

    if (a->type == 1 && b->type == 1) {
        VECSubtract(&b->point, &a->point, &ballDir);
        VECNormalize(&ballDir, &ballDir);
        VECNormalize(&a->normPos, &norm);
        if (VECDotProduct(&ballDir, &norm) > 0.1f) {
            velY = a->normPos.y;
            VECScale(&a->normPos, &a->normPos, 0.01f);
            a->normPos.y = 0.05f * velY;
        }
        lbl_1_bss_0.unk3FC = 1;
    } else if (a->type == 1 && b->type == 0) {
        if (MgSeqModeGet() != MGSEQ_MODE_MAIN) {
            return 1;
        }
        actor = lbl_1_bss_0.unk054[a->paramB];
        player = lbl_1_bss_0.player[b->paramB];
        if (lbl_1_bss_0.unk1F0 & (1 << b->paramB)) {
            actorPos = actor->pos;
            playerPos = player->actor->pos;
            actorPos.y = playerPos.y = 0.0f;
            VECSubtract(&playerPos, &actorPos, &dir);
            VECNormalize(&dir, &dir);
            actorPos.x = playerPos.x + 2000.0f * dir.x;
            actorPos.z = playerPos.z + 2000.0f * dir.z;
            actorPos.y = playerPos.y = 600.0f;
            if (MgActorColMapPolyGet(&playerPos, &actorPos, 1, &poly)) {
                polyPos = poly.pos;
                if (((HSF_FACE *)poly.obj->mesh.face->data)[poly.triNo].nbt[2] < 0.0f) {
                    polyPos.y = 600.0f;
                } else {
                    polyPos.y = 1200.0f;
                }
            } else {
                polyPos.x = 0.0f;
                polyPos.y = 400.0f;
                polyPos.z = 400.0f;
            }
            playerPos.y = player->actor->pos.y;
            VECSubtract(&polyPos, &playerPos, &dir);
            VECNormalize(&dir, &dir);
            lbl_1_bss_0.unk114[b->paramB] = dir;
            lbl_1_bss_0.unk104[b->paramB] = 1;
            lbl_1_bss_0.unk1F0 &= ~(s32)(1 << b->paramB);
            seNo = HuAudFXPlay(0x737);
            pos = player->actor->pos;
            Hu3D3Dto2D(&pos, 1, &pos2D);
            pan = pos2D.x;
            pan /= 5;
            if (pan < 32) {
                pan = 32;
            } else if (pan > 96) {
                pan = 96;
            }
            HuAudFXPanning(seNo, pan);
        }
    }
    return 1;
}
/* @@PART2@@ */
void ObjectSetup(void)
{
    s32 colNum = 0;
    s32 i;
    s32 no;
    HU3D_MODELID mdl;
    s8 *map2;
    s32 j;
    HU3D_MODELID mdl2;
    s32 camBit;
    HU3D_MOTIONID motId;
    float rot;
    float rotY;
    HuVecF shadowPos;
    HuVecF shadowUp;
    HuVecF shadowTarget;
    HuVecF actorPos;
    HuVecF playerPos;

    memset(&lbl_1_bss_0, 0, sizeof(lbl_1_bss_0));
    lbl_1_bss_0.unk194 = 0.0f;
    lbl_1_bss_0.unk198 = 0.0f;
    lbl_1_bss_0.objman = MgActorObjectSetup();
    lbl_1_bss_0.unk19C = frand() & 3;
    lbl_1_bss_0.timer = MgTimerCreate(0);
    CRot.x = -35.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 700.0f;
    Center.z = 400.0f;
    CZoom = 1000.0f;
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(3, 45.0f, 20.0f, 8000.0f, 1.2f);
    Hu3DCameraViewportSet(3, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 640, 480, 0, 0);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_0.unk016[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_78[i], HU_MEMNUM_OVL, HEAP_MODEL));
        if (lbl_1_data_8C[i] == 0) {
            lbl_1_bss_0.unk00C[i] = Hu3DModelCameraCreate(lbl_1_bss_0.unk016[i], 1);
        }
        else {
            lbl_1_bss_0.unk00C[i] = Hu3DModelCameraCreate(lbl_1_bss_0.unk016[i], 2);
        }
        Hu3DCameraMotionOff(lbl_1_bss_0.unk00C[i]);
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_0.unk020[i] = -1;
    }
    Hu3DCameraMotionStart(lbl_1_bss_0.unk00C[0], 1);
    shadowPos.x = 0.0f;
    shadowPos.y = 4000.0f;
    shadowPos.z = 0.0f;
    shadowUp.x = 0.0f;
    shadowUp.y = 0.0f;
    shadowUp.z = 1.0f;
    shadowTarget.x = 0.0f;
    shadowTarget.y = -10.0f;
    shadowTarget.z = 0.0f;
    Hu3DShadowMultiCreate(30.0f, 1.0f, 13000.0f, 3);
    Hu3DShadowMultiTPLvlSet(0.7f, 3);
    shadowPos.y = -1800.0f;
    shadowTarget.y = 100.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 1);
    Hu3DShadowMultiColSet(25, 25, 25, 1);
    Hu3DShadowMultiSizeSet(240, 1);
    shadowPos.y = -2000.0f;
    shadowTarget.y = 100.0f;
    Hu3DShadowMultiPosSet(&shadowPos, &shadowUp, &shadowTarget, 2);
    Hu3DShadowMultiColSet(50, 50, 50, 2);
    Hu3DShadowMultiSizeSet(192, 2);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.unk024[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_A0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_0.unk024[i], 1);
    }
    lbl_1_bss_0.unk02C = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x14), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_0.unk02C, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        lbl_1_bss_0.unk02E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    motId = Hu3DJointMotion(lbl_1_bss_0.unk02E[0], HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x06), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_0.unk02E[0], motId);
    lbl_1_bss_0.unk03C[colNum] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_118[lbl_1_bss_0.unk19C], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_0.unk03C[colNum], HU3D_ATTR_DISPOFF);
    colNum++;
    Hu3DModelCameraSet(lbl_1_bss_0.unk02E[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_0.unk02E[1], 2);
    Hu3DModelCameraSet(lbl_1_bss_0.unk02E[2], 2);
    Hu3DModelLightInfoSet(lbl_1_bss_0.unk02E[0], 1);
    Hu3DModelLightInfoSet(lbl_1_bss_0.unk02E[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_0.unk02E[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_0.unk02E[2], HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.unk02E[0], "632hakoniwaA-stageAsha");
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.unk02E[0], "632hakoniwaA-stageAshaADD");
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.unk02E[0], "632hakoniwaA-stageCsha");
    Hu3DModelShadowMapObjSet(lbl_1_bss_0.unk02E[1], "632hakoniwaB-stageBaSha");
    lbl_1_bss_0.unk034 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x0E), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_0.unk036 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x10), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_0.unk038 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x11), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_0.unk034, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_0.unk036, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_0.unk038, HU3D_ATTR_DISPOFF);
    lbl_1_bss_0.unk0C0 = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m632, 0x13), HU_MEMNUM_OVL, HEAP_MODEL));
    {
        s8 *map = lbl_1_data_2A8[lbl_1_bss_0.unk19C];
        char *hookName[8] = {
            "632hakoniwaB-BaHOOK1",
            "632hakoniwaB-BaHOOK2",
            "632hakoniwaB-BaHOOK3",
            "632hakoniwaB-BaHOOK4",
            "632hakoniwaB-BaHOOK5",
            "632hakoniwaB-BaHOOK6",
            "632hakoniwaB-BaHOOK7",
            "632hakoniwaB-BaHOOK8",
        };
        char *colHookName[8] = {
            "632hakoniwaB-BaCOLHOOK1",
            "632hakoniwaB-BaCOLHOOK2",
            "632hakoniwaB-BaCOLHOOK3",
            "632hakoniwaB-BaCOLHOOK4",
            "632hakoniwaB-BaCOLHOOK5",
            "632hakoniwaB-BaCOLHOOK6",
            "632hakoniwaB-BaCOLHOOK7",
            "632hakoniwaB-BaCOLHOOK8",
        };
        lbl_1_bss_0.unk094 = 0;
        no = 1;
        for (i = 0; i < 64; i++) {
            if (*map >= 2 && *map <= 3) {
                s32 x = i % 8;
                s32 z = i / 8;
                switch (*map) {
                    case 2:
                        rotY = -45.0f;
                        break;
                    case 3:
                        rotY = 45.0f;
                        break;
                }
                mdl = Hu3DModelLink(lbl_1_bss_0.unk034);
                Hu3DModelCameraSet(mdl, 2);
                Hu3DModelAttrReset(mdl, HU3D_ATTR_DISPOFF);
                Hu3DModelShadowMapObjSet(mdl, "632hakoniwaB-stageBb");
                Hu3DModelHookSet(lbl_1_bss_0.unk02E[1], hookName[no], mdl);
                Hu3DModelPosSet(mdl, (x * 100) - 350, 0.0f, (z * 100) - 350);
                Hu3DModelRotSet(mdl, 0.0f, rotY, 0.0f);
                lbl_1_bss_0.unk080[lbl_1_bss_0.unk094] = mdl;
                no++;
                lbl_1_bss_0.unk094++;
            }
            map++;
        }
    }
    MgActorColMapInit(lbl_1_bss_0.unk03C, colNum, 30);
    map2 = lbl_1_data_2A8[lbl_1_bss_0.unk19C];
    lbl_1_bss_0.unk07C = 0;
    {
        MGACTOR_PARAM actorParam;
        actorParam.height = 50.0f;
        actorParam.radius = 55.0f;
        actorParam.param = 0;
        actorParam.type = 1;
        actorParam.attr = 0;
        actorParam.narrowHook = fn_1_353C;
        actorParam.correctHook = fn_1_3510;
        no = 0;
        for (i = 0; i < 64; i++) {
            if (*map2 == 1) {
                s32 x = i % 8;
                s32 z = i / 8;
                HU3D_LLIGHTID lightId;
                mdl2 = Hu3DModelLink(lbl_1_bss_0.unk038);
                Hu3DModelCameraSet(mdl2, 2);
                Hu3DModelAttrReset(mdl2, HU3D_ATTR_DISPOFF);
                actorParam.correctHookParam = no;
                lbl_1_bss_0.unk054[no] = MgActorCreate(&actorParam, mdl2);
                MgActorColBounceSet(lbl_1_bss_0.unk054[no], 0.0f);
                actorPos.x = (x * 100) - 350;
                actorPos.y = 0.0f;
                actorPos.z = (z * 100) - 350;
                MgActorPosSet(lbl_1_bss_0.unk054[no], &actorPos);
                MgActorColAttrSet(lbl_1_bss_0.unk054[no], 0x60);
                MgActorGravitySet(lbl_1_bss_0.unk054[no], 700.0f);
                Hu3DModelShadowSet(lbl_1_bss_0.unk054[no]->mdlId);
                rot = frandmod(360);
                lbl_1_bss_0.unk098[no] = rot;
                lbl_1_bss_0.unk054[no]->rotY = rot;
                MgActorRotYSet(lbl_1_bss_0.unk054[no], rot);
                lightId = Hu3DLLightCreate(lbl_1_bss_0.unk054[no]->mdlId, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 160, 160, 160);
                Hu3DLLightInfinitytSet(lbl_1_bss_0.unk054[no]->mdlId, lightId);
                actorParam.param++;
                no++;
                lbl_1_bss_0.unk07C++;
            }
            map2++;
        }
    }
    {
        MGACTOR_PARAM playerParam;
        playerParam.height = 150.0f;
        playerParam.radius = 55.0f;
        playerParam.param = 0;
        playerParam.type = 0;
        playerParam.attr = 0;
        playerParam.narrowHook = NULL;
        playerParam.correctHook = NULL;
        for (i = 0; i < 4; i++) {
            HU3D_LLIGHTID lightId;
            lbl_1_bss_0.charNo[i] = GwPlayerConf[i].charNo;
            lbl_1_bss_0.padNo[i] = GwPlayerConf[i].padNo;
            if (GwPlayerConf[i].grpNo == 0) {
                camBit = 1;
            }
            else {
                camBit = 2;
            }
            lbl_1_bss_0.player[i] = MgPlayerCreate(i, &playerParam, 2, camBit, 0xFFFFFFE1, lbl_1_data_158);
            if (GwPlayerConf[i].grpNo == 0) {
                lbl_1_bss_0.unk0F4[i] = 0;
            }
            else {
                lbl_1_bss_0.unk0F4[i] = 1;
            }
            playerPos.x = 0.0f;
            playerPos.y = -1000.0f;
            playerPos.z = 0.0f;
            /* Retail passes the player, not its actor */
            MgActorPosSet((MGACTOR *)lbl_1_bss_0.player[i], &playerPos);
            MgActorPosSetRaw((MGACTOR *)lbl_1_bss_0.player[i], &playerPos);
            Hu3DModelPosSetV(lbl_1_bss_0.player[i]->actor->mdlId, &playerPos);
            lightId = Hu3DLLightCreate(lbl_1_bss_0.player[i]->actor->mdlId, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 160, 160, 160);
            Hu3DLLightInfinitytSet(lbl_1_bss_0.player[i]->actor->mdlId, lightId);
            Hu3DModelShadowSet(lbl_1_bss_0.player[i]->actor->mdlId);
            MgPlayerVibrateCreate(lbl_1_bss_0.player[i]);
            MgPlayerDespawn(lbl_1_bss_0.player[i]);
            playerParam.param++;
        }
    }
    {
        s8 *map3;
        map3 = lbl_1_data_2A8[lbl_1_bss_0.unk19C];
        for (i = 0; i < 64; i++) {
            if (*map3 >= 4 && *map3 <= 6) {
                s32 x;
                s32 z;
                no = *map3 - 4;
                x = i % 8;
                z = i / 8;
                lbl_1_bss_0.unk1A0[no].x = (x * 100) - 350;
                lbl_1_bss_0.unk1A0[no].y = 1500.0f;
                lbl_1_bss_0.unk1A0[no].z = (z * 100) - 350;
            }
            map3++;
        }
    }
    lbl_1_bss_0.unk104[0] = 0;
    lbl_1_bss_0.unk104[1] = 0;
    lbl_1_bss_0.unk104[2] = 0;
    lbl_1_bss_0.unk104[3] = 0;
    lbl_1_bss_0.unk3F8 = 0;
    lbl_1_bss_0.unk3FC = 0;
    lbl_1_bss_0.unk400 = 0;
    for (i = 0; i < lbl_1_bss_0.unk07C; i++) {
        lbl_1_bss_0.unk404[i].unk0 = 0;
        lbl_1_bss_0.unk404[i].unk4 = 0;
        lbl_1_bss_0.unk454[i] = 0;
    }
    fn_1_4C90();
    lbl_1_bss_0.streamNo = -1;
    for (j = 0; j < 4; j++) {
        CharFXPlay(lbl_1_bss_0.charNo[j], 0x245);
    }
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_4C8C(HU3D_MODEL *modelP, Mtx *mtx)
{
}

void fn_1_4C90(void)
{
    s32 i;
    HU3D_MODELID mdl;

    mdl = Hu3DHookFuncCreate(fn_1_4C8C);
    Hu3DModelCameraSet(mdl, 2);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0.unk144[i] = 0;
        lbl_1_bss_0.unk144[i] = 0;
    }
    for (i = 0; i < 64; i++) {
        lbl_1_bss_0.unk1F4[i] = 128;
    }
}

#define M632_CELLX(pos) ((s32)(((pos).x + 400.0f) / 100.0f))
#define M632_CELLZ(pos) ((s32)(((pos).z + 400.0f) / 100.0f))

void fn_1_4D48(void)
{
    s32 i;
    s8 *map;
    s32 dx;
    s32 dz;
    s32 ax;
    s32 az;
    s32 j;
    s32 x;
    s32 z;
    s32 found;
    HuVecF pos;

    map = lbl_1_data_2A8[lbl_1_bss_0.unk19C];
    for (i = 0; i < 64; i++) {
        lbl_1_bss_0.unk2F4[i] = 10;
        map++;
    }
    map = lbl_1_data_2A8[lbl_1_bss_0.unk19C];
    for (i = 0; i < 64; i++) {
        x = i % 8;
        z = i / 8;
        if (*map >= 2 && *map <= 3) {
            lbl_1_bss_0.unk2F4[i] += 255;
        }
        else {
            found = 0;
            for (j = 0; j < lbl_1_bss_0.unk07C; j++) {
                pos = lbl_1_bss_0.unk054[j]->pos;
                ax = M632_CELLX(pos);
                az = M632_CELLZ(pos);
                if (ax < 0) {
                    ax = 0;
                }
                if (ax >= 8) {
                    ax = 7;
                }
                if (az < 0) {
                    az = 0;
                }
                if (az >= 8) {
                    az = 7;
                }
                if (x == ax && z == az) {
                    s32 tbl[11 * 11] = {
                        4, 4, 4, 4, 8, 8, 8, 8, 4, 4, 4,
                        4, 4, 4, 8, 16, 16, 16, 16, 8, 4, 4,
                        4, 4, 8, 16, 32, 32, 32, 32, 16, 4, 4,
                        4, 8, 16, 32, 64, 64, 64, 32, 16, 8, 4,
                        8, 16, 32, 64, 128, 128, 128, 64, 32, 16, 8,
                        8, 16, 32, 64, 128, 255, 128, 64, 32, 16, 8,
                        8, 16, 32, 64, 128, 128, 128, 64, 32, 16, 8,
                        4, 8, 16, 32, 64, 64, 64, 32, 16, 8, 4,
                        4, 4, 8, 16, 32, 32, 32, 16, 8, 4, 4,
                        4, 4, 4, 8, 16, 16, 16, 8, 4, 4, 4,
                        4, 4, 4, 4, 8, 8, 8, 4, 4, 4, 4,
                    };
                    for (dz = -5; dz <= 5; dz++) {
                        for (dx = -5; dx <= 5; dx++) {
                            if (x + dx >= 0 && x + dx < 8 && z + dz >= 0 && z + dz < 8) {
                                lbl_1_bss_0.unk2F4[x + dx + (z + dz) * 8] += tbl[dx + 5 + (dz + 5) * 11];
                            }
                        }
                    }
                    found = 1;
                }
            }
        }
        map++;
    }
    for (i = 0; i < 64; i++) {
        if (lbl_1_bss_0.unk2F4[i] < 0) {
            lbl_1_bss_0.unk2F4[i] = 0;
        }
        else if (lbl_1_bss_0.unk2F4[i] > 255) {
            lbl_1_bss_0.unk2F4[i] = 255;
        }
    }
}

void fn_1_50A0(s32 playerNo)
{
    s32 i;
    s32 dx;
    s32 dz;
    s32 px;
    s32 pz;
    MGPLAYER *player;
    HuVecF pos;
    s32 tbl[5 * 5] = {
        0, 0, 16, 0, 0,
        0, 16, 32, 16, 0,
        16, 32, 64, 32, 16,
        0, 16, 32, 16, 0,
        0, 0, 16, 0, 0,
    };

    memcpy(lbl_1_bss_0.unk1F4, lbl_1_bss_0.unk2F4, sizeof(lbl_1_bss_0.unk1F4));
    for (i = 0; i < 4; i++) {
        if (i != playerNo && lbl_1_bss_0.unk0F4[i] == 1 && lbl_1_bss_0.unk104[i] == 0) {
            player = lbl_1_bss_0.player[i];
            pos = player->actor->pos;
            px = M632_CELLX(pos);
            pz = M632_CELLZ(pos);
            if (px < 0) {
                px = 0;
            }
            if (px >= 8) {
                px = 7;
            }
            if (pz < 0) {
                pz = 0;
            }
            if (pz >= 8) {
                pz = 7;
            }
            for (dz = -2; dz <= 2; dz++) {
                for (dx = -2; dx <= 2; dx++) {
                    if (px + dx >= 0 && px + dx < 8 && pz + dz >= 0 && pz + dz < 8) {
                        lbl_1_bss_0.unk1F4[px + dx + (pz + dz) * 8] += tbl[dx + 2 + (dz + 2) * 5];
                    }
                }
            }
        }
    }
    for (i = 0; i < 64; i++) {
        if (lbl_1_bss_0.unk1F4[i] < 0) {
            lbl_1_bss_0.unk1F4[i] = 0;
        }
        else if (lbl_1_bss_0.unk1F4[i] > 255) {
            lbl_1_bss_0.unk1F4[i] = 255;
        }
    }
}

void fn_1_535C(void)
{
    s32 i;

    fn_1_4D48();
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type != 0 && lbl_1_bss_0.unk104[i] == 0) {
            if (lbl_1_bss_0.unk0F4[i] == 0) {
                fn_1_5400(i);
            }
            else {
                fn_1_597C(i);
            }
        }
    }
}

void fn_1_5400(s32 playerNo)
{
    MGPLAYER *player;
    s32 chance;
    s32 j;
    MGACTOR *actor;
    s32 target;
    MGPLAYER *other;
    float angle;
    float s;
    HuVecF dir;
    HuVecF pos;
    HuVecF center;
    HuVecF vec;

    player = lbl_1_bss_0.player[playerNo];
    switch (GwPlayerConf[playerNo].comDif) {
        case 0:
            chance = 30;
            break;
        case 1:
            chance = 15;
            break;
        case 2:
            chance = 5;
            break;
        case 3:
            chance = 0;
            break;
    }
    if (lbl_1_bss_0.unk144[playerNo] < 0) {
        if (frandmod(100) < chance) {
            lbl_1_bss_0.unk154[playerNo] = 0;
            lbl_1_bss_0.unk144[playerNo] = frandmod(60) + 30;
        }
        else {
            lbl_1_bss_0.unk154[playerNo] = 1;
            switch (GwPlayerConf[playerNo].comDif) {
                case 0:
                    chance = 20;
                    break;
                case 1:
                    chance = 30;
                    break;
                case 2:
                    chance = 55;
                    break;
                case 3:
                    chance = 80;
                    break;
            }
            if (frandmod(100) < chance) {
                center.x = center.y = center.z = 0.0f;
                for (j = 0; j < lbl_1_bss_0.unk07C; j++) {
                    actor = lbl_1_bss_0.unk054[j];
                    center.x += actor->pos.x;
                    center.z += actor->pos.z;
                }
                center.x /= lbl_1_bss_0.unk07C;
                center.z /= lbl_1_bss_0.unk07C;
                do {
                    target = frandmod(4);
                } while (lbl_1_bss_0.unk0F4[target] != 1 || lbl_1_bss_0.unk104[target] != 0);
                other = lbl_1_bss_0.player[target];
                pos = other->actor->pos;
                VECSubtract(&pos, &center, &dir);
                dir.z = -dir.z;
                if (VECMag(&dir) >= 0.01f) {
                    VECNormalize(&dir, &dir);
                }
                lbl_1_bss_0.unk164[playerNo] = dir;
                lbl_1_bss_0.unk144[playerNo] = frandmod(20) + 20;
            }
            else {
                angle = frandmod(360);
                dir.x = HuCos(angle) - HuSin(angle);
                dir.y = 0.0f;
                dir.z = HuSin(angle) + HuCos(angle);
                VECNormalize(&dir, &dir);
                lbl_1_bss_0.unk164[playerNo] = dir;
                lbl_1_bss_0.unk144[playerNo] = frandmod(60) + 30;
            }
        }
    }
    switch (lbl_1_bss_0.unk154[playerNo]) {
        case 0:
            break;
        case 1:
            vec = lbl_1_bss_0.unk164[playerNo];
            lbl_1_bss_0.unk194 = 28.0f * vec.x;
            lbl_1_bss_0.unk198 = 28.0f * vec.z;
            break;
    }
    lbl_1_bss_0.unk144[playerNo]--;
}

void fn_1_597C(s32 playerNo)
{
    s32 px;
    s32 pz;
    s32 sum;
    MGPLAYER *player;
    s32 btnDown;
    s32 btn;
    HuVecF pos;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    pos = player->actor->pos;
    px = M632_CELLX(pos);
    pz = M632_CELLZ(pos);
    if (px < 0) {
        px = 0;
    }
    if (px >= 8) {
        px = 7;
    }
    if (pz < 0) {
        pz = 0;
    }
    if (pz >= 8) {
        pz = 7;
    }
    fn_1_50A0(playerNo);
    switch (lbl_1_bss_0.unk154[playerNo]) {
        case 0:
            if (lbl_1_bss_0.unk1F4[px + pz * 8] >= lbl_1_data_198[GwPlayerConf[playerNo].comDif]) {
                lbl_1_bss_0.unk154[playerNo] = 2;
                fn_1_5D34(playerNo);
            }
            break;
        case 1:
            break;
        case 2:
            btnDown = 0;
            btn = 0;
            if (lbl_1_bss_0.unk1F4[px + pz * 8] >= lbl_1_data_198[GwPlayerConf[playerNo].comDif]) {
                fn_1_5D34(playerNo);
            }
            else {
                sum = 0;
                if (px - 1 >= 0) {
                    sum += lbl_1_bss_0.unk1F4[px - 1 + pz * 8];
                }
                if (px + 1 < 8) {
                    sum += lbl_1_bss_0.unk1F4[px + 1 + pz * 8];
                }
                if (pz - 1 >= 0) {
                    sum += lbl_1_bss_0.unk1F4[px + (pz - 1) * 8];
                }
                if (pz + 1 < 8) {
                    sum += lbl_1_bss_0.unk1F4[px + (pz + 1) * 8];
                }
                if (sum < lbl_1_data_198[GwPlayerConf[playerNo].comDif]) {
                    lbl_1_bss_0.unk154[playerNo] = 0;
                    break;
                }
            }
            dir = lbl_1_bss_0.unk164[playerNo];
            if (lbl_1_bss_0.unk1F4[px + pz * 8] >= 0x90) {
                btnDown = 0x100;
                btn = 0x100;
            }
            MgPlayerPadSet(player, 56.0f * dir.x, 56.0f * -dir.z, btnDown, btn);
            break;
    }
}

void fn_1_5D34(s32 playerNo)
{
    s32 px;
    s32 pz;
    MGPLAYER *player;
    float thr;
    s32 tx;
    s32 tz;
    HuVecF pos;
    HuVecF dir;

    player = lbl_1_bss_0.player[playerNo];
    pos = player->actor->pos;
    px = M632_CELLX(pos);
    pz = M632_CELLZ(pos);
    if (px < 0) {
        px = 0;
    }
    if (px >= 8) {
        px = 7;
    }
    if (pz < 0) {
        pz = 0;
    }
    if (pz >= 8) {
        pz = 7;
    }
    switch (GwPlayerConf[playerNo].comDif) {
        case 0:
            thr = 128.0f;
            break;
        case 1:
            thr = 80.0f;
            break;
        case 2:
            thr = 40.0f;
            break;
        case 3:
            thr = 16.0f;
            break;
    }
    if (fn_1_604C(playerNo, px, pz, &tx, &tz)) {
        if (px != tx || pz != tz) {
            if (lbl_1_bss_0.unk1F4[px + pz * 8] >= thr) {
                dir.x = tx - px;
                dir.y = 0.0f;
                dir.z = tz - pz;
                VECNormalize(&dir, &dir);
                lbl_1_bss_0.unk164[playerNo] = dir;
            }
        }
    }
}

int fn_1_5FE4(const void *a, const void *b)
{
    M632_CELL *cellA = (M632_CELL *)a;
    M632_CELL *cellB = (M632_CELL *)b;

    if (cellA->dist == cellB->dist && cellA->score == cellB->score) {
        return 0;
    }
    if (cellA->score < cellB->score) {
        return -1;
    }
    return 1;
}

s32 fn_1_604C(s32 playerNo, s32 x, s32 z, s32 *outX, s32 *outZ)
{
    M632_CELL cells[64];
    HuVecF pos;
    HuVecF d;
    M632_CELL *cell = cells;
    s32 cx;
    s32 cz;
    s32 i;
    s32 j;
    s32 cnt;
    s32 found;
    s32 result;
    float dist;

    if (x < 0) {
        x = 0;
    }
    if (x >= 8) {
        x = 7;
    }
    if (z < 0) {
        z = 0;
    }
    if (z >= 8) {
        z = 7;
    }
    for (cz = 0; cz < 8; cz++) {
        for (cx = 0; cx < 8; cx++) {
            d.x = cx - x;
            d.y = 0.0f;
            d.z = cz - z;
            cell->x = cx;
            cell->z = cz;
            cell->dist = VECMag(&d);
            dist = cell->dist;
            if (dist < 1.0f) {
                dist = 1.0f;
            }
            cell->score = lbl_1_bss_0.unk1F4[cx + cz * 8] * dist;
            cell++;
        }
    }
    fn_1_6574(cells, 64, sizeof(M632_CELL), fn_1_5FE4);
    cell = cells;
    found = 0;
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_0.unk0F4[i] == 1 && lbl_1_bss_0.unk104[i] == 0) {
            cnt++;
        }
    }
    for (i = 0; i < 64; i++) {
        if (cnt > 1) {
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_0.unk0F4[j] == 1 && lbl_1_bss_0.unk104[j] == 0 && j != playerNo) {
                    pos = lbl_1_bss_0.player[j]->actor->pos;
                    cx = M632_CELLX(pos);
                    cz = M632_CELLZ(pos);
                    if (cx != cell->x || cz != cell->z) {
                        found = 1;
                        break;
                    }
                }
            }
        }
        else {
            found = 1;
        }
        if (found) {
            *outX = cell->x;
            *outZ = cell->z;
            break;
        }
        cell++;
    }
    result = 1;
    if (*outX == x && *outZ == z) {
        result = 0;
    }
    return result;
}

/* BSD qsort */
#define min(a, b) ((a) < (b) ? a : b)

#define swapcode(TYPE, parmi, parmj, n) \
    { \
        size_t i = (n) / sizeof(TYPE); \
        register TYPE *pi = (TYPE *)(parmi); \
        register TYPE *pj = (TYPE *)(parmj); \
        do { \
            register TYPE t = *pi; \
            *pi++ = *pj; \
            *pj++ = t; \
        } while (--i > 0); \
    }

#define SWAPINIT(a, es) swaptype = ((char *)a - (char *)0) % sizeof(long) || es % sizeof(long) ? 2 : es == sizeof(long) ? 0 : 1;

void fn_1_63D4(char *a, char *b, size_t n, int swaptype)
{
    if (swaptype <= 1) {
        swapcode(long, a, b, n)
    }
    else {
        swapcode(char, a, b, n)
    }
}

#define swap(a, b) \
    if (swaptype == 0) { \
        long t = *(long *)(a); \
        *(long *)(a) = *(long *)(b); \
        *(long *)(b) = t; \
    } \
    else \
        fn_1_63D4(a, b, es, swaptype)

#define vecswap(a, b, n) \
    if ((n) > 0) \
    fn_1_63D4(a, b, n, swaptype)

char *fn_1_646C(char *a, char *b, char *c, int (*cmp)(const void *, const void *))
{
    return cmp(a, b) < 0 ? (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a)) : (cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c));
}

void fn_1_6574(void *a, size_t n, size_t es, int (*cmp)(const void *, const void *))
{
    char *pa, *pb, *pc, *pd, *pl, *pm, *pn;
    int d, r, swaptype, swap_cnt;

loop:
    SWAPINIT(a, es);
    swap_cnt = 0;
    if (n < 7) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es) {
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es) {
                swap(pl, pl - es);
            }
        }
        return;
    }
    pm = (char *)a + (n / 2) * es;
    if (n > 7) {
        pl = a;
        pn = (char *)a + (n - 1) * es;
        if (n > 40) {
            d = (n / 8) * es;
            pl = fn_1_646C(pl, pl + d, pl + 2 * d, cmp);
            pm = fn_1_646C(pm - d, pm, pm + d, cmp);
            pn = fn_1_646C(pn - 2 * d, pn - d, pn, cmp);
        }
        pm = fn_1_646C(pl, pm, pn, cmp);
    }
    swap(a, pm);
    pa = pb = (char *)a + es;

    pc = pd = (char *)a + (n - 1) * es;
    for (;;) {
        while (pb <= pc && (r = cmp(pb, a)) <= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pa, pb);
                pa += es;
            }
            pb += es;
        }
        while (pb <= pc && (r = cmp(pc, a)) >= 0) {
            if (r == 0) {
                swap_cnt = 1;
                swap(pc, pd);
                pd -= es;
            }
            pc -= es;
        }
        if (pb > pc) {
            break;
        }
        swap(pb, pc);
        swap_cnt = 1;
        pb += es;
        pc -= es;
    }
    if (swap_cnt == 0) {
        for (pm = (char *)a + es; pm < (char *)a + n * es; pm += es) {
            for (pl = pm; pl > (char *)a && cmp(pl - es, pl) > 0; pl -= es) {
                swap(pl, pl - es);
            }
        }
        return;
    }

    pn = (char *)a + n * es;
    r = min(pa - (char *)a, pb - pa);
    vecswap(a, pb - r, r);
    r = min(pd - pc, pn - pd - es);
    vecswap(pb, pn - r, r);
    if ((r = pb - pa) > es) {
        fn_1_6574(a, r / es, es, cmp);
    }
    if ((r = pd - pc) > es) {
        a = pn - r;
        n = r / es;
        goto loop;
    }
}
/* @@END@@ */
