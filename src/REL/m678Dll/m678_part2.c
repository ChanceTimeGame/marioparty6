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
                    flash->y -= 0.0f; /* a speed of 0: compiled to the load of the pointer alone */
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
                    memset(lbl_1_bss_70A8[0], 0, 14688);
                    memset(lbl_1_bss_2F88[0], 0, 2856);
                    memset(lbl_1_bss_5BF0[0], 0, 320);
                    memset(lbl_1_bss_66A8[0], 0, 12);
                    memset(lbl_1_bss_6690[0], 0, 12);
                    memset(lbl_1_data_1AC[0], 0, 6);
                    memset(lbl_1_bss_48CC[0], 0, 2448);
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
                        memset(lbl_1_bss_70A8[no], 0, 14688);
                        memset(lbl_1_bss_2F88[no], 0, 2856);
                        memset(lbl_1_bss_5BF0[no], 0, 320);
                        memset(lbl_1_bss_66A8[no], 0, 12);
                        memset(lbl_1_bss_6690[no], 0, 12);
                        memset(lbl_1_data_1AC[no], 0, 6);
                        memset(lbl_1_bss_48CC[no], 0, 2448);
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
