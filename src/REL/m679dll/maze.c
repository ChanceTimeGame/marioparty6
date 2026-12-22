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
            HuWinInsertMesSet(lbl_1_bss_686C.winId, mess[lbl_1_bss_7E6C.npcNum], 0);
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
void fn_1_6BD0(MGACTOR *actor)
{
    HuVecF norm;
    HuVecF pos;
    u32 code;
    M679_CELL wall;
    s32 x;
    s32 z;

    MgActorPosGet(actor, &pos);
    x = M679_BLOCK(pos.x);
    z = M679_BLOCK(pos.z);
    if (MgActorColCodeGet(actor, &code) && (code & 0x100)) {
        fn_1_250(x, z, &wall);
        MgActorColNormalGet(actor, &norm);
        if ((1.0f == norm.x && wall.wall[2] == 0) || (-1.0f == norm.x && wall.wall[3] == 0)) {
            if (M679_BLOCKPOS(z) < pos.z) {
                actor->velWorld.z = -4.0f;
            }
            else {
                actor->velWorld.z = 4.0f;
            }
        }
        if ((1.0f == norm.z && wall.wall[0] == 0) || (-1.0f == norm.z && wall.wall[1] == 0)) {
            if (M679_BLOCKPOS(x) < pos.x) {
                actor->velWorld.x = -4.0f;
            }
            else {
                actor->velWorld.x = 4.0f;
            }
        }
    }
}

s32 fn_1_6E48(void)
{
    return 1;
}

void fn_1_6E50(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        fn_1_50D4(0);
        lbl_1_data_CC = HuAudSStreamPlay(91);
        obj->objFunc = fn_1_7270;
    }
}

void fn_1_6EB4(OMOBJ *obj)
{
    s32 i;

    if (fn_1_D6C8() == 1) {
        if (lbl_1_data_CC != -1) {
            HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
            lbl_1_data_CC = -1;
        }
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_70EC;
    }
    else {
        if (lbl_1_bss_7E6C.timer == 0) {
            MgPlayerDespawn(lbl_1_bss_7E6C.player);
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[7], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
            lbl_1_bss_7E6C.shiftTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_7E6C.mdlId);
            for (i = 0; i < 5; i++) {
                lbl_1_bss_7D2C[i].state = 5;
            }
            Hu3DModelAttrReset(lbl_1_bss_60EC[3].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(lbl_1_bss_60EC[3].mdlId, HU3D_MOTATTR_PAUSE);
        }
        if (lbl_1_bss_7E6C.shiftTime < lbl_1_bss_7E6C.timer && lbl_1_bss_7E6C.timer > 30.0f + lbl_1_bss_7E6C.shiftTime) {
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            obj->objFunc = fn_1_70EC;
        }
        lbl_1_bss_7E6C.timer++;
    }
}

void fn_1_70EC(OMOBJ *obj)
{
    s32 score;
    s32 i;
    s32 j;
    s32 time;

    if (WipeCheck() != 1) {
        if (lbl_1_bss_7E6C.clearF == 1) {
            lbl_1_bss_7E6C.stageNo++;
        }
        lbl_1_data_C8 = 1;
        fn_1_D750();
        Hu3DModelAttrSet(lbl_1_bss_7E6C.mdlId, HU3D_ATTR_DISPOFF);
        score = lbl_1_bss_7E6C.stageNo;
        if (lbl_1_bss_7E6C.stageNo == 5) {
            score += lbl_1_bss_7E6C.npcNum;
            if (lbl_1_bss_7E6C.npcNum == 5) {
                time = 18000 - lbl_1_bss_6160.time;
                for (i = 0; i < 5; i++) {
                    if (time > 18000 - (i + 1) * 1800) {
                        break;
                    }
                }
                score += i;
            }
        }
        lbl_1_bss_7E6C.result = score;
        Hu3DModelAttrSet(lbl_1_bss_7E6C.mdlId, HU3D_ATTR_DISPOFF);
        for (j = 0; j < 5; j++) {
            Hu3DModelAttrSet(lbl_1_bss_7D2C[j].mdlId, HU3D_ATTR_DISPOFF);
            espDispOff(lbl_1_bss_7D2C[j].espId);
        }
        obj->objFunc = NULL;
    }
}

void fn_1_7270(OMOBJ *obj)
{
    HuVecF push = { 0.0f, 80.0f, 0.0f };

    lbl_1_bss_7E6C.moveF = 1;
    lbl_1_bss_7E6C.unk40 = 1;
    fn_1_7D94();
    MgPlayerModeSet(lbl_1_bss_7E6C.player, MGPLAYER_MODE_JUMP);
    MgActorPushSet(lbl_1_bss_7E6C.player->actor, &push);
    Hu3DModelAttrReset(lbl_1_bss_E2, HU3D_MOTATTR_PAUSE);
    obj->objFunc = fn_1_732C;
}

void fn_1_732C(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF rot;

    if (36.0f == Hu3DMotionTimeGet(lbl_1_bss_E2)) {
        HuAudFXPlay(0x8FD);
    }
    if (lbl_1_bss_7E6C.player->mode != MGPLAYER_MODE_JUMP) {
        fn_1_D700();
        fn_1_D6A0();
        MgPlayerComStkOff(lbl_1_bss_7E6C.player);
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
        Hu3DModelRotGet(lbl_1_bss_7E6C.mdlId, &rot);
        fn_1_7AF4(0, &pos, &rot);
        lbl_1_bss_7E6C.unk40 = 0;
        obj->objFunc = fn_1_7E38;
    }
    else {
        MgPlayerPadSet(lbl_1_bss_7E6C.player, 0, 0, 0, 0x100);
    }
}

