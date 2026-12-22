/* @@HEAD@@ */
#include "REL/m679dll/m679.h"
#include "math.h"

/* .bss comes out in reverse definition order */
M679_GAME lbl_1_bss_7E6C;
M679_NPC lbl_1_bss_7D2C[M679_STAGE_MAX];
M679_STAGE lbl_1_bss_68B4[M679_STAGE_MAX];
M679_DEMO lbl_1_bss_686C;
M679_WALLPOOL lbl_1_bss_66B0;
M679_WALLPOOL lbl_1_bss_64F4;
M679_WALLPOOL lbl_1_bss_6338;
M679_WALLPOOL lbl_1_bss_617C;
M679_TIMER lbl_1_bss_6160;
M679_WALLMDL lbl_1_bss_6148[6];
s32 lbl_1_bss_6144; /* unused */
M679_NEARWALL lbl_1_bss_6114[6];
M679_MODEL lbl_1_bss_6100[5];
M679_MODEL lbl_1_bss_60EC[5];
s32 lbl_1_bss_60E8;
s32 lbl_1_bss_60E4;
M679_HISTORY lbl_1_bss_E4[6][M679_HISTORY_MAX];
s16 lbl_1_bss_E2;
s16 lbl_1_bss_E0;
s16 lbl_1_bss_DE;
char lbl_1_bss_9E[0x40];
char lbl_1_bss_5E[0x40];
char lbl_1_bss_1E[0x40]; /* unused */
s16 lbl_1_bss_1C;
float lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
M679_POINT *lbl_1_bss_C;
M679_POINT *lbl_1_bss_8;

/* player motions */
unsigned int lbl_1_data_30[17] = {
    DATANUM(DATA_mariomot, 0x17),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38),
    DATANUM(DATA_mariomot, 0x24),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mariomot, 0x11),
    DATANUM(DATA_mariomot, 0x12),
    DATANUM(DATA_mariomot, 0x16),
    DATANUM(DATA_mariomot, 0x16),
    0,
};

/* NPC motions */
unsigned int lbl_1_data_74[M679_STAGE_MAX][4] = {
    { DATANUM(DATA_m679, 0x1D), DATANUM(DATA_m679, 0x1E), DATANUM(DATA_m679, 0x1F), DATANUM(DATA_m679, 0x20) },
    { DATANUM(DATA_m679, 0x22), DATANUM(DATA_m679, 0x23), DATANUM(DATA_m679, 0x24), DATANUM(DATA_m679, 0x25) },
    { DATANUM(DATA_m679, 0x27), DATANUM(DATA_m679, 0x28), DATANUM(DATA_m679, 0x29), DATANUM(DATA_m679, 0x2A) },
    { DATANUM(DATA_m679, 0x2C), DATANUM(DATA_m679, 0x2D), DATANUM(DATA_m679, 0x2E), DATANUM(DATA_m679, 0x2F) },
    { DATANUM(DATA_m679, 0x31), DATANUM(DATA_m679, 0x32), DATANUM(DATA_m679, 0x33), DATANUM(DATA_m679, 0x34) },
};

s32 lbl_1_data_C4 = 1;
s32 lbl_1_data_C8 = 1;
s32 lbl_1_data_CC = -1;
s32 lbl_1_data_D0 = 1;

/* character names */
u32 lbl_1_data_D4[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 };

/* prize names, by result */
u32 lbl_1_data_10C[16] = {
    MESSNUM(MESS_MG_MESS_679, 0x08),
    MESSNUM(MESS_MG_MESS_679, 0x09),
    MESSNUM(MESS_MG_MESS_679, 0x0A),
    MESSNUM(MESS_MG_MESS_679, 0x0B),
    MESSNUM(MESS_MG_MESS_679, 0x0C),
    MESSNUM(MESS_MG_MESS_679, 0x0D),
    MESSNUM(MESS_MG_MESS_679, 0x0E),
    MESSNUM(MESS_MG_MESS_679, 0x0F),
    MESSNUM(MESS_MG_MESS_679, 0x10),
    MESSNUM(MESS_MG_MESS_679, 0x11),
    MESSNUM(MESS_MG_MESS_679, 0x12),
    MESSNUM(MESS_MG_MESS_679, 0x13),
    MESSNUM(MESS_MG_MESS_679, 0x14),
    MESSNUM(MESS_MG_MESS_679, 0x15),
    MESSNUM(MESS_MG_MESS_679, 0x16),
    MESSNUM(MESS_MG_MESS_679, 0x17),
};

