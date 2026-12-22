#include "REL/m663dll/m663.h"
#include "math.h"

/* .bss */
s16 lbl_1_bss_15A8;

/* @@PART1@@ */
s32 fn_1_6804(void)
{
    s16 result;
    s16 i;

    result = 0;
    if (lbl_1_bss_15A8 == 0) {
        lbl_1_bss_4F0[1].unk1B = lbl_1_bss_4F0[0].unk1B = 0;
        lbl_1_bss_4F0[1].unk32 = lbl_1_bss_4F0[0].unk32 = 1;
        lbl_1_bss_120[12].tpLvl = 0.8f;
        lbl_1_bss_120[13].tpLvl = 0.8f;
        MgScoreBoxTPLvlSet(lbl_1_bss_120[12].unk00, lbl_1_bss_120[12].tpLvl);
        MgScoreBoxTPLvlSet(lbl_1_bss_120[13].unk00, lbl_1_bss_120[13].tpLvl);
        lbl_1_bss_350[1].scale.y = lbl_1_bss_350[1].scale.x = lbl_1_bss_350[0].scale.y = lbl_1_bss_350[0].scale.x = 1.0f;
        HuSprGrpScaleSet(lbl_1_bss_350[0].grpId, lbl_1_bss_350[0].scale.x, lbl_1_bss_350[0].scale.y);
        HuSprGrpScaleSet(lbl_1_bss_350[1].grpId, lbl_1_bss_350[1].scale.x, lbl_1_bss_350[1].scale.y);
        for (i = 0; i < 5; i++) {
            lbl_1_bss_378[i].unk1C = 0;
        }
        lbl_1_bss_15A8 = 1;
    }
    fn_1_69E8();
    fn_1_3588();
    fn_1_987C();
    fn_1_2A00();
    if (lbl_1_bss_15A8 != 0) {
        result = fn_1_6A20();
    }
    return result;
}

void fn_1_69E8(void)
{
    fn_1_754();
    fn_1_C744();
    fn_1_6CB8();
    fn_1_7EFC();
    fn_1_900C();
    fn_1_91D8();
    fn_1_DC48();
}

s16 fn_1_6A20(void)
{
    s16 result;
    s16 drawF;
    s16 i;
    s32 playerNo;

    result = 0;
    drawF = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4F0[i].unk70 >= 3) {
            if (lbl_1_bss_4F0[i].unk20 == 0) {
                lbl_1_bss_4F0[i].unk1C = 1;
                playerNo = lbl_1_bss_4F0[i].playerNo;
                GWMgCoinBonusSet(playerNo, 10);
                MgSeqWinnerSet(lbl_1_bss_4F0[i].charNo, -1, -1, -1);
                result = 1;
            }
            lbl_1_bss_4F0[0].unk1B = 1;
            lbl_1_bss_4F0[1].unk1B = 1;
            lbl_1_bss_424.unk12 = 1;
        }
    }
    if (lbl_1_bss_424.unk6C++ == 16200) {
        fn_1_3A68(lbl_1_bss_424.timer);
    }
    if (lbl_1_bss_424.unk6C > 16201 && fn_1_3A94(lbl_1_bss_424.timer) && lbl_1_bss_424.unk12 == 0) {
        lbl_1_bss_4F0[0].unk1B = 1;
        lbl_1_bss_4F0[1].unk1B = 1;
        if (lbl_1_bss_4F0[0].unk20 == 0 && lbl_1_bss_4F0[1].unk20 == 0) {
            drawF = 1;
        }
    }
    if (result != 0) {
        fn_1_3ABC(lbl_1_bss_424.timer);
    }
    if (drawF != 0) {
        lbl_1_bss_424.unk12 = 1;
        MgSeqWinnerSet(-1, -1, -1, -1);
        result = 1;
    }
    if (result != 0) {
        lbl_1_bss_4F0[0].unk1B = 1;
        lbl_1_bss_4F0[1].unk1B = 1;
    }
    return result;
}