void fn_1_742C(OMOBJ *obj)
{
    HuVecF pos;
    s32 stageNo;

    stageNo = lbl_1_bss_7E6C.stageNo;
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &pos);
    if (lbl_1_bss_7E6C.getF[stageNo] != 1 || lbl_1_bss_7D2C[stageNo].state == 4) {
        MgPlayerSpawn(lbl_1_bss_7E6C.player, &pos);
        MgPlayerPosSet(lbl_1_bss_7E6C.player, &pos);
        fn_1_D6A0();
        obj->objFunc = fn_1_7E38;
    }
}

void fn_1_74EC(OMOBJ *obj)
{
    HuVecF pos;

    if (lbl_1_bss_7E6C.timer < 3) {
        Hu3DModelPosGet(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].mdlId, &pos);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &pos, 1.0f, 0.0f);
    }
    if (lbl_1_bss_7E6C.timer == 3) {
        MgPlayerComStkOff(lbl_1_bss_7E6C.player);
        MgPlayerDespawn(lbl_1_bss_7E6C.player);
        CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[7], 0.0f, 20.0f, HU3D_MOTATTR_NONE);
        lbl_1_bss_7E6C.shiftTime = Hu3DMotionShiftMaxTimeGet(lbl_1_bss_7E6C.mdlId);
    }
    lbl_1_bss_7E6C.timer++;
    if (lbl_1_bss_7E6C.timer >= 3 && lbl_1_bss_7E6C.shiftTime < lbl_1_bss_7E6C.timer) {
        if (lbl_1_bss_7E6C.timer > lbl_1_bss_7E6C.shiftTime && lbl_1_bss_7E6C.player->omObj->mtnId[0] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[0], 0.0f, 4.0f, HU3D_MOTATTR_NONE);
        }
        if (lbl_1_bss_7E6C.timer > 10.0f + lbl_1_bss_7E6C.shiftTime) {
            obj->objFunc = fn_1_742C;
        }
    }
}

s32 fn_1_7798(void)
{
    HuVecF pos;
    HuVecF npcPos;
    HuVecF modelPos;
    s32 x;
    s32 z;
    s32 npcX;
    s32 npcZ;
    float dist;

    if (lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state != 1) {
        return 0;
    }
    MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
    x = M679_BLOCK(pos.x);
    z = M679_BLOCK(pos.z);
    Hu3DModelPosGet(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].mdlId, &npcPos);
    npcX = M679_BLOCK(npcPos.x);
    npcZ = M679_BLOCK(npcPos.z);
    dist = VECDistance(&pos, &npcPos);
    if (dist < 140.0) {
        MgPlayerComStkOn(lbl_1_bss_7E6C.player);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &npcPos, 1.0f, 0.0f);
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state = 2;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].cellX = -1;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].cellZ = -1;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].unk24 = -1;
        lbl_1_bss_7E6C.timer = 0;
        lbl_1_bss_7E6C.moveF = 0;
        Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &modelPos);
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].orderNo = lbl_1_bss_7E6C.npcNum;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].target = &lbl_1_bss_7E6C;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].targetMdlId = lbl_1_bss_7E6C.mdlId;
        lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].targetNo = 0;
        lbl_1_bss_7E6C.npcNum++;
        lbl_1_bss_7E6C.getF[lbl_1_bss_7E6C.stageNo] = 1;
        espDispOn(lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].espId);
        return 1;
    }
    return 0;
}

s32 fn_1_7AF4(s32 no, HuVecF *pos, HuVecF *rot)
{
    M679_HISTORY history;
    M679_POINT cell;
    s32 i;

    cell.x = M679_BLOCK(pos->x);
    cell.z = M679_BLOCK(pos->z);
    history.pos = *pos;
    if (rot == NULL) {
        history.rot.x = 0.0f;
        history.rot.y = 0.0f;
        history.rot.z = 0.0f;
    }
    else {
        history.rot = *rot;
    }
    history.cell = cell;
    if (fabs(history.pos.x - lbl_1_bss_E4[no][0].pos.x) >= 4.0 || fabs(history.pos.z - lbl_1_bss_E4[no][0].pos.z) >= 4.0) {
        for (i = 127; i >= 1; i--) {
            lbl_1_bss_E4[no][i] = lbl_1_bss_E4[no][i - 1];
        }
        lbl_1_bss_E4[no][0] = history;
        return 1;
    }
    return 0;
}

