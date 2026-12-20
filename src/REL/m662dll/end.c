#include "REL/m662dll/m662.h"
#include "math.h"

s16 fn_1_A7A4(void);

s32 fn_1_A4B0(void)
{
    s16 i;

    switch (lbl_1_bss_210.unk10) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_2F4[i].unk1C >= 0) {
                    M662_MOTSET(i, 4, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M662_MOTSET(i, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
                fn_1_48E8(&lbl_1_bss_2F4[i], 5);
            }
            lbl_1_bss_210.unk10++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(lbl_1_bss_4B4[16].mdlId)) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
                lbl_1_bss_210.unk10++;
            }
            break;
    }
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A758(void)
{
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A780(void)
{
    fn_1_57A8();
    return 0;
}

s16 fn_1_A7A4(void)
{
    float speed = 0.0f;
    s16 result = 0;
    s16 done = 0;
    s16 seqTbl[6][2] = { { 0, 64 }, { 10, 64 }, { 40, 80 }, { 50, 48 }, { 60, 64 }, { -1, -1 } };
    float time;

    switch (lbl_1_bss_210.unk0E) {
        case 0:
            if (lbl_1_bss_210.unk14++ > 120) {
                lbl_1_bss_210.unk14 = 0;
                lbl_1_bss_210.unk90 = Center.y;
                lbl_1_bss_210.unk0E++;
            }
            break;
        case 1:
            speed = 60.0f;
            done = fn_1_2DA0(&Center.x, speed, 0.0f, lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.x);
            done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, 200.0f + lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.y);
            done += fn_1_2DA0(&Center.z, speed, -446.0f, -326.0f);
            done += fn_1_2DA0(&CRot.x, speed, -15.2f, -15.2f);
            done += fn_1_2DA0(&CRot.y, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CRot.z, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CZoom, speed, 3317.7f, 2200.0f);
            if (done == 0) {
                lbl_1_bss_210.unk0E++;
            }
            break;
        case 2:
            Hu3DModelAttrReset(lbl_1_bss_4B4[16].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
            lbl_1_bss_4B4[16].pos.x = lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.x;
            lbl_1_bss_4B4[16].pos.y = lbl_1_bss_2F4[lbl_1_bss_210.unk74].pos.y;
            lbl_1_bss_4B4[16].pos.z = -1650.0f;
            lbl_1_bss_210.unk14 = 0;
            lbl_1_bss_210.unk12 = 0;
            lbl_1_bss_210.unk0E++;
            break;
        case 3:
            time = Hu3DMotionTimeGet(lbl_1_bss_4B4[16].mdlId);
            if (lbl_1_bss_210.unk14 == seqTbl[lbl_1_bss_210.unk12][0]) {
                lbl_1_bss_210.sound[0].mid = seqTbl[lbl_1_bss_210.unk12][1];
                fn_1_5008(3, 7, NULL);
                lbl_1_bss_210.unk12++;
                if (seqTbl[lbl_1_bss_210.unk12][0] < 0) {
                    lbl_1_bss_210.unk12 = 0;
                }
            }
            if (lbl_1_bss_210.unk14++ > 104) {
                lbl_1_bss_210.unk14 = 0;
            }
            result = 1;
            break;
    }
    return result;
}

void fn_1_ADD8(M662_PLAYER *player);

void fn_1_AC88(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2F4[i].comF != 0) {
            lbl_1_bss_2F4[i].unk7C = frandmod(5);
        }
    }
    if (lbl_1_bss_2F4[0].unk7C == 0 && lbl_1_bss_2F4[1].unk7C == 0) {
        i = frandmod(2);
        lbl_1_bss_2F4[i].unk7C = frandmod(3) + 2;
    }
}

void fn_1_AD68(void)
{
    s16 i;
    M662_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        if (player->comF != 0) {
            fn_1_ADD8(player);
        }
    }
}

void fn_1_ADD8(M662_PLAYER *player)
{
    s16 stk;

    switch (player->comMode) {
        case 0:
            if (player->unk20 == 4 && player->timer > 35) {
                if (player->unk7C > 0) {
                    if (player->unk54 == 3 || (player->no == 1 && lbl_1_bss_2F4[0].unk54 == 3)) {
                        stk = -60;
                    } else if (player->unk54 == 0 || (player->no == 1 && lbl_1_bss_2F4[0].unk54 == 0)) {
                        stk = 60;
                    } else {
                        stk = frandmod(100);
                        stk = (stk < 50) ? 60 : -60;
                    }
                    player->pad.stkX = stk;
                    player->comTimer = frandmod(30) + 30;
                    player->comMode++;
                    player->unk7C--;
                } else {
                    player->comTimer = frandmod(30) + 30;
                    player->comMode = 2;
                }
            }
            break;
        case 1:
            if (player->unk20 == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                }
            }
            break;
        case 2:
            if (player->unk20 == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                    player->pad.btnDown = PAD_BUTTON_A;
                }
            }
            break;
    }
}
