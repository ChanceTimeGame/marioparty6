#include "REL/m678Dll/m678.h"
#include "game/hsfex.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
HSF_OBJECT *lbl_1_bss_E368[8][5];
M678_ITEM lbl_1_bss_70A8[2][102];
M678_ITEM *lbl_1_bss_6D78[2][102];
float lbl_1_bss_6D70[2];
float lbl_1_bss_6D68[2];
float lbl_1_bss_6D60[2];
float lbl_1_bss_6D58[2];
float lbl_1_bss_6A28[2][102];
float lbl_1_bss_66F8[2][102];
u32 lbl_1_bss_66F0[2];
s32 lbl_1_bss_66C0[2][6];
s32 lbl_1_bss_66A8[2][3];
s32 lbl_1_bss_6690[2][3];
s32 lbl_1_bss_5E90[2][2][128];
s32 lbl_1_bss_5E80[2][2];
s32 lbl_1_bss_5E70[2][2];
s32 lbl_1_bss_5BF0[2][80];
u32 lbl_1_bss_5BEC;
M678_FLASH lbl_1_bss_48CC[2][204];
M678_FLY lbl_1_bss_45FC[2][10];
M678_FLY lbl_1_bss_45D8;
M678_GROUP lbl_1_bss_2F88[2][102];
s32 lbl_1_bss_2F80[2];
M678_GROUP lbl_1_bss_2E0[2][2][102];
s32 lbl_1_bss_2D0[2][2];
MGSCORE *lbl_1_bss_2B4[7];
s16 lbl_1_bss_2A4[8];
M678_SE lbl_1_bss_174[38];
OMOBJ *lbl_1_bss_170;
OMOBJ *lbl_1_bss_16C;
OMOBJ *lbl_1_bss_15C[4];
OMOBJ *lbl_1_bss_158;
s32 lbl_1_bss_154;
OMOBJMAN *lbl_1_bss_150;
s16 lbl_1_bss_14C;
s32 lbl_1_bss_148;
s32 lbl_1_bss_144;
s32 lbl_1_bss_140;
s32 lbl_1_bss_138[2];
s32 lbl_1_bss_130[2];
s32 lbl_1_bss_12C;
s32 lbl_1_bss_128;
s32 lbl_1_bss_124;
s32 lbl_1_bss_120;
s32 lbl_1_bss_11C;
void *lbl_1_bss_7C[40];
float lbl_1_bss_74[2];
float lbl_1_bss_6C[2];
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_54[2];
s32 lbl_1_bss_40[5];
s32 lbl_1_bss_3C;
s32 lbl_1_bss_38;
s32 lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_20[2];
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
s32 lbl_1_bss_C[2];
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

unsigned int lbl_1_data_0[14] = {
    0x00900000, 0x00380000, 0x00C20000, 0x00F50000, 0x00EE0000, 0x00160000, 0x00E80000,
    0x00320000, 0x00D10000, 0x00B90000, 0x002C0000, 0x00B90000, 0x00B90000, 0x00B90000,
};
unsigned int lbl_1_data_38[4] = { 0x00930000, 0x00930024, 0x00930027, 0x00930028 };
u8 lbl_1_data_48[4] = { 0, 1, 1, 1 };
u8 lbl_1_data_4C[4] = { 8, 8, 8, 8 };
s32 lbl_1_data_50[4] = { 0 };
float lbl_1_data_60[2] = { 0.0f };
float lbl_1_data_68[2] = { 0.0f };
float lbl_1_data_70[2] = { -0.00390625f, 0.0f };
float lbl_1_data_78[2] = { 0.0f };
s32 lbl_1_data_80[2] = { 0 };
s32 lbl_1_data_88[2] = { 0 };
s32 lbl_1_data_90[2] = { 0 };
s32 lbl_1_data_98[2] = { 0 };
s32 lbl_1_data_A0[2] = { 0 };
s32 lbl_1_data_A8[2] = { 0 };
s32 lbl_1_data_B0[2] = { 0 };
s32 lbl_1_data_B8[2] = { 0 };
s32 lbl_1_data_C0[2] = { 0 };
s32 lbl_1_data_C8[2] = { 0 };
s32 lbl_1_data_D0[2] = { 0 };
s32 lbl_1_data_D8[2] = { 0 };
s32 lbl_1_data_E0[2] = { 0 };
s32 lbl_1_data_E8[2] = { 0 };
s32 lbl_1_data_F0[2] = { 0 };
s32 lbl_1_data_F8[2] = { 0 };
s32 lbl_1_data_100[2] = { 0 };
s32 lbl_1_data_108[2] = { 0 };
s32 lbl_1_data_110[2] = { 0 };
s32 lbl_1_data_118[2] = { 0 };
s32 lbl_1_data_120[2] = { 0 };
s32 lbl_1_data_128[2] = { 0 };
s32 lbl_1_data_130[2] = { 90, 90 };
s32 lbl_1_data_138[2][6] = { 0 };
s32 lbl_1_data_168[2][6] = { 0 };
float lbl_1_data_198 = 1.0f;
s32 lbl_1_data_19C[2] = { 0 };
s32 lbl_1_data_1A4[2] = { 0 };
s8 lbl_1_data_1AC[2][6] = { 0 };
s32 lbl_1_data_1B8[2][3] = { 0 };
u32 lbl_1_data_1D0[2] = { 0 };
s32 lbl_1_data_1D8[2] = { 0 };
s32 lbl_1_data_1E0[2] = { 0 };
s16 lbl_1_data_1E8 = -1;
s32 lbl_1_data_1EC = -1;
s32 lbl_1_data_1F0 = -1;
s32 lbl_1_data_1F4 = -1;
s32 lbl_1_data_1F8 = 1;
MGSEQ_PARAM lbl_1_data_1FC = {
    0,
    0,
    fn_1_12EB4,
    fn_1_106B8,
    fn_1_106BC,
    fn_1_106C0,
    fn_1_106C4,
    fn_1_106C8,
    fn_1_106CC,
    fn_1_106D0,
    fn_1_1300C,
};
HuVecF lbl_1_data_224 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_230 = { 0.2f, -1.0f, -0.5f };
HuVecF lbl_1_data_23C = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_248 = { 255, 255, 255, 255 };
GXColor lbl_1_data_24C = { 255, 255, 255, 255 };
GXColor lbl_1_data_250 = { 128, 128, 255, 255 };
float lbl_1_data_254 = 1.5f;
float lbl_1_data_258 = 0.75f;

const s32 lbl_1_rodata_10[29] = {
    0,
    10, 20, 30, 40, 50, 60, 70, 80, 90,
    100, 200, 300, 400, 500, 600, 700, 800, 900,
    1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000,
};

float fn_1_0(float x, float y)
{
    return sqrtf(x * x + y * y);
}

void fn_1_134(float *x, float *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

void fn_1_2DC(s32 *x, s32 *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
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

void fn_1_5CC(void)
{
    Center.y += 20.0 * ((HuPadTrigL[0] - HuPadTrigR[0]) / 128.0);
    CZoom += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0 && CZoom > 25.0f));
}

void fn_1_70C(float *x, float *y, float *z)
{
    HuVecF src;
    HuVecF dst;

    src.x = *x;
    src.y = *y;
    src.z = *z;
    Hu3D3Dto2D(&src, 1, &dst);
    *x = dst.x;
    *y = dst.y;
    *z = dst.z;
}

/* Computer player: finds the groups of a field (mode 0), or tries the group groupNo in every
   column and returns the points of the best one (mode 1) */
