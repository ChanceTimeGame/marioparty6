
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
        s32 sp398[2] = { 0 };
        s32 sp390[2] = { 0 };
        s32 sp388[2] = { 0 };
        s32 sp684[16] = { 0, 50, 100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600, 650, 700, 2147483647 };
        s32 sp374 = 0;
        s32 sp370 = -1;

        for (i = 0; i < lbl_1_bss_8; i++) {
            sp374 += lbl_1_data_108[i] / 4;
        }
        sp374 /= lbl_1_bss_8;
        do {
            sp370++;
        } while (sp684[sp370 + 1] < sp374 * 8);
        for (no = 0; no < lbl_1_bss_8; no++) {
            M678_ITEM *sp1B64[6][30] = { 0 };
            M678_ITEM *sp57C[6] = { 0 };
            M678_ITEM *sp1894[6][30] = { 0 };
            s32 sp564[6] = { 0 };
            M678_ITEM *sp54C[6] = { 0 };
            M678_ITEM *sp1234[102][4] = { 0 };
            s32 sp36C = 0;
            s32 sp360;
            float f18;

            lbl_1_bss_2F80[no] = 0;
            sp388[no] = lbl_1_data_E8[no];
            lbl_1_data_128[no] += (lbl_1_data_128[no] < 0xFFFF && lbl_1_bss_0 != 5);
            sp360 = 0;
            switch (lbl_1_data_80[no]) {
                case 0: {
                    s32 sp10A4[100] = {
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
                            lbl_1_data_98[no] = sp10A4[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];
                        } else {
                            s32 sp644[16] = { 300, 250, 225, 200, 150, 150, 125, 112, 100, 75, 75, 75, 75, 75, 75, 75 };

                            lbl_1_data_98[no] = sp644[sp370];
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
                sp360 = (lbl_1_data_88[no] == 0) ? -1 : 0;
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
                sp360 = (lbl_1_data_88[no] == 0) ? -1 : 0;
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
            if (sp360 >= 1 || sp360 <= -1) {
                s32 sp6C4[6][5] = { 0 };
                s32 sp534[6] = { 0 };
                M678_ITEM *sp51C[6] = { 0 };
                M678_ITEM *sp504[6] = { 0 };
                float f28 = (float)((sp360 >= 1) ? -1 : 1);
                s32 sp35C = -1;

                lbl_1_data_68[no] += f28;
                work[no]->y -= f28;
                work[no]->oldY -= f28;
                for (i = 0; i < 102; i++) {
                    M678_ITEM *sp358 = &lbl_1_bss_70A8[no][i];

                    if (sp358->type != 0) {
                        if (sp358->state != 5 && (!sp51C[(s32)sp358->x] || sp51C[(s32)sp358->x]->y > sp358->y)) {
                            sp51C[(s32)sp358->x] = sp358;
                        }
                        if (sp358->state != 5 && (!sp504[(s32)sp358->x] || sp504[(s32)sp358->x]->y < sp358->y)) {
                            sp504[(s32)sp358->x] = sp358;
                        }
                        if (sp358->state != 5 && sp358->type != 0 && sp358->color != 0) {
                            sp6C4[(s32)sp358->x][sp358->color - 1]++;
                            sp534[(s32)sp358->x]++;
                        }
                        sp358->y -= f28;
                        sp358->unk3C -= f28;
                    }
                }
                {
                    s32 spF14[100] = {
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
                    M678_ITEM *sp4EC[6];
                    s32 sp354;

                    if (lbl_1_bss_8 == 1) {
                        sp354 = spF14[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];
                    } else {
                        sp354 = 4;
                    }
                    for (i = 0, j = 0; i < 102 && j < 6; i++) {
                        if (lbl_1_bss_70A8[no][i].type == 0) {
                            M678_ITEM *sp350 = &lbl_1_bss_70A8[no][i];
                            s32 sp4D8[5] = { 0 };
                            s32 sp34C = 0;
                            s32 sp348 = rand8();

                            for (k = 0; k < sp354; k++) {
                                sp4D8[k] = (((sp51C[j] && k + 1 == sp51C[j]->color) || (sp504[j] && k + 1 == sp504[j]->color))) ? 1 : ((sp534[j] == 0) ? 1 : (s32)(1.0f + 100.0f * (1.0f - (float)sp6C4[j][k] / (float)sp534[j])));
                                sp34C += sp4D8[k];
                            }
                            k = rand8() % sp354;
                            while (1) {
                                k %= sp354;
                                sp348 -= sp4D8[k];
                                if (sp348 <= 0) {
                                    break;
                                }
                                k++;
                            }
                            sp350->type = 1;
                            sp350->color = k + 1;
                            sp350->x = (float)j;
                            sp350->y = 15.0f;
                            sp350->velY = 0.0f;
                            sp350->unk10 = -1;
                            sp350->state = 0;
                            sp350->unk14 = 0;
                            sp350->unk34 = 0;
                            sp350->unk18 = 0;
                            sp350->unk38 = 0;
                            sp350->unk3C = sp350->y;
                            sp350->unk40 = -1;
                            sp350->unk84 = 1;
                            sp350->unk8C = 1.0f;
                            sp4EC[j] = sp350;
                            j++;
                        }
                    }
                    if (j == 6) {
                        for (i = 0; i < 5; i++) {
                            s32 sp344;
                            s32 sp340 = -1;
                            s32 sp33C = 0;
                            s32 sp338 = -1;
                            s32 sp334 = 0;
                            s32 sp330;

                            for (sp344 = 0; sp344 < 6; sp344++) {
                                if (sp4EC[sp344]->color != 0 && sp340 == sp4EC[sp344]->color) {
                                    sp33C++;
                                    if (sp33C >= sp334) {
                                        sp338 = sp340;
                                        sp334 = sp33C;
                                    }
                                } else {
                                    sp340 = sp4EC[sp344]->color;
                                    sp33C = 1;
                                }
                            }
                            if (sp334 < 4) {
                                break;
                            }
                            sp330 = 0;
                            do {
                                sp344 = (s32)(6.0f * ((float)rand8() / 256.0f));
                                sp330++;
                            } while (sp330 < 1024 && sp338 != sp4EC[sp344]->color);
                            sp330 = 0;
                            do {
                                sp340 = (s32)(1.0f + (float)sp354 * ((float)rand8() / 256.0f));
                                sp330++;
                            } while (sp330 < 1024 && (sp338 == sp340 || sp4EC[sp344]->unk44 && sp340 == sp4EC[sp344]->unk44->color || sp4EC[sp344]->unk44 && sp4EC[sp344]->unk44->unk44 && sp340 == sp4EC[sp344]->unk44->unk44->color));
                            sp4EC[sp344]->color = sp340;
                        }
                    }
                    if (j == 6) {
                        lbl_1_data_110[no] -= lbl_1_data_110[no] > 0;
                    }
                    if (lbl_1_bss_66A8[no][1] > 0) {
                        s32 sp32C = 0;

                        for (i = 0; i < j; i++) {
                            sp4EC[i]->type = 4;
                            sp4EC[i]->color = 0;
                        }
                        for (i = 0; i < j && i < lbl_1_bss_5E90[no][0][lbl_1_bss_5E80[no][0]] && sp32C < 1024; i++) {
                            s32 sp328 = rand8() % j;

                            if (sp4EC[sp328]->type == 4) {
                                sp4EC[sp328]->type = 5;
                            } else {
                                i--;
                                sp32C++;
                            }
                        }
                        lbl_1_bss_5E80[no][0]++;
                        lbl_1_bss_5E80[no][0] %= 128;
                        lbl_1_bss_66A8[no][1]--;
                        lbl_1_bss_6690[no][1] = 0;
                        M678_SE_PUSH(no + 24);
                    } else if (lbl_1_bss_8 == 1 && j == 6) {
                        s32 spD84[100] = {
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

                        for (i = 0; i < spD84[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])] && lbl_1_data_E8[no] > 0; i++) {
                            if (lbl_1_data_C8[no] >= 60) {
                                j = (i == 0) ? 0 : 5;
                            } else if (lbl_1_data_C8[no] >= 45) {
                                j = i;
                            } else {
                                k = 0;
                                do {
                                    j = (s32)(6.0f * ((float)rand8() / 256.0f));
                                    k++;
                                } while (sp4EC[j]->type != 1 && k < 384);
                                if (k >= 384) {
                                    continue;
                                }
                            }
                            sp4EC[j]->type = 2;
                            lbl_1_data_E8[no]--;
                        }
                        if (lbl_1_data_118[no] == 0 && lbl_1_data_120[no] == 0 && lbl_1_bss_0 != 5 && lbl_1_bss_45D8.state == 0) {
                            lbl_1_data_120[no] = 1;
                            lbl_1_data_118[no] += 60;
                            lbl_1_data_128[no] = 0;
                            for (i = 0; i < 128; i++) {
                                j = rand8() % 6;
                                if (sp4EC[j]->type == 1) {
                                    sp4EC[j]->type = 3;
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
                        s32 sp604[16] = { 16, 12, 9, 7, 6, 5, 5, 4, 4, 4, 4, 4, 4, 4, 4, 4 };

                        lbl_1_data_100[no] -= 6;
                        while (lbl_1_data_100[no] < 0) {
                            i = 0;
                            do {
                                j = (s32)(6.0f * ((float)rand8() / 256.0f));
                                i++;
                            } while (sp4EC[j]->type != 1 && i < 384);
                            sp4EC[j]->type = (rand8() % 3 != 0) ? 7 : 6;
                            lbl_1_data_100[no] += (s32)((float)sp604[sp370] + (0.5f + ((float)sp604[sp370] * ((float)rand8() / 256.0f) - (float)sp604[sp370] / 2.0f)));
                        }
                    }
                }
            }
            if (lbl_1_bss_8 == 1 && lbl_1_bss_0 == 2) {
                s32 spBF4[100] = {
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
                s32 sp324 = spBF4[((lbl_1_data_C8[no] >= 100) ? 99 : lbl_1_data_C8[no])];

                if (sp324 > 0) {
                    sp324 *= 15;
                    if (lbl_1_bss_4 % sp324 == 0) {
                        lbl_1_bss_66A8[no][2]++;
                    }
                }
            }
            if (lbl_1_data_80[no] == 0 && lbl_1_bss_66A8[no][2] > 0 && lbl_1_data_B8[no] == 0 && lbl_1_bss_0 == 2 && !lbl_1_bss_66F0[no]) {
                float sp4C0[6];

                for (i = 0; i < 6; i++) {
                    sp4C0[i] = 13.875f;
                }
                for (i = 0; i < 102; i++) {
                    if (lbl_1_bss_70A8[no][i].type != 0 && lbl_1_bss_70A8[no][i].state != 5) {
                        sp4C0[(s32)(0.5f + lbl_1_bss_70A8[no][i].x)] -= 1.0f;
                    }
                }
                {
                    M678_ITEM *sp4A8[6];
                    s32 sp490[6] = { 0 };
                    s32 sp418[3] = { 0 };
                    s32 sp320 = 0;

                    for (i = 0; i < 3; i++) {
                        j = (s32)(6.0f * ((float)rand8() / 256.0f));
                        if (sp490[j] != 0 || lbl_1_data_1AC[no][j] != 0) {
                            continue;
                        }
                        sp490[j] = lbl_1_data_1AC[no][j] = 1;
                        sp418[i] = j;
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
                            M678_ITEM *sp31C = &lbl_1_bss_70A8[no][i];

                            sp31C->type = 4;
                            sp31C->color = 0;
                            sp31C->x = (float)sp418[j];
                            sp31C->y = 16.0f;
                            sp31C->velY = -1.0f * ((sqrtf(0.0009765625f + 4.0f * (2.0f * (0.03125f * (4.0f + (sp31C->y - sp4C0[sp418[j]]))))) - 0.03125f) * 0.5f) - 0.03125f;
                            sp31C->unk10 = -1;
                            sp31C->state = 6;
                            sp31C->unk14 = 0;
                            sp31C->unk34 = 0;
                            sp31C->unk18 = 0;
                            sp31C->unk38 = 0;
                            sp31C->unk3C = sp31C->y;
                            sp31C->unk40 = -1;
                            sp31C->unk84 = 1;
                            sp31C->unk8C = 1.0f;
                            sp4A8[j] = sp31C;
                            j++;
                        }
                    }
                    for (i = 0; i < j && i < lbl_1_bss_5E90[no][1][lbl_1_bss_5E80[no][1]] && sp320 < 1024; i++) {
                        s32 sp318 = rand8() % j;

                        if (sp4A8[sp318]->type == 4) {
                            sp4A8[sp318]->type = 5;
                        } else {
                            i--;
                            sp320++;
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
                M678_ITEM *sp314 = &lbl_1_bss_70A8[no][i];
                M678_ITEM *sp310 = 0;
                M678_ITEM *sp30C = 0;

                sp314->group = 0;
                sp314->prev = sp314->next = 0;
                sp314->unk44 = sp314->unk48 = 0;
                if (sp314->type != 0) {
                    sp314->unk14 += sp314->unk14 < 0xFFFF;
                    if (sp314->state != 5 && sp314->state != 6) {
                        for (sp310 = sp57C[(s32)sp314->x]; sp310; sp310 = sp310->unk44) {
                            if (!(sp310->y > sp314->y)) {
                                break;
                            }
                            sp30C = sp310;
                        }
                        sp314->unk44 = sp310;
                        if (sp310) {
                            sp310->unk48 = sp314;
                        }
                        sp314->unk48 = sp30C;
                        if (sp30C) {
                            sp30C->unk44 = sp314;
                        }
                        if (!sp30C) {
                            sp57C[(s32)sp314->x] = sp54C[(s32)sp314->x] = sp314;
                        }
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *sp308 = &lbl_1_bss_70A8[no][i];

                if (sp308->type != 0) {
                    sp308->unk50 = sp308->unk48;
                    sp308->unk4C = sp308->unk44;
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *sp304 = &lbl_1_bss_70A8[no][i];
                M678_ITEM *sp300 = 0;
                M678_ITEM *sp2FC = 0;

                if (sp304->type != 0 && sp304->state == 6) {
                    for (sp300 = sp54C[(s32)sp304->x]; sp300; sp300 = sp300->unk4C) {
                        if (!(sp300->y > sp304->y)) {
                            break;
                        }
                        sp2FC = sp300;
                    }
                    sp304->unk4C = sp300;
                    if (sp300) {
                        sp300->unk50 = sp304;
                    }
                    sp304->unk50 = sp2FC;
                    if (sp2FC) {
                        sp2FC->unk4C = sp304;
                    }
                    if (!sp2FC) {
                        sp54C[(s32)sp304->x] = sp304;
                    }
                }
            }
            for (i = 0; i < 6; i++) {
                M678_ITEM *sp2F8;

                for (sp2F8 = sp54C[i]; sp2F8 && sp2F8->unk4C; sp2F8 = sp2F8->unk4C) {
                }
                sp54C[i] = sp2F8;
            }
            for (i = 0; i < 6; i++) {
                M678_ITEM *sp2F4;

                for (sp2F4 = sp57C[i]; sp2F4; sp2F4 = sp2F4->unk44) {
                    if (sp2F4->state != 2 && sp2F4->state != 5 && sp2F4->state != 6) {
                        if (sp564[i] >= -15 || sp564[i] < 15) {
                            sp1894[i][sp564[i] + 15] = sp2F4;
                        }
                        sp564[i]++;
                    }
                }
            }
            lbl_1_data_C0[no] = 0;
            lbl_1_data_B8[no] = 0;
            for (i = 0; i < 102; i++) {
                M678_ITEM *sp2E8 = &lbl_1_bss_70A8[no][i];

                if (sp2E8->type != 0 && (sp2E8->state == 0 || sp2E8->state == 1) && (sp2E8->state != 5 && sp2E8->state != 6 && sp2E8->y == (float)(s32)sp2E8->y)) {
                    s32 sp2F0 = (s32)sp2E8->x;
                    s32 sp2EC = (s32)(15.0f + sp2E8->y) - 15;

                    if (sp2F0 >= 0 && sp2F0 < 6 && sp2EC >= -15 && sp2EC < 15) {
                        sp1B64[sp2F0][sp2EC + 15] = sp2E8;
                    }
                }
            }
            for (j = 0; j < 102; j++) {
                M678_ITEM *r26 = &lbl_1_bss_70A8[no][j];

                if (r26->type != 0 && r26->state != 5 && r26->state != 6) {
                    for (i = 0; i < 2; i++) {
                        M678_ITEM *r24 = 0;

                        if (i == 0) {
                            if (r26->unk44 && r26->unk44->type != 0 && r26->unk44->y == r26->y - 1.0f && r26->unk44->velY >= r26->velY) {
                                r24 = r26->unk44;
                            }
                        } else if (r26->x < 5.0f) {
                            for (r24 = sp57C[(s32)r26->x + 1]; r24; r24 = r24->unk44) {
                                if (r26 != r24 && 1.0f + r26->x == r24->x && r26->y == r24->y && r26->velY == r24->velY) {
                                    break;
                                }
                            }
                        }
                        if (r24 && r24->type != 0 && r24->state != 5 && r24->state != 6) {
                            if (i == 0) {
                                sp1234[r26->no][0] = r24;
                                sp1234[r24->no][2] = r26;
                            } else {
                                sp1234[r26->no][1] = r24;
                                sp1234[r24->no][3] = r26;
                            }
                            if (r26->color != 0 && r24->color != 0 && r26->color == r24->color && (!r26->group || !r24->group || r26->group != r24->group)) {
                                M678_GROUP *r21 = r26->group;
                                M678_GROUP *r19 = r24->group;
                                M678_GROUP *sp2E4;

                                while (r21 && r21->parent) {
                                    r21 = r21->parent;
                                }
                                while (r19 && r19->parent) {
                                    r19 = r19->parent;
                                }
                                sp2E4 = ((!r21 && !r19)) ? 0 : (!r21 ? r19 : r21);
                                if (r21 && r19 && r21 != r19) {
                                    r19->parent = r21;
                                    r21->last->next = r19->first;
                                    r19->first->prev = r21->last;
                                    r21->last = r19->last;
                                    r21->num = r21->num + r19->num;
                                    r21->unk0C = (r21->unk0C > r19->unk0C) ? r21->unk0C : r19->unk0C;
                                    r21->unk10 = (r21->unk10 < r19->unk10) ? r21->unk10 : r19->unk10;
                                } else if (!sp2E4) {
                                    sp2E4 = &lbl_1_bss_2F88[no][lbl_1_bss_2F80[no]];
                                    sp2E4->parent = 0;
                                    sp2E4->num = 2;
                                    sp2E4->first = r26;
                                    sp2E4->last = r24;
                                    sp2E4->unk0C = (r26->unk18 > r24->unk18) ? r26->unk18 : r24->unk18;
                                    sp2E4->unk10 = 0;
                                    lbl_1_bss_2F80[no] += lbl_1_bss_2F80[no] < 102;
                                    r26->next = r24;
                                    r24->prev = r26;
                                    r26->group = r24->group = sp2E4;
                                    sp2E4->unk0C = (r26->unk18 > sp2E4->unk0C) ? r26->unk18 : ((r24->unk18 > sp2E4->unk0C) ? r24->unk18 : sp2E4->unk0C);
                                } else if (sp2E4 == r21) {
                                    M678_ITEM *sp2E0;

                                    for (sp2E0 = r21->first; sp2E0 && sp2E0 != r24; sp2E0 = sp2E0->next) {
                                    }
                                    if (sp2E0 != r24) {
                                        r21->num = r21->num + 1;
                                        r21->unk0C = (r24->unk18 > r21->unk0C) ? r24->unk18 : r21->unk0C;
                                        r21->last->next = r24;
                                        r24->prev = r21->last;
                                        r24->group = r21;
                                        r21->last = r24;
                                    }
                                } else if (sp2E4 == r19) {
                                    M678_ITEM *sp2DC;

                                    for (sp2DC = r19->first; sp2DC && sp2DC != r26; sp2DC = sp2DC->next) {
                                    }
                                    if (sp2DC != r26) {
                                        r19->num = r19->num + 1;
                                        r19->unk0C = (r19->unk0C > r26->unk18) ? r19->unk0C : r26->unk18;
                                        r19->last->next = r26;
                                        r26->prev = r19->last;
                                        r26->group = r19;
                                        r19->last = r26;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            {
                s32 sp2D8 = 25;

                for (i = 0; i < lbl_1_bss_2F80[no]; i++) {
                    M678_GROUP *sp2D4 = &lbl_1_bss_2F88[no][i];
                    s32 sp2D0 = 0;

                    if (!sp2D4->parent && sp2D4->num >= 5) {
                        M678_ITEM *r25 = sp2D4->first;
                        s32 sp2CC = 0xFFFF;
                        s32 sp2C8 = 0;
                        s32 sp47C[5] = { 0 };
                        s32 sp468[5] = { 6, 8, 12, 20, 18 };

                        while (r25) {
                            if (r25->unk84 == 1) {
                                if (lbl_1_bss_8 == 1 && r25->type == 2) {
                                    lbl_1_data_D0[no]--;
                                    for (j = 0; j < 20; j++) {
                                        if (lbl_1_bss_45FC[0][j].state == 0) {
                                            float sp2C4;
                                            float sp2C0;
                                            float sp2BC;

                                            lbl_1_bss_45FC[0][j].state = 1;
                                            lbl_1_bss_45FC[0][j].time = 0;
                                            lbl_1_bss_45FC[0][j].pos.x = lbl_1_bss_45FC[0][j].base.x = r25->x;
                                            lbl_1_bss_45FC[0][j].pos.y = lbl_1_bss_45FC[0][j].base.y = r25->y + lbl_1_data_68[no];
                                            lbl_1_bss_45FC[0][j].pos.z = lbl_1_bss_45FC[0][j].base.z = 0.0f;
                                            sp2C0 = lbl_1_bss_45FC[0][j].pos.x - 8.3f;
                                            sp2BC = lbl_1_bss_45FC[0][j].pos.y - 12.75f;
                                            sp2C4 = sqrtf(sp2C0 * sp2C0 + sp2BC * sp2BC);
                                            lbl_1_bss_45FC[0][j].timeMax = sp2D8;
                                            sp2D8 += (sp2D8 < 32) ? 3 : 2;
                                            break;
                                        }
                                    }
                                }
                                if (lbl_1_bss_8 == 1 && r25->type == 3) {
                                    lbl_1_data_1D8[no] = 0;
                                    lbl_1_bss_45D8.state = 1;
                                    lbl_1_bss_45D8.time = 0;
                                    lbl_1_bss_45D8.pos.x = lbl_1_bss_45D8.base.x = r25->x;
                                    lbl_1_bss_45D8.pos.y = lbl_1_bss_45D8.base.y = r25->y + lbl_1_data_68[no];
                                    lbl_1_bss_45D8.pos.z = lbl_1_bss_45D8.base.z = 0.0f;
                                    lbl_1_data_128[no] = 0xFFFF;
                                }
                                lbl_1_data_118[no] -= lbl_1_data_118[no] > 0;
                                sp47C[0] = 1;
                                switch (r25->type) {
                                    case 2:
                                    sp47C[1] = 1;
                                    break;
                                    case 3:
                                    sp47C[2] = 1;
                                    break;
                                    case 6:
                                    sp47C[3] = 1;
                                    break;
                                    case 7:
                                    sp47C[4] = 1;
                                    break;
                                }
                                r25->unk84 = 0;
                            }
                            if (r25->unk34 == 0) {
                                float sp368 = r25->x;
                                float sp364 = r25->y;

                                sp2D0++;
                            }
                            sp2C8 = (r25->unk34 > sp2C8) ? r25->unk34 : sp2C8;
                            if (r25->unk34 == 0) {
                                work[no]->unk5C = 1;
                                sp47C[0] = 1;
                            }
                            r25->unk34 = (r25->unk34 == 0) ? 1 : r25->unk34;
                            sp2CC = (sp2CC > r25->unk34) ? r25->unk34 : sp2CC;
                            r25 = r25->next;
                        }
                        if (sp47C[0] != 0) {
                            M678_SE_PUSH(no + 6);
                        }
                        if (sp47C[1] != 0) {
                            M678_SE_PUSH(sp468[1] + no);
                        }
                        if (sp47C[2] != 0) {
                            M678_SE_PUSH(sp468[2] + no);
                        }
                        if (sp47C[3] != 0) {
                            M678_SE_PUSH(sp468[3] + no);
                        }
                        if (sp47C[4] != 0) {
                            M678_SE_PUSH(sp468[4] + no);
                        }
                        r25 = sp2D4->first;
                        sp2D4->unk0C += (sp2C8 == 0) ? 1 : 0;
                        sp2D4->unk10 = sp2CC;
                        while (r25) {
                            r25->unk34 = sp2CC;
                            r25->unk18 = sp2D4->unk0C;
                            if (sp2CC == 1) {
                                for (j = 0; j < 4; j++) {
                                    if (sp1234[r25->no][j] && (sp1234[r25->no][j]->type == 4 || sp1234[r25->no][j]->type == 5) && sp1234[r25->no][j]->unk34 == 0) {
                                        sp1234[r25->no][j]->unk34 = lbl_1_data_130[no];
                                        M678_SE_PUSH(no + 26);
                                    }
                                }
                            }
                            r25 = r25->next;
                        }
                        sp398[no] = 1;
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *sp2B8 = &lbl_1_bss_70A8[no][i];

                if (sp2B8->type != 0 && sp2B8->unk18 > 0) {
                    lbl_1_data_B8[no] = 1;
                }
                if (sp2B8->type != 0 && sp2B8->unk34 > 0) {
                    sp2B8->unk34++;
                    lbl_1_data_C0[no] = 1;
                }
            }
            if (lbl_1_bss_8 >= 2) {
                for (i = 0; i < lbl_1_bss_2F80[no]; i++) {
                    M678_GROUP *sp2B4 = &lbl_1_bss_2F88[no][i];

                    if (!sp2B4->parent && sp2B4->unk10 >= lbl_1_data_130[no] - 1) {
                        M678_ITEM *sp2B0;

                        for (sp2B0 = sp2B4->first; sp2B0; sp2B0 = sp2B0->next) {
                            if (sp2B0->type >= 6 && sp2B0->type <= 7) {
                                s32 sp2AC = (no + (((rand8() % 2 != 0) ? -1 : 1) + lbl_1_bss_8)) % lbl_1_bss_8;
                                s32 sp2A8 = sp2B0->type - 6;

                                if ((lbl_1_bss_5E70[sp2AC][sp2A8] + 1) % 128 != lbl_1_bss_5E80[sp2AC][sp2A8]) {
                                    lbl_1_bss_66A8[sp2AC][sp2A8 + 1]++;
                                    lbl_1_bss_5E90[sp2AC][sp2A8][lbl_1_bss_5E70[sp2AC][sp2A8]] = 0;
                                    lbl_1_bss_5E70[sp2AC][sp2A8]++;
                                    lbl_1_bss_5E70[sp2AC][sp2A8] %= 128;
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
                        HuVecF sp40C;
                        HuVecF sp400;
                        float sp2A4;
                        float sp2A0;
                        float f27;

                        lbl_1_bss_45FC[0][i].time++;
                        f27 = (float)lbl_1_bss_45FC[0][i].time / (float)lbl_1_bss_45FC[0][i].timeMax;
                        sp2A4 = 1.0f - f27;
                        lbl_1_bss_45FC[0][i].pos.x = 8.3f * f27 + sp2A4 * lbl_1_bss_45FC[0][i].base.x;
                        lbl_1_bss_45FC[0][i].pos.y = 12.75f * f27 + sp2A4 * lbl_1_bss_45FC[0][i].base.y;
                        lbl_1_bss_45FC[0][i].pos.z = 1.0f - (f27 - 0.5f) * (f27 - 0.5f) / 0.25f;
                        lbl_1_bss_45FC[0][i].pos.y -= 2.5f * lbl_1_bss_45FC[0][i].pos.z;
                        sp2A0 = 0.666f + lbl_1_bss_45FC[0][i].pos.z;
                        sp40C.x = (float)((lbl_1_bss_8 <= 1) ? 0 : -350) + 60.0f * lbl_1_bss_45FC[0][i].pos.x - 150.0f;
                        sp40C.y = -54.0f * (1.5f + (0.5f + lbl_1_bss_45FC[0][i].pos.y - 15.0f));
                        sp40C.z = 0.0f;
                        Hu3D3Dto2D(&sp40C, 1, &sp400);
                        HuSprPosSet(lbl_1_bss_120, i, sp400.x, sp400.y);
                        HuSprScaleSet(lbl_1_bss_120, i, sp2A0, sp2A0);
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
                        float sp29C;
                        float sp298;
                        float f25;

                        lbl_1_bss_45FC[0][i].time++;
                        f25 = (float)lbl_1_bss_45FC[0][i].time / 6.0f;
                        sp29C = 0.5f * f25 + 0.5f * (1.0f - (1.0f - f25) * (1.0f - f25));
                        sp298 = 0.666f + 3.0f * sp29C;
                        if (lbl_1_bss_45FC[0][i].time <= 6) {
                            HuSprPriSet(lbl_1_bss_120, i, 70);
                            HuSprTPLvlSet(lbl_1_bss_120, i, 0.75f * (1.0f - f25));
                            HuSprScaleSet(lbl_1_bss_120, i, sp298, sp298);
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
                s32 sp294 = lbl_1_bss_45D8.state;

                if (lbl_1_bss_45D8.state == 0) {
                    HuSprAttrSet(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
                } else {
                    HuSprAttrReset(lbl_1_bss_11C, 0, HUSPR_ATTR_DISPOFF);
                }
                if (lbl_1_bss_45D8.state == 1) {
                    HuVecF sp3F4;
                    HuVecF sp3E8;
                    float sp290;
                    float f26;

                    lbl_1_bss_45D8.time++;
                    f26 = (float)lbl_1_bss_45D8.time / 30.0f;
                    sp290 = 1.0f - f26;
                    lbl_1_bss_45D8.pos.x = -4.38f * f26 + lbl_1_bss_45D8.base.x * sp290;
                    lbl_1_bss_45D8.pos.y = 4.0f * f26 + lbl_1_bss_45D8.base.y * sp290;
                    lbl_1_bss_45D8.pos.z = 1.0f - (f26 - 0.5f) * (f26 - 0.5f) / 0.25f;
                    lbl_1_bss_45D8.pos.x -= 2.5f * lbl_1_bss_45D8.pos.z;
                    lbl_1_bss_45D8.pos.y += 4.0f * lbl_1_bss_45D8.pos.z;
                    sp3F4.x = 60.0f * lbl_1_bss_45D8.pos.x + (float)((lbl_1_bss_8 <= 1) ? 0 : -350) - 150.0f;
                    sp3F4.y = -54.0f * (1.5f + (0.5f + lbl_1_bss_45D8.pos.y - 15.0f));
                    sp3F4.z = 0.0f;
                    Hu3D3Dto2D(&sp3F4, 1, &sp3E8);
                    HuSprPosSet(lbl_1_bss_11C, 0, sp3E8.x, sp3E8.y);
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
                if (sp294 == 2) {
                    float sp28C;
                    float sp288;
                    float f24;

                    lbl_1_bss_45D8.time++;
                    f24 = (float)lbl_1_bss_45D8.time / 6.0f;
                    sp28C = 0.5f * f24 + 0.5f * (1.0f - (1.0f - f24) * (1.0f - f24));
                    sp288 = 0.5f + 3.0f * sp28C;
                    if (lbl_1_bss_45D8.time <= 6) {
                        HuSprPriSet(lbl_1_bss_11C, 0, 101);
                        HuSprTPLvlSet(lbl_1_bss_11C, 0, 0.6f * (1.0f - f24));
                        HuSprScaleSet(lbl_1_bss_11C, 0, sp288, sp288);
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
                s32 sp284 = 0;
                M678_ITEM *r23;

                for (r23 = sp57C[i]; r23; r23 = r23->unk44) {
                    if (r23->state != 0) {
                        sp284 = 0;
                    }
                    if (r23->type != 0 && r23->unk34 > 0) {
                        sp398[no] = 1;
                        if (r23->unk34 >= lbl_1_data_130[no]) {
                            r23->unk34 = 0;
                            if (r23->type == 4 || r23->type == 5) {
                                for (k = 0; k < 204; k++) {
                                    if (lbl_1_bss_48CC[no][k].time == 0) {
                                        M678_FLASH*sp280 = &lbl_1_bss_48CC[no][k];

                                        sp280->x = r23->x;
                                        sp280->y = r23->y + lbl_1_data_68[no];
                                        sp280->time = 1;
                                        break;
                                    }
                                }
                            }
                            r23->unk18 = ((r23->group && r23->group->unk0C > r23->unk18)) ? r23->group->unk0C : r23->unk18;
                            r23->type = 0;
                            r23->color = 0;
                            r23->unk14 = 0;
                            sp284++;
                            lbl_1_data_108[no] += lbl_1_data_108[no] < 0x7FFFFFFF;
                            if (r23->unk48) {
                                r23->unk48->unk44 = r23->unk44;
                            }
                            if (r23->unk44) {
                                M678_ITEM *sp27C;

                                for (sp27C = r23->unk44; sp27C; sp27C = sp27C->unk44) {
                                    if (sp27C->type == 0 || sp27C->state != 0 || sp27C->group && sp27C->group == r23->group) {
                                        break;
                                    }
                                    sp27C->unk18 = (sp27C->unk18 > r23->unk18) ? sp27C->unk18 : r23->unk18;
                                }
                                r23->unk44->unk48 = r23->unk48;
                            }
                        }
                    }
                }
            }
            {
                M678_ITEM *sp450[6] = { 0 };

                for (i = 0; i < 6; i++) {
                    for (sp450[i] = sp54C[i]; sp450[i] && sp450[i]->state == 6 && sp450[i]->unk50 && sp450[i]->unk50->unk40 == sp450[i]->unk40; sp450[i] = sp450[i]->unk50) {
                    }
                }
                for (i = 0; i < 102; i++) {
                    M678_ITEM *sp278 = &lbl_1_bss_70A8[no][i];

                    if (sp278->type != 0 && (sp278->state == 0 || sp278->state == 3 || sp278->state == 6 || sp278->state == 4)) {
                        sp278->unk3C = sp278->y;
                        sp278->velY += (sp278->state == 6) ? 0.03125f : 0.015625f;
                        sp278->velY = (sp278->velY >= 0.8f) ? 0.8f : sp278->velY;
                    }
                }
                for (i = 0; i < 102; i++) {
                    M678_ITEM *sp274 = &lbl_1_bss_70A8[no][i];
                    M678_ITEM *sp270;

                    for (sp270 = sp274->unk50; sp270 && sp270->state == 6 && sp270->unk40 != -1 && (sp270->unk40 > sp274->unk40 || sp270->unk40 == 0 && sp274->unk40 + 0 == 0xFFFF); sp270 = sp270->unk50) {
                    }
                    if (sp274->state == 6 && sp274->velY < 0.0f && sp450[(s32)sp274->x] == sp274 && (!sp270 || (sp270->state != 6 || sp270->unk40 != sp274->unk40) && sp270->y - 1.25f > sp274->y)) {
                        M678_ITEM *sp26C = sp274;
                        float f23 = sp274->y - ((sp270 ? sp270->y : 15.0f) - 1.25f);

                        f23 = (f23 > 0.0f) ? 0.0f : -f23;
                        while (sp26C) {
                            if (sp26C->state == 6 && sp26C->unk40 == sp274->unk40) {
                                sp26C->velY += 0.03125f * f23;
                                sp26C->velY = (sp26C->velY > 0.0f) ? 0.0f : sp26C->velY;
                            }
                            sp26C = sp26C->unk4C;
                        }
                    }
                }
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *sp268 = &lbl_1_bss_70A8[no][i];

                if (sp268->type != 0 && (sp268->state == 0 || sp268->state == 3 || sp268->state == 6 || sp268->state == 4)) {
                    sp268->y += sp268->velY;
                }
            }
            k = 0;
            {
                s32 sp264;

                do {
                    sp264 = 0;
                    {
                        s32 spA5C[102] = { 0 };

                        k++;
                        for (i = 0; i < 102; i++) {
                            M678_ITEM *r29 = &lbl_1_bss_70A8[no][i];

                            if (spA5C[i] == 0) {
                                spA5C[i] = 1;
                                if (k < 50 && r29->type != 0 && r29->unk34 > 0 && (r29->state == 0 || r29->state == 3) && r29->group) {
                                    float f30 = 0.0f;
                                    float f22 = r29->velY;
                                    s32 sp260 = r29->state;
                                    s32 sp25C = r29->unk14;
                                    M678_GROUP *sp258;
                                    M678_ITEM *r22;

                                    for (sp258 = r29->group; sp258 && sp258->parent; sp258 = sp258->parent) {
                                    }
                                    for (r22 = sp258->first; r22; r22 = r22->next) {
                                        M678_GROUP *sp254 = 0;
                                        float f20 = (r22->unk48) ? r22->unk48->y : 15.0f;

                                        if (r22->unk48) {
                                            for (sp254 = r22->unk48->group; sp254 && sp254->parent; sp254 = sp254->parent) {
                                            }
                                        }
                                        if (sp254 != sp258 && r22->y > f20 - 1.0f && f20 - 1.0f - r22->y < f30) {
                                            f30 = f20 - 1.0f - r22->y;
                                            if (!r22->unk48) {
                                                f22 = 0.0f;
                                            } else {
                                                f22 = (r22->unk48->velY > r22->velY) ? f22 : r22->unk48->velY;
                                            }
                                        }
                                        spA5C[r22->no] = 1;
                                    }
                                    for (r22 = sp258->first; r22; r22 = r22->next) {
                                        if (f30 < 0.0f) {
                                            if (r22->type == 4 && r22->state == 6) {
                                                M678_SE_PUSH(no + 22);
                                            }
                                            r22->state = 0;
                                            r22->unk14 = (sp260 == 0) ? sp25C : 0;
                                            r22->y = r22->y + f30;
                                            r22->velY = f22;
                                            r22->unk40 = -1;
                                        } else if (f30 > 0.0f && sp260 != 3) {
                                            r22->state = 3;
                                            r22->unk14 = 0;
                                            sp390[no] = 1;
                                        }
                                    }
                                    if (f30 < 0.0f) {
                                        sp264 = 1;
                                    }
                                } else {
                                    if (r29->type != 0 && (r29->state == 0 || r29->state == 3 || r29->state == 6 && r29->velY >= 0.0f)) {
                                        M678_ITEM *r18 = sp57C[(s32)r29->x];
                                        M678_ITEM *sp134;
                                        float f19;

                                        for (r18 = (((r18 && r18 == r29)) ? r18->unk44 : r18); r18 && r18->y >= r29->y && r18->unk44 && ((r18->unk44 != r29 && r18->unk44->y >= r29->y) || r18->unk44 == r29 && r18->unk44->unk44 && r18->unk44->unk44->y >= r29->y); r18 = sp134) {
                                            if (r18->unk44 != r29) {
                                                sp134 = r18->unk44;
                                            } else {
                                                sp134 = r18->unk44->unk44;
                                            }
                                        }
                                        if (r18 && r18->y < r29->y) {
                                            r18 = 0;
                                        }
                                        f19 = r18 ? r18->y : 15.0f;
                                        if (r29->y > f19 - 1.0f) {
                                            s32 sp250 = 0;

                                            if (r29->state == 6) {
                                                M678_ITEM *sp24C;

                                                for (sp24C = (r18 ? r18->unk44 : 0); sp24C; sp24C = sp24C->unk44) {
                                                    if (sp24C != r29 && sp24C->state != 6 && sp24C->unk34 > 0) {
                                                        sp250 = 1;
                                                    }
                                                }
                                            }
                                            if (sp250 != 0) {
                                                r29->velY = -1.0f * ((sqrtf(0.5009765625f) - 0.03125f) * 0.5f) - 0.03125f;
                                            } else {
                                                r29->y = f19 - 1.0f;
                                                sp264 = 1;
                                                if (!r18) {
                                                    r29->velY = 0.0f;
                                                } else {
                                                    r29->velY = (r18->velY > r29->velY) ? r18->velY : r29->velY;
                                                }
                                                if (r29->state == 6) {
                                                    M678_ITEM *sp248 = 0;
                                                    M678_ITEM *sp244 = sp57C[(s32)r29->x];

                                                    while (1) {
                                                        if ((!sp244 || sp244->y < r29->y) && (!sp248 || r29->y <= sp248->y)) {
                                                            if (!sp248) {
                                                                sp57C[(s32)r29->x] = r29;
                                                            }
                                                            r29->unk44 = sp244;
                                                            r29->unk48 = sp248;
                                                            if (sp244) {
                                                                sp244->unk48 = r29;
                                                            }
                                                            if (!sp248) {
                                                                break;
                                                            }
                                                            sp248->unk44 = r29;
                                                            break;
                                                        }
                                                        sp248 = sp244;
                                                        sp244 = sp244->unk44;
                                                    }
                                                    sp264 = 1;
                                                }
                                                r29->unk14 = (r29->state != 0) ? 0 : r29->unk14;
                                                if (r29->type == 4 && r29->state == 6) {
                                                    M678_SE_PUSH(no + 22);
                                                }
                                                r29->state = 0;
                                                r29->velY = 0.0f;
                                                r29->unk40 = -1;
                                            }
                                        } else if (r29->y < f19 - 1.0f && r29->state == 0) {
                                            r29->unk14 = (r29->state != 3) ? 0 : r29->unk14;
                                            r29->state = 3;
                                            r29->velY = 0.015625f;
                                            sp390[no] = 1;
                                        }
                                    }
                                    r29 = r29->unk44;
                                }
                            }
                        }
                    }
                } while (sp264 != 0);
            }
            for (i = 0; i < 6; i++) {
                lbl_1_data_138[no][i] = 0;
                lbl_1_data_168[no][i] = 0;
            }
            for (i = 0; i < 102; i++) {
                M678_ITEM *r20 = &lbl_1_bss_70A8[no][i];

                if (r20->type != 0) {
                    if (r20->type == 2 && r20->unk34 == 0) {
                        sp388[no]++;
                    }
                    if (r20->state != 0 || r20->y != r20->unk3C) {
                        lbl_1_data_C0[no] = 1;
                    }
                    r20->unk38 = (r20->y == r20->unk3C) ? r20->unk38 + 1 : 0;
                    if (r20->state != 5 && r20->unk34 == 0) {
                        lbl_1_data_138[no][(s32)r20->x]++;
                    }
                    if (r20->state == 0 && r20->unk34 == 0) {
                        lbl_1_data_168[no][(s32)r20->x]++;
                    }
                    if (0.0f == r20->velY && r20->state != 5 && r20->state != 6 && (r20->state == 0 || r20->state == 1) && (r20->unk38 >= 2 && r20->unk34 == 0)) {
                        r20->unk18 = 0;
                    }
                }
            }
            {
                s32 sp240 = (s32)Hu3DMotionTimeGet(lbl_1_bss_15C[no]->mdlId[1]);

                Hu3DModelAttrSet(lbl_1_bss_15C[no]->mdlId[1], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(lbl_1_bss_15C[no]->mdlId[1], HU3D_ATTR_DISPOFF);
                if (lbl_1_data_1EC != -1 || lbl_1_bss_0 == 2 && lbl_1_data_F0[no] == 0 && lbl_1_bss_14 % 2 != 0) {
                    Hu3DModelAttrSet(lbl_1_bss_15C[no]->mdlId[1], HU3D_ATTR_DISPOFF);
                }
                switch (work[no]->state) {
                    case 0:
                    sp240 = 4;
                    break;
                    case 1:
                    sp240 = (sp240 > 0) ? sp240 - 1 : sp240;
                    break;
                    case 2:
                    sp240 = (sp240 < 4) ? sp240 + 1 : sp240;
                    break;
                    case 3:
                    case 4:
                    sp240 = work[no]->time + 5;
                    break;
                }
                Hu3DMotionTimeSet(lbl_1_bss_15C[no]->mdlId[1], (float)sp240);
            }
            Hu3DModelPosSet(lbl_1_bss_15C[no]->mdlId[1], 60.0f * (work[no]->x - 0.25f + lbl_1_data_60[no]) + (float)((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f, -54.0f * (1.5f + (0.6f + work[no]->y + lbl_1_data_68[no] - 15.0f)), 20.0f);
            f18 = 0.0f;
            {
                float sp23C = 0.0f;
                float sp238 = 0.0f;
                s32 sp234 = 0;
                float sp230 = 60.0f * (work[no]->x - 0.25f + lbl_1_data_60[no]) + (float)((lbl_1_bss_8 <= 1) ? 0 : ((no == 0) ? -350 : 350)) - 150.0f;
                float sp22C = -54.0f * (1.5f + (0.6f + work[no]->y + lbl_1_data_68[no] - 15.0f));
                float sp228;
                float sp224;
                s32 sp220;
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
                    f18 = lbl_1_rodata_2730[work[no]->time];
                    sp23C = lbl_1_rodata_27A8[work[no]->time];
                    sp238 = (0.0f == lbl_1_rodata_2820[work[no]->time]) ? 0.0f : work[no]->power * (lbl_1_rodata_2820[work[no]->time] - 360.0f);
                } else if (work[no]->state == 3 || work[no]->state == 4) {
                    lbl_1_data_254 = 1.18f;
                    lbl_1_data_258 = -1.0f;
                    f18 = 2.0f * lbl_1_rodata_2898[work[no]->time];
                    sp23C = 2.0f * -lbl_1_rodata_2898[work[no]->time];
                    sp238 = lbl_1_rodata_2910[work[no]->time];
                }
                sp220 = 0;
                sp220 = (s32)sp238;
                sp228 = lbl_1_data_254 * cos(M_PI * (double)sp220 / 180.0) - lbl_1_data_258 * sin(M_PI * (double)sp220 / 180.0) - (lbl_1_data_254 * cos(0.0) - lbl_1_data_258 * sin(0.0));
                sp224 = lbl_1_data_254 * sin(M_PI * (double)sp220 / 180.0) + lbl_1_data_258 * cos(M_PI * (double)sp220 / 180.0) - (lbl_1_data_254 * sin(0.0) + lbl_1_data_258 * cos(0.0));
                Hu3DModelPosSet(lbl_1_bss_15C[no]->mdlId[1], sp230 + 60.0f * (f18 / 256.0f - sp228), sp22C + -54.0f * (sp23C / 256.0f + sp224), 20.0f);
                Hu3DModelRotSet(lbl_1_bss_15C[no]->mdlId[1], 0.0f, 0.0f, (float)-sp220);
            }
            for (i = 0; i < 204; i++) {
                M678_FLASH*sp21C = &lbl_1_bss_48CC[no][i];

                if (sp21C->time != 0) {
                    sp21C->time = sp21C->time + 1;
                    if (sp21C->time >= 40) {
                        sp21C->time = 0;
                    }
                }
            }
            lbl_1_data_1A4[no] += lbl_1_data_1A4[no] < 0x10000000;
            for (i = 0, j = 0, k = 0; i < 6; i++) {
                s32 spFC;
                s32 spF8;

                if (lbl_1_data_168[no][i] > 11) {
                    lbl_1_bss_66C0[no][i]++;
                    j++;
                } else {
                    lbl_1_bss_66C0[no][i] = 0;
                }
                spFC = 1;
                spF8 = 0;
                if (lbl_1_data_19C[no] == 0) {
                    if (lbl_1_data_168[no][i] > 11 - ((lbl_1_bss_8 == 1) ? 0 : 1)) {
                        spF8 = 1;
                    }
                }
                if (spF8 == 0) {
                    s32 spF0 = 0;

                    if (lbl_1_data_19C[no] == 1) {
                        if (lbl_1_data_138[no][i] > 11 - ((lbl_1_bss_8 == 1) ? 0 : 3)) {
                            spF0 = 1;
                        }
                    }
                    if (spF0 == 0) {
                        spFC = 0;
                    }
                }
                k += spFC;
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
            s32 sp218 = 12;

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
                    lbl_1_data_1F0 = HuAudSStreamChanPlay((((lbl_1_bss_8 == 1 && lbl_1_data_C8[0] < 45)) ? 83 : 43), 0);
                    lbl_1_bss_20[0] = 0;
                }
            } else {
                if (lbl_1_bss_8 == 1 && lbl_1_bss_18 == 0 && lbl_1_bss_1C == 0 && lbl_1_bss_0 == 2 && ((lbl_1_data_F0[0] + 59) / 60 <= 10 || (lbl_1_data_F0[0] + 59) / 60 <= 60 && lbl_1_data_19C[0] == 1 && lbl_1_data_1A4[0] > 5)) {
                    lbl_1_bss_18 = 1;
                    lbl_1_bss_1C = 60 / sp218;
                }
                if (lbl_1_bss_8 == 2 && lbl_1_bss_18 == 0 && lbl_1_bss_1C == 0 && lbl_1_bss_0 == 2 && (lbl_1_data_F0[0] < 60 || lbl_1_data_F0[1] < 60 || lbl_1_data_19C[0] == 1 && lbl_1_data_1A4[0] > 3 || lbl_1_data_19C[1] == 1 && lbl_1_data_1A4[1] > 3 || (lbl_1_bss_66F0[0] || lbl_1_bss_66F0[1]))) {
                    lbl_1_bss_18 = 1;
                    lbl_1_bss_1C = 60 / sp218;
                }
                if (lbl_1_bss_8 == 1 && lbl_1_bss_18 == 1 && lbl_1_bss_1C == 0 && (lbl_1_bss_0 == 5 || (lbl_1_data_F0[0] + 59) / 60 > 10 && lbl_1_data_19C[0] == 0 && lbl_1_data_1A4[0] > 60 && (double)lbl_1_bss_20[0] > 43.5)) {
                    lbl_1_bss_18 = 0;
                    lbl_1_bss_1C = 60 / sp218;
                }
                if (lbl_1_bss_8 == 2 && lbl_1_bss_18 == 1 && lbl_1_bss_1C == 0 && lbl_1_data_F0[0] >= 60 && lbl_1_data_F0[1] >= 60 && lbl_1_data_19C[0] == 0 && lbl_1_data_1A4[0] > 60 && lbl_1_data_19C[1] == 0 && lbl_1_data_1A4[1] > 60 && (double)lbl_1_bss_20[0] > 43.5) {
                    lbl_1_bss_18 = 0;
                    lbl_1_bss_1C = 60 / sp218;
                }
                if (lbl_1_bss_1C == 60 / sp218) {
                    if (lbl_1_bss_18 == 0) {
                        HuAudSStreamFadeOut(lbl_1_data_1F4, 1000 / sp218);
                        lbl_1_data_1F4 = -1;
                    } else if (lbl_1_bss_18 == 1) {
                        HuAudSStreamPauseFadeOut(0, 1, 1000 / sp218);
                    }
                } else if (lbl_1_bss_1C == 1) {
                    if (lbl_1_bss_18 == 0) {
                        HuAudSStreamPauseFadeOut(0, 0, 1000 / sp218);
                        lbl_1_bss_20[0] = 0;
                    } else if (lbl_1_bss_18 == 1) {
                        lbl_1_data_1F4 = HuAudSStreamChanPlay((((lbl_1_bss_8 == 1 && lbl_1_data_C8[0] >= 45)) ? 42 : 10), 2);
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
                    s32 sp8CC[100] = {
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
                    s32 sp73C[100] = {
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
                    lbl_1_data_D0[0] = lbl_1_data_D8[0] = lbl_1_data_E8[0] = lbl_1_data_E0[0] = sp8CC[(lbl_1_data_C8[0] >= 100) ? 99 : lbl_1_data_C8[0]];
                    lbl_1_data_130[0] = sp73C[((lbl_1_data_C8[0] >= 100) ? 99 : lbl_1_data_C8[0])];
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
                if (sp388[0] == 0) {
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
                        M678_ITEM *sp214 = &lbl_1_bss_70A8[no][i];

                        if (sp214->type != 0) {
                            sp214->unk8C = 1.0f - (float)(lbl_1_bss_4 - 30) / 40.0f + 0.02f * sp214->y;
                            sp214->unk8C = (sp214->unk8C > 1.0f) ? 1.0f : ((sp214->unk8C < 0.0f) ? 0.0f : sp214->unk8C);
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
                    lbl_1_data_1EC = ((work[0]->unk58 == -1 && work[1]->unk58 == -1)) ? 4 : ((work[1]->unk58 == -1) ? 0 : 1);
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
        s32 sp3D8[2][2] = {
            { -400, -400 },
            { -85, 85 },
        };

        Hu3DModelPosSet(obj->mdlId[no + 5], (float)sp3D8[((lbl_1_bss_8 == 1) ? 0 : 1)][no], -450.0f * (1.0f - (float)lbl_1_data_F0[no] / (float)lbl_1_data_F8[no]), 150.0f);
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
            float f29 = Hu3DMotionTimeGet(obj->mdlId[no + 11]);

            f29 = (f29 < 100.0f) ? 100.0f : ((f29 > 120.0f) ? f29 - 20.0f : f29);
            Hu3DMotionTimeSet(obj->mdlId[no + 11], f29);
            Hu3DModelAttrSet(obj->mdlId[no + 11], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(obj->mdlId[no + 11], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(obj->mdlId[no + 11], 0.3f);
            Hu3DModelAttrReset(obj->mdlId[no + 9], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrSet(obj->mdlId[no + 9], HU3D_MOTATTR_LOOP);
        }
    }
    if (lbl_1_bss_8 == 1) {
        float sp5CC[2][7] = {
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 102.0f, 0.0f },
            { 480.0f, 480.0f, 480.0f, 450.0f, 510.0f, 248.0f, 328.0f },
        };
        float sp434[7] = { 144.0f, 123.0f, 283.0f, 395.0f, 395.0f, 176.0f, 176.0f };
        float sp594[2][7] = {
            { -24.0f, -24.0f, -8.0f, -8.0f, -8.0f, -17.0f, -17.0f },
            { -30.0f, -30.0f, -8.0f, -8.0f, -8.0f, -10.0f, -8.0f },
        };
        float f31 = 1.0f;

        MgScoreValueSet(lbl_1_bss_2B4[0], lbl_1_data_1D0[0] % 10000);
        MgScoreValueSet(lbl_1_bss_2B4[1], lbl_1_bss_5BEC % 10000);
        MgScoreValueSet(lbl_1_bss_2B4[2], (lbl_1_data_C8[0] + 1) % 100);
        MgScoreValueSet(lbl_1_bss_2B4[3], lbl_1_data_D8[0] % 100);
        MgScoreValueSet(lbl_1_bss_2B4[4], lbl_1_data_E0[0] % 100);
        MgScoreValueSet(lbl_1_bss_2B4[5], (lbl_1_data_F0[0] + 59) / 60 % 100);
        for (i = 0; i < 20; i++) {
            if (lbl_1_bss_45FC[0][i].state == 2) {
                float sp210 = 1.0f + 0.333f * (1.0f - (float)lbl_1_bss_45FC[0][i].time / 10.0f);

                f31 = (sp210 > f31) ? sp210 : f31;
            }
        }
        i = 3;
        MgScoreScaleSet(lbl_1_bss_2B4[i], f31, f31);
        MgScorePosSet(lbl_1_bss_2B4[i], 16.0f + (sp5CC[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + sp594[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 16.0f * f31, sp434[i]);
        i = 5;
        f31 = (lbl_1_bss_45D8.state == 2) ? 1.0f + 0.333f * (1.0f - (float)lbl_1_bss_45D8.time / 10.0f) : 1.0f;
        MgScoreScaleSet(lbl_1_bss_2B4[i], f31, f31);
        MgScorePosSet(lbl_1_bss_2B4[i], 16.0f + (sp5CC[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + sp594[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 16.0f * f31, sp434[i]);
        i = 0;
        f31 = (((lbl_1_bss_0 == 5 && lbl_1_bss_4 >= 30) && lbl_1_bss_4 <= 33)) ? 1.0f + 0.05f * (1.0f - (float)(lbl_1_bss_4 - 30) / 3.0f) : 1.0f;
        MgScoreScaleSet(lbl_1_bss_2B4[i], f31, f31);
        MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (sp5CC[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + sp594[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f * f31, sp434[i]);
        i = 1;
        f31 = (lbl_1_bss_34 != 0) ? f31 : 1.0f;
        if (lbl_1_bss_154 >= 8 && lbl_1_bss_34 != 0) {
            float f21;

            lbl_1_bss_54[0]++;
            lbl_1_bss_54[0] %= 17;
            f21 = (lbl_1_bss_54[0] <= 10) ? 1.0f + 0.02f * (float)lbl_1_bss_54[0] : 1.2f - 0.04f * (float)(lbl_1_bss_54[0] - 11);
            f21 = 1.0f + 0.875f * (f21 - 1.0f);
            MgScoreScaleSet(lbl_1_bss_2B4[i], 1.0f, 1.0f);
            MgScoreDigitScaleSet(lbl_1_bss_2B4[i], f21, f21);
            MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (sp5CC[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + sp594[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f, sp434[i]);
        } else {
            MgScoreScaleSet(lbl_1_bss_2B4[i], f31, f31);
            MgScorePosSet(lbl_1_bss_2B4[i], 32.0f + (sp5CC[((lbl_1_bss_8 == 1) ? 0 : 1)][i] + sp594[((lbl_1_bss_8 == 1) ? 0 : 1)][i]) - 32.0f * f31, sp434[i]);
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
                s32 sp380[2];
                s32 sp378[2];

                for (i = 0; i < 2; i++) {
                    HuVecF sp3CC;
                    HuVecF sp3C0;
                    s32 sp3B0[4] = { -1, 1, -1, 1 };
                    s32 sp3A0[4] = { 1, 1, -1, -1 };

                    sp3C0.x = Center.x + (float)(((i == 0) ? -1 : 1) * 120);
                    sp3C0.y = Center.y + (float)(((i == 0) ? 1 : -1) * 108);
                    sp3C0.z = 0.0f;
                    Hu3D3Dto2D(&sp3C0, 1, &sp3CC);
                    sp3CC.x = (float)((s32)((1.0f + sp3CC.x / 0.9f) / 2.0f) * 2);
                    sp3CC.y = (float)((s32)((1.0f + sp3CC.y) / 2.0f) * 2);
                    sp380[i] = (s32)sp3CC.x;
                    sp378[i] = (s32)sp3CC.y;
                    sp3CC.x *= 0.9f;
                    sp3CC.z = CZoom;
                    Hu3D2Dto3D(&sp3CC, 1, &sp3C0);
                    sp3C0.x -= Center.x;
                    sp3C0.y -= Center.y;
                    lbl_1_bss_74[i] = sp3C0.x;
                    lbl_1_bss_6C[i] = sp3C0.y;
                }
                lbl_1_bss_68 = sp380[0];
                lbl_1_bss_64 = sp378[0];
                lbl_1_bss_60 = sp380[1] - lbl_1_bss_68;
                lbl_1_bss_5C = sp378[1] - lbl_1_bss_64;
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