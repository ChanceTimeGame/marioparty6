#include "REL/m675Dll/m675.h"
#include "string.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_40;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s16 lbl_1_bss_1C[4];
s16 lbl_1_bss_14[4];
s16 lbl_1_bss_C[4];
s16 lbl_1_bss_4[4];
s32 lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, 500.0f, 0.0f }, { -5.0f, 0.0f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M675_FOG lbl_1_data_38[2] = {
    { 0, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M675_SNDPARAM lbl_1_data_68[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2400.0f, 1900.0f, 1400.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_B0 = {
    15,
    1,
    fn_1_2D4,
    fn_1_310,
    fn_1_4AC,
    fn_1_520,
    fn_1_57C,
    fn_1_610,
    fn_1_6F4,
    fn_1_80C,
    fn_1_890,
};
HuVecF lbl_1_data_D8 = { 0.0f, 200.0f, 500.0f };
HuVecF lbl_1_data_E4 = { 0.1f, -1.0f, -0.35f };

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
    s32 dataNum;

    lbl_1_bss_34 = -1;
    lbl_1_bss_30 = -1;
    lbl_1_bss_28 = 0;
    lbl_1_bss_2C = 0;
    lbl_1_bss_0 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1C[i] = 0;
    }
    lbl_1_bss_40 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_40);
    MgSeqCreate(&lbl_1_data_B0);
    MgSeqModeHookAdd(4, fn_1_4E4);
    fn_1_BBC(lbl_1_bss_40);
    fn_1_C84(lbl_1_bss_40, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_136C(lbl_1_bss_40, 1, 45.0f, 20.0f, 4000.0f, 0.0f, &lbl_1_data_0);
    dataNum = fn_1_A38(0);
    fn_1_2414(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_1FC8(fn_1_95C);
    fn_1_2F38(lbl_1_bss_40, lbl_1_data_68);
    fn_1_E9A8(lbl_1_bss_40);
    fn_1_F118(lbl_1_bss_40);
    fn_1_4F2C(lbl_1_bss_40);
    fn_1_7554(lbl_1_bss_40);
    fn_1_D638(lbl_1_bss_40);
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_3C = 0;
    }
    if (lbl_1_bss_34 == -1 && frameNo >= 18) {
        lbl_1_bss_34 = HuAudBGMPlay(89);
        lbl_1_bss_30 = HuAudFXPlay(2224);
    }
    switch (lbl_1_bss_3C) {
        case 0:
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            MgSeqModeChangeOff();
            break;
        case 1:
            if (++lbl_1_bss_38 < 30) {
                break;
            }
            if (fn_1_D3BC()) {
                break;
            }
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            lbl_1_bss_0 = 1;
        case 2:
            if (++lbl_1_bss_38 >= 60) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_4AC(s16 mode, s16 frameNo)
{
    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
}

void fn_1_4E4(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo)) {
        fn_1_F004();
    }
}

void fn_1_520(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo > 780) {
        lbl_1_bss_24 = 1;
    }
}

void fn_1_57C(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_34 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_34, 100);
            lbl_1_bss_34 = -1;
        }
        lbl_1_bss_24 = 1;
    }
}

void fn_1_610(s16 mode, s16 frameNo)
{
    s32 i;

    if (fn_1_8BC(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (fn_1_F058(i)) {
                lbl_1_bss_14[i] = lbl_1_bss_4[i];
            } else {
                lbl_1_bss_14[i] = -1;
            }
        }
    }
    if (lbl_1_bss_28 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_6F4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;
    s16 bonus;
    s32 coin;

    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_14[i] >= 0) {
                coin = GwPlayer[i].mgCoinBonus;
                bonus = coin + fn_1_F058(i);
                if (!_CheckFlag(0x1000F)) {
                    GwPlayer[i].mgCoinBonus = bonus;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_F058(i)) {
                winF = TRUE;
            }
        }
        if (winF) {
            HuAudJinglePlay(67);
        } else {
            HuAudJinglePlay(69);
        }
    }
}

void fn_1_80C(s16 mode, s16 frameNo)
{
    if (!fn_1_8BC(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_30 != -1) {
            HuAudFXFadeOut(lbl_1_bss_30, 1000);
            lbl_1_bss_30 = -1;
        }
    }
}

void fn_1_890(s16 mode, s16 frameNo)
{
    fn_1_766C();
    fn_1_5048();
    fn_1_EA30();
    fn_1_EA30();
}

s32 fn_1_8BC(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_8C4(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_4BB4(&a->center, &b->center, t, &out->center);
    fn_1_4BB4(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_95C(OMOBJ *obj, s32 bit, u32 no)
{
    M675_CAMWORK *work;
    M675_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    if (work->shadowInitF == 0) {
        work->shadowInitF++;
        fn_1_1DD8(work->bits, &lbl_1_data_E4, &lbl_1_data_D8, work->shadowFov, 1000.0f);
        Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
    }
    switch (cam->state) {
        case 0:
            fn_1_24CC(1);
            cam->state++;
            cam->time = 0;
            break;
    }
}

s32 fn_1_A38(s32 fileNo)
{
    return fileNo + DATA_m675;
}

s32 fn_1_A40(void)
{
    return lbl_1_bss_2C;
}

s32 fn_1_A50(void)
{
    return lbl_1_bss_24;
}

s32 fn_1_A60(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_A80(s32 playerNo)
{
    return lbl_1_bss_14[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_A98(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_C[i]) {
            if (lbl_1_bss_14[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_B14(u32 playerNo, s32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_C[playerNo] = no;
    lbl_1_bss_4[playerNo] = charNo;
}

void fn_1_B4C(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_1C[playerNo] = 1;
}

s32 fn_1_B6C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i] == 0) {
            return 0;
        }
    }
    return 1;
}