/* @@PART1@@ */
/* the walls of the block under pos */
void fn_1_1A0(HuVecF *pos, M679_CELL *cell)
{
    s32 stageNo = lbl_1_bss_7E6C.stageNo;
    s32 x = pos->x / M679_BLOCK_SIZE;
    s32 z = pos->z / M679_BLOCK_SIZE;
    *cell = lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W];
}

void fn_1_250(s32 x, s32 z, M679_CELL *cell)
{
    *cell = lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].cell[x + z * M679_GRID_W];
}

/* blocks per side of a floor */
s16 fn_1_2A0(s16 stageNo)
{
    s16 size[M679_STAGE_MAX] = { 6, 8, 10, 12, 14 };
    return size[stageNo];
}

s16 fn_1_2EC(M679_WALLPOOL *pool)
{
    s32 num = pool->num;
    if (num < 0) {
        OSReport("wall info Stack Over.\n");
        return;
    }
    pool->num--;
    return pool->stack[num];
}

void fn_1_354(M679_WALLPOOL *pool, s16 mdlId)
{
    pool->stack[pool->num] = mdlId;
    pool->num++;
}

s16 fn_1_374(void)
{
    return fn_1_2EC(&lbl_1_bss_64F4);
}

s16 fn_1_3FC(void)
{
    return fn_1_2EC(&lbl_1_bss_66B0);
}

void fn_1_484(s16 mdlId)
{
    fn_1_354(&lbl_1_bss_64F4, mdlId);
}

void fn_1_4C4(s16 mdlId)
{
    fn_1_354(&lbl_1_bss_66B0, mdlId);
}

s16 fn_1_504(void)
{
    return fn_1_2EC(&lbl_1_bss_617C);
}

s16 fn_1_58C(void)
{
    return fn_1_2EC(&lbl_1_bss_6338);
}

void fn_1_614(s16 mdlId)
{
    fn_1_354(&lbl_1_bss_617C, mdlId);
}

void fn_1_654(s16 mdlId)
{
    fn_1_354(&lbl_1_bss_6338, mdlId);
}

void fn_1_694(M679_WALLPOOL *pool)
{
    s32 i = 0;
    for (i = 0; i < M679_WALL_MAX; i++) {
        pool->stack[i] = pool->mdlId[i];
        pool->num++;
    }
}

/* the digging path (a stack) */
void fn_1_6E4(void)
{
    lbl_1_bss_60E8 = 0;
    if (lbl_1_bss_8 != NULL) {
        HuMemDirectFree(lbl_1_bss_8);
        lbl_1_bss_8 = NULL;
    }
    lbl_1_bss_8 = HuMemDirectMallocNum(HEAP_HEAP, M679_POSBUF_MAX * sizeof(M679_POINT), HU_MEMNUM_OVL);
    memset(lbl_1_bss_8, 0, M679_POSBUF_MAX * sizeof(M679_POINT));
}

void fn_1_77C(void)
{
    HuMemDirectFree(lbl_1_bss_8);
    lbl_1_bss_8 = NULL;
}

void fn_1_7B8(void)
{
    lbl_1_bss_60E8 = -1;
    memset(lbl_1_bss_8, 0, M679_POSBUF_MAX * sizeof(M679_POINT));
}

void fn_1_7FC(M679_POINT *pos)
{
    if (lbl_1_bss_60E8 < M679_POSBUF_MAX) {
        lbl_1_bss_60E8++;
        lbl_1_bss_8[lbl_1_bss_60E8] = *pos;
    }
}

void fn_1_860(M679_POINT *pos)
{
    if (lbl_1_bss_60E8 >= 0) {
        *pos = lbl_1_bss_8[lbl_1_bss_60E8];
        lbl_1_bss_60E8--;
    }
}

