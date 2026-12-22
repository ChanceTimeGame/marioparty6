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
s32 fn_1_1BF0(u8 *map, s32 dir, s16 x, s16 z, s32 stageNo)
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

/* makes all five mazes */
void fn_1_2D7C(void)
{
    s32 i = 0;
    s32 pitch = M679_MAP_PITCH;
    u8 *map = HuMemDirectMallocNum(HEAP_HEAP, pitch * pitch, HU_MEMNUM_OVL);
    fn_1_6E4();
    fn_1_8C4();
    for (i = 0; i < M679_STAGE_MAX; i++) {
        s32 unused = 0;
        s32 digRetry = 0;
        s32 dirBit[4] = { 1, 2, 4, 8 };
        s16 x;
        s16 z;
        s32 half;
        s32 area;
        s32 goalRetry;
        s32 j;
        s32 inX;
        s32 inZ;
        s32 candX;
        s32 candZ;
        s32 num;
        s32 goalNo;
        s32 size;
        s32 cellX;
        s32 cellZ;
        M679_POINT *cand;
    dig:
        memset(map, 1, pitch * pitch);
        lbl_1_bss_68B4[i].size = fn_1_2A0(i);
        x = rand8() % lbl_1_bss_68B4[i].size;
        z = rand8() % lbl_1_bss_68B4[i].size;
        lbl_1_bss_68B4[i].start.x = x;
        lbl_1_bss_68B4[i].start.z = z;
        fn_1_1BF0(map, dirBit[rand8() % 4], x * 2, z * 2, i);
        half = lbl_1_bss_68B4[i].size / 2;
        area = 0;
        goalRetry = 0;
        j = 0;
        inX = 0;
        inZ = 0;
        cand = HuMemDirectMallocNum(HEAP_HEAP, M679_CANDBUF_MAX * sizeof(M679_POINT), HU_MEMNUM_OVL);
        num = 0;
        memset(cand, 0, M679_CANDBUF_MAX * sizeof(M679_POINT));
        /* candidates: dead ends in the same half as the start */
        for (j = 0; j < lbl_1_bss_60E4; j++) {
            candX = lbl_1_bss_C[j].x >> 1;
            candZ = lbl_1_bss_C[j].z >> 1;
            inX = 0;
            inZ = 0;
            if (candX < half && half <= x) {
                inX = 1;
            }
            if (x < half && half <= candX) {
                inX = 1;
                area += 1;
            }
            if (candZ < half && half <= z) {
                inZ = 1;
            }
            if (z < half && half <= candZ) {
                inZ = 1;
                area += 2;
            }
            if (inX == 1 && inZ == 1) {
                OSReport("area_half %d : candidate ( %d, %d )\n", half, candX, candZ);
                cand[num].x = candX;
                cand[num].z = candZ;
                num++;
            }
        }
        OSReport("candidate count: %d.\n", num);
        if (num <= 1) {
            digRetry++;
            if (digRetry < 20) {
                OSReport("dig retry.\n");
                HuMemDirectFree(cand);
                goto dig;
            }
            memcpy(cand, lbl_1_bss_C, M679_CANDBUF_MAX * sizeof(M679_POINT));
            num = lbl_1_bss_60E4;
            for (j = 0; j < lbl_1_bss_60E4; j++) {
                cand[j].x = cand[j].x >> 1;
                cand[j].z = cand[j].z >> 1;
            }
        }
        goalNo = 0;
    goal:
        area = 0;
        goalNo = frandmod(num);
        lbl_1_bss_68B4[i].goal.x = cand[goalNo].x;
        lbl_1_bss_68B4[i].goal.z = cand[goalNo].z;
        if (half <= lbl_1_bss_68B4[i].goal.x) {
            area += 1;
        }
        if (half <= lbl_1_bss_68B4[i].goal.z) {
            area += 2;
        }
        if (abs(lbl_1_bss_68B4[i].goal.x - lbl_1_bss_68B4[i].start.x) < i + 2
            || abs(lbl_1_bss_68B4[i].goal.z - lbl_1_bss_68B4[i].start.z) < i + 2) {
            if (goalRetry < 50) {
                goalRetry++;
                goto goal;
            }
        }
        HuMemDirectFree(cand);
        switch (area) {
            case 0:
            case 3:
                if (rand8() % 2 != 0) {
                    lbl_1_bss_68B4[i].npc.x = half + rand8() % half;
                    lbl_1_bss_68B4[i].npc.z = rand8() % half;
                }
                else {
                    lbl_1_bss_68B4[i].npc.x = rand8() % half;
                    lbl_1_bss_68B4[i].npc.z = half + rand8() % half;
                }
                break;
            case 1:
            case 2:
                if (rand8() % 2 != 0) {
                    lbl_1_bss_68B4[i].npc.x = rand8() % half;
                    lbl_1_bss_68B4[i].npc.z = rand8() % half;
                }
                else {
                    lbl_1_bss_68B4[i].npc.x = half + rand8() % half;
                    lbl_1_bss_68B4[i].npc.z = half + rand8() % half;
                }
                break;
        }
        lbl_1_bss_68B4[i].view.x = 1000;
        lbl_1_bss_68B4[i].view.z = 1000;
        OSReport("level : %d ( %d x %d )\n", i, lbl_1_bss_68B4[i].size, lbl_1_bss_68B4[i].size);
        OSReport("start : ( %d , %d )\n", lbl_1_bss_68B4[i].start.x, lbl_1_bss_68B4[i].start.z);
        OSReport("goal  : ( %d , %d )\n", lbl_1_bss_68B4[i].goal.x, lbl_1_bss_68B4[i].goal.z);
        size = fn_1_2A0(i);
        cellX = 0;
        cellZ = 0;
        for (z = 0; z < size * 2; z++) {
            for (x = 0; x < size * 2; x++) {
                if (map[z * pitch + x] == 1 && rand8() % 100 < 2) {
                    map[z * pitch + x] = 0;
                    OSReport("broken wall : ( %d, %d )\n", x, z);
                }
            }
        }
        for (z = 0; z < size * 2; z += 2) {
            cellX = 0;
            for (x = 0; x < size * 2; x += 2) {
                s32 wall = 0xF;
                s32 kind[10] = { 1, 1, 1, 1, 1, 1, 3, 3, 3, 3 };
                M679_CELL cell;
                cell.wall[0] = kind[rand8() % 10];
                cell.wall[2] = kind[rand8() % 10];
                cell.wall[1] = kind[rand8() % 10];
                cell.wall[3] = kind[rand8() % 10];
                if (z - 1 < 0) {
                    cell.wall[0] = M679_WALL_OUTER;
                    wall &= ~1;
                }
                else if (map[(z - 1) * pitch + x] == 0) {
                    cell.wall[0] = M679_WALL_NONE;
                    wall &= ~1;
                }
                if (x - 1 < 0) {
                    cell.wall[2] = M679_WALL_OUTER;
                    wall &= ~8;
                }
                else if (map[z * pitch + x - 1] == 0) {
                    cell.wall[2] = M679_WALL_NONE;
                    wall &= ~8;
                }
                if (size * 2 <= x + 2) {
                    cell.wall[3] = M679_WALL_OUTER;
                    wall &= ~2;
                }
                else if (*(x + z * pitch + map + 1) == 0) {
                    cell.wall[3] = M679_WALL_NONE;
                    wall &= ~2;
                }
                if (size * 2 <= z + 2) {
                    cell.wall[1] = M679_WALL_OUTER;
                    wall &= ~4;
                }
                else if (map[(z + 1) * pitch + x] == 0) {
                    cell.wall[1] = M679_WALL_NONE;
                    wall &= ~4;
                }
                wall &= 0xF;
                if (wall == 0) {
                    if (cell.wall[2] != M679_WALL_OUTER) {
                        cell.wall[2] = M679_WALL_NONE;
                    }
                    else if (cell.wall[0] != M679_WALL_OUTER) {
                        cell.wall[0] = M679_WALL_NONE;
                    }
                    else if (cell.wall[3] != M679_WALL_OUTER) {
                        cell.wall[3] = M679_WALL_NONE;
                    }
                    else {
                        cell.wall[1] = M679_WALL_NONE;
                    }
                }
                lbl_1_bss_68B4[i].cell[cellX + cellZ * M679_GRID_W] = cell;
                cellX++;
            }
            cellZ++;
        }
    }
    fn_1_77C();
    fn_1_95C();
    HuMemDirectFree(map);
}

