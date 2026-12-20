/* @@HEAD@@ */
/* Retail calls these unprototyped (no extsh on the s32 pan) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXPlayPan
void HuAudFXPanning();
int HuAudFXPlayPan();
#include "REL/m631Dll/m631.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

const u16 lbl_1_rodata_10[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

/* .bss comes out in reverse definition order */
M631_TASKMAN lbl_1_bss_1414;
M631_TASK lbl_1_bss_14[256];
M631_COLL *lbl_1_bss_10;
OMOBJMAN *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    30,
    0,
    fn_1_1F8,
    fn_1_248,
    fn_1_4FC,
    fn_1_560,
    fn_1_644,
    fn_1_990,
    fn_1_10A0,
    fn_1_1214,
    fn_1_1218,
};

s32 lbl_1_data_28[30] = {
    DATANUM(DATA_m631, 0x00), DATANUM(DATA_m631, 0x01), DATANUM(DATA_m631, 0x02), DATANUM(DATA_m631, 0x03),
    DATANUM(DATA_m631, 0x04), DATANUM(DATA_m631, 0x05), DATANUM(DATA_m631, 0x06), DATANUM(DATA_m631, 0x07),
    DATANUM(DATA_m631, 0x08), DATANUM(DATA_m631, 0x09), DATANUM(DATA_m631, 0x0A), DATANUM(DATA_m631, 0x0B),
    DATANUM(DATA_m631, 0x0C), DATANUM(DATA_m631, 0x0D), DATANUM(DATA_m631, 0x0E), DATANUM(DATA_m631, 0x0F),
    DATANUM(DATA_m631, 0x10), DATANUM(DATA_m631, 0x10), DATANUM(DATA_m631, 0x10), DATANUM(DATA_m631, 0x10),
    DATANUM(DATA_m631, 0x10), DATANUM(DATA_m631, 0x11), DATANUM(DATA_m631, 0x11), DATANUM(DATA_m631, 0x11),
    DATANUM(DATA_m631, 0x11), DATANUM(DATA_m631, 0x11), DATANUM(DATA_m631, 0x12), DATANUM(DATA_m631, 0x13),
    DATANUM(DATA_m631, 0x14), DATANUM(DATA_m631, 0x15),
};

s32 lbl_1_data_A0 = -1;

/* the second retail file's (text 0x5284-0xAB4C) */
s32 lbl_1_data_100[8] = { 0x930000, 0x930001, 0x930002, 0x930037, 0x930014, 0x930018, 0x930027, 0x930028 };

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
    M631_WORK *work;

    lbl_1_bss_C = omInitObjMan(10, 0x1000);
    omGameSysInit(lbl_1_bss_C);
    obj = omAddObjEx(lbl_1_bss_C, 0x65, 0, 0, -1, fn_1_174C);
    lbl_1_bss_8 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M631_WORK), HU_MEMNUM_OVL);
    work = obj->data;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_C, 0x64, 1, 8, 0, fn_1_5284);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M631_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    fn_1_162C(work);
    fn_1_121C(work);
    fn_1_1374(work);
    fn_1_14D0(work);
    lbl_1_bss_0 = 0;
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1F8(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;

    fn_1_1F78(work);
    fn_1_2588(&work->man1);
    fn_1_2EC4(&work->man2);
    MgSeqModeNext();
}