/* the dead ends (candidates for the goal), without duplicates */
void fn_1_8C4(void)
{
    lbl_1_bss_60E4 = 0;
    if (lbl_1_bss_C != NULL) {
        HuMemDirectFree(lbl_1_bss_C);
        lbl_1_bss_C = NULL;
    }
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_HEAP, M679_CANDBUF_MAX * sizeof(M679_POINT), HU_MEMNUM_OVL);
    memset(lbl_1_bss_C, 0, M679_CANDBUF_MAX * sizeof(M679_POINT));
}

void fn_1_95C(void)
{
    HuMemDirectFree(lbl_1_bss_C);
    lbl_1_bss_C = NULL;
}

void fn_1_998(void)
{
    lbl_1_bss_60E4 = -1;
    memset(lbl_1_bss_C, 0, M679_CANDBUF_MAX * sizeof(M679_POINT));
}

void fn_1_9DC(M679_POINT *pos)
{
    if (lbl_1_bss_60E4 < M679_CANDBUF_MAX) {
        if (lbl_1_bss_60E4 != -1) {
            s32 i = 0;
            for (i = 0; i < lbl_1_bss_60E4; i++) {
                if ((s16)pos->x == lbl_1_bss_C[i].x && (s16)pos->z == lbl_1_bss_C[i].z) {
                    return;
                }
            }
        }
        lbl_1_bss_60E4++;
        lbl_1_bss_C[lbl_1_bss_60E4] = *pos;
    }
}

void fn_1_AD4(M679_POINT *pos)
{
    if (lbl_1_bss_60E4 >= 0) {
        *pos = lbl_1_bss_C[lbl_1_bss_60E4];
        lbl_1_bss_60E4--;
    }
}

void fn_1_B38(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_B78);
}

void fn_1_B78(OMOBJ *obj)
{
    lbl_1_bss_686C.mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x35));
    lbl_1_bss_686C.motId[0] = Hu3DJointMotionData(lbl_1_bss_686C.mdlId, DATANUM(DATA_m679, 0x36));
    lbl_1_bss_686C.motId[1] = Hu3DJointMotionData(lbl_1_bss_686C.mdlId, DATANUM(DATA_m679, 0x37));
    lbl_1_bss_686C.mdlId2 = Hu3DModelCreateData(DATANUM(DATA_m679, 0x38));
    lbl_1_bss_686C.mdlId3 = Hu3DModelCreateData(DATANUM(DATA_m679, 0x3A));
    lbl_1_bss_686C.motId2 = Hu3DJointMotionData(lbl_1_bss_686C.mdlId2, DATANUM(DATA_m679, 0x39));
    Hu3DModelAttrSet(lbl_1_bss_686C.mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_686C.mdlId2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_686C.mdlId3, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(lbl_1_bss_686C.mdlId, lbl_1_bss_686C.motId[0]);
    Hu3DMotionSet(lbl_1_bss_686C.mdlId2, lbl_1_bss_686C.motId2);
    lbl_1_bss_686C.winId = HUWIN_NONE;
    lbl_1_bss_686C.seIdx = 0;
    {
        HuVecF pos = { 0.0f, 1000.0f, 0.0f };
        HuVecF up = { 0.0f, 0.0f, -1.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowCreate(30.0f, 20.0f, 6000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DModelShadowSet(lbl_1_bss_686C.mdlId);
        Hu3DModelShadowMapSet(lbl_1_bss_686C.mdlId2);
    }
    obj->objFunc = fn_1_E1C;
}

/* the opening: the host explains the rules */
void fn_1_E1C(OMOBJ *obj)
{
    if (lbl_1_bss_686C.winId == HUWIN_NONE) {
        lbl_1_bss_686C.winId = HuWinExCreateFrame(HUWIN_POS_CENTER, 340.0f, 480, 90, -1, 1);
        HuWinExOpen(lbl_1_bss_686C.winId);
        HuWinDisablePlayerSet(lbl_1_bss_686C.winId, ~(1 << lbl_1_bss_7E6C.padNo) & HUWIN_PLAYER_ALL);
        OSReport("pad no : %d, %x\n", lbl_1_bss_7E6C.padNo, ~(1 << lbl_1_bss_7E6C.padNo) & HUWIN_PLAYER_ALL);
        HuWinInsertMesSet(lbl_1_bss_686C.winId, lbl_1_data_D4[lbl_1_bss_7E6C.charNo], 0);
        HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 0));
        HuWinMesSpeedSet(lbl_1_bss_686C.winId, 1);
        Hu3DMotionShiftSet(lbl_1_bss_686C.mdlId, lbl_1_bss_686C.motId[1], 0.0f, 20.0f, HU3D_MOTATTR_LOOP);
        lbl_1_data_CC = HuAudSStreamPlay(0x47);
        lbl_1_bss_686C.seNo = HuAudFXPlay(0x8FE);
        lbl_1_bss_686C.winStat = HuWinStatGet(lbl_1_bss_686C.winId);
        lbl_1_bss_686C.wipeF = FALSE;
    }
    if (lbl_1_bss_686C.winStat != HuWinStatGet(lbl_1_bss_686C.winId)) {
        switch (lbl_1_bss_686C.winStat) {
            case 2: {
                int seId[4] = { 0x8FF, 0x900, 0x901, 0x902 };
                if (lbl_1_bss_686C.seIdx < 3) {
                    lbl_1_bss_686C.seNo = HuAudFXPlay(seId[lbl_1_bss_686C.seIdx]);
                    lbl_1_bss_686C.seIdx++;
                }
                OSReport("%d\n", lbl_1_bss_686C.seIdx);
            } break;
        }
        lbl_1_bss_686C.winStat = HuWinStatGet(lbl_1_bss_686C.winId);
    }
    if (!lbl_1_bss_686C.wipeF && HuWinStatGet(lbl_1_bss_686C.winId) == 0) {
        WipeCreate(WIPE_MODE_OUT, 0, 60);
        lbl_1_bss_686C.wipeF = TRUE;
        HuWinDispOff(lbl_1_bss_686C.winId);
        HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
    }
    if (lbl_1_bss_686C.wipeF == TRUE && !WipeCheck()) {
        Hu3DModelAttrSet(lbl_1_bss_686C.mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_686C.mdlId2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_686C.mdlId3, HU3D_ATTR_DISPOFF);
        WipeCreate(WIPE_MODE_IN, 5, 60);
        lbl_1_data_D0 = 0;
        lbl_1_data_C8 = 0;
        GameMesPauseEnable(TRUE);
        obj->objFunc = fn_1_11FC;
    }
}