void fn_1_3B38(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_3FA4);
}

/* links the wall models */
void fn_1_3B78(void)
{
    s32 i;
    memset(lbl_1_bss_64F4.stack, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_64F4.mdlId, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_66B0.stack, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_66B0.mdlId, -1, M679_WALL_MAX * sizeof(s16));
    for (i = 0; i < M679_WALL_MAX; i++) {
        s16 *side = &lbl_1_bss_66B0.mdlId[i];
        s16 *front = &lbl_1_bss_64F4.mdlId[i];
        *side = Hu3DModelLink(lbl_1_bss_6148[0].sideMdlId);
        *front = Hu3DModelLink(lbl_1_bss_6148[0].frontMdlId);
        Hu3DModelLayerSet(*side, 4);
        Hu3DModelLayerSet(*front, 4);
        Hu3DModelAttrSet(*side, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(*front, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(*side, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrReset(*front, HU3D_MOTATTR_PAUSE);
    }
    fn_1_694(&lbl_1_bss_66B0);
    fn_1_694(&lbl_1_bss_64F4);
    memset(lbl_1_bss_617C.stack, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_617C.mdlId, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_6338.stack, -1, M679_WALL_MAX * sizeof(s16));
    memset(lbl_1_bss_6338.mdlId, -1, M679_WALL_MAX * sizeof(s16));
}

/* fades the pause screen's sprite */
void fn_1_3DD8(s16 layerNo)
{
    if (omPauseChk() + omUPauseFlag != 0) {
        if (lbl_1_data_D0 == 0) {
            espDispOn(lbl_1_bss_1C);
            espTPLvlSet(lbl_1_bss_1C, lbl_1_bss_18);
            if (lbl_1_bss_18 < 1.0f) {
                lbl_1_bss_18 += 0.05f;
                if (lbl_1_bss_18 > 1.0f) {
                    lbl_1_bss_18 = 1.0f;
                }
            }
        }
    }
    else {
        espTPLvlSet(lbl_1_bss_1C, lbl_1_bss_18);
        if (lbl_1_bss_18 > 0.0f) {
            lbl_1_bss_18 -= 0.05f;
            if (lbl_1_bss_18 < 0.0f) {
                lbl_1_bss_18 = 0.0f;
            }
        }
        if (0.0f == lbl_1_bss_18) {
            espDispOff(lbl_1_bss_1C);
        }
    }
}

void fn_1_3FA4(OMOBJ *obj)
{
    s32 i;
    s16 colMdlId[6];
    s32 colNum = 0;
    HuVecF up = { 0.0f, 0.0f, 1.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF camPos = { 0.0f, 1000.0f, 0.0f };
    Hu3DShadowCreate(45.0f, 20.0f, 5000.0f);
    Hu3DShadowTPLvlSet(0.6f);
    Hu3DShadowColSet(1, 0, 0);
    Hu3DShadowPosSet(&camPos, &up, &target);
    for (i = 0; i < M679_STAGE_MAX; i++) {
        int mdlFile[M679_STAGE_MAX] = {
            DATANUM(DATA_m679, 0x00),
            DATANUM(DATA_m679, 0x01),
            DATANUM(DATA_m679, 0x02),
            DATANUM(DATA_m679, 0x03),
            DATANUM(DATA_m679, 0x04),
        };
        int colFile[M679_STAGE_MAX] = {
            DATANUM(DATA_m679, 0x05),
            DATANUM(DATA_m679, 0x06),
            DATANUM(DATA_m679, 0x07),
            DATANUM(DATA_m679, 0x08),
            DATANUM(DATA_m679, 0x09),
        };
        char *shadowName[M679_STAGE_MAX] = {
            "meiro-1Fsha",
            "meiro-2Fsha",
            "meiro-3Fsha",
            "meiro-4Fsha",
            "meiro-5Fsha",
        };
        lbl_1_bss_68B4[i].mdlId = Hu3DModelCreateData(mdlFile[i]);
        lbl_1_bss_68B4[i].colMdlId = Hu3DModelCreateData(colFile[i]);
        {
        HuVecF pos = { 0.0f, 0.0f, 0.0f };
        pos.x += M679_BLOCK_SIZE * (fn_1_2A0(i) / 2);
        pos.z += M679_BLOCK_SIZE * (fn_1_2A0(i) / 2);
        Hu3DModelPosSetV(lbl_1_bss_68B4[i].mdlId, &pos);
        Hu3DModelPosSetV(lbl_1_bss_68B4[i].colMdlId, &pos);
        Hu3DModelCameraSet(lbl_1_bss_68B4[i].mdlId, HU3D_CAM0);
        Hu3DModelShadowMapObjSet(lbl_1_bss_68B4[i].mdlId, shadowName[i]);
        }
        colMdlId[colNum] = lbl_1_bss_68B4[i].colMdlId;
        colNum++;
        Hu3DModelAttrSet(lbl_1_bss_68B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_68B4[i].colMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_68B4[i].colMdlId, 0.8f);
    }
    lbl_1_bss_DE = Hu3DModelCreateData(DATANUM(DATA_m679, 0x17));
    Hu3DModelAttrSet(lbl_1_bss_DE, HU3D_ATTR_DISPOFF);
    colMdlId[colNum] = lbl_1_bss_DE;
    colNum++;
    MgActorColMapInit(colMdlId, 6, 12);
    MgActorColMapMaskSet(0, 1 << 0);
    MgActorColMapMaskSet(1, 1 << 1);
    MgActorColMapMaskSet(2, 1 << 2);
    MgActorColMapMaskSet(3, 1 << 3);
    MgActorColMapMaskSet(4, 1 << 4);
    MgActorColMapMaskSet(5, 0x1F);
    for (i = 0; i < 24; i++) {
        MgActorColMapMaskSet(i + 6, 0x1F);
    }
    for (i = 0; i < 6; i++) {
        int wallFile[12] = {
            DATANUM(DATA_m679, 0x0A),
            DATANUM(DATA_m679, 0x0B),
            DATANUM(DATA_m679, 0x0C),
            DATANUM(DATA_m679, 0x0D),
            DATANUM(DATA_m679, 0x0E),
            DATANUM(DATA_m679, 0x0F),
            DATANUM(DATA_m679, 0x10),
            DATANUM(DATA_m679, 0x11),
            DATANUM(DATA_m679, 0x12),
            DATANUM(DATA_m679, 0x13),
            DATANUM(DATA_m679, 0x14),
            DATANUM(DATA_m679, 0x15),
        };
        lbl_1_bss_6148[i].sideMdlId = Hu3DModelCreateData(wallFile[i * 2]);
        lbl_1_bss_6148[i].frontMdlId = Hu3DModelCreateData(wallFile[i * 2 + 1]);
        Hu3DModelAttrSet(lbl_1_bss_6148[i].sideMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_6148[i].frontMdlId, HU3D_ATTR_DISPOFF);
    }
    fn_1_61E8();
    fn_1_6568();
    lbl_1_bss_60EC[0].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x19));
    lbl_1_bss_60EC[3].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x1A));
    lbl_1_bss_60EC[3].motId = Hu3DJointMotionData(lbl_1_bss_60EC[3].mdlId, DATANUM(DATA_m679, 0x1B));
    Hu3DMotionSet(lbl_1_bss_60EC[3].mdlId, lbl_1_bss_60EC[3].motId);
    Hu3DModelAttrSet(lbl_1_bss_60EC[0].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_60EC[3].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_60EC[3].mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_60EC[3].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(lbl_1_bss_60EC[3].mdlId, 7);
    lbl_1_bss_E2 = Hu3DModelCreateData(DATANUM(DATA_m679, 0x16));
    lbl_1_bss_E0 = Hu3DJointMotionData(lbl_1_bss_E2, DATANUM(DATA_m679, 0x18));
    Hu3DModelLayerSet(lbl_1_bss_E2, 2);
    Hu3DMotionSet(lbl_1_bss_E2, lbl_1_bss_E0);
    Hu3DModelAttrSet(lbl_1_bss_E2, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_E2, HU3D_ATTR_DISPOFF);
    fn_1_2D7C();
    fn_1_3B78();
    lbl_1_bss_1C = espEntry(DATANUM(DATA_m679, 0x43), 80, 0);
    espPosSet(lbl_1_bss_1C, 320.0f, 240.0f);
    espScaleSet(lbl_1_bss_1C, 20.0f, 15.0f);
    espDispOff(lbl_1_bss_1C);
    Hu3DLayerHookSet(15, fn_1_3DD8);
    fn_1_6640();
    fn_1_95A4();
    fn_1_CDD0();
    fn_1_D0B0();
    fn_1_D144();
    fn_1_B38();
    obj->objFunc = fn_1_4AA4;
}

void fn_1_4AA4(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        obj->objFunc = fn_1_4AC8;
    }
}

