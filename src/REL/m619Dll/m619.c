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
                work->unk1C58 = 0;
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
            if (work->unk1C54) {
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
                player->unk17C = 0;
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
                    work->unk1C58 = 0;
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
                        player->vel.x = -600.0f + 1200.0f * num / (work->winNum + 1);
                        player->vel.y = 0.0f;
                        player->vel.z = 350.0f;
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
            if (work->time >= 60 && !work->unk1C54) {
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
                    player->unk17C = 4;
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
    work->unk1C54 = 0;
    work->unk1C58 = 0;
    work->unk1C5C = 0;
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
    gesso->unk574 = 0;
    gesso->scale = 1.0f;
    gesso->type[0] = frandmod(3);
    gesso->type[1] = (gesso->type[0] + ((s32)frandmod(2) + 1)) % 3;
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
    obj->unkDC = 0;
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

/* @@PART2@@ */
/* @@END@@ */
