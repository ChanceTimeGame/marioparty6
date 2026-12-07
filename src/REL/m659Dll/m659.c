#include "REL/m659Dll/m659.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

M659WORK lbl_1_bss_4;
HU3D_LIGHTID lbl_1_bss_0;

M659WORK *lbl_1_data_0 = &lbl_1_bss_4;
s32 lbl_1_data_4[2] = { 1, 2 };
float lbl_1_data_C[2][4] = { { 0.0f, 0.0f, 318.0f, 480.0f }, { 0.0f, 322.0f, 318.0f, 480.0f } };
MGSEQ_PARAM lbl_1_data_2C = { 30, 0, fn_1_B2C, fn_1_BF0, fn_1_C40, fn_1_C44, fn_1_D4C, fn_1_EF8, fn_1_1408, fn_1_144C, fn_1_1450 };

void fn_1_0(void)
{
    memset(&lbl_1_bss_4, 0, sizeof(M659WORK));
    lbl_1_data_0->streamNo = -1;
    lbl_1_data_0->state = 0;
}

void fn_1_58(void) { }

void fn_1_5C(void)
{
    lbl_1_data_0->objman = omInitObjMan(200, 0x20000);
    omGameSysInit(lbl_1_data_0->objman);
}

void fn_1_A8(void)
{
    M659CAMWORK *work = lbl_1_data_0->camObj[0]->data;
    HuVecF target = { 0.0f, 0.0f, -800.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 90.0f, 20.0f, 100000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->pos.x = 0.0f;
    work->pos.y = 191.0f;
    work->pos.z = -434.0f;
    work->center.x = 0.0f;
    work->center.y = 0.0f;
    work->center.z = 1000.0f;
    Hu3DCameraPosSet(work->cameraBit, work->pos.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, work->center.x, work->center.y, work->center.z);
    lbl_1_data_0->camObj[0]->objFunc = fn_1_558;
}

void fn_1_254(OMOBJMAN *objman)
{
    M659CAMWORK *work = NULL;
    OMOBJ *obj = NULL;
    s32 i = 0;
    float *vp;

    for (i = 0; i < 2; i++) {
        vp = lbl_1_data_C[i];
        obj = lbl_1_data_0->camObj[i] = omAddObjEx(objman, 0x7FDA, 0, 0, -1, fn_1_408);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659CAMWORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M659CAMWORK));
        work->cameraBit = lbl_1_data_4[i];
        Hu3DCameraCreate(work->cameraBit);
        Hu3DCameraPerspectiveSet(work->cameraBit, 90.0f, 20.0f, 50000.0f, 0.6f);
        Hu3DCameraViewportSet(work->cameraBit, vp[1], vp[0], vp[2], vp[3], 0.0f, 1.0f);
        Hu3DCameraScissorSet(work->cameraBit, vp[1], vp[0], 318, 480);
    }
}

void fn_1_3CC(void) { }

void fn_1_3D0(s16 grpNo, OMOBJ *target)
{
    M659CAMWORK *work = lbl_1_data_0->camObj[grpNo]->data;
    work->target = target;
}

void fn_1_408(OMOBJ *obj)
{
    M659CAMWORK *work = obj->data;

    work->pos.x = 0.0f;
    work->pos.y = 600.0f;
    work->pos.z = -650.0f;
    work->center.x = 0.0f;
    work->center.y = -5000.0f;
    work->center.z = 2000.0f;
    obj->objFunc = fn_1_48C;
}

void fn_1_48C(OMOBJ *obj)
{
    M659CAMWORK *work = obj->data;
    M659PLAYERWORK *data = work->target->data;
    M659PLAYERWORK *player = data;
    M659SHIP *ship = &data->ship;
    s16 camNo = work->cameraBit - 1;
    float unused[2] = { 0.0f, 0.0f };

    Hu3DCameraPosSet(work->cameraBit, ship->target.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, work->center.x, work->center.y, 17000.0f);
}

void fn_1_558(OMOBJ *obj) { }

void fn_1_55C(void)
{
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos = { 0.0f, 1000.0f, -500.0f };
    HuVecF dir = { 0.3f, -0.8f, 0.3f };
    HuVecF target = { 20.0f, 45.0f, 1000.0f };
    HU3D_LIGHTID lightId;

    lightId = lbl_1_data_0->lightId = Hu3DGLightCreateV(&pos, &dir, &color);
    Hu3DGLightPointSet(lightId, 6000.0f, 0.5f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(lightId, TRUE);
}

void fn_1_65C(void) { }

void fn_1_660(void)
{
    Hu3DLightAllKill();
    {
        GXColor color = { 255, 255, 255, 255 };
        HuVecF pos = { 0.0f, 1000.0f, -500.0f };
        HuVecF dir = { 0.0f, -0.8f, 0.0f };

        lbl_1_bss_0 = Hu3DGLightCreateV(&pos, &dir, &color);
        Hu3DGLightPointSet(lbl_1_bss_0, 1000.0f, 1.0f, GX_DA_MEDIUM);
        Hu3DGLightStaticSet(lbl_1_bss_0, TRUE);
        Hu3DGLightColorSet(lbl_1_bss_0, color.r, color.g, color.b, color.a);
    }
}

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
    fn_1_0();
    fn_1_5C();
    fn_1_254(lbl_1_data_0->objman);
    fn_1_55C();
    fn_1_1454(lbl_1_data_0->objman);
    fn_1_41F4(lbl_1_data_0->objman);
    fn_1_4E68(lbl_1_data_0->objman);
    fn_1_5944(lbl_1_data_0->objman);
    MgSeqCreate(&lbl_1_data_2C);
}

