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
                else if (map[z * pitch + (x + 1)] == 0) {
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
        s32 j;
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
        for (j = 0; j < M679_WALL_MAX; j++) {
            Hu3DModelAttrSet(lbl_1_bss_66B0.mdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_64F4.mdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_6338.mdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_617C.mdlId[j], HU3D_ATTR_DISPOFF);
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
                M679_CELL cell = lbl_1_bss_68B4[stageNo].cell[ofsX + col + (ofsZ + row) * M679_GRID_W];
                switch (cell.wall[1]) {
                    case M679_WALL_NORMAL:
                        frontMdlId = lbl_1_bss_64F4.mdlId[col + row * 10];
                        break;
                    case M679_WALL_ALT:
                        frontMdlId = lbl_1_bss_617C.mdlId[col + row * 10];
                        break;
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
    s32 last = ofs + size - 1;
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
            if (lbl_1_bss_7E6C.getF[i] != 0) {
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
        lbl_1_bss_7D2C[stageNo].state = 1;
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