void fn_1_7D94(void)
{
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target;
    HuVecF pos;

    MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
    target = pos;
    pos.z -= 100.0f;
    pos.y = 3000.0f;
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_7E38(OMOBJ *obj)
{
    s32 hitF;

    hitF = 0;
    lbl_1_bss_7E6C.player->actor->velWorld.x = 0.0f;
    lbl_1_bss_7E6C.player->actor->velWorld.y = 0.0f;
    lbl_1_bss_7E6C.player->actor->velWorld.z = 0.0f;
    if (fn_1_D6C8() == 1) {
        lbl_1_data_C4 = 1;
        lbl_1_bss_7E6C.moveF = 0;
        MgPlayerComStkOn(lbl_1_bss_7E6C.player);
        obj->objFunc = fn_1_6EB4;
        return;
    }
    if (HuPadBtnDown[lbl_1_bss_7E6C.playerNo] & PAD_BUTTON_TRIGGER_R) {
        fn_1_D7E0();
        if (lbl_1_data_C4 == 1) {
            MgPlayerComStkOff(lbl_1_bss_7E6C.player);
            MgPlayerAttrReset(lbl_1_bss_7E6C.player, MGPLAYER_ATTR_MOVEOFF);
        }
        else {
            HuVecF up = { 0.0f, 0.0f, -1.0f };
            HuVecF target;
            HuVecF camPos;

            Hu3DModelPosGet(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].mdlId, &camPos);
            target = camPos;
            camPos.y = 6000.0f;
            Hu3DShadowPosSet(&camPos, &up, &target);
            MgPlayerComStkOn(lbl_1_bss_7E6C.player);
            MgPlayerAttrSet(lbl_1_bss_7E6C.player, MGPLAYER_ATTR_MOVEOFF);
            lbl_1_bss_7E6C.moveF = 0;
        }
    }
    if (lbl_1_data_C4 != 0) {
        HuVecF pos;
        HuVecF rot;
        HuVecF stk;
        HuVecF actorPos;
        s32 x;
        s32 z;
        s32 playerX;
        s32 playerZ;
        float scale;

        fn_1_7D94();
        fn_1_AD40(0);
        if (lbl_1_bss_7E6C.player->motNo == 0) {
            lbl_1_bss_7E6C.moveF = 0;
        }
        else {
            stk.x = HuPadStkXf[lbl_1_bss_7E6C.padNo];
            stk.z = HuPadStkYf[lbl_1_bss_7E6C.padNo];
            stk.y = 0.0f;
            if (VECMag(&stk) < 0.8f) {
                scale = 0.8f / VECMag(&stk);
                VECScale(&stk, &stk, scale);
                if (stk.x > 1.0f) {
                    stk.x = 1.0f;
                }
                if (stk.z > 1.0f) {
                    stk.z = 1.0f;
                }
                MgPlayerPadSet(lbl_1_bss_7E6C.player, 56.0f * stk.x, 56.0f * stk.z, 0, 0);
            }
            lbl_1_bss_7E6C.moveF = 1;
            MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
            Hu3DModelRotGet(lbl_1_bss_7E6C.mdlId, &rot);
            x = M679_BLOCK(pos.x);
            z = M679_BLOCK(pos.z);
            hitF = fn_1_5DF0(lbl_1_bss_7E6C.player->actor, &pos);
            MgActorPosSetRaw(lbl_1_bss_7E6C.player->actor, &pos);
            fn_1_6BD0(lbl_1_bss_7E6C.player->actor);
            if (fn_1_7AF4(0, &pos, &rot) == 0) {
                lbl_1_bss_7E6C.moveF = 0;
            }
        }
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &actorPos);
        playerX = M679_BLOCK(actorPos.x);
        playerZ = M679_BLOCK(actorPos.z);
        if (playerX == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.x && playerZ == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.z) {
            lbl_1_bss_7E6C.player->actor->velWorld.x = 0.0f;
            lbl_1_bss_7E6C.player->actor->velWorld.y = 0.0f;
            lbl_1_bss_7E6C.player->actor->velWorld.z = 0.0f;
            lbl_1_bss_7E6C.unk44 = 0;
            lbl_1_bss_7E6C.moveF = 0;
            fn_1_D6B4();
            MgPlayerComStkOn(lbl_1_bss_7E6C.player);
            MgActorGravitySet((MGACTOR *)lbl_1_bss_7E6C.player, 450.0f);
            MgPlayerModeSet(lbl_1_bss_7E6C.player, MGPLAYER_MODE_JUMP);
            CharModelVoiceFlagSet(lbl_1_bss_7E6C.charNo, FALSE);
            if (lbl_1_bss_7E6C.getF[lbl_1_bss_7E6C.stageNo] == 1) {
                OSReport("npc change state\n");
                lbl_1_bss_7D2C[lbl_1_bss_7E6C.stageNo].state = 5;
            }
            if (lbl_1_bss_7E6C.stageNo == 4) {
                lbl_1_bss_7E6C.clearF = 1;
                Hu3DModelAttrReset(lbl_1_bss_60EC[3].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_60EC[3].mdlId, HU3D_MOTATTR_PAUSE);
                HuAudFXPlay(0x90A);
                if (lbl_1_data_CC != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_CC, 1000);
                    lbl_1_data_CC = -1;
                }
            }
            obj->objFunc = fn_1_8DC8;
        }
        else if (fn_1_7798() == 1) {
            fn_1_D6B4();
            obj->objFunc = fn_1_74EC;
            return;
        }
    }
}