/* draws the 10 x 10 blocks of walls around the player */
void fn_1_4AC8(OMOBJ *obj)
{
    s32 stageNo = lbl_1_bss_7E6C.stageNo;
    M679_POINT view = lbl_1_bss_68B4[stageNo].view;
    s32 size = lbl_1_bss_68B4[stageNo].size;
    s32 i;
    if (lbl_1_bss_7E6C.player == NULL) {
        return;
    }
    if (lbl_1_data_C8 == 1) {
        for (i = 0; i < M679_WALL_MAX; i++) {
            Hu3DModelAttrSet(lbl_1_bss_66B0.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_64F4.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_6338.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_617C.mdlId[i], HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < M679_STAGE_MAX; i++) {
            Hu3DModelAttrSet(lbl_1_bss_68B4[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        fn_1_6568();
        Hu3DModelAttrSet(lbl_1_bss_60EC[0].mdlId, HU3D_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
    else {
        HuVecF pos;
        s32 x;
        s32 z;
        s32 ofsX;
        s32 ofsZ;
        s32 minX;
        s32 maxX;
        s32 minZ;
        s32 maxZ;
        s32 row;
        s32 col;
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
        x = pos.x / M679_BLOCK_SIZE;
        z = pos.z / M679_BLOCK_SIZE;
        if (view.x == x && view.z == z) {
            return;
        }
        ofsX = 0;
        ofsZ = 0;
        lbl_1_bss_68B4[stageNo].view.x = x;
        lbl_1_bss_68B4[stageNo].view.z = z;
        for (i = 0; i < M679_WALL_MAX; i++) {
            Hu3DModelAttrSet(lbl_1_bss_66B0.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_64F4.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_6338.mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_617C.mdlId[i], HU3D_ATTR_DISPOFF);
        }
        minX = x - 5;
        maxX = x + 5;
        if (minX < 0) {
            maxX = 10;
            minX = 0;
        }
        if (maxX > size) {
            minX = size - 10;
            maxX = 10;
        }
        ofsX = minX;
        minZ = z - 5;
        maxZ = z + 5;
        if (minZ < 0) {
            maxZ = 10;
            minZ = 0;
        }
        if (maxZ > size) {
            minZ = size - 10;
            maxZ = size;
        }
        ofsZ = minZ;
        for (row = 0; row < 10; row++) {
            for (col = 0; col < 10; col++) {
                s16 frontMdlId = -1;
                s16 sideMdlId = -1;
                M679_CELL cell = lbl_1_bss_68B4[stageNo].cell[ofsX + (col + (ofsZ + row) * M679_GRID_W)];
                switch (cell.wall[1]) {
                    case M679_WALL_NORMAL:
                        frontMdlId = lbl_1_bss_64F4.mdlId[col + row * 10];
                        break;
                    case M679_WALL_ALT:
                        frontMdlId = lbl_1_bss_617C.mdlId[col + row * 10];
                        break;
                    case M679_WALL_NONE:
                    case M679_WALL_OUTER:
                    default:
                        frontMdlId = -1;
                        break;
                }
                switch (cell.wall[3]) {
                    case M679_WALL_NORMAL:
                        sideMdlId = lbl_1_bss_66B0.mdlId[col + row * 10];
                        break;
                    case M679_WALL_ALT:
                        sideMdlId = lbl_1_bss_6338.mdlId[col + row * 10];
                        break;
                    case M679_WALL_NONE:
                    case M679_WALL_OUTER:
                    default:
                        sideMdlId = -1;
                        break;
                }
                if (frontMdlId != -1) {
                    Hu3DModelPosSet(frontMdlId, 150.0f + M679_BLOCK_SIZE * (ofsX + col), 0.0f,
                        M679_BLOCK_SIZE + M679_BLOCK_SIZE * (ofsZ + row));
                    Hu3DModelAttrReset(frontMdlId, HU3D_ATTR_DISPOFF);
                    if (ofsZ + row < lbl_1_bss_68B4[stageNo].goal.z) {
                        Hu3DModelLayerSet(frontMdlId, 4);
                    }
                    else {
                        Hu3DModelLayerSet(frontMdlId, 7);
                    }
                }
                if (sideMdlId != -1) {
                    Hu3DModelPosSet(sideMdlId, M679_BLOCK_SIZE + M679_BLOCK_SIZE * (ofsX + col), 0.0f,
                        150.0f + M679_BLOCK_SIZE * (ofsZ + row));
                    Hu3DModelAttrReset(sideMdlId, HU3D_ATTR_DISPOFF);
                }
            }
        }
    }
}

/* starts a floor */
void fn_1_50D4(s32 stageNo)
{
    s32 i;
    s32 size = lbl_1_bss_68B4[stageNo].size;
    s32 ofs = (M679_GRID_W - size) / 2;
    s32 last = ofs + (size - 1);
    lbl_1_bss_68B4[stageNo].view.x = -1;
    lbl_1_bss_68B4[stageNo].view.z = -1;
    for (i = 0; i < M679_STAGE_MAX; i++) {
        Hu3DModelAttrSet(lbl_1_bss_68B4[i].mdlId, HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(lbl_1_bss_68B4[stageNo].mdlId, HU3D_ATTR_DISPOFF);
    {
        HuVecF goalPos = { 0.0f, 0.0f, 0.0f };
        HuVecF startPos = { 0.0f, 0.0f, 0.0f };
        goalPos.x = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].goal.x;
        goalPos.z = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].goal.z;
        startPos.x = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].start.x;
        startPos.y = 0.0f;
        startPos.z = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].start.z;
        fn_1_64DC(&goalPos);
        if (stageNo == 4) {
            Hu3DModelPosSetV(lbl_1_bss_60EC[3].mdlId, &goalPos);
            Hu3DModelPosSetV(lbl_1_bss_60EC[0].mdlId, &goalPos);
            Hu3DModelAttrReset(lbl_1_bss_60EC[0].mdlId, HU3D_ATTR_DISPOFF);
        }
        for (i = 0; i < M679_STAGE_MAX; i++) {
            if (lbl_1_bss_7E6C.unk4C[i] != 0) {
                Hu3DModelAttrSet(lbl_1_bss_7D2C[i].mdlId, HU3D_ATTR_DISPOFF);
            }
        }
        OSReport("player pos ( %f, %f, %f) %d, %d \n", i, startPos.x, startPos.y, startPos.z);
        MgActorColMaskSet(lbl_1_bss_7E6C.player->actor, 1 << stageNo);
        MgPlayerSpawn(lbl_1_bss_7E6C.player, &startPos);
        MgPlayerPosSet(lbl_1_bss_7E6C.player, &startPos);
        fn_1_96F4(0, &startPos);
        lbl_1_bss_7E6C.unk62 = -1;
        lbl_1_bss_7E6C.unk64 = -1;
        Hu3DModelAttrReset(lbl_1_bss_7E6C.mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_E2, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_E2, HU3D_MOTATTR_PAUSE);
        Hu3DMotionTimeSet(lbl_1_bss_E2, 0.0f);
        Hu3DModelPosSetV(lbl_1_bss_7E6C.mdlId, &startPos);
        Hu3DModelPosSetV(lbl_1_bss_E2, &startPos);
        Hu3DModelPosSetV(lbl_1_bss_DE, &startPos);
        lbl_1_bss_7E6C.shadowTPLvl = 0.6f;
        Hu3DShadowTPLvlSet(0.6f);
    }
    {
        HuVecF npcPos = { 0.0f, 0.0f, 0.0f };
        npcPos.x = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].npc.x;
        npcPos.z = 150.0f + M679_BLOCK_SIZE * lbl_1_bss_68B4[stageNo].npc.z;
        Hu3DModelPosSetV(lbl_1_bss_7D2C[stageNo].mdlId, &npcPos);
        Hu3DModelAttrReset(lbl_1_bss_7D2C[stageNo].mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_7D2C[stageNo].unk14 = 1;
    }
    lbl_1_bss_14 = 0;
    lbl_1_bss_10 = 0;
    {
        /* this floor's second wall set */
        s16 wallNo[M679_STAGE_MAX] = { 1, 2, 3, 4, 5 };
        for (i = 0; i < M679_WALL_MAX; i++) {
            s16 *side = &lbl_1_bss_6338.mdlId[i];
            s16 *front = &lbl_1_bss_617C.mdlId[i];
            if (*side != -1) {
                Hu3DModelKill(*side);
            }
            if (*front != -1) {
                Hu3DModelKill(*front);
            }
        }
        memset(lbl_1_bss_617C.stack, -1, M679_WALL_MAX * sizeof(s16));
        memset(lbl_1_bss_617C.mdlId, -1, M679_WALL_MAX * sizeof(s16));
        memset(lbl_1_bss_6338.stack, -1, M679_WALL_MAX * sizeof(s16));
        memset(lbl_1_bss_6338.mdlId, -1, M679_WALL_MAX * sizeof(s16));
        for (i = 0; i < M679_WALL_MAX; i++) {
            s16 *side = &lbl_1_bss_6338.mdlId[i];
            s16 *front = &lbl_1_bss_617C.mdlId[i];
            *side = Hu3DModelLink(lbl_1_bss_6148[wallNo[stageNo]].sideMdlId);
            *front = Hu3DModelLink(lbl_1_bss_6148[wallNo[stageNo]].frontMdlId);
            Hu3DModelLayerSet(*side, 4);
            Hu3DModelLayerSet(*front, 4);
            Hu3DModelAttrSet(*side, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(*front, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(*side, HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(*front, HU3D_MOTATTR_PAUSE);
        }
        fn_1_694(&lbl_1_bss_6338);
        fn_1_694(&lbl_1_bss_617C);
    }
}

/* puts four walls around the block under pos (unused) */
void fn_1_5930(s32 no, HuVecF *pos)
{
    s32 stageNo = lbl_1_bss_7E6C.stageNo;
    s32 x = pos->x / M679_BLOCK_SIZE;
    s32 z = pos->z / M679_BLOCK_SIZE;
    if (lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W].wall[1] == M679_WALL_NORMAL) {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[1], 150.0f + M679_BLOCK_SIZE * x, 0.0f,
            M679_BLOCK_SIZE + M679_BLOCK_SIZE * z);
    }
    else {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[1], -200.0f, 0.0f, -200.0f);
    }
    if (lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W].wall[3] == M679_WALL_NORMAL) {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[3], M679_BLOCK_SIZE + M679_BLOCK_SIZE * x, 0.0f,
            150.0f + M679_BLOCK_SIZE * z);
    }
    else {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[3], -200.0f, 0.0f, -200.0f);
    }
    if (lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W].wall[0] == M679_WALL_NORMAL) {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[0], 150.0f + M679_BLOCK_SIZE * x, 0.0f,
            M679_BLOCK_SIZE * z);
    }
    else {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[0], -200.0f, 0.0f, -200.0f);
    }
    if (lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W].wall[2] == M679_WALL_NORMAL) {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[2], M679_BLOCK_SIZE * x, 0.0f,
            150.0f + M679_BLOCK_SIZE * z);
    }
    else {
        Hu3DModelPosSet(lbl_1_bss_6114[no].mdlId[2], -200.0f, 0.0f, -200.0f);
    }
}