void fn_1_B2C(s16 mode, s16 frameNo)
{
    s16 i;
    s16 grpNo;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            fn_1_3D0(grpNo, lbl_1_bss_2C[grpNo]);
        }
    }
    MgSeqModeNext();
}

void fn_1_BF0(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        lbl_1_data_0->streamNo = HuAudSStreamPlay(0x57);
    }
    if (MgSeqFrameNoGet() == 80) {
        MgSeqModeNext();
    }
}

void fn_1_C40(s16 mode, s16 frameNo) { }

void fn_1_C44(s16 mode, s16 frameNo)
{
    s16 i = 0;
    s16 num = 0;

    lbl_1_data_0->winSide[0] = -1;
    lbl_1_data_0->winSide[1] = -1;
    lbl_1_data_0->result = 0;
    if ((u32)MgSeqTimerValueGet() == 0) {
        MgSeqModeNext();
        return;
    }
    for (i = 0; i < 2; i++) {
        if (fn_1_1840(i)) {
            num++;
        } else {
            lbl_1_data_0->winSide[lbl_1_data_0->result] = i;
            lbl_1_data_0->result++;
        }
    }
    if (num > 0) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_D4C(s16 mode, s16 frameNo)
{
    s16 i;
    M659PLAYERWORK *work;
    u16 winner;

    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_0->streamNo != -1) {
            HuAudSStreamFadeOut(lbl_1_data_0->streamNo, 100);
            lbl_1_data_0->streamNo = -1;
        }
        for (i = 0; i < 2; i++) {
            fn_1_16A8(i, 0);
            if (!fn_1_1840(i)) {
                fn_1_16A8(i, 1);
            } else {
                fn_1_16A8(i, 0);
                lbl_1_data_0->winner = i;
            }
        }
        switch (lbl_1_data_0->result) {
            case 0:
            case 2:
                winner = MgSeqWinnerSet(-1, -1, -1, -1);
                break;
            case 1:
                work = lbl_1_bss_2C[lbl_1_data_0->winSide[0]]->data;
                winner = MgSeqWinnerSet(work->charNo, -1, -1, -1);
                GWMgCoinBonusSet(work->playerNo, 10);
                break;
        }
    }
}

void fn_1_EF8(s16 mode, s16 frameNo)
{
    s16 i = 0;
    s16 num = 0;
    s32 j;

    if (lbl_1_data_0->result == 0 && lbl_1_data_0->state < 5) {
        lbl_1_data_0->timer = 30;
        lbl_1_data_0->state = 5;
    }
    switch (lbl_1_data_0->state) {
        case 0:
            lbl_1_data_0->state++;
            break;
        case 1:
            WipeCreate(2, 0, 60);
            for (j = 0; j < 60; j++) {
                HuPrcVSleep();
            }
            Hu3DCameraKill(2);
            lbl_1_data_0->state++;
            break;
        case 2:
            fn_1_A8();
            fn_1_3328();
            fn_1_57BC();
            fn_1_660();
            for (j = 0; j < 2; j++) {
                fn_1_1610(j, 1);
            }
            if (lbl_1_data_0->result == 1) {
                fn_1_1790(lbl_1_data_0->winSide[0]);
                fn_1_17E8(lbl_1_data_0->winner);
            }
            lbl_1_data_0->state++;
            break;
        case 3:
            WipeCreate(1, 5, 60);
            for (j = 0; j < 60; j++) {
                HuPrcVSleep();
            }
            lbl_1_data_0->state++;
            break;
        case 4:
            lbl_1_data_0->timer = 0;
            lbl_1_data_0->state++;
        case 5:
            if (lbl_1_data_0->timer > 60.0f) {
                lbl_1_data_0->state++;
            }
            lbl_1_data_0->timer++;
            break;
        case 6:
            MgSeqModeNext();
            break;
    }
}

void fn_1_1408(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_0->result != 0) {
        fn_1_16E4();
    }
}

void fn_1_144C(s16 mode, s16 frameNo) { }

void fn_1_1450(s16 mode, s16 frameNo) { }
