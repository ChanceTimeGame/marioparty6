#include "REL/m641Dll/m641.h"

s32 lbl_1_data_2A8[13] = {
    CHARMOT_FILE(c000m1_300),
    CHARMOT_FILE(c000m1_301),
    CHARMOT_FILE(c000m1_302),
    CHARMOT_FILE(c000m1_303),
    CHARMOT_FILE(c000m1_304),
    CHARMOT_FILE(c000m1_308),
    CHARMOT_FILE(c000m1_310),
    CHARMOT_FILE(c000m1_309),
    CHARMOT_FILE(c000m1_321),
    CHARMOT_FILE(c000m1_323),
    0x8E001C,
    CHARMOT_FILE(c000m1_306),
    CHARMOT_FILE(c000m1_360),
};
/* by day, then at night: two places for each team */
HuVecF lbl_1_data_2DC[2][4] = {
    {
        { -140.0f, 0.0f, 0.0f },
        { 140.0f, 0.0f, 0.0f },
        { -140.0f, 0.0f, 0.0f },
        { 140.0f, 0.0f, 0.0f },
    },
    {
        { -280.0f, 0.0f, 0.0f },
        { 280.0f, 0.0f, 0.0f },
        { -280.0f, 0.0f, 0.0f },
        { 280.0f, 0.0f, 0.0f },
    },
};
f32 lbl_1_data_33C[2] = { -140.0f, 140.0f };
M641MOTION lbl_1_data_344[M641_MOT_MAX] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 4, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 5, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 6, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 7, 0.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 8, 8.0f, HU3D_MOTATTR_LOOP, FALSE },
    { 9, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 10, 4.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 11, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
    { 12, 8.0f, HU3D_MOTATTR_LOOP, TRUE },
};
s16 lbl_1_data_424[4] = { 0, 0, 0, 0 };

/* CodeWarrior emits .bss in reverse definition order. */
M641PLAYER lbl_1_bss_590[4];
HuVecF lbl_1_bss_560[4];

#define MOTION_END_CHECK(no) \
    (CharMotionShiftIDGet(lbl_1_bss_590[no].charNo) < 0 \
        && Hu3DData[lbl_1_bss_590[no].modelId].motWork.speed + CharMotionTimeGet(lbl_1_bss_590[no].charNo) \
            >= CharMotionMaxTimeGet(lbl_1_bss_590[no].charNo))

void fn_1_9F7C(s16 playerNo, s16 no)
{
    s16 motNo;

    if (playerNo < 0 || playerNo >= 4 || no < 0 || no >= M641_MOT_MAX) {
        return;
    }
    if (lbl_1_bss_590[playerNo].motNo != no) {
        motNo = lbl_1_data_344[no].motNo;
        if (motNo != -1) {
            if (lbl_1_data_344[no].shiftTime <= 1.0f) {
                CharMotionSet(lbl_1_bss_590[playerNo].charNo, lbl_1_bss_590[playerNo].motId[motNo]);
                Hu3DModelAttrReset(lbl_1_bss_590[playerNo].modelId, Hu3DModelMotionAttrGet(lbl_1_bss_590[playerNo].modelId) | HU3D_MOTATTR);
                CharModelAttrSet(lbl_1_bss_590[playerNo].charNo, lbl_1_data_344[no].attr);
            } else {
                Hu3DModelAttrSet(lbl_1_bss_590[playerNo].modelId, HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(lbl_1_bss_590[playerNo].charNo, lbl_1_bss_590[playerNo].motId[motNo], 0.0f, lbl_1_data_344[no].shiftTime, lbl_1_data_344[no].attr);
            }
            CharModelVoiceFlagSet(lbl_1_bss_590[playerNo].charNo, lbl_1_data_344[no].voiceF);
        }
        lbl_1_bss_590[playerNo].motNo = no;
    }
}

s16 fn_1_A204(s16 playerNo)
{
    return lbl_1_bss_590[playerNo].grpNo;
}

void fn_1_A220(void)
{
    s32 i;
    s32 j;
    s16 layerNum0;
    s16 layerNum1;
    s16 posNum0;
    s16 posNum1;

    if (lbl_1_bss_7DC == 0) {
        Hu3DZClearLayerSet(3);
    } else {
        Hu3DZClearLayerSet(2);
        Hu3DZClearLayerSet(3);
    }
    posNum0 = posNum1 = layerNum0 = layerNum1 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_590[i].playerNo = i;
        lbl_1_bss_590[i].charNo = GwPlayerConf[i].charNo;
        lbl_1_bss_590[i].padNo = GwPlayerConf[i].padNo;
        lbl_1_bss_590[i].grpNo = GwPlayerConf[i].grpNo;
        if (lbl_1_bss_590[i].grpNo == 0) {
            lbl_1_bss_590[i].grpNo = 0;
        } else {
            lbl_1_bss_590[i].grpNo = 1;
        }
        lbl_1_bss_590[i].type = GwPlayerConf[i].type;
        lbl_1_bss_590[i].comDif = GwPlayerConf[i].comDif;
        lbl_1_bss_590[i].mode = M641_MODE_WALK;
        lbl_1_bss_590[i].introState = M641_INTRO_WAIT;
        lbl_1_bss_590[i].winState = -1;
        lbl_1_bss_590[i].vel.x = lbl_1_bss_590[i].vel.y = lbl_1_bss_590[i].vel.z = 0.0f;
        lbl_1_bss_590[i].accel = lbl_1_bss_590[i].vel;
        lbl_1_bss_590[i].turnDir = 0;
        lbl_1_bss_590[i].dropWait = 0;
        lbl_1_bss_590[i].hitType = M641_HIT_NORMAL;
        lbl_1_bss_590[i].modelId = CharModelCreate(lbl_1_bss_590[i].charNo, 8);
        for (j = 0; j < 13; j++) {
            lbl_1_bss_590[i].motId[j] = CharMotionCreate(lbl_1_bss_590[i].charNo, lbl_1_data_2A8[j]);
        }
        CharMotionDataClose(lbl_1_bss_590[i].charNo);
        lbl_1_bss_590[i].motNo = -1;
        fn_1_9F7C(i, M641_MOT_IDLE);
        lbl_1_bss_590[i].motTime = 0;
        if (lbl_1_bss_590[i].grpNo == 0) {
            Hu3DModelCameraSet(lbl_1_bss_590[i].modelId, HU3D_CAM0);
        } else {
            Hu3DModelCameraSet(lbl_1_bss_590[i].modelId, HU3D_CAM1);
        }
        if (lbl_1_bss_7DC == 0) {
            if (lbl_1_bss_590[i].grpNo == 0) {
                if (layerNum0 == 0) {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 2);
                } else {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 3);
                }
                layerNum0++;
            } else {
                if (layerNum1 == 0) {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 2);
                } else {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 3);
                }
                layerNum1++;
            }
        } else {
            if (lbl_1_bss_590[i].grpNo == 0) {
                if (layerNum0 == 0) {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 2);
                } else {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 3);
                }
                layerNum0++;
            } else {
                if (layerNum1 == 0) {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 2);
                } else {
                    Hu3DModelLayerSet(lbl_1_bss_590[i].modelId, 3);
                }
                layerNum1++;
            }
        }
        if (lbl_1_bss_7DC == 0) {
            Hu3DModelShadowSet(lbl_1_bss_590[i].modelId);
        }
        lbl_1_bss_590[i].radius = 40.0f;
        lbl_1_bss_590[i].height = CharModelHeightGet(lbl_1_bss_590[i].charNo);
        if (lbl_1_bss_7DC == 0) {
            j = 0;
        } else {
            j = 1;
        }
        if (lbl_1_bss_590[i].grpNo == 0) {
            lbl_1_bss_590[i].pos = lbl_1_data_2DC[j][posNum0];
            posNum0++;
        } else {
            lbl_1_bss_590[i].pos = lbl_1_data_2DC[j][posNum1 + 2];
            posNum1++;
        }
        lbl_1_bss_590[i].pos.y = lbl_1_bss_20;
        Hu3DModelPosSetV(lbl_1_bss_590[i].modelId, &lbl_1_bss_590[i].pos);
        lbl_1_bss_590[i].rot.x = lbl_1_bss_590[i].rot.y = lbl_1_bss_590[i].rot.z = 0.0f;
        Hu3DModelRotSetV(lbl_1_bss_590[i].modelId, &lbl_1_bss_590[i].rot);
        lbl_1_bss_590[i].stkX = lbl_1_bss_590[i].stkY = 0;
        lbl_1_bss_590[i].btn = lbl_1_bss_590[i].btnDown = 0;
        lbl_1_bss_590[i].btnAll = lbl_1_bss_590[i].btnDownAll = 0;
    }
    if (lbl_1_bss_7DC == 0) {
        CharEffectLayerSet(4);
    } else {
        CharEffectLayerSet(4);
    }
    if (lbl_1_bss_7DC != 0) {
        HuVecF pos;
        HuVecF dir;
        GXColor color;
        HU3D_LLIGHTID lightId;

        pos.x = 0.0f;
        pos.y = -10000.0f;
        pos.z = -2000.0f;
        dir.x = 0.0f;
        dir.y = 1.0f;
        dir.z = 0.2f;
        color.r = color.g = 224;
        color.b = 0;
        color.a = 255;
        lightId = CharLightCreateV(&pos, &dir, &color);
    }
    fn_1_11AD8();
}

