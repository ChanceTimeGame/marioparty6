#include "game/object.h"
#include "game/window.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/gamework.h"
#include "math.h"
/* sprintf is called unprototyped (no crclr cr1eq before the call): no stdio.h */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);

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

static void MesChkMainProc(void);
static void MesChkMain(void);
static void MesChkWinSizeGet(u32 mess, HuVec2f *size);

static OMOBJMAN *MesChkObjMan;

void ObjectSetup(void)
{
    OSReport("******* Message Checker *********\n");
    MesChkObjMan = omInitObjMan(50, 8192);
    HuWinInit(0);
    HuPrcChildCreate(MesChkMainProc, 1000, 0x3000, 0, MesChkObjMan);
}

static char *MesChkDirTbl[] = {
    "001_chara_name",
    "002_sys_guide",
    "003_map_name",
    "004_tag_name",
    "005_mgpack_name",
    "006_mg_name",
    "007_staff_name",
    "008_sbank_item",
    "009_mbook_page",
    "010_file_select",
    "012_all_main_menu",
    "013_opening",
    "014_ending",
    "020_party_setting",
    "021_party_results",
    "030_single_setting",
    "031_single_result",
    "040_mgm_main_menu",
    "041_mgm_free",
    "042_mgm_katinuki",
    "043_mgm_tournament",
    "044_mgm_decathlon",
    "045_mgm_renshou",
    "046_mgm_bingo",
    "060_sbank_main_menu",
    "061_option_single",
    "062_option_sound",
    "070_mic_setting",
    "071_micquiz",
    "072_micquiz_i",
    "073_micquiz_q",
    "074_micquiz_tutorial",
    "075_micquiz_moriage",
    "076_quiz_chara",
    "077_micquiz_intro",
    "079_quiz_lv",
    "090_micgo",
    "094_micgosuport",
    "200_Board_ope",
    "201_Board_star",
    "204_Board_pause",
    "206_Board_gate",
    "208_Board_tutorial",
    "209_Board_single",
    "210_Board_opening",
    "211_Board_snpc",
    "215_Board_blast5",
    "220_Board_w01",
    "221_Board_w02",
    "222_Board_w03",
    "223_Board_w04",
    "224_Board_w05",
    "225_Board_w06",
    "230_Capsule_Ex01",
    "231_Capsule_Ex02",
    "234_Capsule_Ex99",
    "235_Capsule_Ex98",
    "241_ShopEvent",
    "242_CapsuleMasu",
    "243_TeresaMasu",
    "244_MiracleMasu",
    "245_KettouMasu",
    "246_DonkeyMasu",
    "247_KoopaMasu",
    "248_mgc_battle",
    "500_mg_inst",
    "598_mg_inst_sys",
    "600_option_mess",
    "647_mess",
    "665_mic_min",
    "677_message",
    "679_mg_mess",
    "LANGUAGE",
    "mic_retyping",
    "saf_test",
    NULL,
};

static u32 MesChkLangMesTbl[] = {
    0x480001,
    0x480001,
    0x480004,
    0x480007,
    0x48000A,
    0x48000D,
};