void fn_1_248(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HuVecF lightPos = { 0.0f, 450.0f, 1000.0f };
    HuVecF lightDir;
    GXColor color = { 255, 255, 255, 255 };
    s32 i;
    M631_PLAYER *player;

    switch (work->fadeInMode) {
        case 0:
            MgSeqModeChangeOff();
            lightDir.x = -lightPos.x;
            lightDir.y = -lightPos.y;
            lightDir.z = -lightPos.z;
            PSVECNormalize(&lightDir, &lightDir);
            CharLightCreateV(&lightPos, &lightDir, &color);
            CharLightInfinitytSet();
            HuAudFXPlay(0x72F);
            Hu3DCameraMotionStart(work->mdlId[13], lbl_1_rodata_10[0]);
            work->time = 0;
            work->fadeInMode++;
            break;
        case 1:
            if (work->time >= 87) {
                work->fadeInMode++;
            }
        case 2:
            work->time++;
            if (work->time >= 180) {
                Hu3DModelAttrSet(work->bg[2].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->bg[2].mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(work->bg[3].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->bg[3].mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(work->bg[4].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->bg[4].mdlId, HU3D_MOTATTR_PAUSE);
                if (work->nightF) {
                    Hu3DModelAttrSet(work->mdlId[7], HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrSet(work->mdlId[6], HU3D_ATTR_DISPOFF);
                }
                work->fadeInMode++;
                Hu3DCameraMotionOff(work->mdlId[13]);
                work->camMoveF = 1;
            }
            break;
        case 3:
            for (i = 0; i < work->team[0].num; i++) {
                player = work->team[0].player[i];
                fn_1_A8F0(player);
            }
            work->time = 0;
            work->fadeInMode++;
            break;
        case 4:
            if (work->time >= 35) {
                for (i = 0; i < work->team[1].num; i++) {
                    player = work->team[1].player[i];
                    fn_1_AA78(player);
                }
                work->fadeInMode++;
            }
        case 5:
            work->time++;
            if (work->time >= 60) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_4FC(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;

    switch (work->startMode) {
        case 0:
            lbl_1_bss_4 = HuAudBGMPlay(75);
            work->startMode++;
            break;
    }
}

void fn_1_560(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;
    s32 i;

    switch (work->mainMode) {
        case 0:
            if (!work->nightF) {
                lbl_1_data_A0 = HuAudFXPlay(0x734);
                Hu3DModelAttrReset(work->mdlId[8], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(work->mdlId[9], HU3D_MOTATTR_PAUSE);
                work->scrollF = 1;
            }
            for (i = 0; i < 4; i++) {
                work->player[i]->activeF = 1;
            }
            work->mainMode++;
        case 1:
            if (work->count >= work->team[1].num) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_644(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;
    M631_PLAYER *player;
    s32 i;

    switch (work->finishMode) {
        case 0:
            work->scrollF = 0;
            if (!work->nightF) {
                HuAudFXStop(lbl_1_data_A0);
                Hu3DModelAttrSet(work->mdlId[8], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(work->mdlId[9], HU3D_MOTATTR_PAUSE);
            }
            lbl_1_bss_0 = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                player->activeF = 0;
                player->unk15E = 0;
                player->unkF8 = 0;
            }
            for (i = 0; i < work->team[1].num; i++) {
                player = work->team[1].player[i];
                if (player->outF == 0 && player->motId[0] != Hu3DMotionIDGet(player->mdlId)
                    && player->motId[0] != Hu3DMotionShiftIDGet(player->mdlId)) {
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                }
            }
            for (i = 0; i < work->team[0].num; i++) {
                player = work->team[0].player[i];
                if (player->unk15A > 0) {
                    player->unk15A = 0;
                    Hu3DModelAttrSet(player->boatMdlId[1], HU3D_ATTR_DISPOFF);
                }
            }
            HuAudSStreamFadeOut(lbl_1_bss_4, 100);
            work->finishMode++;
            break;
        case 1:
            if (++lbl_1_bss_0 >= 30) {
                if (work->count >= work->team[1].num) {
                    work->winTeam = 0;
                }
                else {
                    work->winTeam = 1;
                }
                if (work->team[work->winTeam].num == 1) {
                    MgSeqWinnerSet(work->team[work->winTeam].player[0]->charNo, -1, -1, -1);
                }
                else {
                    MgSeqWinnerSet(work->team[work->winTeam].player[0]->charNo, work->team[work->winTeam].player[1]->charNo,
                        work->team[work->winTeam].player[2]->charNo, -1);
                }
                work->finishMode++;
            }
        case 2:
            for (i = 0; i < work->team[1].num; i++) {
                player = work->team[1].player[i];
                if (player->outF == 0 && player->motId[0] != Hu3DMotionIDGet(player->mdlId)
                    && player->motId[0] != Hu3DMotionShiftIDGet(player->mdlId)) {
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                }
            }
            break;
    }
}

void fn_1_990(s16 mode, s16 frameNo)
{
    M631_PLAYER *player;
    M631_WORK *work = lbl_1_bss_8->data;
    s32 i;
    M631_NODE2 *node2;
    M631_NODE1 *node1;
    M631_COLL *coll;
    M631_COLL *next;

    switch (work->preWinnerMode) {
        case 0:
            MgSeqModeChangeOff();
            if (!WipeCheck()) {
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            work->preWinnerMode++;
            break;
        case 1:
            if (!WipeCheck()) {
                work->preWinnerMode++;
            }
            break;
        case 2:
            work->camNo = 1;
            work->rotA = 0.0f;
            work->rotB = 0.0f;
            for (coll = fn_1_B004(); coll; coll = next) {
                next = coll->next;
                fn_1_AF94(coll);
            }
            for (node1 = work->man1.head; node1; node1 = node1->next) {
                Hu3DModelAttrSet(node1->mdlId, HU3D_ATTR_DISPOFF);
            }
            for (node2 = work->man2.head; node2; node2 = node2->next) {
                Hu3DModelAttrSet(node2->mdlId, HU3D_ATTR_DISPOFF);
                if (node2->seNo >= 0) {
                    HuAudFXStop(node2->seNo);
                    node2->seNo = -1;
                }
            }
            for (i = 0; i < work->team[0].num; i++) {
                player = work->team[0].player[i];
                Hu3DModelHookReset(player->boatMdlId[0]);
            }
            if (work->nightF) {
                if (work->winTeam == 0) {
                    for (i = 0; i < 3; i++) {
                        player = work->team[0].player[i];
                        player->pos.x = 300.0f * i - 300.0f;
                        player->pos.y = 0.0f;
                        player->pos.z = 150.0f;
                        Hu3DModelPosSet(player->boatMdlId[0], 50.0f + player->pos.x, 50.0f, player->pos.z - 200.0f);
                        Hu3DModelRotSet(player->boatMdlId[0], 0.0f, -30.0f, 0.0f);
                        Hu3DModelShadowSet(player->mdlId);
                    }
                    player = work->team[1].player[0];
                    player->pos.x = -500.0f;
                    player->pos.y = 0.0f;
                    player->pos.z = -250.0f;
                }
                else {
                    for (i = 0; i < 3; i++) {
                        player = work->team[0].player[i];
                        player->pos.x = 300.0f * i - 300.0f;
                        player->pos.y = 0.0f;
                        player->pos.z = -250.0f;
                        Hu3DModelAttrSet(player->boatMdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelShadowSet(player->mdlId);
                    }
                    player = work->team[1].player[0];
                    player->pos.x = 100.0f;
                    player->pos.y = 0.0f;
                    player->pos.z = 150.0f;
                }
            }
            else {
                if (work->winTeam == 0) {
                    for (i = 0; i < 3; i++) {
                        player = work->team[1].player[i];
                        player->pos.x = 300.0f * i - 300.0f - 150.0f;
                        player->pos.y = 0.0f;
                        player->pos.z = -250.0f;
                    }
                    player = work->team[0].player[0];
                    player->pos.x = 350.0f;
                    player->pos.y = 0.0f;
                    player->pos.z = 150.0f;
                    Hu3DModelPosSet(player->boatMdlId[0], 100.0f + player->pos.x, 50.0f, player->pos.z - 200.0f);
                    Hu3DModelRotSet(player->boatMdlId[0], 0.0f, 30.0f, 0.0f);
                    Hu3DModelShadowSet(player->mdlId);
                }
                else {
                    for (i = 0; i < 3; i++) {
                        player = work->team[1].player[i];
                        player->pos.x = 300.0f * i - 300.0f;
                        player->pos.y = 0.0f;
                        player->pos.z = 150.0f;
                    }
                    player = work->team[0].player[0];
                    player->pos.x = -150.0f;
                    player->pos.y = 0.0f;
                    player->pos.z = -250.0f;
                    Hu3DModelAttrSet(player->boatMdlId[0], HU3D_ATTR_DISPOFF);
                    Hu3DModelShadowSet(player->mdlId);
                }
            }
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                CharMotionSet(player->charNo, player->motId[0]);
                CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
                CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
                CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
                player->rot.y = 0.0f;
                Hu3DModelPosSetV(player->mdlId, &player->pos);
                omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
                Hu3DModelRotSetV(player->mdlId, &player->rot);
                omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            }
            work->bg[0].pos.x = -3000.0f;
            work->bg[0].pos.y = -1600.0f;
            work->bg[0].pos.z = -12000.0f;
            work->bg[1].pos.x = 2200.0f;
            work->bg[1].pos.y = 200.0f;
            work->bg[1].pos.z = -7000.0f;
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
            work->preWinnerMode++;
            break;
        case 3:
            if (!WipeCheck()) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_10A0(s16 mode, s16 frameNo)
{
    M631_WORK *work = lbl_1_bss_8->data;
    M631_PLAYER *player;
    s32 i;

    switch (work->winnerMode) {
        case 0:
            for (i = 0; i < work->team[work->winTeam].num; i++) {
                player = work->team[work->winTeam].player[i];
                CharMotionShiftSet(player->charNo, player->motId[6], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
                GWMgCoinBonusSet(player->playerNo, 10);
            }
            for (i = 0; i < work->team[work->winTeam ^ 1].num; i++) {
                player = work->team[work->winTeam ^ 1].player[i];
                CharMotionShiftSet(player->charNo, player->motId[7], 0.0f, 5.0f, HU3D_MOTATTR_NONE);
            }
            work->winnerMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_1214(s16 mode, s16 frameNo) { }

void fn_1_1218(s16 mode, s16 frameNo) { }

void fn_1_121C(M631_WORK *work)
{
    HuVecF pos = { 0.0f, 2000.0f, 2800.0f };
    HuVecF target = { 0.0f, 200.0f, -70.0f };
    HuVecF dir;
    HuVecF camUp;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    Hu3DCameraCreate(lbl_1_rodata_10[0]);
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[0], 25.0f, 20.0f, 50000.0f, 1.2f);
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], pos.x, pos.y, pos.z, camUp.x, camUp.y, camUp.z, target.x, target.y, target.z);
}

void fn_1_1374(M631_WORK *work)
{
    HuVecF pos = { 0.0f, 10000.0f, 10000.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    HU3D_LIGHTID lightId;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DLighInit();
    if (work->nightF) {
        lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0x7F, 0x7F, 0xAF);
        Hu3DAmbColorSet(0.5f, 0.5f, 0.5f);
    }
    else {
        lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0xAF, 0xAF, 0xAF);
        Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
    }
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_14D0(M631_WORK *work)
{
    HuVecF camUp;
    HuVecF dir;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 4000.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.1f };

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DShadowCreate(25.0f, 20.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&pos, &camUp, &target);
    Hu3DShadowSizeSet(128);
    if (work->nightF) {
        Hu3DShadowColSet(0x0F, 0x0F, 0x5F);
    }
    else {
        Hu3DShadowColSet(0x20, 0x30, 0x40);
    }
}

void fn_1_162C(M631_WORK *work)
{
    s32 i;

    for (i = 0; i < 30; i++) {
        work->mdlId[i] = -1;
    }
    for (i = 0; i < 1; i++) {
        work->unk1798[i] = -1;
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
    work->scrollF = 0;
    work->count = 0;
    work->winTeam = -1;
    work->unk23B8 = 0;
    fn_1_AB4C();
}

void fn_1_174C(OMOBJ *obj)
{
    M631_WORK *work = lbl_1_bss_8->data;

    fn_1_1830(work);
    fn_1_B014();
    work->camMoveF = 0;
    work->camNo = 0;
    work->camAngle = 0.0f;
    fn_1_49B4();
    obj->objFunc = fn_1_17C8;
}

void fn_1_17C8(OMOBJ *obj)
{
    M631_WORK *work = lbl_1_bss_8->data;

    fn_1_3E60(work);
    if (work->scrollF) {
        fn_1_2B64(&work->man1);
    }
    fn_1_3D00(work);
    fn_1_449C(work);
    fn_1_AB60();
    fn_1_B1AC();
}

#define M631_MODEL_GET(work, no, mdlId)                                                         \
    if ((work)->mdlId[no] < 0) {                                                                \
        mdlId = (work)->mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_28[no], HU_MEMNUM_OVL, HEAP_MODEL)); \
    }                                                                                           \
    else {                                                                                      \
        mdlId = Hu3DModelLink((work)->mdlId[no]);                                               \
    }

void fn_1_1830(M631_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;

    if (work->nightF) {
        M631_MODEL_GET(work, 5, mdlId);
    }
    else {
        M631_MODEL_GET(work, 4, mdlId);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->nightF) {
        M631_MODEL_GET(work, 27, mdlId);
    }
    else {
        M631_MODEL_GET(work, 26, mdlId);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->nightF) {
        M631_MODEL_GET(work, 7, mdlId);
    }
    else {
        M631_MODEL_GET(work, 6, mdlId);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->nightF) {
        M631_MODEL_GET(work, 29, mdlId);
    }
    else {
        M631_MODEL_GET(work, 28, mdlId);
    }
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M631_MODEL_GET(work, 8, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    M631_MODEL_GET(work, 9, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M631_MODEL_GET(work, 13, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 5; i++) {
        fn_1_40BC(&work->bg[i], i);
    }
    work->rotA = 0.0f;
    work->rotB = 0.0f;
}

void fn_1_1F78(M631_WORK *work)
{
    M631_PLAYER *player;
    s32 i;
    s32 j;

    j = 0;
    for (i = 0; i < 4; i++) {
        player = work->player[i];
        if (player->grpNo == 0) {
            work->team[work->nightF].player[0] = player;
            if (work->nightF) {
                player->role = 1;
            }
            else {
                player->role = 0;
            }
            fn_1_5AAC(player, 0, work->nightF);
        }
        else {
            work->team[work->nightF ^ 1].player[j] = player;
            if (work->nightF) {
                player->role = 2;
            }
            else {
                player->role = 3;
            }
            fn_1_5AAC(player, j, work->nightF ^ 1);
            j++;
        }
    }
    work->team[0].num = work->nightF ? 3 : 1;
    work->team[1].num = work->nightF ? 1 : 3;
    for (i = 0; i < work->team[0].num; i++) {
        player = work->team[0].player[i];
        Hu3DModelHookSet(player->boatMdlId[0], "db_ch", player->mdlId);
    }
    if (work->nightF) {
        player = work->team[0].player[0];
        player->pos.x = 350.0f;
        player->pos.y = 400.0f;
        player->pos.z = -250.0f;
        player = work->team[0].player[1];
        player->pos.x = 350.0f;
        player->pos.y = 400.0f;
        player->pos.z = 0.0f;
        player = work->team[0].player[2];
        player->pos.x = 350.0f;
        player->pos.y = 400.0f;
        player->pos.z = 250.0f;
        player = work->team[1].player[0];
        player->pos.x = -350.0f;
        player->pos.y = 0.0f;
        player->pos.z = 0.0f;
    }
    else {
        player = work->team[0].player[0];
        player->pos.x = 350.0f;
        player->pos.y = 400.0f;
        player->pos.z = 0.0f;
        player = work->team[1].player[0];
        player->pos.x = -350.0f;
        player->pos.y = 0.0f;
        player->pos.z = -250.0f;
        player = work->team[1].player[1];
        player->pos.x = -350.0f;
        player->pos.y = 0.0f;
        player->pos.z = 0.0f;
        player = work->team[1].player[2];
        player->pos.x = -350.0f;
        player->pos.y = 0.0f;
        player->pos.z = 250.0f;
    }
}

void fn_1_228C(HU3D_MODELID *mdlIdP)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HU3D_MODELID mdlId;

    if (work->nightF) {
        M631_MODEL_GET(work, 1, mdlId);
    }
    else {
        M631_MODEL_GET(work, 0, mdlId);
    }
    mdlIdP[0] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
    if (work->nightF) {
        M631_MODEL_GET(work, 15, mdlId);
    }
    else {
        M631_MODEL_GET(work, 14, mdlId);
    }
    mdlIdP[1] = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 6.14f);
}

float fn_1_2528(void)
{
    M631_WORK *work = lbl_1_bss_8->data;
    float y;

    if (work->nightF) {
        y = 85.0f;
    }
    else {
        y = 150.0f;
    }
    return y;
}

void fn_1_2588(M631_MAN1 *man)
{
    M631_NODE1 *node;
    s32 i;

    man->free = man->node;
    man->head = NULL;
    node = man->node;
    for (i = 0; i < 15; i++, node++) {
        fn_1_264C(node);
        node->man = man;
        node->prev = NULL;
        node->next = node + 1;
    }
    fn_1_264C(node);
    node->man = man;
    node->prev = NULL;
    node->next = NULL;
    man->mode = 0;
    for (i = 0; i < 5; i++) {
        man->count[i] = 0;
    }
}

void fn_1_264C(M631_NODE1 *node)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HU3D_MODELID mdlId;

    M631_MODEL_GET(work, 10, mdlId);
    node->mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    node->pos.x = 0.0f;
    node->pos.y = 0.0f;
    node->pos.z = 0.0f;
    node->doneF = 0;
}

M631_NODE1 *fn_1_2798(M631_MAN1 *man)
{
    M631_NODE1 *node = NULL;

    node = man->free;
    if (node) {
        man->free = node->next;
        node->next = man->head;
        if (node->next) {
            node->next->prev = node;
        }
        man->head = node;
    }
    return node;
}

void fn_1_27E8(M631_NODE1 *node)
{
    M631_MAN1 *man = node->man;

    man->count[node->type]--;
    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        man->head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = man->free;
    man->free = node;
}

void fn_1_2868(void *arg)
{
    M631_NODE1 *node;
    float t;

    node = arg;
    fn_1_3B7C(&node->pos);
    switch (node->mode) {
        case 0:
            if (node->pos.x <= 700.0f) {
                Hu3DModelAttrReset(node->mdlId, HU3D_ATTR_DISPOFF);
                node->mode++;
                node->time = 0;
                HuAudFXPlayPan(0x732, 80);
            }
            break;
        case 1:
            node->time++;
            t = node->time / 20.0f;
            Hu3DMotionTimeSet(node->mdlId, 20.0f * t);
            if (node->time >= 20) {
                node->mode++;
                node->time++;
            }
            break;
        case 2:
            if (node->pos.x <= -633.2f) {
                HuAudFXPlayPan(0x732, 80);
                node->mode++;
                node->time = 0;
            }
            break;
        case 3:
            node->time++;
            t = node->time / 20.0f;
            Hu3DMotionTimeSet(node->mdlId, 20.0f * (1.0f - t));
            if (node->time >= 20) {
                node->doneF = 1;
                Hu3DModelAttrSet(node->mdlId, HU3D_ATTR_DISPOFF);
                node->time++;
            }
            break;
        case 4:
            break;
    }
}

s32 fn_1_2A84(void *arg)
{
    M631_NODE1 *node;

    node = arg;
    Hu3DModelPosSetV(node->mdlId, &node->pos);
    if (node->doneF || node->pos.x < -800.0f) {
        fn_1_27E8(node);
        return 1;
    }
    return 0;
}

void fn_1_2B60(M631_COLL *coll, M631_COLL *other, float dist) { }

void fn_1_2B64(M631_MAN1 *man)
{
    s32 pairTbl[6][2] = { { 0, 2 }, { 0, 3 }, { 0, 4 }, { 1, 3 }, { 1, 4 }, { 2, 4 } };
    HuVecF pos;
    s32 type[2];
    M631_NODE1 *node;
    s32 i;
    s32 num;
    s32 rnd;

    switch (man->mode) {
        case 0:
            man->time = 0;
            man->mode++;
        case 1:
            man->time++;
            if (man->time >= 89) {
                man->time = 0;
                man->mode++;
            }
            break;
        case 2:
        case 3:
        case 4:
            man->time++;
            if (man->time >= 179) {
                if (man->mode == 4) {
                    rnd = frandmod(6);
                    type[0] = pairTbl[rnd][0];
                    type[1] = pairTbl[rnd][1];
                    num = 2;
                }
                else {
                    num = 1;
                    type[0] = frandmod(5);
                }
                for (i = 0; i < num; i++) {
                    node = fn_1_2798(man);
                    if (node) {
                        node->pos.x = 800.0f;
                        node->pos.y = 0.0f;
                        node->pos.z = 100.0f + 200.0f * type[i] - 500.0f;
                        fn_1_4A34(node->pos, 50.0f, NULL);
                        fn_1_AFF8(&node->coll, 50.0f, 3);
                        fn_1_AF2C(&node->coll, node, fn_1_2868, fn_1_2A84, fn_1_2B60, &node->pos);
                        node->type = type[i];
                        man->count[node->type]++;
                        Hu3DMotionTimeSet(node->mdlId, 0.0f);
                        node->mode = 0;
                        node->doneF = 0;
                    }
                }
                man->time = 0;
                man->mode++;
                if (man->mode == 5) {
                    man->mode = 2;
                }
            }
            break;
    }
}

M631_MAN2 *fn_1_2E9C(void)
{
    M631_WORK *work = lbl_1_bss_8->data;

    return &work->man2;
}

void fn_1_2EC4(M631_MAN2 *man)
{
    M631_NODE2 *node;
    s32 i;

    man->free = man->node;
    man->head = NULL;
    node = man->node;
    for (i = 0; i < 31; i++, node++) {
        fn_1_2F5C(node);
        node->man = man;
        node->prev = NULL;
        node->next = node + 1;
    }
    fn_1_2F5C(node);
    node->man = man;
    node->prev = NULL;
    node->next = NULL;
}

void fn_1_2F5C(M631_NODE2 *node)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HU3D_MODELID mdlId;

    if (work->nightF) {
        M631_MODEL_GET(work, 3, mdlId);
    }
    else {
        M631_MODEL_GET(work, 2, mdlId);
    }
    node->mdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 6.24f);
    M631_MODEL_GET(work, 11, mdlId);
    node->splashMdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    node->pos.x = 0.0f;
    node->pos.y = 0.0f;
    node->pos.z = 0.0f;
    node->seNo = -1;
}

M631_NODE2 *fn_1_31D8(M631_MAN2 *man)
{
    M631_NODE2 *node = NULL;

    node = man->free;
    if (node) {
        man->free = node->next;
        node->next = man->head;
        if (node->next) {
            node->next->prev = node;
        }
        man->head = node;
    }
    return node;
}

void fn_1_3228(M631_NODE2 *node)
{
    M631_MAN2 *man;

    if (node->seNo >= 0) {
        HuAudFXStop(node->seNo);
        node->seNo = -1;
    }
    man = node->man;
    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        man->head = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = man->free;
    man->free = node;
}

void fn_1_32C8(void *arg)
{
    M631_NODE2 *node;
    M631_WORK *work;
    float t;

    node = arg;
    work = lbl_1_bss_8->data;
    switch (node->mode) {
        case 0:
            HuAudFXPlayPan(0x730, fn_1_51D0(node->pos.x));
            Hu3DModelAttrReset(node->mdlId, HU3D_ATTR_DISPOFF);
            node->time = 0;
            node->mode++;
        case 1:
            node->time++;
            t = node->time / 10.0f;
            if (work->nightF) {
                Hu3DModelScaleSet(node->mdlId, 0.66f, t, 0.66f);
            }
            else {
                Hu3DModelScaleSet(node->mdlId, 1.0f, t, 1.0f);
            }
            node->pos.y = 100.0f * t + 400.0f * (1.0f - t);
            if (node->time >= 10) {
                node->mode++;
            }
            break;
        case 2:
            if (node->pos.y <= 0.0f) {
                fn_1_3704(node, 0);
                node->mode++;
            }
        case 3:
            node->pos.y -= 30.0f;
            if (node->pos.y <= -100.0f) {
                node->seNo = HuAudFXPlayPan(0x731, fn_1_51D0(node->pos.x));
                node->pos.y = -100.0f;
                node->coll.type = 5;
                node->time = 0;
                if (work->nightF) {
                    node->mode = 10;
                }
                else {
                    fn_1_4A34(node->pos, 75.0f, &node->coll);
                    node->mode = 20;
                }
            }
            break;
        case 10:
            node->time++;
            if (node->time >= 90) {
                node->time = 0;
                node->mode++;
            }
            break;
        case 11:
            node->time++;
            if (node->time & 1) {
                Hu3DModelAttrSet(node->mdlId, HU3D_ATTR_DISPOFF);
            }
            else {
                Hu3DModelAttrReset(node->mdlId, HU3D_ATTR_DISPOFF);
            }
            if (node->time >= 30) {
                HuAudFXStop(node->seNo);
                node->seNo = -1;
                node->mode = 100;
            }
            break;
        case 20:
            if (node->pos.x < -525.0f) {
                node->time++;
                if (node->time & 1) {
                    Hu3DModelAttrSet(node->mdlId, HU3D_ATTR_DISPOFF);
                }
                else {
                    Hu3DModelAttrReset(node->mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            HuAudFXPanning(node->seNo, fn_1_51D0(node->pos.x));
            if (node->pos.x < -625.0f) {
                HuAudFXStop(node->seNo);
                node->seNo = -1;
                node->mode = 100;
            }
            fn_1_3B7C(&node->pos);
            break;
    }
}

s32 fn_1_3690(void *arg)
{
    M631_NODE2 *node;

    node = arg;
    if (node->splashType == 0) {
        fn_1_3B7C(&node->splashPos);
        Hu3DModelPosSetV(node->splashMdlId, &node->splashPos);
    }
    if (Hu3DMotionEndCheck(node->splashMdlId)) {
        Hu3DModelAttrSet(node->splashMdlId, HU3D_ATTR_DISPOFF);
        return 1;
    }
    return 0;
}

void fn_1_3704(M631_NODE2 *node, s32 type)
{
    float posY[3] = { 0.0f, 100.0f, 200.0f };

    if (fn_1_B0B8(fn_1_3690, node)) {
        Hu3DModelAttrReset(node->splashMdlId, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(node->splashMdlId, 0.0f);
        node->splashPos.x = node->pos.x;
        node->splashPos.y = posY[type];
        node->splashPos.z = node->pos.z;
        Hu3DModelPosSetV(node->splashMdlId, &node->splashPos);
        Hu3DModelRotSet(node->splashMdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(node->splashMdlId, HU3D_ATTR_DISPOFF);
        node->splashType = type;
    }
}

s32 fn_1_37FC(void *arg)
{
    M631_NODE2 *node;

    node = arg;
    Hu3DModelPosSetV(node->mdlId, &node->pos);
    if (node->pos.x < -800.0f || node->mode == 100) {
        Hu3DModelAttrSet(node->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_3228(node);
        return 1;
    }
    return 0;
}

void fn_1_38E8(M631_COLL *coll, M631_COLL *other, float dist)
{
    M631_NODE2 *node;

    node = coll->owner;
    switch (other->type) {
        case 3:
            if (node->pos.y <= 100.0f) {
                HuAudFXPlayPan(0x733, fn_1_51D0(node->pos.x));
                node->mode = 100;
                fn_1_3704(node, 1);
            }
            break;
        case 5:
            if (node->pos.y <= 200.0f) {
                HuAudFXPlayPan(0x733, fn_1_51D0(node->pos.x));
                node->mode = 100;
                fn_1_3704(node, 2);
            }
            break;
    }
}

void fn_1_3B44(M631_PLAYER *player)
{
    M631_WORK *work = lbl_1_bss_8->data;

    work->player[player->playerNo] = player;
    player->nightF = work->nightF;
}

void fn_1_3B7C(HuVecF *pos)
{
    M631_WORK *work = lbl_1_bss_8->data;

    if (work->scrollF) {
        pos->x -= 3.34f;
    }
}

void fn_1_3BC4(void)
{
    M631_WORK *work = lbl_1_bss_8->data;

    work->count++;
}

void fn_1_3BF4(M631_EFFECT *effect)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HU3D_MODELID mdlId;

    M631_MODEL_GET(work, 12, mdlId);
    effect->mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_3D00(M631_WORK *work)
{
    work->rotA -= 0.02f;
    while (work->rotA < -180.0f) {
        work->rotA += 360.0f;
    }
    work->rotB -= 0.03f;
    while (work->rotB < -180.0f) {
        work->rotB += 360.0f;
    }
    if (work->nightF) {
        Hu3DModelRotSet(work->mdlId[5], 0.0f, work->rotA, 0.0f);
        Hu3DModelRotSet(work->mdlId[27], 0.0f, work->rotB, 0.0f);
    }
    else {
        Hu3DModelRotSet(work->mdlId[4], 0.0f, work->rotA, 0.0f);
        Hu3DModelRotSet(work->mdlId[26], 0.0f, work->rotB, 0.0f);
    }
}

void fn_1_3E60(M631_WORK *work)
{
    HuVecF posTbl[2] = { { 0.0f, 2000.0f, 2800.0f }, { 0.0f, 1000.0f, 2600.0f } };
    HuVecF targetTbl[2] = { { 0.0f, 200.0f, -70.0f }, { 0.0f, 250.0f, 0.0f } };
    HuVecF dir;
    HuVecF camUp;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF *pos;
    HuVecF *target;

    if (work->camMoveF) {
        work->camAngle += 1.0f;
        while (work->camAngle > 180.0f) {
            work->camAngle -= 360.0f;
        }
        pos = &posTbl[work->camNo];
        target = &targetTbl[work->camNo];
        pos->y += 50.0 * sin(M_PI * work->camAngle / 180.0);
        pos->y += 50.0 * sin(M_PI * work->camAngle / 180.0);
        PSVECSubtract(target, pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECCrossProduct(&up, &dir, &side);
        PSVECNormalize(&side, &side);
        PSVECCrossProduct(&dir, &side, &camUp);
        PSVECNormalize(&camUp, &camUp);
        Hu3DCameraPosSet(lbl_1_rodata_10[0], pos->x, pos->y, pos->z, camUp.x, camUp.y, camUp.z, target->x, target->y, target->z);
    }
}

void fn_1_40BC(M631_BG *bg, s32 no)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HuVecF posTbl[5] = {
        { -3000.0f, -3700.0f, -12000.0f },
        { 2500.0f, -2000.0f, -7000.0f },
        { 9000.0f, 0.0f, -4000.0f },
        { 3000.0f, 0.0f, 4000.0f },
        { 6000.0f, 0.0f, 8000.0f },
    };
    float scaleTbl[5] = { 0.7f, 0.92f, 0.9f, 0.83f, 0.75f };
    float timeTbl[5] = { 0.0f, 60.0f, 120.0f, 60.0f, 120.0f };
    HU3D_MODELID mdlId;
    float t;

    if (work->nightF) {
        M631_MODEL_GET(work, no + 21, mdlId);
    }
    else {
        M631_MODEL_GET(work, no + 16, mdlId);
    }
    bg->mdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 0);
    bg->pos = posTbl[no];
    if (no == 0) {
        bg->angle = 60.0f;
        t = M_PI * bg->angle / 180.0;
        Hu3DModelPosSet(mdlId, bg->pos.x + 200.0 * sin(t), bg->pos.y + 100.0 * sin(2.0f * t), bg->pos.z);
    }
    else {
        bg->angle = 0.0f;
        Hu3DModelPosSetV(mdlId, &bg->pos);
    }
    Hu3DModelPosSetV(mdlId, &bg->pos);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdlId, scaleTbl[no], scaleTbl[no], scaleTbl[no]);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionTimeSet(mdlId, timeTbl[no]);
}

void fn_1_449C(M631_WORK *work)
{
    HuVecF pos;
    float t;

    work->bg[0].angle += 1.0f;
    while (work->bg[0].angle > 180.0f) {
        work->bg[0].angle -= 360.0f;
    }
    work->bg[1].angle += 1.0f;
    while (work->bg[1].angle > 180.0f) {
        work->bg[1].angle -= 360.0f;
    }
    t = M_PI * work->bg[0].angle / 180.0;
    pos.x = work->bg[0].pos.x + 200.0 * sin(t);
    pos.y = work->bg[0].pos.y + 100.0 * sin(2.0f * t);
    pos.z = work->bg[0].pos.z;
    Hu3DModelPosSetV(work->bg[0].mdlId, &pos);
    t = M_PI * work->bg[1].angle / 180.0;
    pos.x = work->bg[1].pos.x + 200.0 * sin(t);
    pos.y = work->bg[1].pos.y + 100.0 * sin(2.0f * t);
    pos.z = work->bg[1].pos.z;
    Hu3DModelPosSetV(work->bg[1].mdlId, &pos);
}

M631_PLAYER *fn_1_469C(HuVecF *pos)
{
    M631_WORK *work = lbl_1_bss_8->data;
    s32 idx[3] = { 0, 1, 2 };
    float dist[3];
    M631_PLAYER *player;
    s32 i;
    s32 num;

    if (work->team[1].num == 1) {
        if (work->team[1].player[0]->outF == 0) {
            player = work->team[1].player[0];
            return player;
        }
        return NULL;
    }
    num = 0;
    for (i = 0; i < 3; i++) {
        if (work->team[1].player[i]->outF == 0) {
            idx[num] = i;
            dist[num] = (pos->x - work->team[1].player[i]->pos.x) * (pos->x - work->team[1].player[i]->pos.x)
                + (pos->z - work->team[1].player[i]->pos.z) * (pos->z - work->team[1].player[i]->pos.z);
            num++;
        }
    }
    if (num == 0) {
        return NULL;
    }
    if (num == 1) {
        player = work->team[1].player[idx[0]];
        return player;
    }
    if (num == 2) {
        if (dist[0] < dist[1]) {
            player = work->team[1].player[idx[0]];
        }
        else {
            player = work->team[1].player[idx[1]];
        }
        return player;
    }
    if (dist[0] < dist[1]) {
        if (dist[0] < dist[2]) {
            player = work->team[1].player[idx[0]];
        }
        else {
            player = work->team[1].player[idx[2]];
        }
    }
    else {
        if (dist[1] < dist[2]) {
            player = work->team[1].player[idx[1]];
        }
        else {
            player = work->team[1].player[idx[2]];
        }
    }
    return player;
}

s32 fn_1_48D4(HuVecF *pos)
{
    M631_WORK *work = lbl_1_bss_8->data;
    s32 i;

    if (pos->x < -350.0f || (pos->z > -250.0f && pos->z < 250.0f)) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (work->team[1].player[i]->outF == 0 && work->team[1].player[i]->pos.x < pos->x - 100.0f) {
            return 1;
        }
    }
    return 0;
}

void fn_1_49B4(void)
{
    M631_WORK *work = lbl_1_bss_8->data;
    M631_NODE3 *node;
    s32 i;

    work->free3 = work->node3;
    work->head3 = NULL;
    node = work->node3;
    for (i = 0; i < 31; i++, node++) {
        node->prev = NULL;
        node->next = node + 1;
    }
    node->prev = NULL;
    node->next = NULL;
}

void fn_1_4A34(HuVecF pos, float radius, M631_COLL *self)
{
    HuVecF center;
    M631_COLL *coll;
    float dx;
    float dz;
    float distSq;
    float hitDist;

    for (coll = fn_1_B004(); coll; coll = coll->next) {
        if (coll == self) {
            continue;
        }
        switch (coll->type) {
            case 3:
            case 5:
                dx = pos.x - coll->posP->x;
                dz = pos.z - coll->posP->z;
                distSq = dx * dx + dz * dz;
                hitDist = (50.0f + radius + coll->radius) * (50.0f + radius + coll->radius);
                if (distSq < hitDist) {
                    center.x = 0.5f * (pos.x + coll->posP->x);
                    center.y = 0.0f;
                    center.z = 0.5f * (pos.z + coll->posP->z);
                    fn_1_4DD4(center, 0.5f * sqrtf(distSq));
                }
                break;
        }
    }
    if (pos.z + radius > 450.0f) {
        center.x = pos.x;
        center.y = 0.0f;
        center.z = 500.0f;
        fn_1_4DD4(center, 500.0f - pos.z);
    }
    if (pos.z - radius < -450.0f) {
        center.x = pos.x;
        center.y = 0.0f;
        center.z = -500.0f;
        fn_1_4DD4(center, 500.0f + pos.z);
    }
}

void fn_1_4DD4(HuVecF pos, float radius)
{
    M631_WORK *work = lbl_1_bss_8->data;
    M631_NODE3 *node;

    node = work->free3;
    if (node) {
        work->free3 = node->next;
        node->next = work->head3;
        if (node->next) {
            node->next->prev = node;
        }
        work->head3 = node;
        node->pos = pos;
        fn_1_AFF8(&node->coll, radius, 7);
        fn_1_AF2C(&node->coll, node, fn_1_4F18, fn_1_4F6C, fn_1_5010, &node->pos);
    }
}

void fn_1_4EA4(M631_NODE3 *node)
{
    M631_WORK *work = lbl_1_bss_8->data;

    if (node->prev) {
        node->prev->next = node->next;
    }
    else {
        work->head3 = node->next;
    }
    if (node->next) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = work->free3;
    work->free3 = node;
}

void fn_1_4F18(void *arg)
{
    M631_NODE3 *node = arg;
    M631_WORK *work = lbl_1_bss_8->data;

    if (work->scrollF) {
        node->pos.x -= 3.34f;
    }
}

s32 fn_1_4F6C(void *arg)
{
    M631_NODE3 *node = arg;

    if (node->pos.x < -700.0f) {
        fn_1_4EA4(node);
        return 1;
    }
    return 0;
}

void fn_1_5010(M631_COLL *coll, M631_COLL *other, float dist) { }

void fn_1_5014(HuVecF *pos)
{
    M631_WORK *work = lbl_1_bss_8->data;

    *pos = work->team[0].player[0]->pos;
}

void fn_1_5054(void)
{
    M631_WORK *work = lbl_1_bss_8->data;

    work->unk23B8++;
}

void fn_1_5084(void)
{
    M631_WORK *work = lbl_1_bss_8->data;

    work->unk23B8--;
}

s16 fn_1_50B4(void)
{
    M631_WORK *work = lbl_1_bss_8->data;

    return work->unk23B8;
}

void fn_1_50DC(HuVecF *pos, float dist)
{
    M631_WORK *work = lbl_1_bss_8->data;
    HuVecF vec;
    float angle;

    angle = work->team[1].player[0]->angle;
    vec.x = dist * sin(M_PI * angle / 180.0);
    vec.y = 0.0f;
    vec.z = dist * cos(M_PI * angle / 180.0);
    *pos = vec;
}

s32 fn_1_51D0(float x)
{
    float t;
    s32 pan;

    t = (700.0f + x) / 1400.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (t < 0.0f) {
        t = 0.0f;
    }
    pan = 48.0f + 32.0f * t;
    return pan;
}

/* m631's second retail file starts here (text 0x5284, .rodata 0x290, .data 0x100) */

void fn_1_5284(OMOBJ *obj)
{
    M631_PLAYER *player;
    s32 i;
    HU3D_MOTIONID motId;

    player = obj->data;
    player->obj = obj;
    player->playerNo = obj->work[0];
    player->charNo = GwPlayerConf[player->playerNo].charNo;
    player->grpNo = GwPlayerConf[player->playerNo].grpNo;
    player->padNo = GwPlayerConf[player->playerNo].padNo;
    player->comF = GwPlayerConf[player->playerNo].type;
    player->comDif = GwPlayerConf[player->playerNo].comDif;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    player->mdlId = obj->mdlId[0];
    for (i = 0; i < 8; i++) {
        motId = CharMotionCreate(player->charNo, lbl_1_data_100[i]);
        player->motId[i] = motId;
        obj->mtnId[i] = motId;
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    CharModelAttrReset(player->charNo, HU3D_MOTATTR_PAUSE);
    CharModelAttrSet(player->charNo, HU3D_MOTATTR_LOOP);
    CharModelAttrReset(player->charNo, HU3D_ATTR_DISPOFF);
    CharMotionDataClose(player->charNo);
    CharModelVoiceFlagSet(player->charNo, TRUE);
    CharEffectLayerSet(6);
    CharModelStepSet(player->charNo, 0);
    Hu3DModelLayerSet(player->mdlId, 3);
    player->activeF = 0;
    player->outF = 0;
    player->unk158 = 0;
    player->unk15A = 0;
    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->rot.x = 0.0f;
    player->rot.y = 0.0f;
    player->rot.z = 0.0f;
    player->angle = 0.0f;
    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->unk15C = 0;
    player->unk15E = 0;
    player->unk128 = 0.0f;
    player->unk160 = 0;
    player->unk12C = 360.0f * (frandmod(10001) / 10000.0f);
    Hu3DModelPosSetV(player->mdlId, &player->pos);
    omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelRotSetV(player->mdlId, &player->rot);
    omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
    fn_1_3B44(player);
    obj->objFunc = fn_1_55CC;
}

void fn_1_55CC(OMOBJ *obj)
{
    M631_PLAYER *player;

    player = obj->data;
    if (player->activeF) {
        if (player->teamNo) {
            if (player->outF == 0) {
                if (player->comF) {
                    fn_1_66DC(player);
                }
                else {
                    fn_1_636C(player);
                }
                fn_1_5F20(player);
                fn_1_5870(player);
                fn_1_3B7C(&player->pos);
            }
        }
        else {
            if (player->comF) {
                fn_1_6694(player);
            }
            else {
                fn_1_6090(player);
            }
            fn_1_5BBC(player);
            fn_1_5E5C(player);
            fn_1_56B0(player);
        }
    }
    else if (player->teamNo == 0) {
        fn_1_5E5C(player);
    }
}

void fn_1_56B0(M631_PLAYER *player)
{
    float diff;

    while (player->angle > 180.0f) {
        player->angle -= 360.0f;
    }
    while (player->angle < -180.0f) {
        player->angle += 360.0f;
    }
    while (player->rot.y > 180.0f) {
        player->rot.y -= 360.0f;
    }
    while (player->rot.y < -180.0f) {
        player->rot.y += 360.0f;
    }
    diff = player->angle - player->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        if (diff > 9.0f) {
            diff = 9.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -9.0f) {
            diff = -9.0f;
        }
    }
    player->rot.y += diff;
}

/* @@PART2@@ */

/* @@END@@ */