/* the players' entrance; TRUE once everybody is ready */
u8 fn_1_ACE0(s16 frameNo)
{
    s16 i;
    s16 num0;
    s16 num1;

    num0 = num1 = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_7DC == 0) {
            lbl_1_bss_590[i].introState = M641_INTRO_END;
            continue;
        }
        switch (lbl_1_bss_590[i].introState) {
            case M641_INTRO_WAIT:
                if (frameNo >= 60) {
                    lbl_1_bss_590[i].introState = M641_INTRO_WALK;
                }
                break;
            case M641_INTRO_WALK:
                if (lbl_1_bss_590[i].grpNo == 0) {
                    if (num0 == 0) {
                        lbl_1_bss_590[i].stkX = 44;
                    } else {
                        lbl_1_bss_590[i].stkX = -44;
                    }
                    num0++;
                } else {
                    if (num1 == 0) {
                        lbl_1_bss_590[i].stkX = 44;
                    } else {
                        lbl_1_bss_590[i].stkX = -44;
                    }
                    num1++;
                }
                if (frameNo >= 68) {
                    lbl_1_bss_590[i].btnDown = PAD_BUTTON_A;
                    lbl_1_bss_590[i].btn = PAD_BUTTON_A;
                    lbl_1_bss_590[i].introState = M641_INTRO_JUMP;
                }
                break;
            case M641_INTRO_JUMP:
                if (lbl_1_bss_590[i].grpNo == 0) {
                    if (num0 == 0) {
                        lbl_1_bss_590[i].stkX = 44;
                    } else {
                        lbl_1_bss_590[i].stkX = -44;
                    }
                    num0++;
                } else {
                    if (num1 == 0) {
                        lbl_1_bss_590[i].stkX = 44;
                    } else {
                        lbl_1_bss_590[i].stkX = -44;
                    }
                    num1++;
                }
                lbl_1_bss_590[i].btn = PAD_BUTTON_A;
                if (frameNo >= 90) {
                    lbl_1_bss_590[i].btnDown = PAD_BUTTON_A;
                    lbl_1_bss_590[i].introState = M641_INTRO_DROP;
                }
                break;
            case M641_INTRO_DROP:
                if (frameNo >= 150) {
                    lbl_1_bss_590[i].introState = M641_INTRO_END;
                }
                break;
            case M641_INTRO_END:
            default:
                lbl_1_bss_590[i].introState = M641_INTRO_END;
                break;
        }
    }
    fn_1_B108();
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_590[i].introState != M641_INTRO_END) {
            break;
        }
    }
    if (i >= 4) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_B0C0(void)
{
    fn_1_B108();
}

void fn_1_B0E0(void)
{
    fn_1_11BAC();
    fn_1_1155C();
    fn_1_B108();
}

