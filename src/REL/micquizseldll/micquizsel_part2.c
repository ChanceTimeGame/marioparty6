#include "REL/micquizseldll/micquizsel_part2.h"

void fn_1_90CC(void) {
}

void fn_1_90D0(void) {
}

u8 fn_1_90D4(void) {
    return lbl_1_bss_1E4->unk1E;
}

u8 fn_1_90E8(void) {
    return lbl_1_bss_1E4->unk20;
}

void fn_1_90FC(s8 player, u16 time, s32 result) {
    lbl_1_bss_1E4->winPlayer = player;
    lbl_1_bss_1E4->unk1C = time;
    lbl_1_bss_1E4->unk18 = result;
}

s32 fn_1_9134(void) {
    return lbl_1_bss_1E4->turnPlayer;
}

s32 fn_1_9148(s32 playerNo) {
    return lbl_1_bss_1E4->playerF[playerNo];
}

/* the time left, 1 to 0 */
float fn_1_9160(void) {
    s32 no;

    if (fn_1_9330() == 2) {
        no = fn_1_90D4() + 1;
    } else if (fn_1_9330() == 5) {
        no = fn_1_90D4() - 1;
    } else {
        no = fn_1_90D4();
    }
    return ((float)lbl_1_bss_22C - (float)lbl_1_bss_224 / (float)lbl_1_bss_228) / (float)lbl_1_data_48[no];
}

void fn_1_92D4(void) {
    HuPrcSleep(120);
}

void fn_1_92F8(void) {
    HuPrcSleep(60);
}

s32 fn_1_931C(void) {
    return lbl_1_bss_1E4->unk50;
}

s32 fn_1_9330(void) {
    return lbl_1_bss_1E4->unk4C;
}

void fn_1_9344(void) {
    lbl_1_bss_1E4->unk54 = 1;
}

void fn_1_935C(void) {
    lbl_1_bss_1E4->unk54 = 0;
}