void fn_1_6CB8(void)
{
    s16 i;
    M663_PLAYER *player;
    s16 j;
    M663_MODEL *ball;
    s16 result;
    s16 no;
    float dist;
    float ofsZ;
    HuVecF dir;

    result = 0;
    ball = &lbl_1_bss_750[23];
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_4F0[i];
        fn_1_584C(player, 0);
        dir.x = ball->pos.x - player->pos.x;
        dir.z = ball->pos.z - player->pos.z;
        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
        player->unk68 = 0;
        if (dist <= 75.0f) {
            player->unk68 = 1;
        }
        fn_1_8B04(player);
        switch (player->unk20) {
            case 0:
                if (lbl_1_bss_424.unk12 != 0) {
                    player->unk20 = 6;
                    break;
                }
                if ((player->pad.btnDown & PAD_BUTTON_A) && player->unk1B == 0) {
                    if (player->unk68 != 0) {
                        if (lbl_1_bss_4F0[i ^ 1].unk6C == 0) {
                            player->unk6C = 1;
                        } else if (lbl_1_bss_4F0[i ^ 1].unk6E == 0) {
                            lbl_1_bss_4F0[i ^ 1].unk6C = 0;
                            no = frandmod(2);
                            lbl_1_bss_4F0[no].unk6C = 1;
                        }
                    }
                    player->unk1B = 1;
                    player->unk58 = 0;
                    MgPlayerDespawn(lbl_1_bss_418.player[i]);
                    M663_MOTSET(i, 6, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 0;
                    player->unk20++;
                } else {
                    player->unk6E = 0;
                    if (lbl_1_bss_424.unk78 == 0) {
                        break;
                    }
                    if (player->unk68 != 0 && player->unk6A < 12 && lbl_1_bss_4F0[i ^ 1].unk6C == 0) {
                        omVibrate(player->playerNo, 20, 7, 3);
                        player->unk6A++;
                    } else if (player->unk6A++ > 42) {
                        player->unk6A = 0;
                    }
                }
                break;
            case 1:
                player->unk40 = player->pos;
                player->unk6E = 1;
                if (lbl_1_bss_688[i].time >= 28.9f) {
                    if (player->unk6C != 0) {
                        for (j = 23; j <= 25; j++) {
                            Hu3DModelAttrReset(lbl_1_bss_750[j].mdlId, HU3D_ATTR_DISPOFF);
                            Hu3DMotionSpeedSet(lbl_1_bss_750[j].mdlId, 1.0f);
                            Hu3DMotionTimeSet(lbl_1_bss_750[j].mdlId, 0.0f);
                            lbl_1_bss_750[j].pos = lbl_1_bss_750[23].pos;
                            lbl_1_bss_750[j].scale = 1.0f;
                        }
                        fn_1_6018(2, 0, &player->pos);
                        M663_MOTSET(i, 7, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->unk30 = 1;
                        player->unk20++;
                    } else {
                        M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                        player->unk74 = 0.0f;
                        player->unk20 = 3;
                    }
                } else if (lbl_1_bss_688[i].time >= 14.9f && player->unk6C != 0) {
                    Hu3DModelObjPosGet(lbl_1_bss_750[i].mdlId, player->unk64, &lbl_1_bss_750[23].pos);
                    ball->pos.y += 25.0f;
                }
                break;
            case 2:
                if (player->unk28 == 20) {
                    fn_1_6018(3, 0, &player->pos);
                }
                if (player->unk28++ > 90) {
                    lbl_1_bss_4F0[i ^ 1].unk1B = 1;
                    lbl_1_bss_4F0[i ^ 1].unk58 = 0;
                    MgPlayerDespawn(lbl_1_bss_418.player[i ^ 1]);
                    M663_MOTSET(i ^ 1, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    lbl_1_bss_4F0[i ^ 1].unk28 = 2;
                    lbl_1_bss_4F0[i ^ 1].unk74 = 58.9f;
                    player->unk72 = 0;
                    lbl_1_bss_4F0[i ^ 1].unk20 = 3;
                    M663_MOTSET(i, 4, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 2;
                    player->unk74 = 58.9f;
                    player->unk70++;
                    player->unk72 = 1;
                    player->unk20++;
                    for (j = 23; j <= 25; j++) {
                        if (j != 23) {
                            Hu3DModelAttrSet(lbl_1_bss_750[j].mdlId, HU3D_ATTR_DISPOFF);
                        }
                        Hu3DMotionSpeedSet(lbl_1_bss_750[j].mdlId, 0.0f);
                        Hu3DMotionTimeSet(lbl_1_bss_750[j].mdlId, 0.0f);
                        lbl_1_bss_750[j].scale = 1.0f;
                    }
                    if (player->unk70 >= 3) {
                        fn_1_8528(1);
                    } else {
                        fn_1_8528(0);
                    }
                }
                break;
            case 3:
                player->unk40 = player->pos;
                if (player->unk28-- < 0) {
                    if (player->unk72 != 0 && lbl_1_bss_688[i].time >= 40.0f) {
                        player->unk72 = 0;
                        lbl_1_bss_750[78].unk02 = 1;
                        lbl_1_bss_750[78].pos = player->pos;
                        lbl_1_bss_750[78].pos.y = 50.0f;
                    }
                    if (lbl_1_bss_688[i].time >= player->unk74) {
                        M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                        player->unk20++;
                    }
                }
                break;
            case 4:
                if (lbl_1_bss_688[i].time >= 0.0f) {
                    player->unk58 = 1;
                    MgPlayerSpawn(lbl_1_bss_418.player[i], &player->pos);
                    player->unk20++;
                }
                break;
            case 5:
                player->unk6A = 0;
                player->unk1B = 0;
                player->unk20 = 0;
                if (lbl_1_bss_424.unk12 != 0) {
                    player->unk1B = 1;
                }
                break;
            case 6:
                player->unk1B = 1;
                break;
            case 7:
                player->unk1B = 1;
                player->unk58 = 0;
                MgPlayerDespawn(lbl_1_bss_418.player[i]);
                player->comPos.x = -150.0f + (300.0f * i);
                player->comPos.y = 0.0f;
                player->comPos.z = -100.0f;
                player->comRadius = 10.1f;
                player->comSpeed = 10.0f;
                player->unk28 = 0;
                result = fn_1_95D0(player);
                if (result == 0) {
                    M663_MOTSET(i, 1, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                }
                player->unk20++;
                break;
            case 8:
                if (player->unk62 > 30) {
                    player->comPos.z += (i == 0) ? 5.0f : -5.0f;
                    player->unk28 = 20;
                } else if (--player->unk28 <= 0) {
                    player->comPos.x = -150.0f + (300.0f * i);
                    player->comPos.z = -100.0f;
                }
                result = fn_1_95D0(player);
                if (result != 0 && player->unk28 <= 0) {
                    player->unk78 = player->rot.y;
                    player->unk20++;
                } else {
                    break;
                }
                /* fallthrough */
            case 9:
                ofsZ = 30.0f;
                result = fn_1_38D4(&player->rot.y, ofsZ, player->unk78, 0.0f);
                if (result == 0) {
                    M663_MOTSET(i, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk20++;
                }
                break;
            case 10:
                player->unk40 = player->pos;
                break;
        }
    }
}

/* @@PART2@@ (from fn_1_7EFC) */
