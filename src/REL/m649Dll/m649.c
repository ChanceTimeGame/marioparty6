#include "REL/m649Dll/m649.h"
#include "math.h"
#include "string.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_74;
s32 lbl_1_bss_70;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
u32 lbl_1_bss_1C[4];
s32 lbl_1_bss_C[4];
s32 lbl_1_bss_8;
float lbl_1_bss_4;
float lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, 0.0f, 0.0f }, { -60.0f, 0.0f, 0.0f }, 1000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M649_SNDPARAM lbl_1_data_38[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 900.0f, 700.0f, 500.0f },
    { 0 },
};

MGSEQ_PARAM lbl_1_data_80 = {
    30,
    0,
    fn_1_330,
    fn_1_36C,
    fn_1_620,
    fn_1_6BC,
    fn_1_718,
    fn_1_7AC,
    fn_1_AD4,
    fn_1_B78,
    fn_1_BB0,
};

u32 lbl_1_data_A8[4] = { 1, 2, 4, 8 };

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

    lbl_1_bss_70 = 0;
    lbl_1_bss_64 = -1;
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    lbl_1_bss_8 = 0;
    lbl_1_bss_4 = 640.0f;
    lbl_1_bss_0 = 480.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_3C[i] = 0;
    }
    lbl_1_bss_74 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_74);
    MgSeqCreate(&lbl_1_data_80);
    MgSeqModeHookAdd(4, fn_1_680);
    fn_1_13D8(lbl_1_bss_74);
    fn_1_14A0(lbl_1_bss_74, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1B88(lbl_1_bss_74, 15, 45.0f, 20.0f, 2000.0f, 0.0f, &lbl_1_data_0);
    dataNum = fn_1_1210(0);
    fn_1_2BCC(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(2, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(4, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(8, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2780(fn_1_C78);
    fn_1_3250(lbl_1_bss_74, lbl_1_data_38);
    fn_1_A220(lbl_1_bss_74);
    fn_1_4F24(lbl_1_bss_74);
    fn_1_6990(lbl_1_bss_74);
    fn_1_8F58(lbl_1_bss_74);
}

void fn_1_330(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    float t;

    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_6C = 0;
    }
    switch (lbl_1_bss_6C) {
        case 0:
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            MgSeqModeChangeOff();
        case 1:
            if (++lbl_1_bss_68 < 150) {
                break;
            }
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            lbl_1_bss_8 = 1;
        case 2:
            t = 0.016666666666666666 * (float)lbl_1_bss_68;
            t = sin(M_PI * (90.0 * t) / 180.0);
            lbl_1_bss_4 = 642.0 - 322.0 * t;
            lbl_1_bss_0 = 482.0 - 242.0 * t;
            if (++lbl_1_bss_68 <= 60) {
                break;
            }
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            lbl_1_bss_4 = 320.0f;
            lbl_1_bss_0 = 240.0f;
        case 3:
            if (++lbl_1_bss_68 >= 30) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_620(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && lbl_1_bss_64 == -1) {
        lbl_1_bss_64 = HuAudBGMPlay(84);
    }
}

void fn_1_680(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo)) {
        fn_1_A600();
    }
}

void fn_1_6BC(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && frameNo > 1620) {
        lbl_1_bss_5C = 1;
    }
}

void fn_1_718(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_64 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_64, 100);
            lbl_1_bss_64 = -1;
        }
        lbl_1_bss_5C = 1;
    }
}