void fn_1_9374(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(0);
        fn_1_1E64(0, lbl_1_data_A0[lbl_1_bss_1E4->charNo[lbl_1_bss_1E4->turnPlayer]], 0);
        fn_1_1BAC(0x1C000D, 1, 0);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, lbl_1_data_A0[lbl_1_bss_1E4->charNo[lbl_1_bss_1E4->turnPlayer]], 0);
        fn_1_1BAC(0x1C004C, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_9620(u32 mesNum) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1E64(1, mesNum, 0);
        fn_1_1BAC(0x1C0010, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, mesNum, 0);
        fn_1_1BAC(0x1C004F, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_9860(u32 mesNum) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1E64(1, mesNum, 0);
        fn_1_1BAC(0x1C001B, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, mesNum, 0);
        fn_1_1BAC(0x1C0053, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_9AA0(void) {
    OSReport("SSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSScoreMode:%d\n", lbl_1_bss_230);
    if (lbl_1_bss_230 != 2) {
        if (lbl_1_bss_1E4->unk50 == 0) {
            fn_1_1CD0(1);
            fn_1_1BAC(0x1C0030, 1, 1);
        } else {
            fn_1_1CD0(3);
            fn_1_1BAC(0x1C0066, 1, 3);
        }
        fn_1_1DF0();
    }
}

void fn_1_9CCC(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1BAC(0x1C0011, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0050, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_9EC8(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(0);
        fn_1_1BAC(0x1C0019, 1, 0);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0051, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_A0C4(s32 playerNo) {
    if (lbl_1_bss_230 != 2) {
        if (lbl_1_bss_1E4->unk50 == 0) {
            fn_1_1CD0(0);
            fn_1_1E64(0, lbl_1_data_A0[lbl_1_bss_1E4->charNo[playerNo]], 0);
            fn_1_1BAC(0x1C001A, 1, 0);
        } else {
            fn_1_1CD0(3);
            fn_1_1E64(3, lbl_1_data_A0[lbl_1_bss_1E4->charNo[playerNo]], 0);
            fn_1_1BAC(0x1C0052, 1, 3);
        }
        fn_1_1DF0();
    }
}

void fn_1_A368(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1BAC(0x1C001C, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0054, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_A564(u32 mesNum) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(0);
        fn_1_1E64(0, mesNum, 0);
        fn_1_1BAC(0x1C001D, 1, 0);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, mesNum, 0);
        fn_1_1BAC(0x1C0055, 1, 3);
    }
    fn_1_1DF0();
    fn_1_1C80();
}

void fn_1_A7D8(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(2);
        fn_1_1BAC(0x1C0028, 1, 2);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0060, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_A9D4(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1BAC(0x1C0031, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0067, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_ABD0(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(1);
        fn_1_1BAC(0x1C0032, 1, 1);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1C0068, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_ADCC(void) {
    if (lbl_1_bss_230 != 2) {
        if (lbl_1_bss_1E4->unk50 == 0) {
            fn_1_1CD0(0);
            fn_1_1BAC(0x1C0037, 1, 0);
        } else {
            fn_1_1CD0(3);
            fn_1_1BAC(0x1C0072, 1, 3);
        }
        fn_1_1DF0();
    }
}

void fn_1_AFDC(void) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(0);
        fn_1_1BAC(0x1E0002, 1, 0);
    } else {
        fn_1_1CD0(3);
        fn_1_1BAC(0x1E002A, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_B1D8(s32 playerNo) {
    fn_1_1CD0(0);
    fn_1_1BAC(0x1D0014, 1, 0);
    fn_1_1DF0();
    HuPrcSleep(120);
    fn_1_1CD0(1);
    fn_1_1E64(1, lbl_1_data_A0[lbl_1_bss_1E4->charNo[playerNo]], 0);
    fn_1_1BAC(0x1D0004, 1, 1);
    fn_1_1DF0();
}

void fn_1_B434(char *path, s32 mode) {
    lbl_1_bss_204 = mode;
    HuMCInit(0);
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, 88.0f);
    lbl_1_bss_218 = HuMCContextCreate(path);
}

void fn_1_B4A0(s32 mode) {
    lbl_1_bss_204 = mode;
    HuMCInit(0);
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, 88.0f);
    if (mode == 0) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_num");
    } else if (mode == 1) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_num2");
    } else if (mode == 2) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    } else if (mode == 3) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    } else if (mode == 4) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_npc");
    } else if (mode == 5) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_kurabe1");
    } else if (mode == 6) {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_fruit");
    } else {
        lbl_1_bss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    }
}

void fn_1_B60C(void) {
    lbl_1_bss_254 = HuPrcCurrentGet();
}

void fn_1_B638(void) {
    lbl_1_bss_254 = HuPrcCurrentGet();
}

void fn_1_B664(s32 mode) {
    s32 i;
    BOOL retryF;
    HUPROCESS *timeProc;
    HUPROCESS *selProc;

    retryF = FALSE;
    if (mode == 3 || mode == 2) {
        if (lbl_1_bss_220 >= 9) {
            lbl_1_bss_220--;
        }
    } else if (mode == 4) {
        if (lbl_1_bss_220 >= 15) {
            lbl_1_bss_220--;
        }
    }
    lbl_1_bss_208 = 0;
    lbl_1_bss_234 = 0;
    lbl_1_bss_250 = mode;
    lbl_1_bss_24C = 0;
    lbl_1_bss_244 = 0;
    lbl_1_bss_240 = 1;
    lbl_1_bss_4 = 0;
    fn_1_935C();
    lbl_1_bss_1E4->unk16 = lbl_1_bss_248 = fn_1_9134();
    fn_1_EC18(lbl_1_bss_204, lbl_1_bss_248);
    fn_1_12D78();
    fn_1_E8A4(0);
    fn_1_12A6C(0);
    lbl_1_bss_230 = 1;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_208 == 0);
    fn_1_F820(0);
    lbl_1_bss_214 = 0;
    HuPrcVSleep();
    lbl_1_bss_214 = 1;
    HuPrcSleep(30);
    lbl_1_bss_230 = 0;
    fn_1_77FC(1);
    fn_1_12D78();
    fn_1_E8A4(1);
    timeProc = HuPrcChildCreate(fn_1_EE48, 100, 0x1800, 0, lbl_1_bss_254);
    selProc = HuPrcChildCreate(fn_1_E4A8, 100, 0x1800, 0, lbl_1_bss_254);
    fn_1_12A6C(1);
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck()) {
            fn_1_1FC0(1);
        }
        lbl_1_bss_234 = 1;
        lbl_1_bss_23C = fn_1_DF28(lbl_1_bss_248, mode);
        fn_1_12A6C(1);
        lbl_1_bss_234 = 0;
        fn_1_12D78();
        if (HuMCSelWinCheck()) {
            fn_1_1F44();
        }
        if (lbl_1_bss_230 == 2) {
            while (1) {
                HuPrcVSleep();
            }
        }
        fn_1_E8A4(0);
        if (lbl_1_bss_23C == 0) {
            if (lbl_1_bss_244 == 0) {
                fn_1_1A40();
                lbl_1_bss_214 = 2;
                fn_1_77FC(3);
                fn_1_AFDC();
                HuPrcVSleep();
                while (1) {
                    HuPrcVSleep();
                    if (lbl_1_bss_24C != 0) {
                        fn_1_77FC(2);
                        lbl_1_bss_244 = 1;
                        lbl_1_bss_240 = 0;
                        lbl_1_bss_230 = 0;
                        fn_1_12D78();
                        fn_1_E8A4(1);
                        fn_1_F820(2);
                        break;
                    }
                    fn_1_1A40();
                }
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_E8A4(1);
            } else {
                fn_1_ABD0();
                fn_1_92D4();
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_E8A4(1);
            }
        } else if (lbl_1_bss_23C == 1) {
            lbl_1_bss_230 = 1;
            lbl_1_bss_240 = 0;
            if (lbl_1_bss_24C == 0) {
                fn_1_77FC(4);
            }
            fn_1_868C(1);
            lbl_1_bss_238 = 1;
            fn_1_888C(1, fn_1_9330());
            lbl_1_bss_1E4->unk14 = 0;
            goto end;
        } else if (lbl_1_bss_23C == 2) {
            if (fn_1_9330() == 3 && !retryF) {
                fn_1_888C(0, 3);
                lbl_1_bss_230 = 1;
                retryF = TRUE;
                fn_1_B1D8(lbl_1_bss_248);
                HuSprAttrSet(lbl_1_bss_18A, 0, HUSPR_ATTR_DISPOFF);
                fn_1_E8A4(1);
            } else if (!retryF) {
                lbl_1_bss_230 = 1;
                lbl_1_bss_240 = 0;
                fn_1_868C(0);
                fn_1_100E0(mode, 0);
                fn_1_92D4();
                lbl_1_bss_238 = 0;
                lbl_1_bss_1E4->unk14 = 1;
                if (lbl_1_bss_24C == 0) {
                    fn_1_77FC(4);
                }
                break;
            } else {
                lbl_1_bss_230 = 1;
                lbl_1_bss_240 = 0;
                fn_1_868C(0);
                fn_1_100E0(mode, 1);
                fn_1_92F8();
                lbl_1_bss_238 = 0;
                lbl_1_bss_1E4->unk14 = 1;
                if (lbl_1_bss_24C == 0) {
                    fn_1_77FC(4);
                }
                goto end;
            }
        } else if (lbl_1_bss_23C == -2) {
            fn_1_9AA0();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -3) {
            fn_1_ADCC();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -4) {
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        }
    }
    lbl_1_bss_240 = 0;
    if (HuMCSelWinCheck()) {
        fn_1_1FC0(3);
    }
    HuPrcVSleep();
    fn_1_12C7C();
    fn_1_E8A4(2);
    fn_1_12A80(lbl_1_bss_248);
    fn_1_1A40();
    fn_1_F820(2);
    lbl_1_bss_230 = 0;
    HuPrcKill(timeProc);
    fn_1_9EC8();
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_230 == 2) {
            fn_1_9CCC();
            fn_1_92F8();
            lbl_1_bss_238 = 0;
            lbl_1_bss_1E4->unk15 = 2;
            goto end;
        }
        for (i = 0; i < GW_PLAYER_MAX; i++) {
            if (fn_1_9148(i) && i != fn_1_9134() && (HuPadBtnDown[i] & PAD_BUTTON_A)) {
                HuAudFXPlay(0x4F7);
                lbl_1_bss_1E4->unk17 = lbl_1_bss_248 = i;
                lbl_1_bss_230 = 1;
                fn_1_12D78();
                fn_1_E8A4(1);
                fn_1_12A80(fn_1_9134());
                fn_1_12B68(lbl_1_bss_248);
                fn_1_18D4();
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_EC18(lbl_1_bss_204, lbl_1_bss_248);
                goto answer;
            }
        }
    }