static void MesChkMainProc(void)
{
    WipeCreate(WIPE_MODE_IN, 0, 30);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    MesChkMain();
    WipeCreate(WIPE_MODE_OUT, 0, 30);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

static void MesChkMain(void)
{
    s16 i;
    char *str;
    HUWINID mesWin;
    HUWINID mesNoWin;
    HUWINID dirWin;
    HUWINID langWin;
    s16 temp;
    s16 start;
    s16 dirNo;
    BOOL backF;
    s16 maxNum;
    u32 mess;
    BOOL ffF;
    HUWIN *winP;
    s16 btn;
    HuVec2f size;
    char buf[12];

    for (i = 0; MesChkDirTbl[i] != 0; i++) {
        for (str = MesChkDirTbl[i]; *str != 0; str++) {
            if (*str == '_') {
                *str = '=';
            }
            if (*str == '.') {
                *str = 0;
            }
        }
    }
    mesNoWin = HuWinCreate(478, 32, 82, 42, 0);
    HuWinAttrSet(mesNoWin, 0x800);
    HuWinMesSpeedSet(mesNoWin, 0);
    HuWinScaleSet(mesNoWin, 0.8f, 0.8f);
    dirWin = HuWinCreate(24, 32, 522, 42, 0);
    HuWinMesSpeedSet(dirWin, 0);
    HuWinScaleSet(dirWin, 0.8f, 0.8f);
    langWin = HuWinCreate(350, 32, 346, 42, 0);
    HuWinMesSpeedSet(langWin, 0);
    HuWinScaleSet(langWin, 0.8f, 0.8f);
    HuWinBGTPLvlSet(langWin, 0);
    HuWinMesSet(langWin, MesChkLangMesTbl[GwLanguage]);
    dirNo = start = 0;
    backF = FALSE;
    while (MesChkDirTbl[dirNo] != 0) {
        HuWinMesSet(dirWin, (u32)MesChkDirTbl[dirNo]);
        maxNum = HuWinMesMaxNumGet(dirNo << 16);
        if (backF == FALSE) {
            start = 0;
        } else {
            backF = FALSE;
            start = maxNum - 1;
        }
        for (i = start; i < maxNum; i++) {
            sprintf(buf, "%d", i);
            HuWinMesSet(mesNoWin, (u32)buf);
            mess = (dirNo << 16) | i;
            MesChkWinSizeGet(mess, &size);
            if (size.x == 255) {
                HuWinMesMaxSizeGet(1, &size, mess);
            } else {
                temp = size.x;
                size.x = (temp * 21 + 31) & 0xFFF0;
                temp = size.y;
                size.y = (temp * 26 + 31) & 0xFFF0;
            }
            mesWin = HuWinCreate(-10000, 200, size.x, size.y, 0);
            HuWinMesSpeedSet(mesWin, 0);
            ffF = FALSE;
            for (str = HuWinMesPtrGet(mess); *str != 0; str++) {
                if (*str == 0xFF) {
                    ffF = TRUE;
                }
            }
            winP = &winData[mesWin];
            winP->pushKey = 0x1F60;
            HuWinMesSet(mesWin, mess);
            while (winP->stat != 0) {
                HuPadBtnDown[0] = HuPadBtnRep[0];
                HuPrcVSleep();
            }
            if (ffF == FALSE) {
                while (!(HuPadBtnRep[0] & 0x1F60)) {
                    HuPrcVSleep();
                }
                winP->activePadKey = HuPadBtnRep[0];
            }
            btn = winP->activePadKey;
            HuWinKill(mesWin);
            if (btn & PAD_BUTTON_START) {
                return;
            }
            if (btn & PAD_TRIGGER_R) {
                break;
            }
            if (btn & PAD_TRIGGER_L) {
                dirNo -= 2;
                if (dirNo < 0) {
                    dirNo = -1;
                }
                break;
            }
            if (btn & (PAD_BUTTON_X | PAD_BUTTON_Y)) {
                if (btn & PAD_BUTTON_X) {
                    GwLanguage++;
                    if (GwLanguage > 5) {
                        GwLanguage = 1;
                    }
                } else {
                    GwLanguage--;
                    if (GwLanguage <= 0) {
                        GwLanguage = 5;
                    }
                }
                GWLanguageSet(GwLanguage);
                GwCommonOrig.languageNo = GwLanguage;
                HuWinMesLanguageSet(GwLanguage);
                HuWinMesRead();
                HuWinMesSet(langWin, MesChkLangMesTbl[GwLanguage]);
                i--;
            } else if (btn & PAD_BUTTON_B) {
                i -= 2;
                if (i < 0) {
                    i = -1;
                    dirNo -= 2;
                    if (dirNo < 0) {
                        dirNo = -1;
                    }
                    backF = TRUE;
                    break;
                }
            }
            HuPrcVSleep();
        }
        dirNo++;
        if (MesChkDirTbl[dirNo] == 0) {
            dirNo = 0;
        }
        HuPrcVSleep();
    }
}

static void MesChkWinSizeGet(u32 mess, HuVec2f *size)
{
    u32 dirNo = mess >> 16;
    u32 mesNo = mess & 0xFFFF;
    u32 *data = messDataPtr;

    if (dirNo >= *data) {
        OSReport("Error: Message Dir Over\n");
    }
    data++;
    data += data[dirNo] / 4;
    if (mesNo >= *data) {
        OSReport("Error: Message Number Over\n");
    }
    data++;
    data += data[mesNo] / 4;
    size->x = *data >> 16;
    size->y = *data & 0xFFFF;
}
