/* @@HEAD@@ */
#include "REL/m632dll/m632.h"
#include "humath.h"
#include "math.h"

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

/* lbl_1_data_28 .. lbl_1_data_69: the "EDpattern" strings of fn_1_2574 */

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
/* @@END@@ */