answer:
    if (HuMCSelWinCheck()) {
        fn_1_1FC0(4);
    }
    while (1) {
        lbl_1_bss_234 = 1;
        lbl_1_bss_23C = fn_1_DF28(i, mode);
        fn_1_12A6C(1);
        lbl_1_bss_234 = 0;
        if (HuMCSelWinCheck()) {
            fn_1_1F44();
        }
        fn_1_E8A4(0);
        if (lbl_1_bss_23C == 0) {
            fn_1_ABD0();
            fn_1_92D4();
            if (HuMCSelWinCheck()) {
                fn_1_1FC0(4);
            }
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == 1) {
            lbl_1_bss_230 = 1;
            lbl_1_bss_238 = 1;
            fn_1_868C(1);
            lbl_1_bss_1E4->unk15 = 0;
            fn_1_888C(1, fn_1_9330());
            break;
        } else if (lbl_1_bss_23C == 2) {
            lbl_1_bss_230 = 1;
            fn_1_868C(0);
            fn_1_100E0(mode, 1);
            fn_1_92F8();
            lbl_1_bss_238 = 0;
            lbl_1_bss_1E4->unk15 = 1;
            fn_1_888C(1, fn_1_9330());
            break;
        } else if (lbl_1_bss_23C == -2) {
            fn_1_9AA0();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -3) {
            fn_1_ADCC();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -4) {
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        }
    }
end:
    if (HuMCSelWinCheck()) {
        fn_1_1F44();
    }
    fn_1_90FC(lbl_1_bss_248, lbl_1_bss_22C, lbl_1_bss_238);
    fn_1_12A6C(0);
    fn_1_E8A4(0);
    if (lbl_1_bss_238 != 0) {
        fn_1_A7D8();
    } else if (lbl_1_bss_4 == 0) {
        fn_1_1A40();
        fn_1_E8A4(0);
        lbl_1_bss_4 = 1;
        if (mode == 0) {
            fn_1_108C8(lbl_1_bss_220);
        } else if (mode == 1) {
            fn_1_10B40(lbl_1_bss_220);
        } else if (mode == 2) {
            fn_1_10688(lbl_1_data_E8[lbl_1_bss_220]);
        } else if (mode == 3) {
            fn_1_10688(lbl_1_data_E8[lbl_1_bss_220]);
        } else if (mode == 4) {
            fn_1_10688(lbl_1_data_5C[lbl_1_bss_220]);
        } else if (mode == 5) {
            fn_1_10688(lbl_1_data_1CC[lbl_1_bss_220]);
        } else if (mode == 6) {
            fn_1_10688(lbl_1_data_1D4[lbl_1_bss_220]);
        }
    }
    HuPrcSleep(100);
    fn_1_1A40();
    HuPrcSleep(30);
    if (lbl_1_bss_238 != 0) {
        lbl_1_bss_214 = 3;
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_1E4->unk54);
    } else {
        lbl_1_bss_214 = 4;
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_1E4->unk54);
    }
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_CD50(s32 mode) {
    s32 i;
    HUPROCESS *timeProc;
    HUPROCESS *selProc;

    lbl_1_bss_208 = 0;
    lbl_1_bss_234 = 0;
    lbl_1_bss_250 = mode;
    lbl_1_bss_24C = 0;
    lbl_1_bss_244 = 0;
    lbl_1_bss_240 = 1;
    fn_1_935C();
    lbl_1_bss_1E4->unk16 = lbl_1_bss_248 = fn_1_9134();
    fn_1_EC18(lbl_1_bss_204, lbl_1_bss_248);
    fn_1_12D78();
    fn_1_E8A4(0);
    fn_1_12A6C(0);
    fn_1_B638();
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_208 == 0);
    fn_1_F820(0);
    lbl_1_bss_214 = 0;
    HuPrcVSleep();
    lbl_1_bss_214 = 1;
    HuPrcSleep(30);
    lbl_1_bss_230 = 0;
    fn_1_77FC(1);
    fn_1_12D78();
    fn_1_E8A4(1);
    HuPrcChildCreate(fn_1_12724, 100, 0x1800, 0, lbl_1_bss_254);
    timeProc = HuPrcChildCreate(fn_1_F40C, 100, 0x1800, 0, lbl_1_bss_254);
    selProc = HuPrcChildCreate(fn_1_E4A8, 100, 0x1800, 0, lbl_1_bss_254);
    fn_1_12A6C(1);
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck()) {
            fn_1_1FC0(1);
        }
        lbl_1_bss_234 = 1;
        lbl_1_bss_23C = fn_1_DF28(lbl_1_bss_248, mode);
        fn_1_12A6C(1);
        lbl_1_bss_234 = 0;
        fn_1_12D78();
        if (HuMCSelWinCheck()) {
            fn_1_1F44();
        }
        if (lbl_1_bss_230 == 2) {
            while (1) {
                HuPrcVSleep();
            }
        }
        fn_1_E8A4(0);
        if (lbl_1_bss_23C == 0) {
            if (lbl_1_bss_244 == 0) {
                fn_1_12D78();
                fn_1_E8A4(0);
                fn_1_1A40();
                lbl_1_bss_214 = 2;
                fn_1_77FC(3);
                fn_1_AFDC();
                HuPrcVSleep();
                while (1) {
                    HuPrcVSleep();
                    if (lbl_1_bss_24C != 0) {
                        fn_1_77FC(2);
                        lbl_1_bss_244 = 1;
                        lbl_1_bss_240 = 0;
                        lbl_1_bss_230 = 0;
                        fn_1_12D78();
                        fn_1_E8A4(1);
                        fn_1_F820(2);
                        break;
                    }
                    fn_1_1A40();
                }
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_E8A4(1);
            } else {
                fn_1_ABD0();
                fn_1_92D4();
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_E8A4(1);
            }
        } else if (lbl_1_bss_23C == 1) {
            lbl_1_bss_230 = 1;
            lbl_1_bss_240 = 0;
            if (lbl_1_bss_24C == 0) {
                fn_1_77FC(4);
            }
            lbl_1_bss_238 = 1;
            fn_1_888C(1, fn_1_9330());
            lbl_1_bss_1E4->unk14 = 0;
            fn_1_1224C(lbl_1_bss_238, lbl_1_bss_1E4->unk16);
            goto end;
        } else if (lbl_1_bss_23C == 2) {
            fn_1_888C(0, fn_1_9330());
            lbl_1_bss_230 = 1;
            lbl_1_bss_240 = 0;
            lbl_1_bss_238 = 0;
            lbl_1_bss_1E4->unk14 = 1;
            if (lbl_1_bss_24C == 0) {
                fn_1_77FC(4);
            }
            fn_1_1224C(lbl_1_bss_238, lbl_1_bss_1E4->unk16);
            fn_1_92D4();
            break;
        } else if (lbl_1_bss_23C == -2) {
            fn_1_9AA0();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -3) {
            fn_1_ADCC();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -4) {
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        }
    }
    fn_1_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_240 = 0;
    if (HuMCSelWinCheck()) {
        fn_1_1FC0(3);
    }
    HuPrcVSleep();
    fn_1_12C7C();
    fn_1_E8A4(2);
    fn_1_12A80(lbl_1_bss_248);
    fn_1_1A40();
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    fn_1_F820(2);
    lbl_1_bss_230 = 0;
    HuPrcKill(timeProc);
    fn_1_9EC8();
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_230 == 2) {
            fn_1_9CCC();
            fn_1_92F8();
            lbl_1_bss_238 = 0;
            lbl_1_bss_1E4->unk15 = 2;
            goto end;
        }
        for (i = 0; i < GW_PLAYER_MAX; i++) {
            if (fn_1_9148(i) && i != fn_1_9134() && (HuPadBtnDown[i] & PAD_BUTTON_A)) {
                HuAudFXPlay(0x4F7);
                lbl_1_bss_1E4->unk17 = lbl_1_bss_248 = i;
                lbl_1_bss_230 = 1;
                fn_1_12D78();
                fn_1_E8A4(1);
                fn_1_12A80(fn_1_9134());
                fn_1_12B68(lbl_1_bss_248);
                fn_1_18D4();
                fn_1_A0C4(lbl_1_bss_248);
                fn_1_EC18(lbl_1_bss_204, lbl_1_bss_248);
                goto answer;
            }
        }
    }