void fn_1_B108(void)
{
    HuVecF vel;
    HuVecF vel2;
    HuVecF pos;
    HuVecF pos2;
    s16 hitF[4][2] = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    s16 j;
    s16 i;
    s16 k;
    f32 radius;
    f32 radius2;

    for (i = 0; i < 4; i++) {
        fn_1_C368(i);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (i == lbl_1_bss_590[j].grpNo) {
                pos = lbl_1_bss_590[j].pos;
                vel = lbl_1_bss_590[j].vel;
                radius = lbl_1_bss_590[j].radius;
                if (lbl_1_bss_590[j].mode == M641_MODE_AIR) {
                    pos.y += lbl_1_bss_590[j].height - 150.0f;
                }
                for (k = 0; k < 4; k++) {
                    if (i == lbl_1_bss_590[k].grpNo && j != k) {
                        pos2 = lbl_1_bss_590[k].pos;
                        vel2 = lbl_1_bss_590[k].vel;
                        radius2 = lbl_1_bss_590[k].radius;
                        if (lbl_1_bss_590[k].mode == M641_MODE_AIR) {
                            pos2.y += lbl_1_bss_590[k].height - 150.0f;
                        }
                        if (fn_1_540(pos, radius, 150.0f, &vel, pos2, radius2, 150.0f, &vel2)) {
                            lbl_1_bss_590[j].vel = vel;
                            lbl_1_bss_590[k].vel = vel2;
                            hitF[j][0] = 1;
                            hitF[k][0] = 1;
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        vel = lbl_1_bss_590[i].vel;
        k = fn_1_8400(lbl_1_bss_590[i].grpNo, i, lbl_1_bss_590[i].pos, &vel, lbl_1_bss_590[i].radius, lbl_1_bss_590[i].height, &j, &vel2);
        if (k == M641_KIND_TARGET) {
            lbl_1_bss_590[i].vel = vel;
            lbl_1_bss_590[i].accel.x = lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
            if (lbl_1_bss_7DC == 0) {
                fn_1_1403C(lbl_1_bss_590[i].grpNo, i, j);
                fn_1_9EC8(lbl_1_bss_590[i].grpNo, vel2);
            } else if (lbl_1_bss_590[i].mode == M641_MODE_DROP || lbl_1_bss_590[i].mode == M641_MODE_DROP_FALL || lbl_1_bss_590[i].mode == M641_MODE_DROP_LAND) {
                fn_1_1403C(lbl_1_bss_590[i].grpNo, i, j);
                fn_1_9EC8(lbl_1_bss_590[i].grpNo, vel2);
            } else if (lbl_1_bss_590[i].mode != M641_MODE_STUN && lbl_1_bss_590[i].mode != M641_MODE_STUN_WAIT && lbl_1_bss_590[i].mode != M641_MODE_STUN_END
                && lbl_1_bss_590[i].mode != M641_MODE_HIT && lbl_1_bss_590[i].mode != M641_MODE_HIT_AIR && lbl_1_bss_590[i].mode != M641_MODE_HIT_LAND) {
                lbl_1_bss_590[i].mode = M641_MODE_HIT;
                omVibrate(i, 20, 7, 3);
            }
        } else if (k == M641_KIND_TRAP) {
            lbl_1_bss_590[i].vel = vel;
            lbl_1_bss_590[i].accel.x = lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
            if (lbl_1_bss_7DC == 0) {
                lbl_1_bss_590[i].mode = M641_MODE_STUN;
                omVibrate(i, 20, 7, 3);
                radius = fn_1_1DC4() - fn_1_1DB4();
                radius = (lbl_1_bss_590[i].pos.x - fn_1_1DB4()) / radius;
                radius = 32.0f + 64.0f * radius;
                CharFXPlayPan(lbl_1_bss_590[i].charNo, 582, radius);
            } else if (lbl_1_bss_590[i].mode != M641_MODE_STUN && lbl_1_bss_590[i].mode != M641_MODE_STUN_WAIT && lbl_1_bss_590[i].mode != M641_MODE_STUN_END
                && lbl_1_bss_590[i].mode != M641_MODE_HIT && lbl_1_bss_590[i].mode != M641_MODE_HIT_AIR && lbl_1_bss_590[i].mode != M641_MODE_HIT_LAND) {
                lbl_1_bss_590[i].hitType = M641_HIT_STUN;
                lbl_1_bss_590[i].mode = M641_MODE_HIT;
                omVibrate(i, 20, 7, 3);
                radius = fn_1_1DC4() - fn_1_1DB4();
                radius = (lbl_1_bss_590[i].pos.x - fn_1_1DB4()) / radius;
                radius = 32.0f + 64.0f * radius;
                CharFXPlayPan(lbl_1_bss_590[i].charNo, 582, radius);
            }
        } else if (k == M641_KIND_BONUS) {
            lbl_1_bss_590[i].vel = vel;
            lbl_1_bss_590[i].accel.x = lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
            if (lbl_1_bss_7DC == 0) {
                fn_1_1403C(lbl_1_bss_590[i].grpNo, i, j);
                fn_1_9EC8(lbl_1_bss_590[i].grpNo, vel2);
            } else if (lbl_1_bss_590[i].mode == M641_MODE_DROP || lbl_1_bss_590[i].mode == M641_MODE_DROP_FALL || lbl_1_bss_590[i].mode == M641_MODE_DROP_LAND) {
                fn_1_1403C(lbl_1_bss_590[i].grpNo, i, j);
                fn_1_9EC8(lbl_1_bss_590[i].grpNo, vel2);
            } else if (lbl_1_bss_590[i].mode != M641_MODE_STUN && lbl_1_bss_590[i].mode != M641_MODE_STUN_WAIT && lbl_1_bss_590[i].mode != M641_MODE_STUN_END
                && lbl_1_bss_590[i].mode != M641_MODE_HIT && lbl_1_bss_590[i].mode != M641_MODE_HIT_AIR && lbl_1_bss_590[i].mode != M641_MODE_HIT_LAND) {
                lbl_1_bss_590[i].mode = M641_MODE_HIT;
                omVibrate(i, 20, 7, 3);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        radius = fn_1_1D80();
        PSVECAdd(&lbl_1_bss_590[i].pos, &lbl_1_bss_590[i].vel, &vel);
        if (vel.y + lbl_1_bss_590[i].height > radius) {
            if (lbl_1_bss_590[i].vel.y > 0.0f) {
                lbl_1_bss_590[i].vel.y = 0.0f;
            }
            if (lbl_1_bss_590[i].accel.y > 0.0f) {
                lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
            }
        }
        radius = fn_1_1DB4();
        PSVECAdd(&lbl_1_bss_590[i].pos, &lbl_1_bss_590[i].vel, &vel);
        if (vel.x < radius) {
            if (lbl_1_bss_590[i].vel.x < 0.0f) {
                lbl_1_bss_590[i].vel.x = 0.0f;
            }
            hitF[i][1] = 1;
        }
        radius = fn_1_1DC4();
        PSVECAdd(&lbl_1_bss_590[i].pos, &lbl_1_bss_590[i].vel, &vel);
        if (vel.x > radius) {
            if (lbl_1_bss_590[i].vel.x > 0.0f) {
                lbl_1_bss_590[i].vel.x = 0.0f;
            }
            hitF[i][1] = 1;
        }
    }
    /* a player pushed against the wall throws the partner back */
    for (i = 0; i < 4; i++) {
        if (hitF[i][0] && hitF[i][1] && lbl_1_data_424[i] <= 0) {
            lbl_1_data_424[i] = 6;
        } else if (lbl_1_data_424[i] > 0) {
            lbl_1_data_424[i]--;
        }
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_590[i].grpNo == lbl_1_bss_590[j].grpNo && i != j && lbl_1_data_424[i] > 0
                && (lbl_1_bss_590[i].mode == M641_MODE_DROP || lbl_1_bss_590[i].mode == M641_MODE_DROP_FALL || lbl_1_bss_590[i].mode == M641_MODE_DROP_LAND
                    || lbl_1_bss_590[i].mode == M641_MODE_JUMP || lbl_1_bss_590[i].mode == M641_MODE_AIR || lbl_1_bss_590[i].mode == M641_MODE_LAND)) {
                if (lbl_1_bss_590[i].pos.x > 0.0f) {
                    lbl_1_bss_590[j].vel.x = -16.0f;
                } else {
                    lbl_1_bss_590[j].vel.x = 16.0f;
                }
            }
        }
    }
    fn_1_10278();
}

void fn_1_C368(s16 playerNo)
{
    HuVecF move;
    s16 power;
    s16 limit;

    switch (lbl_1_bss_590[playerNo].mode) {
        case M641_MODE_WALK:
            fn_1_FE64(playerNo);
            fn_1_FF1C(playerNo);
            move = lbl_1_bss_590[playerNo].vel;
            lbl_1_bss_590[playerNo].vel.x = lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].vel.z = 0.0f;
            if (move.x < 0.0f && lbl_1_bss_590[playerNo].rot.y <= -90.0f) {
                lbl_1_bss_590[playerNo].vel = move;
            }
            if (move.x > 0.0f && lbl_1_bss_590[playerNo].rot.y >= 90.0f) {
                lbl_1_bss_590[playerNo].vel = move;
            }
            if (lbl_1_bss_590[playerNo].motNo != M641_MOT_WIN && lbl_1_bss_590[playerNo].motNo != M641_MOT_LOSE) {
                if (lbl_1_bss_590[playerNo].stkX != 0) {
                    limit = 28;
                    limit *= limit;
                    power = lbl_1_bss_590[playerNo].stkX * lbl_1_bss_590[playerNo].stkX;
                    if (power < limit && lbl_1_bss_590[playerNo].motTime == 0) {
                        fn_1_9F7C(playerNo, M641_MOT_WALK);
                        lbl_1_bss_590[playerNo].motTime = 8;
                    }
                    if (power >= limit && lbl_1_bss_590[playerNo].motTime == 0) {
                        fn_1_9F7C(playerNo, M641_MOT_RUN);
                        lbl_1_bss_590[playerNo].motTime = 8;
                    }
                } else if (lbl_1_bss_590[playerNo].motTime == 0) {
                    fn_1_9F7C(playerNo, M641_MOT_STAND);
                    lbl_1_bss_590[playerNo].motTime = 8;
                }
                lbl_1_bss_590[playerNo].motTime--;
                if (lbl_1_bss_590[playerNo].motTime <= 0) {
                    lbl_1_bss_590[playerNo].motTime = 0;
                }
            }
            if (lbl_1_bss_590[playerNo].btnDown & PAD_BUTTON_A) {
                lbl_1_bss_590[playerNo].mode = M641_MODE_JUMP;
                move.y = move.z = 0.0f;
                move.x = lbl_1_bss_590[playerNo].stkX / 56.0f;
                move.x *= 8.0f;
                lbl_1_bss_590[playerNo].accel = move;
            }
            lbl_1_bss_590[playerNo].accel.y -= 2.0f;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y > lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].accel.y;
            }
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y < lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
                lbl_1_bss_590[playerNo].accel.y = 0.0f;
            }
            break;
        case M641_MODE_JUMP:
            if (lbl_1_bss_590[playerNo].motNo != M641_MOT_JUMP) {
                fn_1_9F7C(playerNo, M641_MOT_JUMP);
                lbl_1_bss_590[playerNo].accel.y = (350.0f - lbl_1_bss_590[playerNo].height) / 10.0f;
                lbl_1_bss_590[playerNo].mode = M641_MODE_AIR;
            } else {
                lbl_1_bss_590[playerNo].mode = M641_MODE_AIR;
                lbl_1_bss_590[playerNo].accel.y = (350.0f - lbl_1_bss_590[playerNo].height) / 10.0f;
            }
            fn_1_FE64(playerNo);
            fn_1_FF1C(playerNo);
            lbl_1_bss_590[playerNo].vel.x = lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].vel.z = 0.0f;
            break;
        case M641_MODE_AIR:
            fn_1_FE64(playerNo);
            fn_1_FF1C(playerNo);
            if (lbl_1_bss_590[playerNo].motNo == M641_MOT_JUMP && MOTION_END_CHECK(playerNo)) {
                CharModelAttrSet(lbl_1_bss_590[playerNo].charNo, HU3D_MOTATTR_PAUSE);
            }
            if (lbl_1_bss_590[playerNo].accel.y > 0.0f && lbl_1_bss_590[playerNo].pos.y - lbl_1_bss_20 < 200.0f && (lbl_1_bss_590[playerNo].btn & PAD_BUTTON_A)) {
                lbl_1_bss_590[playerNo].accel.y = (350.0f - lbl_1_bss_590[playerNo].height) / 10.0f;
            }
            lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].vel.x;
            lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].accel.y;
            lbl_1_bss_590[playerNo].accel.y -= 2.0f;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y <= lbl_1_bss_20 && lbl_1_bss_590[playerNo].pos.y <= lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].mode = M641_MODE_LAND;
                lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.y = lbl_1_bss_590[playerNo].accel.z = 0.0f;
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
            } else if (((lbl_1_bss_590[playerNo].btnDown & PAD_BUTTON_A) || ((lbl_1_bss_590[playerNo].btnDown & PAD_TRIGGER_L) && lbl_1_bss_590[playerNo].accel.y < 0.0f)
                           || ((lbl_1_bss_590[playerNo].btnDown & PAD_TRIGGER_L) && !(lbl_1_bss_590[playerNo].btn & PAD_BUTTON_A)))
                && lbl_1_bss_7DC == 1) {
                lbl_1_bss_590[playerNo].mode = M641_MODE_DROP;
                lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.y = lbl_1_bss_590[playerNo].accel.z = 0.0f;
                lbl_1_bss_590[playerNo].vel = lbl_1_bss_590[playerNo].accel;
            }
            lbl_1_bss_590[playerNo].btnAll = lbl_1_bss_590[playerNo].btnDownAll = 0;
            break;
        case M641_MODE_LAND:
            if (lbl_1_bss_590[playerNo].motNo == M641_MOT_JUMP) {
                fn_1_9F7C(playerNo, M641_MOT_LAND);
                lbl_1_bss_590[playerNo].btnAll = lbl_1_bss_590[playerNo].btnDownAll = 0;
            } else if (lbl_1_bss_590[playerNo].motNo == M641_MOT_LAND) {
                if (MOTION_END_CHECK(playerNo)) {
                    fn_1_9F7C(playerNo, M641_MOT_STAND);
                    lbl_1_bss_590[playerNo].mode = M641_MODE_WALK;
                    lbl_1_bss_590[playerNo].motTime = 0;
                }
                if (CharMotionShiftIDGet(lbl_1_bss_590[playerNo].charNo) < 0
                    && Hu3DData[lbl_1_bss_590[playerNo].modelId].motWork.speed + CharMotionTimeGet(lbl_1_bss_590[playerNo].charNo) >= 5.0
                    && ((lbl_1_bss_590[playerNo].btnDown & PAD_BUTTON_A) || (lbl_1_bss_590[playerNo].btnDownAll & PAD_BUTTON_A))) {
                    lbl_1_bss_590[playerNo].mode = M641_MODE_JUMP;
                    move.y = move.z = 0.0f;
                    move.x = lbl_1_bss_590[playerNo].stkX / 56.0f;
                    move.x *= 8.0f;
                    lbl_1_bss_590[playerNo].accel = move;
                }
            }
            break;
        case M641_MODE_DROP:
            lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.y = lbl_1_bss_590[playerNo].accel.z = 0.0f;
            lbl_1_bss_590[playerNo].vel = lbl_1_bss_590[playerNo].accel;
            if (lbl_1_bss_590[playerNo].motNo != M641_MOT_DROP) {
                fn_1_9F7C(playerNo, M641_MOT_DROP);
            } else if (MOTION_END_CHECK(playerNo)) {
                if (lbl_1_bss_590[playerNo].dropWait <= 0) {
                    Hu3DModelAttrSet(lbl_1_bss_590[playerNo].modelId, HU3D_MOTATTR_PAUSE);
                    lbl_1_bss_590[playerNo].dropWait = 6;
                } else {
                    lbl_1_bss_590[playerNo].dropWait--;
                    if (lbl_1_bss_590[playerNo].dropWait <= 0) {
                        lbl_1_bss_590[playerNo].dropWait = 0;
                        lbl_1_bss_590[playerNo].accel.y -= 7.0f;
                        lbl_1_bss_590[playerNo].vel = lbl_1_bss_590[playerNo].accel;
                        lbl_1_bss_590[playerNo].mode = M641_MODE_DROP_FALL;
                    }
                }
            }
            break;
        case M641_MODE_DROP_FALL:
            lbl_1_bss_590[playerNo].accel.y -= 2.0f;
            lbl_1_bss_590[playerNo].vel = lbl_1_bss_590[playerNo].accel;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y <= lbl_1_bss_20 && lbl_1_bss_590[playerNo].pos.y <= lbl_1_bss_20) {
                fn_1_9F7C(playerNo, M641_MOT_DROP_LAND);
                lbl_1_bss_590[playerNo].mode = M641_MODE_DROP_LAND;
                lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.y = lbl_1_bss_590[playerNo].accel.z = 0.0f;
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
            }
            break;
        case M641_MODE_DROP_LAND:
            if (lbl_1_bss_590[playerNo].motNo == M641_MOT_DROP_LAND) {
                if (MOTION_END_CHECK(playerNo)) {
                    fn_1_9F7C(playerNo, M641_MOT_DROP_END);
                }
            } else if (MOTION_END_CHECK(playerNo)) {
                fn_1_9F7C(playerNo, M641_MOT_IDLE);
                lbl_1_bss_590[playerNo].mode = M641_MODE_WALK;
                lbl_1_bss_590[playerNo].motTime = 0;
            }
            break;
        case M641_MODE_STUN:
            if (lbl_1_bss_590[playerNo].motNo != M641_MOT_STUN) {
                fn_1_9F7C(playerNo, M641_MOT_STUN);
                lbl_1_bss_590[playerNo].motTime = 0;
                lbl_1_bss_590[playerNo].mode = M641_MODE_STUN_WAIT;
            } else {
                lbl_1_bss_590[playerNo].motTime = 0;
                lbl_1_bss_590[playerNo].mode = M641_MODE_STUN_WAIT;
            }
            break;
        case M641_MODE_STUN_WAIT:
            lbl_1_bss_590[playerNo].motTime++;
            if (lbl_1_bss_590[playerNo].motTime >= 90) {
                fn_1_9F7C(playerNo, M641_MOT_STUN_END);
                lbl_1_bss_590[playerNo].mode = M641_MODE_STUN_END;
                lbl_1_bss_590[playerNo].motTime = 0;
            }
            lbl_1_bss_590[playerNo].accel.y -= 2.0f;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y > lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].accel.y;
            }
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y < lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
                lbl_1_bss_590[playerNo].accel.y = 0.0f;
            }
            break;
        case M641_MODE_STUN_END:
            if (lbl_1_bss_590[playerNo].motNo == M641_MOT_STUN_END) {
                if (MOTION_END_CHECK(playerNo)) {
                    fn_1_9F7C(playerNo, M641_MOT_STAND);
                    lbl_1_bss_590[playerNo].hitType = M641_HIT_NORMAL;
                }
            } else if (lbl_1_bss_590[playerNo].motNo == M641_MOT_STAND) {
                if (CharMotionShiftIDGet(lbl_1_bss_590[playerNo].charNo) < 0) {
                    lbl_1_bss_590[playerNo].mode = M641_MODE_WALK;
                    lbl_1_bss_590[playerNo].motTime = 0;
                    lbl_1_bss_590[playerNo].hitType = M641_HIT_NORMAL;
                }
            }
            lbl_1_bss_590[playerNo].accel.y -= 2.0f;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y > lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].accel.y;
            }
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y < lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
                lbl_1_bss_590[playerNo].accel.y = 0.0f;
            }
            break;
        case M641_MODE_HIT:
            if (lbl_1_bss_590[playerNo].motNo != M641_MOT_HIT) {
                fn_1_9F7C(playerNo, M641_MOT_HIT);
            }
            lbl_1_bss_590[playerNo].vel.x = lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_590[playerNo].vel.z = 0.0f;
            lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.z = 0.0f;
            lbl_1_bss_590[playerNo].accel.y = 15.0f;
            lbl_1_bss_590[playerNo].mode = M641_MODE_HIT_AIR;
            break;
        case M641_MODE_HIT_AIR:
            lbl_1_bss_590[playerNo].vel = lbl_1_bss_590[playerNo].accel;
            lbl_1_bss_590[playerNo].accel.y -= 1.0f;
            if (lbl_1_bss_590[playerNo].pos.y + lbl_1_bss_590[playerNo].vel.y <= lbl_1_bss_20) {
                lbl_1_bss_590[playerNo].mode = M641_MODE_HIT_LAND;
                lbl_1_bss_590[playerNo].accel.x = lbl_1_bss_590[playerNo].accel.y = lbl_1_bss_590[playerNo].accel.z = 0.0f;
                lbl_1_bss_590[playerNo].vel.y = lbl_1_bss_20 - lbl_1_bss_590[playerNo].pos.y;
            }
            break;
        case M641_MODE_HIT_LAND:
            if (lbl_1_bss_590[playerNo].hitType == M641_HIT_STUN) {
                lbl_1_bss_590[playerNo].hitType = M641_HIT_NORMAL;
                lbl_1_bss_590[playerNo].mode = M641_MODE_STUN;
            } else {
                fn_1_9F7C(playerNo, M641_MOT_STAND);
                lbl_1_bss_590[playerNo].mode = M641_MODE_WALK;
                lbl_1_bss_590[playerNo].motTime = 0;
                lbl_1_bss_590[playerNo].hitType = M641_HIT_NORMAL;
            }
            break;
    }
}