void fn_1_11FC(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 1) {
        obj->objFunc = fn_1_1220;
    }
}

/* the result: the host hands out the prize */
void fn_1_1220(OMOBJ *obj)
{
    lbl_1_bss_686C.step = 0;
    lbl_1_data_D0 = 1;
    GameMesPauseEnable(FALSE);
    Hu3DModelPosSet(lbl_1_bss_686C.mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_686C.mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_686C.mdlId2, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_686C.mdlId3, HU3D_ATTR_DISPOFF);
    HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 1));
    HuWinInsertMesSet(lbl_1_bss_686C.winId, lbl_1_data_D4[lbl_1_bss_7E6C.charNo], 0);
    {
        HuVecF pos = { 0.0f, 1000.0f, 0.0f };
        HuVecF up = { 0.0f, 0.0f, -1.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DModelShadowSet(lbl_1_bss_686C.mdlId);
        Hu3DModelShadowMapSet(lbl_1_bss_686C.mdlId2);
    }
    WipeCreate(WIPE_MODE_IN, 5, 60);
    lbl_1_data_CC = HuAudSStreamPlay(0x47);
    lbl_1_bss_686C.startF = FALSE;
    obj->objFunc = fn_1_17E0;
}

/* the result message and its voices */
void fn_1_1434(void)
{
    s32 num;
    for (num = 0; num < 10; num++) {
        lbl_1_bss_686C.seId[num] = -1;
    }
    num = 0;
    switch (lbl_1_bss_7E6C.result) {
        case 0:
            HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 2));
            lbl_1_bss_686C.seId[num] = 0x909;
            num++;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 3));
            lbl_1_bss_686C.seId[num] = 0x90B;
            num++;
            sprintf(lbl_1_bss_9E, "%d", lbl_1_bss_7E6C.stageNo + 1);
            HuWinInsertMesSet(lbl_1_bss_686C.winId, MESSNUM_PTR(lbl_1_bss_9E), 0);
            break;
        case 5:
            HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 4));
            lbl_1_bss_686C.seId[num] = 0x908;
            num++;
            break;
        case 6:
        case 7:
        case 8:
        case 9: {
            u32 mess[5] = {
                0,
                MESSNUM(MESS_MG_MESS_679, 0x18),
                MESSNUM(MESS_MG_MESS_679, 0x19),
                MESSNUM(MESS_MG_MESS_679, 0x1A),
                MESSNUM(MESS_MG_MESS_679, 0x1B),
            };
            HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 5));
            HuWinInsertMesSet(lbl_1_bss_686C.winId, mess[lbl_1_bss_7E6C.unk4A], 0);
            lbl_1_bss_686C.seId[num] = 0x908;
            num++;
            lbl_1_bss_686C.seId[num] = 0x90C;
            num++;
        } break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15: {
            s32 time = 18000 - lbl_1_bss_6160.time;
            HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 6));
            sprintf(lbl_1_bss_9E, "%02d", time / 3600);
            HuWinInsertMesSet(lbl_1_bss_686C.winId, MESSNUM_PTR(lbl_1_bss_9E), 0);
            sprintf(lbl_1_bss_5E, "%02d", (time % 3600) / 60);
            HuWinInsertMesSet(lbl_1_bss_686C.winId, MESSNUM_PTR(lbl_1_bss_5E), 1);
            lbl_1_bss_686C.seId[num] = 0x908;
            num++;
            lbl_1_bss_686C.seId[num] = 0x90D;
            num++;
        } break;
    }
    lbl_1_bss_686C.seId[num] = 0x903;
    num++;
    lbl_1_bss_686C.seId[num] = 0x905;
    num++;
    lbl_1_bss_686C.seId[num] = 0x906;
    num++;
}

