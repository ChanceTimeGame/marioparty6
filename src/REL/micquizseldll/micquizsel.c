#include "REL/micquizseldll/micquizsel.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
HUSPR_GROUPID lbl_1_bss_2D8[6]; /* [0]: the answer timer with the player's face */
MICQUIZ_ENTRY lbl_1_bss_258[8];
HUPROCESS *lbl_1_bss_254; /* the quiz's main process, parent of the effects */
s32 lbl_1_bss_250;
s32 lbl_1_bss_24C;
s32 lbl_1_bss_248;
s32 lbl_1_bss_244;
s32 lbl_1_bss_240;
s32 lbl_1_bss_23C;
s32 lbl_1_bss_238;
s32 lbl_1_bss_234;
s32 lbl_1_bss_230;
s32 lbl_1_bss_22C;
s32 lbl_1_bss_228;
s32 lbl_1_bss_224;
s32 lbl_1_bss_220;
s32 lbl_1_bss_21C;
HUMC_CONTEXTID lbl_1_bss_218;
s32 lbl_1_bss_214;
HUWINID lbl_1_bss_210;
s32 lbl_1_bss_20C;
s32 lbl_1_bss_208;
s32 lbl_1_bss_204;
HUSPR_GROUPID lbl_1_bss_1F8[6];
s32 lbl_1_bss_1F4; /* the music */
float lbl_1_bss_1F0; /* position of the panel bss_178 */
float lbl_1_bss_1EC;
s32 lbl_1_bss_1E8; /* whether that panel is on the screen */
MICQUIZ_WORK *lbl_1_bss_1E4;
ANIMDATA *lbl_1_bss_1E0;
ANIMDATA *lbl_1_bss_1D8[2];
ANIMDATA *lbl_1_bss_1D4;
ANIMDATA *lbl_1_bss_1D0;
ANIMDATA *lbl_1_bss_1CC;
ANIMDATA *lbl_1_bss_1C8;
ANIMDATA *lbl_1_bss_1C4;
ANIMDATA *lbl_1_bss_1C0;
ANIMDATA *lbl_1_bss_1BC;
ANIMDATA *lbl_1_bss_1B8;
HUSPR_GROUPID lbl_1_bss_1B4;
ANIMDATA *lbl_1_bss_1B0;
ANIMDATA *lbl_1_bss_1AC;
ANIMDATA *lbl_1_bss_1A8;
ANIMDATA *lbl_1_bss_1A4;
ANIMDATA *lbl_1_bss_1A0;
ANIMDATA *lbl_1_bss_19C;
ANIMDATA *lbl_1_bss_198;
ANIMDATA *lbl_1_bss_194;
ANIMDATA *lbl_1_bss_18C[2];
HUSPR_GROUPID lbl_1_bss_18A;
HUSPR_GROUPID lbl_1_bss_180[5];
HUSPR_GROUPID lbl_1_bss_17E;
HUSPR_GROUPID lbl_1_bss_17C;
HUSPR_GROUPID lbl_1_bss_17A;
HUSPR_GROUPID lbl_1_bss_178;
HUSPR_GROUPID lbl_1_bss_176;
HUSPR_GROUPID lbl_1_bss_174;
HUSPR_GROUPID lbl_1_bss_172;
HUSPR_GROUPID lbl_1_bss_16C[3];
ANIMDATA *lbl_1_bss_15C[4];
ANIMDATA *lbl_1_bss_158;
ANIMDATA *lbl_1_bss_154;
ANIMDATA *lbl_1_bss_150;
ANIMDATA *lbl_1_bss_14C;
s32 lbl_1_bss_148; /* the camera the pause screen is drawn with */
ANIMDATA *lbl_1_bss_144;
HUSPR_GROUPID lbl_1_bss_140;
ANIMDATA *lbl_1_bss_130[4];
HUSPR_GROUPID lbl_1_bss_128[4];
ANIMDATA *lbl_1_bss_F8[4][3];
HUSPR_GROUPID lbl_1_bss_E0[4][3];
ANIMDATA *lbl_1_bss_DC;
HUSPR_GROUPID lbl_1_bss_D8;
ANIMDATA *lbl_1_bss_C8[4];
HUSPR_GROUPID lbl_1_bss_C0[4];
MGSCORE *lbl_1_bss_B8[2]; /* pause screen: the question, the number of questions */
HUWINID lbl_1_bss_B6;
HUWINID lbl_1_bss_B4;
HUPROCESS *lbl_1_bss_B0; /* fn_1_2700, the pause watcher */
s32 lbl_1_bss_AC;
s32 lbl_1_bss_A8;
ANIMDATA *lbl_1_bss_A4;
ANIMDATA *lbl_1_bss_A0;
HUSPR_GROUPID lbl_1_bss_9C; /* "right" mark */
HUSPR_GROUPID lbl_1_bss_9A; /* "wrong" mark */
HUWINID lbl_1_bss_92[4];
HUWINID lbl_1_bss_90;
HUWINID lbl_1_bss_8E;
HUWINID lbl_1_bss_8C;
HUWINID lbl_1_bss_8A;
HUWINID lbl_1_bss_88;
HUWINID lbl_1_bss_86; /* the open window */
HUSPR_GROUPID lbl_1_bss_84; /* the mark fn_1_8728 blinks */
HU3D_MODELID lbl_1_bss_82;
HU3D_MOTIONID lbl_1_bss_74[7];
HUPROCESS *lbl_1_bss_4C[10];
HUPROCESS *lbl_1_bss_24[10]; /* unused */
OMOBJMAN *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
float lbl_1_bss_18; /* scroll of the pause screen's background */
ANIMDATA *lbl_1_bss_14;
HUPROCESS *lbl_1_bss_10;
HUPROCESS *lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
HUPROCESS *lbl_1_bss_0;

u32 lbl_1_data_0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 };
u32 lbl_1_data_1C[11] = { 0x9B0000, 0x9B0001, 0x9B0002, 0x9B0003, 0x9B0004, 0x9B0005, 0x9B0006, 0x9B0007, 0x9B0008, 0x9B0009, 0x9B000A };
s32 lbl_1_data_48[5] = { 10, 20, 30, 40, 50 };
u32 lbl_1_data_5C[17] = { 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x490016 };
u32 lbl_1_data_A0[18] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0x490016 };
u32 lbl_1_data_E8[17] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0x490016 };
u32 lbl_1_data_12C[20] = { 0x210022, 0x210023, 0x210024, 0x210025, 0x210026, 0x210027, 0x210028, 0x210029, 0x21002A, 0x21002B, 0x21002C, 0x21002D, 0x21002E, 0x21002F, 0x210030, 0x210031, 0x210032, 0x210033, 0x210034, 0x210035 };
u32 lbl_1_data_17C[20] = { 0x21003A, 0x21003B, 0x21003C, 0x21003D, 0x21003E, 0x21003F, 0x210040, 0x210041, 0x210042, 0x210043, 0x210044, 0x210045, 0x210046, 0x210047, 0x210048, 0x210049, 0x21004A, 0x21004B, 0x21004C, 0x21004D };
u32 lbl_1_data_1CC[2] = { 0x210037, 0x210038 };
u32 lbl_1_data_1D4[8] = { 0x210019, 0x21001A, 0x21001B, 0x21001C, 0x21001D, 0x21001E, 0x21001F, 0x210020 };
s32 lbl_1_data_1F4 = -1; /* the message in the guide window */
s32 lbl_1_data_1F8 = -1;
s32 lbl_1_data_1FC[3] = { -1, -1, -1 };
HUWINID lbl_1_data_208 = -1;
HUSPR_GROUPID lbl_1_data_20A = -1;
HUSPR_GROUPID lbl_1_data_20C = -1;
HUSPR_GROUPID lbl_1_data_20E = -1;
HUSPR_GROUPID lbl_1_data_210[4] = { -1, -1, -1, -1 };
HUSPR_GROUPID lbl_1_data_218 = -1;
HUSPR_GROUPID lbl_1_data_21A = -1;
HuVec2f lbl_1_data_21C[4] = {
    { 222.0f, 40.0f },
    { 357.0f, 55.0f },
    { 227.0f, 74.0f },
    { 345.0f, 80.0f },
};
u32 lbl_1_data_23C[16] = { 0x1D0000, 0x1D0001, 0x1D0002, 0x1D0003, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011, 0x1D0012 };

/* The select menu */
s32 lbl_1_data_384 = -1;
u16 lbl_1_data_388[MICQUIZ_TYPE_MAX] = { 105, 103, 103, 103, 103, 103, 103, 103 };
s32 lbl_1_data_398[MICQUIZ_TYPE_MAX] = { 1, 1, 1, 1, 2, -1, -1, -1 };
char *lbl_1_data_424[MICQUIZ_TYPE_MAX] = { "Picture Quiz", "Counting Quiz", "Memory Quiz", "Comparison Quiz", "Variety Quiz", "Unreasonable Quiz", "Tutorial", "Introduction" };
char *lbl_1_data_45C[2] = { "1:Spin", "2:Screen effect" };
char *lbl_1_data_47C[2] = { "1:Scroll", "2:Spotlight" };
char *lbl_1_data_494[2] = { "1:Walk", "2:Hide" };
char *lbl_1_data_4B4[2] = { "1:Characters", "2:Stars" };
char *lbl_1_data_4D8[3] = { "1:Slit", "2:Blcoks", "3:Shadow" };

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