void fn_1_FE64(s16 playerNo)
{
    HuVecF move;

    move.y = move.z = 0.0f;
    move.x = lbl_1_bss_590[playerNo].stkX / 56.0f;
    move.x *= 8.0f;
    lbl_1_bss_590[playerNo].vel = move;
}

/* turns the player to the side it moves to */
void fn_1_FF1C(s16 playerNo)
{
    HuVecF vel = lbl_1_bss_590[playerNo].vel;
    HuVecF rot = lbl_1_bss_590[playerNo].rot;

    if ((vel.x < 0.0f && lbl_1_bss_590[playerNo].turnDir == 0) || lbl_1_bss_590[playerNo].turnDir == -1) {
        rot.y -= 18.0f;
        if (rot.y < -90.0f) {
            rot.y = -90.0f;
            lbl_1_bss_590[playerNo].turnDir = 0;
        } else {
            lbl_1_bss_590[playerNo].turnDir = -1;
        }
    }
    if ((vel.x > 0.0f && lbl_1_bss_590[playerNo].turnDir == 0) || lbl_1_bss_590[playerNo].turnDir == 1) {
        rot.y += 18.0f;
        if (rot.y > 90.0f) {
            rot.y = 90.0f;
            lbl_1_bss_590[playerNo].turnDir = 0;
        } else {
            lbl_1_bss_590[playerNo].turnDir = 1;
        }
    }
    if ((vel.x == 0.0f && lbl_1_bss_590[playerNo].turnDir == 0) || lbl_1_bss_590[playerNo].turnDir == 2) {
        if (rot.y < -1.0f) {
            rot.y += 18.0f;
            lbl_1_bss_590[playerNo].turnDir = 2;
        } else if (1.0f < rot.y) {
            rot.y -= 18.0f;
            lbl_1_bss_590[playerNo].turnDir = 2;
        } else {
            rot.y = 0.0f;
            lbl_1_bss_590[playerNo].turnDir = 0;
        }
    }
    lbl_1_bss_590[playerNo].rot = rot;
}