/* keeps an actor out of its block's walls */
s32 fn_1_5DF0(MGACTOR *actor, HuVecF *pos)
{
    s32 x = pos->x / M679_BLOCK_SIZE;
    s32 z = pos->z / M679_BLOCK_SIZE;
    s32 stageNo = lbl_1_bss_7E6C.stageNo;
    s32 size = lbl_1_bss_68B4[stageNo].size;
    M679_CELL cell = lbl_1_bss_68B4[stageNo].cell[x + z * M679_GRID_W];
    s32 hitF = FALSE;
    if (cell.wall[1] == M679_WALL_NORMAL || cell.wall[1] == M679_WALL_ALT) {
        if (pos->z > M679_BLOCK_SIZE * (z + 1) - 125.0f) {
            pos->z = M679_BLOCK_SIZE * (z + 1) - 125.0f;
            actor->vel.z = 0.0f;
            hitF = TRUE;
        }
    }
    if (cell.wall[3] == M679_WALL_NORMAL || cell.wall[3] == M679_WALL_ALT) {
        if (pos->x > M679_BLOCK_SIZE * (x + 1) - 125.0f) {
            pos->x = M679_BLOCK_SIZE * (x + 1) - 125.0f;
            actor->vel.x = 0.0f;
            hitF = TRUE;
        }
    }
    if (cell.wall[0] == M679_WALL_NORMAL || cell.wall[0] == M679_WALL_ALT) {
        if (pos->z < 125.0f + M679_BLOCK_SIZE * z) {
            pos->z = 125.0f + M679_BLOCK_SIZE * z;
            actor->vel.z = 0.0f;
            hitF = TRUE;
        }
    }
    if (cell.wall[2] == M679_WALL_NORMAL || cell.wall[2] == M679_WALL_ALT) {
        if (pos->x < 125.0f + M679_BLOCK_SIZE * x) {
            pos->x = 125.0f + M679_BLOCK_SIZE * x;
            actor->vel.x = 0.0f;
            hitF = TRUE;
        }
    }
    return hitF;
}

