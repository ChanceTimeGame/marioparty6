/* @@HEAD@@ */
#include "REL/m638Dll/m638.h"
#include "math.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];


const u16 lbl_1_rodata_10[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

/* .bss comes out in reverse definition order */
M638_RECORD lbl_1_bss_10;
OMOBJMAN *lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    300,
    1,
    fn_1_1EC,
    fn_1_284,
    fn_1_528,
    fn_1_598,
    fn_1_77C,
    fn_1_A28,
    fn_1_D84,
    fn_1_11EC,
    fn_1_11F0,
};

char *lbl_1_data_190[40] = {
    "fa_rdb00", "fa_rdb01", "fa_rdb10", "fa_rdb11", "fa_rdb20", "fa_rdb21", "fa_rdb30", "fa_rdb31",
    "fb_rdb00", "fb_rdb01", "fb_rdb10", "fb_rdb11", "fb_rdb20", "fb_rdb21", "fb_rdb30", "fb_rdb31",
    "fc_rdb00", "fc_rdb01", "fc_rdb10", "fc_rdb11", "fc_rdb20", "fc_rdb21", "fc_rdb30", "fc_rdb31",
    "fd_rdb00", "fd_rdb01", "fd_rdb10", "fd_rdb11", "fd_rdb20", "fd_rdb21", "fd_rdb30", "fd_rdb31",
    "fe_rdb00", "fe_rdb01", "fe_rdb10", "fe_rdb11", "fe_rdb20", "fe_rdb21", "fe_rdb30", "fe_rdb31",
};

/* "\x82\xC8\x82\xB5" is "nashi" (none) in Shift-JIS */
char *lbl_1_data_290[40] = {
    "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5",
    "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "fa_sdb00",
    "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "fb_sdb00", "\x82\xC8\x82\xB5",
    "\x82\xC8\x82\xB5", "fb_sdb01", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5",
    "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "fc_sdb00", "\x82\xC8\x82\xB5",
    "fc_sdb01", "\x82\xC8\x82\xB5", "fc_sdb02", "\x82\xC8\x82\xB5",
    "fd_sdb00", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5",
    "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "fd_sdb01", "\x82\xC8\x82\xB5",
    "fe_sdb01", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5",
    "fe_sdb00", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5", "\x82\xC8\x82\xB5",
};

/* motion time at which the boat reaches each stretch, and its roll there */
float lbl_1_data_330[10][2] = {
    { 0.0f, 0.0f },
    { 245.0f, 10.0f },
    { 285.0f, 0.0f },
    { 287.0f, -10.0f },
    { 350.0f, 0.0f },
    { 362.0f, -10.0f },
    { 480.0f, 0.0f },
    { 505.0f, -10.0f },
    { 535.0f, 0.0f },
    { 600.0f, 0.0f },
};

float lbl_1_data_380[10] = { 0.0f, 0.0f, 0.0f, 14.67f, 11.5f, 0.0f, 6.2f, 22.45f, 0.0f, 0.0f };

s32 lbl_1_data_3A8[73] = {
    DATANUM(DATA_m638, 0x00), DATANUM(DATA_m638, 0x01), DATANUM(DATA_m638, 0x02), DATANUM(DATA_m638, 0x03),
    DATANUM(DATA_m638, 0x04), DATANUM(DATA_m638, 0x05), DATANUM(DATA_m638, 0x06), DATANUM(DATA_m638, 0x07),
    DATANUM(DATA_m638, 0x08), DATANUM(DATA_m638, 0x09), DATANUM(DATA_m638, 0x0A), DATANUM(DATA_m638, 0x0B),
    DATANUM(DATA_m638, 0x0C), DATANUM(DATA_m638, 0x0D), DATANUM(DATA_m638, 0x0E), DATANUM(DATA_m638, 0x0F),
    DATANUM(DATA_m638, 0x10), DATANUM(DATA_m638, 0x11), DATANUM(DATA_m638, 0x12), DATANUM(DATA_m638, 0x13),
    DATANUM(DATA_m638, 0x14), DATANUM(DATA_m638, 0x15), DATANUM(DATA_m638, 0x16), DATANUM(DATA_m638, 0x17),
    DATANUM(DATA_m638, 0x18), DATANUM(DATA_m638, 0x19), DATANUM(DATA_m638, 0x1A), DATANUM(DATA_m638, 0x1B),
    DATANUM(DATA_m638, 0x1C), DATANUM(DATA_m638, 0x1D), DATANUM(DATA_m638, 0x1E), DATANUM(DATA_m638, 0x1F),
    DATANUM(DATA_m638, 0x20), DATANUM(DATA_m638, 0x21), DATANUM(DATA_m638, 0x22), DATANUM(DATA_m638, 0x23),
    DATANUM(DATA_m638, 0x24), DATANUM(DATA_m638, 0x25), DATANUM(DATA_m638, 0x26), DATANUM(DATA_m638, 0x27),
    DATANUM(DATA_m638, 0x28), DATANUM(DATA_m638, 0x29), DATANUM(DATA_m638, 0x2A), DATANUM(DATA_m638, 0x2B),
    DATANUM(DATA_m638, 0x2C), DATANUM(DATA_m638, 0x2D), DATANUM(DATA_m638, 0x2E), DATANUM(DATA_m638, 0x2F),
    DATANUM(DATA_m638, 0x30), DATANUM(DATA_m638, 0x35), DATANUM(DATA_m638, 0x36), DATANUM(DATA_m638, 0x37),
    DATANUM(DATA_m638, 0x38), DATANUM(DATA_m638, 0x39), DATANUM(DATA_m638, 0x3A), DATANUM(DATA_m638, 0x3B),
    DATANUM(DATA_m638, 0x3C), DATANUM(DATA_m638, 0x3D), DATANUM(DATA_m638, 0x3E), DATANUM(DATA_m638, 0x3F),
    DATANUM(DATA_m638, 0x40), DATANUM(DATA_m638, 0x41), DATANUM(DATA_m638, 0x42), DATANUM(DATA_m638, 0x43),
    DATANUM(DATA_m638, 0x44), DATANUM(DATA_m638, 0x45), DATANUM(DATA_m638, 0x46), DATANUM(DATA_m638, 0x47),
    DATANUM(DATA_m638, 0x48), DATANUM(DATA_m638, 0x49), DATANUM(DATA_m638, 0x4A), DATANUM(DATA_m638, 0x4B),
    DATANUM(DATA_m638, 0x4C),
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
    OMOBJ *obj;
    s32 i;
    M638_WORK *work;

    lbl_1_bss_C = omInitObjMan(10, 0x1000);
    omGameSysInit(lbl_1_bss_C);
    obj = omAddObjEx(lbl_1_bss_C, 0x65, 0, 0, -1, fn_1_1988);
    lbl_1_bss_4 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M638_WORK), HU_MEMNUM_OVL);
    work = obj->data;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_C, 0x64, 1, 5, 0, fn_1_67EC);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M638_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    fn_1_1CD4(work);
    fn_1_1294();
    fn_1_165C(&work->camera);
    fn_1_13B4(work);
    fn_1_1470(work);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1EC(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;

    work->record = GWRecordGet(GW_RECORD_M638);
    if (work->record == 0) {
        work->record = 18000;
    }
    work->timer = MgTimerCreate(1);
    MgTimerParamSet(work->timer, 0, 18000, work->record);
    MgTimerRecordDispOn(work->timer);
    fn_1_3804(work);
    fn_1_1E58(work);
    fn_1_4E48(work);
    MgSeqModeNext();
}

