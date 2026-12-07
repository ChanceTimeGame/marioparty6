#include "REL/m657Dll/m657.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* file A: 0x0 - 0x15C0 */
M657WORK lbl_1_bss_0;
M657WORK *lbl_1_data_0 = &lbl_1_bss_0;
float lbl_1_data_4[2][4] = { { 0.0f, 0.0f, 320.0f, 480.0f }, { 0.0f, 320.0f, 320.0f, 480.0f } };
s32 lbl_1_data_24[2] = { 1, 2 };
MGSEQ_PARAM lbl_1_data_2C = { 0, 0, fn_1_B10, fn_1_BD4, fn_1_C74, fn_1_CA0, fn_1_D28, fn_1_1090, fn_1_1564, fn_1_15B8, fn_1_15BC };

void fn_1_0(void)
{
    memset(&lbl_1_bss_0, 0, sizeof(M657WORK));
    lbl_1_data_0->streamNo = -1;
    lbl_1_data_0->state = 0;
    lbl_1_data_0->timer = 0;
}

void fn_1_6C(void) { }

void fn_1_70(void)
{
    lbl_1_data_0->objman = omInitObjMan(160, 0x20000);
    omGameSysInit(lbl_1_data_0->objman);
}

void fn_1_BC(OMOBJMAN *objman)
{
    M657CAMWORK *work = NULL;
    OMOBJ *obj = NULL;
    s32 i = 0;
    s32 grpNo;
    float *vp;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            vp = lbl_1_data_4[grpNo];
            obj = lbl_1_data_0->camObj[grpNo] = omAddObjEx(objman, 0x7FDA, 0, 0, -1, fn_1_428);
            work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657CAMWORK), HU_MEMNUM_OVL);
            obj->data = work;
            memset(work, 0, sizeof(M657CAMWORK));
            work->cameraBit = lbl_1_data_24[grpNo];
            Hu3DCameraCreate(work->cameraBit);
            Hu3DCameraPerspectiveSet(work->cameraBit, 45.0f, 20.0f, 100000.0f, 0.6333333f);
            Hu3DCameraViewportSet(work->cameraBit, vp[1], vp[0], vp[2], vp[3], 0.0f, 1.0f);
            Hu3DCameraScissorSet(work->cameraBit, vp[1], vp[0], 320, 480);
        }
    }
}

void fn_1_258(void)
{
    M657CAMWORK *work = lbl_1_data_0->camObj[0]->data;
    HuVecF target = { 0.0f, 0.0f, -800.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 100000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    work->pos.x = 0.0f;
    work->pos.y = 202.0f;
    work->pos.z = 583.0f;
    Hu3DCameraPosSet(work->cameraBit, work->pos.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
    lbl_1_data_0->camObj[0]->objFunc = fn_1_5C4;
}

void fn_1_3EC(void) { }

void fn_1_3F0(s16 grpNo, OMOBJ *target)
{
    M657CAMWORK *work = lbl_1_data_0->camObj[grpNo]->data;
    work->target = target;
}

void fn_1_428(OMOBJ *obj)
{
    obj->objFunc = fn_1_438;
}

void fn_1_438(OMOBJ *obj)
{
    M657CAMWORK *work = obj->data;
    M657PLAYERWORK *data = work->target->data;
    M657PLAYERWORK *player = data;
    s16 camNo = work->cameraBit - 1;
    HuVecF target;
    HuVecF posA = { 0.0f, 3334.0f, 3549.0f };
    HuVecF posB = { 0.0f, 202.0f, 691.0f };
    float *rate;

    work->pos.x = 0.0f;
    rate = fn_1_2F48(player->grpNo);
    work->pos.y = posA.y + *rate * (posB.y - posA.y);
    work->pos.z = posA.z + *rate * (posB.z - posA.z);
    target = player->pos;
    target.x = 0.0f;
    target.y = player->pos.y / 2.0f;
    target.z = target.z - 800.0f;
    Hu3DCameraPosSet(work->cameraBit, work->pos.x, work->pos.y, work->pos.z, 0.0f, 1.0f, 0.0f, target.x, target.y, target.z);
}

void fn_1_5C4(OMOBJ *obj) { }

void fn_1_5C8(void)
{
    GXColor color = { 255, 255, 255, 255 };
    HuVecF pos = { 0.0f, 3000.0f, 3000.0f };
    HuVecF dir = { 0.3f, -0.8f, 0.3f };
    HuVecF target = { 20.0f, 45.0f, 1000.0f };
    HU3D_LIGHTID lightId;

    lightId = lbl_1_data_0->lightId = Hu3DGLightCreateV(&pos, &dir, (GXColor *)&target);
    Hu3DGLightPointSet(lightId, 1000.0f, 1.0f, GX_DA_MEDIUM);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightColorSet(lightId, color.r, color.g, color.b, color.a);
}

void fn_1_6E0(void) { }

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
    fn_1_70();
    fn_1_BC(lbl_1_data_0->objman);
    fn_1_5C8();
    fn_1_4E58(lbl_1_data_0->objman);
    fn_1_2018(lbl_1_data_0->objman);
    fn_1_15C0(lbl_1_data_0->objman);
    fn_1_3E1C(lbl_1_data_0->objman);
    fn_1_4570(lbl_1_data_0->objman);
    MgSeqCreate(&lbl_1_data_2C);
}

void fn_1_B10(s16 mode, s16 frameNo)
{
    s16 i;
    s32 grpNo;

    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            fn_1_3F0(grpNo, lbl_1_bss_30[grpNo]);
            fn_1_2BE4(grpNo, 0);
        }
    }
    MgSeqModeNext();
}

