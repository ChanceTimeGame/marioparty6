/* Types, externs and prototypes of every file: include/REL/m674Dll/m674.h. The later files (lib.c, player.c, object.c)
   are already split off; part 2's functions go in PART2 until the final split. */
/* @@HEAD@@ */
#include "REL/m674Dll/m674.h"
#include "game/wipe.h"
#include "math.h"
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

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, -400.0f, -1500.0f }, { -30.0f, 0.0f, 0.0f }, 2200.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M674_SNDPARAM lbl_1_data_38[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2300.0f, 1800.0f, 1250.0f },
    { 0 },
};

MGSEQ_PARAM lbl_1_data_80 = {
    15,
    0,
    fn_1_2D4,
    fn_1_310,
    fn_1_4AC,
    fn_1_520,
    fn_1_598,
    fn_1_62C,
    fn_1_8A0,
    fn_1_9B8,
    fn_1_A3C,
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
    MgSeqCreate(&lbl_1_data_80);
    MgSeqModeHookAdd(4, fn_1_4E4);
    fn_1_F8C(lbl_1_bss_40);
    fn_1_1054(lbl_1_bss_40, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_173C(lbl_1_bss_40, 1, 45.0f, 20.0f, 5000.0f, 0.0f, &lbl_1_data_0);
    dataNum = fn_1_E18(0);
    fn_1_27E4(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2398(fn_1_B08);
    fn_1_3308(lbl_1_bss_40, lbl_1_data_38);
    fn_1_FA48(lbl_1_bss_40);
    fn_1_101B8(lbl_1_bss_40);
    fn_1_52FC(lbl_1_bss_40);
    fn_1_8ACC(lbl_1_bss_40);
    fn_1_E0C4(lbl_1_bss_40);
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
    }
}

void fn_1_2D4(s16 mode, s16 frameNo)
{
    if (!fn_1_A68(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_310(s16 mode, s16 frameNo)
{
    if (fn_1_A68(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_3C = 0;
    }
    if (lbl_1_bss_34 == -1 && frameNo >= 18) {
        lbl_1_bss_34 = HuAudBGMPlay(89);
        lbl_1_bss_30 = HuAudFXPlay(0x8AC);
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
            if (fn_1_DB40()) {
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
    if (fn_1_A68(mode, frameNo)) {
        return;
    }
}

void fn_1_4E4(s16 mode, s16 frameNo)
{
    if (!fn_1_A68(mode, frameNo)) {
        fn_1_100A4();
    }
}

void fn_1_520(s16 mode, s16 frameNo)
{
    if (fn_1_A68(mode, frameNo)) {
        return;
    }
    if (frameNo > 720) {
        lbl_1_bss_24 = 1;
    }
    if (!fn_1_8A44() || !fn_1_DF88()) {
        MgSeqModeNext();
    }
}

void fn_1_598(s16 mode, s16 frameNo)
{
    if (!fn_1_A68(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_34 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_34, 100);
            lbl_1_bss_34 = -1;
        }
        lbl_1_bss_24 = 1;
    }
}

void fn_1_62C(s16 mode, s16 frameNo)
{
    s32 i;

    if (fn_1_A68(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_3C = 0;
        for (i = 0; i < 4; i++) {
            if (fn_1_100F8(i)) {
                lbl_1_bss_14[i] = lbl_1_bss_4[i];
            } else {
                lbl_1_bss_14[i] = -1;
            }
        }
    }
    switch (lbl_1_bss_3C) {
        case 0:
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            MgSeqModeChangeOff();
        case 1:
            lbl_1_bss_3C++;
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 60);
        case 2:
            if (WipeCheck()) {
                break;
            }
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
            lbl_1_bss_2C = 1;
            break;
        case 3:
            if (++lbl_1_bss_38 < 12) {
                break;
            }
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 60);
            lbl_1_bss_3C++;
        case 4:
            if (WipeCheck()) {
                break;
            }
            lbl_1_bss_3C++;
            lbl_1_bss_38 = 0;
        case 5:
            if (++lbl_1_bss_38 < 6) {
                break;
            }
            lbl_1_bss_3C++;
            MgSeqModeNext();
        case 6:
            break;
    }
}

void fn_1_8A0(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;
    s16 coin;
    s32 bonus;

    if (!fn_1_A68(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_14[i] >= 0) {
                bonus = GwPlayer[i].mgCoinBonus;
                coin = bonus + fn_1_100F8(i);
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = coin;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_100F8(i)) {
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

void fn_1_9B8(s16 mode, s16 frameNo)
{
    if (!fn_1_A68(mode, frameNo) && frameNo == 0 && lbl_1_bss_30 != -1) {
        HuAudFXFadeOut(lbl_1_bss_30, 1000);
        lbl_1_bss_30 = -1;
    }
}

void fn_1_A3C(s16 mode, s16 frameNo)
{
    fn_1_8BCC();
    fn_1_53F8();
    fn_1_FAD0();
    fn_1_FAD0();
}

s32 fn_1_A68(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_A70(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_4F84(&a->center, &b->center, t, &out->center);
    fn_1_4F84(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_B08(OMOBJ *obj, s32 bit, u32 no)
{
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;
    float t;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    if (work->shadowInitF == 0) {
        work->shadowInitF++;
        fn_1_21A8(work->bits, &work->shadowDir, &cam->target, work->shadowFov, 1200.0f);
        Hu3DShadowColSet(0, 0, 0);
        Hu3DShadowMultiTPLvlSet(0.6f, bit);
    }
    switch (cam->state) {
        case 0:
            fn_1_289C(1);
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0;
        case 1:
            if (!lbl_1_bss_0) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 2:
            t = 0.016666666666666666 * (float)cam->time;
            t = sin(M_PI * (90.0 * t) / 180.0);
            fn_1_A70(&lbl_1_data_0, target, view, t);
            if (++cam->time < 60) {
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = *target;
        case 3:
            if (!lbl_1_bss_2C) {
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0;
            break;
    }
}

s32 fn_1_E18(s32 fileNo)
{
    return fileNo + DATA_m674;
}

s32 fn_1_E20(void)
{
    return lbl_1_bss_2C;
}

s32 fn_1_E30(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_E50(s32 playerNo)
{
    return lbl_1_bss_14[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_E68(u32 no)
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

void fn_1_EE4(u32 playerNo, u32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_C[playerNo] = no;
    lbl_1_bss_4[playerNo] = charNo;
}

void fn_1_F1C(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_1C[playerNo] = 1;
}

s32 fn_1_F3C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i] == 0) {
            return 0;
        }
    }
    return 1;
}

/* @@PART2@@ */
/* @@END@@ */