void ObjectSetup(void)
{
    OMOVLHIS *his;

    OSReport("******* MQSel ObjectSetup *********\n");
    his = omOvlHisGet(0);
    lbl_1_bss_20 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_20);
    Hu3DCameraCreate(1);
    lbl_1_bss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    if (omovlevtno == 0) {
        omOvlHisChg(0, 106, 1, his->stat);
        lbl_1_bss_1E4->selType = 0;
        lbl_1_bss_1E4->selDifficulty = 0;
        lbl_1_bss_1E4->selPicture = 0;
        lbl_1_bss_1E4->selCount = 0;
        lbl_1_bss_1E4->selMemory = 0;
        lbl_1_bss_1E4->selCompare = 0;
        lbl_1_bss_1E4->selVariety = 0;
        lbl_1_bss_1E4->randF = 0;
    }
    lbl_1_bss_1C = omAddObjEx(lbl_1_bss_20, 100, 0, 0, -1, fn_1_244);
    lbl_1_bss_1C->work[0] = 0;
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
}

void fn_1_244(OMOBJ *obj)
{
    s32 i;
    s32 result;
    s32 hideF;

    if (omSysExitReq != 0) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = fn_1_680;
    }
    switch (obj->work[0]) {
        case 0:
            if (!WipeCheck()) {
                obj->work[0] = 1;
            }
            break;
        case 1:
            result = fn_1_6B8();
            if (result == -1) {
                obj->work[0] = 4;
            } else if (result == 1) {
                obj->work[0] = 2;
            }
            break;
        case 2:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            obj->work[0] = 3;
            break;
        case 3:
            if (!WipeCheck()) {
                lbl_1_bss_1E4->difficulty = lbl_1_bss_1E4->selDifficulty;
                lbl_1_bss_1E4->type = lbl_1_bss_1E4->selType;
                lbl_1_bss_1E4->turnPlayer = 0;
                lbl_1_bss_1E4->unk4C = 8;
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_1E4->score[i] = 0;
                    lbl_1_bss_1E4->charNo[i] = GwPlayerConf[i].charNo;
                    lbl_1_bss_1E4->unk44[i] = 1;
                }
                lbl_1_bss_1E4->playerNum = 0;
                for (i = 0; i < 4; i++) {
                    if (GwPlayerConf[i].type != 0) {
                        lbl_1_bss_1E4->playerF[i] = 0;
                    } else {
                        lbl_1_bss_1E4->playerF[i] = 1;
                        lbl_1_bss_1E4->playerNum++;
                    }
                }
                GameMesPauseEnable(0);
                _SetFlag(0x1000B);
                if (lbl_1_bss_1E4->selType == 5) {
                    lbl_1_bss_1E4->unk50 = 1;
                } else {
                    lbl_1_bss_1E4->unk50 = 0;
                }
                if (lbl_1_bss_1E4->selType == 6) {
                    lbl_1_bss_1E4->unk4C = 3;
                }
                if (lbl_1_bss_1E4->selType == 7) {
                    lbl_1_bss_1E4->unk4C = 8;
                }
                if (lbl_1_bss_1E4->selType == 2) {
                    if (lbl_1_bss_1E4->randF != 0) {
                        hideF = frandmod(2);
                    } else {
                        hideF = lbl_1_bss_1E4->selMemory;
                    }
                    if (hideF == 0) {
                        omOvlCallEx(104, 1, 0, 0);
                    } else {
                        omOvlCallEx(103, 1, 0, 0);
                    }
                } else {
                    omOvlCallEx(lbl_1_data_388[lbl_1_bss_1E4->selType], 1, 0, 0);
                }
            }
            break;
        case 4:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            obj->work[0] = 5;
            break;
        case 5:
            if (!WipeCheck()) {
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_680(OMOBJ *obj)
{
    if (!WipeCheck()) {
        omOvlReturnEx(1, 1);
    }
}

/* Input of the select menu: 1 when a quiz is chosen, -1 to leave */
s32 fn_1_6B8(void)
{
    if ((HuPadDStkRep[0] & 8) != 0) {
        lbl_1_bss_1E4->selType--;
        if (lbl_1_bss_1E4->selType < 0) {
            lbl_1_bss_1E4->selType = 7;
        }
    } else if ((HuPadDStkRep[0] & 4) != 0) {
        lbl_1_bss_1E4->selType++;
        if (lbl_1_bss_1E4->selType >= 8) {
            lbl_1_bss_1E4->selType = 0;
        }
    } else if ((HuPadDStkRep[0] & 1) != 0) {
        lbl_1_bss_1E4->selDifficulty--;
        if (lbl_1_bss_1E4->selDifficulty < 0) {
            lbl_1_bss_1E4->selDifficulty = 4;
        }
    } else if ((HuPadDStkRep[0] & 2) != 0) {
        lbl_1_bss_1E4->selDifficulty++;
        if (lbl_1_bss_1E4->selDifficulty >= 5) {
            lbl_1_bss_1E4->selDifficulty = 0;
        }
    } else {
        if ((HuPadBtnDown[0] & PAD_BUTTON_START) != 0) {
            lbl_1_bss_1E4->randF = 1;
            return 1;
        }
        if ((HuPadBtnDown[0] & PAD_BUTTON_A) != 0) {
            lbl_1_bss_1E4->randF = 0;
            return 1;
        }
        if ((HuPadBtnDown[0] & PAD_BUTTON_B) != 0) {
            return -1;
        }
        fn_1_8E8();
    }
    fn_1_D00();
    return 0;
}

/* L and R change the variation of the chosen quiz */
void fn_1_8E8(void)
{
    s32 maxNo;

    maxNo = lbl_1_data_398[lbl_1_bss_1E4->selType];
    if (maxNo != -1) {
        if ((HuPadBtnDown[0] & PAD_TRIGGER_L) != 0) {
            if (lbl_1_bss_1E4->selType == 0) {
                lbl_1_bss_1E4->selPicture--;
                if (lbl_1_bss_1E4->selPicture < 0) {
                    lbl_1_bss_1E4->selPicture = maxNo;
                }
            } else if (lbl_1_bss_1E4->selType == 1) {
                lbl_1_bss_1E4->selCount--;
                if (lbl_1_bss_1E4->selCount < 0) {
                    lbl_1_bss_1E4->selCount = maxNo;
                }
            } else if (lbl_1_bss_1E4->selType == 2) {
                lbl_1_bss_1E4->selMemory--;
                if (lbl_1_bss_1E4->selMemory < 0) {
                    lbl_1_bss_1E4->selMemory = maxNo;
                }
            } else if (lbl_1_bss_1E4->selType == 3) {
                lbl_1_bss_1E4->selCompare--;
                if (lbl_1_bss_1E4->selCompare < 0) {
                    lbl_1_bss_1E4->selCompare = maxNo;
                }
            } else if (lbl_1_bss_1E4->selType == 4) {
                lbl_1_bss_1E4->selVariety--;
                if (lbl_1_bss_1E4->selVariety < 0) {
                    lbl_1_bss_1E4->selVariety = maxNo;
                }
            }
        } else if ((HuPadBtnDown[0] & PAD_TRIGGER_R) != 0) {
            if (lbl_1_bss_1E4->selType == 0) {
                lbl_1_bss_1E4->selPicture++;
                if (lbl_1_bss_1E4->selPicture > maxNo) {
                    lbl_1_bss_1E4->selPicture = 0;
                }
            } else if (lbl_1_bss_1E4->selType == 1) {
                lbl_1_bss_1E4->selCount++;
                if (lbl_1_bss_1E4->selCount > maxNo) {
                    lbl_1_bss_1E4->selCount = 0;
                }
            } else if (lbl_1_bss_1E4->selType == 2) {
                lbl_1_bss_1E4->selMemory++;
                if (lbl_1_bss_1E4->selMemory > maxNo) {
                    lbl_1_bss_1E4->selMemory = 0;
                }
            } else if (lbl_1_bss_1E4->selType == 3) {
                lbl_1_bss_1E4->selCompare++;
                if (lbl_1_bss_1E4->selCompare > maxNo) {
                    lbl_1_bss_1E4->selCompare = 0;
                }
            } else if (lbl_1_bss_1E4->selType == 4) {
                lbl_1_bss_1E4->selVariety++;
                if (lbl_1_bss_1E4->selVariety > maxNo) {
                    lbl_1_bss_1E4->selVariety = 0;
                }
            }
        }
    }
}

/* Draws the select menu */
void fn_1_D00(void)
{
    fontcolor = 13;
    print8(16, 40, 2.0f, "MICQUIZ SELECT MENU");
    fontcolor = 3;
    print8(416, 40, 2.0f, "<DIFF:%d>", lbl_1_bss_1E4->selDifficulty);
    if (lbl_1_bss_1E4->selType == 0) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 104, 2.0f, lbl_1_data_424[0]);
    if (lbl_1_bss_1E4->selType == 1) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 136, 2.0f, lbl_1_data_424[1]);
    if (lbl_1_bss_1E4->selType == 2) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 168, 2.0f, lbl_1_data_424[2]);
    if (lbl_1_bss_1E4->selType == 3) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 200, 2.0f, lbl_1_data_424[3]);
    if (lbl_1_bss_1E4->selType == 4) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 232, 2.0f, lbl_1_data_424[4]);
    if (lbl_1_bss_1E4->selType == 5) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 264, 2.0f, lbl_1_data_424[5]);
    if (lbl_1_bss_1E4->selType == 6) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 296, 2.0f, lbl_1_data_424[6]);
    if (lbl_1_bss_1E4->selType == 7) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 328, 2.0f, lbl_1_data_424[7]);
    fontcolor = 12;
    print8(304, 104, 2.0f, "%s", lbl_1_data_45C[lbl_1_bss_1E4->selPicture]);
    print8(304, 136, 2.0f, "%s", lbl_1_data_47C[lbl_1_bss_1E4->selCount]);
    print8(304, 168, 2.0f, "%s", lbl_1_data_494[lbl_1_bss_1E4->selMemory]);
    print8(304, 200, 2.0f, "%s", lbl_1_data_4B4[lbl_1_bss_1E4->selCompare]);
    print8(304, 232, 2.0f, "%s", lbl_1_data_4D8[lbl_1_bss_1E4->selVariety]);
}

