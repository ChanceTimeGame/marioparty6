/* m619's first retail file (text 0x0-0xA23C, .rodata 0x0-0x330, .data 0x0-0x118, .bss 0x0-0x10):
   the sequence, the Blooper, the ripples, the drifting objects and the intro boat */
#include "REL/m619Dll/m619.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* The model, created once and linked after that */
#define ModelGet(id, work, no) \
    if ((work)->mdlId[no] < 0) { \
        id = (work)->mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[no], HU_MEMNUM_OVL, HEAP_MODEL)); \
    } \
    else { \
        id = Hu3DModelLink((work)->mdlId[no]); \
    }

#define RandF() ((s32)frandmod(10001) / 10000.0f)

const u16 lbl_1_rodata_10[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_8;
s32 lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    2,
    fn_1_1E8,
    fn_1_250,
    fn_1_B60,
    fn_1_BD0,
    fn_1_D0C,
    fn_1_E84,
    fn_1_11A8,
    fn_1_12B4,
    fn_1_12B8,
};

s32 lbl_1_data_28[33] = {
    DATANUM(DATA_m619, 0x00), DATANUM(DATA_m619, 0x01), DATANUM(DATA_m619, 0x02), DATANUM(DATA_m619, 0x03),
    DATANUM(DATA_m619, 0x05), DATANUM(DATA_m619, 0x04), DATANUM(DATA_m619, 0x06), DATANUM(DATA_m619, 0x07),
    DATANUM(DATA_m619, 0x08), DATANUM(DATA_m619, 0x09), DATANUM(DATA_m619, 0x0A), DATANUM(DATA_m619, 0x0B),
    DATANUM(DATA_m619, 0x0C), DATANUM(DATA_m619, 0x0D), DATANUM(DATA_m619, 0x0E), DATANUM(DATA_m619, 0x0F),
    DATANUM(DATA_m619, 0x10), DATANUM(DATA_m619, 0x11), DATANUM(DATA_m619, 0x12), DATANUM(DATA_m619, 0x13),
    DATANUM(DATA_m619, 0x14), DATANUM(DATA_m619, 0x15), DATANUM(DATA_m619, 0x16), DATANUM(DATA_m619, 0x17),
    DATANUM(DATA_m619, 0x18), DATANUM(DATA_m619, 0x19), DATANUM(DATA_m619, 0x1A), DATANUM(DATA_m619, 0x1B),
    DATANUM(DATA_m619, 0x1C), DATANUM(DATA_m619, 0x1D), DATANUM(DATA_m619, 0x1E), DATANUM(DATA_m619, 0x1F),
    DATANUM(DATA_m619, 0x20),
};

s32 lbl_1_data_AC[1] = { DATANUM(DATA_m619, 0x21) };

static inline float AngleGet(float x, float z)
{
    if (0.0f == z) {
        if (x >= 0.0f) {
            return 1.5707964f;
        }
        else {
            return -1.5707964f;
        }
    }
    return atan2f(x, z);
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
    OMOBJ *obj;
    s32 i;
    M619_WORK *work;

    lbl_1_bss_8 = omInitObjMan(10, 0x1000);
    omGameSysInit(lbl_1_bss_8);
    obj = omAddObjEx(lbl_1_bss_8, 0x65, 0, 0, -1, fn_1_15D0);
    lbl_1_bss_0 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M619_WORK), HU_MEMNUM_OVL);
    work = obj->data;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_8, 0x64, 1, 8, 0, fn_1_A23C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M619_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(0);
    fn_1_1688(work);
    fn_1_12D8(work);
    fn_1_1450(work);
    fn_1_15CC(work);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1E8(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;

    CharEffectLayerSet(6);
    fn_1_182C(work);
    fn_1_1F60(&work->gesso, work);
    fn_1_47A8(work);
    fn_1_8BC4(&work->boat, work);
    MgSeqModeNext();
}

void fn_1_250(s16 mode, s16 frameNo)
{
    HuVecF camPos[2] = { { 0.0f, 730.0f, 2500.0f }, { 0.0f, 1432.89f, 1666.75f } };
    HuVecF camTarget[2] = { { 0.0f, -30.0f, -425.0f }, { 0.0f, -180.0f, -40.0f } };
    HuVecF splashPos = { 0.0f, 0.0f, 0.0f };
    HuVecF lightPos = { 0.0f, 450.0f, 1000.0f };
    HuVecF lightDir;
    GXColor color = { 255, 255, 255, 255 };
    M619_WORK *work = lbl_1_bss_0->data;
    s32 i;
    M619_PLAYER *player;
    HSF_DATA *hsf;
    HSF_MATERIAL *mat;
    s32 num;
    float t;

    switch (work->fadeInMode) {
        case 0:
            MgSeqModeChangeOff();
            if (work->nightF) {
                lightDir.x = -lightPos.x;
                lightDir.y = -lightPos.y;
                lightDir.z = -lightPos.z;
                PSVECNormalize(&lightDir, &lightDir);
                CharLightCreateV(&lightPos, &lightDir, &color);
                CharLightInfinitytSet();
            }
            work->flowF = 1;
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[27]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[0]].hsf;
            }
            num = hsf->materialNum;
            mat = hsf->material;
            for (i = 0; i < num; i++, mat++) {
                work->alpha[0][i] = mat->invAlpha;
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[28]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[1]].hsf;
            }
            num = hsf->materialNum;
            mat = hsf->material;
            for (i = 0; i < num; i++, mat++) {
                work->alpha[1][i] = mat->invAlpha;
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[31]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[19]].hsf;
            }
            num = hsf->materialNum;
            mat = hsf->material;
            for (i = 0; i < num; i++, mat++) {
                work->alpha[2][i] = mat->invAlpha;
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[32]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[20]].hsf;
            }
            num = hsf->materialNum;
            mat = hsf->material;
            for (i = 0; i < num; i++, mat++) {
                work->alpha[3][i] = mat->invAlpha;
            }
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                CharMotionSet(player->charNo, player->motId[7]);
            }
            if (fn_1_E5B8(fn_1_84D8, work)) {
                work->stageMode = 0;
            }
            work->time = 0;
            work->fadeInMode++;
            break;
        case 1:
            work->time++;
            t = work->time / 60.0f;
            fn_1_9320(&work->boat, t);
            fn_1_9454(&work->boat);
            if (work->time >= 30) {
                fn_1_962C(&work->boat, (work->time - 30) / 30.0f);
            }
            if (work->time >= 60) {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                }
                work->fadeInMode++;
            }
            break;
        case 2:
            fn_1_9454(&work->boat);
            fn_1_962C(&work->boat, 1.0f);
            if (work->stageF) {
                work->gesso.time = 0;
                work->time = 0;
                work->fadeInMode++;
            }
            break;
        case 3:
            work->time++;
            fn_1_962C(&work->boat, 1.0f);
            if (work->time == 25) {
                HuAudFXPlay(0x6E1);
                fn_1_E5B8(fn_1_88F0, &work->gesso);
                Hu3DModelAttrReset(work->gesso.mdlId, HU3D_ATTR_DISPOFF);
            }
            if (work->time >= 30) {
                HuAudFXPlay(0x6E2);
                work->time = 0;
                work->fadeInMode++;
            }
            break;
        case 4:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                CharMotionShiftSet(player->charNo, player->motId[6], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                CharFXPlay(player->charNo, 0x245);
            }
            fn_1_A124(&work->gesso.splash, splashPos);
            Hu3DModelAttrSet(work->boat.mdlId[1], HU3D_ATTR_DISPOFF);
            work->fadeInMode++;
        case 5:
            work->time++;
            t = work->time / 60.0f;
            fn_1_962C(&work->boat, 1.0f - t);
            fn_1_9680(&work->boat, t);
            work->camera.pos.y = camPos[0].y * (1.0f - t) + camPos[1].y * t;
            work->camera.pos.z = camPos[0].z * (1.0f - t) + camPos[1].z * t;
            work->camera.target.y = camTarget[0].y * (1.0f - t) + camTarget[1].y * t;
            work->camera.target.z = camTarget[0].z * (1.0f - t) + camTarget[1].z * t;
            work->camera.quake = 90.0f * (1.0f - t);
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[32]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[20]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = t + work->alpha[3][i] * (1.0f - t);
            }
            if (work->time >= 60) {
                Hu3DModelHookReset(work->boat.mdlId[0]);
                Hu3DModelAttrSet(work->boat.mdlId[0], HU3D_ATTR_DISPOFF);
                if (work->nightF) {
                    Hu3DModelAttrSet(work->mdlId[32], HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrSet(work->mdlId[20], HU3D_ATTR_DISPOFF);
                }
                fn_1_9714(work);
                fn_1_E5B8(fn_1_9C44, &work->boat.drop[0]);
                work->time = 0;
                work->fadeInMode++;
            }
            break;
        case 6:
            work->time++;
            if (work->time == 15) {
                fn_1_E5B8(fn_1_9C44, &work->boat.drop[1]);
                work->time = 0;
                work->fadeInMode++;
            }
            break;
        case 7:
            work->time++;
            if (work->time == 15) {
                if (fn_1_E5B8(fn_1_98F0, work)) {
                    work->dropMode = 0;
                }
                work->time = 0;
                work->fadeInMode++;
            }
            break;
        case 8:
            work->time++;
            if (work->time >= 60) {
                MgSeqModeNext();
            }
            break;
    }
    fn_1_952C(&work->boat);
    fn_1_4900(&work->camera);
}