void fn_1_10278(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_590[i].pos.x += lbl_1_bss_590[i].vel.x;
        lbl_1_bss_590[i].pos.y += lbl_1_bss_590[i].vel.y;
        lbl_1_bss_590[i].pos.z += lbl_1_bss_590[i].vel.z;
        Hu3DModelPosSetV(lbl_1_bss_590[i].modelId, &lbl_1_bss_590[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_590[i].modelId, &lbl_1_bss_590[i].rot);
        lbl_1_bss_590[i].vel.x = lbl_1_bss_590[i].vel.y = lbl_1_bss_590[i].vel.z = 0.0f;
        lbl_1_bss_590[i].stkX = lbl_1_bss_590[i].stkY = 0;
        lbl_1_bss_590[i].btnAll |= lbl_1_bss_590[i].btn;
        lbl_1_bss_590[i].btnDownAll |= lbl_1_bss_590[i].btnDown;
        lbl_1_bss_590[i].btn = lbl_1_bss_590[i].btnDown = 0;
        lbl_1_bss_560[i] = lbl_1_bss_590[i].pos;
    }
}

void fn_1_10530(void)
{
    fn_1_B108();
}

void fn_1_10550(s16 winGrp)
{
    s16 charNo[4];
    s16 i;

    for (i = 0; i < 4; i++) {
        charNo[i] = -1;
        fn_1_9F7C(i, M641_MOT_STAND);
        if (winGrp == lbl_1_bss_590[i].grpNo) {
            GWMgCoinBonusSet(lbl_1_bss_590[i].playerNo, 10);
            charNo[i] = lbl_1_bss_590[i].charNo;
        }
    }
    MgSeqWinnerSet(charNo[0], charNo[1], charNo[2], charNo[3]);
}

s16 lbl_1_data_464[4] = { 0, 0, 0, 0 };