void fn_1_122C(s32 arg0)
{
    lbl_1_bss_220 = arg0;
}

void fn_1_123C(void)
{
    lbl_1_bss_208 = 1;
}

void fn_1_1250(void)
{
    fn_1_F820(2);
    lbl_1_bss_24C = 1;
    lbl_1_bss_214 = 1;
}

s32 fn_1_1294(void)
{
    return lbl_1_bss_214;
}

/* Lets only the players who take part answer in the windows */
void fn_1_12A4(void)
{
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) == 0) {
            mask |= 1 << i;
        }
    }
    HuWinDisablePlayerReset(lbl_1_bss_92[0], 255);
    HuWinDisablePlayerReset(lbl_1_bss_90, 255);
    HuWinDisablePlayerReset(lbl_1_bss_8E, 255);
    HuWinDisablePlayerReset(lbl_1_bss_8C, 255);
    HuWinDisablePlayerReset(lbl_1_bss_B6, 255);
    HuWinDisablePlayerReset(lbl_1_bss_B4, 255);
    HuWinDisablePlayerSet(lbl_1_bss_92[0], mask);
    HuWinDisablePlayerSet(lbl_1_bss_90, mask);
    HuWinDisablePlayerSet(lbl_1_bss_8E, mask);
    HuWinDisablePlayerSet(lbl_1_bss_8C, mask);
    HuWinDisablePlayerSet(lbl_1_bss_B6, mask);
    HuWinDisablePlayerSet(lbl_1_bss_B4, mask);
}