void fn_1_8DC8(OMOBJ *obj)
{
    HuVecF goalPos;
    HuVecF pos;

    if (15.0f == Hu3DMotionTimeGet(lbl_1_bss_60EC[3].mdlId) || 26.0f == Hu3DMotionTimeGet(lbl_1_bss_60EC[3].mdlId)) {
        HuAudFXPlay(0x90A);
    }
    if (lbl_1_bss_14 == 1 && lbl_1_bss_10 == 1) {
        Hu3DShadowTPLvlSet(lbl_1_bss_7E6C.shadowTPLvl);
        lbl_1_bss_7E6C.shadowTPLvl -= 0.02f;
        if (lbl_1_bss_7E6C.shadowTPLvl < 0.0f) {
            lbl_1_bss_7E6C.shadowTPLvl = 0.0f;
        }
    }
    if (lbl_1_bss_14 == 1 && lbl_1_bss_10 == 0 && Hu3DMotionTimeGet(lbl_1_bss_6100[0].mdlId) > 25.0f) {
        if (lbl_1_bss_7E6C.player->omObj->mtnId[3] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[3], 0.0f, 10.0f, HU3D_MOTATTR_NONE);
            if (lbl_1_bss_7E6C.stageNo == 4) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            }
            else {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 24);
            }
            lbl_1_bss_10 = 1;
            HuAudFXPlay(0x907);
        }
    }
    if (lbl_1_bss_14 == 0) {
        goalPos.x = M679_BLOCKPOS(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.x);
        goalPos.y = 135.0f;
        goalPos.z = M679_BLOCKPOS(lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.z);
        MgPlayerVecChase(lbl_1_bss_7E6C.player, &goalPos, 4.0f, 10.0f);
        Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &pos);
        if (lbl_1_bss_7E6C.player->actor->velY < 0.0f && lbl_1_bss_7E6C.player->omObj->mtnId[4] != CharMotionShiftIDGet(lbl_1_bss_7E6C.charNo)) {
            CharMotionShiftSet(lbl_1_bss_7E6C.charNo, lbl_1_bss_7E6C.player->omObj->mtnId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        }
        if (pos.y < 135.0f && lbl_1_bss_7E6C.player->actor->velY < 0.0f) {
            CharEffectLayerSet(6);
            CharModelLandDustCreate(lbl_1_bss_7E6C.charNo, &goalPos);
            MgPlayerDespawn(lbl_1_bss_7E6C.player);
            Hu3DModelPosSet(lbl_1_bss_7E6C.mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(lbl_1_bss_6100[4].mdlId, "meiro-PCjamphook", lbl_1_bss_7E6C.mdlId);
            Hu3DModelAttrReset(lbl_1_bss_6100[0].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_6100[1].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(lbl_1_bss_6100[4].mdlId, HU3D_MOTATTR_PAUSE);
            lbl_1_bss_14 = 1;
        }
    }
    if (WipeCheck() == 0 && lbl_1_bss_10 == 1) {
        if (lbl_1_bss_7E6C.stageNo == 4) {
            obj->objFunc = fn_1_70EC;
        }
        else {
            MgActorGravitySet((MGACTOR *)lbl_1_bss_7E6C.player, 150.0f);
            Hu3DModelAttrSet(lbl_1_bss_6100[0].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_6100[1].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(lbl_1_bss_6100[4].mdlId, HU3D_MOTATTR_PAUSE);
            Hu3DMotionTimeSet(lbl_1_bss_6100[0].mdlId, 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_6100[1].mdlId, 0.0f);
            Hu3DMotionTimeSet(lbl_1_bss_6100[4].mdlId, 0.0f);
            CharModelVoiceFlagSet(lbl_1_bss_7E6C.charNo, TRUE);
            CharEffectLayerSet(3);
            lbl_1_bss_7E6C.stageNo++;
            fn_1_50D4(lbl_1_bss_7E6C.stageNo);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            obj->objFunc = fn_1_7270;
        }
    }
}

void fn_1_9430(OMOBJ *obj)
{
    MGACTOR_PARAM param;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    MGPLAYER *player;

    player = NULL;
    param.height = 150.0f;
    param.radius = 35.0f;
    param.param = 0;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    player = MgPlayerCreate(lbl_1_bss_7E6C.playerNo, &param, 8, 1, ~0x1E, lbl_1_data_30);
    lbl_1_bss_7E6C.player = player;
    MgActorPosSet(player->actor, &pos);
    MgPlayerVibrateCreate(player);
    MgActorColMaskSet(player->actor, 0x1F);
    Hu3DModelLayerSet(player->actor->mdlId, 1);
    CharEffectLayerSet(3);
    Hu3DModelCameraSet(player->actor->mdlId, HU3D_CAM0);
    Hu3DModelAttrSet(player->actor->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(player->actor->mdlId);
    lbl_1_bss_7E6C.mdlId = player->actor->mdlId;
    obj->objFunc = fn_1_6E50;
}

void fn_1_95A4(void)
{
    OMOBJ *obj;
    s32 i;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_9430);
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo == 0) {
            break;
        }
    }
    lbl_1_bss_7E6C.playerNo = i;
    lbl_1_bss_7E6C.charNo = GwPlayerConf[i].charNo;
    lbl_1_bss_7E6C.padNo = GwPlayerConf[i].padNo;
    OSReport("pad no : %d\n", lbl_1_bss_7E6C.padNo);
    lbl_1_bss_7E6C.player = NULL;
    lbl_1_bss_7E6C.result = 0;
    lbl_1_bss_7E6C.clearF = 0;
    lbl_1_bss_7E6C.npcNum = 0;
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7E6C.getF[i] = 0;
    }
}

void fn_1_96F4(s32 no, HuVecF *pos)
{
    s32 i;

    for (i = 0; i < 128; i++) {
        lbl_1_bss_E4[no][i].cell.x = M679_BLOCK(pos->x);
        lbl_1_bss_E4[no][i].cell.z = M679_BLOCK(pos->z);
        lbl_1_bss_E4[no][i].pos = *pos;
    }
}

