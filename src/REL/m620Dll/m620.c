#include "REL/m620Dll/m620.h"
#include "math.h"
#include "string.h"
#include "game/wipe.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_58;
s32 lbl_1_bss_54;
s32 lbl_1_bss_50;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_48;
s32 lbl_1_bss_44;
s16 lbl_1_bss_3C[4];
s16 lbl_1_bss_34[4];
s16 lbl_1_bss_2C[4];
s16 lbl_1_bss_24[4];
float lbl_1_bss_20;
float lbl_1_bss_1C;
OM_CAMERA_VIEW lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { -472.0f, -650.0f, -860.0f }, { -45.5f, 14.5f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M620_SNDPARAM lbl_1_data_38[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2300.0f, 1700.0f, 1200.0f },
    { 0 },
};

MGSEQ_PARAM lbl_1_data_80 = {
    10,
    0,
    fn_1_2E8,
    fn_1_324,
    fn_1_5C8,
    fn_1_638,
    fn_1_684,
    fn_1_708,
    fn_1_9E0,
    fn_1_AB8,
    fn_1_AF0,
};
HuVecF lbl_1_data_A8 = { 0.0f, 0.0f, 0.0f };
HuVecF lbl_1_data_B4 = { 0.0f, -1.0f, 0.0f };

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