void fn_1_13F8(void)
{
    GXColor color = { 0, 0, 0, 255 };
    GXColor color2 = { 0, 255, 0, 255 };

    lbl_1_bss_92[0] = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 6, 4);
    lbl_1_bss_90 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 7, 3);
    lbl_1_bss_8E = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 23, 5);
    lbl_1_bss_8C = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 13, 0);
    fn_1_12A4();
    HuWinAttrSet(lbl_1_bss_92[0], HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(lbl_1_bss_90, HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(lbl_1_bss_8E, HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(lbl_1_bss_8C, HUWIN_ATTR_UPAUSE);
    lbl_1_bss_8A = HuWinCreate(16.0f, 312.0f, 544, 32, 0);
    HuWinBGTPLvlSet(lbl_1_bss_8A, 0.0f);
    HuWinMesSpeedSet(lbl_1_bss_8A, 0);
    HuWinAttrSet(lbl_1_bss_8A, HUWIN_ATTR_ALIGN_CENTER);
    HuWinDispOff(lbl_1_bss_92[0]);
    HuWinDispOff(lbl_1_bss_90);
    HuWinDispOff(lbl_1_bss_8E);
    HuWinDispOff(lbl_1_bss_8C);
    HuWinPriSet(lbl_1_bss_92[0], 100);
    HuWinPriSet(lbl_1_bss_90, 100);
    HuWinPriSet(lbl_1_bss_8E, 100);
    HuWinPriSet(lbl_1_bss_8C, 100);
    HuWinPriSet(lbl_1_bss_8A, 100);
    HuWinCallbackSet(lbl_1_bss_92[0], fn_1_12E48);
    HuWinCallbackSet(lbl_1_bss_90, fn_1_12E48);
    HuWinCallbackSet(lbl_1_bss_8E, fn_1_12E48);
    HuWinCallbackSet(lbl_1_bss_8C, fn_1_12E48);
    lbl_1_bss_86 = -1;
}

/* The window of a speaker */
HUWINID fn_1_1858(s32 no)
{
    HUWINID winId;

    switch (no) {
        case 0:
            winId = lbl_1_bss_92[0];
            break;
        case 1:
            winId = lbl_1_bss_90;
            break;
        case 2:
            winId = lbl_1_bss_8E;
            break;
        case 3:
            winId = lbl_1_bss_8C;
            break;
    }
    return winId;
}

/* Slides the panel in */
void fn_1_18D4(void)
{
    float angle;
    float dist;
    float ofs;

    dist = 362.0f;
    HuSprAttrReset(lbl_1_bss_178, 0, HUSPR_ATTR_DISPOFF);
    angle = 0.0f;
    if (lbl_1_bss_1E8 == 0) {
        while (1) {
            HuPrcVSleep();
            ofs = dist * HuSin(angle);
            HuSprPosSet(lbl_1_bss_178, 0, lbl_1_bss_1F0, lbl_1_bss_1EC + ofs);
            angle += 3.0f;
            if (angle >= 90.0f) {
                break;
            }
        }
        lbl_1_bss_1EC = 210.0f;
        HuSprPosSet(lbl_1_bss_178, 0, lbl_1_bss_1F0, lbl_1_bss_1EC);
        lbl_1_bss_1E8 = 1;
    }
}

/* Slides the panel out */
void fn_1_1A40(void)
{
    float angle;
    float dist;
    float ofs;

    dist = -362.0f;
    angle = 0.0f;
    if (lbl_1_bss_1E8 != 0) {
        while (1) {
            HuPrcVSleep();
            ofs = dist * HuSin(angle);
            HuSprPosSet(lbl_1_bss_178, 0, lbl_1_bss_1F0, lbl_1_bss_1EC + ofs);
            angle += 3.0f;
            if (angle >= 90.0f) {
                break;
            }
        }
        lbl_1_bss_1EC = -152.0f;
        HuSprPosSet(lbl_1_bss_178, 0, lbl_1_bss_1F0, lbl_1_bss_1EC);
        HuSprAttrSet(lbl_1_bss_178, 0, HUSPR_ATTR_DISPOFF);
        lbl_1_bss_1E8 = 0;
    }
}

void fn_1_1BAC(u32 mess, s16 speed, u8 no)
{
    HUWINID winId;

    winId = fn_1_1858(no);
    HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(winId, mess);
    HuWinMesSpeedSet(winId, speed);
}

void fn_1_1C80(void)
{
    if (lbl_1_bss_86 != -1) {
        HuWinExClose(lbl_1_bss_86);
        lbl_1_bss_86 = -1;
    }
}

void fn_1_1CD0(s32 no)
{
    HUWINID winId;

    winId = fn_1_1858(no);
    if (lbl_1_bss_86 != winId) {
        if (lbl_1_bss_86 != -1) {
            fn_1_1C80();
        }
        HuWinExOpen(winId);
        lbl_1_bss_86 = winId;
    }
}

void fn_1_1DF0(void)
{
    if (lbl_1_bss_86 != -1) {
        HuWinMesWait(lbl_1_bss_86);
    }
}

void fn_1_1E30(s16 choice)
{
    HuWinChoiceGet(lbl_1_bss_86, choice);
}

void fn_1_1E64(s32 no, u32 mess, s16 insertNo)
{
    HuWinInsertMesSet(fn_1_1858(no), mess, insertNo);
}

void fn_1_1F18(void)
{
    HuWinHomeClear(lbl_1_bss_88);
}

void fn_1_1F44(void)
{
    HuWinHomeClear(lbl_1_bss_8A);
}

void fn_1_1F70(s32 dispF)
{
    if (dispF != 0) {
        HuWinDispOn(lbl_1_bss_8A);
    } else {
        HuWinDispOff(lbl_1_bss_8A);
    }
}

void fn_1_1FC0(s32 no)
{
    s32 mess;

    if (lbl_1_data_1F4 != no) {
        switch (no) {
            case 0:
                mess = 0x10017;
                break;
            case 1:
                mess = 0x10018;
                break;
            case 2:
                mess = 0x10019;
                break;
            case 3:
                mess = 0x1001A;
                break;
            case 4:
                mess = 0x1001B;
                break;
            case 7:
                mess = 0x1001E;
                break;
            case 8:
                mess = 0x1001F;
                break;
            case 9:
                mess = 0x1001E;
                break;
            case 10:
                mess = 0x1001F;
                break;
        }
        HuWinMesSet(lbl_1_bss_8A, mess);
        lbl_1_data_1F4 = no;
    }
}

void fn_1_20AC(s32 no)
{
    s32 mess;

    switch (no) {
        case 5:
            mess = 0x1001C;
            break;
        case 6:
            mess = 0x1001D;
            break;
    }
    HuWinMesSet(lbl_1_bss_88, mess);
}

/* Draws the scrolling background of the pause screen over the whole display */
void fn_1_2118(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;

    if (lbl_1_bss_14) {
        GXInvalidateTexAll();
        C_MTXOrtho(proj, 0.0f, HU_DISP_HEIGHT, 0.0f, HU_DISP_WIDTH, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        if (RenderMode->field_rendering) {
            GXSetViewportJitter(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, VIGetNextField());
        } else {
            GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        }
        GXSetScissor(0, 0, 640, 480);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_SPOT);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_SPOT);
        MTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        MTXTrans(mtx, -lbl_1_bss_18, -lbl_1_bss_18, 0.0f);
        GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
        HuSprTexLoad(lbl_1_bss_14, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2f32(0.0f, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition2f32(HU_DISP_WIDTH, 0.0f);
        GXTexCoord2f32(36.0f, 0.0f);
        GXPosition2f32(HU_DISP_WIDTH, HU_DISP_HEIGHT);
        GXTexCoord2f32(36.0f, 30.0f);
        GXPosition2f32(0.0f, HU_DISP_HEIGHT);
        GXTexCoord2f32(0.0f, 30.0f);
        GXEnd();
        lbl_1_bss_18 += 0.02f;
        if (lbl_1_bss_18 >= 0.999f) {
            lbl_1_bss_18 = 0.0f;
        }
    }
}

void fn_1_261C(HUPROCESS *process)
{
    s32 i;
    s32 cameraBit;
    float fov;
    float near;
    float far;

    lbl_1_bss_B0 = HuPrcChildCreate(fn_1_2700, 0xFDE8, 0x2000, 0, HuPrcCurrentGet());
    HuPrcSetStat(lbl_1_bss_B0, 12);
    fn_1_12A6C(0);
    for (i = 0; i < 16; i++) {
        Hu3DCameraPerspectiveGet(1 << i, &fov, &near, &far);
        if (-1.0f != fov) {
            cameraBit = 1 << i;
        }
    }
    lbl_1_bss_148 = cameraBit;
    lbl_1_bss_254 = process;
}

/* Opens the pause screen on START; there START closes it and X asks whether to leave the quiz */
void fn_1_2700(void)
{
    u8 i;
    HUWINID winId;
    u8 padNo;
    u8 mask;
    s32 pauseF;

    while (1) {
        pauseF = FALSE;
        while (1) {
            HuPrcVSleep();
            if (WipeCheck() || omCurrentOvlGet() == DLL_NONE || GameMesStatGet(-1) || HuMCSelModeGet() == HUMC_SEL_MODE_RESPONSE || omUPauseFlag + omPauseChk() != 0 || lbl_1_bss_1E4->pauseEnableF == 0) {
                continue;
            }
            for (i = 0; i < 4; i++) {
                if (omPadErrChk(i) == 0 && (HuPadBtnDown[i] & PAD_BUTTON_START) != 0) {
                    padNo = i;
                    lbl_1_bss_1E4->pauseF = TRUE;
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    HuWinDispOff(lbl_1_bss_8A);
                    fn_1_2BF4();
                    HuWinHomeClear(lbl_1_bss_88);
                    fn_1_20AC(5);
                    pauseF = TRUE;
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    break;
                }
            }
            if (pauseF) {
                break;
            }
        }
        while (1) {
            HuPrcVSleep();
            if ((HuPadBtnDown[padNo] & PAD_BUTTON_START) != 0) {
                HuAudFXPlay(5);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                fn_1_2CDC();
                HuWinHomeClear(lbl_1_bss_88);
                HuWinDispOn(lbl_1_bss_8A);
                lbl_1_bss_1E4->pauseF = FALSE;
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                break;
            }
            if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) != 0) {
                HuAudFXPlay(3);
                HuWinPosSet(lbl_1_bss_88, 16.0f, 312.0f);
                mask = 0;
                for (i = 0; i < 4; i++) {
                    if (i != padNo) {
                        mask |= 1 << i;
                    }
                }
                if (lbl_1_bss_1E4->unk50 == 0) {
                    winId = lbl_1_bss_B6;
                } else {
                    winId = lbl_1_bss_B4;
                }
                HuWinDisablePlayerSet(winId, mask);
                fn_1_20AC(6);
                HuWinExOpen(winId);
                HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
                if (lbl_1_bss_1E4->unk50 == 0) {
                    HuWinMesSet(winId, 0x1C002F);
                } else {
                    HuWinMesSet(winId, 0x1C0065);
                }
                HuWinMesSpeedSet(winId, 1);
                HuWinMesWait(winId);
                if (HuWinChoiceGet(winId, -1) == 0) {
                    HuAudFXPlay(5);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    HuWinExClose(winId);
                    HuWinHomeClear(lbl_1_bss_88);
                    fn_1_2CDC();
                    HuWinDispOn(lbl_1_bss_8A);
                    lbl_1_bss_1E4->pauseF = FALSE;
                    HuWinDisablePlayerReset(winId, HUWIN_PLAYER_ALL);
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    break;
                }
                HuAudSStreamFadeOut(lbl_1_bss_1F4, 600);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                fn_1_2CDC();
                HuMCClose();
                HuMCSessionClose();
                HuWinDisablePlayerReset(winId, HUWIN_PLAYER_ALL);
                if (lbl_1_bss_1E4->unk58 != 0) {
                    omOvlReturnEx(1, 1);
                } else {
                    omOvlReturnEx(2, 1);
                }
            }
        }
    }
}

/* Stops the game and shows the pause screen */
void fn_1_2BF4(void)
{
    lbl_1_bss_A8 = omSysPauseEnableFlag;
    lbl_1_bss_AC = (u8)omPauseChk();
    omUPauseFlag = 1;
    omSysPauseEnable(0);
    Hu3DCameraLayerHookSet(lbl_1_bss_148, 15, fn_1_2118);
    if (lbl_1_bss_1E4->unk58 != 0) {
        fn_1_7740();
        fn_1_6C90();
    } else {
        fn_1_7380();
    }
    fn_1_6DE4();
    omObjManPause(1);
    HuPrcAllPause(1);
    Hu3DPauseSet(1);
    HuSprPauseSet(1);
    HuPadRumbleAllStop();
    HuAudFXPauseAll(1);
    HuAudSStreamPauseAll(1);
    HuAudFXPlay(5);
}

/* Hides the pause screen and lets the game go on */
void fn_1_2CDC(void)
{
    omUPauseFlag = 0;
    omSysPauseEnable(lbl_1_bss_A8);
    omObjManPause(0);
    Hu3DCameraLayerHookReset(lbl_1_bss_148, 15);
    if (lbl_1_bss_1E4->unk58 != 0) {
        fn_1_7684();
    } else {
        fn_1_707C();
    }
    fn_1_6F38();
    if (lbl_1_bss_AC == 0) {
        HuPrcAllPause(0);
        Hu3DPauseSet(0);
        HuSprPauseSet(0);
        HuAudFXPauseAll(0);
        HuAudSStreamPauseAll(0);
    }
}

/* Creates the sprites and windows of a quiz */
void fn_1_2DA0(void)
{
    s32 i;
    s32 type;
    s32 charNo;

    lbl_1_bss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    lbl_1_bss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(lbl_1_bss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) == 0) {
            lbl_1_bss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            lbl_1_bss_15C[i] = HuSprAnimDataRead(lbl_1_data_1C[charNo]);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 0, HuSprCreate(lbl_1_bss_158, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 0, 0.0f, 0.0f);
    lbl_1_bss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 1, HuSprCreate(lbl_1_bss_154, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 1, 8.0f, 12.0f);
    lbl_1_bss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 2, HuSprCreate(lbl_1_bss_150, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 2, 13.0f, 9.0f);
    lbl_1_bss_14C = HuSprAnimDataRead(0xA20020);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 3, HuSprCreate(lbl_1_bss_14C, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 3, -23.0f, -25.0f);
    lbl_1_bss_19C = HuSprAnimDataRead(0xA20024);
    lbl_1_bss_176 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_176, 0, HuSprCreate(lbl_1_bss_19C, 50, 0));
    HuSprPosSet(lbl_1_bss_176, 0, 288.0f, 68.0f);
    HuSprAttrSet(lbl_1_bss_176, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_198 = HuSprAnimDataRead(0xA20025);
    lbl_1_bss_174 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_174, 0, HuSprCreate(lbl_1_bss_198, 50, 0));
    HuSprPosSet(lbl_1_bss_174, 0, 288.0f, 68.0f);
    HuSprBankSet(lbl_1_bss_174, 0, 1);
    lbl_1_bss_194 = HuSprAnimDataRead(0xA20026);
    lbl_1_bss_172 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_172, 0, HuSprCreate(lbl_1_bss_194, 50, 0));
    HuSprPosSet(lbl_1_bss_172, 0, 288.0f, 68.0f);
    HuSprTPLvlSet(lbl_1_bss_172, 0, 0.0f);
    lbl_1_bss_16C[0] = HuSprGrpCreate(2);
    lbl_1_bss_18C[0] = HuSprAnimDataRead(0xA20056);
    HuSprGrpMemberSet(lbl_1_bss_16C[0], 0, HuSprCreate(lbl_1_bss_18C[0], 50, 0));
    HuSprPosSet(lbl_1_bss_16C[0], 0, -16.0f, 0.0f);
    HuSprBankSet(lbl_1_bss_16C[0], 0, 0);
    lbl_1_bss_18C[1] = HuSprAnimDataRead(0xA20056);
    HuSprGrpMemberSet(lbl_1_bss_16C[0], 1, HuSprCreate(lbl_1_bss_18C[1], 50, 0));
    HuSprPosSet(lbl_1_bss_16C[0], 1, 16.0f, 0.0f);
    HuSprBankSet(lbl_1_bss_16C[0], 1, 0);
    HuSprGrpAttrSet(lbl_1_bss_16C[0], HUSPR_ATTR_DISPOFF);
    HuSprGrpPosSet(lbl_1_bss_16C[0], 271.0f, 68.0f);
    type = fn_1_9330();
    if (type != 8) {
        lbl_1_bss_1E0 = HuSprAnimDataRead(0xA20015);
        lbl_1_bss_18A = HuSprGrpCreate(1);
        HuSprGrpMemberSet(lbl_1_bss_18A, 0, HuSprCreate(lbl_1_bss_1E0, 50, 0));
        HuSprPosSet(lbl_1_bss_18A, 0, 401.0f, 62.0f);
        HuSprBankSet(lbl_1_bss_18A, 0, type + 1);
        if (type == 3) {
            lbl_1_bss_1D8[0] = HuSprAnimDataRead(0xA20036);
            lbl_1_bss_1D8[1] = HuSprAnimDataRead(0xA20037);
            lbl_1_bss_1B8 = HuSprAnimDataRead(0xA20038);
            lbl_1_bss_1B4 = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_bss_1B4, 0, HuSprCreate(lbl_1_bss_1B8, 49, 0));
            HuSprPosSet(lbl_1_bss_1B4, 0, 401.0f, 62.0f);
            HuSprAttrSet(lbl_1_bss_1B4, 0, HUSPR_ATTR_DISPOFF);
        } else if (type == 2) {
            lbl_1_bss_1D4 = HuSprAnimDataRead(0xA20039);
            lbl_1_data_20A = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_20A, 0, HuSprCreate(lbl_1_bss_1D4, 51, 0));
            HuSprPosSet(lbl_1_data_20A, 0, 401.0f, 62.0f);
            lbl_1_bss_4C[0] = HuPrcChildCreate(fn_1_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[0]->property = (void *)lbl_1_data_20A;
        } else if (type == 4) {
            lbl_1_bss_1D0 = HuSprAnimDataRead(0xA2003A);
            lbl_1_data_20C = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_20C, 0, HuSprCreate(lbl_1_bss_1D0, 51, 0));
            HuSprPosSet(lbl_1_data_20C, 0, 401.0f, 62.0f);
            lbl_1_bss_4C[0] = HuPrcChildCreate(fn_1_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[0]->property = (void *)lbl_1_data_20C;
            lbl_1_bss_1CC = HuSprAnimDataRead(0xA2003B);
            lbl_1_data_20E = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_20E, 0, HuSprCreate(lbl_1_bss_1CC, 51, 0));
            HuSprPosSet(lbl_1_data_20E, 0, 288.0f, 68.0f);
            lbl_1_bss_1C8 = HuSprAnimDataRead(0xA2003C);
            for (i = 0; i < 4; i++) {
                lbl_1_data_210[i] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(lbl_1_data_210[i], 0, HuSprCreate(lbl_1_bss_1C8, 52, 0));
                HuSprPosSet(lbl_1_data_210[i], 0, lbl_1_data_21C[i].x, lbl_1_data_21C[i].y);
                HuSprAttrSet(lbl_1_data_210[i], 0, HUSPR_ATTR_NOANIM);
                lbl_1_bss_4C[i + 2] = HuPrcChildCreate(fn_1_5294, 100, 0x1800, 0, HuPrcCurrentGet());
                lbl_1_bss_4C[i + 2]->property = (void *)lbl_1_data_210[i];
            }
            lbl_1_bss_1C4 = HuSprAnimDataRead(0xA2003D);
            lbl_1_data_218 = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_218, 0, HuSprCreate(lbl_1_bss_1C4, 53, 0));
            HuSprPosSet(lbl_1_data_218, 0, 248.0f, 52.0f);
            HuPrcChildCreate(fn_1_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[0] = HuPrcChildCreate(fn_1_507C, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[0]->property = (void *)lbl_1_data_218;
            lbl_1_bss_1C0 = HuSprAnimDataRead(0xA2003E);
            lbl_1_data_21A = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_21A, 0, HuSprCreate(lbl_1_bss_1C0, 54, 0));
            HuSprPosSet(lbl_1_data_21A, 0, 328.0f, 84.0f);
            lbl_1_bss_4C[1] = HuPrcChildCreate(fn_1_507C, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[1]->property = (void *)lbl_1_data_21A;
        } else if (type == 5 || type == 7) {
            lbl_1_bss_1D0 = HuSprAnimDataRead(0xA2003A);
            lbl_1_data_20C = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_data_20C, 0, HuSprCreate(lbl_1_bss_1D0, 51, 0));
            HuSprPosSet(lbl_1_data_20C, 0, 401.0f, 62.0f);
            lbl_1_bss_4C[0] = HuPrcChildCreate(fn_1_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            lbl_1_bss_4C[0]->property = (void *)lbl_1_data_20C;
        } else if (type == 0 || type == 1) {
            lbl_1_bss_1BC = HuSprAnimDataRead(0xA20035);
        } else if (type == 6) {
            lbl_1_bss_1BC = HuSprAnimDataRead(0xA2003F);
        }
    }
    lbl_1_bss_1B0 = HuSprAnimDataRead(0xA20021);
    lbl_1_bss_180[0] = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_180[0], 0, HuSprCreate(lbl_1_bss_1B0, 50, 0));
    HuSprPosSet(lbl_1_bss_180[0], 0, 506.0f, 65.0f);
    HuSprBankSet(lbl_1_bss_180[0], 0, 0);
    lbl_1_bss_1AC = HuSprAnimDataRead(0xA2002D);
    lbl_1_bss_17E = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_17E, 0, HuSprCreate(lbl_1_bss_1AC, 50, 0));
    HuSprPosSet(lbl_1_bss_17E, 0, 504.0f, 99.0f);
    HuSprBankSet(lbl_1_bss_17E, 0, 0);
    lbl_1_bss_1A8 = HuSprAnimDataRead(0xA2002E);
    lbl_1_bss_17C = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_17C, 0, HuSprCreate(lbl_1_bss_1A8, 50, 0));
    HuSprPosSet(lbl_1_bss_17C, 0, 504.0f, 99.0f);
    HuSprBankSet(lbl_1_bss_17C, 0, 0);
    HuSprGrpAttrSet(lbl_1_bss_17C, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_1A4 = HuSprAnimDataRead(0xA2002C);
    lbl_1_bss_17A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_17A, 0, HuSprCreate(lbl_1_bss_1A4, 50, 0));
    HuSprPosSet(lbl_1_bss_17A, 0, 102.0f, 67.0f);
    HuSprBankSet(lbl_1_bss_17A, 0, lbl_1_bss_1E4->type);
    lbl_1_bss_A4 = HuSprAnimDataRead(0xA2002A);
    lbl_1_bss_9C = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_9C, 0, HuSprCreate(lbl_1_bss_A4, 50, 0));
    HuSprPosSet(lbl_1_bss_9C, 0, 292.0f, 208.0f);
    HuSprAttrSet(lbl_1_bss_9C, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_A0 = HuSprAnimDataRead(0xA2002B);
    lbl_1_bss_9A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_9A, 0, HuSprCreate(lbl_1_bss_A0, 50, 0));
    HuSprPosSet(lbl_1_bss_9A, 0, 292.0f, 208.0f);
    HuSprAttrSet(lbl_1_bss_9A, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_1A0 = HuSprAnimDataRead(0xA20067);
    lbl_1_bss_178 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_178, 0, HuSprCreate(lbl_1_bss_1A0, 1500, 0));
    lbl_1_bss_1F0 = 285.0f;
    lbl_1_bss_1EC = -152.0f;
    HuSprPosSet(lbl_1_bss_178, 0, lbl_1_bss_1F0, lbl_1_bss_1EC);
    HuSprAttrSet(lbl_1_bss_178, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_1E8 = 0;
    fn_1_13F8();
    fn_1_638C();
    fn_1_E8A4(0);
}