s32 fn_1_97CC(s32 no, M679_POINT *cell, HuVecF *pos)
{
    s32 i = 0;

    for (i = 0; i < 128; i++) {
        if (cell->x == lbl_1_bss_E4[no][i].cell.x && cell->z == lbl_1_bss_E4[no][i].cell.z) {
            if (i > 0) {
                i--;
            }
            OSReport(" %d : ( %d : %d ), ( %d, %d )\n", i, lbl_1_bss_E4[no][i].cell.x, cell->x, lbl_1_bss_E4[no][i].cell.z, cell->z);
            pos->x = M679_BLOCKPOS(lbl_1_bss_E4[no][i].cell.x);
            pos->y = 0.0f;
            pos->z = M679_BLOCKPOS(lbl_1_bss_E4[no][i].cell.z);
            return 1;
        }
    }
    OSReport("No History.\n");
    pos->x = M679_BLOCKPOS(lbl_1_bss_E4[no][0].cell.x);
    pos->y = 0.0f;
    pos->z = M679_BLOCKPOS(lbl_1_bss_E4[no][0].cell.z);
    return 0;
}

void fn_1_9AA0(M679_NPC *npc, s16 motNo, u32 attr)
{
    Hu3DMotionShiftSet(npc->mdlId, npc->motId[motNo], 0.0f, 30.0f, attr);
}

float fn_1_9B04(M679_NPC *npc)
{
    if (lbl_1_bss_7E6C.player->motNo == 1) {
        if (npc->motId[1] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[1] != Hu3DMotionIDGet(npc->mdlId)) {
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        return 6.0f;
    }
    if (npc->motId[2] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[2] != Hu3DMotionIDGet(npc->mdlId)) {
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[2], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
    }
    return 10.0f;
}

s32 fn_1_9C18(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    }
    else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}

s32 fn_1_9D70(M679_NPC *npc, HuVecF *target, float speed, float radius)
{
    HuVecF pos;
    HuVecF dir;
    float angle;

    radius = 0.001 + radius * radius;
    Hu3DModelPosGet(npc->mdlId, &pos);
    VECSubtract(target, &pos, &dir);
    dir.y = 0.0f;
    if (VECSquareMag(&dir) < radius) {
        return 1;
    }
    fn_1_9C18(&dir, &dir);
    if (dir.z > 1.0f) {
        dir.z = 1.0f;
    }
    else if (dir.z < -1.0f) {
        dir.z = -1.0f;
    }
    pos.x += speed * dir.x;
    pos.y += speed * dir.y;
    pos.z += speed * dir.z;
    angle = acosf(dir.z);
    if (dir.x < 0.0f) {
        angle = -angle;
    }
    angle = (180.0f * angle) / M_PI;
    Hu3DModelPosSetV(npc->mdlId, &pos);
    Hu3DModelRotSet(npc->mdlId, 0.0f, angle, 0.0f);
    return 0;
}

void fn_1_A09C(OMOBJ *obj)
{
    HuVecF dir;
    HuVecF pos;
    HuVecF targetPos;
    HuVecF historyPos;
    M679_POINT cell;
    M679_NPC *npc;
    s32 endF;
    s32 historyNo;
    float radius;

    endF = 0;
    npc = obj->data;
    radius = 2756.251f;
    historyNo = npc->historyNo;
    Hu3DModelPosGet(npc->mdlId, &pos);
    Hu3DModelPosGet(npc->target->mdlId, &targetPos);
    cell.x = M679_BLOCK(pos.x);
    cell.z = M679_BLOCK(pos.z);
    historyPos = lbl_1_bss_E4[0][historyNo].pos;
    if (fn_1_9D70(npc, &historyPos, 10.0f, 35.0f) == 1) {
        npc->historyNo += 4;
        if (npc->historyNo > 128) {
            npc->historyNo = 127;
            endF = 1;
        }
    }
    if (endF == 1) {
        fn_1_9D70(npc, &lbl_1_bss_E4[0][0].pos, 0.0f, 0.0f);
        npc->state = 4;
        obj->objFunc = fn_1_C8C0;
    }
    else if (npc->historyNo > 14) {
        VECSubtract(&targetPos, &pos, &dir);
        dir.y = 0.0f;
        if (VECSquareMag(&dir) > radius) {
            fn_1_9D70(npc, &lbl_1_bss_E4[0][0].pos, 0.0f, 0.0f);
            npc->state = 4;
            obj->objFunc = fn_1_C8C0;
            return;
        }
    }
}

void fn_1_AB08(OMOBJ *obj)
{
    M679_NPC *npc;

    npc = obj->data;
    if (Hu3DMotionEndCheck(npc->mdlId) == 1) {
        npc->state = 3;
        npc->historyNo = 0;
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[2], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        npc->state = 4;
        obj->objFunc = fn_1_C8C0;
    }
}

s32 fn_1_AB9C(s32 x, s32 z)
{
    if (x == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.x && z == lbl_1_bss_68B4[lbl_1_bss_7E6C.stageNo].goal.z) {
        return 1;
    }
    return 0;
}

void fn_1_ABFC(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = -50.0f;
}

void fn_1_AC20(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = -50.0f;
}

void fn_1_AC44(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = -50.0f;
}

void fn_1_AC68(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = 0.0f;
}

void fn_1_AC8C(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = 0.0f;
}

void fn_1_ACB0(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = 0.0f;
}