void fn_1_17E0(OMOBJ *obj)
{
    if (WipeCheckIn() == TRUE) {
        return;
    }
    if (lbl_1_bss_686C.step == 0) {
        HuWinDispOn(lbl_1_bss_686C.winId);
        if (!lbl_1_bss_686C.startF) {
            lbl_1_bss_686C.seIdx = 0;
            lbl_1_bss_686C.winStat = HuWinStatGet(lbl_1_bss_686C.winId);
            lbl_1_bss_686C.seNo = HuAudFXPlay(0x903);
            lbl_1_bss_686C.startF = TRUE;
        }
    }
    if (lbl_1_bss_686C.winStat != HuWinStatGet(lbl_1_bss_686C.winId)) {
        switch (lbl_1_bss_686C.winStat) {
            case 2:
                if (lbl_1_bss_686C.seId[lbl_1_bss_686C.seIdx] != -1) {
                    lbl_1_bss_686C.seNo = HuAudFXPlay(lbl_1_bss_686C.seId[lbl_1_bss_686C.seIdx]);
                }
                lbl_1_bss_686C.seIdx++;
                OSReport("%d\n", lbl_1_bss_686C.seIdx);
                break;
        }
        lbl_1_bss_686C.winStat = HuWinStatGet(lbl_1_bss_686C.winId);
    }
    if (HuWinStatGet(lbl_1_bss_686C.winId) == 0) {
        switch (lbl_1_bss_686C.step) {
            case 0:
                fn_1_1434();
                lbl_1_bss_686C.step = 1;
                break;
            case 1:
                HuWinMesSet(lbl_1_bss_686C.winId, MESSNUM(MESS_MG_MESS_679, 7));
                HuWinInsertMesSet(lbl_1_bss_686C.winId, lbl_1_data_D4[lbl_1_bss_7E6C.charNo], 0);
                sprintf(lbl_1_bss_9E, "%d", lbl_1_bss_7E6C.result + 1);
                HuWinInsertMesSet(lbl_1_bss_686C.winId, MESSNUM_PTR(lbl_1_bss_9E), 1);
                HuWinInsertMesSet(lbl_1_bss_686C.winId, lbl_1_data_10C[lbl_1_bss_7E6C.result], 2);
                lbl_1_bss_686C.step = 2;
                break;
            case 2:
                HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
                HuWinDispOff(lbl_1_bss_686C.winId);
                MgSeqModeSet(MGSEQ_MODE_FADEOUT);
                break;
        }
    }
}