/* walks the players to their places for the result; TRUE once everybody is there */
u8 fn_1_10844(s16 frameNo)
{
    s16 i;
    s16 j;
    s16 other;
    u8 num;
    f32 dist;

    num = 0;
    for (i = 0; i < 4; i++) {
        switch (lbl_1_bss_590[i].winState) {
            case M641_WIN_WAIT:
                lbl_1_bss_590[i].hitType = M641_HIT_NORMAL;
                if (lbl_1_bss_590[i].mode == M641_MODE_JUMP || lbl_1_bss_590[i].mode == M641_MODE_AIR) {
                    lbl_1_bss_590[i].accel.x = lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
                }
                if (lbl_1_bss_590[i].mode == M641_MODE_STUN || lbl_1_bss_590[i].mode == M641_MODE_STUN_WAIT) {
                    lbl_1_bss_590[i].motTime = 1000;
                }
                if (lbl_1_bss_590[i].mode == M641_MODE_HIT || lbl_1_bss_590[i].mode == M641_MODE_HIT_AIR) {
                    lbl_1_bss_590[i].accel.x = lbl_1_bss_590[i].accel.y = lbl_1_bss_590[i].accel.z = 0.0f;
                }
                if (lbl_1_bss_590[i].mode == M641_MODE_WALK) {
                    lbl_1_bss_590[i].winState = M641_WIN_WALK;
                }
                break;
            case M641_WIN_WALK:
                other = i;
                for (j = 0; j < 4; j++) {
                    if (i != j && lbl_1_bss_590[i].grpNo == lbl_1_bss_590[j].grpNo) {
                        other = j;
                    }
                }
                if (lbl_1_bss_590[i].pos.x < lbl_1_bss_590[other].pos.x) {
                    j = 0;
                } else {
                    j = 1;
                }
                dist = lbl_1_data_33C[j] - lbl_1_bss_590[i].pos.x;
                if (dist < -5.0f) {
                    lbl_1_bss_590[i].stkX = -56;
                } else if (dist > 5.0f) {
                    lbl_1_bss_590[i].stkX = 56;
                } else {
                    lbl_1_bss_590[i].winState = M641_WIN_TURN;
                    lbl_1_data_464[i] = 0;
                }
                break;
            case M641_WIN_TURN:
                lbl_1_data_464[i]++;
                if (lbl_1_data_464[i] > 10) {
                    lbl_1_bss_590[i].winState = M641_WIN_END;
                }
                break;
            case M641_WIN_END:
                lbl_1_bss_590[i].winState = M641_WIN_END;
                num++;
                break;
            default:
                lbl_1_bss_590[i].winState = M641_WIN_WAIT;
                break;
        }
    }
    fn_1_B108();
    if (num >= 4) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_10D10(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_590[i].motNo != M641_MOT_WIN && lbl_1_bss_590[i].motNo != M641_MOT_LOSE) {
            if (lbl_1_bss_7DE == lbl_1_bss_590[i].grpNo) {
                fn_1_9F7C(i, M641_MOT_WIN);
            } else {
                fn_1_9F7C(i, M641_MOT_LOSE);
            }
        } else if (lbl_1_bss_590[i].motNo == M641_MOT_WIN || lbl_1_bss_590[i].motNo == M641_MOT_LOSE) {
            if (MOTION_END_CHECK(i)) {
                CharModelAttrSet(lbl_1_bss_590[i].charNo, HU3D_MOTATTR_PAUSE);
            }
        }
    }
    fn_1_10278();
}

void fn_1_1155C(void)
{
    s16 i;
    s16 marginX;
    s16 marginY;

    marginX = 6;
    marginY = 6;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_590[i].type == 0) {
            lbl_1_bss_590[i].stkX = lbl_1_bss_590[i].stkY = 0;
            lbl_1_bss_590[i].btn = lbl_1_bss_590[i].btnDown = 0;
            lbl_1_bss_590[i].stkX = HuPadStkX[lbl_1_bss_590[i].padNo];
            if (-marginX < lbl_1_bss_590[i].stkX && lbl_1_bss_590[i].stkX < marginX) {
                lbl_1_bss_590[i].stkX = 0;
            }
            lbl_1_bss_590[i].stkX = (s32)(lbl_1_bss_590[i].stkX / 5.6f);
            lbl_1_bss_590[i].stkX *= 5;
            if (lbl_1_bss_590[i].stkX > 56) {
                lbl_1_bss_590[i].stkX = 56;
            }
            if (lbl_1_bss_590[i].stkX < -56) {
                lbl_1_bss_590[i].stkX = -56;
            }
            lbl_1_bss_590[i].stkY = HuPadStkY[lbl_1_bss_590[i].padNo];
            if (-marginY < lbl_1_bss_590[i].stkY && lbl_1_bss_590[i].stkY < marginY) {
                lbl_1_bss_590[i].stkY = 0;
            }
            lbl_1_bss_590[i].stkY = (s32)(lbl_1_bss_590[i].stkY / 5.6f);
            lbl_1_bss_590[i].stkY *= 5;
            if (lbl_1_bss_590[i].stkY > 56) {
                lbl_1_bss_590[i].stkY = 56;
            }
            if (lbl_1_bss_590[i].stkY < -56) {
                lbl_1_bss_590[i].stkY = -56;
            }
            lbl_1_bss_590[i].btn = HuPadBtn[lbl_1_bss_590[i].padNo];
            lbl_1_bss_590[i].btnDown = HuPadBtnDown[lbl_1_bss_590[i].padNo];
            if (lbl_1_bss_590[i].btnDown & PAD_BUTTON_TRIGGER_R) {
                lbl_1_bss_590[i].btnDown |= PAD_TRIGGER_R;
            }
            if (lbl_1_bss_590[i].btnDown & PAD_BUTTON_TRIGGER_L) {
                lbl_1_bss_590[i].btnDown |= PAD_TRIGGER_L;
            }
        }
    }
}

void fn_1_11AD8(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_590[i].comTime = 0;
        lbl_1_bss_590[i].comJumpTime = 0;
        lbl_1_bss_590[i].comTarget = -1;
        lbl_1_bss_590[i].comAct = 0;
        lbl_1_bss_590[i].comActTime = 0;
        lbl_1_bss_590[i].comTurnTime = 0;
    }
}

void fn_1_11BAC(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_590[i].stkX = lbl_1_bss_590[i].stkY = 0;
        lbl_1_bss_590[i].btn = lbl_1_bss_590[i].btnDown = 0;
        if (lbl_1_bss_7DC == 0) {
            fn_1_11C98(i);
        } else {
            fn_1_12CA4(i);
        }
        lbl_1_bss_590[i].comTime++;
    }
}

/* by day: how many the computer player aims to hit in the whole game, by level; -1 until drawn */
s16 lbl_1_data_46C[4] = { -1, -1, -1, -1 };