void fn_1_7AC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;
    s32 k;
    s32 score;
    s32 cur;
    s32 max;
    s32 mgScore;
    s16 rank;
    s32 scores[4];
    s32 order[4];

    max = 0;
    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
    if (_CheckFlag(0x30002)) {
        for (i = 0; i < 4; i++) {
            mgScore = fn_1_A644(i);
            GwPlayer[i].mgScore = mgScore;
        }
        MgSeqModeSet(9);
        return;
    }
    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            score = fn_1_A644(i);
            if (score > max) {
                max = score;
            }
            scores[i] = score;
            order[i] = i;
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_2C[i] = -1;
            if (max == scores[i] && max != 0) {
                lbl_1_bss_2C[i] = lbl_1_bss_C[i];
            }
        }
        if (max == 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_4C[i] = 3;
            }
        } else {
            for (k = 0; k < 4; k++) {
                for (i = 0; i < 3; i++) {
                    for (j = i + 1; j < 4; j++) {
                        if (scores[i] < scores[j]) {
                            score = scores[i];
                            scores[i] = scores[j];
                            scores[j] = score;
                            score = order[i];
                            order[i] = order[j];
                            order[j] = score;
                        }
                    }
                }
            }
            k = 0;
            score = scores[0];
            for (i = 0; i < 4; i++) {
                cur = scores[i];
                if (cur != score) {
                    k++;
                }
                score = cur;
                lbl_1_bss_4C[order[i]] = k;
            }
        }
        for (i = 0; i < 4; i++) {
            rank = lbl_1_bss_4C[i];
            if (!_CheckFlag(0x1000F)) {
                GwPlayer[i].mgCoinBonus = rank;
            }
        }
    }
    if (lbl_1_bss_60 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_AD4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;

    if (!fn_1_BD8(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (fn_1_A644(i)) {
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

void fn_1_B78(s16 mode, s16 frameNo)
{
    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
}

void fn_1_BB0(s16 mode, s16 frameNo)
{
    fn_1_6A84();
    fn_1_5020();
    fn_1_A2A8();
}

s32 fn_1_BD8(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_BE0(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_4ECC(&a->center, &b->center, t, &out->center);
    fn_1_4ECC(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_C78(OMOBJ *obj, s32 bit, u32 no)
{
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;
    float t;
    float vpX;
    float vpY;
    float vpW;
    float vpH;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    vpX = 0.0f;
    vpY = 0.0f;
    vpW = 640.0f;
    vpH = 480.0f;
    if (work->shadowInitF == 0) {
        work->shadowInitF++;
        fn_1_2590(work->bits, &work->shadowDir, &cam->target, work->shadowFov, 500.0f);
        Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
    }
    switch (cam->state) {
        case 0:
            if (fn_1_2C84(bit)) {
                break;
            }
            if (no != 0) {
                cam->state = -1;
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0;
        case 1:
            if (!lbl_1_bss_8) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 2:
            t = 0.016666666666666666 * (float)cam->time;
            t = sin(M_PI * (90.0 * t) / 180.0);
            fn_1_BE0(&lbl_1_data_0, target, view, t);
            if (++cam->time >= 60) {
                cam->state++;
                cam->time = 0;
                *view = *target;
            }
            break;
    }
    switch (bit) {
        case 1:
            vpX = 0.0f;
            vpY = 0.0f;
            vpW = lbl_1_bss_4 - 2.0;
            vpH = lbl_1_bss_0 - 2.0;
            break;
        case 2:
            vpX = (s32)(2.0 + lbl_1_bss_4);
            vpY = 0.0f;
            vpW = 640.0 - vpX;
            vpH = lbl_1_bss_0 - 2.0;
            break;
        case 4:
            vpX = 0.0f;
            vpY = (s32)(2.0 + lbl_1_bss_0);
            vpW = lbl_1_bss_4 - 2.0;
            vpH = 480.0 - vpY;
            break;
        case 8:
            vpX = (s32)(2.0 + lbl_1_bss_4);
            vpY = (s32)(2.0 + lbl_1_bss_0);
            vpW = 640.0 - vpX;
            vpH = 480.0 - vpY;
            break;
    }
    fn_1_281C(bit, vpX, vpY, vpW, vpH);
}

s32 fn_1_1210(s32 fileNo)
{
    return fileNo + DATA_m649;
}

u32 fn_1_1218(u32 playerNo)
{
    return lbl_1_data_A8[playerNo & 3];
}

s32 fn_1_1234(void)
{
    return lbl_1_bss_5C;
}

s32 fn_1_1244(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_1264(s32 playerNo)
{
    return lbl_1_bss_2C[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_127C(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_2C[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_1C[i]) {
            if (lbl_1_bss_2C[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_1338(u32 playerNo, u32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_1C[playerNo] = no;
    lbl_1_bss_C[playerNo] = charNo;
}

void fn_1_1368(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_3C[playerNo] = 1;
}

s32 fn_1_1388(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_3C[i] == 0) {
            return 0;
        }
    }
    return 1;
}