s32 fn_1_78C(s32 no, M678_ITEM *(*outField)[30], s32 mode, s32 groupNo, s32 *outMove)
{
    M678_ITEM *field[6][30] = { NULL };
    M678_ITEM *baseField[6][30] = { NULL };
    M678_ITEM *top[6] = { NULL };
    M678_ITEM *unk80C[6][30] = { NULL };
    s32 unk104[6] = { 0 };
    s32 unkEC[6] = { 0 };
    s32 unk1AC[102][4] = { 0 };
    M678_ITEM *moved[30];
    s32 baseRow[6];
    s32 row[6];
    s32 move;
    s32 minX;
    s32 maxX;
    s32 best;
    s32 bestMove;
    s32 score;
    s32 single;
    M678_WORK *work;
    s32 i;
    s32 x;
    s32 y;
    M678_ITEM *itemP;
    M678_ITEM *searchP;
    M678_ITEM *item1;
    M678_ITEM *item2;
    M678_GROUP *group1;
    M678_GROUP *group2;
    M678_GROUP *groupP;
    M678_ITEM *columnP;

    minX = 0;
    maxX = 0;
    best = -50000;
    bestMove = -100;
    single = 0;
    work = lbl_1_bss_15C[no]->data;
    lbl_1_bss_2D0[no][mode] = 0;
    while (mode == 1 && lbl_1_bss_2E0[no][0][groupNo].parent) {
        groupNo = lbl_1_bss_2E0[no][0][groupNo].parent->no;
    }
    if (mode == 1) {
        itemP = lbl_1_bss_2E0[no][0][groupNo].first;
        if (itemP->type == 2 || itemP->type == 6 || itemP->type == 7) {
            return -200000;
        }
        minX = 6;
        maxX = -1;
        while (itemP) {
            minX = (minX > itemP->x) ? itemP->x : minX;
            maxX = (maxX < itemP->x) ? itemP->x : maxX;
            itemP = itemP->comNext[0];
        }
    }
    for (i = 0; i < 102; i++) {
        M678_ITEM *blockP = &lbl_1_bss_70A8[no][i];
        M678_ITEM *downP;

        searchP = NULL;
        downP = NULL;
        blockP->comGroup[mode] = NULL;
        blockP->comPrev[mode] = blockP->comNext[mode] = NULL;
        if (mode == 1) {
            if (blockP->type && !top[(s32)(0.5f + blockP->x)]) {
                M678_ITEM *topP;

                for (topP = &lbl_1_bss_70A8[no][i]; topP; topP = topP->down) {
                    top[(s32)(0.5f + blockP->x)] = topP;
                }
            }
        } else {
            blockP->up = blockP->down = NULL;
            if (blockP->type && blockP->state != 5 && blockP->unk34 <= 0) {
                float blockY = (blockP->state == 6) ? blockP->velY - 1000.0f : blockP->y;

                for (searchP = top[(s32)blockP->x]; searchP; searchP = searchP->up) {
                    if (!(searchP->y > blockY)) {
                        break;
                    }
                    downP = searchP;
                }
                blockP->up = searchP;
                if (searchP) {
                    searchP->down = blockP;
                }
                blockP->down = downP;
                if (downP) {
                    downP->up = blockP;
                }
                if (!downP) {
                    top[(s32)blockP->x] = blockP;
                }
            }
        }
    }
    single = 1;
    for (i = 0; i < 6; i++) {
        s32 num = 0;
        s32 found = 0;

        columnP = top[i];
        baseRow[i] = 29;
        while (baseRow[i] > 0 && columnP) {
            if (mode == 1 && columnP->comGroup[0] && columnP->comGroup[0]->no == groupNo) {
                moved[num] = columnP;
                num += (num < 30);
                columnP = columnP->up;
                found = 1;
            } else {
                field[i][baseRow[i]] = columnP;
                baseRow[i] -= (baseRow[i] > 0);
                if (found) {
                    single = 0;
                }
                columnP = columnP->up;
            }
        }
    }
    if (mode == 1) {
        memcpy(baseField, field, sizeof(field));
    }
    {
        s32 fixed = (mode == 0) ? 0 : (lbl_1_bss_2E0[no][0][groupNo].first->type == 4);

        for (move = 0; move < ((mode == 0) ? 1 : (fixed ? 1 : 6 - (maxX - minX))); move++) {
            if (mode == 1) {
                for (i = 0; i < 102; i++) {
                    M678_ITEM *clearP = &lbl_1_bss_70A8[no][i];

                    lbl_1_bss_2D0[no][mode] = 0;
                    clearP->comGroup[mode] = NULL;
                    clearP->comPrev[mode] = clearP->comNext[mode] = NULL;
                }
            }
            if (mode == 1) {
                M678_ITEM *moveP = lbl_1_bss_2E0[no][0][groupNo].first;

                memcpy(field, baseField, sizeof(field));
                memcpy(row, baseRow, sizeof(row));
                if (!fixed) {
                    while (moveP) {
                        s32 column = 0.5f + moveP->x;

                        column = move + (column - minX);
                        field[column][row[column]] = moveP;
                        row[column] -= (row[column] > 0);
                        moveP = moveP->comNext[0];
                    }
                    if (single && move == minX) {
                        continue;
                    }
                }
            }
            for (x = 0; x < 6; x++) {
                for (y = -15; y < 15; y++) {
                    if (field[x][y + 15]) {
                        if (!field[x][y + 15]->comGroup[mode] && (mode != 0 || y != 14)) {
                            M678_GROUP *newP = &lbl_1_bss_2E0[no][mode][lbl_1_bss_2D0[no][mode]];
                            M678_ITEM *firstP = field[x][y + 15];

                            newP->parent = NULL;
                            newP->num = 1;
                            newP->first = firstP;
                            newP->last = firstP;
                            lbl_1_bss_2D0[no][mode] += (lbl_1_bss_2D0[no][mode] < 102);
                            firstP->comPrev[mode] = firstP->comNext[mode] = NULL;
                            firstP->comGroup[mode] = newP;
                        }
                        for (i = 0; i < 2; i++) {
                            s32 ofsX[2] = { 1, 0 };
                            s32 ofsY[2] = { 0, 1 };

                            if (lbl_1_bss_2D0[no][mode] < 102 && x + ofsX[i] >= 0 && x + ofsX[i] < 6 && y + ofsY[i] >= -15 && y + ofsY[i] < 15
                                && field[x + ofsX[i]][y + ofsY[i] + 15]) {
                                item1 = field[x][y + 15];
                                item2 = field[x + ofsX[i]][y + ofsY[i] + 15];
                                if (item1->color && item2->color && item1->color == item2->color && (mode == 1 || (item1->type == 1 && item2->type == 1))
                                    && (!item1->comGroup[mode] || !item2->comGroup[mode] || item1->comGroup[mode] != item2->comGroup[mode])) {
                                    group1 = item1->comGroup[mode];
                                    group2 = item2->comGroup[mode];
                                    while (group1 && group1->parent) {
                                        group1 = group1->parent;
                                    }
                                    while (group2 && group2->parent) {
                                        group2 = group2->parent;
                                    }
                                    groupP = (!group1 && !group2) ? NULL : (!group1 ? group2 : group1);
                                    if (group1 && group2 && group1 != group2) {
                                        group2->parent = group1;
                                        group1->last->comNext[mode] = group2->first;
                                        group2->first->comPrev[mode] = group1->last;
                                        group1->last = group2->last;
                                        group1->num += group2->num;
                                        group2->num = 0;
                                    } else if (!groupP) {
                                        if (mode == 1) {
                                            groupP = &lbl_1_bss_2E0[no][mode][lbl_1_bss_2D0[no][mode]];
                                            groupP->parent = NULL;
                                            groupP->num = 2;
                                            groupP->first = item1;
                                            groupP->last = item2;
                                            lbl_1_bss_2D0[no][mode] += (lbl_1_bss_2D0[no][mode] < 102);
                                            item1->comNext[mode] = item2;
                                            item2->comPrev[mode] = item1;
                                            item2->comGroup[mode] = groupP;
                                            item1->comGroup[mode] = groupP;
                                        }
                                    } else if (groupP == group1) {
                                        group1->num++;
                                        group1->last->comNext[mode] = item2;
                                        item2->comPrev[mode] = group1->last;
                                        item2->comGroup[mode] = group1;
                                        group1->last = item2;
                                    } else if (groupP == group2) {
                                        group2->num++;
                                        group2->last->comNext[mode] = item1;
                                        item1->comPrev[mode] = group2->last;
                                        item1->comGroup[mode] = group2;
                                        group2->last = item1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (mode == 1) {
                score = 0;
                for (i = 0; i < lbl_1_bss_2D0[no][1]; i++) {
                    M678_GROUP *scoreP = &lbl_1_bss_2E0[no][1][i];
                    M678_ITEM *firstP;
                    s32 chain = 0;

                    if (!scoreP->parent) {
                        firstP = scoreP->first;
                        score += (scoreP->num >= 5) ? scoreP->num * 20 + 150 + chain * 150 : ((scoreP->num <= 1) ? 0 : scoreP->num * 20 + chain * 5);
                    }
                }
                {
                    s32 groupScore = score;

                    for (i = 0; i < 6; i++) {
                        s32 height = 29 - row[i];

                        score += (height >= -4 && height <= 6) ? 300
                            : (height < 4)                     ? 300 - (4 - height) * 5
                            : (height > 11)                    ? -1500 - (height - 11) * 500
                            : (height > 10)                    ? -1000
                            : (height > 9)                     ? -300
                            : (height > 6)                     ? 300 - (height - 6) * 10
                                                               : 0;
                    }
                }
                if (lbl_1_bss_2E0[no][0][groupNo].first && lbl_1_bss_2E0[no][0][groupNo].first->type == 4) {
                    M678_ITEM *starP = lbl_1_bss_2E0[no][0][groupNo].first;

                    score += 10.0 - fabs(work->x - starP->x) - fabs(work->y - starP->y);
                }
                if (best < score) {
                    bestMove = -minX + move;
                    best = score;
                }
            }
        }
    }
    if (outField) {
        memcpy(outField, field, sizeof(field));
    }
    if (outMove) {
        *outMove = bestMove;
    }
    return best;
}

/* Players: stick and buttons (or the computer), the cursor, and the blocks it holds */
void fn_1_1BC8(OMOBJ *obj)
{
    M678_ITEM *joinItem[102];
    s32 joinDir[102];
    M678_WORK *works[4];
    s32 l;
    M678_WORK *work;
    float stkX;
    float stkY;
    s32 hold;
    s32 raise;
    s32 holdDown;
    s32 raiseDown;
    s32 btnX;
    s32 btnY;
    s32 unk138;
    s32 playerNo;
    M678_WORK *workP;
    s32 no;
    s32 i;
    s32 j;
    s32 num;

    work = obj->data;
    stkX = 0.0f;
    stkY = 0.0f;
    hold = 0;
    raise = 0;
    holdDown = 0;
    raiseDown = 0;
    btnX = 0;
    btnY = 0;
    unk138 = 0;
    playerNo = work->no;
    if (work->no == 0) {
        lbl_1_bss_154 = MgSeqModeGet();
        lbl_1_bss_C[0] = MgSeqFrameNoGet();
        for (i = 0; i < lbl_1_bss_8; i++) {
            works[i] = lbl_1_bss_15C[i]->data;
        }
        for (no = 0; no < lbl_1_bss_8; no++) {
            s32 columnNum;
            s32 rowNum;
            float moveX;
            float moveY;

            workP = works[no];
            columnNum = 6;
            rowNum = 15;
            stkX = 0.0f;
            stkY = 0.0f;
            hold = 0;
            raise = 0;
            holdDown = 0;
            raiseDown = 0;
            btnX = 0;
            btnY = 0;
            unk138 = 0;
            if ((lbl_1_bss_0 == 2 || lbl_1_bss_0 == 5) && lbl_1_data_F0[no] > 0) {
                if (workP->padNo != -1) {
                    float len;

                    stkX = HuPadStkXf[workP->padNo];
                    stkY = -HuPadStkYf[workP->padNo];
                    len = sqrtf(stkX * stkX + stkY * stkY);
                    if (len < 0.75f) {
                        if (fabs(stkX) < fabs(stkY)) {
                            stkX = 0.0f;
                        } else {
                            stkY = 0.0f;
                        }
                    }
                    stkX = (stkX < -0.2f) ? -1 : ((stkX > 0.2f) ? 1 : 0);
                    stkY = (stkY < -0.2f) ? -1 : ((stkY > 0.2f) ? 1 : 0);
                    if (stkX == 0.0f && stkY == 0.0f) {
                        stkX = ((HuPadBtn[workP->padNo] & PAD_BUTTON_RIGHT) ? 1 : 0) - ((HuPadBtn[workP->padNo] & PAD_BUTTON_LEFT) ? 1 : 0);
                        stkY = ((HuPadBtn[workP->padNo] & PAD_BUTTON_DOWN) ? 1 : 0) - ((HuPadBtn[workP->padNo] & PAD_BUTTON_UP) ? 1 : 0);
                    }
                    hold = HuPadBtn[workP->padNo] & PAD_BUTTON_A;
                    raise = HuPadBtn[workP->padNo] & PAD_BUTTON_B;
                    holdDown = HuPadBtnDown[workP->padNo] & PAD_BUTTON_A;
                    raiseDown = HuPadBtnDown[workP->padNo] & PAD_BUTTON_B;
                    btnX = (HuPadBtnDown[workP->padNo] & (PAD_BUTTON_A | PAD_BUTTON_X)) | (HuPadSubStkXf[workP->padNo] < -0.5f || HuPadSubStkXf[workP->padNo] > 0.5f);
                    btnY = (HuPadBtnDown[workP->padNo] & (PAD_BUTTON_B | PAD_BUTTON_Y)) | (HuPadSubStkYf[workP->padNo] < -0.5f || HuPadSubStkYf[workP->padNo] > 0.5f);
                } else if (workP->padNo == -1) {
                    s32 unkFF8[4] = { 20, 20, 10, 0 };
                    s32 waitFew[4] = { 90, 60, 40, 10 };
                    s32 wait[4] = { 90, 60, 50, 20 };
                    s32 holdWait[4] = { 30, 20, 16, 13 };
                    s32 dropWait[4] = { 30, 15, 10, 10 };
                    s32 bestNo;
                    s32 score;
                    s32 bestScore;
                    s32 bestMove;
                    s32 comMove;

                    switch (workP->comMode) {
                        case 0:
                            workP->comTime++;
                            for (i = 0, j = 0; i < 102; i++) {
                                j += (lbl_1_bss_70A8[no][i].type && lbl_1_bss_70A8[no][i].unk34 == 0);
                            }
                            if (j < 24) {
                                raise = 1;
                            } else if ((lbl_1_data_C0[no] == 0 && workP->comTime >= waitFew[workP->dif]) || workP->comTime >= wait[workP->dif]) {
                                fn_1_78C(no, NULL, 0, -1, NULL);
                                workP->comMode = 1;
                                workP->comTime = 0;
                            }
                            break;
                        case 1:
                            bestNo = -1;
                            bestScore = -100000;
                            comMove = -1;
                            for (i = 0; i < lbl_1_bss_2D0[no][0]; i++) {
                                if (!lbl_1_bss_2E0[no][0][i].parent && lbl_1_bss_2E0[no][0][i].first->unk34 <= 0
                                    && (lbl_1_bss_2E0[no][0][i].first->type == 1 || lbl_1_bss_2E0[no][0][i].first->type == 4)) {
                                    score = fn_1_78C(no, NULL, 1, i, &comMove);
                                    if (score + rand8() % 2 > bestScore) {
                                        bestNo = i;
                                        bestScore = score;
                                        bestMove = comMove;
                                    }
                                }
                            }
                            if (bestNo != -1) {
                                s32 minDist = 1000;
                                M678_ITEM *comItem;

                                workP->comMode = 2;
                                workP->comTime = 0;
                                workP->comMove = bestMove;
                                for (comItem = lbl_1_bss_2E0[no][0][bestNo].first; comItem; comItem = comItem->comNext[0]) {
                                    s32 distX = fabs(comItem->x - workP->x);
                                    s32 distY = fabs(comItem->y - workP->y);
                                    s32 dist = ((distX == 0) ? 0 : distX + 1) + ((distY == 0) ? 0 : distY + 1);

                                    if (dist < minDist && comItem->y < 14.0f) {
                                        workP->comItem = comItem;
                                        minDist = dist;
                                    }
                                }
                            } else {
                                workP->comMode = 0;
                                workP->comTime = 0;
                            }
                            break;
                        case 2:
                            if (workP->comItem->type == 0 || workP->comItem->unk34 > 0 || (workP->comItem->type != 1 && workP->comItem->type != 4)
                                || workP->comItem->y >= 14.0f || workP->comItem->x < 0.0f || workP->comItem->x >= 6.0f) {
                                workP->comMode = 0;
                                workP->comTime = 0;
                            } else if (workP->comItem->state == 0) {
                                workP->comTime++;
                                stkX = (s32)(workP->comItem->x - workP->x);
                                stkY = (s32)(workP->comItem->y - workP->y);
                                stkX = (stkX < 0.0f) ? -1.0f : ((stkX > 0.0f) ? 1.0f : stkX);
                                stkY = (stkY < 0.0f) ? -1.0f : ((stkY > 0.0f) ? 1.0f : stkY);
                                if (stkX == 0.0f && stkY == 0.0f && workP->comItem->state == 0) {
                                    holdDown = hold = 1;
                                    workP->comMode = 3;
                                    workP->comTime = 0;
                                    workP->comX = -1;
                                }
                            }
                            break;
                        case 3:
                            workP->comTime++;
                            if (lbl_1_data_A8[no] == 0) {
                                workP->comMode = 2;
                                workP->comTime = 100;
                            } else {
                                hold = 1;
                                if (workP->comTime >= holdWait[workP->dif]) {
                                    if (workP->comX == -1) {
                                        workP->comX = workP->x + workP->comMove;
                                    }
                                    stkX = (s32)(workP->comX - workP->x);
                                    stkX = (stkX < 0.0f) ? -1.0f : ((stkX > 0.0f) ? 1.0f : stkX);
                                    if ((workP->x + lbl_1_bss_6D70[no] <= 0.0f && stkX < 0.0f) || (workP->x + lbl_1_bss_6D68[no] <= 6.0f && stkX > 0.0f) || stkX == 0.0f) {
                                        workP->comMode = 4;
                                        workP->comTime = 0;
                                    }
                                }
                            }
                            break;
                        case 4:
                            workP->comTime++;
                            if (lbl_1_data_A8[no] == 0) {
                                workP->comMode = 2;
                                workP->comTime = 100;
                            } else if (workP->comTime < dropWait[workP->dif]) {
                                hold = 1;
                            } else {
                                workP->comMode = 0;
                                workP->comTime = 0;
                            }
                            break;
                    }
                }
            }
            if (raise && lbl_1_data_80[no] == 0 && !lbl_1_bss_66F0[no]) {
                lbl_1_data_80[no] = 2;
                lbl_1_data_88[no] = 0;
                if (lbl_1_data_88[no] == 0 && lbl_1_data_90[no] > 1 && lbl_1_bss_174[no + 30].num < 3) {
                    lbl_1_bss_174[no + 30].num++;
                }
            }
            if ((workP->state == 3 || workP->state == 4) && workP->time <= 15) {
                stkX = stkY = hold = holdDown = 0;
            }
            moveX = (stkX <= -0.5f && workP->x > 0.0f) ? -1 : ((stkX >= 0.5f && workP->x < columnNum - 1) ? 1 : 0);
            moveY = (stkY <= -0.5f && workP->y > 0.0f) ? -1 : ((stkY >= 0.5f && workP->y < rowNum - 1) ? 1 : 0);
            workP->moveTime = (workP->moveX == moveX && workP->moveY == moveY) ? workP->moveTime + 1 : ((moveX != 0.0f || moveY != 0.0f) ? 1 : 0);
            workP->moveX = moveX;
            workP->moveY = moveY;
            if (workP->moveTime == 1 || (workP->moveTime >= 10 && workP->moveTime % 3 == 0)) {
                workP->x += moveX;
                workP->y += moveY;
            }
            workP->x = (s32)(0.5f + workP->x);
            workP->x = (workP->x < 0.0f) ? 0.0f : ((workP->x > 5.0f) ? 5.0f : workP->x);
            workP->y = (s32)(0.5f + workP->y);
            workP->y = (workP->y < 0.0f) ? 0.0f : ((workP->y > 13.0f) ? 13.0f : workP->y);
            if ((workP->x != workP->oldX || workP->y != workP->oldY) && lbl_1_bss_154 > 2 && lbl_1_bss_174[no].num < 3) {
                lbl_1_bss_174[no].num++;
            }
            {
                s32 timeMax[5] = { 255, 30, 30, 15, 15 };

                workP->time += (workP->time < timeMax[workP->state]);
                if (workP->time >= timeMax[workP->state] && workP->state != 0 && workP->state != 1) {
                    workP->state = 0;
                    workP->time = 0;
                }
            }
            if (lbl_1_data_A8[no] > 0) {
                workP->x = (workP->x + lbl_1_bss_6D70[no] < 0.0f) ? -lbl_1_bss_6D70[no] : workP->x;
                workP->y = (workP->y + lbl_1_bss_6D60[no] < 0.0f) ? -lbl_1_bss_6D60[no] : workP->y;
                workP->x = (workP->x + lbl_1_bss_6D68[no] > 6.0f) ? 6.0f - lbl_1_bss_6D68[no] : workP->x;
                workP->y = (workP->y + lbl_1_bss_6D58[no] > 15.0f) ? 15.0f - lbl_1_bss_6D58[no] : workP->y;
                for (i = 0; i < lbl_1_data_A8[no]; i++) {
                    M678_ITEM *heldP = lbl_1_bss_6D78[no][i];

                    heldP->x += workP->x - workP->oldX;
                    heldP->y += workP->y - workP->oldY;
                }
            }
            if (hold && lbl_1_data_A8[no] == 0 && workP->state != 3 && workP->state != 4) {
                M678_ITEM *holdP = NULL;

                num = 0;
                for (i = 0; i < 102; i++) {
                    M678_ITEM *itemP = &lbl_1_bss_70A8[no][i];

                    if (itemP->type && itemP->type == 1 && itemP->color && itemP->state == 0 && itemP->unk14 > 0 && itemP->unk34 == 0 && itemP->unk18 == 0
                        && itemP->x == workP->x && itemP->y == workP->y && itemP->velY == 0.0f) {
                        itemP->unk80 = 1;
                        joinItem[0] = holdP = itemP;
                        joinDir[0] = 0;
                        num = 1;
                        itemP->state = 5;
                        itemP->unk18 = 0;
                        lbl_1_bss_6D78[no][lbl_1_data_A8[no]] = itemP;
                        lbl_1_data_A8[no]++;
                        break;
                    }
                    if (holdDown && itemP->type && itemP->type == 4 && itemP->x == workP->x && itemP->y - 0.4f <= workP->y && workP->y <= 0.4f + itemP->y) {
                        workP->state = 3;
                        workP->time = 0;
                        workP->power = 1.0f;
                        holdP = NULL;
                        if (lbl_1_bss_174[no + 2].num < 3) {
                            lbl_1_bss_174[no + 2].num++;
                        }
                        break;
                    }
                }
                if (holdP) {
                    M678_GROUP *groupP;
                    M678_ITEM *nextP;
                    M678_ITEM *joinP;
                    s32 found;
                    s32 k;
                    s32 dir;

                    for (groupP = holdP->group; groupP && groupP->parent; groupP = groupP->parent) {
                    }
                    if (groupP) {
                        for (nextP = groupP->first; nextP; nextP = nextP->next) {
                            if (nextP != holdP && nextP->type && nextP->type == 1 && nextP->color == holdP->color && nextP->state == 0 && nextP->unk14 > 0
                                && nextP->unk34 == 0 && nextP->unk18 == 0 && nextP->y - (s32)(1000.0f + nextP->y) == holdP->y - (s32)(1000.0f + holdP->y)
                                && nextP->velY == holdP->velY) {
                                joinItem[num] = nextP;
                                joinDir[num] = 0;
                                nextP->unk80 = 0;
                                num++;
                            }
                        }
                        do {
                            found = 0;
                            for (k = 0; k < num; k++) {
                                nextP = joinItem[k];
                                if (nextP->unk80 && (joinDir[k] & 15) == 0) {
                                    for (dir = 0; dir < 4; dir++) {
                                        s32 ofsX[4] = { -1, 0, 1, 0 };
                                        s32 ofsY[4] = { 0, -1, 0, 1 };

                                        if (((1 << dir) & joinDir[k]) == 0) {
                                            joinDir[k] |= 1 << dir;
                                            for (l = 0; l < num; l++) {
                                                joinP = joinItem[l];
                                                if (joinP->unk80 == 0 && joinP->x == nextP->x + ofsX[dir] && joinP->y == nextP->y + ofsY[dir]) {
                                                    joinP->unk80 = 1;
                                                    joinP->state = 5;
                                                    joinP->unk18 = 0;
                                                    lbl_1_bss_6D78[no][lbl_1_data_A8[no]] = joinP;
                                                    lbl_1_data_A8[no]++;
                                                    found = 1;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } while (found);
                    }
                    lbl_1_bss_6D70[no] = lbl_1_bss_6D60[no] = 65536.0f;
                    lbl_1_bss_6D68[no] = lbl_1_bss_6D58[no] = -65536.0f;
                    for (j = 0; j < lbl_1_data_A8[no]; j++) {
                        M678_ITEM *heldP = lbl_1_bss_6D78[no][j];

                        lbl_1_bss_6D70[no] = (heldP->x - workP->x < lbl_1_bss_6D70[no]) ? heldP->x - workP->x : lbl_1_bss_6D70[no];
                        lbl_1_bss_6D60[no] = (heldP->y - workP->y < lbl_1_bss_6D60[no]) ? heldP->y - workP->y : lbl_1_bss_6D60[no];
                        lbl_1_bss_6D68[no] = (1.0f + heldP->x - workP->x > lbl_1_bss_6D68[no]) ? 1.0f + heldP->x - workP->x : lbl_1_bss_6D68[no];
                        lbl_1_bss_6D58[no] = (1.0f + heldP->y - workP->y > lbl_1_bss_6D58[no]) ? 1.0f + heldP->y - workP->y : lbl_1_bss_6D58[no];
                        lbl_1_bss_6A28[no][j] = heldP->x - workP->x;
                        lbl_1_bss_66F8[no][j] = heldP->y - workP->y;
                    }
                    workP->state = 1;
                    workP->time = 0;
                    if (lbl_1_bss_174[no + 2].num < 3) {
                        lbl_1_bss_174[no + 2].num++;
                    }
                }
            } else if (workP->state == 3 || workP->state == 4) {
                if (workP->time == 7) {
                    M678_ITEM *starP = NULL;

                    for (i = 0; i < 102; i++) {
                        M678_ITEM *itemP = &lbl_1_bss_70A8[no][i];

                        if (itemP->type && itemP->type == 4 && itemP->x == workP->x && 0.4f + itemP->y >= workP->y && workP->y >= itemP->y - 0.4f) {
                            if (!starP || fabs(itemP->y - workP->y) < fabs(starP->y - workP->y)) {
                                starP = itemP;
                            }
                        }
                    }
                    if (starP) {
                        starP->unk34 = lbl_1_data_130[no];
                        if (lbl_1_bss_174[no + 28].num < 3) {
                            lbl_1_bss_174[no + 28].num++;
                        }
                    }
                }
            } else if (lbl_1_data_A8[no] > 0 && hold == 0) {
                float speed[6];
                float floorY[6] = { 0.0f };
                s32 fallNum[6] = { 0 };

                for (i = 0; i < 6; i++) {
                    speed[i] = -65536.0f;
                    floorY[i] = 15.0f;
                }
                for (j = 0; j < 3; j++) {
                    for (i = 0; i < 102; i++) {
                        if (lbl_1_bss_70A8[no][i].type) {
                            if (j == 0 && lbl_1_bss_70A8[no][i].state == 6) {
                                fallNum[(s32)lbl_1_bss_70A8[no][i].x]++;
                            }
                            if ((s32)lbl_1_bss_70A8[no][i].x >= 0 && (s32)lbl_1_bss_70A8[no][i].x < 6) {
                                if (j == 0 && (lbl_1_bss_70A8[no][i].state == 0 || lbl_1_bss_70A8[no][i].state == 4)) {
                                    floorY[(s32)lbl_1_bss_70A8[no][i].x] = (floorY[(s32)lbl_1_bss_70A8[no][i].x] < lbl_1_bss_70A8[no][i].y) ? floorY[(s32)lbl_1_bss_70A8[no][i].x] : lbl_1_bss_70A8[no][i].y;
                                } else if (j == 1 && lbl_1_bss_70A8[no][i].state == 3) {
                                    s32 column = lbl_1_bss_70A8[no][i].x;
                                    float t = -speed[column] / ((lbl_1_bss_70A8[no][i].state == 6) ? 0.03125f : 0.015625f);
                                    float y = lbl_1_bss_70A8[no][i].y + t * ((lbl_1_bss_70A8[no][i].velY + lbl_1_bss_70A8[no][i].velY + (t - 1.0f) * ((lbl_1_bss_70A8[no][i].state == 6) ? 0.03125f : 0.015625f)) / 2.0f);

                                    if (j == 1) {
                                        floorY[column] = (y < floorY[column] - 1.0f) ? y : floorY[column] - 1.0f;
                                    } else {
                                        floorY[column] -= 1.0f;
                                    }
                                } else if (j == 2 && (lbl_1_bss_70A8[no][i].state == 6 || (fallNum[(s32)lbl_1_bss_70A8[no][i].x] > 0 && lbl_1_bss_70A8[no][i].state == 5))) {
                                    floorY[(s32)lbl_1_bss_70A8[no][i].x] -= 1.0f;
                                }
                            }
                        }
                    }
                    if (j != 1) {
                        for (i = 0; i < lbl_1_data_A8[no]; i++) {
                            s32 unkE8 = 0;
                            s32 column = lbl_1_bss_6D78[no][i]->x;
                            float dist = lbl_1_bss_6D78[no][i]->y - (floorY[column] - 1.0f - ((j == 0) ? 0.125f : 0.125f));

                            dist = (dist < 0.0f) ? 0.0f : dist;
                            speed[column] = (dist > speed[column]) ? dist : speed[column];
                        }
                    }
                    if (j != 1) {
                        for (i = 0; i < 6; i++) {
                            speed[i] = -1.0f * ((sqrtf(0.0009765625f + 4.0f * (2.0f * (0.03125f * speed[i]))) - 0.03125f) / 2.0f) - 0.03125f;
                        }
                    }
                }
                workP->power = 0.0f;
                if (lbl_1_bss_174[no + 4].num < 3) {
                    lbl_1_bss_174[no + 4].num++;
                }
                for (i = 0; i < lbl_1_data_A8[no]; i++) {
                    float power = 0.0f;
                    M678_ITEM *heldP = lbl_1_bss_6D78[no][i];

                    heldP->state = 6;
                    heldP->x = (s32)(0.5f + heldP->x);
                    heldP->y = heldP->y;
                    heldP->velY = speed[(s32)heldP->x];
                    heldP->unk2C = floorY[(s32)heldP->x];
                    heldP->unk40 = lbl_1_data_B0[no];
                    power = (speed[(s32)heldP->x] > -0.075f) ? 0.0f : speed[(s32)heldP->x] / -1.0f;
                    workP->power = (workP->power < power) ? power : workP->power;
                }
                workP->state = (workP->power == 0.0f) ? 0 : 2;
                workP->time = 0;
                lbl_1_data_B0[no]++;
                lbl_1_data_B0[no] %= 0x10000;
                lbl_1_data_A8[no] = 0;
            }
            workP->oldX = workP->x;
            workP->oldY = workP->y;
        }
    }
}

float fn_1_4DEC(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

#define M678_SE_PUSH(no) \
    if (lbl_1_bss_174[no].num < 3) { \
        lbl_1_bss_174[no].num++; \
    }

void fn_1_4FB0(OMOBJ *obj)
{
    s32 i;
    s32 j;
    s32 k;
    s32 no;
    M678_WORK *work[4];

    for (i = 0; i < lbl_1_bss_8; i++) {
        work[i] = (M678_WORK *)lbl_1_bss_15C[i]->data;
}
    lbl_1_bss_154 = MgSeqModeGet();
    lbl_1_bss_C[0] = MgSeqFrameNoGet();
    lbl_1_bss_14++;
    lbl_1_bss_14 %= 0xF0000000;
    lbl_1_bss_28 += (lbl_1_bss_28 < 0xFFFF);
    {
        s32 vanishF[2] = { 0 };
        s32 fallF[2] = { 0 };
        s32 starNum[2] = { 0 };
        s32 levelTbl[16] = { 0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600, 650, 700, 2147483647 };
        s32 vanishNum = 0;
        s32 level = -1;

        for (i = 0; i < lbl_1_bss_8; i++) {
            vanishNum += lbl_1_data_108[i] / 4;
        }
        vanishNum /= lbl_1_bss_8;
        do {
            level++;
        } while (levelTbl[level + 1] < vanishNum * 8);
        for (no = 0; no < lbl_1_bss_8; no++) {
            M678_ITEM *field[6][30] = { 0 };
            M678_ITEM *top[6] = { 0 };
            M678_ITEM *column[6][30] = { 0 };
            s32 columnNum[6] = { 0 };
            M678_ITEM *chainTop[6] = { 0 };
            M678_ITEM *near[102][4] = { 0 };
            s32 unused1 = 0;
            float lastX;
            float lastY;
            s32 shift;

            lbl_1_bss_2F80[no] = 0;
            starNum[no] = lbl_1_data_E8[no];
            lbl_1_data_128[no] += (lbl_1_data_128[no] < 0xFFFF && lbl_1_bss_0 != 5);
            shift = 0;
            switch (lbl_1_data_80[no]) {
                case 0: {
                    s32 riseTbl[100] = {
                        350, 300, 300, 250, 250, 250, 225, 225, 225, 200,
                        200, 200, 150, 150, 150, 225, 175, 150, 145, 140,
                        140, 135, 135, 130, 130, 125, 120, 115, 110, 105,
                        100, 100, 100, 95, 90, 85, 80, 80, 80, 80,
                        80, 75, 75, 70, 70, 70, 65, 60, 55, 50,
                        55, 60, 65, 70, 75, 80, 80, 80, 80, 80,
                        35, 30, 25, 25, 25, 25, 25, 25, 25, 25,
                        70, 65, 60, 55, 60, 44, 55, 36, 44, 30,
                        35, 30, 25, 25, 25, 25, 25, 25, 25, 25,
                        70, 65, 60, 55, 60, 44, 55, 36, 44, 30,
                    };

                    lbl_1_data_90[no] += lbl_1_data_90[no] < 255;
                    if (lbl_1_data_88[no] == 0) {
                        if (lbl_1_bss_8 == 1) {
                            lbl_1_data_98[no] = riseTbl[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];
                        } else {
                            s32 riseTbl2[16] = { 300, 250, 225, 200, 150, 150, 125, 112, 100, 75, 75, 75, 75, 75, 75, 75 };

                            lbl_1_data_98[no] = riseTbl2[level];
                        }
                        lbl_1_data_88[no] = 1;
                    } else if (lbl_1_bss_0 == 2 && !lbl_1_bss_66F0[no]) {
                        if (lbl_1_bss_66A8[no][1] > 0) {
                            lbl_1_data_A0[no] = lbl_1_data_88[no];
                            lbl_1_data_88[no] = lbl_1_data_98[no];
                        } else if (lbl_1_bss_8 == 1 && ((lbl_1_data_C8[no] >= 70 && lbl_1_data_C8[no] < 80) || lbl_1_data_C8[no] >= 90 && lbl_1_data_C8[no] < 100)) {
                            lbl_1_data_88[no]++;
                        } else {
                            lbl_1_data_88[no] += (lbl_1_data_B8[no] != 0) ? 0 : 1;
                        }
                    }
                    lbl_1_data_60[no] = (lbl_1_data_88[no] > lbl_1_data_98[no] - 30) ? (float)(lbl_1_data_88[no] - lbl_1_data_98[no]) / 30.0f / 48.0f * (float)((lbl_1_data_88[no] % 2 != 0) ? 1 : -1) : 0.0f;
                    lbl_1_data_68[no] = 0.0f;
                    if (lbl_1_data_88[no] >= lbl_1_data_98[no]) {
                        if (lbl_1_bss_8 == 1 && ((lbl_1_data_C8[no] >= 70 && lbl_1_data_C8[no] < 80) || lbl_1_data_C8[no] >= 90 && lbl_1_data_C8[no] < 100)) {
                            lbl_1_data_80[no] = 2;
                        } else {
                            lbl_1_data_80[no] = 1;
                        }
                        lbl_1_data_88[no] = 0;
                    }
                    break;
                }
                case 1:
                lbl_1_data_90[no] = 0;
                shift = (lbl_1_data_88[no] == 0) ? -1 : 0;
                lbl_1_data_88[no]++;
                lbl_1_data_60[no] = 0.0f;
                lbl_1_data_68[no] = (lbl_1_data_88[no] <= 4) ? (float)((lbl_1_data_88[no] == 1) ? 0 : 1) - (float)lbl_1_data_88[no] / 4.0f : (float)(10 - lbl_1_data_88[no]) / 6.0f / 16.0f * (float)((lbl_1_data_88[no] % 2 != 0) ? 1 : -1);
                if (lbl_1_data_88[no] >= 10) {
                    lbl_1_data_80[no] = 0;
                    lbl_1_data_88[no] = lbl_1_data_A0[no];
                    lbl_1_data_A0[no] = 0;
                }
                break;
                case 2:
                lbl_1_data_90[no] = 0;
                shift = (lbl_1_data_88[no] == 0) ? -1 : 0;
                lbl_1_data_88[no]++;
                lbl_1_data_60[no] = 0.0f;
                lbl_1_data_68[no] = (float)((lbl_1_data_88[no] == 1) ? 0 : 1) - (float)lbl_1_data_88[no] / 16.0f;
                if (lbl_1_data_88[no] >= 16) {
                    lbl_1_data_80[no] = 0;
                    lbl_1_data_88[no] = 0;
                    lbl_1_data_A0[no] = 0;
                }
                break;
            }
            if (shift >= 1 || shift <= -1) {
                s32 colorNum[6][5] = { 0 };
                s32 blockNum[6] = { 0 };
                M678_ITEM *topItem[6] = { 0 };
                M678_ITEM *lowItem[6] = { 0 };
                float dir = (float)((shift >= 1) ? -1 : 1);
                s32 unused2 = -1;

                lbl_1_data_68[no] += dir;
                work[no]->y -= dir;
                work[no]->oldY -= dir;
                for (i = 0; i < 102; i++) {
                    M678_ITEM *shiftItem = &lbl_1_bss_70A8[no][i];

                    if (shiftItem->type != 0) {
                        if (shiftItem->state != 5 && (!topItem[(s32)shiftItem->x] || topItem[(s32)shiftItem->x]->y > shiftItem->y)) {
                            topItem[(s32)shiftItem->x] = shiftItem;
                        }
                        if (shiftItem->state != 5 && (!lowItem[(s32)shiftItem->x] || lowItem[(s32)shiftItem->x]->y < shiftItem->y)) {
                            lowItem[(s32)shiftItem->x] = shiftItem;
                        }
                        if (shiftItem->state != 5 && shiftItem->type != 0 && shiftItem->color != 0) {
                            colorNum[(s32)shiftItem->x][shiftItem->color - 1]++;
                            blockNum[(s32)shiftItem->x]++;
                        }
                        shiftItem->y -= dir;
                        shiftItem->unk3C -= dir;
                    }
                }
                {
                    s32 colorMaxTbl[100] = {
                        4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
                        4, 4, 4, 4, 4, 5, 5, 5, 5, 5,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                        4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
                        4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                        5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
                    };
                    M678_ITEM *rowItem[6];
                    s32 colorMax;

                    if (lbl_1_bss_8 == 1) {
                        colorMax = colorMaxTbl[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];
                    } else {
                        colorMax = 4;
                    }
                    for (i = 0, j = 0; i < 102 && j < 6; i++) {
                        if (lbl_1_bss_70A8[no][i].type == 0) {
                            M678_ITEM *newItem = &lbl_1_bss_70A8[no][i];
                            s32 weight[5] = { 0 };
                            s32 weightSum = 0;
                            s32 pick = rand8();

                            for (k = 0; k < colorMax; k++) {
                                weight[k] = ((topItem[j] && k + 1 == topItem[j]->color) || (lowItem[j] && k + 1 == lowItem[j]->color)) ? 1 : ((blockNum[j] == 0) ? 1 : (s32)(1.0f + 100.0f * (1.0f - (float)colorNum[j][k] / (float)blockNum[j])));
                                weightSum += weight[k];
                            }
                            k = rand8() % colorMax;
                            while (1) {
                                k %= colorMax;
                                pick -= weight[k];
                                if (pick <= 0) {
                                    break;
                                }
                                k++;
                            }
                            newItem->type = 1;
                            newItem->color = k + 1;
                            newItem->x = (float)j;
                            newItem->y = 15.0f;
                            newItem->velY = 0.0f;
                            newItem->unk10 = -1;
                            newItem->state = 0;
                            newItem->unk14 = 0;
                            newItem->unk34 = 0;
                            newItem->unk18 = 0;
                            newItem->unk38 = 0;
                            newItem->unk3C = newItem->y;
                            newItem->unk40 = -1;
                            newItem->unk84 = 1;
                            newItem->unk8C = 1.0f;
                            rowItem[j] = newItem;
                            j++;
                        }
                    }
                    if (j == 6) {
                        for (i = 0; i < 5; i++) {
                            s32 pickNo;
                            s32 color = -1;
                            s32 run = 0;
                            s32 runColor = -1;
                            s32 runMax = 0;
                            s32 retry;

                            for (pickNo = 0; pickNo < 6; pickNo++) {
                                if (rowItem[pickNo]->color != 0 && color == rowItem[pickNo]->color) {
                                    run++;
                                    if (run >= runMax) {
                                        runColor = color;
                                        runMax = run;
                                    }
                                } else {
                                    color = rowItem[pickNo]->color;
                                    run = 1;
                                }
                            }
                            if (runMax < 4) {
                                break;
                            }
                            retry = 0;
                            do {
                                pickNo = (s32)(6.0f * ((float)rand8() / 256.0f));
                                retry++;
                            } while (retry < 1024 && runColor != rowItem[pickNo]->color);
                            retry = 0;
                            do {
                                color = (s32)(1.0f + (float)colorMax * ((float)rand8() / 256.0f));
                                retry++;
                            } while (retry < 1024 && (runColor == color || rowItem[pickNo]->unk44 && color == rowItem[pickNo]->unk44->color || rowItem[pickNo]->unk44 && rowItem[pickNo]->unk44->unk44 && color == rowItem[pickNo]->unk44->unk44->color));
                            rowItem[pickNo]->color = color;
                        }
                    }
                    if (j == 6) {
                        lbl_1_data_110[no] -= lbl_1_data_110[no] > 0;
                    }
                    if (lbl_1_bss_66A8[no][1] > 0) {
                        s32 markRetry = 0;

                        for (i = 0; i < j; i++) {
                            rowItem[i]->type = 4;
                            rowItem[i]->color = 0;
                        }
                        for (i = 0; i < j && i < lbl_1_bss_5E90[no][0][lbl_1_bss_5E80[no][0]] && markRetry < 1024; i++) {
                            s32 markNo = rand8() % j;

                            if (rowItem[markNo]->type == 4) {
                                rowItem[markNo]->type = 5;
                            } else {
                                i--;
                                markRetry++;
                            }
                        }
                        lbl_1_bss_5E80[no][0]++;
                        lbl_1_bss_5E80[no][0] %= 128;
                        lbl_1_bss_66A8[no][1]--;
                        lbl_1_bss_6690[no][1] = 0;
                        M678_SE_PUSH(no + 24);
                    } else if (lbl_1_bss_8 == 1 && j == 6) {
                        s32 starTbl[100] = {
                            1, 1, 1, 1, 1, 1, 1, 2, 2, 2,
                            2, 3, 3, 3, 3, 1, 1, 2, 2, 2,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                            2, 2, 2, 2, 2, 1, 1, 1, 1, 1,
                            1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                        };

                        for (i = 0; i < starTbl[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])] && lbl_1_data_E8[no] > 0; i++) {
                            if (lbl_1_data_C8[no] >= 60) {
                                j = (i == 0) ? 0 : 5;
                            } else if (lbl_1_data_C8[no] >= 45) {
                                j = i;
                            } else {
                                k = 0;
                                do {
                                    j = (s32)(6.0f * ((float)rand8() / 256.0f));
                                    k++;
                                } while (rowItem[j]->type != 1 && k < 384);
                                if (k >= 384) {
                                    continue;
                                }
                            }
                            rowItem[j]->type = 2;
                            lbl_1_data_E8[no]--;
                        }
                        if (lbl_1_data_118[no] == 0 && lbl_1_data_120[no] == 0 && lbl_1_bss_0 != 5 && lbl_1_bss_45D8.state == 0) {
                            lbl_1_data_120[no] = 1;
                            lbl_1_data_118[no] += 60;
                            lbl_1_data_128[no] = 0;
                            for (i = 0; i < 128; i++) {
                                j = rand8() % 6;
                                if (rowItem[j]->type == 1) {
                                    rowItem[j]->type = 3;
                                    break;
                                }
                            }
                            if (i == 128) {
                                lbl_1_data_110[no]++;
                            } else {
                                lbl_1_data_110[no] = 9 + rand8() % 3;
                            }
                        }
                    } else if (lbl_1_bss_8 >= 2 && j == 6) {
                        s32 attackTbl[16] = { 16, 12, 9, 7, 6, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4 };

                        lbl_1_data_100[no] -= 6;
                        while (lbl_1_data_100[no] < 0) {
                            i = 0;
                            do {
                                j = (s32)(6.0f * ((float)rand8() / 256.0f));
                                i++;
                            } while (rowItem[j]->type != 1 && i < 384);
                            rowItem[j]->type = (rand8() % 3 != 0) ? 7 : 6;
                            lbl_1_data_100[no] += (s32)((float)attackTbl[level] + (0.5f + ((float)attackTbl[level] * ((float)rand8() / 256.0f) - (float)attackTbl[level] / 2.0f)));
                        }
                    }
                }
            }
            if (lbl_1_bss_8 == 1 && lbl_1_bss_0 == 2) {
                s32 dropTbl[100] = {
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 20, 19, 18, 17, 16, 15, 14, 13, 12,
                    20, 20, 19, 19, 18, 18, 17, 17, 16, 16,
                    0, 20, 19, 18, 17, 16, 15, 14, 13, 12,
                    20, 20, 19, 19, 18, 18, 17, 17, 16, 16,
                };
                s32 dropTime = dropTbl[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];

                if (dropTime > 0) {
                    dropTime *= 15;
                    if (lbl_1_bss_4 % dropTime == 0) {
                        lbl_1_bss_66A8[no][2]++;
                    }
                }
            }
            if (lbl_1_data_80[no] == 0 && lbl_1_bss_66A8[no][2] > 0 && lbl_1_data_B8[no] == 0 && lbl_1_bss_0 == 2 && !lbl_1_bss_66F0[no]) {
                float space[6];

                for (i = 0; i < 6; i++) {
                    space[i] = 13.875f;
                }
                for (i = 0; i < 102; i++) {
                    if (lbl_1_bss_70A8[no][i].type != 0 && lbl_1_bss_70A8[no][i].state != 5) {
                        space[(s32)(0.5f + lbl_1_bss_70A8[no][i].x)] -= 1.0f;
                    }
                }
                {
                    M678_ITEM *dropItem[6];
                    s32 usedF[6] = { 0 };
                    s32 dropCol[3] = { 0 };
                    s32 dropRetry = 0;

                    for (i = 0; i < 3; i++) {
                        do {
                            j = (s32)(6.0f * ((float)rand8() / 256.0f));
                        } while (usedF[j] != 0 || lbl_1_data_1AC[no][j] != 0);
                        usedF[j] = lbl_1_data_1AC[no][j] = 1;
                        dropCol[i] = j;
                        for (j = 0; j < 6; j++) {
                            if (lbl_1_data_1AC[no][j] == 0) {
                                break;
                            }
                        }
                        if (j == 6) {
                            for (j = 0; j < 6; j++) {
                                lbl_1_data_1AC[no][j] = 0;
                            }
                        }
                    }
                    for (i = 0, j = 0; i < 102 && j < 3; i++) {
                        if (lbl_1_bss_70A8[no][i].type == 0) {
                            M678_ITEM *dropP = &lbl_1_bss_70A8[no][i];

                            dropP->type = 4;
                            dropP->color = 0;
                            dropP->x = (float)dropCol[j];
                            dropP->y = 16.0f;
                            dropP->velY = -1.0f * ((sqrtf(0.0009765625f + 4.0f * (2.0f * (0.03125f * (4.0f + (dropP->y - space[dropCol[j]]))))) - 0.03125f) / 2.0f) - 0.03125f;
                            dropP->unk10 = -1;
                            dropP->state = 6;
                            dropP->unk14 = 0;
                            dropP->unk34 = 0;
                            dropP->unk18 = 0;
                            dropP->unk38 = 0;
                            dropP->unk3C = dropP->y;
                            dropP->unk40 = -1;
                            dropP->unk84 = 1;
                            dropP->unk8C = 1.0f;
                            dropItem[j] = dropP;
                            j++;
                        }
                    }
                    for (i = 0; i < j && i < lbl_1_bss_5E90[no][1][lbl_1_bss_5E80[no][1]] && dropRetry < 1024; i++) {
                        s32 dropNo = rand8() % j;

                        if (dropItem[dropNo]->type == 4) {
                            dropItem[dropNo]->type = 5;
                        } else {
                            i--;
                            dropRetry++;
                        }
                    }
                }
                lbl_1_bss_66A8[no][2]--;
                lbl_1_bss_6690[no][2] = 0;
                lbl_1_bss_5E80[no][1]++;
                lbl_1_bss_5E80[no][1] %= 128;
            }
            lbl_1_bss_6690[no][1]++;
            lbl_1_bss_6690[no][2]++;
            for (i = 0; i < 102; i++) {
                M678_ITEM *item = &lbl_1_bss_70A8[no][i];
                M678_ITEM *below = 0;
                M678_ITEM *above = 0;

                item->group = 0;
                item->prev = item->next = 0;
                item->unk44 = item->unk48 = 0;
                if (item->type != 0) {
                    item->unk14 += item->unk14 < 0xFFFF;
                    if (item->state != 5 && item->state != 6) {
                        for (below = top[(s32)item->x]; below; below = below->unk44) {
                            if (!(below->y > item->y)) {
                                break;
                            }
                            above = below;
                        }
                        item->unk44 = below;
                        if (below) {
                            below->unk48 = item;
                        }
                        item->unk48 = above;
                        if (above) {
                            above->unk44 = item;
                        }
                        if (!above) {
                            top[(s32)item->x] = chainTop[(s32)item->x] = item;
                        }
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *copyItem = &lbl_1_bss_70A8[no][i];

                if (copyItem->type != 0) {
                    copyItem->unk50 = copyItem->unk48;
                    copyItem->unk4C = copyItem->unk44;
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *thrown = &lbl_1_bss_70A8[no][i];
                M678_ITEM *thrownBelow = 0;
                M678_ITEM *thrownAbove = 0;

                if (thrown->type != 0 && thrown->state == 6) {
                    for (thrownBelow = chainTop[(s32)thrown->x]; thrownBelow; thrownBelow = thrownBelow->unk4C) {
                        if (!(thrownBelow->y > thrown->y)) {
                            break;
                        }
                        thrownAbove = thrownBelow;
                    }
                    thrown->unk4C = thrownBelow;
                    if (thrownBelow) {
                        thrownBelow->unk50 = thrown;
                    }
                    thrown->unk50 = thrownAbove;
                    if (thrownAbove) {
                        thrownAbove->unk4C = thrown;
                    }
                    if (!thrownAbove) {
                        chainTop[(s32)thrown->x] = thrown;
                    }
                }
            }
            for (i = 0; i < 6; i++) {
                M678_ITEM *lowest;

                for (lowest = chainTop[i]; lowest && lowest->unk4C; lowest = lowest->unk4C) {
                }
                chainTop[i] = lowest;
            }
            for (i = 0; i < 6; i++) {
                M678_ITEM *columnItem;

                for (columnItem = top[i]; columnItem; columnItem = columnItem->unk44) {
                    if (columnItem->state != 2 && columnItem->state != 5 && columnItem->state != 6) {
                        if (columnNum[i] >= -15 || columnNum[i] < 15) {
                            column[i][columnNum[i] + 15] = columnItem;
                        }
                        columnNum[i]++;
                    }
                }
            }
            lbl_1_data_C0[no] = 0;
            lbl_1_data_B8[no] = 0;
            for (i = 0; i < 102; i++) {
                s32 fieldX;
                s32 fieldY;
                M678_ITEM *fieldItem = &lbl_1_bss_70A8[no][i];

                if (fieldItem->type != 0 && (fieldItem->state == 0 || fieldItem->state == 1) && (fieldItem->state != 5 && fieldItem->state != 6 && fieldItem->y == (float)(s32)fieldItem->y)) {
                    fieldX = (s32)fieldItem->x;
                    fieldY = (s32)(15.0f + fieldItem->y) - 15;

                    if (fieldX >= 0 && fieldX < 6 && fieldY >= -15 && fieldY < 15) {
                        field[fieldX][fieldY + 15] = fieldItem;
                    }
                }
            }
            for (j = 0; j < 102; j++) {
                M678_ITEM *itemA = &lbl_1_bss_70A8[no][j];

                if (itemA->type != 0 && itemA->state != 5 && itemA->state != 6) {
                    for (i = 0; i < 2; i++) {
                        M678_ITEM *itemB = 0;

                        if (i == 0) {
                            if (itemA->unk44 && itemA->unk44->type != 0 && itemA->unk44->y == itemA->y - 1.0f && itemA->unk44->velY >= itemA->velY) {
                                itemB = itemA->unk44;
                            }
                        } else if (itemA->x < 5.0f) {
                            for (itemB = top[(s32)itemA->x + 1]; itemB; itemB = itemB->unk44) {
                                if (itemA != itemB && 1.0f + itemA->x == itemB->x && itemA->y == itemB->y && itemA->velY == itemB->velY) {
                                    break;
                                }
                            }
                        }
                        if (itemB && itemB->type != 0 && itemB->state != 5 && itemB->state != 6) {
                            if (i == 0) {
                                near[itemA->no][0] = itemB;
                                near[itemB->no][2] = itemA;
                            } else {
                                near[itemA->no][1] = itemB;
                                near[itemB->no][3] = itemA;
                            }
                            if (itemA->color != 0 && itemB->color != 0 && itemA->color == itemB->color && (!itemA->group || !itemB->group || itemA->group != itemB->group)) {
                                M678_GROUP *groupA = itemA->group;
                                M678_GROUP *groupB = itemB->group;
                                M678_GROUP *group;

                                while (groupA && groupA->parent) {
                                    groupA = groupA->parent;
                                }
                                while (groupB && groupB->parent) {
                                    groupB = groupB->parent;
                                }
                                group = (!groupA && !groupB) ? 0 : (!groupA ? groupB : groupA);
                                if (groupA && groupB && groupA != groupB) {
                                    groupB->parent = groupA;
                                    groupA->last->next = groupB->first;
                                    groupB->first->prev = groupA->last;
                                    groupA->last = groupB->last;
                                    groupA->num += groupB->num;
                                    groupA->unk0C = (groupA->unk0C > groupB->unk0C) ? groupA->unk0C : groupB->unk0C;
                                    groupA->unk10 = (groupA->unk10 < groupB->unk10) ? groupA->unk10 : groupB->unk10;
                                } else if (!group) {
                                    group = &lbl_1_bss_2F88[no][lbl_1_bss_2F80[no]];
                                    group->parent = 0;
                                    group->num = 2;
                                    group->first = itemA;
                                    group->last = itemB;
                                    group->unk0C = (itemA->unk18 > itemB->unk18) ? itemA->unk18 : itemB->unk18;
                                    group->unk10 = 0;
                                    lbl_1_bss_2F80[no] += lbl_1_bss_2F80[no] < 102;
                                    itemA->next = itemB;
                                    itemB->prev = itemA;
                                    itemA->group = itemB->group = group;
                                    group->unk0C = (itemA->unk18 > group->unk0C) ? itemA->unk18 : ((itemB->unk18 > group->unk0C) ? itemB->unk18 : group->unk0C);
                                } else if (group == groupA) {
                                    M678_ITEM *findB;

                                    for (findB = groupA->first; findB && findB != itemB; findB = findB->next) {
                                    }
                                    if (findB != itemB) {
                                        groupA->num++;
                                        groupA->unk0C = (itemB->unk18 > groupA->unk0C) ? itemB->unk18 : groupA->unk0C;
                                        groupA->last->next = itemB;
                                        itemB->prev = groupA->last;
                                        itemB->group = groupA;
                                        groupA->last = itemB;
                                    }
                                } else if (group == groupB) {
                                    M678_ITEM *findA;

                                    for (findA = groupB->first; findA && findA != itemA; findA = findA->next) {
                                    }
                                    if (findA != itemA) {
                                        groupB->num++;
                                        groupB->unk0C = (groupB->unk0C > itemA->unk18) ? groupB->unk0C : itemA->unk18;
                                        groupB->last->next = itemA;
                                        itemA->prev = groupB->last;
                                        itemA->group = groupB;
                                        groupB->last = itemA;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            {
                s32 flyTime = 25;

                for (i = 0; i < lbl_1_bss_2F80[no]; i++) {
                    M678_GROUP *vanish = &lbl_1_bss_2F88[no][i];
                    s32 newNum = 0;

                    if (!vanish->parent && vanish->num >= 5) {
                        M678_ITEM *member = vanish->first;
                        s32 timeMin = 0xFFFF;
                        s32 timeMax = 0;
                        s32 seF[5] = { 0 };
                        s32 seTbl[5] = { 6, 8, 12, 20, 18 };

                        while (member) {
                            if (member->unk84 == 1) {
                                if (lbl_1_bss_8 == 1 && member->type == 2) {
                                    lbl_1_data_D0[no]--;
                                    for (j = 0; j < 20; j++) {
                                        if (lbl_1_bss_45FC[0][j].state == 0) {
                                            float dist;
                                            float distX;
                                            float distY;

                                            lbl_1_bss_45FC[0][j].state = 1;
                                            lbl_1_bss_45FC[0][j].time = 0;
                                            lbl_1_bss_45FC[0][j].pos.x = lbl_1_bss_45FC[0][j].base.x = member->x;
                                            lbl_1_bss_45FC[0][j].pos.y = lbl_1_bss_45FC[0][j].base.y = member->y + lbl_1_data_68[no];
                                            lbl_1_bss_45FC[0][j].pos.z = lbl_1_bss_45FC[0][j].base.z = 0.0f;
                                            distX = lbl_1_bss_45FC[0][j].pos.x - 8.3f;
                                            distY = lbl_1_bss_45FC[0][j].pos.y - 12.75f;
                                            dist = sqrtf(distX * distX + distY * distY);
                                            lbl_1_bss_45FC[0][j].timeMax = flyTime;
                                            flyTime += (flyTime < 32) ? 3 : 2;
                                            break;
                                        }
                                    }
                                }
                                if (lbl_1_bss_8 == 1 && member->type == 3) {
                                    lbl_1_data_1D8[no] = 0;
                                    lbl_1_bss_45D8.state = 1;
                                    lbl_1_bss_45D8.time = 0;
                                    lbl_1_bss_45D8.pos.x = lbl_1_bss_45D8.base.x = member->x;
                                    lbl_1_bss_45D8.pos.y = lbl_1_bss_45D8.base.y = member->y + lbl_1_data_68[no];
                                    lbl_1_bss_45D8.pos.z = lbl_1_bss_45D8.base.z = 0.0f;
                                    lbl_1_data_128[no] = 0xFFFF;
                                }
                                lbl_1_data_118[no] -= lbl_1_data_118[no] > 0;
                                seF[0] = 1;
                                switch (member->type) {
                                    case 2:
                                    seF[1] = 1;
                                    break;
                                    case 3:
                                    seF[2] = 1;
                                    break;
                                    case 6:
                                    seF[3] = 1;
                                    break;
                                    case 7:
                                    seF[4] = 1;
                                    break;
                                }
                                member->unk84 = 0;
                            }
                            if (member->unk34 == 0) {
                                lastX = member->x;
                                lastY = member->y;

                                newNum++;
                            }
                            timeMax = (member->unk34 > timeMax) ? member->unk34 : timeMax;
                            if (member->unk34 == 0) {
                                work[no]->unk5C = 1;
                                seF[0] = 1;
                            }
                            member->unk34 = (member->unk34 == 0) ? 1 : member->unk34;
                            timeMin = (timeMin > member->unk34) ? member->unk34 : timeMin;
                            member = member->next;
                        }
                        if (seF[0] != 0) {
                            M678_SE_PUSH(no + 6);
                        }
                        if (seF[1] != 0) {
                            M678_SE_PUSH(seTbl[1] + no);
                        }
                        if (seF[2] != 0) {
                            M678_SE_PUSH(seTbl[2] + no);
                        }
                        if (seF[3] != 0) {
                            M678_SE_PUSH(seTbl[3] + no);
                        }
                        if (seF[4] != 0) {
                            M678_SE_PUSH(seTbl[4] + no);
                        }
                        member = vanish->first;
                        vanish->unk0C += (timeMax == 0) ? 1 : 0;
                        vanish->unk10 = timeMin;
                        while (member) {
                            member->unk34 = timeMin;
                            member->unk18 = vanish->unk0C;
                            if (timeMin == 1) {
                                for (j = 0; j < 4; j++) {
                                    if (near[member->no][j] && (near[member->no][j]->type == 4 || near[member->no][j]->type == 5) && near[member->no][j]->unk34 == 0) {
                                        near[member->no][j]->unk34 = lbl_1_data_130[no];
                                        M678_SE_PUSH(no + 26);
                                    }
                                }
                            }
                            member = member->next;
                        }
                        vanishF[no] = 1;
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *timeItem = &lbl_1_bss_70A8[no][i];

                if (timeItem->type != 0 && timeItem->unk18 > 0) {
                    lbl_1_data_B8[no] = 1;
                }
                if (timeItem->type != 0 && timeItem->unk34 > 0) {
                    timeItem->unk34++;
                    lbl_1_data_C0[no] = 1;
                }
            }
            if (lbl_1_bss_8 >= 2) {
                for (i = 0; i < lbl_1_bss_2F80[no]; i++) {
                    M678_GROUP *attackGroup = &lbl_1_bss_2F88[no][i];

                    if (!attackGroup->parent && attackGroup->unk10 >= lbl_1_data_130[no] - 1) {
                        M678_ITEM *attackItem;

                        for (attackItem = attackGroup->first; attackItem; attackItem = attackItem->next) {
                            if (attackItem->type >= 6 && attackItem->type <= 7) {
                                s32 target = (no + ((rand8() % 2 != 0) ? -1 : 1) + lbl_1_bss_8) % lbl_1_bss_8;
                                s32 kind = attackItem->type - 6;

                                if ((lbl_1_bss_5E70[target][kind] + 1) % 128 != lbl_1_bss_5E80[target][kind]) {
                                    lbl_1_bss_66A8[target][kind + 1]++;
                                    lbl_1_bss_5E90[target][kind][lbl_1_bss_5E70[target][kind]] = 0;
                                    lbl_1_bss_5E70[target][kind]++;
                                    lbl_1_bss_5E70[target][kind] %= 128;
                                }
                            }
                        }
                    }
                }
            }
            if (lbl_1_bss_8 == 1) {
                for (i = 0; i < 20; i++) {
                    if (lbl_1_bss_45FC[0][i].state == 0) {
                        HuSprAttrSet(lbl_1_bss_120, i, HUSPR_ATTR_DISPOFF);
                    } else {
                        HuSprAttrReset(lbl_1_bss_120, i, HUSPR_ATTR_DISPOFF);
                    }
                    if (lbl_1_bss_45FC[0][i].state == 1) {
                        HuVecF starPos;
                        HuVecF starPos2D;
                        float starRate;
                        float starScale;
                        float starT;

                        lbl_1_bss_45FC[0][i].time++;
                        starT = (float)lbl_1_bss_45FC[0][i].time / (float)lbl_1_bss_45FC[0][i].timeMax;
                        starRate = 1.0f - starT;
                        lbl_1_bss_45FC[0][i].pos.x = 8.3f * starT + starRate * lbl_1_bss_45FC[0][i].base.x;
                        lbl_1_bss_45FC[0][i].pos.y = 12.75f * starT + starRate * lbl_1_bss_45FC[0][i].base.y;
                        lbl_1_bss_45FC[0][i].pos.z = 1.0f - (starT - 0.5f) * (starT - 0.5f) / 0.25f;
                        lbl_1_bss_45FC[0][i].pos.y -= 2.5f * lbl_1_bss_45FC[0][i].pos.z;
                        starScale = 0.666f + lbl_1_bss_45FC[0][i].pos.z;
                        starPos.x = (float)((lbl_1_bss_8 <= 1) ? 0 : -350) + 60.0f * lbl_1_bss_45FC[0][i].pos.x - 150.0f;
                        starPos.y = -54.0f * (1.5f + (0.5f + lbl_1_bss_45FC[0][i].pos.y - 15.0f));
                        starPos.z = 0.0f;
                        Hu3D3Dto2D(&starPos, 1, &starPos2D);
                        HuSprPosSet(lbl_1_bss_120, i, starPos2D.x, starPos2D.y);
                        HuSprScaleSet(lbl_1_bss_120, i, starScale, starScale);
                        HuSprZRotSet(lbl_1_bss_120, i, (float)(lbl_1_bss_45FC[0][i].time * 20));
                        HuSprPriSet(lbl_1_bss_120, i, 51);
                        HuSprTPLvlSet(lbl_1_bss_120, i, 0.7f);
                        if (lbl_1_bss_45FC[0][i].time >= lbl_1_bss_45FC[0][i].timeMax) {
                            lbl_1_bss_45FC[0][i].state = 2;
                            lbl_1_bss_45FC[0][i].time = 0;
                            lbl_1_data_D8[no]--;
                            M678_SE_PUSH(no + 10);
                        }
                    } else if (lbl_1_bss_45FC[0][i].state == 2) {
                        float popRate;
                        float popScale;
                        float popT;

                        lbl_1_bss_45FC[0][i].time++;
                        popT = (float)lbl_1_bss_45FC[0][i].time / 6.0f;
                        popRate = 0.5f * popT + 0.5f * (1.0f - (1.0f - popT) * (1.0f - popT));
                        popScale = 0.666f + 3.0f * popRate;
                        if (lbl_1_bss_45FC[0][i].time <= 6) {
                            HuSprPriSet(lbl_1_bss_120, i, 70);
                            HuSprTPLvlSet(lbl_1_bss_120, i, 0.75f * (1.0f - popT));
                            HuSprScaleSet(lbl_1_bss_120, i, popScale, popScale);
                        } else {
                            HuSprAttrSet(lbl_1_bss_120, i, HUSPR_ATTR_DISPOFF);
                        }
                        if (lbl_1_bss_45FC[0][i].time > 10) {
                            lbl_1_bss_45FC[0][i].state = 0;
                            lbl_1_bss_45FC[0][i].time = 0;
                        }
                    }
                }
            }
            if (lbl_1_bss_8 == 1) {
                s32 ringState = lbl_1_bss_45D8.state;

                if (lbl_1_bss_45D8.state == 0) {
                    HuSprAttrSet(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
                } else {
                    HuSprAttrReset(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
                }
                if (lbl_1_bss_45D8.state == 1) {
                    HuVecF ringPos;
                    HuVecF ringPos2D;
                    float ringRate;
                    float ringT;

                    lbl_1_bss_45D8.time++;
                    ringT = (float)lbl_1_bss_45D8.time / 30.0f;
                    ringRate = 1.0f - ringT;
                    lbl_1_bss_45D8.pos.x = -4.38f * ringT + lbl_1_bss_45D8.base.x * ringRate;
                    lbl_1_bss_45D8.pos.y = 4.0f * ringT + lbl_1_bss_45D8.base.y * ringRate;
                    lbl_1_bss_45D8.pos.z = 1.0f - (ringT - 0.5f) * (ringT - 0.5f) / 0.25f;
                    lbl_1_bss_45D8.pos.x -= 2.5f * lbl_1_bss_45D8.pos.z;
                    lbl_1_bss_45D8.pos.y += 4.0f * lbl_1_bss_45D8.pos.z;
                    ringPos.x = 60.0f * lbl_1_bss_45D8.pos.x + (float)((lbl_1_bss_8 <= 1) ? 0 : -350) - 150.0f;
                    ringPos.y = -54.0f * (1.5f + (0.5f + lbl_1_bss_45D8.pos.y - 15.0f));
                    ringPos.z = 0.0f;
                    Hu3D3Dto2D(&ringPos, 1, &ringPos2D);
                    HuSprPosSet(lbl_1_bss_11C, 0, ringPos2D.x, ringPos2D.y);
                    HuSprScaleSet(lbl_1_bss_11C, 0, 1.0f, 1.0f);
                    HuSprZRotSet(lbl_1_bss_11C, 0, 360.0f * ((float)lbl_1_bss_45D8.time / 30.0f));
                    HuSprPriSet(lbl_1_bss_11C, 0, 51);
                    HuSprTPLvlSet(lbl_1_bss_11C, 0, 1.0f);
                    if (lbl_1_bss_45D8.time >= 30) {
                        lbl_1_bss_45D8.state = 2;
                        lbl_1_bss_45D8.time = 0;
                        if (lbl_1_bss_0 != 4) {
                            lbl_1_data_F0[no] = ((lbl_1_data_F0[no] + 59) / 60 + 15) * 60;
                            lbl_1_data_F0[no] = (lbl_1_data_F0[no] < lbl_1_data_F8[no]) ? lbl_1_data_F0[no] : lbl_1_data_F8[no];
                        }
                        M678_SE_PUSH(no + 14);
                    }
                }
                if (ringState == 2) {
                    float ringPopRate;
                    float ringPopScale;
                    float ringPopT;

                    lbl_1_bss_45D8.time++;
                    ringPopT = (float)lbl_1_bss_45D8.time / 6.0f;
                    ringPopRate = 0.5f * ringPopT + 0.5f * (1.0f - (1.0f - ringPopT) * (1.0f - ringPopT));
                    ringPopScale = 0.5f + 3.0f * ringPopRate;
                    if (lbl_1_bss_45D8.time <= 6) {
                        HuSprPriSet(lbl_1_bss_11C, 0, 101);
                        HuSprTPLvlSet(lbl_1_bss_11C, 0, 0.6f * (1.0f - ringPopT));
                        HuSprScaleSet(lbl_1_bss_11C, 0, ringPopScale, ringPopScale);
                    } else {
                        HuSprAttrSet(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
                    }
                    if (lbl_1_bss_45D8.time > 10) {
                        lbl_1_bss_45D8.state = 0;
                        lbl_1_bss_45D8.time = 0;
                    }
                }
            }
            for (i = 0; i < 6; i++) {
                s32 columnVanish = 0;
                M678_ITEM *vanishItem;

                for (vanishItem = top[i]; vanishItem; vanishItem = vanishItem->unk44) {
                    if (vanishItem->state != 0) {
                        columnVanish = 0;
                    }
                    if (vanishItem->type != 0 && vanishItem->unk34 > 0) {
                        vanishF[no] = 1;
                        if (vanishItem->unk34 >= lbl_1_data_130[no]) {
                            vanishItem->unk34 = 0;
                            if (vanishItem->type == 4 || vanishItem->type == 5) {
                                for (k = 0; k < 204; k++) {
                                    if (lbl_1_bss_48CC[no][k].time == 0) {
                                        M678_FLASH *newFlash = &lbl_1_bss_48CC[no][k];

                                        newFlash->x = vanishItem->x;
                                        newFlash->y = vanishItem->y + lbl_1_data_68[no];
                                        newFlash->time = 1;
                                        break;
                                    }
                                }
                            }
                            vanishItem->unk18 = (vanishItem->group && vanishItem->group->unk0C > vanishItem->unk18) ? vanishItem->group->unk0C : vanishItem->unk18;
                            vanishItem->type = 0;
                            vanishItem->color = 0;
                            vanishItem->unk14 = 0;
                            columnVanish++;
                            lbl_1_data_108[no] += lbl_1_data_108[no] < 0x7FFFFFFF;
                            if (vanishItem->unk48) {
                                vanishItem->unk48->unk44 = vanishItem->unk44;
                            }
                            if (vanishItem->unk44) {
                                M678_ITEM *chainItem;

                                for (chainItem = vanishItem->unk44; chainItem; chainItem = chainItem->unk44) {
                                    if (chainItem->type == 0 || chainItem->state != 0 || chainItem->group && chainItem->group == vanishItem->group) {
                                        break;
                                    }
                                    chainItem->unk18 = (chainItem->unk18 > vanishItem->unk18) ? chainItem->unk18 : vanishItem->unk18;
                                }
                                vanishItem->unk44->unk48 = vanishItem->unk48;
                            }
                        }
                    }
                }
            }
            {
                M678_ITEM *thrownLow[6] = { 0 };

                for (i = 0; i < 6; i++) {
                    for (thrownLow[i] = chainTop[i]; thrownLow[i] && thrownLow[i]->state == 6 && thrownLow[i]->unk50 && thrownLow[i]->unk50->unk40 == thrownLow[i]->unk40; thrownLow[i] = thrownLow[i]->unk50) {
                    }
                }
                for (i = 0; i < 102; i++) {
                    M678_ITEM *fallItem = &lbl_1_bss_70A8[no][i];

                    if (fallItem->type != 0 && (fallItem->state == 0 || fallItem->state == 3 || fallItem->state == 6 || fallItem->state == 4)) {
                        fallItem->unk3C = fallItem->y;
                        fallItem->velY += (fallItem->state == 6) ? 0.03125f : 0.015625f;
                        fallItem->velY = (fallItem->velY >= 0.8f) ? 0.8f : fallItem->velY;
                    }
                }
                for (i = 0; i < 102; i++) {
                    M678_ITEM *blockItem = &lbl_1_bss_70A8[no][i];
                    M678_ITEM *upper;

                    for (upper = blockItem->unk50; upper && upper->state == 6 && upper->unk40 != -1 && (upper->unk40 > blockItem->unk40 || upper->unk40 == 0 && blockItem->unk40 + 0 == 0xFFFF); upper = upper->unk50) {
                    }
                    if (blockItem->state == 6 && blockItem->velY < 0.0f && thrownLow[(s32)blockItem->x] == blockItem && (!upper || (upper->state != 6 || upper->unk40 != blockItem->unk40) && upper->y - 1.25f > blockItem->y)) {
                        M678_ITEM *pushItem = blockItem;
                        float push = blockItem->y - ((upper ? upper->y : 15.0f) - 1.25f);

                        push = (push > 0.0f) ? 0.0f : -push;
                        while (pushItem) {
                            if (pushItem->state == 6 && pushItem->unk40 == blockItem->unk40) {
                                pushItem->velY += 0.03125f * push;
                                pushItem->velY = (pushItem->velY > 0.0f) ? 0.0f : pushItem->velY;
                            }
                            pushItem = pushItem->unk4C;
                        }
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *moveItem = &lbl_1_bss_70A8[no][i];

                if (moveItem->type != 0 && (moveItem->state == 0 || moveItem->state == 3 || moveItem->state == 6 || moveItem->state == 4)) {
                    moveItem->y += moveItem->velY;
                }
            }
            k = 0;
            {
                s32 againF;

                do {
                    againF = 0;
                    {
                        s32 doneF[102] = { 0 };

                        k++;
                        for (i = 0; i < 102; i++) {
                            M678_ITEM *landItem = &lbl_1_bss_70A8[no][i];

                            if (doneF[i] == 0) {
                                doneF[i] = 1;
                                if (k < 50 && landItem->type != 0 && landItem->unk34 > 0 && (landItem->state == 0 || landItem->state == 3) && landItem->group) {
                                    float moveY = 0.0f;
                                    float landVel = landItem->velY;
                                    s32 oldState = landItem->state;
                                    s32 oldTime = landItem->unk14;
                                    M678_GROUP *landGroup;
                                    M678_ITEM *groupItem;

                                    for (landGroup = landItem->group; landGroup && landGroup->parent; landGroup = landGroup->parent) {
                                    }
                                    for (groupItem = landGroup->first; groupItem; groupItem = groupItem->next) {
                                        M678_GROUP *aboveGroup = 0;
                                        float groupLimit = (groupItem->unk48) ? groupItem->unk48->y : 15.0f;

                                        if (groupItem->unk48) {
                                            for (aboveGroup = groupItem->unk48->group; aboveGroup && aboveGroup->parent; aboveGroup = aboveGroup->parent) {
                                            }
                                        }
                                        if (aboveGroup != landGroup && groupItem->y > groupLimit - 1.0f && groupLimit - 1.0f - groupItem->y < moveY) {
                                            moveY = groupLimit - 1.0f - groupItem->y;
                                            if (!groupItem->unk48) {
                                                landVel = 0.0f;
                                            } else {
                                                landVel = (groupItem->unk48->velY > groupItem->velY) ? landVel : groupItem->unk48->velY;
                                            }
                                        }
                                        doneF[groupItem->no] = 1;
                                    }
                                    for (groupItem = landGroup->first; groupItem; groupItem = groupItem->next) {
                                        if (moveY < 0.0f) {
                                            if (groupItem->type == 4 && groupItem->state == 6) {
                                                M678_SE_PUSH(no + 22);
                                            }
                                            groupItem->state = 0;
                                            groupItem->unk14 = (oldState == 0) ? oldTime : 0;
                                            groupItem->y += moveY;
                                            groupItem->velY = landVel;
                                            groupItem->unk40 = -1;
                                        } else if (moveY > 0.0f && oldState != 3) {
                                            groupItem->state = 3;
                                            groupItem->unk14 = 0;
                                            fallF[no] = 1;
                                        }
                                    }
                                    if (moveY < 0.0f) {
                                        againF = 1;
                                    }
                                } else {
                                    if (landItem->type != 0 && (landItem->state == 0 || landItem->state == 3 || landItem->state == 6 && landItem->velY >= 0.0f)) {
                                        M678_ITEM *support = top[(s32)landItem->x];
                                        float limit;

                                        for (support = ((support && support == landItem) ? support->unk44 : support); support && support->y >= landItem->y && support->unk44 && ((support->unk44 != landItem && support->unk44->y >= landItem->y) || support->unk44 == landItem && support->unk44->unk44 && support->unk44->unk44->y >= landItem->y); support = (support->unk44 != landItem) ? support->unk44 : support->unk44->unk44) {
                                        }
                                        if (support && support->y < landItem->y) {
                                            support = 0;
                                        }
                                        limit = support ? support->y : 15.0f;
                                        if (landItem->y > limit - 1.0f) {
                                            s32 vanishBelow = 0;

                                            if (landItem->state == 6) {
                                                M678_ITEM *belowItem;

                                                for (belowItem = (support ? support->unk44 : 0); belowItem; belowItem = belowItem->unk44) {
                                                    if (belowItem != landItem && belowItem->state != 6 && belowItem->unk34 > 0) {
                                                        vanishBelow = 1;
                                                    }
                                                }
                                            }
                                            if (vanishBelow != 0) {
                                                landItem->velY = -1.0f * ((sqrtf(0.5009765625f) - 0.03125f) / 2.0f) - 0.03125f;
                                            } else {
                                                landItem->y = limit - 1.0f;
                                                againF = 1;
                                                if (!support) {
                                                    landItem->velY = 0.0f;
                                                } else {
                                                    landItem->velY = (support->velY > landItem->velY) ? support->velY : landItem->velY;
                                                }
                                                if (landItem->state == 6) {
                                                    M678_ITEM *linkPrev = 0;
                                                    M678_ITEM *linkNext = top[(s32)landItem->x];

                                                    while (1) {
                                                        if ((!linkNext || linkNext->y < landItem->y) && (!linkPrev || landItem->y <= linkPrev->y)) {
                                                            if (!linkPrev) {
                                                                top[(s32)landItem->x] = landItem;
                                                            }
                                                            landItem->unk44 = linkNext;
                                                            landItem->unk48 = linkPrev;
                                                            if (linkNext) {
                                                                linkNext->unk48 = landItem;
                                                            }
                                                            if (!linkPrev) {
                                                                break;
                                                            }
                                                            linkPrev->unk44 = landItem;
                                                            break;
                                                        }
                                                        linkPrev = linkNext;
                                                        linkNext = linkNext->unk44;
                                                    }
                                                    againF = 1;
                                                }
                                                landItem->unk14 = (landItem->state != 0) ? 0 : landItem->unk14;
                                                if (landItem->type == 4 && landItem->state == 6) {
                                                    M678_SE_PUSH(no + 22);
                                                }
                                                landItem->state = 0;
                                                landItem->velY = 0.0f;
                                                landItem->unk40 = -1;
                                            }
                                        } else if (landItem->y < limit - 1.0f && landItem->state == 0) {
                                            landItem->unk14 = (landItem->state != 3) ? 0 : landItem->unk14;
                                            landItem->state = 3;
                                            landItem->velY = 0.015625f;
                                            fallF[no] = 1;
                                        }
                                    }
                                    landItem = landItem->unk44;
                                }
                            }
                        }
                    }
                } while (againF != 0);
            }
            for (i = 0; i < 6; i++) {
                lbl_1_data_138[no][i] = 0;
                lbl_1_data_168[no][i] = 0;
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *countItem = &lbl_1_bss_70A8[no][i];

                if (countItem->type != 0) {
                    if (countItem->type == 2 && countItem->unk34 == 0) {
                        starNum[no]++;
                    }
                    if (countItem->state != 0 || countItem->y != countItem->unk3C) {
                        lbl_1_data_C0[no] = 1;
                    }
                    countItem->unk38 = (countItem->y == countItem->unk3C) ? countItem->unk38 + 1 : 0;
                    if (countItem->state != 5 && countItem->unk34 == 0) {
                        lbl_1_data_138[no][(s32)countItem->x]++;
                    }
                    if (countItem->state == 0 && countItem->unk34 == 0) {
                        lbl_1_data_168[no][(s32)countItem->x]++;
                    }
                    if (0.0f == countItem->velY && countItem->state != 5 && countItem->state != 6 && (countItem->state == 0 || countItem->state == 1) && (countItem->unk38 >= 2 && countItem->unk34 == 0)) {
                        countItem->unk18 = 0;
                    }
                }
            }
            {
                s32 motTime = (s32)Hu3DMotionTimeGet(lbl_1_bss_15C[no]->mdlId[1]);

                Hu3DModelAttrSet(lbl_1_bss_15C[no]->mdlId[1], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_15C[no]->mdlId[1], HU3D_ATTR_DISPOFF);
                if (lbl_1_data_1EC != -1 || lbl_1_bss_0 == 2 && lbl_1_data_F0[no] == 0 && lbl_1_bss_14 % 2 != 0) {
                    Hu3DModelAttrSet(lbl_1_bss_15C[no]->mdlId[1], HU3D_ATTR_DISPOFF);
                }
                switch (work[no]->state) {
                    case 0:
                    motTime = 4;
                    break;
                    case 1:
                    motTime = (motTime > 0) ? motTime - 1 : motTime;
                    break;
                    case 2:
                    motTime = (motTime < 4) ? motTime + 1 : motTime;
                    break;
                    case 3:
                    case 4:
                    motTime = work[no]->time + 5;
                    break;
                }
                Hu3DMotionTimeSet(lbl_1_bss_15C[no]->mdlId[1], (float)motTime);
            }
            Hu3DModelPosSet(lbl_1_bss_15C[no]->mdlId[1], 60.0f * (work[no]->x - 0.25f + lbl_1_data_60[no]) + (float)((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f, -54.0f * (1.5f + (0.6f + work[no]->y + lbl_1_data_68[no] - 15.0f)), 20.0f);
            {
                float ofsX = 0.0f;
                float ofsY = 0.0f;
                float rot = 0.0f;
                s32 unused3 = 0;
                float posX = 60.0f * (work[no]->x - 0.25f + lbl_1_data_60[no]) + (float)((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f;
                float posY = -54.0f * (1.5f + (0.6f + work[no]->y + lbl_1_data_68[no] - 15.0f));
                float rotX;
                float rotY;
                s32 angle;
                static const float lbl_1_rodata_2730[30] = {
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                };
                static const float lbl_1_rodata_27A8[30] = {
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                };
                static const float lbl_1_rodata_2820[30] = {
                    350.0f, 342.0f, 335.0f, 333.0f, 342.0f, 351.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                };
                static const float lbl_1_rodata_2898[30] = {
                    -14.0f, -36.0f, -54.0f, -60.0f, -42.0f, -24.0f, -6.0f, 12.0f, 10.0f, 8.0f,
                    6.0f, 4.0f, 2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                };
                static const float lbl_1_rodata_2910[30] = {
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                };

                if (work[no]->state == 2) {
                    lbl_1_data_254 = 1.5f;
                    lbl_1_data_258 = 0.75f;
                    ofsX = lbl_1_rodata_2730[work[no]->time];
                    ofsY = lbl_1_rodata_27A8[work[no]->time];
                    rot = (0.0f == lbl_1_rodata_2820[work[no]->time]) ? 0.0f : work[no]->power * (lbl_1_rodata_2820[work[no]->time] - 360.0f);
                } else if (work[no]->state == 3 || work[no]->state == 4) {
                    lbl_1_data_254 = 1.18f;
                    lbl_1_data_258 = -1.0f;
                    ofsX = 2.0f * lbl_1_rodata_2898[work[no]->time];
                    ofsY = 2.0f * -lbl_1_rodata_2898[work[no]->time];
                    rot = lbl_1_rodata_2910[work[no]->time];
                }
                angle = 0;
                angle = (s32)rot;
                rotX = lbl_1_data_254 * cos(M_PI * (double)angle / 180.0) - lbl_1_data_258 * sin(M_PI * (double)angle / 180.0) - (lbl_1_data_254 * cos(0.0) - lbl_1_data_258 * sin(0.0));
                rotY = lbl_1_data_254 * sin(M_PI * (double)angle / 180.0) + lbl_1_data_258 * cos(M_PI * (double)angle / 180.0) - (lbl_1_data_254 * sin(0.0) + lbl_1_data_258 * cos(0.0));
                Hu3DModelPosSet(lbl_1_bss_15C[no]->mdlId[1], posX + 60.0f * (ofsX / 256.0f - rotX), posY + -54.0f * (ofsY / 256.0f + rotY), 20.0f);
                Hu3DModelRotSet(lbl_1_bss_15C[no]->mdlId[1], 0.0f, 0.0f, (float)-angle);
            }
            for (i = 0; i < 204; i++) {
                M678_FLASH*flash = &lbl_1_bss_48CC[no][i];

                if (flash->time != 0) {
                    flash->time++;
                    /* the flash stays where it is */
                    flash->y += 0;
                    if (flash->time >= 40) {
                        flash->time = 0;
                    }
                }
            }
            lbl_1_data_1A4[no] += lbl_1_data_1A4[no] < 0x10000000;
            for (i = 0, j = 0, k = 0; i < 6; i++) {
                if (lbl_1_data_168[no][i] > 11) {
                    lbl_1_bss_66C0[no][i]++;
                    j++;
                } else {
                    lbl_1_bss_66C0[no][i] = 0;
                }
                k += (lbl_1_data_19C[no] == 0 && lbl_1_data_168[no][i] > 11 - ((lbl_1_bss_8 == 1) ? 0 : 1))
                    || (lbl_1_data_19C[no] == 1 && lbl_1_data_138[no][i] > 11 - ((lbl_1_bss_8 == 1) ? 0 : 3));
            }
            if ((lbl_1_data_19C[no] == 0 && k != 0) || lbl_1_data_19C[no] == 1 && k == 0) {
                lbl_1_data_19C[no] = !lbl_1_data_19C[no];
                lbl_1_data_1A4[no] = 0;
            }
            lbl_1_bss_66F0[no] = (j != 0) ? lbl_1_bss_66F0[no] + (lbl_1_bss_66F0[no] < 0xFFFFFFFF) : 0;
            if (lbl_1_bss_66F0[no] == 1) {
                M678_SE_PUSH(no + 32);
            }
            if (work[no]->unk5C != 0) {
                work[no]->unk5C = 0;
                omVibrate(work[no]->playerNo, 20, 7, 3);
            }
            if (lbl_1_bss_0 == 2) {
                if (lbl_1_bss_66F0[no] % 40 == 1) {
                    omVibrate(work[no]->playerNo, 8, 2, 10);
                }
                if (lbl_1_bss_66F0[no] % 40 == 21) {
                    omVibrate(work[no]->playerNo, 8, 2, 10);
                }
            }
        }
        if (lbl_1_bss_154 <= 6) {
            s32 fadeRate = 12;

            if (lbl_1_bss_8 == 1 && lbl_1_bss_0 == 5 && lbl_1_data_C8[0] == 44) {
                if (lbl_1_bss_4 == 0) {
                    if (lbl_1_bss_18 == 0 && lbl_1_bss_1C == 0) {
                        HuAudSStreamFadeOut(lbl_1_data_1F0, 1000);
                        lbl_1_data_1F0 = -1;
                        if (lbl_1_data_1F4 != -1) {
                            HuAudSStreamStop(lbl_1_data_1F4);
                        }
                        lbl_1_data_1F4 = -1;
                    } else if (lbl_1_bss_18 == 1 && lbl_1_bss_1C == 0) {
                        HuAudSStreamFadeOut(lbl_1_data_1F4, 1000);
                        lbl_1_data_1F4 = -1;
                        HuAudSStreamStop(lbl_1_data_1F0);
                        lbl_1_data_1F0 = -1;
                    } else {
                        HuAudSStreamStop(lbl_1_data_1F0);
                        lbl_1_data_1F0 = -1;
                        HuAudSStreamStop(lbl_1_data_1F4);
                        lbl_1_data_1F4 = -1;
                    }
                    lbl_1_bss_1C = 0;
                }
            } else if (lbl_1_bss_8 == 1 && lbl_1_bss_0 == 1 && lbl_1_data_C8[0] == 45) {
                if (lbl_1_bss_4 == 0) {
                    lbl_1_data_1F0 = HuAudSStreamChanPlay(((lbl_1_bss_8 == 1 && lbl_1_data_C8[0] < 45) ? 83 : 43), 0);
                    lbl_1_bss_20[0] = 0;
                }
            } else {
                if (lbl_1_bss_8 == 1 && lbl_1_bss_18 == 0 && lbl_1_bss_1C == 0 && lbl_1_bss_0 == 2 && ((lbl_1_data_F0[0] + 59) / 60 <= 10 || (lbl_1_data_F0[0] + 59) / 60 <= 60 && lbl_1_data_19C[0] == 1 && lbl_1_data_1A4[0] > 5)) {
                    lbl_1_bss_18 = 1;
                    lbl_1_bss_1C = 60 / fadeRate;
                }
                if (lbl_1_bss_8 == 2 && lbl_1_bss_18 == 0 && lbl_1_bss_1C == 0 && lbl_1_bss_0 == 2 && (lbl_1_data_F0[0] < 60 || lbl_1_data_F0[1] < 60 || lbl_1_data_19C[0] == 1 && lbl_1_data_1A4[0] > 3 || lbl_1_data_19C[1] == 1 && lbl_1_data_1A4[1] > 3 || (lbl_1_bss_66F0[0] || lbl_1_bss_66F0[1]))) {
                    lbl_1_bss_18 = 1;
                    lbl_1_bss_1C = 60 / fadeRate;
                }
                if (lbl_1_bss_8 == 1 && lbl_1_bss_18 == 1 && lbl_1_bss_1C == 0 && (lbl_1_bss_0 == 5 || (lbl_1_data_F0[0] + 59) / 60 > 10 && lbl_1_data_19C[0] == 0 && lbl_1_data_1A4[0] > 60 && (double)lbl_1_bss_20[0] > 43.5)) {
                    lbl_1_bss_18 = 0;
                    lbl_1_bss_1C = 60 / fadeRate;
                }
                if (lbl_1_bss_8 == 2 && lbl_1_bss_18 == 1 && lbl_1_bss_1C == 0 && lbl_1_data_F0[0] >= 60 && lbl_1_data_F0[1] >= 60 && lbl_1_data_19C[0] == 0 && lbl_1_data_1A4[0] > 60 && lbl_1_data_19C[1] == 0 && lbl_1_data_1A4[1] > 60 && (double)lbl_1_bss_20[0] > 43.5) {
                    lbl_1_bss_18 = 0;
                    lbl_1_bss_1C = 60 / fadeRate;
                }
                if (lbl_1_bss_1C == 60 / fadeRate) {
                    if (lbl_1_bss_18 == 0) {
                        HuAudSStreamFadeOut(lbl_1_data_1F4, 1000 / fadeRate);
                        lbl_1_data_1F4 = -1;
                    } else if (lbl_1_bss_18 == 1) {
                        HuAudSStreamPauseFadeOut(0, 1, 1000 / fadeRate);
                    }
                } else if (lbl_1_bss_1C == 1) {
                    if (lbl_1_bss_18 == 0) {
                        HuAudSStreamPauseFadeOut(0, 0, 1000 / fadeRate);
                        lbl_1_bss_20[0] = 0;
                    } else if (lbl_1_bss_18 == 1) {
                        lbl_1_data_1F4 = HuAudSStreamChanPlay(((lbl_1_bss_8 == 1 && lbl_1_data_C8[0] >= 45) ? 42 : 10), 2);
                        lbl_1_bss_20[0] = 0;
                    }
                }
                lbl_1_bss_1C -= (lbl_1_bss_1C > 0);
                lbl_1_bss_20[0] += (lbl_1_bss_20[0] < HU_MEMNUM_OVL);
            }
        }
        if (lbl_1_bss_8 == 1) {
            no = 0;
            switch (lbl_1_bss_0) {
                case 1:
                if (lbl_1_bss_4 == 0) {
                    s32 starMaxTbl[100] = {
                        1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
                        11, 12, 13, 14, 15, 5, 6, 7, 8, 9,
                        10, 11, 12, 13, 14, 15, 15, 15, 15, 15,
                        15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
                        15, 15, 15, 15, 15, 6, 7, 8, 9, 10,
                        11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
                        16, 16, 18, 18, 18, 18, 18, 20, 20, 20,
                        20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
                        16, 16, 18, 18, 18, 18, 18, 20, 20, 20,
                        20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
                    };
                    s32 vanishTimeTbl[100] = {
                        90, 90, 90, 90, 90, 90, 90, 90, 90, 90,
                        90, 90, 90, 90, 90, 90, 90, 90, 90, 90,
                        90, 90, 90, 90, 90, 90, 90, 90, 90, 90,
                        85, 80, 75, 70, 65, 60, 55, 50, 45, 45,
                        40, 35, 30, 27, 26, 25, 24, 23, 22, 21,
                        20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
                        80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
                        80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
                        80, 80, 80, 80, 80, 80, 80, 80, 80, 80,
                        80, 80, 80, 80, 80, 77, 74, 71, 68, 68,
                    };

                    lbl_1_bss_4 = 1;
                    if (lbl_1_data_C8[0] == 0) {
                        lbl_1_data_F0[0] = 3600;
                        lbl_1_data_F8[0] = 3600;
                    }
                    if (lbl_1_data_C8[0] == 0) {
                        lbl_1_data_118[0] = 18;
                        lbl_1_data_128[0] = 0xFFFF;
                    } else M678_SE_PUSH(17);
                    lbl_1_data_D0[0] = lbl_1_data_D8[0] = lbl_1_data_E8[0] = lbl_1_data_E0[0] = starMaxTbl[(lbl_1_data_C8[0] >= 100) ? 99 : lbl_1_data_C8[0]];
                    lbl_1_data_130[0] = vanishTimeTbl[((lbl_1_data_C8[0] >= 100) ? 99 : lbl_1_data_C8[0])];
                    lbl_1_data_130[0] = lbl_1_data_130[0] * 90 / 90;
                    memset(lbl_1_bss_70A8[0], 0, sizeof(lbl_1_bss_70A8[0]));
                    memset(lbl_1_bss_2F88[0], 0, sizeof(lbl_1_bss_2F88[0]));
                    memset(lbl_1_bss_5BF0[0], 0, sizeof(lbl_1_bss_5BF0[0]));
                    memset(lbl_1_bss_66A8[0], 0, 12);
                    memset(lbl_1_bss_6690[0], 0, 12);
                    memset(lbl_1_data_1AC[0], 0, 6);
                    memset(lbl_1_bss_48CC[0], 0, sizeof(lbl_1_bss_48CC[0]));
                    for (i = 0; i < 102; i++) {
                        lbl_1_bss_70A8[0][i].no = i;
                    }
                    for (i = 0; i < 102; i++) {
                        lbl_1_bss_2E0[0][1][i].no = i;
                        lbl_1_bss_2E0[0][0][i].no = i;
                        lbl_1_bss_2F88[0][i].no = i;
                    }
                    lbl_1_bss_2F80[0] = 0;
                    lbl_1_bss_2D0[0][0] = lbl_1_bss_2D0[0][1] = 0;
                    lbl_1_data_A8[0] = 0;
                    lbl_1_data_B0[0] = 0;
                    lbl_1_data_B8[0] = 0;
                    lbl_1_data_80[0] = 0;
                    lbl_1_data_88[0] = 0;
                    lbl_1_data_90[0] = 0;
                    lbl_1_data_100[0] = 0;
                    lbl_1_data_108[0] = 0;
                    lbl_1_data_120[0] = 0;
                    lbl_1_data_118[0] = (lbl_1_data_128[0] < 180) ? 0 : lbl_1_data_118[0];
                    lbl_1_data_1E0[0] = lbl_1_data_F8[0] / 60;
                    lbl_1_data_1D8[0] = 0;
                    lbl_1_data_198 = 1.0f;
                    memset(lbl_1_bss_5E90[0][0], 0, 1024);
                    memset(lbl_1_bss_5E80[0], 0, 8);
                    memset(lbl_1_bss_5E70[0], 0, 8);
                    work[0]->x = 2.0f;
                    work[0]->y = 14.0f;
                    work[0]->state = work[0]->time = 0;
                    work[0]->comMode = work[0]->comTime = 0;
                    for (i = 0; i < 2; i++) {
                        work[0]->unk50[i] = 0;
                    }
                    Hu3DModelAttrSet(obj->mdlId[7], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[7], 0.0f);
                }
                if (lbl_1_data_C8[0] > 0 && lbl_1_bss_4 >= 1 && lbl_1_bss_4 < 7) {
                    lbl_1_data_F0[0] = ((lbl_1_data_F0[0] + 59) / 60 + 5) * 60;
                    lbl_1_data_F0[0] = (lbl_1_data_F0[0] > lbl_1_data_F8[0]) ? lbl_1_data_F8[0] : lbl_1_data_F0[0];
                }
                if (!WipeCheck()) {
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_4 == i * 10 + 5) {
                            lbl_1_data_80[0] = 1;
                            lbl_1_data_88[0] = 0;
                        }
                    }
                    lbl_1_bss_4++;
                    if (lbl_1_bss_4 >= 50 && lbl_1_bss_154 > 3) {
                        lbl_1_bss_0 = 2;
                        Hu3DModelAttrSet(obj->mdlId[18], HU3D_ATTR_DISPOFF);
                    }
                }
                break;
                case 2:
                lbl_1_bss_4++;
                lbl_1_data_F0[0] -= ((lbl_1_data_F0[0] > 0 && lbl_1_data_D0[0] > 0) && lbl_1_bss_45D8.state != 1);
                if (lbl_1_data_F0[0] > 0) {
                    for (i = 0, j = 0, k = 0; i < 6; i++) {
                        j += lbl_1_data_168[0][i] > 11;
                    }
                    lbl_1_data_F0[0] = (k != 0) ? 0 : ((j != 0) ? lbl_1_data_F0[0] - (lbl_1_data_F0[0] > 0) : lbl_1_data_F0[0]);
                    if (lbl_1_data_1EC == -1 && (j != 0 || lbl_1_data_F0[0] <= 600)) {
                        Hu3DModelAttrReset(obj->mdlId[no + 3], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrReset(obj->mdlId[no + 5], HU3D_MOTATTR_PAUSE);
                    } else {
                        Hu3DModelAttrSet(obj->mdlId[no + 3], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(obj->mdlId[no + 3], 0.0f);
                        Hu3DModelAttrSet(obj->mdlId[no + 5], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(obj->mdlId[no + 5], 0.0f);
                    }
                    if (lbl_1_data_1E0[0] < lbl_1_data_F0[0] / 60) {
                        lbl_1_data_1E0[0] = lbl_1_data_F8[0] / 60;
                    }
                    if (lbl_1_data_1E0[0] > lbl_1_data_F0[0] / 60 && (lbl_1_data_F0[0] / 60 == 29 || lbl_1_data_F0[0] / 60 <= 9)) {
                        lbl_1_data_1E0[0] = lbl_1_data_F0[no] / 60;
                        lbl_1_data_1D8[0] = 120;
                        M678_SE_PUSH(36);
                    }
                    lbl_1_data_1D8[0] = lbl_1_data_1D8[0] + ((lbl_1_data_D0[0] == 0 || k != 0) ? -30 : ((lbl_1_data_1E0[0] <= 10) ? -2 : -1) * ((j != 0) ? 2 : 1));
                    lbl_1_data_1D8[0] = (lbl_1_data_1D8[0] < 0) ? 0 : lbl_1_data_1D8[0];
                }
                if (starNum[0] == 0) {
                    lbl_1_bss_0 = 5;
                    lbl_1_bss_4 = 0;
                } else if (lbl_1_data_F0[0] == 0 && lbl_1_data_C0[0] == 0 && lbl_1_bss_45D8.state == 0) {
                    lbl_1_bss_0 = 4;
                    lbl_1_bss_4 = 0;
                    if (lbl_1_bss_34 != 0) {
                        GWRecordSet((GW_RECORD_NO)7, lbl_1_bss_5BEC);
                    }
                }
                if (lbl_1_bss_0 != 2) {
                    lbl_1_data_1D8[0] = 0;
                }
                break;
                case 5:
                if (lbl_1_bss_4 == 0) {
                    Hu3DModelAttrSet(obj->mdlId[3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[3], 0.0f);
                    Hu3DModelAttrSet(obj->mdlId[5], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[5], 0.0f);
                    Hu3DModelAttrReset(obj->mdlId[18], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(obj->mdlId[18], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[18], 0.0f);
                    Hu3DMotionSpeedSet(obj->mdlId[18], 1.0f);
                    Hu3DMotionShiftSet(lbl_1_bss_15C[0]->mdlId[2], lbl_1_bss_15C[0]->mtnId[1], (float)lbl_1_data_50[1], (float)lbl_1_data_4C[1], (lbl_1_data_48[1] ? 0 : HU3D_MOTATTR_LOOP));
                    espBankSet(lbl_1_bss_130[0], (lbl_1_data_C8[0] + 1) / 10 % 10);
                    espBankSet(lbl_1_bss_130[1], (lbl_1_data_C8[0] + 1) % 10);
                    lbl_1_data_120[0] = 1;
                    M678_SE_PUSH(16);
                }
                if (lbl_1_bss_4 == 29) {
                    lbl_1_data_1D0[0] += (lbl_1_data_F0[0] + 59) / 60;
                    lbl_1_data_1D0[0] = (lbl_1_data_1D0[0] > 9999) ? 9999 : lbl_1_data_1D0[0];
                    if (lbl_1_bss_5BEC < lbl_1_data_1D0[0]) {
                        lbl_1_bss_34 = 1;
                        lbl_1_bss_5BEC = lbl_1_data_1D0[0];
                    }
                }
                if (lbl_1_bss_4 == 60) {
                    Hu3DMotionShiftSet(lbl_1_bss_15C[0]->mdlId[2], lbl_1_bss_15C[0]->mtnId[0], (float)lbl_1_data_50[0], (float)lbl_1_data_4C[0], (lbl_1_data_48[0] ? 0 : HU3D_MOTATTR_LOOP));
                }
                if (lbl_1_bss_4 >= 30) {
                    for (i = 0; i < 102; i++) {
                        M678_ITEM *fadeItem = &lbl_1_bss_70A8[no][i];

                        if (fadeItem->type != 0) {
                            fadeItem->unk8C = 1.0f - (float)(lbl_1_bss_4 - 30) / 40.0f + 0.02f * fadeItem->y;
                            fadeItem->unk8C = (fadeItem->unk8C > 1.0f) ? 1.0f : ((fadeItem->unk8C < 0.0f) ? 0.0f : fadeItem->unk8C);
                        }
                    }
                    lbl_1_data_198 = 0.14f + (1.0f - (float)(lbl_1_bss_4 - 30) / 40.0f);
                    lbl_1_data_198 = (lbl_1_data_198 > 1.0f) ? 1.0f : ((lbl_1_data_198 < 0.0f) ? 0.0f : lbl_1_data_198);
                }
                lbl_1_bss_4++;
                if (lbl_1_data_C8[0] == 44 && lbl_1_bss_4 == 60) {
                    HuAudSStreamAllStop();
                    lbl_1_data_1F0 = -1;
                }
                if (lbl_1_bss_4 >= 100) {
                    Hu3DMotionSpeedSet(obj->mdlId[18], -1.0f);
                }
                if (lbl_1_bss_4 >= 100) {
                    lbl_1_data_C8[0] += (lbl_1_data_C8[0] < 98);
                    lbl_1_bss_0 = 1;
                    lbl_1_bss_4 = 0;
                }
                break;
                case 4:
                Hu3DModelAttrSet(obj->mdlId[3], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[3], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[5], HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(obj->mdlId[5], 0.0f);
                if (lbl_1_bss_4 == 0) {
                    lbl_1_data_1EC = 4;
                    work[0]->unk58 = -1;
                }
                lbl_1_bss_4++;
                if (lbl_1_bss_4 == 30) {
                    Hu3DModelAttrReset(obj->mdlId[7], HU3D_MOTATTR_PAUSE);
                }
                if (lbl_1_bss_4 == 30) {
                    M678_SE_PUSH(34);
                }
                break;
            }
        } else {
            switch (lbl_1_bss_0) {
                case 1:
                if (lbl_1_bss_4 == 0) {
                    lbl_1_bss_4 = 1;
                    for (no = 0; no < lbl_1_bss_8; no++) {
                        lbl_1_data_D0[no] = lbl_1_data_D8[no] = lbl_1_data_E8[no] = lbl_1_data_E0[no] = 0;
                        memset(lbl_1_bss_70A8[no], 0, sizeof(lbl_1_bss_70A8[no]));
                        memset(lbl_1_bss_2F88[no], 0, sizeof(lbl_1_bss_2F88[no]));
                        memset(lbl_1_bss_5BF0[no], 0, sizeof(lbl_1_bss_5BF0[no]));
                        memset(lbl_1_bss_66A8[no], 0, 12);
                        memset(lbl_1_bss_6690[no], 0, 12);
                        memset(lbl_1_data_1AC[no], 0, 6);
                        memset(lbl_1_bss_48CC[no], 0, sizeof(lbl_1_bss_48CC[no]));
                        for (i = 0; i < 102; i++) {
                            lbl_1_bss_70A8[no][i].no = i;
                        }
                        for (i = 0; i < 102; i++) {
                            lbl_1_bss_2E0[no][1][i].no = i;
                            lbl_1_bss_2E0[no][0][i].no = i;
                            lbl_1_bss_2F88[no][i].no = i;
                        }
                        lbl_1_bss_2F80[no] = 0;
                        lbl_1_bss_2D0[no][0] = lbl_1_bss_2D0[no][1] = 0;
                        lbl_1_data_A8[no] = 0;
                        lbl_1_data_B0[no] = 0;
                        lbl_1_data_B8[no] = 0;
                        lbl_1_data_80[no] = 0;
                        lbl_1_data_88[no] = 0;
                        lbl_1_data_90[no] = 0;
                        lbl_1_data_100[no] = 0;
                        lbl_1_data_108[no] = 0;
                        lbl_1_data_130[no] = 90;
                        lbl_1_data_F0[no] = lbl_1_data_F8[no] = 300;
                        lbl_1_data_1E0[no] = lbl_1_data_F8[no] / 60;
                        lbl_1_data_1D8[no] = 0;
                        lbl_1_data_198 = 1.0f;
                        memset(lbl_1_bss_5E90[no][0], 0, 1024);
                        memset(lbl_1_bss_5E80[no], 0, 8);
                        memset(lbl_1_bss_5E70[no], 0, 8);
                        work[no]->x = 2.0f;
                        work[no]->y = 14.0f;
                        work[no]->state = work[no]->time = 0;
                        work[no]->comMode = work[no]->comTime = 0;
                        for (i = 0; i < 2; i++) {
                            work[no]->unk50[i] = 0;
                        }
                        Hu3DModelAttrSet(obj->mdlId[no + 7], HU3D_MOTATTR_PAUSE);
                        Hu3DMotionTimeSet(obj->mdlId[no + 7], 0.0f);
                    }
                }
                if (!WipeCheck()) {
                    for (i = 0; i < 4; i++) {
                        if (lbl_1_bss_4 == i * 10 + 5) {
                            for (no = 0; no < lbl_1_bss_8; no++) {
                                lbl_1_data_80[no] = 1;
                                lbl_1_data_88[no] = 0;
                            }
                        }
                    }
                    lbl_1_bss_4++;
                    if (lbl_1_bss_4 >= 120 && lbl_1_bss_154 > 3) {
                        lbl_1_bss_0 = 2;
                    }
                }
                break;
                case 2:
                lbl_1_bss_4++;
                for (no = 0; no < lbl_1_bss_8; no++) {
                    if (lbl_1_data_F0[no] > 0) {
                        for (i = 0, j = 0, k = 0; i < 6; i++) {
                            j += lbl_1_data_168[no][i] > 11;
                        }
                        lbl_1_data_F0[no] = (k != 0) ? 0 : ((j != 0) ? lbl_1_data_F0[no] - (lbl_1_data_F0[no] > 0) : lbl_1_data_F0[no]);
                        if (lbl_1_data_1EC == -1 && (j != 0 || lbl_1_data_F0[no] <= 60)) {
                            Hu3DModelAttrReset(obj->mdlId[no + 3], HU3D_MOTATTR_PAUSE);
                            Hu3DModelAttrReset(obj->mdlId[no + 5], HU3D_MOTATTR_PAUSE);
                        } else {
                            Hu3DModelAttrSet(obj->mdlId[no + 3], HU3D_MOTATTR_PAUSE);
                            Hu3DMotionTimeSet(obj->mdlId[no + 3], 0.0f);
                            Hu3DModelAttrSet(obj->mdlId[no + 5], HU3D_MOTATTR_PAUSE);
                            Hu3DMotionTimeSet(obj->mdlId[no + 5], 0.0f);
                        }
                        if (j != 0 && (lbl_1_data_1D8[no] == 0 || lbl_1_data_1E0[no] > lbl_1_data_F0[no] / 60) && (lbl_1_data_F0[no] / 60 == 30 || lbl_1_data_F0[no] / 60 <= 10)) {
                            lbl_1_data_1E0[no] = lbl_1_data_F0[no] / 60;
                            lbl_1_data_1D8[no] = 120;
                            M678_SE_PUSH(no + 36);
                        }
                        lbl_1_data_1D8[no] += (j != 0) ? -2 : -30;
                        lbl_1_data_1D8[no] = (lbl_1_data_1D8[no] < 0) ? 0 : lbl_1_data_1D8[no];
                    }
                    if (lbl_1_data_F0[no] == 0) {
                        lbl_1_bss_0 = 4;
                        lbl_1_bss_4 = 0;
                    }
                }
                for (no = 0; no < lbl_1_bss_8; no++) {
                    if (lbl_1_bss_0 != 2) {
                        lbl_1_data_1D8[no] = 0;
                    }
                    if (lbl_1_bss_0 == 4) {
                        work[no]->unk58 = (lbl_1_data_F0[no] == 0) ? -1 : 1;
                    }
                }
                if (lbl_1_bss_0 == 4) {
                    lbl_1_data_1EC = (work[0]->unk58 == -1 && work[1]->unk58 == -1) ? 4 : ((work[1]->unk58 == -1) ? 0 : 1);
                }
                break;
                case 4:
                for (no = 0; no < lbl_1_bss_8; no++) {
                    Hu3DModelAttrSet(obj->mdlId[no + 3], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[no + 3], 0.0f);
                    Hu3DModelAttrSet(obj->mdlId[no + 5], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionTimeSet(obj->mdlId[no + 5], 0.0f);
                }
                lbl_1_bss_4++;
                if (lbl_1_bss_4 == 30) {
                    for (no = 0; no < lbl_1_bss_8; no++) {
                        if (work[no]->unk58 == -1) {
                            Hu3DModelAttrReset(obj->mdlId[((no == 0) ? 7 : 8)], HU3D_MOTATTR_PAUSE);
                            M678_SE_PUSH(no + 34);
                        }
                    }
                }
                break;
            }
        }
}
    for (no = 0; no < lbl_1_bss_8; no++) {
        s32 barX[2][2] = {
            { -400, -400 },
            { -85, 85 },
        };

        Hu3DModelPosSet(obj->mdlId[no + 5], (float)barX[((lbl_1_bss_8 == 1) ? 0 : 1)][no], -450.0f * (1.0f - (float)lbl_1_data_F0[no] / (float)lbl_1_data_F8[no]), 150.0f);
        if (lbl_1_data_80[no] != 0 || lbl_1_data_88[no] != 0) {
            Hu3DMotionSpeedSet(obj->mdlId[no + 13], ((lbl_1_data_80[no] == 2) ? 1.0f : -1.0f));
        }
        Hu3DModelAttrReset(obj->mdlId[no + 13], HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(obj->mdlId[no + 11], 1.0f);
        if (lbl_1_bss_8 == 1 && lbl_1_bss_0 == 5) {
            if (lbl_1_bss_4 == 1) {
                Hu3DMotionTimeSet(obj->mdlId[no + 11], 0.0f);
            }
            Hu3DModelAttrReset(obj->mdlId[no + 11], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(obj->mdlId[no + 11], HU3D_MOTATTR_PAUSE);
        } else if (lbl_1_bss_8 > 1 && lbl_1_bss_0 == 4 && lbl_1_data_1EC == no) {
            if (lbl_1_bss_4 == 1) {
                Hu3DMotionTimeSet(obj->mdlId[no + 11], 0.0f);
            }
            Hu3DModelAttrSet(obj->mdlId[no + 11], HU3D_MOTATTR_LOOP);
        } else if (lbl_1_bss_0 == 4 && (lbl_1_bss_8 == 1 || lbl_1_data_1EC != no)) {
            Hu3DMotionTimeSet(obj->mdlId[no + 11], 180.0f);
            Hu3DModelAttrReset(obj->mdlId[no + 11], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(obj->mdlId[no + 9], HU3D_MOTATTR_PAUSE);
        } else {
            float motFrame = Hu3DMotionTimeGet(obj->mdlId[no + 11]);

            motFrame = (motFrame < 100.0f) ? 100.0f : ((motFrame > 120.0f) ? motFrame - 20.0f : motFrame);
            Hu3DMotionTimeSet(obj->mdlId[no + 11], motFrame);
            Hu3DModelAttrSet(obj->mdlId[no + 11], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(obj->mdlId[no + 11], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(obj->mdlId[no + 11], 0.3f);
            Hu3DModelAttrReset(obj->mdlId[no + 9], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(obj->mdlId[no + 9], HU3D_MOTATTR_LOOP);
        }
}
    if (lbl_1_bss_8 == 1) {
        float scoreX[2][7] = {
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 102.0f, 0.0f },
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 248.0f, 328.0f },
        };
        float scoreY[7] = { 144.0f, 123.0f, 283.0f, 395.0f, 395.0f, 176.0f, 176.0f };
        float scoreOfsX[2][7] = {
            { -24.0f, -24.0f, -8.0f, -8.0f, -8.0f, -17.0f, -17.0f },
            { -30.0f, -30.0f, -8.0f, -8.0f, -8.0f, -10.0f, -8.0f },
        };
        float scale = 1.0f;

        MgScoreValueSet(lbl_1_bss_2B4[0], lbl_1_data_1D0[0] % 10000);
        MgScoreValueSet(lbl_1_bss_2B4[1], lbl_1_bss_5BEC % 10000);
        MgScoreValueSet(lbl_1_bss_2B4[2], (lbl_1_data_C8[0] + 1) % 100);
        MgScoreValueSet(lbl_1_bss_2B4[3], lbl_1_data_D8[0] % 100);
        MgScoreValueSet(lbl_1_bss_2B4[4], lbl_1_data_E0[0] % 100);
        MgScoreValueSet(lbl_1_bss_2B4[5], (lbl_1_data_F0[0] + 59) / 60 % 100);
        for (i = 0; i < 20; i++) {
            if (lbl_1_bss_45FC[0][i].state == 2) {
                float popMax = 1.0f + 0.333f * (1.0f - (float)lbl_1_bss_45FC[0][i].time / 10.0f);

                scale = (popMax > scale) ? popMax : scale;
            }
        }
        i = 3;
        MgScoreScaleSet(lbl_1_bss_2B4[i], scale, scale);
        MgScorePosSet(lbl_1_bss_2B4[i], 16.0f + (scoreX[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + scoreOfsX[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 16.0f * scale, scoreY[i]);
        i = 5;
        scale = (lbl_1_bss_45D8.state == 2) ? 1.0f + 0.333f * (1.0f - (float)lbl_1_bss_45D8.time / 10.0f) : 1.0f;
        MgScoreScaleSet(lbl_1_bss_2B4[i], scale, scale);
        MgScorePosSet(lbl_1_bss_2B4[i], 16.0f + (scoreX[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + scoreOfsX[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 16.0f * scale, scoreY[i]);
        i = 0;
        scale = ((lbl_1_bss_0 == 5 && lbl_1_bss_4 >= 30) && lbl_1_bss_4 <= 33) ? 1.0f + 0.05f * (1.0f - (float)(lbl_1_bss_4 - 30) / 3.0f) : 1.0f;
        MgScoreScaleSet(lbl_1_bss_2B4[i], scale, scale);
        MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (scoreX[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + scoreOfsX[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f * scale, scoreY[i]);
        i = 1;
        scale = (lbl_1_bss_34 != 0) ? scale : 1.0f;
        if (lbl_1_bss_154 >= 8 && lbl_1_bss_34 != 0) {
            float blink;

            lbl_1_bss_54[0]++;
            lbl_1_bss_54[0] %= 17;
            blink = (lbl_1_bss_54[0] <= 10) ? 1.0f + 0.02f * (float)lbl_1_bss_54[0] : 1.2f - 0.04f * (float)(lbl_1_bss_54[0] - 11);
            blink = 1.0f + 0.875f * (blink - 1.0f);
            MgScoreScaleSet(lbl_1_bss_2B4[i], 1.0f, 1.0f);
            MgScoreDigitScaleSet(lbl_1_bss_2B4[i], blink, blink);
            MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (scoreX[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + scoreOfsX[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f, scoreY[i]);
        } else {
            MgScoreScaleSet(lbl_1_bss_2B4[i], scale, scale);
            MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (scoreX[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + scoreOfsX[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f * scale, scoreY[i]);
        }
    } else {
        MgScoreValueSet(lbl_1_bss_2B4[5], (lbl_1_data_F0[0] + 59) / 60 % 100);
        MgScoreValueSet(lbl_1_bss_2B4[6], (lbl_1_data_F0[1] + 59) / 60 % 100);
}
    if (!WipeCheck()) {
        if (lbl_1_bss_38 < 2 && lbl_1_bss_40[0] >= 40) {
            Hu3DModelAttrReset(lbl_1_bss_158->mdlId[42], HU3D_ATTR_DISPOFF);
            Hu3DCameraLayerHookReset(1, 0);
            Hu3DCameraLayerHookReset(1, 8);
            lbl_1_bss_38 = 2;
        }
        if (lbl_1_bss_38 < 2) {
            if (lbl_1_bss_38 == 0) {
                s32 screenX[2];
                s32 screenY[2];

                for (i = 0; i < 2; i++) {
                    HuVecF pos2D;
                    HuVecF pos3D;
                    s32 unused4[4] = { -1, 1, -1, 1 };
                    s32 unused5[4] = { 1, 1, -1, -1 };

                    pos3D.x = Center.x + (float)(((i == 0) ? -1 : 1) * 120);
                    pos3D.y = Center.y + (float)(((i == 0) ? 1 : -1) * 108);
                    pos3D.z = 0.0f;
                    Hu3D3Dto2D(&pos3D, 1, &pos2D);
                    pos2D.x = (float)((s32)((1.0f + pos2D.x / 0.9f) / 2.0f) * 2);
                    pos2D.y = (float)((s32)((1.0f + pos2D.y) / 2.0f) * 2);
                    screenX[i] = (s32)pos2D.x;
                    screenY[i] = (s32)pos2D.y;
                    pos2D.x *= 0.9f;
                    pos2D.z = CZoom;
                    Hu3D2Dto3D(&pos2D, 1, &pos3D);
                    pos3D.x -= Center.x;
                    pos3D.y -= Center.y;
                    lbl_1_bss_74[i] = pos3D.x;
                    lbl_1_bss_6C[i] = pos3D.y;
                }
                lbl_1_bss_68 = screenX[0];
                lbl_1_bss_64 = screenY[0];
                lbl_1_bss_60 = screenX[1] - lbl_1_bss_68;
                lbl_1_bss_5C = screenY[1] - lbl_1_bss_64;
                lbl_1_bss_3C = GXGetTexBufferSize(lbl_1_bss_60, lbl_1_bss_5C, 6, 0, 0);
                for (i = 0; i < 40; i++) {
                    lbl_1_bss_7C[i] = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_3C, HU_MEMNUM_OVL);
                }
                lbl_1_bss_38 = 1;
                lbl_1_bss_40[0] = -1;
            }
            if (lbl_1_bss_40[0] + 1 < 40) {
                lbl_1_bss_40[0]++;
                Hu3DModelAttrReset(lbl_1_bss_158->mdlId[42], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSet(lbl_1_bss_158->mdlId[42], Center.x, Center.y, 0.0f);
                Hu3DMotionTimeSet(lbl_1_bss_158->mdlId[42], (float)lbl_1_bss_40[0]);
            }
        }
    }
}

void fn_1_106B8(s16 mode, s16 frameNo)
{
}

void fn_1_106BC(s16 mode, s16 frameNo)
{
}

void fn_1_106C0(s16 mode, s16 frameNo)
{
}

void fn_1_106C4(s16 mode, s16 frameNo)
{
}

void fn_1_106C8(s16 mode, s16 frameNo)
{
}

void fn_1_106CC(s16 mode, s16 frameNo)
{
}

void fn_1_106D0(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_10700(OMOBJ *obj)
{
    M678_WORK *works[4];
    s32 i;
    s32 k;
    s32 j;
    s32 frameNo;
    s32 num;

    frameNo = MgSeqFrameNoGet();
    lbl_1_bss_154 = MgSeqModeGet();
    for (i = 0; i < lbl_1_bss_8; i++) {
        works[i] = lbl_1_bss_15C[i]->data;
    }
    for (i = 0; i < 38; i++) {
        s32 seTbl[38] = {
            2263, 2264, 2265, 2266, 2267, 2268, 2269, 2270, 2271, 2272, 2273, 2274, 2275,
            2276, 2277, 2278, 2279, 2280, 2281, 2282, 2283, 2284, 2285, 2286, 2287, 2288,
            2289, 2290, 2291, 2292, 2293, 2294, 2295, 2296, 2297, 2298, 2299, 2300,
        };

        if (lbl_1_bss_174[i].num > 1) {
            lbl_1_bss_174[i].num = 1;
        }
        if (lbl_1_bss_174[i].num > 0) {
            if (seTbl[i] != -1) {
                s32 seNo;

                seNo = HuAudFXPlay(seTbl[i]);
                lbl_1_bss_174[i].seNo = seNo;
                if (lbl_1_bss_8 > 1 && i != 16 && i != 17) {
                    HuAudFXPanning(seNo, (i % 2) ? 80 : 48);
                }
            }
            lbl_1_bss_174[i].num--;
        }
    }
    frameNo = MgSeqFrameNoGet();
    lbl_1_bss_154 = MgSeqModeGet();
    switch (lbl_1_bss_154) {
        case 0:
        case 1:
            break;
        case 2:
            lbl_1_data_110[0] = 30;
            if (frameNo == 20) {
                lbl_1_data_1F0 = HuAudBGMPlay(83);
            }
            if (!WipeCheck()) {
                MgSeqModeNext();
            }
            break;
        case 3:
        case 4:
            break;
        case 5:
            if (frameNo == 0) {
                lbl_1_bss_30 = 1;
            }
            if (lbl_1_data_1EC != -1) {
                MgSeqModeNext();
            }
            break;
        case 6:
            if (GameMesStatGet(MgSeqGameMesIdGet()) & 16) {
                if (lbl_1_data_1F0 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_1F0, 100);
                    lbl_1_data_1F0 = -1;
                }
                if (lbl_1_data_1F4 != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_1F4, 100);
                    lbl_1_data_1F4 = -1;
                }
            }
            if (frameNo == 1 && lbl_1_bss_8 != 1) {
                if (lbl_1_data_1EC == 4) {
                    MgSeqWinnerSet(-1, -1, -1, -1);
                } else {
                    num = 0;
                    {
                        s32 winner[4] = { -1, -1, -1, -1 };

                        for (j = 0; j < lbl_1_bss_8; j++) {
                            if (works[j]->unk58 == 1) {
                                winner[num] = works[j]->charNo;
                                num += (num < 4);
                                GWMgCoinBonusSet(works[j]->playerNo, 10);
                            }
                        }
                        MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
                    }
                }
            }
            break;
        case 7:
            MgSeqModeNext();
            break;
        case 8:
            if (frameNo == 1) {
                for (k = 0; k < lbl_1_bss_8; k++) {
                    i = (lbl_1_bss_8 == 1) ? (lbl_1_bss_34 ? 2 : 3) : ((works[k]->unk58 == 1) ? 2 : 3);
                    Hu3DMotionShiftSet(lbl_1_bss_15C[k]->mdlId[2], lbl_1_bss_15C[k]->mtnId[i], lbl_1_data_50[i], lbl_1_data_4C[i], lbl_1_data_48[i] ? 0 : HU3D_MOTATTR_LOOP);
                    if ((lbl_1_bss_8 == 1 || lbl_1_data_1EC == 4) && i == 3) {
                        CharFXPlay(works[k]->charNo, 585);
                    }
                }
                if (lbl_1_bss_8 == 1 && lbl_1_bss_34) {
                    lbl_1_bss_14C = GameMesCreate(14, lbl_1_bss_5BEC);
                    HuAudJinglePlay(66);
                } else if (lbl_1_bss_8 == 1) {
                    HuAudJinglePlay(68);
                }
            }
            break;
        case 9:
        case 10:
        case 11:
            break;
    }
}

void fn_1_10D7C(OMOBJ *obj)
{
    s32 order[4] = { 0, 1, 2, 3 };
    M678_WORK *work;
    s32 num;
    s32 i;
    s32 j;

    num = 0;
    work = obj->data;
    memset(work, 0, sizeof(M678_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    work->no = obj->work[0];
    work->playerNo = order[work->no];
    if (work->playerNo == 4) {
        work->playerNo = work->no;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->unk08 = (work->charNo >= 11) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->playerNo].type != 0) ? -1 : GwPlayerConf[work->playerNo].padNo;
    work->dif = (work->padNo != -1) ? 0 : GwPlayerConf[work->playerNo].comDif;
    work->x = 1.0f;
    work->y = 1.0f;
    work->unk4C = 0;
    for (i = 0; i < 2; i++) {
        work->unk50[i] = 0;
    }
    obj->mdlId[1] = Hu3DModelCreateData(0x890019);
    Hu3DModelLayerSet(obj->mdlId[1], 1);
    Hu3DModelLayerSet(obj->mdlId[1], 1);
    Hu3DModelScaleSet(obj->mdlId[1], 0.825f, 0.825f, 0.825f);
    Hu3DModelAttrSet(obj->mdlId[1], HU3D_MOTATTR_PAUSE);
    obj->mdlId[2] = CharModelCreate(work->charNo, 2);
    for (i = 0; i < 4; i++) {
        obj->mtnId[i] = CharMotionCreate(work->charNo, lbl_1_data_38[i]);
    }
    i = 0;
    Hu3DMotionShiftSet(obj->mdlId[2], obj->mtnId[i], lbl_1_data_50[i], lbl_1_data_4C[i], lbl_1_data_48[i] ? 0 : HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(obj->mdlId[2], 1);
    Hu3DModelAmbSet(obj->mdlId[2], 1.0f, 1.0f, 1.0f);
    CharEffectLayerSet(1);
    obj->objFunc = fn_1_1BC8;
}

void fn_1_11148(OMOBJ *obj)
{
    M678_WORK *works[4];
    s32 i;
    s32 no;
    s32 j;
    s32 dir;
    ANIMDATA *anim;
    HUSPRID sprId;

    for (i = 0; i < lbl_1_bss_8; i++) {
        works[i] = lbl_1_bss_15C[i]->data;
    }
    memset(lbl_1_bss_70A8, 0, sizeof(lbl_1_bss_70A8));
    memset(lbl_1_bss_2F88, 0, sizeof(lbl_1_bss_2F88));
    memset(lbl_1_bss_5BF0, 0, sizeof(lbl_1_bss_5BF0));
    memset(lbl_1_bss_45FC, 0, sizeof(lbl_1_bss_45FC));
    memset(&lbl_1_bss_45D8, 0, sizeof(lbl_1_bss_45D8));
    for (no = 0; no < 2; no++) {
        for (i = 0; i < 102; i++) {
            lbl_1_bss_70A8[no][i].no = i;
        }
        for (i = 0; i < 102; i++) {
            lbl_1_bss_2F88[no][i].no = i;
        }
    }
    no = 0;
    obj->mdlId[no] = Hu3DModelCreateData((lbl_1_bss_8 == 1) ? 0x890009 : 0x89000A);
    Hu3DModelLayerSet(obj->mdlId[no], 2);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
    for (i = 0; i < 3; i++) {
        s32 dataNum[3] = { 0x890016, 0x890017, 0x890018 };

        no = i + 15;
        obj->mdlId[no] = Hu3DModelCreateData(dataNum[i]);
        Hu3DModelLayerSet(obj->mdlId[no], 2);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < lbl_1_bss_8; i++) {
        s32 dataNum[2][7] = {
            { 0x89000B, 0x89000D, 0x89000E, 0x890013, 0x890011, 0x890014, 0x890015 },
            { 0x89000C, 0x89000F, 0x890010, 0x890013, 0x890012, 0x890014, 0x890015 },
        };

        for (j = 0; j < 7; j++) {
            s32 mdlNo[7] = { 1, 3, 5, 7, 9, 11, 13 };
            s32 pause[7] = { 1, 1, 1, 0, 0, 1, 0 };

            no = i + mdlNo[j];
            obj->mdlId[no] = Hu3DModelCreateData(dataNum[i][j]);
            Hu3DModelLayerSet(obj->mdlId[no], 2);
            if (pause[j]) {
                Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
            }
        }
        Hu3DModelAttrSet(obj->mdlId[3], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[5], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[4], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[6], HU3D_MOTATTR_LOOP);
    }
    if (lbl_1_bss_8 == 1) {
        Hu3DModelPosSet(obj->mdlId[3], -400.0f, 0.0f, 150.0f);
        Hu3DModelPosSet(obj->mdlId[5], -400.0f, 0.0f, 150.0f);
        no = 19;
        obj->mdlId[no] = Hu3DModelCreateData(0x89001A);
        Hu3DModelLayerSet(obj->mdlId[no], 2);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
    } else {
        for (i = 0; i < lbl_1_bss_8; i++) {
            dir = (i == 0) ? -1 : 1;
            Hu3DModelPosSet(obj->mdlId[i + 1], dir * 350, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[i + 7], dir * 350, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[i + 9], dir * 350, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[i + 11], dir * 350, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[i + 13], dir * 350, 0.0f, 0.0f);
            Hu3DModelPosSet(obj->mdlId[i + 3], dir * 85, 0.0f, 150.0f);
            Hu3DModelPosSet(obj->mdlId[i + 5], dir * 85, 0.0f, 150.0f);
        }
    }
    for (i = 0; i < lbl_1_bss_8; i++) {
        char hookName[2][100] = { "itemhook1", "itemhook1" };

        if (i < 2) {
            Hu3DModelHookSet(obj->mdlId[i + 3], hookName[i], lbl_1_bss_15C[i]->mdlId[2]);
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < ((i < 3) ? 5 : 1); j++) {
            s32 mdlNo[8] = { 20, 25, 30, 35, 37, 38, 39, 40 };
            s32 dataNum[2][8] = {
                { 0x89001C, 0x890021, 0x890030, 0x890035, 0x890039, 0x89003A, 0x890036, 0x890037 },
                { 0x89001C, 0x890026, 0x89002B, 0x890035, 0x890039, 0x89003A, 0x890036, 0x890037 },
            };
            s32 suffixNo[2][3] = { { 1, 2, 5 }, { 1, 3, 4 } };
            char prefix[12] = "pazz_block_";
            char color[5][30] = { "red0", "blue0", "yellow0", "green0", "purple0" };
            char suffix[6][30] = { "0", "1", "2", "3", "4", "5" };
            char name[255] = "";

            no = j + mdlNo[i];
            obj->mdlId[no] = Hu3DModelCreateData(j + dataNum[(lbl_1_bss_8 == 1) ? 0 : 1][i]);
            Hu3DModelLayerSet(obj->mdlId[no], 2);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            if (mdlNo[i] == 38) {
                Hu3DMotionSpeedSet(obj->mdlId[no], 1.375f);
            }
            if (i < 3) {
                strcpy(name, prefix);
                strcat(name, color[j]);
                strcat(name, suffix[suffixNo[(lbl_1_bss_8 == 1) ? 0 : 1][i]]);
            } else {
                char other[5][30] = { "pazz_block_jama", "FX_flame1-FX_flame1", "FX_limit-FX_flame2", "pazz_block_STAR", "pazz_block_Watch" };

                strcpy(name, other[i - 3]);
            }
            lbl_1_bss_E368[i][j] = Hu3DModelObjPtrGet(obj->mdlId[no], name);
        }
    }
    for (i = 0; i < 2; i++) {
        s32 mdlNo[2] = { 38, 37 };

        no = mdlNo[i];
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(obj->mdlId[no], 0.0f, 2000.0f, 0.0f);
    }
    no = 18;
    obj->mdlId[no] = Hu3DModelCreateData(0x89001B);
    Hu3DModelLayerSet(obj->mdlId[no], 4);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    no = 41;
    obj->mdlId[no] = Hu3DHookFuncCreate(fn_1_1350C);
    Hu3DModelLayerSet(obj->mdlId[no], 3);
    no = 42;
    obj->mdlId[no] = Hu3DModelCreateData(0x890038);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DCameraLayerHookSet(1, 0, fn_1_130C4);
    Hu3DCameraLayerHookSet(1, 8, fn_1_13118);
    no = 43;
    obj->mdlId[no] = Hu3DHookFuncCreate(fn_1_1332C);
    Hu3DModelLayerSet(obj->mdlId[no], 5);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x890004, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_120 = HuSprGrpCreate(20);
    for (i = 0; i < 20; i++) {
        sprId = HuSprCreate(anim, 51, 0);
        HuSprGrpMemberSet(lbl_1_bss_120, i, sprId);
        HuSprAttrSet(lbl_1_bss_120, i, 128);
        HuSprAttrSet(lbl_1_bss_120, i, 4);
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x890005, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_11C = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(anim, i + 52, 0);
        HuSprGrpMemberSet(lbl_1_bss_11C, i, sprId);
        HuSprAttrSet(lbl_1_bss_11C, i, 4);
        HuSprTPLvlSet(lbl_1_bss_11C, i, 1.0f - i / 4.0f);
    }
    for (i = (lbl_1_bss_8 == 1) ? 0 : 5; i <= ((lbl_1_bss_8 == 1) ? 5 : 6); i++) {
        float posX[2][7] = {
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 102.0f, 0.0f },
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 248.0f, 328.0f },
        };
        float posY[7] = { 144.0f, 123.0f, 283.0f, 395.0f, 395.0f, 176.0f, 176.0f };
        float boxW[7] = { 120.0f, 120.0f, 85.0f, 140.0f, 85.0f, 85.0f, 0.0f };
        s32 digit[7] = { 4, 4, 2, 2, 2, 2, 2 };
        float ofsX[2][7] = {
            { -24.0f, -24.0f, -8.0f, -8.0f, -8.0f, -17.0f, -17.0f },
            { -30.0f, -30.0f, -8.0f, -8.0f, -8.0f, -10.0f, -8.0f },
        };

        lbl_1_bss_2B4[i] = MgScoreCreate(0x9B0031, -1, 1);
        MgScorePosSet(lbl_1_bss_2B4[i], posX[(lbl_1_bss_8 == 1) ? 0 : 1][i] + ofsX[(lbl_1_bss_8 == 1) ? 0 : 1][i], posY[i]);
        MgScoreValueSet(lbl_1_bss_2B4[i], 0);
        MgScoreMaxDigitSet(lbl_1_bss_2B4[i], digit[i]);
        if (i == 1) {
            MgScoreColorSet(lbl_1_bss_2B4[i], 66, 255, 122);
        } else {
            MgScoreColorSet(lbl_1_bss_2B4[i], 255, 255, 255);
        }
        if (i < 5 && i != 4 && i != 1) {
            lbl_1_bss_2A4[i - (i > 4)] = MgScoreBoxCreate(boxW[i], (i != 0) ? 48 : 72);
            if (i == 0) {
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], posX[(lbl_1_bss_8 == 1) ? 0 : 1][i], (posY[i] + posY[i + 1]) / 2.0f);
            } else if (i != 3) {
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], posX[(lbl_1_bss_8 == 1) ? 0 : 1][i], posY[i]);
            } else {
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], (posX[(lbl_1_bss_8 == 1) ? 0 : 1][i] + posX[(lbl_1_bss_8 == 1) ? 0 : 1][i + 1]) / 2.0f, posY[i]);
            }
        }
    }
    lbl_1_bss_144 = espEntry(0x890000, 1024, 0);
    lbl_1_bss_140 = espEntry(0x890001, 99, 0);
    lbl_1_bss_124 = espEntry(0x9B0045, 99, 0);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_138[i] = espEntry(0x890008, 1024, 0);
        lbl_1_bss_130[i] = espEntry(0x890003, 1024, 0);
    }
    espBankSet(lbl_1_bss_138[1], 1);
    lbl_1_bss_12C = espEntry(0x890006, 1024, 0);
    lbl_1_bss_128 = espEntry(0x890007, 1024, 0);
    espPosSet(lbl_1_bss_140, 482.0f, 394.0f);
    espPosSet(lbl_1_bss_12C, 483.0f, 76.0f);
    espPosSet(lbl_1_bss_128, 483.0f, 238.0f);
    espPosSet(lbl_1_bss_124, 438.0f, 122.0f);
    espDispOff(lbl_1_bss_144);
    if (lbl_1_bss_8 != 1) {
        espDispOff(lbl_1_bss_140);
        espDispOff(lbl_1_bss_12C);
        espDispOff(lbl_1_bss_128);
        espDispOff(lbl_1_bss_124);
    }
    obj->objFunc = fn_1_4FB0;
}

void fn_1_129B0(OMOBJ *obj)
{
    lbl_1_bss_0 = 1;
    obj->objFunc = fn_1_10700;
}

void ObjectSetup(void)
{
    s32 i;

    OSReport("******* M678 ObjectSetup *********\n");
    if (GWMgTimeGet() == 1) {
        lbl_1_bss_2C = 1;
    }
    lbl_1_bss_5BEC = GWRecordGet(7);
    HuPadBtnMask = 0;
    for (i = 0; i < 38; i++) {
        lbl_1_bss_174[i].num = 0;
        lbl_1_bss_174[i].seNo = -1;
    }
    lbl_1_bss_150 = MgActorObjectSetup();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 500.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    CZoom = 5900.0f;
    Center.x = 0.0f;
    Center.y = 350.0f;
    Center.z = 0.0f;
    CRot.x = 0.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Hu3DLighInit();
    {
        HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
        HuVecF lightDir = { 0.2f, -1.0f, -0.4f };
        HuVecF lightDirN = { 0.0f, -1.0f, -1.0f };
        GXColor lightCol = { 0xFF, 0xFF, 0xFF, 0xFF };
        GXColor lightColN = { 0xC0, 0xC0, 0xFF, 0xFF };
        GXColor lightCol2 = { 0xC0, 0xFF, 0xC0, 0xFF };

        lbl_1_bss_148 = Hu3DGLightCreateV(&lightPos, lbl_1_bss_2C ? &lightDirN : &lightDir, lbl_1_bss_2C ? &lightCol : &lightCol);
        Hu3DGLightStaticSet(lbl_1_bss_148, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_bss_148);
    }
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;

        pos.x = -1500.0f;
        pos.y = 10000.0f;
        pos.z = 1500.0f;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = 0.01f;
        Hu3DShadowMultiCreate(8.0f, 5000.0f, 13000.0f, 1);
        Hu3DShadowMultiTPLvlSet(0.5f, 1);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
        Hu3DShadowMultiColSet(0, 0, 0, 1);
    }
    lbl_1_bss_14C = -1;
    lbl_1_data_1EC = -1;
    lbl_1_bss_8 = (GWSubGameNoGet() == 1) ? 2 : 1;
    MgSeqCreate(&lbl_1_data_1FC);
}

void fn_1_12EB4(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_158 = omAddObjEx(lbl_1_bss_150, 101, 44, 0, 1, fn_1_11148);
    for (i = 0; i < lbl_1_bss_8; i++) {
        obj = lbl_1_bss_15C[i] = omAddObjEx(lbl_1_bss_150, 100, 3, 4, 0, fn_1_10D7C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M678_WORK), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_16C = omAddObjEx(lbl_1_bss_150, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_16C->work[0] = 1;
    lbl_1_bss_170 = omAddObjEx(lbl_1_bss_150, 102, 0, 0, -1, fn_1_129B0);
    MgSeqModeNext();
}

void fn_1_1300C(s16 mode, s16 frameNo)
{
    s32 i;
    M678_WORK *work;

    MgSeqModeNext();
    for (i = 0; i < lbl_1_bss_8; i++) {
        work = lbl_1_bss_15C[i]->data;
    }
    if (lbl_1_bss_14C >= 0) {
        GameMesKill(lbl_1_bss_14C);
    }
    GameMesClose();
    HuAudAllStop();
    HuPadBtnMask = 15;
    omOvlReturnEx(lbl_1_data_1F8, 1);
}

void fn_1_130C4(s16 layerNo)
{
    if (lbl_1_bss_38 == 1) {
        GXPixModeSync();
        GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
        GXSetDstAlpha(GX_FALSE, 0);
        GXSetAlphaUpdate(GX_TRUE);
    }
}

void fn_1_13118(s16 layerNo)
{
    GXColor clearCol = { 0, 0, 0, 0 };
    Mtx modelview;
    Mtx proj;

    if (lbl_1_bss_38 == 1) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, -1.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(modelview);
        GXLoadPosMtxImm(modelview, GX_PNMTX0);
        GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
        GXPixModeSync();
        GXSetTexCopySrc(lbl_1_bss_68, lbl_1_bss_64, lbl_1_bss_60, lbl_1_bss_5C);
        GXSetTexCopyDst(lbl_1_bss_60, lbl_1_bss_5C, GX_TF_RGBA8, GX_FALSE);
        GXSetCopyClear(clearCol, 0xFFFFFF);
        GXCopyTex(lbl_1_bss_7C[lbl_1_bss_40[0]], GX_TRUE);
        GXPixModeSync();
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
        GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
    }
}

void fn_1_1332C(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 i;
    Mtx objMtx;
    HuVecF pos;
    s32 esp[4];

    esp[0] = lbl_1_bss_138[0];
    esp[1] = lbl_1_bss_130[0];
    esp[2] = lbl_1_bss_130[1];
    esp[3] = lbl_1_bss_138[1];
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    Hu3DModelObjMtxGet(lbl_1_bss_158->mdlId[18], "1P_ALL-kanban1", objMtx);
    for (i = 0; i < 4; i++) {
        espDispOff(esp[i]);
    }
    if (objMtx[0][0] != 0.0f) {
        for (i = 0; i < 4; i++) {
            float ofs[4] = { -86.0f, 128.0f, 188.0f, 235.0f };

            espDispOn(esp[i]);
            pos.x = ofs[i];
            pos.y = 0.0f;
            pos.z = 0.0f;
            PSMTXMultVec(objMtx, &pos, &pos);
            fn_1_70C(&pos.x, &pos.y, &pos.z);
            espPosSet(esp[i], pos.x, pos.y);
            espScaleSet(esp[i], objMtx[0][0], objMtx[1][1]);
        }
    }
}

/* The blocks of both fields, the flashes and the countdown digits (Hu3DHookFuncCreate) */
void fn_1_1350C(HU3D_MODEL *modelP, Mtx *mtx)
{
    M678_WORK *works[4];
    s32 texU[4] = { 0, 1, 1, 0 };
    s32 texV[4] = { 0, 0, 1, 1 };
    float drawX[2][102];
    float drawY[2][102];
    float drawZ[2][102];
    s32 drawAlpha[2][102] = { 0 };
    Mtx drawMtx[2][102];
    M678_ITEM *drawItem[2][102] = { NULL };
    float x;
    float y;
    float z;
    float tpLvl;
    float digitW;
    s32 no;
    s32 i;
    s32 j;
    s32 k;
    u8 alpha;
    s32 pauseF;
    s32 time;
    M678_ITEM *blockP;
    M678_ITEM *effP;
    M678_FLASH *flashP;
    HSF_DATA *hsf;
    HSF_MATERIAL *matP;
    HSF_MATERIAL *effMatP;

    pauseF = (omPauseChk() && lbl_1_bss_8 == 1);
    for (i = 0; i < lbl_1_bss_8; i++) {
        works[i] = lbl_1_bss_15C[i]->data;
    }
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_SRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    for (no = 0; no < lbl_1_bss_8; no++) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 102; i++) {
                if (lbl_1_bss_70A8[no][i].type
                    && ((j == 0 && lbl_1_bss_70A8[no][i].state != 5 && lbl_1_bss_70A8[no][i].state != 6)
                        || (j == 1 && (lbl_1_bss_70A8[no][i].state == 5 || lbl_1_bss_70A8[no][i].state == 6)))) {
                    s32 colorTbl[8][3] = {
                        { 128, 128, 128 }, { 128, 16, 16 }, { 124, 124, 8 }, { 16, 96, 16 },
                        { 16, 96, 128 }, { 32, 8, 120 }, { 104, 32, 104 }, { 96, 96, 96 },
                    };
                    s32 flashNo;

                    blockP = &lbl_1_bss_70A8[no][i];
                    x = 60.0f * blockP->x + ((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f;
                    y = -54.0f * (1.5f + (blockP->y - 15.0f));
                    z = 0.0f;
                    alpha = (blockP->unk34 > 0) ? ((blockP->unk34 % 2) ? 0.0f : 255.0f * (1.0f - (float)blockP->unk34 / lbl_1_data_130[no])) : 255.0f;
                    alpha = alpha * blockP->unk8C;
                    x += 60.0f * lbl_1_data_60[no];
                    y += -54.0f * lbl_1_data_68[no];
                    if (blockP->state == 5 && works[no]->state == 1) {
                        float raise = 0.0f;

                        raise = 0.125f * ((works[no]->time > 3) ? 1.0f : works[no]->time / 3.0f);
                        x -= 60.0f * raise;
                        y += -54.0f * raise;
                        z = 8.0f;
                    } else if (blockP->state == 6) {
                        z = 4.0f;
                    }
                    if (lbl_1_bss_0 == 2 && lbl_1_data_1EC == -1 && lbl_1_data_168[no][(s32)(0.5f + blockP->x)] >= 8 && (blockP->state == 0 || blockP->state == 3)) {
                        float ofsX = 0.0f;
                        float ofsY = 0.0f;
                        s32 column = 0.5f + blockP->x;
                        s32 shake[4] = { -1, 0, 1, 0 };
                        s32 interval[5] = { 40, 20, 12, 4, 4 };
                        float power[5] = { 0.0f, 0.0f, 1.5f, 1.5f, 1.5f };
                        s32 shakeTime = lbl_1_bss_14;
                        s32 level = lbl_1_data_168[no][column] - 8;

                        level = (level > 4) ? 4 : level;
                        ofsY = power[level] * (shake[shakeTime % 4] * ((shakeTime % interval[level] < 4) ? 1 : 0) * -54 / 32.0f);
                        x += ofsX;
                        y += ofsY;
                    }
                    flashNo = (blockP->type == 2 && lbl_1_data_E8[no] <= 0) ? 96.0f * ((60 - lbl_1_bss_14 % 60) / 60.0f) : 0.0f;
                    flashNo = 0;
                    drawX[no][i] = x;
                    drawY[no][i] = y;
                    drawZ[no][i] = z;
                    drawAlpha[no][i] = alpha;
                    drawItem[no][i] = blockP;
                    {
                        s32 mdlNo[8] = { -1, 20, 25, 30, 35, -1, 25, 30 };
                        s32 objNo[8] = { -1, 0, 1, 2, 3, -1, 1, 2 };
                        HU3D_MODEL *blockMdlP;
                        s32 mdlOfs;

                        mdlOfs = (blockP->color == 0) ? 0 : blockP->color - 1 + (((blockP->color >= 3 && blockP->color < 5) && lbl_1_bss_8 == 1) && (lbl_1_data_C8[0] >= 60 && lbl_1_data_C8[0] < 80));
                        blockMdlP = &Hu3DData[lbl_1_bss_158->mdlId[mdlOfs + mdlNo[blockP->type]]];
                        hsf = blockMdlP->hsf;
                        matP = hsf->material;
                        for (k = 0; k < hsf->materialNum; k++, matP++) {
                            matP->invAlpha = 1.0f - alpha / 255.0f;
                            if (alpha != 255) {
                                matP->pass = (matP->pass & 0xF0) | 1;
                            } else {
                                matP->pass = matP->pass & 0xF0;
                            }
                        }
                        PSMTXTrans(drawMtx[no][i], x, -27.0f + y, z);
                        PSMTXConcat(*mtx, drawMtx[no][i], drawMtx[no][i]);
                        Hu3DModelObjDrawInit();
                        if (!pauseF && (blockP->color || lbl_1_bss_14 % 2 || (mdlNo[blockP->type] != 20 && mdlNo[blockP->type] != 25 && mdlNo[blockP->type] != 30))) {
                            Hu3DModelObjPtrDraw(lbl_1_bss_158->mdlId[mdlOfs + mdlNo[blockP->type]], lbl_1_bss_E368[objNo[blockP->type]][mdlOfs], drawMtx[no][i]);
                        }
                    }
                }
            }
        }
    }
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    for (no = 0; no < lbl_1_bss_8; no++) {
        s32 glow = 192.0f + 63.0f * ((lbl_1_bss_14 % 30) / 30.0f);

        for (i = 0; i < 102; i++) {
            effP = &lbl_1_bss_70A8[no][i];
            if (effP->type && drawAlpha[no][i] > 0 && (effP->type == 2 || effP->type == 3 || effP->type == 6 || effP->type == 7)) {
                for (j = !(effP->unk84 && (effP->type == 2 || effP->type == 3)); j < 2; j++) {
                    s32 mdlNo = (j == 0) ? ((effP->type == 2) ? 39 : 40) : 37;
                    s32 objNo = (j == 0) ? ((effP->type == 2) ? 6 : 7) : 4;
                    HU3D_MODEL *effMdlP = &Hu3DData[lbl_1_bss_158->mdlId[mdlNo]];
                    HSF_DATA *effHsf = effMdlP->hsf;
                    s32 effAlpha;

                    effMatP = effHsf->material;
                    effAlpha = drawAlpha[no][i];
                    for (k = 0; k < effHsf->materialNum; k++, effMatP++) {
                        effMatP->invAlpha = 1.0f - effAlpha / 255.0f;
                        if (effAlpha != 255) {
                            effMatP->pass = (effMatP->pass & 0xF0) | 1;
                        } else {
                            effMatP->pass = effMatP->pass & 0xF0;
                        }
                    }
                    Hu3DModelObjDrawInit();
                    if (!pauseF) {
                        if (j == 0) {
                            Mtx effMtx;

                            PSMTXCopy(drawMtx[no][i], effMtx);
                            PSMTXScaleApply(effMtx, effMtx, 0.925f, 0.925f, 1.0f);
                            effMtx[0][3] = drawMtx[no][i][0][3];
                            effMtx[1][3] = drawMtx[no][i][1][3];
                            effMtx[2][3] = 1.0f + drawMtx[no][i][2][3];
                            Hu3DModelObjPtrDraw(lbl_1_bss_158->mdlId[mdlNo], lbl_1_bss_E368[objNo][0], effMtx);
                        } else {
                            Hu3DModelObjPtrDraw(lbl_1_bss_158->mdlId[mdlNo], lbl_1_bss_E368[objNo][0], drawMtx[no][i]);
                        }
                    }
                }
            }
        }
    }
    if (lbl_1_bss_0 == 2 && lbl_1_data_1EC == -1) {
        for (no = 0; no < lbl_1_bss_8; no++) {
            s32 glow = 192.0f + 63.0f * ((lbl_1_bss_14 % 30) / 30.0f);

            for (i = 0; i < 102; i++) {
                if (drawAlpha[no][i] && (!drawItem[no][i] || drawItem[no][i]->state != 5) && lbl_1_data_168[no][(s32)(0.5f + lbl_1_bss_70A8[no][i].x)] > 11) {
                    Mtx warnMtx;

                    PSMTXTrans(warnMtx, drawX[no][i], -27.0f + drawY[no][i], 2.0f + drawZ[no][i]);
                    PSMTXConcat(*mtx, warnMtx, warnMtx);
                    Hu3DModelObjDrawInit();
                    if (!pauseF) {
                        Hu3DModelObjPtrDraw(lbl_1_bss_158->mdlId[38], lbl_1_bss_E368[5][0], warnMtx);
                    }
                }
            }
        }
    }
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    for (no = 0; no < lbl_1_bss_8; no++) {
        for (i = 0; i < 204; i++) {
            flashP = &lbl_1_bss_48CC[no][i];
            if (flashP->time && flashP->time <= 40) {
                float flashX = 60.0f * flashP->x + ((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f;
                float flashY = -54.0f * (1.5f + (0.5f + flashP->y - 15.0f));
                GXTexObj texObj;

                GXInitTexObj(&texObj, lbl_1_bss_7C[flashP->time - 1], lbl_1_bss_60, lbl_1_bss_5C, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
                GXLoadTexObj(&texObj, GX_TEXMAP0);
                if (!pauseF) {
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    for (k = 0; k < 4; k++) {
                        GXPosition3f32(flashX + lbl_1_bss_74[texU[k]], flashY + lbl_1_bss_6C[texV[k]], 0.0f);
                        GXColor4u8(255, 255, 255, 255.0f * lbl_1_data_198);
                        GXTexCoord2f32(texU[k], texV[k]);
                    }
                }
            }
        }
    }
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_144].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    for (no = 0; no < lbl_1_bss_8; no++) {
        if (lbl_1_data_1D8[no] > 0) {
            float minX;
            float maxX;
            float minY;
            float maxY;

            time = lbl_1_data_1E0[no] + 1;
            tpLvl = 236.0f * (lbl_1_data_1D8[no] / 120.0f) / 255.0f;
            minX = ((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f;
            maxX = ((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) + 360 - 150.0f;
            minY = 513.0f;
            maxY = -81.0f;
            digitW = (time >= 10) ? 0.5f : 1.0f;
            for (k = 0; k < (time >= 10) + 1; k++) {
                s32 digit = (digitW == 1.0f) ? time : ((k == 0) ? time / 10 % 10 : time % 10);

                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                for (i = 0; i < 4; i++) {
                    GXPosition3f32(((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) + 60.0f * (6.0f * ((digitW == 1.0f) ? texU[i] : 0.5f * k + 0.7f * texU[i] - 0.1f) - 0.5f) - 150.0f, (texV[i] == 0) ? minY : maxY, 5.0f);
                    GXColor4u8(255.0f * tpLvl, 232.0f * tpLvl, 232.0f * tpLvl, 232.0f * tpLvl);
                    GXTexCoord2f32((digit % 5 + texU[i]) * 80 / 400.0f, 128.0f * (0.5f + (digit / 5 + 0.5f * ((texV[i] != 0) ? 1 : -1))) / 256.0f);
                }
            }
        }
    }
}