void fn_1_11C98(s16 playerNo)
{
    HuVecF pos[M641_HOLE_MAX];
    s16 type[M641_HOLE_MAX];
    s16 rareF[4];
    s16 i;
    s16 rate;
    s16 nearNo;
    s16 rareNo;
    s16 rest;
    f32 dist;
    f32 dist2;

    switch (lbl_1_bss_590[playerNo].comDif) {
        case 0:
            if (lbl_1_data_46C[playerNo] < 0) {
                lbl_1_data_46C[playerNo] = frandmod(2) + 2;
            }
            rareF[playerNo] = 0;
            break;
        case 1:
            if (lbl_1_data_46C[playerNo] < 0) {
                lbl_1_data_46C[playerNo] = frandmod(4) + 6;
            }
            rareF[playerNo] = 0;
            break;
        case 2:
            if (lbl_1_data_46C[playerNo] < 0) {
                lbl_1_data_46C[playerNo] = frandmod(2) + 11;
            }
            rareF[playerNo] = 1;
            break;
        case 3:
            if (lbl_1_data_46C[playerNo] < 0) {
                lbl_1_data_46C[playerNo] = frandmod(2) + 16;
            }
            rareF[playerNo] = 1;
            break;
    }
    dist = 6000.0f;
    nearNo = -1;
    rareNo = -1;
    for (i = 0; i < M641_HOLE_MAX; i++) {
        fn_1_9CD0(lbl_1_bss_590[playerNo].grpNo, i, &pos[i], &type[i]);
        dist2 = pos[i].x - lbl_1_bss_590[playerNo].pos.x;
        if (dist2 < 0.0f) {
            dist2 *= -1.0f;
        }
        if (dist > dist2 && type[i] == M641_KIND_TARGET) {
            nearNo = i;
            dist = dist2;
        }
        if (type[i] == M641_KIND_BONUS && rareF[playerNo]) {
            rareNo = i;
        }
    }
    lbl_1_bss_590[playerNo].comTarget = -1;
    dist = dist2 = 0.0f;
    for (i = 0; i < 4; i++) {
        if (i != playerNo && rareNo >= 0 && lbl_1_bss_590[i].grpNo == lbl_1_bss_590[playerNo].grpNo) {
            dist = pos[rareNo].x - lbl_1_bss_590[playerNo].pos.x;
            dist2 = pos[rareNo].x - lbl_1_bss_590[i].pos.x;
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (dist2 < 0.0f) {
                dist2 *= -1.0f;
            }
        }
    }
    if (dist < dist2) {
        lbl_1_bss_590[playerNo].comTarget = rareNo;
    } else {
        for (i = 0; i < 4; i++) {
            if (i != playerNo && nearNo >= 0 && lbl_1_bss_590[i].grpNo == lbl_1_bss_590[playerNo].grpNo) {
                dist = lbl_1_bss_590[i].pos.x - lbl_1_bss_590[playerNo].pos.x;
                dist2 = pos[nearNo].x - lbl_1_bss_590[i].pos.x;
                if (dist > 0.0f) {
                    if (dist2 > 0.0f) {
                        lbl_1_bss_590[playerNo].comTarget = -1;
                    } else {
                        lbl_1_bss_590[playerNo].comTarget = nearNo;
                    }
                } else {
                    if (dist2 > 0.0f) {
                        lbl_1_bss_590[playerNo].comTarget = nearNo;
                    } else {
                        lbl_1_bss_590[playerNo].comTarget = -1;
                    }
                }
            }
        }
    }
    rate = 1800;
    if (lbl_1_data_46C[playerNo] > 0) {
        rate /= lbl_1_data_46C[playerNo];
    }
    rest = 1800 - (s16)MgSeqTimerValueGet();
    dist = (f32)rest / rate;
    dist2 = fn_1_141A4(playerNo);
    rate = fn_1_9B30(lbl_1_bss_590[playerNo].grpNo);
    rest = lbl_1_data_46C[playerNo] - (s32)dist2;
    if (dist2 <= dist || rate < rest) {
        if (lbl_1_bss_590[playerNo].comTarget >= 0 && lbl_1_bss_590[playerNo].comJumpTime == 0) {
            dist = pos[lbl_1_bss_590[playerNo].comTarget].x - lbl_1_bss_590[playerNo].pos.x;
            if (dist < 0.0f) {
                lbl_1_bss_590[playerNo].stkX = -56;
            }
            if (dist > 0.0f) {
                lbl_1_bss_590[playerNo].stkX = 56;
            }
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (dist < 45.0f) {
                lbl_1_bss_590[playerNo].stkX = 0;
                lbl_1_bss_590[playerNo].comJumpTime = 1;
            }
        }
        if (lbl_1_bss_590[playerNo].comTarget >= 0 && lbl_1_bss_590[playerNo].comJumpTime > 0) {
            lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
            if (lbl_1_bss_590[playerNo].comJumpTime == 1 && lbl_1_bss_590[playerNo].mode != M641_MODE_JUMP && lbl_1_bss_590[playerNo].mode != M641_MODE_AIR) {
                lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
            }
            lbl_1_bss_590[playerNo].comJumpTime++;
            if (lbl_1_bss_590[playerNo].comJumpTime <= 50) {
                return;
            }
            lbl_1_bss_590[playerNo].comJumpTime = 0;
            return;
        }
        lbl_1_bss_590[playerNo].comJumpTime = 0;
        return;
    }
    if (lbl_1_bss_590[playerNo].comAct == 0) {
        rate = frandmod(100);
        if (rate < 33) {
            lbl_1_bss_590[playerNo].comAct = 1;
        } else if (rate < 66) {
            lbl_1_bss_590[playerNo].comAct = 2;
        } else if (rate < 100) {
            lbl_1_bss_590[playerNo].comAct = 3;
        }
        lbl_1_bss_590[playerNo].comActTime = 0;
    }
    for (i = 0; i < M641_HOLE_MAX; i++) {
        if (type[i] == M641_KIND_TRAP
            && lbl_1_bss_590[playerNo].pos.x - lbl_1_bss_590[playerNo].radius < pos[i].x
            && pos[i].x < lbl_1_bss_590[playerNo].pos.x + lbl_1_bss_590[playerNo].radius) {
            lbl_1_bss_590[playerNo].comAct = 3;
            lbl_1_bss_590[playerNo].comActTime = 0;
        }
    }
    if (lbl_1_bss_590[playerNo].comAct == 1) {
        lbl_1_bss_590[playerNo].stkX = 56;
        lbl_1_bss_590[playerNo].comTurnTime--;
        if (lbl_1_bss_590[playerNo].comTurnTime <= 0) {
            lbl_1_bss_590[playerNo].comAct = 2;
            lbl_1_bss_590[playerNo].comTurnTime = frandmod(15) + 45;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 60) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    } else if (lbl_1_bss_590[playerNo].comAct == 2) {
        lbl_1_bss_590[playerNo].stkX = -56;
        lbl_1_bss_590[playerNo].comTurnTime--;
        if (lbl_1_bss_590[playerNo].comTurnTime <= 0) {
            lbl_1_bss_590[playerNo].comAct = 1;
            lbl_1_bss_590[playerNo].comTurnTime = frandmod(15) + 45;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 60) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    }
    if (lbl_1_bss_590[playerNo].comAct == 3) {
        if (lbl_1_bss_590[playerNo].mode != M641_MODE_JUMP && lbl_1_bss_590[playerNo].mode != M641_MODE_AIR && lbl_1_bss_590[playerNo].mode != M641_MODE_LAND && lbl_1_bss_590[playerNo].comActTime == 0) {
            lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime < 3) {
            lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
        }
        for (i = 0; i < M641_HOLE_MAX; i++) {
            if (type[i] == M641_KIND_TRAP
                && lbl_1_bss_590[playerNo].pos.x - lbl_1_bss_590[playerNo].radius < pos[i].x
                && pos[i].x < lbl_1_bss_590[playerNo].pos.x + lbl_1_bss_590[playerNo].radius) {
                lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
            }
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 50) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    }
    lbl_1_bss_590[playerNo].comActTime++;
}

/* the same at night */
s16 lbl_1_data_474[4] = { -1, -1, -1, -1 };