/* the goal's models */
void fn_1_61E8(void)
{
    lbl_1_bss_6100[0].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x3B));
    lbl_1_bss_6100[1].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x3D));
    lbl_1_bss_6100[2].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x3F));
    lbl_1_bss_6100[4].mdlId = Hu3DModelCreateData(DATANUM(DATA_m679, 0x41));
    lbl_1_bss_6100[0].motId = Hu3DJointMotionData(lbl_1_bss_6100[0].mdlId, DATANUM(DATA_m679, 0x3C));
    lbl_1_bss_6100[1].motId = Hu3DJointMotionData(lbl_1_bss_6100[1].mdlId, DATANUM(DATA_m679, 0x3E));
    lbl_1_bss_6100[2].motId = Hu3DJointMotionData(lbl_1_bss_6100[2].mdlId, DATANUM(DATA_m679, 0x40));
    lbl_1_bss_6100[4].motId = Hu3DJointMotionData(lbl_1_bss_6100[4].mdlId, DATANUM(DATA_m679, 0x42));
    Hu3DMotionSet(lbl_1_bss_6100[0].mdlId, lbl_1_bss_6100[0].motId);
    Hu3DMotionSet(lbl_1_bss_6100[1].mdlId, lbl_1_bss_6100[1].motId);
    Hu3DMotionSet(lbl_1_bss_6100[2].mdlId, lbl_1_bss_6100[2].motId);
    Hu3DMotionSet(lbl_1_bss_6100[4].mdlId, lbl_1_bss_6100[4].motId);
    Hu3DModelAttrSet(lbl_1_bss_6100[0].mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_6100[1].mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_6100[4].mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(lbl_1_bss_6100[0].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_6100[1].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_6100[2].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_6100[4].mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(lbl_1_bss_6100[0].mdlId, 5);
    Hu3DModelLayerSet(lbl_1_bss_6100[1].mdlId, 5);
    Hu3DModelLayerSet(lbl_1_bss_6100[2].mdlId, 5);
    Hu3DModelLayerSet(lbl_1_bss_6100[4].mdlId, 5);
    Hu3DModelShadowSet(lbl_1_bss_6100[4].mdlId);
}

void fn_1_64DC(HuVecF *pos)
{
    Hu3DModelPosSetV(lbl_1_bss_6100[0].mdlId, pos);
    Hu3DModelPosSetV(lbl_1_bss_6100[1].mdlId, pos);
    Hu3DModelPosSetV(lbl_1_bss_6100[2].mdlId, pos);
    Hu3DModelPosSetV(lbl_1_bss_6100[4].mdlId, pos);
    fn_1_65D4();
    Hu3DModelHookReset(lbl_1_bss_6100[4].mdlId);
}

void fn_1_6568(void)
{
    Hu3DModelAttrSet(lbl_1_bss_6100[0].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_6100[1].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_6100[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_6100[4].mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_65D4(void)
{
    Hu3DModelAttrReset(lbl_1_bss_6100[0].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_6100[1].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_6100[2].mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_6100[4].mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_6640(void)
{
    OMOBJ *obj = omAddObjEx(fn_1_A0(), 400, 0, 0, 0, fn_1_6680);
}

/* the camera */
void fn_1_6680(OMOBJ *obj)
{
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 100.0f, 8000.0f, 1.2f);
    Hu3DCameraPosSet(HU3D_CAM0, 0.0f, 180.0f, 400.0f, 0.0f, 1.0f, 0.0f, 0.0f, 80.0f, 0.0f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    obj->objFunc = fn_1_67BC;
}

void fn_1_67BC(OMOBJ *obj)
{
    if (lbl_1_data_C8 == 0) {
        obj->objFunc = fn_1_67E0;
    }
}

void fn_1_67E0(OMOBJ *obj)
{
    s32 stageNo = lbl_1_bss_7E6C.stageNo;
    HuVecF pos;
    if (lbl_1_data_C8 == 1) {
        Hu3DCameraPosSet(HU3D_CAM0, 0.0f, 180.0f, 400.0f, 0.0f, 1.0f, 0.0f, 0.0f, 80.0f, 0.0f);
        obj->objFunc = NULL;
        return;
    }
    if (lbl_1_data_C4 == 1) {
        s32 size = lbl_1_bss_68B4[stageNo].size - 1;
        float minX = M679_BLOCK_SIZE;
        float maxX = M679_BLOCK_SIZE * size;
        float minZ = 0.0f;
        float maxZ = maxX;
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
        if (pos.x < minX) {
            pos.x = minX;
        }
        if (pos.x > maxX) {
            pos.x = maxX;
        }
        if (pos.z < minZ) {
            pos.z = minZ;
        }
        if (pos.z > maxZ) {
            pos.z = maxZ;
        }
        Hu3DCameraPosSet(HU3D_CAM0, pos.x, 1000.0f, 600.0f + pos.z, 0.0f, 1.0f, 0.0f, pos.x, 0.0f, pos.z);
    }
    else {
        s32 size = lbl_1_bss_68B4[stageNo].size - 2;
        float minX = 600.0f;
        float maxX = M679_BLOCK_SIZE * size;
        float minZ = M679_BLOCK_SIZE;
        float maxZ = M679_BLOCK_SIZE * (size + 1);
        MgActorPosGet(lbl_1_bss_7E6C.player->actor, &pos);
        if (pos.x < minX) {
            pos.x = minX;
        }
        if (pos.x > maxX) {
            pos.x = maxX;
        }
        if (pos.z < minZ) {
            pos.z = minZ;
        }
        if (pos.z > maxZ) {
            pos.z = maxZ;
        }
        Hu3DCameraPosSet(HU3D_CAM0, pos.x, 2900.0f, pos.z, 0.0f, 0.0f, -1.0f, pos.x, 0.0f, pos.z);
    }
}

/* @@PART2@@ */
/* @@END@@ */