void fn_1_48A4(void)
{
    s32 i;
    s32 charNo;

    lbl_1_bss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    lbl_1_bss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(lbl_1_bss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) == 0) {
            lbl_1_bss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            lbl_1_bss_15C[i] = HuSprAnimDataRead(lbl_1_data_1C[charNo]);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            break;
        }
    }
    lbl_1_bss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 0, HuSprCreate(lbl_1_bss_158, 49, 1));
    HuSprPosSet(lbl_1_bss_2D8[0], 0, 0.0f, 0.0f);
    lbl_1_bss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 1, HuSprCreate(lbl_1_bss_154, 49, 1));
    HuSprPosSet(lbl_1_bss_2D8[0], 1, 8.0f, 12.0f);
    lbl_1_bss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 2, HuSprCreate(lbl_1_bss_150, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 2, 13.0f, 9.0f);
    fn_1_13F8();
    fn_1_638C();
}

void fn_1_507C(void)
{
    HUSPR_GROUPID grpId;
    HUPROCESS *proc;
    float angle;
    float scale;
    float tpLvl;
    float sp8;

    proc = HuPrcCurrentGet();
    grpId = (HUSPR_GROUPID)(u32)proc->property;
    angle = (float)frandmod(360);
    sp8 = (float)frandmod(360);
    HuSprTPLvlSet(grpId, 0, 0.5 + 0.5 * HuSin(angle));
    HuSprScaleSet(grpId, 0, 1.0 + 0.5 * HuSin(angle), 1.0f);
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.5 * HuSin(angle);
        tpLvl = 0.5 + 0.5 * HuSin(angle);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        HuSprScaleSet(grpId, 0, scale, 1.0f);
        angle += 0.75f;
    }
}

void fn_1_5294(void)
{
    HUSPR_GROUPID grpId;
    HUPROCESS *proc;
    s32 wait;
    s32 interval;
    float angle;
    float scale;

    proc = HuPrcCurrentGet();
    grpId = (HUSPR_GROUPID)(u32)proc->property;
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprScaleSet(grpId, 0, 0.0f, 0.0f);
    wait = frandmod(60) + 60;
    interval = frandmod(120) + 60;
    HuPrcSleep(wait);
    angle = 0.0f;
    while (1) {
        HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(grpId, 0, HUSPR_ATTR_NOANIM);
        while (1) {
            HuPrcVSleep();
            scale = HuSin(angle);
            HuSprScaleSet(grpId, 0, scale, scale);
            angle += 4.285714f;
            if (angle >= 90.0f) {
                break;
            }
        }
        angle = 0.0f;
        HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(grpId, 0, HUSPR_ATTR_NOANIM);
        HuPrcSleep(interval);
    }
}