void fn_1_12CA4(s16 playerNo)
{
    HuVecF pos[M641_HOLE_MAX];
    s16 type[M641_HOLE_MAX];
    s16 rareF[4];
    s16 i;
    s16 rate;
    s16 nearNo;
    s16 rareNo;
    s16 rest;
    f32 dist;
    f32 dist2;

    switch (lbl_1_bss_590[playerNo].comDif) {
        case 0:
            if (lbl_1_data_474[playerNo] < 0) {
                lbl_1_data_474[playerNo] = frandmod(2) + 1;
            }
            rareF[playerNo] = 0;
            break;
        case 1:
            if (lbl_1_data_474[playerNo] < 0) {
                lbl_1_data_474[playerNo] = frandmod(2) + 3;
            }
            rareF[playerNo] = 0;
            break;
        case 2:
            if (lbl_1_data_474[playerNo] < 0) {
                lbl_1_data_474[playerNo] = frandmod(3) + 7;
            }
            rareF[playerNo] = 1;
            break;
        case 3:
            if (lbl_1_data_474[playerNo] < 0) {
                lbl_1_data_474[playerNo] = frandmod(3) + 15;
            }
            rareF[playerNo] = 1;
            break;
    }
    dist = 6000.0f;
    nearNo = -1;
    rareNo = -1;
    for (i = 0; i < M641_HOLE_MAX; i++) {
        fn_1_9CD0(lbl_1_bss_590[playerNo].grpNo, i, &pos[i], &type[i]);
        dist2 = pos[i].x - lbl_1_bss_590[playerNo].pos.x;
        if (dist2 < 0.0f) {
            dist2 *= -1.0f;
        }
        if (dist > dist2 && type[i] == M641_KIND_TARGET) {
            nearNo = i;
            dist = dist2;
        }
        if (type[i] == M641_KIND_BONUS && rareF[playerNo]) {
            rareNo = i;
        }
    }
    lbl_1_bss_590[playerNo].comTarget = -1;
    dist = dist2 = 0.0f;
    for (i = 0; i < 4; i++) {
        if (i != playerNo && rareNo >= 0 && lbl_1_bss_590[i].grpNo == lbl_1_bss_590[playerNo].grpNo) {
            dist = pos[rareNo].x - lbl_1_bss_590[playerNo].pos.x;
            dist2 = pos[rareNo].x - lbl_1_bss_590[i].pos.x;
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (dist2 < 0.0f) {
                dist2 *= -1.0f;
            }
        }
    }
    if (dist < dist2) {
        lbl_1_bss_590[playerNo].comTarget = rareNo;
    } else {
        for (i = 0; i < 4; i++) {
            if (i != playerNo && nearNo >= 0 && lbl_1_bss_590[i].grpNo == lbl_1_bss_590[playerNo].grpNo) {
                dist = lbl_1_bss_590[i].pos.x - lbl_1_bss_590[playerNo].pos.x;
                dist2 = pos[nearNo].x - lbl_1_bss_590[i].pos.x;
                if (dist > 0.0f) {
                    if (dist2 > 0.0f) {
                        lbl_1_bss_590[playerNo].comTarget = -1;
                    } else {
                        lbl_1_bss_590[playerNo].comTarget = nearNo;
                    }
                } else {
                    if (dist2 > 0.0f) {
                        lbl_1_bss_590[playerNo].comTarget = nearNo;
                    } else {
                        lbl_1_bss_590[playerNo].comTarget = -1;
                    }
                }
            }
        }
    }
    rate = 1800;
    if (lbl_1_data_474[playerNo] > 0) {
        rate /= lbl_1_data_474[playerNo];
    }
    rest = 1800 - (s16)MgSeqTimerValueGet();
    dist = (f32)rest / rate;
    dist2 = fn_1_14188(lbl_1_bss_590[playerNo].grpNo);
    rate = fn_1_9B30(lbl_1_bss_590[playerNo].grpNo);
    rest = lbl_1_data_474[playerNo] - (s32)dist2;
    if (dist2 <= dist || rate < rest) {
        if (lbl_1_bss_590[playerNo].comTarget >= 0 && lbl_1_bss_590[playerNo].comJumpTime == 0) {
            dist = pos[lbl_1_bss_590[playerNo].comTarget].x - lbl_1_bss_590[playerNo].pos.x;
            if (dist < 0.0f) {
                lbl_1_bss_590[playerNo].stkX = -56;
            }
            if (dist > 0.0f) {
                lbl_1_bss_590[playerNo].stkX = 56;
            }
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (dist < 300.0f) {
                lbl_1_bss_590[playerNo].comJumpTime = 1;
            }
        }
        if (lbl_1_bss_590[playerNo].comTarget >= 0 && lbl_1_bss_590[playerNo].comJumpTime > 0) {
            dist = pos[lbl_1_bss_590[playerNo].comTarget].x - lbl_1_bss_590[playerNo].pos.x;
            if (dist < 0.0f) {
                lbl_1_bss_590[playerNo].stkX = -56;
            }
            if (dist > 0.0f) {
                lbl_1_bss_590[playerNo].stkX = 56;
            }
            lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
            if (lbl_1_bss_590[playerNo].comJumpTime == 1) {
                lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
            }
            dist = pos[lbl_1_bss_590[playerNo].comTarget].x - lbl_1_bss_590[playerNo].pos.x;
            if (dist < 0.0f) {
                dist *= -1.0f;
            }
            if (dist < 50.0f && !(lbl_1_bss_590[playerNo].btnDown & PAD_BUTTON_A) && lbl_1_bss_590[playerNo].comJumpTime >= 5) {
                lbl_1_bss_590[playerNo].comJumpTime = -1;
                lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
            }
            lbl_1_bss_590[playerNo].comJumpTime++;
            if (lbl_1_bss_590[playerNo].comJumpTime <= 50) {
                return;
            }
            lbl_1_bss_590[playerNo].comJumpTime = 0;
            return;
        }
        lbl_1_bss_590[playerNo].comJumpTime = 0;
        return;
    }
    if (lbl_1_bss_590[playerNo].comAct == 0) {
        rate = frandmod(100);
        if (rate < 25) {
            lbl_1_bss_590[playerNo].comAct = 1;
        } else if (rate < 50) {
            lbl_1_bss_590[playerNo].comAct = 2;
        } else if (rate < 75) {
            lbl_1_bss_590[playerNo].comAct = 3;
        } else if (rate < 100) {
            lbl_1_bss_590[playerNo].comAct = 4;
        }
        lbl_1_bss_590[playerNo].comActTime = 0;
    }
    if (lbl_1_bss_590[playerNo].comAct == 1) {
        lbl_1_bss_590[playerNo].stkX = 56;
        lbl_1_bss_590[playerNo].comTurnTime--;
        if (lbl_1_bss_590[playerNo].comTurnTime <= 0) {
            lbl_1_bss_590[playerNo].comAct = 2;
            lbl_1_bss_590[playerNo].comTurnTime = frandmod(15) + 45;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 60) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    } else if (lbl_1_bss_590[playerNo].comAct == 2) {
        lbl_1_bss_590[playerNo].stkX = -56;
        lbl_1_bss_590[playerNo].comTurnTime--;
        if (lbl_1_bss_590[playerNo].comTurnTime <= 0) {
            lbl_1_bss_590[playerNo].comAct = 1;
            lbl_1_bss_590[playerNo].comTurnTime = frandmod(15) + 45;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 60) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    }
    if (lbl_1_bss_590[playerNo].comAct == 3) {
        if (lbl_1_bss_590[playerNo].comActTime == 0) {
            lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime < 3) {
            lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 30) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    }
    if (lbl_1_bss_590[playerNo].comAct == 4) {
        if (lbl_1_bss_590[playerNo].comActTime == 0) {
            lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime < 3) {
            lbl_1_bss_590[playerNo].btn |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime == 15) {
            lbl_1_bss_590[playerNo].btnDown |= PAD_BUTTON_A;
        }
        if (lbl_1_bss_590[playerNo].comActTime >= 60) {
            lbl_1_bss_590[playerNo].comAct = 0;
        }
    }
    lbl_1_bss_590[playerNo].comActTime++;
}