void fn_1_ACD4(HuVecF *pos)
{
    pos->x = -50.0f;
    pos->z = 50.0f;
}

void fn_1_ACF8(HuVecF *pos)
{
    pos->x = 0.0f;
    pos->z = 50.0f;
}

void fn_1_AD1C(HuVecF *pos)
{
    pos->x = 50.0f;
    pos->z = 50.0f;
}

s32 fn_1_AD40(s32 no)
{
    HuVecF corner[4];
    HuVecF playerPos;
    HuVecF npcPos;
    HuVecF dir;
    HuVecF avoidPos;
    s32 stageNo;
    s32 x;
    s32 z;
    s32 playerIdx;
    s32 npcIdx;
    float radius;
    float centerX;
    float centerZ;

    stageNo = lbl_1_bss_7E6C.stageNo;
    radius = 87.501f;
    radius = radius * radius;
    if (lbl_1_bss_7E6C.getF[stageNo] == 0) {
        return 0;
    }
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &playerPos);
    Hu3DModelPosGet(lbl_1_bss_7D2C[stageNo].mdlId, &npcPos);
    VECSubtract(&playerPos, &npcPos, &dir);
    dir.y = 0.0f;
    if (VECSquareMag(&dir) >= radius) {
        return 0;
    }
    if (lbl_1_bss_7D2C[stageNo].avoidF == 1) {
        return 0;
    }
    x = M679_BLOCK(playerPos.x);
    z = M679_BLOCK(playerPos.z);
    centerX = M679_BLOCKPOS(x);
    centerZ = M679_BLOCKPOS(z);
    npcIdx = 0;
    playerIdx = 0;
    corner[0].x = centerX - 75.0f;
    corner[0].z = centerZ - 75.0f;
    corner[1].x = 75.0f + centerX;
    corner[1].z = centerZ - 75.0f;
    corner[2].x = centerX - 75.0f;
    corner[2].z = 75.0f + centerZ;
    corner[3].x = 75.0f + centerX;
    corner[3].z = 75.0f + centerZ;
    if (centerX < npcPos.x) {
        npcIdx += 1;
    }
    if (centerZ < npcPos.z) {
        npcIdx += 2;
    }
    if (centerX < playerPos.x) {
        playerIdx += 1;
    }
    if (centerZ < playerPos.z) {
        playerIdx += 2;
    }
    OSReport("pc index : %d, npc index : %d\n", playerIdx, npcIdx);
    switch (npcIdx) {
        case 0:
        case 3:
            switch (playerIdx) {
                case 0:
                case 3:
                    avoidPos = (rand8() % 100 < 50) ? corner[1] : corner[2];
                    break;
                case 1:
                    avoidPos = corner[2];
                    break;
                case 2:
                    avoidPos = corner[1];
                    break;
            }
            break;
        case 1:
        case 2:
            switch (playerIdx) {
                case 1:
                case 2:
                    avoidPos = (rand8() % 100 < 50) ? corner[0] : corner[3];
                    break;
                case 0:
                    avoidPos = corner[3];
                    break;
                case 3:
                    avoidPos = corner[0];
                    break;
            }
            break;
    }
    avoidPos.y = 0.0f;
    lbl_1_bss_7D2C[stageNo].avoidF = 1;
    lbl_1_bss_7D2C[stageNo].avoidPos = avoidPos;
}