void ObjectSetup(void)
{
    s32 i;

    lbl_1_bss_68 = 0;
    lbl_1_bss_54 = 0;
    lbl_1_bss_5C = 0;
    lbl_1_bss_58 = 0;
    lbl_1_bss_50 = 0;
    lbl_1_bss_4C = -1;
    lbl_1_bss_48 = -1;
    lbl_1_bss_44 = 0;
    lbl_1_bss_20 = 0.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_3C[i] = 0;
    }
    lbl_1_bss_6C = omInitObjMan(100, 0x2000);
    omGameSysInit(lbl_1_bss_6C);
    MgSeqCreate(&lbl_1_data_80);
    MgSeqModeHookAdd(4, fn_1_600);
    fn_1_117C(lbl_1_bss_6C);
    fn_1_1244(lbl_1_bss_6C, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    fn_1_13A4();
    fn_1_192C(lbl_1_bss_6C, 1, 45.0f, 20.0f, 5000.0f, 0.0f, &lbl_1_data_0);
    fn_1_26F8(1, HuDataSelHeapReadNum(fn_1_FB8(0), HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_24F4(fn_1_BF0);
    fn_1_2D7C(lbl_1_bss_6C, lbl_1_data_38);
    fn_1_ECB4(lbl_1_bss_6C);
    fn_1_F0F4(lbl_1_bss_6C);
    fn_1_4A50(lbl_1_bss_6C);
    fn_1_64A8(lbl_1_bss_6C);
    fn_1_B7D4(lbl_1_bss_6C);
}

void fn_1_2E8(s16 mode, s16 frameNo)
{
    if (!fn_1_B1C(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_324(s16 mode, s16 frameNo)
{
    if (!fn_1_B1C(mode, frameNo)) {
        if (frameNo == 0) {
            lbl_1_bss_64 = 0;
        }
        if (lbl_1_bss_4C == -1 && frameNo >= 18) {
            lbl_1_bss_4C = HuAudBGMPlay(83);
            lbl_1_bss_48 = HuAudFXPlay(1772);
        }
        switch (lbl_1_bss_64) {
            case 0:
                if (!lbl_1_bss_5C) {
                    break;
                }
                lbl_1_bss_64++;
                lbl_1_bss_60 = 0;
                MgSeqModeChangeOff();
            case 1:
                if (++lbl_1_bss_60 < 6) {
                    break;
                }
                lbl_1_bss_64++;
                WipeCreate(WIPE_MODE_OUT, 6, 48);
            case 2:
                if (WipeCheck()) {
                    break;
                }
                lbl_1_bss_64++;
                lbl_1_bss_60 = 0;
                lbl_1_bss_58 = 1;
                break;
            case 3:
                if (++lbl_1_bss_60 < 12) {
                    break;
                }
                WipeCreate(WIPE_MODE_IN, 6, 30);
                lbl_1_bss_44 = 1;
                lbl_1_bss_64++;
            case 4:
                if (WipeCheck()) {
                    break;
                }
                lbl_1_bss_64++;
                MgSeqModeNext();
                break;
            case 5:
                break;
        }
        if (lbl_1_bss_44 && lbl_1_bss_48 != -1) {
            HuAudFXFadeOut(lbl_1_bss_48, 1500);
            lbl_1_bss_48 = -1;
        }
    }
}

void fn_1_5C8(s16 mode, s16 frameNo)
{
    if (fn_1_B1C(mode, frameNo)) {
        return;
    }
}

void fn_1_600(s16 mode, s16 frameNo)
{
    if (fn_1_B1C(mode, frameNo)) {
        return;
    }
}

void fn_1_638(s16 mode, s16 frameNo)
{
    if (!fn_1_B1C(mode, frameNo)) {
        if (fn_1_B4D8() >= 4) {
            MgSeqModeNext();
            return;
        }
    }
}

void fn_1_684(s16 mode, s16 frameNo)
{
    if (!fn_1_B1C(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_4C != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_4C, 100);
            lbl_1_bss_4C = -1;
        }
    }
}

void fn_1_708(s16 mode, s16 frameNo)
{
    s32 i;
    s32 max;
    s32 score;
    u16 winner;
    s32 scores[4];

    max = 0;
    if (fn_1_B1C(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_64 = 0;
    }
    switch (lbl_1_bss_64) {
        case 0:
            lbl_1_bss_64++;
            lbl_1_bss_60 = 0;
            MgSeqModeChangeOff();
        case 1:
            lbl_1_bss_64++;
            lbl_1_bss_60 = 0;
            fn_1_F070();
        case 2:
            if (lbl_1_bss_60 < 48) {
                break;
            }
            lbl_1_bss_64++;
            lbl_1_bss_60 = 0;
            lbl_1_bss_54 = 1;
        case 3:
            if (!fn_1_B7C4()) {
                break;
            }
            lbl_1_bss_64++;
            lbl_1_bss_60 = 0;
            for (i = 0; i < 4; i++) {
                score = fn_1_F0B4(i);
                if (score > max) {
                    max = score;
                }
                scores[i] = score;
            }
            for (i = 0; i < 4; i++) {
                lbl_1_bss_34[i] = -1;
                if (max == scores[i] && max != 0) {
                    lbl_1_bss_34[i] = lbl_1_bss_24[i];
                }
            }
            winner = MgSeqWinnerSet(lbl_1_bss_34[0], lbl_1_bss_34[1], lbl_1_bss_34[2], lbl_1_bss_34[3]);
        case 4:
            if (lbl_1_bss_60 < 30) {
                break;
            }
            lbl_1_bss_64++;
            lbl_1_bss_60 = 0;
            MgSeqModeChangeOn();
            break;
    }
    lbl_1_bss_60++;
}

void fn_1_9E0(s16 mode, s16 frameNo)
{
    s32 i;

    if (!fn_1_B1C(mode, frameNo) && frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_34[i] >= 0) {
                s16 total;
                s32 coin;

                coin = GwPlayer[i].mgCoinBonus;
                total = coin + 10;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = total;
                }
            }
        }
    }
}

void fn_1_AB8(s16 mode, s16 frameNo)
{
    if (fn_1_B1C(mode, frameNo)) {
        return;
    }
}

void fn_1_AF0(s16 mode, s16 frameNo)
{
    fn_1_65C0();
    fn_1_4B4C();
    fn_1_F17C();
    fn_1_ED3C();
}

s32 fn_1_B1C(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_B24(void)
{
    lbl_1_bss_20 = 30.0f;
    lbl_1_bss_1C = 0.0f;
}

void fn_1_B58(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_49F8(&a->center, &b->center, t, &out->center);
    fn_1_49F8(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_BF0(OMOBJ *obj, s32 bit, u32 no)
{
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    switch (cam->state) {
        case 0:
            if (fn_1_27B0(bit)) {
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0;
            lbl_1_bss_0 = *view;
        case 1:
            if (++cam->time < 180) {
                break;
            }
            cam->state++;
            cam->time = 0;
            lbl_1_bss_5C = 1;
        case 2:
            if (!lbl_1_bss_58) {
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = *target;
            lbl_1_bss_0 = *view;
            break;
        case 3:
            break;
    }
    if (lbl_1_bss_20 > 0.0) {
        if ((lbl_1_bss_20 *= 0.8) < 1.0) {
            lbl_1_bss_20 = 0.0f;
            *view = lbl_1_bss_0;
        } else {
            lbl_1_bss_1C += 70.0f;
            view->center.x = lbl_1_bss_0.center.x + 0.2 * (lbl_1_bss_20 * sin(M_PI * lbl_1_bss_1C / 180.0));
            view->center.z = lbl_1_bss_0.center.z + lbl_1_bss_20 * cos(M_PI * lbl_1_bss_1C / 180.0);
        }
    }
    fn_1_2320(&lbl_1_data_B4, &lbl_1_data_A8, 10.0f, 1000.0f);
}

s32 fn_1_FB8(s32 fileNo)
{
    return fileNo + DATA_m620;
}

s32 fn_1_FC0(void)
{
    return lbl_1_bss_58;
}

s32 fn_1_FD0(void)
{
    return lbl_1_bss_54;
}

s32 fn_1_FE0(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_1000(s32 playerNo)
{
    return lbl_1_bss_34[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_1018(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_34[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_2C[i]) {
            if (lbl_1_bss_34[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_10D4(u32 playerNo, s32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_2C[playerNo] = no;
    lbl_1_bss_24[playerNo] = charNo;
}

void fn_1_110C(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_3C[playerNo] = 1;
}

s32 fn_1_112C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_3C[i] == 0) {
            return 0;
        }
    }
    return 1;
}