void fn_1_53F0(void)
{
    HUSPR_GROUPID grpId;
    s32 i;
    s32 delay;
    float angle;
    float dir;
    float dist;
    float posX;
    float posY;
    float tpLvl;

    dir = 2.0f * frandf();
    dist = frandf();
    delay = frandmod(10);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_1BC, 51, 0));
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_NOANIM);
    HuPrcSleep(delay);
    posX = 401.0 + 40.0 * (dist * sin(M_PI * dir));
    posY = 62.0 + 40.0 * (dist * cos(M_PI * dir));
    HuSprPosSet(grpId, 0, posX, posY);
    HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(grpId, 0, HUSPR_ATTR_NOANIM);
    angle = 0.0f;
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
        tpLvl = 1.0 - HuSin(angle);
        angle += 1.5f;
        if (i <= 50) {
            HuSprTPLvlSet(grpId, 0, tpLvl);
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_5600(void)
{
    HUPROCESS *proc;
    HUSPR_GROUPID grpId;
    float angle;
    float scale;
    float tpLvl;

    proc = HuPrcCurrentGet();
    grpId = (HUSPR_GROUPID)(u32)proc->property;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.3f * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        HuSprScaleSet(grpId, 0, scale, scale);
        angle += 1.5f;
        if (angle >= 90.0f) {
            angle = 0.0f;
        }
    }
}

void fn_1_571C(void)
{
    s32 i;
    s32 charNo;

    lbl_1_bss_254 = HuPrcCurrentGet();
    lbl_1_bss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    lbl_1_bss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(lbl_1_bss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) == 0) {
            lbl_1_bss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            lbl_1_bss_15C[i] = HuSprAnimDataRead(lbl_1_data_1C[charNo]);
            HuSprGrpMemberSet(lbl_1_bss_2D8[0], i + 4, HuSprCreate(lbl_1_bss_15C[i], 48, 0));
            HuSprPosSet(lbl_1_bss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 0, HuSprCreate(lbl_1_bss_158, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 0, 0.0f, 0.0f);
    lbl_1_bss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 1, HuSprCreate(lbl_1_bss_154, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 1, 8.0f, 12.0f);
    lbl_1_bss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 2, HuSprCreate(lbl_1_bss_150, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 2, 13.0f, 9.0f);
    lbl_1_bss_14C = HuSprAnimDataRead(0xA20020);
    HuSprGrpMemberSet(lbl_1_bss_2D8[0], 3, HuSprCreate(lbl_1_bss_14C, 49, 0));
    HuSprPosSet(lbl_1_bss_2D8[0], 3, -23.0f, -23.0f);
    HuSprAttrSet(lbl_1_bss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(lbl_1_bss_2D8[0], 0, 0);
    HuSprBankSet(lbl_1_bss_2D8[0], 1, 0);
    HuSprGrpAttrSet(lbl_1_bss_2D8[0], HUSPR_ATTR_DISPOFF);
}

void fn_1_5BB0(s32 playerNo)
{
    s32 i;
    float angle;
    float scale;

    scale = 0.0f;
    angle = 0.0f;
    HuSprGrpAttrReset(lbl_1_bss_2D8[0], HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
    }
    HuSprAttrSet(lbl_1_bss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 0.0f, 0.0f);
    fn_1_12B68(playerNo);
    while (1) {
        HuPrcVSleep();
        scale = 1.2f * HuSin(angle);
        HuSprGrpScaleSet(lbl_1_bss_2D8[0], scale, scale);
        angle += 4.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 1.2f, 1.2f);
    scale = 1.2f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.2f - 0.4f * HuSin(angle);
        HuSprGrpScaleSet(lbl_1_bss_2D8[0], scale, scale);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 0.8f, 0.8f);
    scale = 1.2f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 0.8f + 0.2f * HuSin(angle);
        HuSprGrpScaleSet(lbl_1_bss_2D8[0], scale, scale);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 1.0f, 1.0f);
}

void fn_1_5EF0(void)
{
    float angle;
    float scale;

    scale = 0.0f;
    angle = 0.0f;
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 1.0f, 1.0f);
    while (1) {
        HuPrcVSleep();
        scale = 1.0 - HuSin(angle);
        HuSprGrpScaleSet(lbl_1_bss_2D8[0], scale, scale);
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpAttrSet(lbl_1_bss_2D8[0], HUSPR_ATTR_DISPOFF);
    HuSprGrpScaleSet(lbl_1_bss_2D8[0], 0.0f, 0.0f);
}

void fn_1_6024(void)
{
    s32 i;
    s32 j;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            for (j = 0; j < 3; j++) {
                lbl_1_bss_F8[i][j] = HuSprAnimDataRead(0xA20056);
                lbl_1_bss_E0[i][j] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(lbl_1_bss_E0[i][j], 0, HuSprCreate(lbl_1_bss_F8[i][j], 1500, 0));
                HuSprPosSet(lbl_1_bss_E0[i][j], 0, i * 128 + 64 + j * 32, 275.0f);
                HuSprAttrSet(lbl_1_bss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
            }
            score = lbl_1_bss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(lbl_1_bss_E0[i][0], 0, digit100);
            HuSprBankSet(lbl_1_bss_E0[i][1], 0, digit10);
            HuSprBankSet(lbl_1_bss_E0[i][2], 0, digit1);
        }
    }
}

/* Sets the digits of the scores on the pause screen */
void fn_1_627C(void)
{
    s32 i;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            score = lbl_1_bss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(lbl_1_bss_E0[i][0], 0, digit100);
            HuSprBankSet(lbl_1_bss_E0[i][1], 0, digit10);
            HuSprBankSet(lbl_1_bss_E0[i][2], 0, digit1);
        }
    }
}

/* Creates the pause screen */
void fn_1_638C(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 digit100;
    s32 score;
    s32 digit10;
    s32 charNo;
    s32 digit1;

    lbl_1_bss_14 = HuSprAnimDataRead(0xA20065);
    lbl_1_bss_144 = HuSprAnimDataRead(0xA20066);
    lbl_1_bss_140 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_140, 0, HuSprCreate(lbl_1_bss_144, 1500, 0));
    HuSprPosSet(lbl_1_bss_140, 0, 288.0f, 64.0f);
    HuSprAttrSet(lbl_1_bss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_130[i] = HuSprAnimDataRead(i + 0xA20068);
        lbl_1_bss_128[i] = HuSprGrpCreate(1);
        HuSprGrpMemberSet(lbl_1_bss_128[i], 0, HuSprCreate(lbl_1_bss_130[i], 1500, 0));
        HuSprPosSet(lbl_1_bss_128[i], 0, (i * 128 + 96), 248.0f);
        HuSprAttrSet(lbl_1_bss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (j = 0; j < 4; j++) {
        if (fn_1_9148(j) != 0) {
            for (k = 0; k < 3; k++) {
                lbl_1_bss_F8[j][k] = HuSprAnimDataRead(0xA20056);
                lbl_1_bss_E0[j][k] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(lbl_1_bss_E0[j][k], 0, HuSprCreate(lbl_1_bss_F8[j][k], 1500, 0));
                HuSprPosSet(lbl_1_bss_E0[j][k], 0, j * 128 + 64 + k * 32, 275.0f);
                HuSprAttrSet(lbl_1_bss_E0[j][k], 0, HUSPR_ATTR_DISPOFF);
            }
            score = lbl_1_bss_1E4->score[j];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(lbl_1_bss_E0[j][0], 0, digit100);
            HuSprBankSet(lbl_1_bss_E0[j][1], 0, digit10);
            HuSprBankSet(lbl_1_bss_E0[j][2], 0, digit1);
        }
    }
    lbl_1_bss_B8[0] = MgScoreInit(0xA20078);
    HuPrcSetStat(lbl_1_bss_B8[0]->proc, 4);
    MgScoreMaxDigitSet(lbl_1_bss_B8[0], 2);
    MgScoreValueSet(lbl_1_bss_B8[0], lbl_1_bss_1E4->quizNo);
    MgScorePosSet(lbl_1_bss_B8[0], 186.0f, 135.0f);
    MgScoreDispOff(lbl_1_bss_B8[0]);
    MgScorePriSet(lbl_1_bss_B8[0], 50);
    lbl_1_bss_DC = HuSprAnimDataRead(0xA2006C);
    lbl_1_bss_D8 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_D8, 0, HuSprCreate(lbl_1_bss_DC, 1500, 0));
    HuSprPosSet(lbl_1_bss_D8, 0, 288.0f, 140.0f);
    HuSprAttrSet(lbl_1_bss_D8, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_B8[1] = MgScoreInit(0xA20078);
    HuPrcSetStat(lbl_1_bss_B8[1]->proc, 4);
    MgScoreMaxDigitSet(lbl_1_bss_B8[1], 2);
    MgScoreValueSet(lbl_1_bss_B8[1], lbl_1_bss_1E4->playerNum * 5);
    MgScorePosSet(lbl_1_bss_B8[1], 338.0f, 145.0f);
    MgScoreDispOff(lbl_1_bss_B8[1]);
    MgScorePriSet(lbl_1_bss_B8[1], 50);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            charNo = lbl_1_bss_1E4->charNo[i];
            lbl_1_bss_C8[i] = HuSprAnimDataRead(charNo + 0xA2006D);
            lbl_1_bss_C0[i] = HuSprGrpCreate(1);
            HuSprGrpMemberSet(lbl_1_bss_C0[i], 0, HuSprCreate(lbl_1_bss_C8[i], 1500, 0));
            HuSprPosSet(lbl_1_bss_C0[i], 0, (i * 128 + 95), 214.0f);
            HuSprAttrSet(lbl_1_bss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    lbl_1_bss_B6 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 23, 5);
    lbl_1_bss_B4 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 13, 0);
    HuWinDispOff(lbl_1_bss_B6);
    HuWinPriSet(lbl_1_bss_B6, 50);
    HuWinDispOff(lbl_1_bss_B4);
    HuWinPriSet(lbl_1_bss_B4, 50);
    lbl_1_bss_88 = HuWinCreate(16.0f, 352.0f, 544, 128, 0);
    HuWinPosSet(lbl_1_bss_88, 16.0f, 352.0f);
    HuWinBGTPLvlSet(lbl_1_bss_88, 0.0f);
    HuWinMesSpeedSet(lbl_1_bss_88, 0);
    HuWinPriSet(lbl_1_bss_88, 50);
    HuWinAttrSet(lbl_1_bss_88, HUWIN_ATTR_ALIGN_CENTER);
}