void fn_1_284(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;
    float t;

    switch (work->fadeInMode) {
        case 0:
            MgSeqModeChangeOff();
            work->team[0].player[0]->speed = 10.0f;
            work->team[0].player[1]->speed = 10.0f;
            work->team[1].player[0]->speed = 10.0f;
            work->team[1].player[1]->speed = 10.0f;
            work->team[0].speed = 0.3f;
            work->team[1].speed = 0.3f;
            work->time = 0.0f;
            work->camera.split = 640.0f;
            work->fadeInMode++;
            break;
        case 1:
            work->time += 1.0f;
            if (work->time >= 90.0f) {
                work->time = 0.0f;
                work->fadeInMode++;
            }
            break;
        case 2:
            work->time += 1.0f;
            t = work->time / 60.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            work->camera.split = 640.0f * (1.0f - t) + 320.0f * t;
            if (work->time >= 60.0f) {
                work->time = 0.0f;
                work->fadeInMode++;
            }
            break;
        case 3:
            espAttrReset(work->espId[0], 4);
            espAttrReset(work->espId[1], 4);
            espAttrReset(work->espId[2], 4);
            work->camera.split = 320.0f;
            work->fadeInMode++;
        case 4:
            work->time += 1.0f;
            if (work->time >= 100.0f) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_528(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;

    switch (work->startMode) {
        case 0:
            lbl_1_bss_8 = HuAudBGMPlay(79);
            work->startMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_598(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;
    s32 doneA;
    s32 doneB;
    float time[2];

    switch (work->mainMode) {
        case 0:
            MgTimerModeOnSet(work->timer, 0);
            HuAudFXPlay(13);
            espAttrReset(work->team[0].espId[0], 4);
            espAttrReset(work->team[1].espId[0], 4);
            espAttrReset(work->team[0].espId[1], 4);
            espAttrReset(work->team[1].espId[1], 4);
            work->team[0].activeF = 1;
            work->team[1].activeF = 1;
            work->mainMode++;
            break;
        case 1:
            doneA = work->team[0].count == 10;
            doneB = work->team[1].count == 10;
            if (doneA || doneB) {
                time[0] = Hu3DMotionTimeGet(work->team[0].stage.riverMdlId);
                time[1] = Hu3DMotionTimeGet(work->team[1].stage.riverMdlId);
                if (doneA && doneB) {
                    if (time[0] > time[1]) {
                        work->winTeam = 0;
                    }
                    else if (time[1] > time[0]) {
                        work->winTeam = 1;
                    }
                    else {
                        work->winTeam = frandmod(2);
                    }
                }
                else if (doneA) {
                    work->winTeam = 0;
                }
                else {
                    work->winTeam = 1;
                }
                if (work->winTeam == 0) {
                    HuAudFXPlay(1893);
                }
                else if (work->winTeam == 1) {
                    HuAudFXPlay(1894);
                }
                MgTimerModeOffSet(work->timer);
                work->team[0].activeF = 0;
                work->team[1].activeF = 0;
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_77C(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;
    s32 i;

    switch (work->finishMode) {
        case 0:
            HuAudSStreamFadeOut(lbl_1_bss_8, 100);
            for (i = 0; i < 5; i++) {
                espAttrSet(work->team[0].espId[i], 4);
                espAttrSet(work->team[1].espId[i], 4);
            }
            work->team[0].activeF = 0;
            work->team[1].activeF = 0;
            work->team[0].unk308 = 0.0f;
            work->team[1].unk308 = 0.0f;
            work->team[0].unk304 = work->team[0].speed;
            work->team[1].unk304 = work->team[1].speed;
            work->team[0].mode = 0;
            work->team[1].mode = 0;
            if (work->winTeam < 0) {
                MgSeqWinnerSet(-1, -1, -1, -1);
                fn_1_7660(fn_1_66C0, &work->team[0]);
                fn_1_7660(fn_1_66C0, &work->team[1]);
            }
            else {
                espAttrSet(work->espId[0], 4);
                espAttrSet(work->espId[1], 4);
                espAttrSet(work->espId[2], 4);
                MgSeqWinnerSet(work->team[work->winTeam].player[0]->charNo, work->team[work->winTeam].player[1]->charNo, -1, -1);
                work->timerValue = MgTimerValueGet(work->timer);
                if (work->timerValue < work->record && !_CheckFlag(FLAG_MG_PRACTICE)
                    && (work->team[work->winTeam].player[0]->comF == 0 || work->team[work->winTeam].player[1]->comF == 0)) {
                    work->recordF = 1;
                    MgSeqRecordSet(work->timerValue);
                    GWRecordSet(GW_RECORD_M638, work->timerValue);
                }
                if (fn_1_7660(fn_1_6374, work)) {
                    work->camera.unk0 = 0.0f;
                }
                fn_1_7660(fn_1_647C, &work->team[work->winTeam]);
                fn_1_7660(fn_1_66C0, &work->team[work->winTeam ^ 1]);
                work->team[work->winTeam].boat.unk18 = work->team[work->winTeam].boat.rot.x;
                work->team[work->winTeam].boat.moveF = 0;
            }
            work->finishMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_A28(s16 mode, s16 frameNo)
{
    float waitTime[2] = { 240.0f, 270.0f };
    M638_WORK *work = lbl_1_bss_4->data;

    work->winTime += 1.0f;
    switch (work->preWinnerMode) {
        case 0:
            MgSeqModeChangeOff();
            if (work->winTeam >= 0) {
                if (work->recordF) {
                    fn_1_7660(fn_1_6790, &lbl_1_bss_10);
                    lbl_1_bss_10.mode = 0;
                    lbl_1_bss_10.timer = work->timer;
                }
                work->time = 0.0f;
                work->preWinnerMode = 1;
            }
            else {
                work->preWinnerMode = 10;
            }
            break;
        case 1:
            work->time += 1.0f;
            if (work->time >= 30.0f) {
                work->preWinnerMode++;
            }
            break;
        case 2:
            if (work->team[work->winTeam].mode == 2) {
                fn_1_7660(fn_1_6FE4, work->team[work->winTeam].player[0]);
                fn_1_7660(fn_1_6FE4, work->team[work->winTeam].player[1]);
                work->preWinnerMode++;
            }
            break;
        case 3:
            if (work->team[work->winTeam].player[0]->mode == 2 && work->team[work->winTeam].player[1]->mode == 2) {
                work->preWinnerMode = 100;
            }
            break;
        case 10:
            if (work->team[0].mode == 2) {
                fn_1_7660(fn_1_6FE4, work->team[0].player[0]);
                fn_1_7660(fn_1_6FE4, work->team[0].player[1]);
                fn_1_7660(fn_1_6FE4, work->team[1].player[0]);
                fn_1_7660(fn_1_6FE4, work->team[1].player[1]);
                work->preWinnerMode++;
            }
            break;
        case 11:
            if (work->team[0].player[0]->mode == 2 && work->team[0].player[1]->mode == 2 && work->team[1].player[0]->mode == 2
                && work->team[1].player[1]->mode == 2) {
                work->preWinnerMode = 100;
            }
            break;
        case 100:
            work->time = 0.0f;
            work->preWinnerMode++;
        case 101:
            work->time += 1.0f;
            if (work->time >= 30.0f) {
                if (work->winTeam < 0) {
                    MgSeqModeNext();
                }
                else if (work->winTime > waitTime[work->recordF]) {
                    MgSeqModeNext();
                }
                else {
                    MgSeqModeChangeOn();
                    work->preWinnerMode++;
                }
            }
            break;
        case 102:
            break;
    }
}

void fn_1_D84(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;

    switch (work->winnerMode) {
        case 0:
            if (work->winTeam < 0) {
                CharMotionShiftSet(work->team[0].player[0]->charNo, work->team[0].player[0]->motId[3], 0.0f, 5.0f, 0);
                CharMotionShiftSet(work->team[0].player[1]->charNo, work->team[0].player[1]->motId[3], 0.0f, 5.0f, 0);
                CharMotionShiftSet(work->team[1].player[0]->charNo, work->team[1].player[0]->motId[3], 0.0f, 5.0f, 0);
                CharMotionShiftSet(work->team[1].player[1]->charNo, work->team[1].player[1]->motId[3], 0.0f, 5.0f, 0);
                CharLoseVoicePlay(work->team[0].player[0]->charNo, work->team[0].player[1]->charNo, work->team[1].player[0]->charNo,
                    work->team[1].player[1]->charNo);
                Hu3DModelObjPosGet(work->team[0].boat.baseMdlId, "l", &work->team[0].player[0]->pos);
                Hu3DModelObjPosGet(work->team[0].boat.baseMdlId, "r", &work->team[0].player[1]->pos);
                work->team[0].player[0]->rot.y = 0.0f;
                work->team[0].player[1]->rot.y = 0.0f;
                Hu3DModelHookObjReset(work->team[0].boat.baseMdlId, "l");
                Hu3DModelHookObjReset(work->team[0].boat.baseMdlId, "r");
                fn_1_7554(work->team[0].player[0]);
                fn_1_7554(work->team[0].player[1]);
                Hu3DModelObjPosGet(work->team[1].boat.baseMdlId, "l", &work->team[1].player[0]->pos);
                Hu3DModelObjPosGet(work->team[1].boat.baseMdlId, "r", &work->team[1].player[1]->pos);
                work->team[1].player[0]->rot.y = 0.0f;
                work->team[1].player[1]->rot.y = 0.0f;
                Hu3DModelHookObjReset(work->team[1].boat.baseMdlId, "l");
                Hu3DModelHookObjReset(work->team[1].boat.baseMdlId, "r");
                fn_1_7554(work->team[1].player[0]);
                fn_1_7554(work->team[1].player[1]);
            }
            else {
                CharMotionShiftSet(work->team[work->winTeam].player[0]->charNo, work->team[work->winTeam].player[0]->motId[2], 0.0f, 5.0f, 0);
                CharMotionShiftSet(work->team[work->winTeam].player[1]->charNo, work->team[work->winTeam].player[1]->motId[2], 0.0f, 5.0f, 0);
                GWMgCoinBonusSet(work->team[work->winTeam].player[0]->playerNo, 10);
                GWMgCoinBonusSet(work->team[work->winTeam].player[1]->playerNo, 10);
                Hu3DModelObjPosGet(work->team[work->winTeam].boat.baseMdlId, "l", &work->team[work->winTeam].player[0]->pos);
                Hu3DModelObjPosGet(work->team[work->winTeam].boat.baseMdlId, "r", &work->team[work->winTeam].player[1]->pos);
                work->team[work->winTeam].player[0]->rot.y = 0.0f;
                work->team[work->winTeam].player[1]->rot.y = 0.0f;
                Hu3DModelHookObjReset(work->team[work->winTeam].boat.baseMdlId, "l");
                Hu3DModelHookObjReset(work->team[work->winTeam].boat.baseMdlId, "r");
                fn_1_7554(work->team[work->winTeam].player[0]);
                fn_1_7554(work->team[work->winTeam].player[1]);
            }
            work->winnerMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_11EC(s16 mode, s16 frameNo) { }

void fn_1_11F0(s16 mode, s16 frameNo)
{
    M638_WORK *work = lbl_1_bss_4->data;

    MgTimerKill(work->timer);
    espKill(work->espId[0]);
    espKill(work->espId[1]);
    espKill(work->espId[2]);
    espKill(work->team[0].espId[0]);
    espKill(work->team[0].espId[1]);
    espKill(work->team[0].espId[2]);
    espKill(work->team[0].espId[3]);
    espKill(work->team[0].espId[4]);
    espKill(work->team[1].espId[0]);
    espKill(work->team[1].espId[1]);
    espKill(work->team[1].espId[2]);
    espKill(work->team[1].espId[3]);
    espKill(work->team[1].espId[4]);
}

void fn_1_1294(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DCameraCreate(lbl_1_rodata_10[i]);
        Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 100.0f, 20.0f, 40000.0f, 0.6f);
        Hu3DCameraPosSet(lbl_1_rodata_10[i], 0.0f, -80.0f, 400.0f, 0.0f, 1.0f, 0.0f, 0.0f, -470.0f, -1200.0f);
    }
}

void fn_1_13B4(M638_WORK *work)
{
    HuVecF dir;
    HU3D_LIGHTID lightId;

    PSVECSubtract(&work->lightTarget, &work->lightPos, &dir);
    PSVECNormalize(&dir, &dir);
    if (work->nightF) {
        lightId = Hu3DGLightCreate(work->lightPos.x, work->lightPos.y, work->lightPos.z, dir.x, dir.y, dir.z, 0x5F, 0x5F, 0x7F);
    }
    else {
        lightId = Hu3DGLightCreate(work->lightPos.x, work->lightPos.y, work->lightPos.z, dir.x, dir.y, dir.z, 0xCF, 0xCF, 0xCF);
    }
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_1470(M638_WORK *work)
{
    HuVecF camUp;
    HuVecF dir;
    HuVecF side;
    HuVecF pos;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    pos.x = work->lightPos.x;
    pos.y = 0.3f * work->lightPos.y;
    pos.z = 0.3f * work->lightPos.z;
    PSVECSubtract(&pos, &work->lightTarget, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DShadowMultiCreate(100.0f, 20.0f, 40000.0f, lbl_1_rodata_10[0] | lbl_1_rodata_10[1]);
    Hu3DShadowMultiTPLvlSet(0.5f, lbl_1_rodata_10[0] | lbl_1_rodata_10[1]);
    Hu3DShadowMultiPosSet(&pos, &camUp, &work->lightTarget, lbl_1_rodata_10[0] | lbl_1_rodata_10[1]);
    if (work->nightF) {
        Hu3DShadowMultiColSet(0x0F, 0x0F, 0x5F, lbl_1_rodata_10[0] | lbl_1_rodata_10[1]);
    }
    else {
        Hu3DShadowMultiColSet(0x3F, 0x3F, 0x3F, lbl_1_rodata_10[0] | lbl_1_rodata_10[1]);
    }
}

void fn_1_165C(M638_CAMERA *camera)
{
    camera->unk0 = 0.0f;
    camera->split = 320.0f;
    fn_1_16AC(camera);
}

void fn_1_16AC(M638_CAMERA *camera)
{
    s32 i;
    float aspect;

    i = 0;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], 0.0f, 0.0f, 16.0f + camera->split, 480.0f, 0.0f, 1.0f);
    i++;
    Hu3DCameraViewportSet(lbl_1_rodata_10[i], camera->split - 16.0f, 0.0f, 16.0f + (640.0f - camera->split), 480.0f, 0.0f, 1.0f);
    i = 0;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], 0, 0, camera->split, 480);
    i++;
    Hu3DCameraScissorSet(lbl_1_rodata_10[i], camera->split, 0, 640.0f - camera->split, 480);
    i = 0;
    aspect = (0.9f * camera->split) / 480.0f;
    if (aspect < 0.6f) {
        aspect = 0.6f;
    }
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 100.0f, 20.0f, 40000.0f, aspect);
    i++;
    aspect = (0.9f * (640.0f - camera->split)) / 480.0f;
    if (aspect < 0.6f) {
        aspect = 0.6f;
    }
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[i], 100.0f, 20.0f, 40000.0f, aspect);
}

void fn_1_1988(OMOBJ *obj)
{
    fn_1_75BC();
    obj->objFunc = fn_1_19C0;
}

void fn_1_19C0(OMOBJ *obj)
{
    M638_WORK *work = lbl_1_bss_4->data;

    fn_1_2288(&work->team[0]);
    fn_1_2288(&work->team[1]);
    fn_1_4B4C(&work->team[0].stage);
    fn_1_4B4C(&work->team[1].stage);
    fn_1_5378(work);
    fn_1_16AC(&work->camera);
    fn_1_7754();
}

void fn_1_1CD4(M638_WORK *work)
{
    s32 i;

    work->team[0].player[0] = NULL;
    work->team[0].player[1] = NULL;
    work->team[1].player[0] = NULL;
    work->team[1].player[1] = NULL;
    for (i = 0; i < 73; i++) {
        work->mdlId[i] = -1;
    }
    for (i = 0; i < 1; i++) {
        work->unk7A4[i] = -1;
    }
    work->nightF = GWMgTimeGet() == 1;
    work->mainMode = 0;
    work->fadeInMode = 0;
    work->startMode = 0;
    work->preWinnerMode = 0;
    work->finishMode = 0;
    work->winnerMode = 0;
    work->winTeam = -1;
    work->winTime = 0.0f;
    work->recordF = 0;
    work->lightPos.x = 0.0f;
    work->lightPos.y = 500.0f;
    work->lightPos.z = 1000.0f;
    work->lightTarget.x = 0.0f;
    work->lightTarget.y = 0.0f;
    work->lightTarget.z = 1.0f;
    fn_1_4D68(work);
}

void fn_1_1E58(M638_WORK *work)
{
    fn_1_309C(&work->team[0].boat, 0);
    fn_1_309C(&work->team[1].boat, 1);
    Hu3DModelHookSet(work->team[0].boat.mdlId, "rlever", work->team[0].boat.rLeverMdlId);
    Hu3DModelHookSet(work->team[0].boat.mdlId, "llever", work->team[0].boat.lLeverMdlId);
    Hu3DModelHookSet(work->team[1].boat.mdlId, "rlever", work->team[1].boat.rLeverMdlId);
    Hu3DModelHookSet(work->team[1].boat.mdlId, "llever", work->team[1].boat.lLeverMdlId);
    fn_1_1F18(&work->team[0], 0);
    fn_1_1F18(&work->team[1], 1);
    fn_1_5528(&work->team[0].splash, 0);
    fn_1_5528(&work->team[1].splash, 1);
}

void fn_1_1F18(M638_TEAM *team, s32 teamNo)
{
    HU3D_MODELID mdlId;
    s32 i;
    M638_WORK *work = lbl_1_bss_4->data;

    Hu3DModelHookSet(team->boat.baseMdlId, "l", team->player[0]->mdlId);
    Hu3DModelHookSet(team->boat.baseMdlId, "r", team->player[1]->mdlId);
    team->player[0]->leverMdlId = team->boat.lLeverMdlId;
    team->player[1]->leverMdlId = team->boat.rLeverMdlId;
    team->side = 0;
    team->count = 0;
    team->activeF = 0;
    team->speed = 0.0f;
    team->rowTime = 0;
    team->waveNo = 0;
    team->teamNo = teamNo;
    team->cameraBit = lbl_1_rodata_10[teamNo];
    team->unk320 = 0.0f;
    team->camZoom = 0.0f;
    for (i = 0; i < 2; i++) {
        if (work->mdlId[0x21] < 0) {
            mdlId = work->mdlId[0x21] = Hu3DModelCreateData(lbl_1_data_3A8[0x21]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x21]);
        }
        team->wave[i].mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 5);
        Hu3DModelPosSet(mdlId, 0.0f, -120.0f, 125.0f);
        Hu3DModelRotSet(mdlId, 75.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
        Hu3DMotionSpeedSet(mdlId, 0.75f);
        Hu3DModelScaleSet(mdlId, 1.5f, 1.5f, 1.5f);
    }
    if (work->mdlId[0x22] < 0) {
        mdlId = work->mdlId[0x22] = Hu3DModelCreateData(lbl_1_data_3A8[0x22]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x22]);
    }
    team->wakeMdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 5);
    team->wakePos.x = 0.0f;
    team->wakePos.y = -120.0f;
    team->wakePos.z = 400.0f;
    Hu3DModelPosSetV(mdlId, &team->wakePos);
    Hu3DModelRotSet(mdlId, 75.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
    Hu3DMotionSpeedSet(mdlId, 7.28f);
    team->seNo = -1;
    team->unk340 = -1;
}

void fn_1_2288(M638_TEAM *team)
{
    s32 seNo[2] = { 1883, 1884 };
    HuVecF pos;
    float target;
    float speed;
    float motTime;
    float roll;
    float pi;
    float pi2;
    float pi3;
    M638_ITEM *fish;
    M638_WORK *work = lbl_1_bss_4->data;

    if (team->activeF) {
        team->blinkTime++;
        if (team->blinkTime > 5) {
            espAttrSet(team->espId[team->side * 2 + 1 + team->blinkNo], 4);
            team->blinkTime = 0;
            team->blinkNo ^= 1;
            espAttrReset(team->espId[team->side * 2 + 1 + team->blinkNo], 4);
        }
        fn_1_2CDC(team);
    }
    if (team->boat.moveF) {
        if (team->player[0]->unk5C || team->player[1]->unk5C) {
            team->rowTime = 0;
        }
        else if (team->player[0]->unk5A || team->player[1]->unk5A) {
            team->rowTime = 10;
        }
        else if (team->rowTime > 0) {
            team->rowTime--;
        }
        if (team->rowTime) {
            team->boat.speed += 0.05f;
            if (team->boat.speed > 1.0f) {
                team->boat.speed = 1.0f;
            }
            target = -15.0f * team->boat.speed;
            team->boat.unk10 = 0.0f;
            if (team->boat.unk14 < 1.0f) {
                team->boat.unk14 += 0.1f;
            }
        }
        else {
            team->boat.speed *= 0.995f;
            if (team->boat.speed < 0.005f) {
                team->boat.speed = 0.0f;
            }
            team->boat.unk10 += 5.0f;
            while (team->boat.unk10 > 360.0f) {
                team->boat.unk10 -= 360.0f;
            }
            target = -15.0f * team->boat.speed * cos(team->boat.unk10 * acosf(-1.0f) / 180.0f);
            if (team->boat.unk14 > 0.5f) {
                team->boat.unk14 -= 0.1f;
            }
        }
        if (team->boat.rot.x > target) {
            team->boat.rot.x -= team->boat.speed;
            if (team->boat.rot.x < target) {
                team->boat.rot.x = target;
            }
        }
        if (team->boat.rot.x < target) {
            team->boat.rot.x += team->boat.speed;
            if (team->boat.rot.x > target) {
                team->boat.rot.x = target;
            }
        }
    }
    motTime = Hu3DMotionTimeGet(team->stage.riverMdlId);
    if (motTime >= lbl_1_data_330[team->boat.posNo + 1][0]) {
        team->boat.posNo++;
    }
    roll = team->boat.unk14 * lbl_1_data_330[team->boat.posNo][1];
    if (team->boat.rot.z < roll) {
        team->boat.rot.z += 0.05f;
    }
    if (team->boat.rot.z > roll) {
        team->boat.rot.z -= 0.05f;
    }
    Hu3DMotionSpeedSet(team->stage.waterMdlId, team->speed);
    Hu3DMotionSpeedSet(team->stage.riverMdlId, team->speed);
    Hu3DMotionClusterTimeSet(team->stage.waterMdlId, 0, motTime);
    if (team->speed > 0.2f) {
        speed = (team->speed - 0.2f) / 0.2f;
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        Hu3DModelAttrReset(team->wakeMdlId, HU3D_ATTR_DISPOFF);
    }
    else {
        speed = 0.0f;
        Hu3DModelAttrSet(team->wakeMdlId, HU3D_ATTR_DISPOFF);
    }
    team->wakePos.z = 800.0f - 400.0f * speed;
    Hu3DModelPosSetV(team->wakeMdlId, &team->wakePos);
    fn_1_3518(&team->boat, team->activeF, team->speed);
    Hu3DModelRotSetV(team->boat.mdlId, &team->boat.rot);
    Hu3DModelRotSetV(team->boat.baseMdlId, &team->boat.rot);
    if (Hu3DMotionTimeGet(team->stage.riverMdlId) >= work->countTime[team->count]) {
        espAttrSet(team->espId[team->side * 2 + 1], 4);
        espAttrSet(team->espId[team->side * 2 + 2], 4);
        team->count++;
        team->side = work->countSide[team->count];
        if (team->count < 10) {
            if (team->activeF) {
                espAttrReset(team->espId[team->side * 2 + 1 + team->blinkNo], 4);
            }
            if (fn_1_7660(fn_1_2ED0, &team->wave[team->waveNo])) {
                team->wave[team->waveNo].mode = 0;
                team->waveNo ^= 1;
            }
            fish = &team->stage.fish[team->side][team->stage.fishNo[team->side]];
            if (fn_1_7660(fn_1_2F94, fish)) {
                Hu3DModelObjPosGet(team->stage.unk1FC[team->count - 1], "db_ab", &pos);
                fish->pos.x = 152.22f * sin(lbl_1_data_380[team->count - 1] * acosf(-1.0f) / 180.0f);
                fish->pos.y = -152.22f * cos(lbl_1_data_380[team->count - 1] * acosf(-1.0f) / 180.0f);
                fish->pos.z = pos.z;
                Hu3DModelAttrSet(team->stage.unk210[team->count - 1], HU3D_ATTR_DISPOFF);
                Hu3DModelRotSet(fish->mdlId, 0.0f, 0.0f, lbl_1_data_380[team->count - 1]);
                fish->mode = 0;
                team->stage.fishNo[team->side] ^= 1;
                if (team->teamNo == 0) {
                    if (team->side) {
                        HuAudFXPlay(1887);
                    }
                    else {
                        HuAudFXPlay(1889);
                    }
                }
                else {
                    if (team->side) {
                        HuAudFXPlay(1888);
                    }
                    else {
                        HuAudFXPlay(1890);
                    }
                }
            }
        }
        if (fn_1_7660(fn_1_368C, &team->boat)) {
            team->boat.waveTime = 0;
        }
    }
    if (team->camZoom < team->speed - 0.1f) {
        team->camZoom += 0.005f;
        if (team->camZoom > 0.4f) {
            team->camZoom = 0.4f;
        }
    }
    else if (team->camZoom > team->speed) {
        team->camZoom -= 0.01f;
        if (team->camZoom < 0.0f) {
            team->camZoom = 0.0f;
        }
    }
    Hu3DCameraPosSet(team->cameraBit, 0.0f, -80.0f, 400.0f + 100.0f * team->camZoom, 0.0f, 1.0f, 0.0f, 0.0f, -470.0f, -1200.0f);
    fn_1_56B4(&team->splash);
    if (team->speed > 0.0f) {
        if (team->seNo == -1) {
            team->seNo = HuAudFXPlay(seNo[team->teamNo]);
        }
    }
    else if (team->seNo > -1) {
        HuAudFXStop(team->seNo);
        team->seNo = -1;
    }
}

void fn_1_2CDC(M638_TEAM *team)
{
    float speed = 0.0f;
    float extra = 0.0f;
    s32 i;

    if (team->player[0]->unk5C) {
        team->player[1]->speed *= 0.8f;
    }
    if (team->player[1]->unk5C) {
        team->player[0]->speed *= 0.8f;
    }
    for (i = 0; i < 2; i++) {
        if (team->player[i]->speed > 10.0f) {
            speed += 0.5f;
            extra += 0.05f * (team->player[i]->speed - 10.0f);
        }
        else {
            speed += 0.05f * team->player[i]->speed;
        }
    }
    team->speed = 0.3f * speed + 0.1f * extra;
    if ((team->player[0]->unk5C || team->player[1]->unk5C) && team->speed > 0.0f) {
        fn_1_5760(&team->splash, team->speed / 0.4f);
        if (team->teamNo == 0) {
            HuAudFXPlay(1885);
        }
        else {
            HuAudFXPlay(1886);
        }
    }
}

s32 fn_1_2ED0(void *arg)
{
    s32 result = 0;
    M638_ITEM *wave = arg;

    switch (wave->mode) {
        case 0:
            Hu3DModelAttrReset(wave->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(wave->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(wave->mdlId, 0.0f);
            wave->mode++;
        case 1:
            if (Hu3DMotionEndCheck(wave->mdlId)) {
                Hu3DModelAttrSet(wave->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(wave->mdlId, HU3D_MOTATTR_PAUSE);
                result = 1;
            }
            break;
    }
    return result;
}

s32 fn_1_2F94(void *arg)
{
    s32 result = 0;
    M638_ITEM *fish = arg;

    switch (fish->mode) {
        case 0:
            Hu3DModelAttrReset(fish->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(fish->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(fish->mdlId, HU3D_CLUSTER_ATTR_PAUSE);
            Hu3DMotionTimeSet(fish->mdlId, 0.0f);
            Hu3DMotionClusterTimeSet(fish->mdlId, 0, 0.0f);
            Hu3DModelPosSetV(fish->mdlId, &fish->pos);
            fish->mode++;
        case 1:
            if (Hu3DMotionEndCheck(fish->mdlId)) {
                Hu3DModelAttrSet(fish->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(fish->mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(fish->mdlId, HU3D_CLUSTER_ATTR_PAUSE);
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_309C(M638_BOAT *boat, s32 teamNo)
{
    HU3D_MODELID mdlId;
    M638_WORK *work = lbl_1_bss_4->data;

    boat->rot.x = 0.0f;
    boat->rot.y = 0.0f;
    boat->rot.z = 0.0f;
    boat->speed = 0.0f;
    boat->unk10 = 0.0f;
    boat->unk14 = 0.0f;
    boat->posNo = 0;
    boat->leverTime = 0;
    boat->waveTime = 0;
    boat->unk18 = 0.0f;
    boat->moveF = 1;
    if (work->mdlId[teamNo + 0x1D] < 0) {
        mdlId = work->mdlId[teamNo + 0x1D] = Hu3DModelCreateData(lbl_1_data_3A8[teamNo + 0x1D]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[teamNo + 0x1D]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSetV(mdlId, &boat->rot);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
    Hu3DModelShadowMapObjSet(mdlId, "tenban");
    boat->mdlId = mdlId;
    if (work->mdlId[0x1C] < 0) {
        mdlId = work->mdlId[0x1C] = Hu3DModelCreateData(lbl_1_data_3A8[0x1C]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x1C]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSetV(mdlId, &boat->rot);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
    Hu3DModelShadowSet(mdlId);
    boat->baseMdlId = mdlId;
    if (work->mdlId[0x1F] < 0) {
        mdlId = work->mdlId[0x1F] = Hu3DModelCreateData(lbl_1_data_3A8[0x1F]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x1F]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
    boat->lLeverMdlId = mdlId;
    if (work->mdlId[0x1F] < 0) {
        mdlId = work->mdlId[0x1F] = Hu3DModelCreateData(lbl_1_data_3A8[0x1F]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x1F]);
    }
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[teamNo]);
    boat->rLeverMdlId = mdlId;
}

void fn_1_3518(M638_BOAT *boat, s32 activeF, float speed)
{
    float t;

    if (activeF) {
        t = speed / 0.3f;
        if (t > 1.0f) {
            t = 1.0f;
        }
    }
    else if (speed > 0.0f) {
        boat->leverTime++;
        boat->leverTime %= 47;
        if (boat->leverTime < 3) {
            t = boat->leverTime / 3.0f;
        }
        else if (boat->leverTime < 31) {
            t = 1.0f;
        }
        else {
            t = 0.0f;
        }
    }
    else {
        t = 0.0f;
    }
    Hu3DMotionTimeSet(boat->mdlId, 16.0f * t);
}

s32 fn_1_368C(void *arg)
{
    s32 result = 0;
    M638_BOAT *boat = arg;
    float angle;
    float y;

    boat->waveTime++;
    angle = 36.0f * boat->waveTime;
    if (angle > 180.0f) {
        angle -= 180.0f;
    }
    y = 4.0 * sin(angle * acosf(-1.0f) / 180.0f);
    if (boat->waveTime >= 20) {
        y = 0.0f;
        result = 1;
    }
    Hu3DModelPosSet(boat->mdlId, 0.0f, y, 0.0f);
    Hu3DModelPosSet(boat->baseMdlId, 0.0f, y, 0.0f);
    return result;
}

void fn_1_3804(M638_WORK *work)
{
    Hu3DReflectMapSet(HuDataSelHeapReadNum(DATANUM(DATA_m638, 0x34), HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_386C(&work->team[0].stage, 0);
    fn_1_386C(&work->team[1].stage, 1);
    fn_1_4948(&work->team[0].stage);
    fn_1_4948(&work->team[1].stage);
}

/* @@PART2@@ */
#include "game/pad.h"
#include "string.h"

/* Part 2's own declarations (functions the unit header lacks, file 2's task list) */

void fn_1_5D0C(M638_COURSE *course, float time);
s32 fn_1_6098(void *arg);
s32 fn_1_61D0(void *arg);
void fn_1_6B00(OMOBJ *obj);
void fn_1_6C98(M638_PLAYER *player);
void fn_1_6E40(M638_PLAYER *player);
s32 fn_1_71DC(M638_PLAYER *player);
s32 fn_1_72D0(M638_PLAYER *player);
s32 fn_1_7344(s32 dif);
void fn_1_745C(M638_PLAYER *player);
void fn_1_76C8(M638_TASK **taskP);

void fn_1_386C(M638_STAGE *stage, s32 side)
{
    s32 i;
    s32 j;
    s32 tblNo;
    M638_WORK *work;
    HU3D_MODELID mdlId;

    work = lbl_1_bss_4->data;
    if (work->mdlId[0x15] < 0) {
        mdlId = work->mdlId[0x15] = Hu3DModelCreateData(lbl_1_data_3A8[0x15]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x15]);
    }
    stage->riverMdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    if (work->nightF) {
        if (work->mdlId[0x46] < 0) {
            mdlId = work->mdlId[0x46] = Hu3DModelCreateData(lbl_1_data_3A8[0x46]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x46]);
        }
    }
    else {
        if (work->mdlId[0x18] < 0) {
            mdlId = work->mdlId[0x18] = Hu3DModelCreateData(lbl_1_data_3A8[0x18]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x18]);
        }
    }
    stage->waterMdlId = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionClusterTimeSet(mdlId, 0, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_CLUSTER_ATTR_PAUSE);
    for (i = 0; i < 4; i++) {
        if (work->nightF) {
            if (work->mdlId[i + 0x31] < 0) {
                mdlId = work->mdlId[i + 0x31] = Hu3DModelCreateData(lbl_1_data_3A8[i + 0x31]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[i + 0x31]);
            }
        }
        else {
            if (work->mdlId[i] < 0) {
                mdlId = work->mdlId[i] = Hu3DModelCreateData(lbl_1_data_3A8[i]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[i]);
            }
        }
        stage->unk1D4[i] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        Hu3DMotionSpeedSet(mdlId, 0.2f);
    }
    for (; i < 20; i++) {
        if (work->nightF) {
            if (work->mdlId[i + 0x31] < 0) {
                mdlId = work->mdlId[i + 0x31] = Hu3DModelCreateData(lbl_1_data_3A8[i + 0x31]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[i + 0x31]);
            }
        }
        else {
            if (work->mdlId[i] < 0) {
                mdlId = work->mdlId[i] = Hu3DModelCreateData(lbl_1_data_3A8[i]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[i]);
            }
        }
        stage->unk1D4[i] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        if (i == 4) {
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(mdlId, 0.2f);
        }
        if (i == 5) {
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(mdlId, 0.5f);
        }
        if (i == 16) {
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(mdlId, 0.3f);
        }
        if (i == 17) {
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(mdlId, 0.3f);
        }
    }
    if (work->nightF) {
        if (work->mdlId[0x45] < 0) {
            mdlId = work->mdlId[0x45] = Hu3DModelCreateData(lbl_1_data_3A8[0x45]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x45]);
        }
    }
    else {
        if (work->mdlId[0x14] < 0) {
            mdlId = work->mdlId[0x14] = Hu3DModelCreateData(lbl_1_data_3A8[0x14]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x14]);
        }
    }
    stage->unk1D2 = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    j = 1;
    tblNo = 0;
    for (i = 0; i < 40; i++) {
        if (work->mdlId[tblNo + 0x16] < 0) {
            mdlId = work->mdlId[tblNo + 0x16] = Hu3DModelCreateData(lbl_1_data_3A8[tblNo + 0x16]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[tblNo + 0x16]);
        }
        stage->unk222[i] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 1);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        if (strcmp(lbl_1_data_290[i], "\x82\xC8\x82\xB5") != 0) {
            if (j < 10) {
                tblNo = work->countSide[j];
                if (work->mdlId[tblNo + 0x19] < 0) {
                    mdlId = work->mdlId[tblNo + 0x19] = Hu3DModelCreateData(lbl_1_data_3A8[tblNo + 0x19]);
                }
                else {
                    mdlId = Hu3DModelLink(work->mdlId[tblNo + 0x19]);
                }
                stage->unk1FC[j - 1] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelLayerSet(mdlId, 1);
                Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
                work->countTime[j - 1] = 15.0f + 15.0f * i;
                if (work->mdlId[tblNo + 0x27] < 0) {
                    mdlId = work->mdlId[tblNo + 0x27] = Hu3DModelCreateData(lbl_1_data_3A8[tblNo + 0x27]);
                }
                else {
                    mdlId = Hu3DModelLink(work->mdlId[tblNo + 0x27]);
                }
                stage->unk210[j - 1] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelLayerSet(mdlId, 5);
                Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
            }
            else {
                tblNo = work->countSide[j];
                if (work->mdlId[0x1B] < 0) {
                    mdlId = work->mdlId[0x1B] = Hu3DModelCreateData(lbl_1_data_3A8[0x1B]);
                }
                else {
                    mdlId = Hu3DModelLink(work->mdlId[0x1B]);
                }
                stage->unk1FC[j - 1] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
                Hu3DModelLayerSet(mdlId, 1);
                Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
                work->countTime[j - 1] = 15.0f + 15.0f * i;
            }
            j++;
        }
    }
    work->countTime[10] = 601.0f;
    if (work->nightF) {
        for (i = 0; i < 5; i++) {
            if (work->mdlId[0x47] < 0) {
                mdlId = work->mdlId[0x47] = Hu3DModelCreateData(lbl_1_data_3A8[0x47]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[0x47]);
            }
            stage->unk272[i] = mdlId;
            Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelLayerSet(mdlId, 1);
            Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
            Hu3DMotionSpeedSet(mdlId, 0.2f);
        }
    }
    Hu3DModelAttrSet(stage->unk1FC[0], HU3D_ATTR_DISPOFF);
    fn_1_5814(&stage->course, side);
    stage->unk1CC = 0;
    stage->fishNo[0] = 0;
    stage->fishNo[1] = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (work->mdlId[0x29 + side * 4 + i * 2 + j] < 0) {
                mdlId = work->mdlId[0x29 + side * 4 + i * 2 + j] = Hu3DModelCreateData(lbl_1_data_3A8[0x29 + side * 4 + i * 2 + j]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[0x29 + side * 4 + i * 2 + j]);
            }
            stage->fish[i][j].mdlId = mdlId;
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(mdlId, HU3D_CLUSTER_ATTR_PAUSE);
            Hu3DModelLayerSet(mdlId, 5);
            Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        }
    }
}

void fn_1_4948(M638_STAGE *stage)
{
    M638_WORK *work;
    s32 hookNo;
    s32 i;

    work = lbl_1_bss_4->data;
    hookNo = 1;
    for (i = 0; i < 40; i++) {
        Hu3DModelHookSet(stage->unk1D4[i / 2], lbl_1_data_190[i], stage->unk222[i]);
        if (strcmp(lbl_1_data_290[i], "\x82\xC8\x82\xB5") != 0) {
            Hu3DModelHookSet(stage->unk1D4[i / 2], lbl_1_data_290[i], stage->unk1FC[hookNo - 1]);
            if (hookNo < 10) {
                Hu3DModelHookSet(stage->unk1FC[hookNo - 1], "db_ab", stage->unk210[hookNo - 1]);
            }
            hookNo++;
        }
    }
    Hu3DModelHookSet(stage->riverMdlId, "db0", stage->unk1D4[0]);
    Hu3DModelHookSet(stage->riverMdlId, "db1", stage->unk1D4[1]);
    Hu3DModelHookSet(stage->riverMdlId, "db2", stage->unk1D4[2]);
    Hu3DModelHookSet(stage->riverMdlId, "db3", stage->unk1D4[3]);
    if (work->nightF) {
        Hu3DModelHookSet(stage->unk1D2, "db_sl0", stage->unk272[0]);
        Hu3DModelHookSet(stage->unk1D2, "db_sl1", stage->unk272[1]);
        Hu3DModelHookSet(stage->unk1D2, "db_sl2", stage->unk272[2]);
        Hu3DModelHookSet(stage->unk1D2, "db_sl3", stage->unk272[3]);
        Hu3DModelHookSet(stage->unk1D2, "db_sl4", stage->unk272[4]);
    }
}

void fn_1_4B4C(M638_STAGE *stage)
{
    char *hookName[4] = { "db0", "db1", "db2", "db3" };
    float time;
    s32 hookNo;

    time = Hu3DMotionTimeGet(stage->riverMdlId);
    if (time > 60.0f + 30.0f * stage->unk1CC) {
        hookNo = stage->unk1CC % 4;
        Hu3DModelHookObjReset(stage->riverMdlId, hookName[hookNo]);
        Hu3DModelAttrSet(stage->unk1D4[stage->unk1CC], HU3D_ATTR_DISPOFF);
        if (stage->unk1CC + 4 < 20) {
            Hu3DModelHookSet(stage->riverMdlId, hookName[hookNo], stage->unk1D4[stage->unk1CC + 4]);
            Hu3DModelAttrReset(stage->unk1D4[stage->unk1CC + 4], HU3D_ATTR_DISPOFF);
        }
        stage->unk1CC++;
    }
    if (stage->unk1CC == 0 && time >= 30.0f && (Hu3DModelAttrGet(stage->unk1FC[0]) & HU3D_ATTR_DISPOFF)) {
        Hu3DModelAttrReset(stage->unk1FC[0], HU3D_ATTR_DISPOFF);
    }
    if (time >= 536.0f) {
        if (Hu3DModelAttrGet(stage->unk1D2) & HU3D_ATTR_DISPOFF) {
            Hu3DModelAttrReset(stage->unk1D2, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(stage->unk1D2, HU3D_MOTATTR_PAUSE);
        }
        else {
            Hu3DMotionTimeSet(stage->unk1D2, time - 536.0f);
        }
    }
    fn_1_5D0C(&stage->course, time);
}

void fn_1_4D68(M638_WORK *work)
{
    s32 flag;
    s32 i;

    flag = 0;
    work->countSide[0] = 0;
    work->countSide[1] = 0;
    for (i = 2; i < 10; i++) {
        if (flag) {
            work->countSide[i] = work->countSide[i - 1] ^ 1;
            flag = 0;
        }
        else {
            work->countSide[i] = frandmod(2);
            flag = work->countSide[i] == work->countSide[i - 1];
        }
    }
    work->countSide[10] = work->countSide[9];
}

void fn_1_4E48(M638_WORK *work)
{
    s16 espId;

    work->espId[0] = espId = espEntry(DATANUM(DATA_m638, 0x31), 111, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 288.0f, 240.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->espId[1] = espId = espEntry(DATANUM(DATA_m638, 0x32), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 288.0f, 240.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->espId[2] = espId = espEntry(DATANUM(DATA_m638, 0x33), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 288.0f, 240.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].espId[0] = espId = espEntry(DATANUM(DATA_m638, 0x51), 111, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 50.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].espId[1] = espId = espEntry(DATANUM(DATA_m638, 0x4D), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 50.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].espId[2] = espId = espEntry(DATANUM(DATA_m638, 0x4E), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 50.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].espId[3] = espId = espEntry(DATANUM(DATA_m638, 0x4F), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 50.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].espId[4] = espId = espEntry(DATANUM(DATA_m638, 0x50), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 50.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[0].blinkTime = 0;
    work->team[0].blinkNo = 0;
    work->team[1].espId[0] = espId = espEntry(DATANUM(DATA_m638, 0x51), 111, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 526.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[1].espId[1] = espId = espEntry(DATANUM(DATA_m638, 0x4D), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 526.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[1].espId[2] = espId = espEntry(DATANUM(DATA_m638, 0x4E), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 526.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[1].espId[3] = espId = espEntry(DATANUM(DATA_m638, 0x4F), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 526.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[1].espId[4] = espId = espEntry(DATANUM(DATA_m638, 0x50), 110, 0);
    espDrawNoSet(espId, 0);
    espPosSet(espId, 526.0f, 150.0f);
    espAttrSet(espId, 1);
    espAttrSet(espId, 4);
    work->team[1].blinkTime = 0;
    work->team[1].blinkNo = 0;
}

void fn_1_5378(M638_WORK *work)
{
    float t;
    float y;

    t = (Hu3DMotionTimeGet(work->team[0].stage.riverMdlId) - 120.0f) / 435.0f;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    y = 400.0f * (1.0f - t) + 120.0f * t;
    espPosSet(work->espId[1], 276.0f, y);
    t = (Hu3DMotionTimeGet(work->team[1].stage.riverMdlId) - 120.0f) / 435.0f;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    y = 400.0f * (1.0f - t) + 120.0f * t;
    espPosSet(work->espId[2], 300.0f, y);
}

void fn_1_5528(M638_SPLASH *splash, s32 side)
{
    M638_WORK *work;
    HU3D_MODELID mdlId;

    work = lbl_1_bss_4->data;
    splash->mode = 0;
    splash->unk0 = 1.0f;
    if (work->mdlId[0x20] < 0) {
        mdlId = work->mdlId[0x20] = Hu3DModelCreateData(lbl_1_data_3A8[0x20]);
    }
    else {
        mdlId = Hu3DModelLink(work->mdlId[0x20]);
    }
    splash->mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(mdlId, 9.74f);
    Hu3DModelScaleSet(mdlId, 1.75f, 1.75f, 1.75f);
}

void fn_1_56B4(M638_SPLASH *splash)
{
    float scale;

    if (splash->mode) {
        scale = 1.0f + splash->unk0 * Hu3DMotionTimeGet(splash->mdlId) / 60.0f;
        Hu3DModelScaleSet(splash->mdlId, scale, scale, scale);
        if (Hu3DMotionEndCheck(splash->mdlId)) {
            Hu3DModelAttrSet(splash->mdlId, HU3D_ATTR_DISPOFF);
            splash->mode = 0;
        }
    }
}

void fn_1_5760(M638_SPLASH *splash, float scale)
{
    if (!splash->mode) {
        splash->unk0 = 1.5f * scale;
        Hu3DModelScaleSet(splash->mdlId, 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrReset(splash->mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(splash->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(splash->mdlId, 0.0f);
        splash->mode = 1;
    }
}

void fn_1_5814(M638_COURSE *course, s32 side)
{
    s32 tbl[6] = { 0, 1, 1, 0, 0, 1 };
    M638_WORK *work;
    s32 i;
    HU3D_MODELID mdlId;

    work = lbl_1_bss_4->data;
    for (i = 0; i < 6; i++) {
        if (work->mdlId[tbl[i] + 0x23] < 0) {
            mdlId = work->mdlId[tbl[i] + 0x23] = Hu3DModelCreateData(lbl_1_data_3A8[tbl[i] + 0x23]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[tbl[i] + 0x23]);
        }
        course->item[i].mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 5);
        course->item[i].pos.x = 0.0f;
        course->item[i].pos.y = -100.0f;
        course->item[i].pos.z = 100.0f;
        Hu3DModelPosSetV(mdlId, &course->item[i].pos);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        course->item[i].mode = 2;
        course->item[i].unk10 = 0;
    }
    for (i = 0; i < 8; i++) {
        if (work->mdlId[0x25] < 0) {
            mdlId = work->mdlId[0x25] = Hu3DModelCreateData(lbl_1_data_3A8[0x25]);
        }
        else {
            mdlId = Hu3DModelLink(work->mdlId[0x25]);
        }
        course->item1[i].mdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 5);
        course->item1[i].pos.x = 0.0f;
        course->item1[i].pos.y = -150.0f;
        course->item1[i].pos.z = 100.0f;
        Hu3DModelPosSetV(mdlId, &course->item1[i].pos);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        course->item1[i].mode = 2;
        course->item1[i].unk10 = 0;
    }
    if (work->nightF) {
        for (i = 0; i < 4; i++) {
            if (work->mdlId[0x26] < 0) {
                mdlId = work->mdlId[0x26] = Hu3DModelCreateData(lbl_1_data_3A8[0x26]);
            }
            else {
                mdlId = Hu3DModelLink(work->mdlId[0x26]);
            }
            course->item2[i].mdlId = mdlId;
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelLayerSet(mdlId, 5);
            course->item2[i].pos.x = 0.0f;
            course->item2[i].pos.y = -150.0f;
            course->item2[i].pos.z = 100.0f;
            Hu3DModelPosSetV(mdlId, &course->item2[i].pos);
            Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(mdlId, lbl_1_rodata_10[side]);
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            course->item2[i].mode = 2;
            course->item2[i].unk10 = 0;
        }
    }
    course->unk168 = 0;
    if (work->nightF) {
        course->unk16C = 0;
    }
    else {
        course->unk16C = 3;
    }
}

void fn_1_5D0C(M638_COURSE *course, float time)
{
    s32 i;

    switch (course->unk16C) {
        case 0:
            if (time >= 180.0f) {
                course->unk16C++;
            }
            break;
        case 1:
            course->unk168 = 150;
            course->unk16C++;
        case 2:
            course->unk168++;
            if (course->unk168 >= 150) {
                for (i = 0; i < 4; i++) {
                    if (course->item2[i].mode == 2 && fn_1_7660(fn_1_6098, &course->item2[i])) {
                        course->item2[i].mode = 0;
                        Hu3DMotionSpeedSet(course->item2[i].mdlId, 0.11f);
                        course->unk168 = 0;
                        break;
                    }
                }
            }
            if (time >= 340.0f) {
                course->unk16C++;
            }
            break;
        case 3:
            if (time >= 345.0f) {
                course->unk16C++;
            }
            break;
        case 4:
            course->unk168 = 60;
            course->unk16C++;
        case 5:
            course->unk168++;
            if (course->unk168 > 30) {
                for (i = 0; i < 6; i++) {
                    if (course->item[i].mode == 2 && fn_1_7660(fn_1_6098, &course->item[i])) {
                        course->item[i].mode = 0;
                        Hu3DMotionSpeedSet(course->item[i].mdlId, 0.68f);
                        course->unk168 = 0;
                        break;
                    }
                }
            }
            if (time >= 455.0f) {
                course->unk16C++;
            }
            break;
        case 6:
            if (time >= 460.0f) {
                course->unk16C++;
            }
            break;
        case 7:
            course->unk168 = 90;
            course->unk16C++;
        case 8:
            course->unk168++;
            if (course->unk168 > 45) {
                for (i = 0; i < 8; i++) {
                    if (course->item1[i].mode == 2 && fn_1_7660(fn_1_61D0, &course->item1[i])) {
                        course->item1[i].mode = 0;
                        Hu3DMotionSpeedSet(course->item1[i].mdlId, 0.34f);
                        course->unk168 = 0;
                        break;
                    }
                }
            }
            if (time >= 555.0f) {
                for (i = 0; i < 8; i++) {
                    if (course->item1[i].mode != 2) {
                        course->item1[i].unk10 = 1;
                    }
                }
                course->unk16C++;
            }
            break;
    }
}

s32 fn_1_6098(void *arg)
{
    s32 ret;
    M638_ITEM *item;

    ret = 0;
    item = arg;
    switch (item->mode) {
        case 0:
            item->pos.x = 100.0f * ((s32)frandmod(10001) / 10000.0f - 0.5f);
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            Hu3DModelAttrReset(item->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(item->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(item->mdlId, 0.0f);
            item->mode++;
        case 1:
            if (Hu3DMotionEndCheck(item->mdlId)) {
                Hu3DModelAttrSet(item->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(item->mdlId, HU3D_MOTATTR_PAUSE);
                item->mode = 2;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_61D0(void *arg)
{
    s32 ret;
    M638_ITEM *item;

    ret = 0;
    item = arg;
    switch (item->mode) {
        case 0:
            item->pos.x = 10.0f + 100.0f * ((s32)frandmod(10001) / 10000.0f - 0.5f);
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            Hu3DModelRotSet(item->mdlId, -10.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(item->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(item->mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(item->mdlId, 0.0f);
            item->mode++;
        case 1:
            if (item->unk10) {
                item->pos.z += 1.0f;
            }
            Hu3DModelPosSetV(item->mdlId, &item->pos);
            if (Hu3DMotionEndCheck(item->mdlId)) {
                Hu3DModelAttrSet(item->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(item->mdlId, HU3D_MOTATTR_PAUSE);
                item->mode = 2;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_6374(void *arg)
{
    M638_WORK *work;
    float t;

    work = arg;
    work->camera.unk0 += 1.0f;
    t = work->camera.unk0 / 60.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (work->winTeam == 0) {
        work->camera.split = 320.0f * (1.0f - t) + 640.0f * t;
    }
    else {
        work->camera.split = 320.0f * (1.0f - t);
    }
    if (work->camera.unk0 >= 60.0f) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_647C(void *arg)
{
    s32 ret;
    M638_TEAM *team;
    float t;
    float time;

    ret = 0;
    team = arg;
    switch (team->mode) {
        case 0:
            time = Hu3DMotionTimeGet(team->stage.riverMdlId);
            t = (570.0f - time) / 15.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }
            team->speed = 0.3f * (1.0f - t) + team->unk304 * t;
            team->boat.rot.x = team->boat.unk18 * t;
            if (time >= 570.0f) {
                if (team->teamNo == 0) {
                    HuAudFXPlay(0x767);
                }
                else {
                    HuAudFXPlay(0x768);
                }
                team->boat.rot.x = 0.0f;
                team->mode++;
            }
            break;
        case 1:
            time = Hu3DMotionTimeGet(team->stage.riverMdlId);
            t = (600.0f - time) / 30.0f;
            if (t > 1.0f) {
                t = 1.0f;
            }
            if (t < 0.0f) {
                t = 0.0f;
            }
            team->speed = 0.3f * t;
            if (Hu3DMotionEndCheck(team->stage.riverMdlId)) {
                if (team->teamNo == 0) {
                    HuAudFXPlay(0x769);
                }
                else {
                    HuAudFXPlay(0x76A);
                }
                team->mode = 2;
                team->speed = 0.0f;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_66C0(void *arg)
{
    M638_TEAM *team;
    float t;

    team = arg;
    team->unk308 += 1.0f;
    t = team->unk308 / 30.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    team->speed = team->unk304 * (1.0f - t);
    if (team->unk308 >= 30.0f) {
        team->mode = 2;
        team->speed = 0.0f;
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_6790(void *arg)
{
    M638_RECORD *rec;

    rec = arg;
    rec->mode++;
    if (rec->mode >= 90) {
        MgTimerRecordSet(rec->timer, -1);
        return 1;
    }
    else {
        return 0;
    }
}