s32 fn_1_1AE0(void)
{
    return 0;
}

/* 0: outside the map, 1: dug, 2: rock */
s32 fn_1_1AE8(u8 *map, s16 x, s16 z, s16 w, s16 h, s32 dir)
{
    s32 pitch = M679_MAP_PITCH;
    if (x < 0 || z < 0) {
        return 0;
    }
    if (x >= w || z >= h) {
        return 0;
    }
    if (map[z * pitch + x] == 0) {
        if (rand8() % 100 < 2) {
            dir == 1;
        }
        return 1;
    }
    else {
        return 2;
    }
}

/* digs the maze from (x, z) */
s32 fn_1_1BF0(u8 *map, s32 dir, s16 x, s16 z, s16 stageNo)
{
    s32 pitch = M679_MAP_PITCH;
    u32 wall = 0;
    M679_POINT pos;
    pos.x = x;
    pos.z = z;
    fn_1_7B8();
    fn_1_7FC(&pos);
    fn_1_998();
    while (lbl_1_bss_60E8 >= 0) {
        s32 ret;
        *(map + z * pitch + x) = 0;
        if (rand8() % 100 < 50) {
            if (rand8() % 2 != 0) {
                dir = (dir << 1) & 0xF;
                if (dir == 0) {
                    dir = 1;
                }
            }
            else {
                dir = (dir >> 1) & 0xF;
                if (dir == 0) {
                    dir = 8;
                }
            }
        }
        wall = 0;
        ret = fn_1_1AE8(map, x, z - 2, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0);
        if (ret == 2) {
            wall |= 1;
        }
        ret = fn_1_1AE8(map, x + 2, z, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0);
        if (ret == 2) {
            wall |= 2;
        }
        ret = fn_1_1AE8(map, x, z + 2, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0);
        if (ret == 2) {
            wall |= 4;
        }
        ret = fn_1_1AE8(map, x - 2, z, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0);
        if (ret == 2) {
            wall |= 8;
        }
        if (wall == 0) {
            fn_1_860(&pos);
            x = pos.x;
            z = pos.z;
            continue;
        }
        while (wall != 0) {
            s32 dirBit[4] = { 1, 2, 4, 8 };
            s32 no = rand8() % 4;
            if ((wall & dirBit[no]) == 0) {
                no = (no + 1) % 4;
                continue;
            }
            switch (dirBit[no]) {
                case 1:
                    *(map + (z - 1) * pitch + x) = 0;
                    *(map + (z - 2) * pitch + x) = 0;
                    z -= 2;
                    pos.x = x;
                    pos.z = z;
                    fn_1_7FC(&pos);
                    break;
                case 2:
                    *(map + z * pitch + x + 1) = 0;
                    *(map + z * pitch + x + 2) = 0;
                    x += 2;
                    pos.x = x;
                    pos.z = z;
                    fn_1_7FC(&pos);
                    break;
                case 4:
                    *(map + (z + 1) * pitch + x) = 0;
                    *(map + (z + 2) * pitch + x) = 0;
                    z += 2;
                    pos.x = x;
                    pos.z = z;
                    fn_1_7FC(&pos);
                    break;
                case 8:
                    *(map + z * pitch + x - 1) = 0;
                    *(map + z * pitch + x - 2) = 0;
                    x -= 2;
                    pos.x = x;
                    pos.z = z;
                    fn_1_7FC(&pos);
                    break;
            }
            break;
        }
        if (fn_1_1AE8(map, x, z - 2, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0) != 2
            && fn_1_1AE8(map, x + 2, z, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0) != 2
            && fn_1_1AE8(map, x, z + 2, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0) != 2
            && fn_1_1AE8(map, x - 2, z, fn_1_2A0(stageNo) * 2, fn_1_2A0(stageNo) * 2, 0) != 2) {
            M679_POINT end;
            end.x = x;
            end.z = z;
            fn_1_9DC(&end);
        }
    }
}

/* @@PART2@@ */
/* @@END@@ */