void fn_1_BD4(s16 mode, s16 frameNo)
{
    s16 i;
    s16 num = 0;

    if (MgSeqFrameNoGet() == 0) {
        lbl_1_data_0->streamNo = HuAudBGMPlay(0x57);
    }
    fn_1_4EE4(0);
    fn_1_4EE4(1);
    for (i = 0; i < 2; i++) {
        if (fn_1_3154(i)) {
            num++;
        }
    }
    if (num >= 2) {
        MgSeqModeNext();
    }
}

void fn_1_C74(s16 mode, s16 frameNo)
{
    fn_1_4EE4(0);
    fn_1_4EE4(1);
}

void fn_1_CA0(s16 mode, s16 frameNo)
{
    s16 i;
    s16 num = 0;

    fn_1_4EE4(0);
    fn_1_4EE4(1);
    for (i = 0; i < 2; i++) {
        if (!fn_1_2EEC(i)) {
            num++;
        }
    }
    if (num == 2 || fn_1_3F2C() == -600) {
        MgSeqModeNext();
    }
}

void fn_1_D28(s16 mode, s16 frameNo)
{
    s32 score[2];
    OMOBJ *obj;
    M657PLAYERWORK *player;
    s16 i;
    u16 winner;

    if (MgSeqFrameNoGet() == 0) {
        s16 charNo[2] = { -1, -1 };
        s16 playerNo[2] = { -1, -1 };
        obj = lbl_1_bss_30[0];
        player = obj->data;
        charNo[0] = player->charNo;
        playerNo[0] = player->playerNo;
        obj = lbl_1_bss_30[1];
        player = obj->data;
        charNo[1] = player->charNo;
        playerNo[1] = player->playerNo;
        if (lbl_1_data_0->streamNo != -1) {
            HuAudSStreamFadeOut(lbl_1_data_0->streamNo, 100);
            lbl_1_data_0->streamNo = -1;
        }
        for (i = 0; i < 2; i++) {
            lbl_1_data_0->winSide[i] = -1;
            score[i] = fn_1_3EEC(i);
        }
        lbl_1_data_0->result = 0;
        if (score[0] + score[1] == 0) {
            winner = MgSeqWinnerSet(charNo[0], charNo[1], -1, -1);
            fn_1_2BE4(0, 1);
            fn_1_2BE4(1, 1);
            lbl_1_data_0->winSide[0] = 0;
            lbl_1_data_0->winSide[1] = 1;
            lbl_1_data_0->result = 2;
        } else if (score[0] == score[1]) {
            winner = MgSeqWinnerSet(-1, -1, -1, -1);
        } else if (abs(score[0]) < abs(score[1])) {
            winner = MgSeqWinnerSet(charNo[0], -1, -1, -1);
            fn_1_2BE4(0, 1);
            lbl_1_data_0->winSide[0] = 0;
            lbl_1_data_0->result = 1;
            lbl_1_data_0->winner = 1;
            GWMgCoinBonusSet(playerNo[0], 10);
            OSReport("winnner : %d\n", playerNo[0]);
        } else {
            winner = MgSeqWinnerSet(charNo[1], -1, -1, -1);
            fn_1_2BE4(1, 1);
            lbl_1_data_0->winSide[0] = 1;
            lbl_1_data_0->result = 1;
            lbl_1_data_0->winner = 0;
            GWMgCoinBonusSet(playerNo[1], 10);
            OSReport("winnner : %d\n", playerNo[1]);
        }
    }
}

void fn_1_1090(s16 mode, s16 frameNo)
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
            for (i = 0; i < 2; i++) {
                if (fn_1_2B64(i)) {
                    num++;
                }
            }
            if (num == 2) {
                lbl_1_data_0->state++;
            }
            break;
        case 1:
            WipeCreate(2, 0, 60);
            for (j = 0; j < 60; j++) {
                HuPrcVSleep();
            }
            Hu3DCameraKill(3);
            lbl_1_data_0->state++;
            break;
        case 2:
            fn_1_258();
            fn_1_5020();
            fn_1_3F54();
            for (j = 0; j < 2; j++) {
                fn_1_2F90(j, 1);
            }
            switch (lbl_1_data_0->result) {
                case 1:
                    fn_1_30FC(lbl_1_data_0->winner);
                    break;
                case 2: {
                    HuVecF posL = { -80.0f, 0.0f, 0.0f };
                    HuVecF posR = { 80.0f, 0.0f, 0.0f };
                    fn_1_306C(0, posL);
                    fn_1_306C(1, posR);
                    break;
                }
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
            break;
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

void fn_1_1564(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        if (lbl_1_data_0->result == 0) {
            fn_1_2C20(0);
        } else {
            fn_1_2C20(1);
        }
    }
}

void fn_1_15B8(s16 mode, s16 frameNo) { }

void fn_1_15BC(s16 mode, s16 frameNo) { }