answer:
    if (HuMCSelWinCheck()) {
        fn_1_1FC0(4);
    }
    while (1) {
        lbl_1_bss_234 = 1;
        lbl_1_bss_23C = fn_1_DF28(i, mode);
        fn_1_12A6C(1);
        lbl_1_bss_234 = 0;
        fn_1_12D78();
        if (HuMCSelWinCheck()) {
            fn_1_1F44();
        }
        fn_1_E8A4(0);
        if (lbl_1_bss_23C == 0) {
            fn_1_ABD0();
            fn_1_92D4();
            if (HuMCSelWinCheck()) {
                fn_1_1FC0(4);
            }
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == 1) {
            lbl_1_bss_230 = 1;
            lbl_1_bss_238 = 1;
            lbl_1_bss_1E4->unk15 = 0;
            fn_1_1224C(lbl_1_bss_238, lbl_1_bss_1E4->unk17);
            break;
        } else if (lbl_1_bss_23C == 2) {
            lbl_1_bss_230 = 1;
            lbl_1_bss_238 = 0;
            lbl_1_bss_1E4->unk15 = 1;
            fn_1_1224C(lbl_1_bss_238, lbl_1_bss_1E4->unk17);
            break;
        } else if (lbl_1_bss_23C == -2) {
            fn_1_9AA0();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -3) {
            fn_1_ADCC();
            fn_1_92D4();
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        } else if (lbl_1_bss_23C == -4) {
            fn_1_A0C4(lbl_1_bss_248);
            fn_1_E8A4(1);
        }
    }
end:
    if (HuMCSelWinCheck()) {
        fn_1_1F44();
    }
    fn_1_90FC(lbl_1_bss_248, lbl_1_bss_22C, lbl_1_bss_238);
    fn_1_12A6C(0);
    fn_1_1A40();
    fn_1_E8A4(0);
    if (lbl_1_bss_238 != 0) {
        lbl_1_bss_214 = 3;
    } else {
        fn_1_92D4();
        lbl_1_bss_214 = 4;
    }
    while (1) {
        HuPrcVSleep();
    }
}

s32 fn_1_DF28(s32 playerNo, s32 mode) {
    u32 mesNum;
    s32 result;
    s32 no;

    if (mode == 0) {
        mesNum = 0x49002C;
    } else if (mode == 1) {
        mesNum = 0x490041;
    } else if (mode == 2) {
        mesNum = 0x490005;
    } else if (mode == 3) {
        mesNum = 0x490005;
    } else if (mode == 4) {
        mesNum = 0x490017;
    } else if (mode == 5) {
        mesNum = 0x490029;
    } else if (mode == 6) {
        mesNum = 0x210018;
    }
    HuMCListenerMQCreate(lbl_1_bss_218, NULL, playerNo);
    HuMCListenerMQWait();
    if (lbl_1_bss_230 == 2) {
        return -1;
    }
    lbl_1_bss_B8 = HuMCCurResponseGet();
    if (lbl_1_bss_B8->result == HUMC_RESPONSE_READY) {
        lbl_1_bss_21C = lbl_1_bss_B8->val;
    } else if (lbl_1_bss_B8->result == HUMC_RESPONSE_DROPPED) {
        return -2;
    } else if (lbl_1_bss_B8->result == HUMC_RESPONSE_ABNORMCOND) {
        return -2;
    } else if (lbl_1_bss_B8->result == HUMC_RESPONSE_OVERLOAD) {
        return -3;
    } else {
        return -2;
    }
    if (HuMCRetypeResponseCheck()) {
        fn_1_12A6C(0);
        fn_1_E8A4(1);
        HuPrcVSleep();
        fn_1_E8A4(1);
        fn_1_10DFC(lbl_1_bss_254);
        no = HuMCRetypeResponse(mesNum);
        if (no == -1) {
            fn_1_E8A4(0);
            fn_1_10DBC();
            fn_1_12A6C(1);
            return -4;
        }
        lbl_1_bss_21C = no;
        fn_1_12A6C(1);
        fn_1_E8A4(0);
    }
    if (HuMCSelWinCheck()) {
        lbl_1_bss_21C--;
    }
    if (lbl_1_bss_21C == 0) {
        return 0;
    }
    if (mode == 0) {
        if (HuMCSelWinCheck()) {
            result = fn_1_E370(lbl_1_bss_21C + lbl_1_bss_20C, lbl_1_bss_220);
        } else {
            result = fn_1_E370(lbl_1_bss_21C, lbl_1_bss_220);
        }
    } else if (mode == 1) {
        if (HuMCSelWinCheck()) {
            result = fn_1_E370(lbl_1_bss_21C + lbl_1_bss_20C, lbl_1_bss_220);
        } else {
            result = fn_1_E370(lbl_1_bss_21C, lbl_1_bss_220);
        }
    } else if (mode == 2) {
        result = fn_1_E370(lbl_1_bss_21C - 1, lbl_1_bss_220);
    } else if (mode == 3) {
        result = fn_1_E370(lbl_1_bss_21C - 1, lbl_1_bss_220);
    } else if (mode == 4) {
        result = fn_1_E370(lbl_1_bss_21C - 1, lbl_1_bss_220);
    } else if (mode == 5) {
        result = fn_1_E370(lbl_1_bss_21C - 1, lbl_1_bss_220);
    } else if (mode == 6) {
        result = fn_1_E370(lbl_1_bss_21C - 1, lbl_1_bss_220);
    }
    return result;
}