void fn_1_6C90(void)
{
    s32 i;
    s32 digit100;
    s32 score;
    s32 digit10;
    s32 digit1;

    MgScoreValueSet(lbl_1_bss_B8[0], lbl_1_bss_1E4->quizNo);
    MgScoreValueSet(lbl_1_bss_B8[1], lbl_1_bss_1E4->playerNum * 5);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            score = lbl_1_bss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(lbl_1_bss_E0[i][0], 0, digit100);
            HuSprBankSet(lbl_1_bss_E0[i][1], 0, digit10);
            HuSprBankSet(lbl_1_bss_E0[i][2], 0, digit1);
        }
    }
}

void fn_1_6DE4(void)
{
    s32 i;
    s32 j;

    HuSprAttrReset(lbl_1_bss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrReset(lbl_1_bss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            for (j = 0; j < 3; j++) {
                HuSprAttrReset(lbl_1_bss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
            }
        }
    }
    HuSprAttrReset(lbl_1_bss_D8, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            HuSprAttrReset(lbl_1_bss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    MgScoreDispOn(lbl_1_bss_B8[0]);
    MgScoreDispOn(lbl_1_bss_B8[1]);
}

void fn_1_6F38(void)
{
    s32 i;
    s32 j;

    HuSprAttrSet(lbl_1_bss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(lbl_1_bss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    HuSprAttrSet(lbl_1_bss_D8, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        if (fn_1_9148(i) != 0) {
            HuSprAttrSet(lbl_1_bss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    MgScoreDispOff(lbl_1_bss_B8[0]);
    MgScoreDispOff(lbl_1_bss_B8[1]);
}

/* Draws the quiz on its normal layer again */
void fn_1_707C(void)
{
    s32 i;

    HuSprGrpDrawNoSet(lbl_1_bss_2D8[0], 0);
    HuSprDrawNoSet(lbl_1_bss_176, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_174, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_172, 0, 0);
    HuSprGrpDrawNoSet(lbl_1_bss_16C[0], 0);
    if (fn_1_9330() != 8) {
        HuSprDrawNoSet(lbl_1_bss_18A, 0, 0);
    }
    if (lbl_1_data_208 != -1) {
        HuWinDrawNoSet(lbl_1_data_208, 0);
    }
    HuWinDrawNoSet(lbl_1_bss_92[0], 0);
    HuWinDrawNoSet(lbl_1_bss_90, 0);
    HuWinDrawNoSet(lbl_1_bss_8E, 0);
    HuWinDrawNoSet(lbl_1_bss_8C, 0);
    HuSprDrawNoSet(lbl_1_bss_180[0], 0, 0);
    HuSprDrawNoSet(lbl_1_bss_17E, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_17C, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_17A, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_9C, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_9A, 0, 0);
    HuSprDrawNoSet(lbl_1_bss_178, 0, 0);
    if (lbl_1_data_20A != -1) {
        HuSprDrawNoSet(lbl_1_data_20A, 0, 0);
    }
    if (lbl_1_data_20C != -1) {
        HuSprDrawNoSet(lbl_1_data_20C, 0, 0);
    }
    if (lbl_1_data_20E != -1) {
        HuSprDrawNoSet(lbl_1_data_20E, 0, 0);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_data_210[i] != -1) {
            HuSprDrawNoSet(lbl_1_data_210[i], 0, 0);
        }
    }
    if (lbl_1_data_218 != -1) {
        HuSprDrawNoSet(lbl_1_data_218, 0, 0);
    }
    if (lbl_1_data_21A != -1) {
        HuSprDrawNoSet(lbl_1_data_21A, 0, 0);
    }
}

/* Moves the quiz to a layer the pause screen does not show */
void fn_1_7380(void)
{
    s32 i;

    HuSprGrpDrawNoSet(lbl_1_bss_2D8[0], 64);
    if (lbl_1_data_208 != -1) {
        HuWinDrawNoSet(lbl_1_data_208, 64);
    }
    HuWinDrawNoSet(lbl_1_bss_92[0], 64);
    HuWinDrawNoSet(lbl_1_bss_90, 64);
    HuWinDrawNoSet(lbl_1_bss_8E, 64);
    HuWinDrawNoSet(lbl_1_bss_8C, 64);
    HuSprDrawNoSet(lbl_1_bss_176, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_174, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_172, 0, 64);
    HuSprGrpDrawNoSet(lbl_1_bss_16C[0], 64);
    if (fn_1_9330() != 8) {
        HuSprDrawNoSet(lbl_1_bss_18A, 0, 64);
    }
    HuSprDrawNoSet(lbl_1_bss_180[0], 0, 64);
    HuSprDrawNoSet(lbl_1_bss_17E, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_17C, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_17A, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_9C, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_9A, 0, 64);
    HuSprDrawNoSet(lbl_1_bss_178, 0, 64);
    if (lbl_1_data_20A != -1) {
        HuSprDrawNoSet(lbl_1_data_20A, 0, 64);
    }
    if (lbl_1_data_20C != -1) {
        HuSprDrawNoSet(lbl_1_data_20C, 0, 64);
    }
    if (lbl_1_data_20E != -1) {
        HuSprDrawNoSet(lbl_1_data_20E, 0, 64);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_data_210[i] != -1) {
            HuSprDrawNoSet(lbl_1_data_210[i], 0, 64);
        }
    }
    if (lbl_1_data_218 != -1) {
        HuSprDrawNoSet(lbl_1_data_218, 0, 64);
    }
    if (lbl_1_data_21A != -1) {
        HuSprDrawNoSet(lbl_1_data_21A, 0, 64);
    }
}

void fn_1_7684(void)
{
    HuSprGrpDrawNoSet(lbl_1_bss_1F8[0], 0);
    HuSprGrpDrawNoSet(lbl_1_bss_2D8[0], 0);
    if (lbl_1_data_208 != -1) {
        HuWinDrawNoSet(lbl_1_data_208, 0);
    }
    HuWinDrawNoSet(lbl_1_bss_92[0], 0);
    HuWinDrawNoSet(lbl_1_bss_90, 0);
    HuWinDrawNoSet(lbl_1_bss_8E, 0);
    HuWinDrawNoSet(lbl_1_bss_8C, 0);
}

void fn_1_7740(void)
{
    HuSprGrpDrawNoSet(lbl_1_bss_1F8[0], 64);
    HuSprGrpDrawNoSet(lbl_1_bss_2D8[0], 64);
    if (lbl_1_data_208 != -1) {
        HuWinDrawNoSet(lbl_1_data_208, 64);
    }
    HuWinDrawNoSet(lbl_1_bss_92[0], 64);
    HuWinDrawNoSet(lbl_1_bss_90, 64);
    HuWinDrawNoSet(lbl_1_bss_8E, 64);
    HuWinDrawNoSet(lbl_1_bss_8C, 64);
}

void fn_1_77FC(s32 mode)
{
    if (mode == 0) {
        if (lbl_1_bss_C) {
            HuPrcKill(lbl_1_bss_C);
            lbl_1_bss_C = NULL;
        }
        HuSprAttrSet(lbl_1_bss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(lbl_1_bss_17E, 0, HUSPR_ATTR_DISPOFF);
    } else if (mode == 1) {
        HuSprAttrReset(lbl_1_bss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(lbl_1_bss_17E, 0, HUSPR_ATTR_DISPOFF);
        if (!lbl_1_bss_C) {
            lbl_1_bss_C = HuPrcChildCreate(fn_1_E388, 100, 0x1800, 0, lbl_1_bss_254);
        }
    } else if (mode == 3) {
        fn_1_7B1C();
        HuPrcSleep(20);
        HuSprAttrSet(lbl_1_bss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_180[0], 0, 0.0f, 0.0f);
        HuSprGrpAttrSet(lbl_1_bss_17E, HUSPR_ATTR_DISPOFF);
        HuSprGrpAttrReset(lbl_1_bss_17C, HUSPR_ATTR_DISPOFF);
    } else if (mode == 2) {
        if (lbl_1_bss_C) {
            HuPrcKill(lbl_1_bss_C);
            lbl_1_bss_C = NULL;
        }
        fn_1_7BD0();
        HuPrcSleep(30);
        HuSprAttrSet(lbl_1_bss_17E, 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(lbl_1_bss_17C, 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_17E, 0, 0.0f, 0.0f);
    } else if (mode == 4) {
        if (lbl_1_bss_C) {
            HuPrcKill(lbl_1_bss_C);
            lbl_1_bss_C = NULL;
        }
        HuAudFXPlay(1049);
        fn_1_7B1C();
        fn_1_7B78();
        HuPrcSleep(30);
        HuSprAttrSet(lbl_1_bss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_180[0], 0, 0.0f, 0.0f);
        HuSprAttrSet(lbl_1_bss_17E, 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(lbl_1_bss_17E, 0, 0.0f, 0.0f);
    }
}

void fn_1_7B1C(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        HuPrcChildCreate(fn_1_7C28, 100, 0x1800, 0, lbl_1_bss_254);
    }
}

void fn_1_7B78(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        HuPrcChildCreate(fn_1_7F34, 100, 0x1800, 0, HuPrcCurrentGet());
    }
}

void fn_1_7BD0(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        HuPrcChildCreate(fn_1_81CC, 100, 0x1800, 0, HuPrcCurrentGet());
    }
}

void fn_1_7C28(void)
{
    HUSPR_GROUPID grpId;
    s32 delay;
    ANIMDATA *anim;
    float angle;
    float scale;
    float tpLvl;
    float speed;
    HuVec2f pos;

    anim = HuSprAnimDataRead(0xA20022);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
    speed = 3.0f;
    pos.x = 506.0 + 25.0 * HuSin((360.0f / 255.0f) * (u8)frand());
    pos.y = 65.0 + 25.0 * HuCos((360.0f / 255.0f) * (u8)frand());
    HuSprGrpPosSet(grpId, pos.x, pos.y);
    HuSprScaleSet(grpId, 0, 0.0f, 0.0f);
    angle = 0.0f;
    scale = 0.0f;
    tpLvl = 1.0f;
    delay = (s16)frandmod(20);
    HuPrcSleep(delay);
    while (1) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(grpId, 64);
        } else {
            HuSprGrpDrawNoSet(grpId, 0);
        }
        HuPrcVSleep();
        scale = 1.5 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        HuSprZRotSet(grpId, 0, scale);
        HuSprScaleSet(grpId, 0, scale, scale);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        angle += speed;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_7F34(void)
{
    HUSPR_GROUPID grpId;
    s32 delay;
    ANIMDATA *anim;
    float angle;
    float scale;
    float tpLvl;
    float speed;
    HuVec2f pos;

    anim = HuSprAnimDataRead(0xA20023);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
    speed = 3.0f;
    pos.x = 504.0 + 45.0 * HuSin((360.0f / 255.0f) * (u8)frand());
    pos.y = 99.0f;
    HuSprGrpPosSet(grpId, pos.x, pos.y);
    HuSprScaleSet(grpId, 0, 0.0f, 0.0f);
    angle = 0.0f;
    scale = 0.0f;
    tpLvl = 1.0f;
    delay = (s16)frandmod(20);
    HuPrcSleep(delay);
    while (1) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(grpId, 64);
        } else {
            HuSprGrpDrawNoSet(grpId, 0);
        }
        HuPrcVSleep();
        scale = 1.5 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        HuSprZRotSet(grpId, 0, scale);
        HuSprScaleSet(grpId, 0, scale, scale);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        angle += speed;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_81CC(void)
{
    HUSPR_GROUPID grpId;
    s32 delay;
    ANIMDATA *anim;
    float angle;
    float scale;
    float tpLvl;
    float speed;
    HuVec2f pos;

    anim = HuSprAnimDataRead(0xA20023);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 50, 0));
    speed = 3.0f;
    pos.x = 504.0 + 25.0 * HuSin((360.0f / 255.0f) * (u8)frand());
    pos.y = 99.0f;
    HuSprGrpPosSet(grpId, pos.x, pos.y);
    HuSprScaleSet(grpId, 0, 0.0f, 0.0f);
    angle = 0.0f;
    scale = 0.0f;
    tpLvl = 1.0f;
    delay = (s16)frandmod(20);
    HuPrcSleep(delay);
    while (1) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(grpId, 64);
        } else {
            HuSprGrpDrawNoSet(grpId, 0);
        }
        HuPrcVSleep();
        scale = 1.5 * HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        HuSprZRotSet(grpId, 0, scale);
        HuSprScaleSet(grpId, 0, scale, scale);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        angle += speed;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_8464(void)
{
    while (1) {
        HuPrcChildCreate(fn_1_84A0, 100, 0x1800, 0, lbl_1_bss_254);
        HuPrcSleep(20);
    }
}

void fn_1_84A0(void)
{
    HUSPR_GROUPID grpId;
    ANIMDATA *anim;
    float angle;
    float angle2;
    float tpLvl;
    float scale;

    anim = HuSprAnimDataRead(0xA2001F);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 47, 0));
    HuSprPosSet(grpId, 0, 516.0f, 362.0f);
    HuSprTPLvlSet(grpId, 0, 0.0f);
    angle = 90.0f;
    angle2 = 0.0f;
    while (1) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(grpId, 64);
        } else {
            HuSprGrpDrawNoSet(grpId, 0);
        }
        HuPrcVSleep();
        scale = HuSin(angle);
        tpLvl = HuSin(angle2);
        HuSprScaleSet(grpId, 0, scale, scale);
        HuSprTPLvlSet(grpId, 0, tpLvl);
        angle += 2.0f;
        angle2 += 2.0f;
        if (tpLvl >= 1.0f) {
            tpLvl = 1.0f;
        }
        if (angle >= 180.0f) {
            break;
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* Blinks the mark for a right or a wrong answer */
void fn_1_868C(s32 correctF)
{
    if (correctF != 0) {
        HuAudFXPlay(10);
        lbl_1_bss_84 = lbl_1_bss_9C;
        fn_1_F820(3);
    } else {
        HuAudFXPlay(11);
        lbl_1_bss_84 = lbl_1_bss_9A;
    }
    HuPrcChildCreate(fn_1_8728, 100, 0x1800, 0, lbl_1_bss_254);
}

void fn_1_8728(void)
{
    HuSprAttrReset(lbl_1_bss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrSet(lbl_1_bss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrReset(lbl_1_bss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrSet(lbl_1_bss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_87B8(void)
{
    s32 time;
    float angle;
    float scale;

    time = 0;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.3f * HuSin(angle);
        HuSprScaleSet(lbl_1_bss_2D8[0], 1, scale, scale);
        angle += 5.0f;
        if (angle >= 180.0f) {
            angle = 0.0f;
        }
        time++;
    }
}

void fn_1_888C(s32 result, s32 mode)
{
    s32 i;

    if (mode == 0 || mode == 1) {
        if (result != 0) {
            for (i = 0; i < 15; i++) {
                HuPrcChildCreate(fn_1_53F0, 100, 0x1800, 0, lbl_1_bss_254);
            }
            fn_1_8E1C();
        } else {
            fn_1_8F74();
        }
    } else if (mode == 3) {
        if (result != 0) {
            fn_1_8F74();
        } else {
            fn_1_899C();
        }
    } else if (mode == 6) {
        if (result != 0) {
            for (i = 0; i < 15; i++) {
                HuPrcChildCreate(fn_1_53F0, 100, 0x1800, 0, lbl_1_bss_254);
            }
            fn_1_8E1C();
        } else {
            fn_1_8F74();
        }
    }
}

void fn_1_899C(void)
{
    s32 i;
    float angle;
    float tpLvl;

    angle = 0.0f;
    HuAudFXPlay(1301);
    for (i = 0; i < 15; i++) {
        HuPrcChildCreate(fn_1_8BAC, 100, 0x1800, 0, lbl_1_bss_254);
    }
    HuPrcSleep(45);
    HuSprTPLvlSet(lbl_1_bss_1B4, 0, 0.0f);
    HuSprAttrReset(lbl_1_bss_1B4, 0, HUSPR_ATTR_DISPOFF);
    while (1) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(lbl_1_bss_1B4, 64);
        } else {
            HuSprGrpDrawNoSet(lbl_1_bss_1B4, 0);
        }
        HuPrcVSleep();
        tpLvl = HuSin(angle);
        HuSprTPLvlSet(lbl_1_bss_1B4, 0, tpLvl);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    fn_1_12A6C(0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 5);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    HuSprAttrSet(lbl_1_bss_18A, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(lbl_1_bss_1B4, 0, HUSPR_ATTR_DISPOFF);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 5);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    fn_1_12A6C(1);
}

void fn_1_8BAC(void)
{
    HUSPR_GROUPID grpId;
    s32 i;
    s32 delay;
    float posX;
    float posY;
    float centerX;
    float centerY;
    float dir;
    float dist;
    float speedX;
    float speedY;

    dir = 2.0f * frandf();
    dist = frandf();
    delay = frandmod(10);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_1D8[0], 49, 0));
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_NOANIM);
    HuPrcSleep(delay);
    centerX = 401.0f;
    centerY = 62.0f;
    posX = centerX + 35.0 * (dist * sin(M_PI * dir));
    posY = centerY + 35.0 * (dist * cos(M_PI * dir));
    speedX = (centerX - posX) / 45.0f;
    speedY = (centerY - posY) / 45.0f;
    HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(grpId, 0, HUSPR_ATTR_NOANIM);
    for (i = 0; i < 45; i++) {
        if (lbl_1_bss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(grpId, 64);
        } else {
            HuSprGrpDrawNoSet(grpId, 0);
        }
        HuPrcVSleep();
        posX += speedX;
        posY += speedY;
        HuSprPosSet(grpId, 0, posX, posY);
        if (i == 10) {
            HuSprGrpKill(grpId);
            grpId = HuSprGrpCreate(1);
            HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_1D8[1], 49, 0));
            HuSprPosSet(grpId, 0, posX, posY);
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_8E1C(void)
{
    float angle;
    float scale;
    float tpLvl;

    scale = 1.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        HuSprScaleSet(lbl_1_bss_18A, 0, scale, scale);
        HuSprTPLvlSet(lbl_1_bss_18A, 0, tpLvl);
        scale = 1.0 + HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        angle += 1.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_18A, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_8F74(void)
{
    float angle;
    float scale;
    float tpLvl;

    scale = 1.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        HuSprScaleSet(lbl_1_bss_18A, 0, scale, scale);
        HuSprTPLvlSet(lbl_1_bss_18A, 0, tpLvl);
        scale = 1.0 - HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_18A, 0, HUSPR_ATTR_DISPOFF);
}
