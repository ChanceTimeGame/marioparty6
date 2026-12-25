#include "REL/m678Dll/m678.h"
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
s32 lbl_1_bss_5BEC;
M678_FLASH lbl_1_bss_48CC[2][204];
M678_FLY lbl_1_bss_45FC[2][10];
M678_FLY lbl_1_bss_45D8;
M678_GROUP lbl_1_bss_2F88[2][102];
s32 lbl_1_bss_2F80[2];
M678_GROUP lbl_1_bss_2E0[2][2][102];
s32 lbl_1_bss_2D0[2][2];
MGSCORE *lbl_1_bss_2B4[7];
s32 lbl_1_bss_2A4[4];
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
s32 lbl_1_data_1D0[2] = { 0 };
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

float fn_1_4DEC(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

/* Deal the enemies of a pattern into a player's field */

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
                char other[5][30] = { "pazz_block_jama", "FX_flame1-flame1", "limit-FX_flame2", "pazz_block_STAR", "pazz_block_Watch" };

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
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], posX[(lbl_1_bss_8 == 1) ? 0 : 1][i], (posY[i] + posY[i + 1]) * 0.5f);
            } else if (i != 3) {
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], posX[(lbl_1_bss_8 == 1) ? 0 : 1][i], posY[i]);
            } else {
                MgScoreBoxPosSet(lbl_1_bss_2A4[i - (i > 4)], (posX[(lbl_1_bss_8 == 1) ? 0 : 1][i] + posX[(lbl_1_bss_8 == 1) ? 0 : 1][i + 1]) * 0.5f, posY[i]);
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