s32 fn_1_E370(s32 answer, s32 correct) {
    if (answer == correct) {
        return 1;
    } else {
        return 2;
    }
}

void fn_1_E388(void) {
    float time;
    float base;
    float rot;
    BOOL backF;
    HUSPR_GROUPID grpId = lbl_1_bss_17E;

    time = 0.0f;
    backF = FALSE;
    base = 0.0f;
    while (1) {
        HuPrcVSleep();
        rot = 10.0 * sin(M_PI * time / 180.0);
        HuSprZRotSet(grpId, 0, base + rot);
        if (!backF) {
            time += 3.0f;
            if (time >= 90.0f) {
                time = 90.0f;
                backF = TRUE;
            }
        } else {
            time -= 3.0f;
            if (time <= -90.0f) {
                time = -90.0f;
                backF = FALSE;
            }
        }
    }
}

void fn_1_E4A8(void) {
    BOOL selF = FALSE;

    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_230 == 2) {
            fn_1_E8A4(0);
            continue;
        }
        if (lbl_1_bss_234 == 0) {
            continue;
        }
        if (HuMCSelWinCheck()) {
            if (HuMCSelModeGet() == HUMC_SEL_MODE_RESPONSE) {
                if (!selF) {
                    fn_1_12A6C(0);
                    fn_1_EB68();
                    fn_1_F820(1);
                    fn_1_1FC0(2);
                    fn_1_E8A4(3);
                    if (lbl_1_bss_230 != 2) {
                        lbl_1_bss_230 = 1;
                    }
                    fn_1_18D4();
                    selF = TRUE;
                }
            } else {
                fn_1_EBC8();
                selF = FALSE;
            }
            continue;
        }
        if (HuMCButtonGet()) {
            fn_1_12A6C(0);
            fn_1_EB68();
            fn_1_E8A4(3);
            fn_1_18D4();
            fn_1_F820(1);
            if (lbl_1_bss_230 != 2) {
                lbl_1_bss_230 = 1;
            }
        } else {
            fn_1_EBC8();
        }
        if (HuMCButtonGet()) {
            if (!selF) {
                fn_1_12A6C(0);
                fn_1_EB68();
                selF = TRUE;
            }
        } else {
            selF = FALSE;
        }
    }
}