void fn_1_B1F8(M679_NPC *npc)
{
    HuVecF playerPos;
    HuVecF pos;
    HuVecF rot;
    s32 unused;
    s32 historyNo;
    float speed;
    float dist;

    speed = 0.0f;
    unused = 0;
    historyNo = 10;
    Hu3DModelPosGet(npc->mdlId, &pos);
    Hu3DModelPosGet(lbl_1_bss_7E6C.mdlId, &playerPos);
    if (npc->avoidF == 1) {
        if ((M679_BLOCK(playerPos.x) != M679_BLOCK(pos.x) || M679_BLOCK(playerPos.z) != M679_BLOCK(pos.z)) && lbl_1_bss_7E6C.moveF == 1) {
            npc->avoidF = 0;
        }
        else {
            speed = fn_1_9B04(npc);
            if (fn_1_9D70(npc, &npc->avoidPos, speed, 8.75f) == 1) {
                fn_1_9D70(npc, &playerPos, 0.0f, 0.0f);
                npc->avoidF = 0;
            }
            return;
        }
    }
    if (lbl_1_bss_7E6C.moveF == 1) {
        dist = VECDistance(&lbl_1_bss_E4[npc->targetNo][historyNo].pos, &pos);
        if (dist > 84.0f) {
            speed = fn_1_9B04(npc);
            fn_1_9D70(npc, &lbl_1_bss_E4[npc->targetNo][historyNo].pos, speed, 35.0f);
            Hu3DModelPosGet(npc->mdlId, &pos);
            Hu3DModelRotGet(npc->mdlId, &rot);
            fn_1_7AF4(npc->no + 1, &pos, &rot);
        }
        npc->avoidF = 0;
    }
    else if (npc->motId[0] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[0] != Hu3DMotionIDGet(npc->mdlId)) {
        Hu3DMotionShiftSet(npc->mdlId, npc->motId[0], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_C100(M679_NPC *npc)
{
    HuVecF pos;
    M679_CELL wall;
    s32 x;
    s32 z;
    s32 dir;
    s32 stageNo;
    s32 i;

    stageNo = lbl_1_bss_7E6C.stageNo;
    Hu3DModelPosGet(npc->mdlId, &pos);
    if (npc->cellX == -1 || npc->cellZ == -1) {
        fn_1_1A0(&pos, &wall);
        do {
            x = M679_BLOCK(pos.x);
            z = M679_BLOCK(pos.z);
            dir = rand8() % 4;
            for (i = 0; i < 4; i++) {
                M679_CELL check = wall;

                if (check.wall[dir] == 0) {
                    break;
                }
                dir = (dir + 1) % 4;
            }
            switch (dir) {
                case 0:
                    z--;
                    break;
                case 1:
                    z++;
                    break;
                case 2:
                    x--;
                    break;
                case 3:
                    x++;
                    break;
            }
        } while (abs(lbl_1_bss_68B4[stageNo].npc.x - x) > 3 || abs(lbl_1_bss_68B4[stageNo].npc.z - z) > 3
            || (x == lbl_1_bss_68B4[stageNo].goal.x && z == lbl_1_bss_68B4[stageNo].goal.z));
        npc->cellX = x;
        npc->cellZ = z;
        npc->timer = 50;
    }
    else {
        pos.x = M679_BLOCKPOS(npc->cellX);
        pos.y = 0.0f;
        pos.z = M679_BLOCKPOS(npc->cellZ);
        if (npc->motId[1] != Hu3DMotionShiftIDGet(npc->mdlId) && npc->motId[1] != Hu3DMotionIDGet(npc->mdlId)) {
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[1], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
        }
        npc->timer--;
        if (fn_1_9D70(npc, &pos, 6.0f, 87.5f) == 1 || npc->timer == 0) {
            npc->cellX = -1;
            npc->cellZ = -1;
        }
    }
}

void fn_1_C7C4(OMOBJ *obj)
{
    M679_NPC *npc = obj->data;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    pos.x = 300.0f;
    pos.z = 300.0f;
    Hu3DModelPosSetV(npc->mdlId, &pos);
    Hu3DModelLayerSet(npc->mdlId, 1);
    CharEffectLayerSet(3);
    Hu3DModelCameraSet(npc->mdlId, HU3D_CAM0);
    Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(npc->mdlId);
    npc->cellX = -1;
    npc->cellZ = -1;
    npc->unk1A = 0;
    obj->objFunc = fn_1_C89C;
}

void fn_1_C89C(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        obj->objFunc = fn_1_C8C0;
    }
}

void fn_1_C8C0(OMOBJ *obj)
{
    HuVecF pos;
    M679_NPC *npc;

    npc = obj->data;
    if (lbl_1_data_C8 == 1) {
        Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
        return;
    }
    if (npc->state == 0) {
        return;
    }
    if (npc->state == 1 && npc->stageNo < lbl_1_bss_7E6C.stageNo) {
        Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
        return;
    }
    switch (npc->state) {
        case 0:
            return;
        case 1:
            if (npc->stageNo < lbl_1_bss_7E6C.stageNo) {
                Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
                obj->objFunc = NULL;
            }
            else {
                fn_1_C100(npc);
            }
            break;
        case 2: {
            npc->timer = 0;
            MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
            fn_1_9D70(npc, &pos, 0.0f, 0.0f);
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[3], 0.0f, 30.0f, HU3D_MOTATTR_NONE);
            {
                s32 seId[5] = { 0x3D5, 0x3E7, 0x3C0, 0x3E0, 0x3DA };
                HuAudFXPlay(seId[npc->no]);
            }
            obj->objFunc = fn_1_AB08;
            break;
        }
        case 4:
            fn_1_B1F8(npc);
            break;
        case 5:
            Hu3DMotionShiftSet(npc->mdlId, npc->motId[3], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
            obj->objFunc = NULL;
            break;
        case 3:
            break;
    }
}

void fn_1_CDD0(void)
{
    s32 mdlFile[5] = { DATANUM(DATA_m679, 28), DATANUM(DATA_m679, 33), DATANUM(DATA_m679, 38), DATANUM(DATA_m679, 43), DATANUM(DATA_m679, 48) };
    s32 sprFile[5] = { DATANUM(DATA_m679, 68), DATANUM(DATA_m679, 69), DATANUM(DATA_m679, 70), DATANUM(DATA_m679, 71), DATANUM(DATA_m679, 72) };
    OMOBJ *obj;
    s32 i;
    s32 j;

    for (i = 0; i < 5; i++) {
        obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_C7C4);
        obj->data = &lbl_1_bss_7D2C[i];
        lbl_1_bss_7D2C[i].no = i;
        lbl_1_bss_7D2C[i].stageNo = i;
        lbl_1_bss_7D2C[i].state = 0;
        lbl_1_bss_7D2C[i].mdlId = Hu3DModelCreateData(mdlFile[i]);
        lbl_1_bss_7D2C[i].espId = espEntry(sprFile[i], 81, 0);
        espPosSet(lbl_1_bss_7D2C[i].espId, 368.0f + 42.0f * i, 64.0f);
        espDispOff(lbl_1_bss_7D2C[i].espId);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_7D2C[i].motId[j] = Hu3DJointMotionData(lbl_1_bss_7D2C[i].mdlId, lbl_1_data_74[i][j]);
            Hu3DMotionSet(lbl_1_bss_7D2C[i].mdlId, lbl_1_bss_7D2C[i].motId[0]);
            Hu3DModelAttrSet(lbl_1_bss_7D2C[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        Hu3DModelAttrSet(lbl_1_bss_7D2C[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_D0B0(void)
{
    HU3D_LIGHTID lightId;

    lightId = Hu3DGLightCreate(0.0f, 2000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_D144(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_D37C);
    lbl_1_bss_6160.boxId = MgScoreBoxCreate(90, 48);
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, TRUE);
    MgScoreBoxPosSet(lbl_1_bss_6160.boxId, 286.0f, 64.0f);
    lbl_1_bss_6160.time = 18000;
    lbl_1_bss_6160.onF = 0;
    lbl_1_bss_6160.score[0] = MgScoreCreate(DATANUM(DATA_mgconst, 63), DATANUM(DATA_mgconst, 63), FALSE);
    MgScoreUnitBankSet(lbl_1_bss_6160.score[0], 10);
    MgScoreMaxDigitSet(lbl_1_bss_6160.score[0], 1);
    MgScorePosSet(lbl_1_bss_6160.score[0], 264.0f, 64.0f);
    MgScoreColorSet(lbl_1_bss_6160.score[0], 255, 255, 255);
    lbl_1_bss_6160.score[1] = MgScoreCreate(DATANUM(DATA_mgconst, 63), -1, TRUE);
    MgScoreMaxDigitSet(lbl_1_bss_6160.score[1], 2);
    MgScorePosSet(lbl_1_bss_6160.score[1], 294.0f, 64.0f);
    MgScoreColorSet(lbl_1_bss_6160.score[1], 255, 255, 255);
    MgScoreValueSet(lbl_1_bss_6160.score[0], 0);
    MgScoreValueSet(lbl_1_bss_6160.score[1], 5);
    fn_1_D750();
    lbl_1_bss_6160.blinkMax = 4;
    lbl_1_bss_6160.blinkTime = 4;
    lbl_1_bss_6160.blinkCol = 255;
    lbl_1_bss_6160.blinkDir = 0;
    lbl_1_bss_6160.blinkSpeed = 4;
}

void fn_1_D37C(OMOBJ *obj)
{
    s32 min;
    s32 sec;
    s32 frame;

    if (lbl_1_bss_6160.onF != 0) {
        if (lbl_1_bss_6160.time > 0) {
            lbl_1_bss_6160.time--;
        }
        min = (lbl_1_bss_6160.time + 59) / 3600;
        sec = (lbl_1_bss_6160.time + 59 - min * 3600) / 60;
        frame = (lbl_1_bss_6160.time - min * 3600) % 60;
        MgScoreValueSet(lbl_1_bss_6160.score[0], min);
        MgScoreValueSet(lbl_1_bss_6160.score[1], sec);
        if (min == 0) {
            if (sec % 10 == 0 && sec != 0 && frame == 0) {
                lbl_1_bss_6160.blinkSpeed += 2;
            }
            lbl_1_bss_6160.blinkTime--;
            if (lbl_1_bss_6160.blinkTime == 0) {
                lbl_1_bss_6160.blinkMax--;
                if (lbl_1_bss_6160.blinkMax < 1) {
                    lbl_1_bss_6160.blinkMax = 1;
                }
                lbl_1_bss_6160.blinkTime = lbl_1_bss_6160.blinkMax;
                if (lbl_1_bss_6160.blinkDir == 1) {
                    lbl_1_bss_6160.blinkCol += lbl_1_bss_6160.blinkSpeed;
                    if (lbl_1_bss_6160.blinkCol > 255) {
                        lbl_1_bss_6160.blinkDir = 0;
                        lbl_1_bss_6160.blinkCol = 255;
                    }
                }
                else {
                    lbl_1_bss_6160.blinkCol -= lbl_1_bss_6160.blinkSpeed;
                    if (lbl_1_bss_6160.blinkCol < 0) {
                        lbl_1_bss_6160.blinkDir = 1;
                        lbl_1_bss_6160.blinkCol = 0;
                    }
                }
            }
            MgScoreColorSet(lbl_1_bss_6160.score[0], 255, lbl_1_bss_6160.blinkCol, lbl_1_bss_6160.blinkCol);
            MgScoreColorSet(lbl_1_bss_6160.score[1], 255, lbl_1_bss_6160.blinkCol, lbl_1_bss_6160.blinkCol);
        }
    }
}

void fn_1_D6A0(void)
{
    lbl_1_bss_6160.onF = 1;
}

void fn_1_D6B4(void)
{
    lbl_1_bss_6160.onF = 0;
}

s32 fn_1_D6C8(void)
{
    return (lbl_1_bss_6160.time == 0) ? 1 : 0;
}

void fn_1_D700(void)
{
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, TRUE);
    MgScoreDispOn(lbl_1_bss_6160.score[0]);
    MgScoreDispOn(lbl_1_bss_6160.score[1]);
}

void fn_1_D750(void)
{
    MgScoreBoxDispSet(lbl_1_bss_6160.boxId, FALSE);
    MgScoreDispOff(lbl_1_bss_6160.score[0]);
    MgScoreDispOff(lbl_1_bss_6160.score[1]);
}

void fn_1_D7A0(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_3FA4);
}

void fn_1_D7E0(void)
{
    lbl_1_data_C4 = (lbl_1_data_C4 == 1) ? 0 : 1;
}

s32 fn_1_D820(void)
{
    return lbl_1_data_C4;
}

s32 fn_1_D830(void)
{
    return lbl_1_data_C8;
}

/* @@END@@ */
