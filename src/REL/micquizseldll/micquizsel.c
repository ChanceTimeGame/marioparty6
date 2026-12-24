#include "REL/micquizseldll/micquizsel.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;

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
    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    if (omovlevtno == 0) {
        omOvlHisChg(0, 106, 1, his->stat);
        mqBss_1E4->selType = 0;
        mqBss_1E4->selDifficulty = 0;
        mqBss_1E4->selPicture = 0;
        mqBss_1E4->selCount = 0;
        mqBss_1E4->selMemory = 0;
        mqBss_1E4->selCompare = 0;
        mqBss_1E4->selVariety = 0;
        mqBss_1E4->randF = 0;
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
                mqBss_1E4->difficulty = mqBss_1E4->selDifficulty;
                mqBss_1E4->type = mqBss_1E4->selType;
                mqBss_1E4->turnPlayer = 0;
                mqBss_1E4->unk4C = 8;
                for (i = 0; i < 4; i++) {
                    mqBss_1E4->score[i] = 0;
                    mqBss_1E4->charNo[i] = GwPlayerConf[i].charNo;
                    mqBss_1E4->unk44[i] = 1;
                }
                mqBss_1E4->playerNum = 0;
                for (i = 0; i < 4; i++) {
                    if (GwPlayerConf[i].type != 0) {
                        mqBss_1E4->playerF[i] = 0;
                    } else {
                        mqBss_1E4->playerF[i] = 1;
                        mqBss_1E4->playerNum++;
                    }
                }
                GameMesPauseEnable(0);
                _SetFlag(0x1000B);
                if (mqBss_1E4->selType == 5) {
                    mqBss_1E4->unk50 = 1;
                } else {
                    mqBss_1E4->unk50 = 0;
                }
                if (mqBss_1E4->selType == 6) {
                    mqBss_1E4->unk4C = 3;
                }
                if (mqBss_1E4->selType == 7) {
                    mqBss_1E4->unk4C = 8;
                }
                if (mqBss_1E4->selType == 2) {
                    if (mqBss_1E4->randF != 0) {
                        hideF = frandmod(2);
                    } else {
                        hideF = mqBss_1E4->selMemory;
                    }
                    if (hideF == 0) {
                        omOvlCallEx(104, 1, 0, 0);
                    } else {
                        omOvlCallEx(103, 1, 0, 0);
                    }
                } else {
                    omOvlCallEx(lbl_1_data_388[mqBss_1E4->selType], 1, 0, 0);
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
        mqBss_1E4->selType--;
        if (mqBss_1E4->selType < 0) {
            mqBss_1E4->selType = 7;
        }
    } else if ((HuPadDStkRep[0] & 4) != 0) {
        mqBss_1E4->selType++;
        if (mqBss_1E4->selType >= 8) {
            mqBss_1E4->selType = 0;
        }
    } else if ((HuPadDStkRep[0] & 1) != 0) {
        mqBss_1E4->selDifficulty--;
        if (mqBss_1E4->selDifficulty < 0) {
            mqBss_1E4->selDifficulty = 4;
        }
    } else if ((HuPadDStkRep[0] & 2) != 0) {
        mqBss_1E4->selDifficulty++;
        if (mqBss_1E4->selDifficulty >= 5) {
            mqBss_1E4->selDifficulty = 0;
        }
    } else {
        if ((HuPadBtnDown[0] & PAD_BUTTON_START) != 0) {
            mqBss_1E4->randF = 1;
            return 1;
        }
        if ((HuPadBtnDown[0] & PAD_BUTTON_A) != 0) {
            mqBss_1E4->randF = 0;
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

    maxNo = lbl_1_data_398[mqBss_1E4->selType];
    if (maxNo != -1) {
        if ((HuPadBtnDown[0] & PAD_TRIGGER_L) != 0) {
            if (mqBss_1E4->selType == 0) {
                mqBss_1E4->selPicture--;
                if (mqBss_1E4->selPicture < 0) {
                    mqBss_1E4->selPicture = maxNo;
                }
            } else if (mqBss_1E4->selType == 1) {
                mqBss_1E4->selCount--;
                if (mqBss_1E4->selCount < 0) {
                    mqBss_1E4->selCount = maxNo;
                }
            } else if (mqBss_1E4->selType == 2) {
                mqBss_1E4->selMemory--;
                if (mqBss_1E4->selMemory < 0) {
                    mqBss_1E4->selMemory = maxNo;
                }
            } else if (mqBss_1E4->selType == 3) {
                mqBss_1E4->selCompare--;
                if (mqBss_1E4->selCompare < 0) {
                    mqBss_1E4->selCompare = maxNo;
                }
            } else if (mqBss_1E4->selType == 4) {
                mqBss_1E4->selVariety--;
                if (mqBss_1E4->selVariety < 0) {
                    mqBss_1E4->selVariety = maxNo;
                }
            }
        } else if ((HuPadBtnDown[0] & PAD_TRIGGER_R) != 0) {
            if (mqBss_1E4->selType == 0) {
                mqBss_1E4->selPicture++;
                if (mqBss_1E4->selPicture > maxNo) {
                    mqBss_1E4->selPicture = 0;
                }
            } else if (mqBss_1E4->selType == 1) {
                mqBss_1E4->selCount++;
                if (mqBss_1E4->selCount > maxNo) {
                    mqBss_1E4->selCount = 0;
                }
            } else if (mqBss_1E4->selType == 2) {
                mqBss_1E4->selMemory++;
                if (mqBss_1E4->selMemory > maxNo) {
                    mqBss_1E4->selMemory = 0;
                }
            } else if (mqBss_1E4->selType == 3) {
                mqBss_1E4->selCompare++;
                if (mqBss_1E4->selCompare > maxNo) {
                    mqBss_1E4->selCompare = 0;
                }
            } else if (mqBss_1E4->selType == 4) {
                mqBss_1E4->selVariety++;
                if (mqBss_1E4->selVariety > maxNo) {
                    mqBss_1E4->selVariety = 0;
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
    print8(416, 40, 2.0f, "<DIFF:%d>", mqBss_1E4->selDifficulty);
    if (mqBss_1E4->selType == 0) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 104, 2.0f, lbl_1_data_424[0]);
    if (mqBss_1E4->selType == 1) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 136, 2.0f, lbl_1_data_424[1]);
    if (mqBss_1E4->selType == 2) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 168, 2.0f, lbl_1_data_424[2]);
    if (mqBss_1E4->selType == 3) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 200, 2.0f, lbl_1_data_424[3]);
    if (mqBss_1E4->selType == 4) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 232, 2.0f, lbl_1_data_424[4]);
    if (mqBss_1E4->selType == 5) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 264, 2.0f, lbl_1_data_424[5]);
    if (mqBss_1E4->selType == 6) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 296, 2.0f, lbl_1_data_424[6]);
    if (mqBss_1E4->selType == 7) {
        fontcolor = 14;
    } else {
        fontcolor = 15;
    }
    print8(16, 328, 2.0f, lbl_1_data_424[7]);
    fontcolor = 12;
    print8(304, 104, 2.0f, "%s", lbl_1_data_45C[mqBss_1E4->selPicture]);
    print8(304, 136, 2.0f, "%s", lbl_1_data_47C[mqBss_1E4->selCount]);
    print8(304, 168, 2.0f, "%s", lbl_1_data_494[mqBss_1E4->selMemory]);
    print8(304, 200, 2.0f, "%s", lbl_1_data_4B4[mqBss_1E4->selCompare]);
    print8(304, 232, 2.0f, "%s", lbl_1_data_4D8[mqBss_1E4->selVariety]);
}

#include "REL/micquiz/micquiz.inc"
