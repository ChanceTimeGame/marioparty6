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

/* @@PART2@@ */
/* @@END@@ */