void fn_1_B60(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;

    switch (work->startMode) {
        case 0:
            lbl_1_bss_4 = HuAudBGMPlay(74);
            work->startMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_BD0(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;
    M619_PLAYER *player;
    s32 i;
    s32 num;

    switch (work->mainMode) {
        case 0:
            work->spawn.mode = 1;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->activeF = 1;
                player->limitF = 1;
                player->mode = 0;
            }
            work->mainMode++;
            break;
        case 1:
            num = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (player->outF) {
                    num++;
                }
            }
            if (num >= 3) {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                    player->activeF = 0;
                    player->limitF = 0;
                }
                work->flowF = 0;
                MgSeqModeNext();
            }
            work->gesso.mainTime += 1.0f;
            break;
    }
}

void fn_1_D0C(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;
    s16 charNo[4];
    M619_PLAYER *player;
    s32 i;

    switch (work->finishMode) {
        case 0:
            work->spawn.mode = 0;
            work->flowF = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->activeF = 0;
                player->limitF = 0;
                player->angle = 0.0f;
                if (!player->outF) {
                    work->winF[i] = 1;
                }
                charNo[i] = -1;
            }
            for (i = 0; i < 4; i++) {
                if (work->winF[i]) {
                    charNo[work->winNum] = work->player[i]->charNo;
                    work->winNum++;
                }
            }
            if (work->winNum > 0) {
                fn_1_3C70(work);
                fn_1_7694(work);
            }
            MgSeqWinnerSet(charNo[0], charNo[1], charNo[2], charNo[3]);
            HuAudSStreamFadeOut(lbl_1_bss_4, 100);
            work->finishMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_E84(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;
    M619_PLAYER *player;
    s32 i;
    s32 num;
    float t;

    switch (work->preWinnerMode) {
        case 0:
            MgSeqModeChangeOff();
            if (work->winNum) {
                fn_1_E5B8(fn_1_8A3C, &work->gesso);
                if (fn_1_E5B8(fn_1_7F44, work)) {
                    HuAudFXPlay(0x6E7);
                    work->stageMode = 0;
                }
            }
            work->time = 0;
            work->preWinnerMode++;
        case 1:
            if (work->winNum) {
                if (work->time++ != 0 && work->time >= 45) {
                    work->preWinnerMode++;
                }
            }
            else {
                work->time++;
                if (work->time >= 120) {
                    MgSeqModeNext();
                }
            }
            break;
        case 2:
            num = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->outF) {
                    if (fn_1_E5B8(fn_1_C420, player)) {
                        num++;
                        player->target.x = -600.0f + 1200.0f * num / (work->winNum + 1);
                        player->target.y = 0.0f;
                        player->target.z = 350.0f;
                    }
                }
            }
            work->preWinnerMode++;
        case 3:
            num = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->outF) {
                    num += player->readyF;
                }
            }
            if (num == work->winNum) {
                work->time = 0;
                work->preWinnerMode++;
            }
            break;
        case 4:
            work->time++;
            t = work->time / 60.0f;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->outF) {
                    player->rot.x = -20.0f * t;
                }
            }
            if (work->time >= 60 && !work->stageF) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_11A8(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;
    M619_PLAYER *player;
    s32 i;

    switch (work->winnerMode) {
        case 0:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->outF) {
                    player->mode = 4;
                    CharMotionShiftSet(player->charNo, player->motId[4], 0.0f, 15.0f, HU3D_MOTATTR_NONE);
                    fn_1_E5B8(fn_1_C3B4, player);
                    GWMgCoinBonusSet(player->playerNo, 10);
                }
            }
            work->winnerMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_12B4(s16 mode, s16 frameNo) { }

void fn_1_12B8(s16 mode, s16 frameNo)
{
    M619_WORK *work = lbl_1_bss_0->data;
}

void fn_1_12D8(M619_WORK *work)
{
    Hu3DCameraCreate(lbl_1_rodata_10[0]);
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[0], 30.0f, 20.0f, 10000.0f, 1.2f);
    work->camera.pos.x = 0.0f;
    work->camera.pos.y = 730.0f;
    work->camera.pos.z = 2500.0f;
    work->camera.target.x = 0.0f;
    work->camera.target.y = -30.0f;
    work->camera.target.z = -425.0f;
    work->camera.angle = 0.0f;
    work->camera.quake = 0.0f;
    Hu3DCameraPosSet(lbl_1_rodata_10[0], 0.0f, 1432.89f, 1666.75f, 0.0f, 1.0f, 0.0f, 0.0f, -180.0f, -40.0f);
}

void fn_1_1450(M619_WORK *work)
{
    HuVecF pos = { 0.0f, 2000.0f, 10000.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    HU3D_LIGHTID lightId;

    dir.x = target.x - pos.x;
    dir.y = target.y - pos.y;
    dir.z = target.z - pos.z;
    PSVECNormalize(&dir, &dir);
    if (work->nightF) {
        lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0xAF, 0xAF, 0xAF);
        Hu3DAmbColorSet(0.7f, 0.7f, 0.7f);
        Hu3DShineSet(FALSE);
    }
    else {
        lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0x98, 0x98, 0x98);
        Hu3DAmbColorSet(0.25f, 0.25f, 0.25f);
        Hu3DShineSet(TRUE);
    }
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_15CC(M619_WORK *work) { }

void fn_1_15D0(OMOBJ *obj)
{
    M619_WORK *work = lbl_1_bss_0->data;

    fn_1_6140(&work->spawn);
    obj->objFunc = fn_1_1624;
}

void fn_1_1624(OMOBJ *obj)
{
    M619_WORK *work = lbl_1_bss_0->data;

    fn_1_69E8(&work->spawn);
    fn_1_4278(&work->gesso);
    fn_1_4B44(work);
    fn_1_E070();
    fn_1_535C(work);
    fn_1_77F4(work);
    fn_1_E6AC();
}

void fn_1_1688(M619_WORK *work)
{
    s32 i;

    for (i = 0; i < 33; i++) {
        work->mdlId[i] = -1;
    }
    for (i = 0; i < 1; i++) {
        work->unk1D5E[i] = -1;
    }
    for (i = 0; i < 1; i++) {
        work->anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_AC[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 4; i++) {
        work->player[i] = NULL;
    }
    work->nightF = GWMgTimeGet() == 1;
    work->mainMode = 0;
    work->fadeInMode = 0;
    work->startMode = 0;
    work->preWinnerMode = 0;
    work->finishMode = 0;
    work->winnerMode = 0;
    for (i = 0; i < 4; i++) {
        work->winF[i] = 0;
    }
    work->winNum = 0;
    work->ripple = NULL;
    work->flowF = 0;
    work->time = 0;
    work->stageF = 0;
    work->stageMode = 0;
    work->stageTime = 0;
    fn_1_E514();
    fn_1_E05C();
}

void fn_1_182C(M619_WORK *work)
{
    HU3D_MODELID mdlId;

    if (work->nightF) {
        ModelGet(mdlId, work, 28);
    }
    else {
        ModelGet(mdlId, work, 1);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.2f);
    if (work->nightF) {
        ModelGet(mdlId, work, 27);
    }
    else {
        ModelGet(mdlId, work, 0);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.2f);
    if (work->nightF) {
        ModelGet(mdlId, work, 29);
    }
    else {
        ModelGet(mdlId, work, 2);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    if (work->nightF) {
        ModelGet(mdlId, work, 30);
    }
    else {
        ModelGet(mdlId, work, 18);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->nightF) {
        ModelGet(mdlId, work, 31);
    }
    else {
        ModelGet(mdlId, work, 19);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.04f);
    if (work->nightF) {
        ModelGet(mdlId, work, 32);
    }
    else {
        ModelGet(mdlId, work, 20);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.04f);
}

void fn_1_1F60(M619_GESSO *gesso, M619_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;
    M619_CATCH *catch;
    M619_LEG *leg;

    ModelGet(mdlId, work, 7);
    gesso->mdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, -100.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    Hu3DModelScaleSet(mdlId, 1.0f, 0.75f, 1.0f);
    gesso->time = 0;
    for (i = 0; i < 4; i++) {
        catch = &gesso->catch[i];
        ModelGet(mdlId, work, 15);
        catch->mdlId[0] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DMotionSpeedSet(mdlId, 2.0f);
        ModelGet(mdlId, work, 17);
        catch->mdlId[1] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, -130.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 0.0f, 0.0f, 0.0f);
        catch->mode = 0;
        catch->pos.x = 0.0f;
        catch->pos.y = 0.0f;
        catch->pos.z = 0.0f;
        catch->rot.x = 0.0f;
        catch->rot.y = 0.0f;
        catch->rot.z = 0.0f;
        catch->angle = 180.0f * (s32)frandmod(2);
        catch->player = work->player[i];
        catch->mode = 0;
    }
    for (i = 0; i < 4; i++) {
        leg = &gesso->leg[i];
        ModelGet(mdlId, work, 14);
        leg->mdlId[0] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.5f);
        ModelGet(mdlId, work, 16);
        leg->mdlId[1] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, -130.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 0.0f, 0.0f, 0.0f);
        leg->player = work->player[i];
        leg->radius = 30.0f;
        leg->pos.x = 0.0f;
        leg->pos.y = 0.0f;
        leg->pos.z = 0.0f;
        leg->rot.x = 0.0f;
        leg->rot.y = 0.0f;
        leg->rot.z = 0.0f;
        leg->mode = 102;
        leg->angle = 90.0f * i;
        fn_1_55BC(&leg->ripple, 2.0f, 1);
        fn_1_51EC(&leg->ripple, &leg->pos);
        fn_1_9EEC(&leg->splash, 0);
        leg->endF = 0;
    }
    gesso->mode = 0;
    gesso->mainTime = 0.0f;
    gesso->posY = -400.0f;
    gesso->moveTime = 0;
    gesso->scale = 1.0f;
    gesso->type[0] = frandmod(3);
    gesso->type[1] = (gesso->type[0] + (s32)frandmod(2) + 1) % 3;
    fn_1_9EEC(&gesso->splash, 1);
    fn_1_D9EC(&gesso->effect[0], NULL, NULL);
    fn_1_D9EC(&gesso->effect[1], NULL, NULL);
    fn_1_D9EC(&gesso->effect[2], NULL, NULL);
}