void fn_1_E8A4(s32 mode) {
    if (mode == 0) {
        if (lbl_1_data_1F8 != mode) {
            lbl_1_data_1F8 = mode;
            HuSprAttrReset(lbl_1_bss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(lbl_1_bss_2D8[0], 0, 1);
            HuSprBankSet(lbl_1_bss_2D8[0], 1, 1);
            fn_1_EB18();
            HuSprScaleSet(lbl_1_bss_2D8[0], 1, 1.0f, 1.0f);
            fn_1_EBC8();
        }
    } else if (mode == 1) {
        if (lbl_1_data_1F8 != mode) {
            lbl_1_data_1F8 = mode;
            HuSprAttrSet(lbl_1_bss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(lbl_1_bss_2D8[0], 0, 0);
            HuSprBankSet(lbl_1_bss_2D8[0], 1, 0);
            fn_1_EAB8();
        }
    } else if (mode == 2) {
        if (lbl_1_data_1F8 != mode) {
            lbl_1_data_1F8 = mode;
            HuSprAttrReset(lbl_1_bss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(lbl_1_bss_2D8[0], 0, 1);
            HuSprBankSet(lbl_1_bss_2D8[0], 1, 1);
        }
    } else if (mode == 3) {
        if (lbl_1_data_1F8 != mode) {
            lbl_1_data_1F8 = mode;
            fn_1_EB18();
            HuSprScaleSet(lbl_1_bss_2D8[0], 1, 1.0f, 1.0f);
        }
    }
}

void fn_1_EAB8(void) {
    if (!lbl_1_bss_10) {
        lbl_1_bss_10 = HuPrcChildCreate(fn_1_87B8, 100, 0x2000, 0, lbl_1_bss_254);
    }
}

void fn_1_EB18(void) {
    if (lbl_1_bss_10) {
        HuPrcKill(lbl_1_bss_10);
        lbl_1_bss_10 = NULL;
    }
}

void fn_1_EB68(void) {
    if (!lbl_1_bss_0) {
        lbl_1_bss_0 = HuPrcChildCreate(fn_1_8464, 100, 0x2000, 0, lbl_1_bss_254);
    }
}

void fn_1_EBC8(void) {
    if (lbl_1_bss_0) {
        HuPrcKill(lbl_1_bss_0);
        lbl_1_bss_0 = NULL;
    }
}

void fn_1_EC18(s32 mode, s32 playerNo) {
    if (mode == 0 || mode == 1) {
        fn_1_ED58(playerNo, mode);
    } else if (mode == 2) {
        lbl_1_bss_210 = (s16)HuMCSelWinItemSet(0x210000, 11, playerNo);
    } else if (mode == 3) {
        lbl_1_bss_210 = (s16)HuMCSelWinItemSet(0x210000, 11, playerNo);
    } else if (mode == 4) {
        lbl_1_bss_210 = (s16)HuMCSelWinItemSet(0x21000B, 7, playerNo);
    } else if (mode == 5) {
        lbl_1_bss_210 = (s16)HuMCSelWinItemSet(0x210036, 3, playerNo);
    } else if (mode == 6) {
        lbl_1_bss_210 = (s16)HuMCSelWinItemSet(0x490076, 9, playerNo);
    }
    HuMCSessionSet(playerNo);
}

void fn_1_ED58(s32 playerNo, s32 mode) {
    u32 mesNum;

    if (mode == 0) {
        if (lbl_1_bss_220 <= 10) {
            mesNum = 0x210051;
            lbl_1_bss_20C = 0;
        } else {
            mesNum = 0x21005C;
            lbl_1_bss_20C = 10;
        }
    } else {
        if (lbl_1_bss_220 <= 10) {
            mesNum = 0x210067;
            lbl_1_bss_20C = 0;
        } else {
            mesNum = 0x210072;
            lbl_1_bss_20C = 10;
        }
    }
    lbl_1_bss_210 = (s16)HuMCSelWinItemSet(mesNum, 11, playerNo);
}

/* time over */
void fn_1_EE48(void) {
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_230 != 2);
    fn_1_F820(1);
    fn_1_77FC(0);
    HuMCListenerMQKill();
    fn_1_9CCC();
    fn_1_92D4();
    lbl_1_bss_238 = 0;
    lbl_1_bss_1E4->unk14 = 2;
    fn_1_90FC(lbl_1_bss_248, lbl_1_bss_22C, lbl_1_bss_238);
    lbl_1_bss_214 = 4;
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_1E4->unk54);
    if (lbl_1_bss_4 == 0) {
        lbl_1_bss_4 = 1;
        fn_1_1A40();
        if (lbl_1_bss_250 == 0) {
            fn_1_108C8(lbl_1_bss_220);
        } else if (lbl_1_bss_250 == 1) {
            fn_1_10B40(lbl_1_bss_220);
        } else if (lbl_1_bss_250 == 2) {
            fn_1_10688(lbl_1_data_E8[lbl_1_bss_220]);
        } else if (lbl_1_bss_250 == 3) {
            fn_1_10688(lbl_1_data_E8[lbl_1_bss_220]);
        } else if (lbl_1_bss_250 == 4) {
            fn_1_10688(lbl_1_data_5C[lbl_1_bss_220]);
        } else if (lbl_1_bss_250 == 5) {
            fn_1_10688(lbl_1_data_1CC[lbl_1_bss_220]);
        } else if (lbl_1_bss_250 == 6) {
            fn_1_10688(lbl_1_data_1D4[lbl_1_bss_220]);
        }
    }
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_1E4->unk54);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_F40C(void) {
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_230 != 2);
    fn_1_F820(1);
    fn_1_77FC(0);
    HuMCListenerMQKill();
    fn_1_1A40();
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    fn_1_9CCC();
    fn_1_92D4();
    lbl_1_bss_238 = 0;
    lbl_1_bss_1E4->unk14 = 2;
    fn_1_90FC(lbl_1_bss_248, lbl_1_bss_22C, lbl_1_bss_238);
    fn_1_92D4();
    lbl_1_bss_214 = 4;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_F820(s32 mode) {
    if (mode == 0) {
        if (lbl_1_data_1FC != mode) {
            lbl_1_data_1FC = mode;
            HuPrcChildCreate(fn_1_F984, 100, 0x1800, 0, lbl_1_bss_254);
        }
    } else if (mode == 1) {
        if (lbl_1_data_1FC != mode) {
            lbl_1_data_1FC = mode;
            HuPrcChildCreate(fn_1_FBFC, 100, 0x1800, 0, lbl_1_bss_254);
        }
    } else if (mode == 2) {
        if (lbl_1_data_1FC != mode) {
            lbl_1_data_1FC = mode;
            HuPrcChildCreate(fn_1_FD0C, 100, 0x1800, 0, lbl_1_bss_254);
        }
    } else if (mode == 3) {
        if (lbl_1_data_1FC != mode) {
            lbl_1_data_1FC = mode;
            HuPrcChildCreate(fn_1_FE04, 100, 0x1800, 0, lbl_1_bss_254);
        }
    }
}

void fn_1_F984(void) {
    float tpLvl;
    float time;
    s32 i;
    float scale;

    HuSprGrpAttrReset(lbl_1_bss_16C[0], HUSPR_ATTR_DISPOFF);
    scale = 0.0f;
    time = 0.0f;
    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
        scale = 2.0 - sin(M_PI * time / 180.0);
        HuSprGrpScaleSet(lbl_1_bss_16C[0], scale, scale);
        time += 4.5f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_16C[0], 1.0f, 1.0f);
    HuSprBankSet(lbl_1_bss_174, 0, 1);
    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprAttrReset(lbl_1_bss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_174, 0, HUSPR_ATTR_DISPOFF);
    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time -= 9.0f;
        if (time <= 45.0f) {
            break;
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_FBFC(void) {
    float tpLvl;
    float time;
    s32 i;

    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = 0.5 * sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time <= 0.0f) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(lbl_1_bss_174, 0, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_174, 0, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_FD0C(void) {
    float tpLvl;
    float time;
    s32 i;

    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = 0.5 * sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprAttrReset(lbl_1_bss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_174, 0, HUSPR_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_FE04(void) {
    float tpLvl;
    float time;
    s32 i;

    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprBankSet(lbl_1_bss_174, 0, 1);
    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprBankSet(lbl_1_bss_174, 0, 0);
    time = 90.0f;
    for (i = 0; i < 3; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time -= 30.0f;
        if (time <= 0.0f) {
            break;
        }
    }
    HuSprAttrReset(lbl_1_bss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_174, 0, HUSPR_ATTR_DISPOFF);
    HuSprSpeedSet(lbl_1_bss_176, 0, 3.0f);
    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = sin(M_PI * time / 180.0);
        HuSprTPLvlSet(lbl_1_bss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_100E0(s32 mode, s32 lastF) {
    u32 mesNum;
    s32 no;

    if (HuMCSelWinCheck()) {
        if (mode == 0 || mode == 1) {
            no = lbl_1_bss_21C + (no = lbl_1_bss_20C - 1);
        } else {
            no = lbl_1_bss_21C - 1;
        }
    } else {
        no = lbl_1_bss_21C - 1;
    }
    switch (mode) {
        case 0:
            mesNum = no + 0x210022;
            break;
        case 1:
            mesNum = no + 0x21003A;
            break;
        case 2:
            mesNum = lbl_1_data_E8[no];
            break;
        case 3:
            mesNum = lbl_1_data_E8[no];
            break;
        case 4:
            mesNum = lbl_1_data_5C[no];
            break;
        case 5:
            mesNum = lbl_1_data_1CC[no];
            break;
        case 6:
            mesNum = lbl_1_data_1D4[no];
            break;
    }
    if (lastF == 0) {
        fn_1_9620(mesNum);
    } else {
        fn_1_9860(mesNum);
    }
}

void fn_1_10688(u32 mesNum) {
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(2);
        fn_1_1E64(2, mesNum, 0);
        fn_1_1BAC(0x1C001D, 1, 2);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, mesNum, 0);
        fn_1_1BAC(0x1C0055, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_108C8(s32 no) {
    if (no == 0) {
    }
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(2);
        fn_1_1E64(2, lbl_1_data_12C[no - 1], 0);
        fn_1_1BAC(0x1C001D, 1, 2);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, lbl_1_data_12C[no - 1], 0);
        fn_1_1BAC(0x1C0055, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_10B40(s32 no) {
    if (no == 0) {
    }
    if (lbl_1_bss_1E4->unk50 == 0) {
        fn_1_1CD0(2);
        fn_1_1E64(2, lbl_1_data_17C[no - 1], 0);
        fn_1_1BAC(0x1C001D, 1, 2);
    } else {
        fn_1_1CD0(3);
        fn_1_1E64(3, lbl_1_data_17C[no - 1], 0);
        fn_1_1BAC(0x1C0055, 1, 3);
    }
    fn_1_1DF0();
}

void fn_1_10DB8(void) {
}

void fn_1_10DBC(void) {
    HuPrcChildCreate(fn_1_10E84, 100, 0x1800, 0, lbl_1_bss_254);
}

void fn_1_10DFC(HUPROCESS *parent) {
    if (lbl_1_data_208 != HUWIN_NONE) {
        HuPrcChildCreate(fn_1_10E4C, 100, 0x1800, 0, parent);
    }
}

void fn_1_10E4C(void) {
    HuWinKill(lbl_1_data_208);
    lbl_1_data_208 = HUWIN_NONE;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_10E84(void) {
    HuVec2f size;

    HuWinMesMaxSizeGet(1, &size, 0x1C003A);
    if (lbl_1_data_208 != HUWIN_NONE) {
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
    lbl_1_data_208 = HuWinExCreateFrame(-10000.0f, 200.0f, size.x, size.y, -1, 0);
    HuWinExOpen(lbl_1_data_208);
    HuWinMesSpeedSet(lbl_1_data_208, 0);
    HuWinAttrSet(lbl_1_data_208, 0x800);
    HuWinMesSet(lbl_1_data_208, 0x1C003A);
    HuWinMesWait(lbl_1_data_208);
    HuPrcSleep(180);
    if (lbl_1_data_208 != HUWIN_NONE) {
        HuWinExClose(lbl_1_data_208);
        HuWinKill(lbl_1_data_208);
        lbl_1_data_208 = HUWIN_NONE;
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_10FD0(void) {
    lbl_1_bss_230 = 1;
    lbl_1_bss_22C = lbl_1_data_48[fn_1_90D4()];
    if (fn_1_9330() == 2) {
        lbl_1_bss_22C = lbl_1_data_48[fn_1_90D4() + 1];
    } else if (fn_1_9330() == 5) {
        lbl_1_bss_22C = lbl_1_data_48[fn_1_90D4() - 1];
    } else {
        lbl_1_bss_22C = lbl_1_data_48[fn_1_90D4()];
    }
    if (fn_1_9330() == 4) {
        lbl_1_bss_228 = 900 / lbl_1_bss_22C;
    } else {
        lbl_1_bss_228 = 1800 / lbl_1_bss_22C;
    }
    lbl_1_bss_224 = 0;
    fn_1_11278(lbl_1_bss_22C);
}

s32 fn_1_11198(void) {
    if (lbl_1_bss_230 == 0) {
        lbl_1_bss_224++;
        if (lbl_1_bss_224 >= lbl_1_bss_228) {
            HuAudFXPlay(0x4F5);
            lbl_1_bss_22C--;
            lbl_1_bss_224 = 0;
            fn_1_11278(lbl_1_bss_22C);
            if (lbl_1_bss_22C <= 0) {
                lbl_1_bss_230 = 2;
            }
        }
    }
    return lbl_1_bss_230;
}

void fn_1_11278(s32 time) {
    s32 ten;
    s32 one;

    if (time >= 0) {
        ten = time / 10;
        one = time - ten * 10;
        HuSprBankSet(lbl_1_bss_16C[0], 0, ten);
        HuSprBankSet(lbl_1_bss_16C[0], 1, one);
    }
}

s32 fn_1_11308(s32 min, s32 max) {
    return min + frandmod(max - min);
}

BOOL fn_1_11344(s32 per) {
    s32 value = frandmod(100);

    if (per == 0) {
        return FALSE;
    }
    if (value < per) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_113A4(s32 charNo, s32 itemNo) {
    s32 type = frandmod(3);
    s32 mode = lbl_1_bss_214;

    fn_1_12120();
    lbl_1_bss_214 = 5;
    fn_1_9344();
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_1E4->unk54);
    lbl_1_bss_214 = mode;
    HuPrcSleep(60);
    fn_1_1CD0(3);
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
        fn_1_1E64(3, lbl_1_data_A0[charNo], 1);
        fn_1_1BAC(0x1E003F, 1, 3);
        fn_1_1DF0();
    } else if (type == 1) {
        fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
        fn_1_1BAC(0x1E0040, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1BAC(0x1E0041, 1, 3);
        fn_1_1DF0();
    } else {
        fn_1_1BAC(0x1E0042, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1E64(3, lbl_1_data_A0[charNo], 0);
        fn_1_1BAC(0x1E0043, 1, 3);
        fn_1_1DF0();
    }
}

void fn_1_117FC(s32 charNo, s32 itemNo) {
    s32 type = frandmod(4);

    if (type != 0) {
        s32 mode = lbl_1_bss_214;

        fn_1_12120();
        lbl_1_bss_214 = 5;
        fn_1_9344();
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_1E4->unk54);
        lbl_1_bss_214 = mode;
        HuPrcSleep(60);
    }
    fn_1_1CD0(3);
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
        fn_1_1BAC(0x1E0044, 1, 3);
    } else if (type == 1) {
        fn_1_1E64(3, lbl_1_data_A0[charNo], 0);
        fn_1_1BAC(0x1E0045, 1, 3);
    } else if (type == 2) {
        fn_1_1BAC(0x1E0046, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1BAC(0x1E0047, 1, 3);
        fn_1_1DF0();
    } else {
        fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
        fn_1_1BAC(0x1E0048, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1BAC(0x1E0049, 1, 3);
        fn_1_1DF0();
    }
    fn_1_1DF0();
}

void fn_1_11C68(s32 charNo, s32 itemNo) {
    s32 type = frandmod(2);

    if (type != 0) {
        s32 mode = lbl_1_bss_214;

        fn_1_12120();
        lbl_1_bss_214 = 5;
        fn_1_9344();
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_1E4->unk54);
        lbl_1_bss_214 = mode;
        HuPrcSleep(60);
    }
    fn_1_1CD0(3);
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
        fn_1_1E64(3, lbl_1_data_A0[charNo], 1);
        fn_1_1BAC(0x1E004A, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1BAC(0x1E004B, 1, 3);
        fn_1_1DF0();
    } else {
        fn_1_1BAC(0x1E004C, 1, 3);
        fn_1_1DF0();
        fn_1_92D4();
        fn_1_1BAC(0x1E004D, 1, 3);
        fn_1_92D4();
    }
}

void fn_1_11FB0(s32 itemNo) {
    fn_1_1CD0(3);
    fn_1_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    fn_1_1E64(3, lbl_1_data_1D4[itemNo], 0);
    fn_1_1BAC(0x1E004F, 1, 3);
    fn_1_1DF0();
}

void fn_1_12120(void) {
    fn_1_1CD0(3);
    fn_1_1BAC(0x1E003E, 1, 3);
    fn_1_1DF0();
}

s32 fn_1_12238(void) {
    return lbl_1_bss_21C - 1;
}

void fn_1_1224C(s32 correctF, s32 playerNo) {
    fn_1_1A40();
    HuPrcSleep(30);
    if (correctF) {
        fn_1_113A4(lbl_1_bss_1E4->charNo[playerNo], lbl_1_bss_21C - 1);
        fn_1_868C(1);
        HuAudFXPlay(0x3CB);
        fn_1_129C8(3, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_92D4();
    } else {
        if (fn_1_12850(lbl_1_bss_21C - 1)) {
            s32 no = fn_1_12800(lbl_1_bss_21C - 1);

            if (lbl_1_bss_258[no].unk4 != 0) {
                fn_1_11C68(lbl_1_bss_1E4->charNo[playerNo], lbl_1_bss_21C - 1);
            } else {
                fn_1_117FC(lbl_1_bss_1E4->charNo[playerNo], lbl_1_bss_21C - 1);
            }
        } else {
            fn_1_11FB0(lbl_1_bss_21C - 1);
        }
        fn_1_868C(0);
        fn_1_129C8(6, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_92D4();
    }
}

/* the steps of the host's walk */
void fn_1_12724(void) {
    float time;
    HU3D_MOTIONID motId;

    while (1) {
        HuPrcVSleep();
        time = Hu3DMotionTimeGet(lbl_1_bss_82);
        motId = Hu3DMotionIDGet(lbl_1_bss_82);
        if (motId == lbl_1_bss_74[6]) {
            if (20.0f == time || 55.0f == time) {
                HuAudFXPlay(0x3C9);
            }
        } else if (motId == lbl_1_bss_74[2]) {
            if (10.0f == time || 60.0f == time) {
                HuAudFXPlay(0x3C9);
            }
        }
    }
}

s32 fn_1_12800(s32 itemNo) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == lbl_1_bss_258[i].unk0) {
            return i;
        }
    }
    return -1;
}

BOOL fn_1_12850(s32 itemNo) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == lbl_1_bss_258[i].unk0 && lbl_1_bss_258[i].unkC == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_128BC(void) {
    s32 i;

    lbl_1_bss_82 = Hu3DModelCreateData(0xA40079);
    for (i = 0; i < 7; i++) {
        lbl_1_bss_74[i] = Hu3DJointMotionData(lbl_1_bss_82, lbl_1_data_0[i]);
    }
    Hu3DModelAttrSet(lbl_1_bss_82, HU3D_MOTATTR_LOOP);
    fn_1_129C8(0, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_82, 0.0f, 0.0f, -410.0f);
}

void fn_1_129C8(s32 no, float time, u32 attr) {
    HU3D_MOTIONID motId = Hu3DMotionIDGet(lbl_1_bss_82);

    if (motId != lbl_1_bss_74[no]) {
        Hu3DMotionShiftSet(lbl_1_bss_82, lbl_1_bss_74[no], 0.0f, time, attr);
    }
}

void fn_1_12A6C(s32 flag) {
    lbl_1_bss_1E4->unk5C = flag;
}

void fn_1_12A80(s32 playerNo) {
    float scale;
    float time;
    s16 memberNo = playerNo + 4;

    time = 90.0f;
    while (1) {
        HuPrcVSleep();
        scale = sin(M_PI * time / 180.0);
        HuSprScaleSet(lbl_1_bss_2D8[0], memberNo, scale, scale);
        time += 9.0f;
        if (time >= 180.0f) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_2D8[0], memberNo, HUSPR_ATTR_DISPOFF);
}

void fn_1_12B68(s32 playerNo) {
    float scale;
    float time;
    s16 memberNo = playerNo + 4;

    time = 0.0f;
    HuSprScaleSet(lbl_1_bss_2D8[0], memberNo, 0.0f, 0.0f);
    HuSprAttrReset(lbl_1_bss_2D8[0], memberNo, HUSPR_ATTR_DISPOFF);
    while (1) {
        HuPrcVSleep();
        scale = sin(M_PI * time / 180.0);
        HuSprScaleSet(lbl_1_bss_2D8[0], memberNo, scale, scale);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
}

void fn_1_12C7C(void) {
    float scale;
    float time;

    time = 0.0f;
    HuSprScaleSet(lbl_1_bss_2D8[0], 3, 0.0f, 0.0f);
    HuSprAttrReset(lbl_1_bss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
    while (1) {
        HuPrcVSleep();
        scale = sin(M_PI * time / 180.0);
        HuSprScaleSet(lbl_1_bss_2D8[0], 3, scale, scale);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
}

void fn_1_12D78(void) {
    float scale;
    float time;

    time = 90.0f;
    while (1) {
        HuPrcVSleep();
        scale = sin(M_PI * time / 180.0);
        HuSprScaleSet(lbl_1_bss_2D8[0], 3, scale, scale);
        time += 9.0f;
        if (time >= 180.0f) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
}

/* the voice of a message; the first three and the 15th seat speak from the left */
void fn_1_12E48(s32 unused, u32 mesNum, s16 voiceNo) {
    s32 mesNumTbl[20] = {
        0x1C0000, 0x1C0006, 0x1C000C, 0x1C001E, 0x1C0022, 0x1C0023, 0x1C0024, 0x1C0025,
        0x1C0027, 0x1C0028, 0x1C0036, 0x1C0039, 0x1C003A, 0x1F0028, 0x1F0029, 0x1F002A,
        0x1F002C, 0x1F002D, 0x220000, -1,
    };
    s32 seIdTbl[17] = {
        0x3B6, 0x3B7, 0x3B8, 0x3AE, 0x3AF, 0x3B0, 0x3CB, 0x3CC,
        0x3CD, 0x3CE, 0x3CF, 0x3D0, 0x3D1, 0x3D2, 0x3BA, 0x3B2,
        -1,
    };
    s16 i;

    voiceNo--;
    i = 0;
    while (1) {
        if (mesNumTbl[i] == -1) {
            HuAudFXPlay(seIdTbl[voiceNo]);
            break;
        }
        if (mesNum == mesNumTbl[i]) {
            if (voiceNo == 0 || voiceNo == 1 || voiceNo == 2 || voiceNo == 14) {
                HuAudFXPlayPan(seIdTbl[voiceNo], 48);
            } else if (voiceNo == 3 || voiceNo == 4 || voiceNo == 5 || voiceNo == 15) {
                HuAudFXPlayPan(seIdTbl[voiceNo], 80);
            }
            break;
        }
        i++;
    }
}