void fn_1_2724(void *arg)
{
    M619_LEG *leg = arg;
    float t;
    float angle;
    float dx;
    float dz;
    float t2D;
    s16 pan;
    HuVecF pos2D;

    switch (leg->mode) {
        case 0:
            if (leg->endF) {
                leg->mode = 102;
                break;
            }
            leg->time = 0;
            leg->rot.y = 360.0f * RandF();
            Hu3DModelAttrReset(leg->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(leg->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(leg->mdlId[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(leg->mdlId[1], 0.0f, 0.0f, 0.0f);
            leg->mode++;
        case 1:
            if (!leg->endF && leg->type == 0 && !leg->player->outF) {
                dx = leg->player->pos.x - leg->pos.x;
                dz = leg->player->pos.z - leg->pos.z;
                if (dx * dx + dz * dz > 9025.0f) {
                    angle = AngleGet(leg->player->pos.x - leg->pos.x, leg->player->pos.z - leg->pos.z);
                    leg->pos.x += 5.5 * sin(angle);
                    leg->pos.z += 5.5 * cos(angle);
                }
            }
            leg->time++;
            t = leg->time / 30.0f;
            Hu3DModelScaleSet(leg->mdlId[0], t, 0.1f * t, t);
            Hu3DModelScaleSet(leg->mdlId[1], t, t, t);
            if (leg->time >= 30) {
                if (leg->endF) {
                    leg->mode = 10;
                }
                else {
                    leg->time = 0;
                    leg->mode++;
                }
            }
            break;
        case 2:
            if (leg->endF) {
                leg->mode = 10;
                break;
            }
            if (leg->type == 0 && !leg->player->outF) {
                dx = leg->player->pos.x - leg->pos.x;
                dz = leg->player->pos.z - leg->pos.z;
                if (dx * dx + dz * dz > 9025.0f) {
                    angle = AngleGet(leg->player->pos.x - leg->pos.x, leg->player->pos.z - leg->pos.z);
                    leg->pos.x += 5.5 * sin(angle);
                    leg->pos.z += 5.5 * cos(angle);
                }
            }
            leg->time++;
            if (leg->time >= 60) {
                Hu3D3Dto2D(&leg->pos, lbl_1_rodata_10[0], &pos2D);
                t2D = pos2D.x / 576.0f;
                if (t2D >= 0.0f && t2D <= 1.0f) {
                    pan = (s32)(64.0f * t2D) + 32;
                    HuAudFXPlayPan(0x6E6, pan);
                }
                leg->time = 0;
                leg->mode++;
            }
            break;
        case 3:
            leg->time++;
            t = 0.1f + 0.9f * (leg->time / 15.0f);
            Hu3DModelScaleSet(leg->mdlId[0], 1.0f, t, 1.0f);
            if (leg->time == 8) {
                if (!leg->endF) {
                    leg->coll.type = 1;
                }
                fn_1_5774(&leg->ripple);
                fn_1_A124(&leg->splash, leg->pos);
            }
            if (leg->time >= 15) {
                if (leg->endF) {
                    leg->mode = 100;
                }
                else {
                    leg->time = 0;
                    leg->mode++;
                }
            }
            break;
        case 4:
            if (leg->endF) {
                leg->mode = 100;
                break;
            }
            leg->time++;
            if (leg->time >= 120) {
                leg->time = 0;
                if (leg->type == 0) {
                    leg->mode = 200;
                }
                else if (leg->type == 1) {
                    leg->mode = 300;
                }
                else {
                    leg->mode = 400;
                }
            }
            break;
        case 10:
            leg->time = 0;
            leg->mode++;
        case 11:
            leg->time++;
            t = 1.0f - leg->time / 15.0f;
            Hu3DModelScaleSet(leg->mdlId[0], t, 0.1f * t, t);
            Hu3DModelScaleSet(leg->mdlId[1], t, t, t);
            if (leg->time >= 15) {
                Hu3DModelAttrSet(leg->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(leg->mdlId[1], HU3D_ATTR_DISPOFF);
                leg->mode = 102;
            }
            break;
        case 100:
            leg->time = 0;
            leg->mode++;
        case 101:
            leg->time++;
            t = leg->time / 30.0f;
            leg->pos.y = -250.0f * t - 130.0f;
            if (leg->time == 10) {
                leg->coll.type = 2;
                fn_1_5780(&leg->ripple);
            }
            if (leg->time >= 30) {
                Hu3DModelAttrSet(leg->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(leg->mdlId[1], HU3D_ATTR_DISPOFF);
                leg->mode++;
            }
            break;
        case 102:
            break;
        case 200:
            if (leg->endF) {
                leg->mode = 100;
                break;
            }
            leg->time++;
            if (!leg->player->outF) {
                dx = leg->player->pos.x - leg->pos.x;
                dz = leg->player->pos.z - leg->pos.z;
                if (dx * dx + dz * dz > 9025.0f) {
                    angle = AngleGet(leg->player->pos.x - leg->pos.x, leg->player->pos.z - leg->pos.z);
                    leg->pos.x += 5.5 * sin(angle);
                    leg->pos.z += 5.5 * cos(angle);
                }
                else {
                    leg->mode = 100;
                }
            }
            if (leg->time >= 120) {
                leg->time = 0;
                leg->mode++;
            }
            break;
        case 201:
            leg->time++;
            if (!leg->player->outF) {
                dx = leg->player->pos.x - leg->pos.x;
                dz = leg->player->pos.z - leg->pos.z;
                if (dx * dx + dz * dz > 9025.0f) {
                    angle = AngleGet(dx, dz);
                    leg->pos.x += 5.5 * sin(angle);
                    leg->pos.z += 5.5 * cos(angle);
                }
                else {
                    leg->mode = 101;
                }
            }
            t = leg->time / 30.0f;
            leg->pos.y = -250.0f * t - 130.0f;
            if (leg->time == 10) {
                leg->coll.type = 2;
                fn_1_5780(&leg->ripple);
            }
            if (leg->time >= 30) {
                Hu3DModelAttrSet(leg->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(leg->mdlId[1], HU3D_ATTR_DISPOFF);
                leg->mode = 102;
            }
            break;
        case 300:
            if (leg->endF) {
                leg->mode = 100;
                break;
            }
            leg->time++;
            t = leg->time / 120.0f;
            leg->angle += 1.0f;
            while (leg->angle > 180.0f) {
                leg->angle -= 360.0f;
            }
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = (400.0f + 200.0f * t) * sin(angle);
            leg->pos.z = (400.0f + 200.0f * t) * cos(angle);
            if (leg->time >= 120) {
                leg->time = 0;
                leg->mode++;
            }
            break;
        case 301:
            leg->time++;
            t = leg->time / 30.0f;
            leg->pos.y = -250.0f * t - 130.0f;
            leg->angle += 1.0f;
            while (leg->angle > 180.0f) {
                leg->angle -= 360.0f;
            }
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = 600.0 * sin(angle);
            leg->pos.z = 600.0 * cos(angle);
            if (leg->time == 10) {
                leg->coll.type = 2;
                fn_1_5780(&leg->ripple);
            }
            if (leg->time >= 30) {
                Hu3DModelAttrSet(leg->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(leg->mdlId[1], HU3D_ATTR_DISPOFF);
                leg->mode = 102;
            }
            break;
        case 400:
            if (leg->endF) {
                leg->mode = 100;
                break;
            }
            leg->time++;
            t = leg->time / 120.0f;
            leg->angle += 1.0f;
            while (leg->angle > 180.0f) {
                leg->angle -= 360.0f;
            }
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = (400.0f - 200.0f * t) * sin(angle);
            leg->pos.z = (400.0f - 200.0f * t) * cos(angle);
            if (leg->time >= 120) {
                leg->time = 0;
                leg->mode++;
            }
            break;
        case 401:
            leg->time++;
            t = leg->time / 30.0f;
            leg->pos.y = -250.0f * t - 130.0f;
            leg->angle += 1.0f;
            while (leg->angle > 180.0f) {
                leg->angle -= 360.0f;
            }
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = 200.0 * sin(angle);
            leg->pos.z = 200.0 * cos(angle);
            if (leg->time == 10) {
                leg->coll.type = 2;
                fn_1_5780(&leg->ripple);
            }
            if (leg->time >= 30) {
                Hu3DModelAttrSet(leg->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(leg->mdlId[1], HU3D_ATTR_DISPOFF);
                leg->mode = 102;
            }
            break;
    }
    leg->rot.y -= 0.3f;
}

s32 fn_1_39E8(void *arg)
{
    M619_LEG *leg = arg;

    Hu3DModelPosSetV(leg->mdlId[0], &leg->pos);
    Hu3DModelRotSetV(leg->mdlId[0], &leg->rot);
    Hu3DModelPosSet(leg->mdlId[1], leg->pos.x, -130.0f, leg->pos.z);
    return leg->mode == 102;
}

void fn_1_3A5C(M619_COLL *coll, M619_COLL *other, float dist)
{
    float angle;
    float dx;
    float dz;

    switch (other->type) {
        case 1:
        case 2:
            dz = other->posP->z - coll->posP->z;
            dx = other->posP->x - coll->posP->x;
            angle = AngleGet(dx, dz);
            coll->vel.x -= 0.5f * dist * sin(angle);
            coll->vel.z -= 0.5f * dist * cos(angle);
            break;
        case 0:
        case 3:
        case 4:
            break;
    }
}

void fn_1_3BFC(M619_LEG *leg, s32 type)
{
    fn_1_E508(&leg->coll, leg->radius, 2);
    fn_1_E43C(&leg->coll, leg, fn_1_2724, fn_1_39E8, fn_1_3A5C, &leg->pos);
    leg->mode = 0;
    leg->type = type;
}

void fn_1_3C70(M619_WORK *work)
{
    M619_LEG *leg;
    s32 i;

    for (i = 0; i < 4; i++) {
        leg = &work->gesso.leg[i];
        leg->endF = 1;
        leg->coll.type = 2;
    }
}

s32 fn_1_3CBC(void *arg)
{
    s32 result = 0;
    M619_CATCH *catch = arg;
    float t;
    float t2D;
    s16 pan;
    HuVecF pos2D;

    switch (catch->mode) {
        case 0:
            Hu3DModelAttrReset(catch->mdlId[1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(catch->mdlId[1], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(catch->mdlId[1], HU3D_MOTATTR_LOOP);
            catch->time = 0;
            catch->mode++;
        case 1:
            catch->time++;
            t = catch->time / 10.0f;
            Hu3DModelScaleSet(catch->mdlId[1], t, t, t);
            catch->pos.x = catch->player->pos.x;
            catch->pos.z = catch->player->pos.z;
            catch->rot.y = catch->player->rot.y + catch->angle;
            if (catch->time >= 10) {
                catch->mode++;
            }
            break;
        case 2:
            Hu3D3Dto2D(&catch->pos, lbl_1_rodata_10[0], &pos2D);
            t2D = pos2D.x / 576.0f;
            if (t2D >= 0.0f && t2D <= 1.0f) {
                pan = (s32)(64.0f * t2D) + 32;
                HuAudFXPlayPan(0x6E6, pan);
            }
            Hu3DModelAttrReset(catch->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(catch->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(catch->mdlId[0], HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(catch->mdlId[0], 0.0f);
            catch->time = 0;
            catch->mode++;
        case 3:
            catch->time++;
            t = catch->time / 15.0f;
            catch->pos.y = -200.0f * (1.0f - t) - 300.0f;
            catch->pos.x = catch->player->pos.x;
            catch->pos.z = catch->player->pos.z;
            catch->rot.y = catch->player->rot.y + catch->angle;
            if (catch->time >= 15) {
                catch->mode++;
            }
            break;
        case 4:
            CharFXPlay(catch->player->charNo, 0x240);
            Hu3DModelHookSet(catch->mdlId[0], "db_gesso", catch->player->mdlId);
            fn_1_C1E8(catch->player, catch->angle);
            catch->time = 0;
            catch->mode++;
        case 5:
            catch->time++;
            t = catch->time / 60.0f;
            catch->pos.y = 50.0 * sin(M_PI * t) - 300.0;
            catch->rot.y += 3.0f;
            if (catch->time >= 60) {
                catch->time = 0;
                catch->mode++;
            }
            break;
        case 6:
            catch->time++;
            t = catch->time / 15.0f;
            catch->rot.y += 3.0f;
            catch->pos.y = -150.0f * t - 300.0f;
            if (catch->time >= 15) {
                catch->time = 0;
                catch->mode++;
            }
            break;
        case 7:
            catch->time++;
            t = catch->time / 15.0f;
            catch->pos.y = -150.0f * t - 150.0f - 300.0f;
            catch->rot.y += 3.0f;
            if (catch->time >= 15) {
                catch->mode++;
            }
            break;
        case 8:
            Hu3DModelAttrSet(catch->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(catch->mdlId[1], HU3D_ATTR_DISPOFF);
            result = 1;
            break;
    }
    Hu3DModelPosSetV(catch->mdlId[0], &catch->pos);
    Hu3DModelRotSetV(catch->mdlId[0], &catch->rot);
    Hu3DModelPosSet(catch->mdlId[1], catch->pos.x, -130.0f, catch->pos.z);
    Hu3DModelRotSetV(catch->mdlId[1], &catch->rot);
    return result;
}

void fn_1_4278(M619_GESSO *gesso)
{
    float t;
    float time;
    float y;
    float scale;

    gesso->time++;
    gesso->time %= 300;
    time = gesso->time / 299.0f;
    t = 0.5 * (1.0 + sin(2.0 * (M_PI * time)));
    y = 100.0f * t + gesso->posY;
    Hu3DModelPosSet(gesso->mdlId, 0.0f, y, 0.0f);
    scale = (0.75f + 0.25f * t) * gesso->scale;
    Hu3DModelScaleSet(gesso->mdlId, gesso->scale, scale, gesso->scale);
    switch (gesso->mode) {
        case 0:
            if (gesso->mainTime >= 600.0f) {
                fn_1_449C(gesso, gesso->type[0]);
                gesso->mode++;
            }
            break;
        case 1:
            if (gesso->mainTime >= 1200.0f) {
                fn_1_449C(gesso, gesso->type[1]);
                gesso->mode++;
            }
            break;
        case 2:
            break;
    }
}

void fn_1_449C(M619_GESSO *gesso, s32 type)
{
    M619_LEG *leg;
    s32 i;
    float angle;

    for (i = 0; i < 4; i++) {
        leg = &gesso->leg[i];
        if (type == 0) {
            if (!leg->player->outF) {
                fn_1_3BFC(leg, type);
                leg->pos.x = leg->player->pos.x;
                leg->pos.y = -130.0f;
                leg->pos.z = leg->player->pos.z;
            }
        }
        else if (type == 1) {
            fn_1_3BFC(leg, type);
            leg->angle = 45.0f + 90.0f * i;
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = 400.0 * sin(angle);
            leg->pos.y = -130.0f;
            leg->pos.z = 400.0 * cos(angle);
        }
        else {
            fn_1_3BFC(leg, type);
            leg->angle = 45.0f + 90.0f * i;
            angle = M_PI * leg->angle / 180.0;
            leg->pos.x = 400.0 * sin(angle);
            leg->pos.y = -130.0f;
            leg->pos.z = 400.0 * cos(angle);
        }
    }
}

void fn_1_47A8(M619_WORK *work)
{
    s32 i;
    HU3D_MODELID mdlId;

    for (i = 0; i < 4; i++) {
        ModelGet(mdlId, work, 3);
        work->player[i]->ring.mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(mdlId, 0.85f, 0.85f, 0.85f);
        Hu3DMotionSpeedSet(mdlId, 0.5f);
    }
}

void fn_1_4900(M619_CAMERA *camera)
{
    HuVecF dir;
    HuVecF camUp;
    HuVecF side;
    HuVecF target;
    HuVecF pos;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    camera->angle += 80.0f;
    while (camera->angle >= 180.0f) {
        camera->angle -= 360.0f;
    }
    target.x = camera->target.x;
    target.y = camera->target.y + 10.0 * sin(M_PI * camera->quake / 180.0) * sin(M_PI * camera->angle / 180.0);
    target.z = camera->target.z;
    pos.x = camera->pos.x;
    pos.y = camera->pos.y + 10.0 * sin(M_PI * camera->quake / 180.0) * sin(M_PI * camera->angle / 180.0);
    pos.z = camera->pos.z;
    PSVECSubtract(&camera->pos, &camera->target, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], pos.x, pos.y, pos.z, camUp.x, camUp.y, camUp.z, target.x, target.y, target.z);
}

s32 fn_1_4B44(M619_WORK *work)
{
    M619_PLAYER *player;
    M619_COM *com;
    M619_LEG *leg;
    M619_OBJ *obj;
    s32 i;
    s32 j;
    float distSq;
    float angle;

    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->limitF) {
            distSq = player->pos.x * player->pos.x + player->pos.z * player->pos.z;
            if (distSq > 302500.0f) {
                angle = AngleGet(player->pos.x, player->pos.z);
                player->pos.x = 550.0 * sin(angle);
                player->pos.z = 550.0 * cos(angle);
            }
            else if (distSq < 60025.0f) {
                if (!player->outF) {
                    fn_1_C194(player);
                    fn_1_E5B8(fn_1_3CBC, &work->gesso.catch[i]);
                }
            }
            else if (distSq < 38025.0f) {
                angle = AngleGet(player->pos.x, player->pos.z);
                player->pos.x = 195.0 * sin(angle);
                player->pos.z = 195.0 * cos(angle);
            }
        }
        if (player->comF) {
            com = &player->com;
            distSq = com->pos.x * com->pos.x + com->pos.z * com->pos.z;
            if (distSq > 302500.0f) {
                angle = AngleGet(com->pos.x, com->pos.z);
                com->pos.x = 550.0 * sin(angle);
                com->pos.z = 550.0 * cos(angle);
            }
            else if (distSq < 60025.0f) {
                angle = AngleGet(com->pos.x, com->pos.z);
                com->pos.x = 245.0 * sin(angle);
                com->pos.z = 245.0 * cos(angle);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            obj = &work->spawn.obj[i][j];
            if (obj->activeF) {
                distSq = obj->pos.x * obj->pos.x + obj->pos.z * obj->pos.z;
                if (distSq < (130.0f + obj->radius) * (130.0f + obj->radius)) {
                    fn_1_74E0(obj);
                    fn_1_E4A4(&obj->coll);
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        leg = &work->gesso.leg[i];
        if (leg->mode != 102) {
            distSq = leg->pos.x * leg->pos.x + leg->pos.z * leg->pos.z;
            if (distSq < 40000.0f) {
                angle = AngleGet(leg->pos.x, leg->pos.z);
                leg->pos.x = 200.0 * sin(angle);
                leg->pos.z = 200.0 * cos(angle);
            }
        }
    }
}

void fn_1_51EC(M619_RIPPLE *ripple, HuVecF *posP)
{
    M619_WORK *work = lbl_1_bss_0->data;

    ripple->next = work->ripple;
    ripple->prev = NULL;
    work->ripple = ripple;
    if (ripple->next) {
        ripple->next->prev = ripple;
    }
    ripple->posP = posP;
    ripple->time = 0;
    ripple->activeF = 0;
    ripple->pos[0] = *posP;
    ripple->pos[1] = *posP;
    ripple->pos[2] = *posP;
    Hu3DModelPosSetV(ripple->mdlId[0], &ripple->pos[0]);
    Hu3DModelPosSetV(ripple->mdlId[1], &ripple->pos[1]);
    Hu3DModelPosSetV(ripple->mdlId[2], &ripple->pos[2]);
}

void fn_1_52E0(M619_RIPPLE *ripple)
{
    M619_WORK *work = lbl_1_bss_0->data;

    if (ripple->prev) {
        ripple->prev->next = ripple->next;
    }
    else {
        work->ripple = ripple->next;
    }
    if (ripple->next) {
        ripple->next->prev = ripple->prev;
        ripple->next = NULL;
        if (ripple->prev) {
            ripple->prev = NULL;
        }
    }
}

void fn_1_535C(M619_WORK *work)
{
    M619_RIPPLE *ripple;
    s32 i;
    float distSq;

    for (ripple = work->ripple; ripple; ripple = ripple->next) {
        if (ripple->activeF) {
            if (ripple->time % 20 == 0) {
                i = ripple->time / 20;
                Hu3DModelAttrReset(ripple->mdlId[i], HU3D_ATTR_DISPOFF);
                ripple->pos[i].x = ripple->posP->x;
                ripple->pos[i].y = 0.0f;
                ripple->pos[i].z = ripple->posP->z;
                Hu3DMotionTimeSet(ripple->mdlId[i], 0.0f);
            }
            if (ripple->time <= 40) {
                ripple->time++;
            }
        }
        for (i = 0; i < 3; i++) {
            if (Hu3DMotionEndCheck(ripple->mdlId[i])) {
                ripple->pos[i].x = ripple->posP->x;
                ripple->pos[i].y = 0.0f;
                ripple->pos[i].z = ripple->posP->z;
                Hu3DMotionTimeSet(ripple->mdlId[i], 0.0f);
                if (!ripple->activeF) {
                    Hu3DModelAttrSet(ripple->mdlId[i], HU3D_ATTR_DISPOFF);
                }
            }
            else {
                distSq = ripple->pos[i].x * ripple->pos[i].x + ripple->pos[i].z * ripple->pos[i].z;
                if (distSq < 378225.0f) {
                    fn_1_5794(&ripple->pos[i]);
                }
            }
            Hu3DModelPosSetV(ripple->mdlId[i], &ripple->pos[i]);
        }
    }
}

void fn_1_55BC(M619_RIPPLE *ripple, float scale, s32 type)
{
    M619_WORK *work = lbl_1_bss_0->data;
    s32 i;
    HU3D_MODELID mdlId;

    for (i = 0; i < 3; i++) {
        ModelGet(mdlId, work, type + 5);
        ripple->mdlId[i] = mdlId;
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(mdlId, 20.0f * i);
        Hu3DModelScaleSet(mdlId, scale, scale, scale);
    }
}

void fn_1_5774(M619_RIPPLE *ripple)
{
    ripple->activeF = 1;
}

void fn_1_5780(M619_RIPPLE *ripple)
{
    ripple->activeF = 0;
    ripple->time = 0;
}

void fn_1_5794(HuVecF *pos)
{
    M619_WORK *work = lbl_1_bss_0->data;
    float angle;
    float distSq;
    float speed;

    if (work->flowF) {
        angle = AngleGet(pos->x, pos->z);
        distSq = pos->x * pos->x + pos->z * pos->z;
        speed = 2.0 * M_PI * sqrtf(distSq) / 600.0;
        pos->x += 2.0 * sin(M_PI + angle) - speed * sin(M_PI / 2 + angle);
        pos->z += 2.0 * cos(M_PI + angle) - speed * cos(M_PI / 2 + angle);
    }
}

void fn_1_5A80(M619_OBJ *obj, s32 type)
{
    M619_WORK *work = lbl_1_bss_0->data;
    s32 bigF;
    HU3D_MODELID mdlId;
    float radius[2] = { 70.71068f, 75.0f };
    float speed[2] = { 0.6f, 0.9f };

    bigF = type == 2;
    ModelGet(mdlId, work, bigF + 10);
    obj->mdlId[0] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    if (bigF) {
        Hu3DModelScaleSet(mdlId, 0.75f, 0.75f, 0.75f);
    }
    ModelGet(mdlId, work, bigF + 12);
    obj->mdlId[1] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    if (bigF) {
        Hu3DModelScaleSet(mdlId, 0.75f, 0.75f, 0.75f);
        Hu3DMotionSpeedSet(mdlId, 0.5f);
    }
    else {
        Hu3DMotionSpeedSet(mdlId, 0.25f);
    }
    if (bigF) {
        ModelGet(mdlId, work, 3);
    }
    else {
        ModelGet(mdlId, work, 4);
    }
    obj->mdlId[2] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    if (bigF) {
        Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    }
    obj->activeF = 0;
    obj->type = type;
    obj->speed = speed[bigF];
    obj->blinkTime = 0;
    obj->radius = radius[bigF];
    fn_1_55BC(&obj->ripple, 2.0f * (obj->radius / 50.0f), 1);
    fn_1_51EC(&obj->ripple, &obj->pos);
}

void fn_1_6140(M619_SPAWN *spawn)
{
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            fn_1_5A80(&spawn->obj[i][j], i);
        }
    }
    fn_1_61DC(spawn);
    fn_1_6290(spawn);
    spawn->time = 0;
    spawn->mode = 0;
}

void fn_1_61DC(M619_SPAWN *spawn)
{
    s32 i;
    s32 a;
    s32 b;
    s32 tmp;

    for (i = 0; i < 4; i++) {
        spawn->dir[i] = i;
    }
    for (i = 0; i < 4; i++) {
        a = frandmod(4);
        b = frandmod(4);
        tmp = spawn->dir[a];
        spawn->dir[a] = spawn->dir[b];
        spawn->dir[b] = tmp;
    }
    spawn->dirNo = 0;
}

void fn_1_6290(M619_SPAWN *spawn)
{
    s32 i;
    s32 a;
    s32 b;
    s32 tmp;

    for (i = 0; i < 3; i++) {
        spawn->type[i] = i;
    }
    for (i = 0; i < 3; i++) {
        a = frandmod(3);
        b = frandmod(3);
        tmp = spawn->type[a];
        spawn->type[a] = spawn->type[b];
        spawn->type[b] = tmp;
    }
    spawn->typeNo = 0;
}

void fn_1_6344(M619_SPAWN *spawn)
{
    s32 type = spawn->type[spawn->typeNo];
    s32 dir = spawn->dir[spawn->dirNo];
    M619_OBJ *obj = spawn->obj[type];
    s32 i;
    float angle;

    for (i = 0; i < 8; i++, obj++) {
        if (!obj->activeF) {
            obj->activeF = 1;
            angle = M_PI * (90.0f * dir) / 180.0;
            obj->pos.x = 1100.0 * sin(angle);
            obj->pos.y = 0.0f;
            obj->pos.z = 1100.0 * cos(angle);
            obj->push.x = 0.0f;
            obj->push.y = 0.0f;
            obj->push.z = 0.0f;
            obj->rotV = 0.0f;
            if (dir == 0 || dir == 2) {
                obj->pos.x += 100.0f * (s32)frandmod(3) - 100.0f;
                obj->velX = 0.0f;
                if (dir == 0) {
                    obj->velZ = -2.0f * obj->speed;
                }
                else {
                    obj->velZ = 2.0f * obj->speed;
                }
            }
            else {
                obj->pos.z += 100.0f * (s32)frandmod(3) - 100.0f;
                obj->velZ = 0.0f;
                if (dir == 1) {
                    obj->velX = -2.0f * obj->speed;
                }
                else {
                    obj->velX = 2.0f * obj->speed;
                }
            }
            obj->rand = 1.0f + 0.2f * (RandF() - 0.5f);
            obj->rot.y = 360.0f * RandF();
            if (obj->type == 2) {
                obj->rot.x = 10.0f * RandF();
            }
            else {
                obj->rot.x = 17.5f * RandF();
            }
            obj->rot.z = 0.0f;
            obj->angle = 0.0f;
            obj->angleV = M_PI * (360.0 / (90.0 + 30.0 * RandF())) / 180.0;
            obj->inF = 0;
            obj->time = 0;
            Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
            fn_1_E508(&obj->coll, obj->radius, 3);
            fn_1_E43C(&obj->coll, obj, fn_1_6A8C, fn_1_7058, fn_1_70E0, &obj->pos);
            fn_1_5774(&obj->ripple);
            spawn->typeNo++;
            spawn->dirNo++;
            if (spawn->typeNo >= 3) {
                fn_1_6290(spawn);
            }
            if (spawn->dirNo >= 4) {
                fn_1_61DC(spawn);
            }
            break;
        }
    }
}

void fn_1_69E8(M619_SPAWN *spawn)
{
    switch (spawn->mode) {
        case 0:
            break;
        case 1:
            spawn->time++;
            if (spawn->time > 60) {
                spawn->time = 0;
                spawn->mode++;
            }
            break;
        case 2:
            spawn->time++;
            if (spawn->time > 75) {
                fn_1_6344(spawn);
                spawn->time = 0;
            }
            break;
    }
}

void fn_1_6A8C(void *arg)
{
    M619_OBJ *obj = arg;
    float angle;
    float distSq;
    float speed;

    angle = AngleGet(obj->pos.x, obj->pos.z);
    distSq = obj->pos.x * obj->pos.x + obj->pos.z * obj->pos.z;
    if (distSq < 378225.0f) {
        speed = 2.0 * M_PI * sqrtf(distSq) / 600.0;
        obj->pos.x += obj->speed * (2.0 * sin(M_PI + angle)) - speed * sin(M_PI / 2 + angle);
        obj->pos.z += obj->speed * (2.0 * cos(M_PI + angle)) - speed * cos(M_PI / 2 + angle);
        if (obj->inF == 0) {
            obj->inF = 1;
            obj->time = 60;
        }
    }
    else {
        if (obj->inF == 1) {
            obj->velX = 2.0 * sin(M_PI + angle);
            obj->velZ = 2.0 * cos(M_PI + angle);
            obj->inF = 0;
        }
        obj->pos.x += obj->velX;
        obj->pos.z += obj->velZ;
    }
    obj->rot.y -= 360.0f * obj->rand / 600.0f;
    obj->angle += obj->angleV;
    while (obj->angle > M_PI) {
        obj->angle -= 2.0 * M_PI;
    }
    if (obj->type == 2) {
        obj->pos.y = obj->rand * (22.5 * sin(obj->angle)) - 10.0;
    }
    else {
        obj->pos.y = obj->rand * (7.5 * sin(obj->angle)) - 5.0;
    }
    if (obj->time > 0) {
        obj->time--;
        speed = obj->time / 60.0f;
        obj->rot.y -= 5.0f * (speed * speed);
    }
    obj->rotV *= 0.98f;
    if (obj->rotV > 10.0f) {
        obj->rotV = 10.0f;
    }
    if (obj->rotV < -10.0f) {
        obj->rotV = -10.0f;
    }
    obj->rot.y += obj->rotV;
    obj->pos.x += obj->push.x;
    obj->pos.z += obj->push.z;
    obj->push.x *= 0.9f;
    obj->push.z *= 0.9f;
}

s32 fn_1_7058(void *arg)
{
    M619_OBJ *obj = arg;
    s32 result = 0;

    Hu3DModelPosSetV(obj->mdlId[0], &obj->pos);
    Hu3DModelRotSetV(obj->mdlId[0], &obj->rot);
    Hu3DModelPosSet(obj->mdlId[2], obj->pos.x, 0.0f, obj->pos.z);
    if (obj->activeF == 0) {
        fn_1_74E0(obj);
        result = 1;
    }
    return result;
}

void fn_1_70E0(M619_COLL *coll, M619_COLL *other, float dist)
{
    M619_OBJ *obj = coll->owner;
    M619_LEG *leg;
    float angle;
    float magSq;
    float magSq2;

    switch (other->type) {
        case M619_COLL_LEG:
            angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
            coll->vel.x -= dist * sin(angle);
            coll->vel.z -= dist * cos(angle);
            obj->push.x += 0.1f * coll->vel.x;
            obj->push.z += 0.1f * coll->vel.z;
            leg = other->owner;
            if (leg->type) {
                magSq = (coll->posP->x * coll->posP->x) + (coll->posP->z * coll->posP->z);
                magSq2 = (other->posP->x * other->posP->x) + (other->posP->z * other->posP->z);
                if (magSq < magSq2) {
                    obj->rotV = 20.0f * (1.0f - (magSq / magSq2));
                }
                else {
                    obj->rotV = -20.0f * (1.0f - (magSq2 / magSq));
                }
            }
            break;
        case M619_COLL_PLAYER:
        case M619_COLL_OBJ:
            angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
            coll->vel.x -= 0.5f * dist * sin(angle);
            coll->vel.z -= 0.5f * dist * cos(angle);
            break;
        case 2:
        case M619_COLL_COM:
            break;
    }
    if (other->type == M619_COLL_PLAYER) {
        obj->activeF = 0;
    }
}

void fn_1_74E0(M619_OBJ *obj)
{
    HuVecF pos2D;
    float posX;
    s16 pan;

    obj->activeF = 0;
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    fn_1_5780(&obj->ripple);
    if (fn_1_E5B8(fn_1_7640, obj)) {
        Hu3DModelPosSetV(obj->mdlId[1], &obj->pos);
        Hu3DModelRotSetV(obj->mdlId[1], &obj->rot);
        Hu3DMotionTimeSet(obj->mdlId[1], 0.0f);
        Hu3DModelAttrReset(obj->mdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(obj->mdlId[1], HU3D_MOTATTR_PAUSE);
        Hu3D3Dto2D(&obj->pos, lbl_1_rodata_10[0], &pos2D);
        posX = pos2D.x / 576.0f;
        if (posX >= 0.0f && posX <= 1.0f) {
            pan = (s32)(64.0f * posX) + 32;
            HuAudFXPlayPan(0x6E5, pan);
        }
    }
}

s32 fn_1_7640(void *arg)
{
    M619_OBJ *obj = arg;

    if (Hu3DMotionEndCheck(obj->mdlId[1])) {
        Hu3DModelAttrSet(obj->mdlId[1], HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

void fn_1_7694(M619_WORK *work)
{
    s32 i;
    s32 j;
    M619_OBJ *obj;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 8; j++) {
            obj = &work->spawn.obj[i][j];
            if (obj->activeF) {
                obj->activeF = 0;
                fn_1_5780(&obj->ripple);
                fn_1_E4A4(&obj->coll);
                fn_1_E5B8(fn_1_7748, obj);
            }
        }
    }
}

s32 fn_1_7748(void *arg)
{
    M619_OBJ *obj = arg;

    obj->blinkTime++;
    if (obj->blinkTime & 1) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    }
    else {
        Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(obj->mdlId[2], HU3D_ATTR_DISPOFF);
    }
    if (obj->blinkTime >= 90) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId[2], HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

void fn_1_77F4(M619_WORK *work)
{
    s32 i;
    M619_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->walkTime) {
            Hu3DModelObjPosGet(player->mdlId, player->hookName[0], &player->hookPos[0]);
            if (player->hookUpF[0]) {
                if (player->hookPos[0].y < 0.0f) {
                    player->hookUpF[0] = 0;
                    fn_1_C890(&player->effect[0]);
                }
            }
            else {
                if (player->hookPos[0].y >= 0.0f) {
                    player->hookUpF[0] = 1;
                }
            }
            Hu3DModelObjPosGet(player->mdlId, player->hookName[1], &player->hookPos[1]);
            if (player->hookUpF[1]) {
                if (player->hookPos[1].y < 0.0f) {
                    player->hookUpF[1] = 0;
                    fn_1_C890(&player->effect[1]);
                }
            }
            else {
                if (player->hookPos[1].y >= 0.0f) {
                    player->hookUpF[1] = 1;
                }
            }
        }
    }
}

void fn_1_792C(M619_COM *com, M619_PLAYER *player)
{
    float scale[4] = { 0.75f, 1.0f, 1.25f, 1.5f };
    float radius;

    if (player->comF) {
        radius = 130.0f * scale[player->comDif];
        com->player = player;
        com->pos = player->pos;
        com->hitF = 0;
        fn_1_E508(&com->coll, radius, M619_COLL_COM);
        fn_1_E43C(&com->coll, com, fn_1_7A20, fn_1_7D64, fn_1_7D84, &com->pos);
    }
}

void fn_1_7A20(void *arg)
{
    M619_COM *com = arg;
    M619_WORK *work = lbl_1_bss_0->data;
    float speed[4] = { 0.1f, 0.3f, 6.0f, 7.0f };
    float angle;
    float turn;

    if (com->player->activeF) {
        angle = AngleGet(com->pos.x, com->pos.z);
        turn = 5.0 + ((2.0 * M_PI * sqrtf((com->pos.x * com->pos.x) + (com->pos.z * com->pos.z))) / 600.0);
        com->pos.x += (speed[com->player->comDif] * sin(angle)) - (turn * sin((M_PI / 2.0) + angle));
        com->pos.z += (speed[com->player->comDif] * cos(angle)) - (turn * cos((M_PI / 2.0) + angle));
    }
    else {
        com->pos.x = com->player->pos.x;
        com->pos.z = com->player->pos.z;
    }
    com->hitF = 0;
}

s32 fn_1_7D64(void *arg)
{
    M619_COM *com = arg;

    return com->player->outF;
}

void fn_1_7D84(M619_COLL *coll, M619_COLL *other, float dist)
{
    M619_COM *com = coll->owner;
    float angle;

    switch (other->type) {
        case M619_COLL_LEG:
        case M619_COLL_OBJ:
            com->hitF = 1;
        case 2:
            angle = AngleGet(other->posP->x - coll->posP->x, other->posP->z - coll->posP->z);
            coll->vel.x -= 0.5f * dist * sin(angle);
            coll->vel.z -= 0.5f * dist * cos(angle);
            break;
        case M619_COLL_PLAYER:
        case M619_COLL_COM:
            break;
    }
}

/* The stage grows back out after the Blooper leaves */
s32 fn_1_7F44(void *arg)
{
    s32 result = 0;
    M619_WORK *work = arg;
    HSF_DATA *hsf;
    HSF_MATERIAL *mat;
    s32 num;
    s32 i;
    float t;
    float scale;

    switch (work->stageMode) {
        case 0:
            work->stageTime = 0;
            work->stageMode++;
        case 1:
            work->stageTime++;
            t = work->stageTime / 60.0f;
            scale = HuCos(30.0f * t);
            if (work->nightF) {
                Hu3DModelScaleSet(work->mdlId[27], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[28], scale, scale, scale);
            }
            else {
                Hu3DModelScaleSet(work->mdlId[0], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[1], scale, scale, scale);
            }
            if (work->stageTime >= 60) {
                if (work->nightF) {
                    Hu3DModelAttrReset(work->mdlId[31], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(work->mdlId[31], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(work->mdlId[31], HU3D_MOTATTR_LOOP);
                    hsf = Hu3DData[work->mdlId[31]].hsf;
                    mat = hsf->material;
                    num = hsf->materialNum;
                    for (i = 0; i < num; i++, mat++) {
                        mat->invAlpha = 1.0f;
                    }
                }
                else {
                    Hu3DModelAttrReset(work->mdlId[19], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(work->mdlId[19], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(work->mdlId[19], HU3D_MOTATTR_LOOP);
                    hsf = Hu3DData[work->mdlId[19]].hsf;
                    mat = hsf->material;
                    num = hsf->materialNum;
                    for (i = 0; i < num; i++, mat++) {
                        mat->invAlpha = 1.0f;
                    }
                }
                HuAudFXPlay(0x6E8);
                work->stageTime = 0;
                work->stageMode++;
            }
            break;
        case 2:
            work->stageTime++;
            t = work->stageTime / 120.0f;
            scale = HuCos(30.0f + (60.0f * t));
            if (work->nightF) {
                Hu3DModelScaleSet(work->mdlId[27], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[28], scale, scale, scale);
            }
            else {
                Hu3DModelScaleSet(work->mdlId[0], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[1], scale, scale, scale);
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[27]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[0]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = t + (work->alpha[0][i] * (1.0f - t));
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[28]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[1]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = t + (work->alpha[1][i] * (1.0f - t));
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[31]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[19]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = (1.0f - t) + (work->alpha[2][i] * t);
            }
            if (work->stageTime >= 120) {
                if (work->nightF) {
                    Hu3DModelAttrSet(work->mdlId[27], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(work->mdlId[28], HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrSet(work->mdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(work->mdlId[1], HU3D_ATTR_DISPOFF);
                }
                work->stageF = 0;
                result = 1;
            }
            break;
    }
    return result;
}

s32 fn_1_84D8(void *arg)
{
    s32 result = 0;
    M619_WORK *work = arg;
    HSF_DATA *hsf;
    HSF_MATERIAL *mat;
    s32 num;
    s32 i;
    float t;
    float scale;

    switch (work->stageMode) {
        case 0:
            if (work->nightF) {
                Hu3DModelAttrReset(work->mdlId[27], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId[28], HU3D_ATTR_DISPOFF);
            }
            else {
                Hu3DModelAttrReset(work->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId[1], HU3D_ATTR_DISPOFF);
            }
            work->stageTime = 0;
            work->stageMode++;
        case 1:
            work->stageTime++;
            t = work->stageTime / 120.0f;
            scale = HuSin(60.0f * t);
            if (work->nightF) {
                Hu3DModelScaleSet(work->mdlId[27], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[28], scale, scale, scale);
            }
            else {
                Hu3DModelScaleSet(work->mdlId[0], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[1], scale, scale, scale);
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[27]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[0]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = (1.0f - t) + (work->alpha[0][i] * t);
            }
            if (work->nightF) {
                hsf = Hu3DData[work->mdlId[28]].hsf;
            }
            else {
                hsf = Hu3DData[work->mdlId[1]].hsf;
            }
            mat = hsf->material;
            num = hsf->materialNum;
            for (i = 0; i < num; i++, mat++) {
                mat->invAlpha = (1.0f - t) + (work->alpha[1][i] * t);
            }
            if (work->stageTime == 30) {
                HuAudFXPlay(0x6DF);
            }
            if (work->stageTime >= 120) {
                work->stageTime = 0;
                work->stageMode++;
            }
            break;
        case 2:
            work->stageTime++;
            t = work->stageTime / 60.0f;
            scale = HuSin(60.0f + (30.0f * t));
            if (work->nightF) {
                Hu3DModelScaleSet(work->mdlId[27], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[28], scale, scale, scale);
            }
            else {
                Hu3DModelScaleSet(work->mdlId[0], scale, scale, scale);
                Hu3DModelScaleSet(work->mdlId[1], scale, scale, scale);
            }
            if (work->stageTime >= 60) {
                HuAudFXPlay(0x6E0);
                work->stageF = 1;
                result = 1;
            }
            break;
    }
    return result;
}

/* The Blooper sinks */
s32 fn_1_88F0(void *arg)
{
    M619_GESSO *gesso = arg;
    float t;
    float rate;

    gesso->moveTime++;
    t = gesso->moveTime / 60.0f;
    rate = sin(0.5 * (M_PI * t));
    gesso->posY = (-400.0f * (1.0f - rate)) - (100.0f * rate);
    if (gesso->moveTime == 20) {
        fn_1_C890(&gesso->effect[0]);
    }
    if (gesso->moveTime == 40) {
        fn_1_C890(&gesso->effect[1]);
    }
    if (gesso->moveTime == 60) {
        fn_1_C890(&gesso->effect[2]);
    }
    if (gesso->moveTime >= 60) {
        gesso->moveTime = 0;
        return 1;
    }
    return 0;
}

s32 fn_1_8A3C(void *arg)
{
    M619_GESSO *gesso = arg;
    float t;
    float rate;

    gesso->moveTime++;
    t = gesso->moveTime / 45.0f;
    rate = 1.0 + sin((-M_PI / 2.0) + (0.5 * (M_PI * t)));
    gesso->posY = (-100.0f * (1.0f - rate)) - (400.0f * rate);
    gesso->scale = (1.0f - t) + (0.75f * t);
    if (gesso->moveTime == 5) {
        fn_1_C8CC(&gesso->effect[0]);
        fn_1_C8CC(&gesso->effect[1]);
        fn_1_C8CC(&gesso->effect[2]);
    }
    if (gesso->moveTime >= 45) {
        Hu3DModelAttrSet(gesso->mdlId, HU3D_ATTR_DISPOFF);
        gesso->moveTime = 0;
        return 1;
    }
    return 0;
}

void fn_1_8BC4(M619_BOAT *boat, M619_WORK *work)
{
    HU3D_MODELID mdlId;

    if (work->mdlId[21] < 0) {
        mdlId = work->mdlId[21] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[21], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[21]);
    }
    boat->mdlId[0] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    boat->angle = -15.0f;
    boat->radius = 600.0f;
    boat->pos.x = boat->radius * HuSin(boat->angle);
    boat->pos.y = 0.0f;
    boat->pos.z = boat->radius * HuCos(boat->angle);
    boat->rot.x = 0.0f;
    boat->rot.y = 0.0f;
    boat->rot.z = 0.0f;
    Hu3DModelPosSet(mdlId, boat->pos.x, 0.0f, boat->pos.z);
    Hu3DModelRotSet(mdlId, 0.0f, 180.0f + boat->angle, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->mdlId[22] < 0) {
        mdlId = work->mdlId[22] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[22], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[22]);
    }
    boat->drop[0].mdlId[0] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 2000.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    boat->drop[0].mode = 0;
    boat->drop[0].pos.x = 600.0f;
    boat->drop[0].pos.y = 0.0f;
    boat->drop[0].pos.z = -560.0f;
    boat->drop[0].no = 0;
    fn_1_D420(&boat->drop[0].effect, NULL, NULL);
    if (work->mdlId[23] < 0) {
        mdlId = work->mdlId[23] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[23], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[23]);
    }
    boat->drop[1].mdlId[0] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 2000.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    boat->drop[1].mode = 0;
    boat->drop[1].pos.x = -500.0f;
    boat->drop[1].pos.y = 0.0f;
    boat->drop[1].pos.z = 780.0f;
    boat->drop[1].no = 1;
    fn_1_D420(&boat->drop[1].effect, NULL, NULL);
    Hu3DModelHookSet(boat->mdlId[0], "db01", work->player[0]->mdlId);
    Hu3DModelHookSet(boat->mdlId[0], "db02", work->player[1]->mdlId);
    Hu3DModelHookSet(boat->mdlId[0], "db03", work->player[2]->mdlId);
    Hu3DModelHookSet(boat->mdlId[0], "db04", work->player[3]->mdlId);
    boat->wave = 0.0f;
    boat->turn = 0.0f;
    boat->waveY = 0.0f;
    boat->flyY = 0.0f;
    boat->flyZ = 0.0f;
    boat->baseZ = 0.0f;
    if (work->mdlId[24] < 0) {
        mdlId = work->mdlId[24] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[24], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[24]);
    }
    boat->mdlId[1] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    if (work->mdlId[25] < 0) {
        mdlId = work->mdlId[25] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[25], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[25]);
    }
    boat->drop[0].mdlId[1] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    if (work->mdlId[26] < 0) {
        mdlId = work->mdlId[26] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[26], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[26]);
    }
    boat->drop[1].mdlId[1] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
}

void fn_1_9320(M619_BOAT *boat, float t)
{
    float rate;

    rate = sin(0.5 * (M_PI * t));
    boat->angle = (-15.0f * (1.0f - rate)) - (45.0f * rate);
    boat->radius = 600.0f * (1.0f - rate);
    boat->pos.x = boat->radius * HuSin(boat->angle);
    boat->baseZ = boat->radius * HuCos(boat->angle);
}

void fn_1_9454(M619_BOAT *boat)
{
    float rate;

    boat->wave += 5.0f;
    while (boat->wave > 180.0f) {
        boat->wave -= 360.0f;
    }
    rate = HuSin(boat->wave);
    boat->waveY = 10.0f * rate;
    boat->rot.z = 3.0f * rate;
}

void fn_1_952C(M619_BOAT *boat)
{
    boat->rot.y = 180.0f + boat->angle + boat->turn;
    boat->pos.y = boat->waveY + boat->flyY;
    boat->pos.z = boat->baseZ + boat->flyZ;
    while (boat->rot.y > 180.0f) {
        boat->rot.y -= 360.0f;
    }
    while (boat->rot.y < -180.0f) {
        boat->rot.y += 360.0f;
    }
    Hu3DModelPosSetV(boat->mdlId[0], &boat->pos);
    Hu3DModelRotSetV(boat->mdlId[0], &boat->rot);
    Hu3DModelPosSetV(boat->mdlId[1], &boat->pos);
    Hu3DModelRotSetV(boat->mdlId[1], &boat->rot);
}

void fn_1_962C(M619_BOAT *boat, float t)
{
    boat->turn -= 2.0f * t;
    while (boat->turn < -180.0f) {
        boat->turn += 360.0f;
    }
}

void fn_1_9680(M619_BOAT *boat, float t)
{
    boat->flyY = 1200.0 * sin((M_PI / 2.0) * t);
    Hu3DMotionTimeSet(boat->mdlId[0], 60.0f * t);
    boat->flyZ = 500.0f * t;
}

void fn_1_9714(M619_WORK *work)
{
    float startAngle[4] = { -135.0f, 135.0f, -45.0f, 45.0f };
    s32 i;
    M619_PLAYER *player;
    float angle;

    for (i = 0; i < 4; i++) {
        player = work->player[i];
        angle = 225.0f + (-90.0f * i);
        angle = startAngle[i];
        player->pos.x = 500.0 * HuSin(angle);
        player->pos.y = 1000.0f;
        player->pos.z = 500.0 * HuCos(angle);
        player->rot.x = 0.0f;
        player->rot.y = 90.0f + angle;
        while (player->rot.y > 180.0f) {
            player->rot.y -= 360.0f;
        }
        player->angle = player->rot.y;
        player->rot.z = 0.0f;
        fn_1_C628(player);
    }
}

/* The players drop into the water, then bob until play starts */
s32 fn_1_98F0(void *arg)
{
    s32 result = 0;
    M619_WORK *work = arg;
    s32 i;
    M619_PLAYER *player;
    float t;
    float posY;

    switch (work->dropMode) {
        case 0:
            work->dropTime = 0;
            work->dropMode++;
        case 1:
            work->dropTime++;
            t = work->dropTime / 30.0f;
            posY = 800.0 * cos((M_PI / 2.0) * t);
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->pos.y = posY;
                fn_1_C628(player);
            }
            if (work->dropTime >= 30) {
                for (i = 0; i < 4; i++) {
                    player = work->player[i];
                    fn_1_A124(&player->splash, player->pos);
                    omVibrate(player->playerNo, 20, 7, 3);
                }
                work->dropTime = 0;
                work->dropMode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                fn_1_5774(&player->ripple);
                Hu3DModelAttrReset(player->ring.mdlId, HU3D_ATTR_DISPOFF);
                fn_1_B3FC(&player->ring, 0);
                fn_1_E508(&player->coll, 65.0f, M619_COLL_PLAYER);
                fn_1_E43C(&player->coll, player, fn_1_B678, fn_1_BADC, fn_1_BB4C, &player->pos);
                player->walkTime = 60;
                if (i % 2 == 0) {
                    HuAudFXPlayPan(0x6E4, 32);
                }
                else {
                    HuAudFXPlayPan(0x6E4, 96);
                }
            }
            work->dropMode++;
        case 3:
            work->dropTime++;
            t = work->dropTime / 30.0f;
            posY = (-50.0f * (1.0f - t)) * sin((2.0 * M_PI) * t);
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->pos.y = posY;
                fn_1_C628(player);
            }
            if (work->dropTime >= 30) {
                result = 1;
            }
            break;
    }
    return result;
}

s32 fn_1_9C44(void *arg)
{
    s32 result = 0;
    M619_DROP *drop = arg;
    float t;
    float posY;

    switch (drop->mode) {
        case 0:
            Hu3DModelAttrReset(drop->mdlId[0], HU3D_ATTR_DISPOFF);
            drop->time = 0;
            drop->mode++;
        case 1:
            drop->time++;
            t = drop->time / 30.0f;
            posY = 1200.0 * cos((M_PI / 2.0) * t);
            Hu3DModelPosSet(drop->mdlId[0], 0.0f, posY, 0.0f);
            if (drop->time >= 30) {
                fn_1_C8D8(&drop->effect, drop->pos);
                fn_1_C890(&drop->effect);
                Hu3DModelAttrReset(drop->mdlId[1], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(drop->mdlId[1], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(drop->mdlId[1], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(drop->mdlId[0], HU3D_MOTATTR_PAUSE);
                if (drop->no == 0) {
                    HuAudFXPlayPan(0x6E3, 32);
                }
                else {
                    HuAudFXPlayPan(0x6E3, 96);
                }
                drop->time = 0;
                drop->mode++;
            }
            break;
        case 2:
            drop->time++;
            t = drop->time / 480.0f;
            posY = (-50.0f * (1.0f - t)) * sin((8.0 * M_PI) * t);
            Hu3DModelPosSet(drop->mdlId[0], 0.0f, posY, 0.0f);
            if (drop->time >= 480) {
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_9EEC(M619_SPLASH *splash, s32 type)
{
    HU3D_MODELID mdlId;
    M619_WORK *work = lbl_1_bss_0->data;

    if (type == 0) {
        if (work->mdlId[8] < 0) {
            mdlId = work->mdlId[8] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[8], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[8]);
        }
    }
    else {
        if (work->mdlId[9] < 0) {
            mdlId = work->mdlId[9] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[9], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[9]);
        }
    }
    splash->mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 7);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 0.5f);
    if (type == 0) {
        Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
    }
    else {
        Hu3DModelScaleSet(mdlId, 3.0f, 1.5f, 3.0f);
    }
    splash->pos.x = 0.0f;
    splash->pos.y = 0.0f;
    splash->pos.z = 0.0f;
    if (type == 0) {
        fn_1_CE20(&splash->effect, NULL, NULL);
    }
    else {
        fn_1_D420(&splash->effect, NULL, NULL);
    }
}

void fn_1_A124(M619_SPLASH *splash, HuVecF pos)
{
    if (fn_1_E5B8(fn_1_A1F4, splash)) {
        splash->pos.x = pos.x;
        splash->pos.z = pos.z;
        Hu3DModelAttrReset(splash->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(splash->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(splash->mdlId, &splash->pos);
        Hu3DMotionTimeSet(splash->mdlId, 0.0f);
        fn_1_C8D8(&splash->effect, splash->pos);
        fn_1_C890(&splash->effect);
    }
}

s32 fn_1_A1F4(void *arg)
{
    M619_SPLASH *splash = arg;

    if (Hu3DMotionEndCheck(splash->mdlId)) {
        return 1;
    }
    return 0;
}
