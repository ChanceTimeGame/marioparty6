#include "REL/micquizmyokodll/myoko.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#include "REL/micquiz/micquiz_var.inc"

GAMEMESID lbl_1_bss_330; /* "start" */
/* .bss comes out in reverse definition order */
HUPROCESS *lbl_1_bss_2B8;
HUPROCESS *lbl_1_bss_2A4[MYOKO_HOUSE_MAX]; /* fn_1_3258 of each house */
MYOKO_HOUSE lbl_1_bss_128[MYOKO_HOUSE_MAX];
MYOKO_STAGE lbl_1_bss_10A;
MYOKO_PLAYER lbl_1_bss_F4;
MYOKO_QUESTION lbl_1_bss_D4;
MYOKO_NPC lbl_1_bss_98[MYOKO_NPC_MAX];
MYOKO_PHOTO lbl_1_bss_54;
HU3D_MODELID lbl_1_bss_48[MYOKO_ITEM_MAX]; /* the first model of each item, the source of the links */
HU3D_MODELID lbl_1_bss_20[MYOKO_ANSWER_MAX]; /* the items or enemies that the answer shows */
s32 lbl_1_bss_1C; /* the music */


#include "REL/micquiz/micquiz.inc"

s32 lbl_1_data_384 = -1; /* unused */
s16 lbl_1_data_388[MYOKO_HOUSE_MAX] = { 0, 0, 0, 0, 80 };
u32 lbl_1_data_394[5][2] = {
    { 0x1E0013, 0x1E0033 },
    { 0x1E0014, 0x1E0034 },
    { 0x1E0015, 0x1E0035 },
    { 0x1E0016, 0x1E0036 },
    { 0x1C001D, 0x1C0055 },
};
u32 lbl_1_data_3BC[MYOKO_HOUSE_MAX] = { 0x1E0017, 0x1E0018, 0x1E0019, 0x1E001A, 0x1E001B };
u32 lbl_1_data_3D0[MYOKO_ITEM_MAX] = { 0x1E001C, 0x1E001D, 0x1E001F, 0x1E0020, 0x1E0021 };
u32 lbl_1_data_3E4[MYOKO_NPC_MAX] = { 0x21000C, 0x21000D, 0x21000E, 0x210011, 0x21000F, 0x210010 };
s16 lbl_1_data_3FC[5] = { 1, 2, 3, 4, 5 }; /* number of houses, by difficulty */
HuVecF lbl_1_data_408 = { -2000.0f, 10000.0f, -400.0f };
HuVecF lbl_1_data_414 = { -0.4f, -0.8f, -0.8f };
GXColor lbl_1_data_420 = { 192, 192, 192, 192 };
u32 lbl_1_data_424[MYOKO_NPC_MAX] = { 0xA50000, 0xA50005, 0xA5000A, 0xA5000F, 0xA50014, 0xA50019 };
s32 lbl_1_data_43C[MYOKO_NPC_MAX] = { 0x3C0, 0x3D5, 0x3DA, 0x3E7, 0, 0x3AB };
u32 lbl_1_data_454[MYOKO_HOUSE_MAX] = { 0xA50032, 0xA50033, 0xA50034, 0xA50036, 0xA50038 };
u32 lbl_1_data_468[MYOKO_ITEM_MAX] = { 0xA50039, 0xA5003A, 0xA5003B, 0xA5003C, 0xA5003D };
u32 lbl_1_data_47C[5] = { 0xA5001E, 0xA5001F, 0xA50020, 0xA50021, 0xA50022 };
u32 lbl_1_data_490[5] = { 0xA50023, 0xA50024, 0xA50025, 0xA50026, 0xA50027 };
u32 lbl_1_data_4A4[5] = { 0xA50028, 0xA50029, 0xA5002A, 0xA5002B, 0xA5002C };
u32 lbl_1_data_4B8[MYOKO_MOTION_MAX] = { 0x930000, 0x930001, 0x930027, 0x930026, 0x930028, 0x930003, 0x930004, 0x93000B, 0x930022 };
u32 lbl_1_data_4DC[MYOKO_CHAR_MAX] = { 0x910000, 0x390000, 0xC30000, 0xF60000, 0xEF0000, 0x170000, 0xE90000, 0x330000, 0xD20000, 0xBA0000, 0x2D0000 };
u32 lbl_1_data_508[MYOKO_CHAR_MAX] = { 0x930000, 0x3B0000, 0xC50000, 0xF80000, 0xF10000, 0x190000, 0xEB0000, 0x350000, 0xD40000, 0xBC0000, 0x2F0000 };
u32 lbl_1_data_534[MYOKO_CHAR_MAX] = { 0x8E0000, 0x360000, 0xC00000, 0xF30000, 0xEC0000, 0x140000, 0xE60000, 0x300000, 0xCF0000, 0xA80000, 0x2A0000 };
float lbl_1_data_560[MYOKO_CHAR_MAX] = { 85.0f, 80.0f, 60.0f, 85.0f, 100.0f, 60.0f, 50.0f, 140.0f, 105.0f, 140.0f, 140.0f };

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
    OMOBJ *obj;

    lbl_1_bss_2B8 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_2B8);
    obj = omAddObjEx(lbl_1_bss_2B8, 0x2000, 0, 0, -1, fn_1_110);
}

void fn_1_110(OMOBJ *obj)
{
    fn_1_938();
    obj->objFunc = fn_1_220;
}

void fn_1_148(void)
{
    s32 i;

    if (!WipeCheck()) {
        for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
            HuSprAnimKill(lbl_1_bss_54.anim[i]);
        }
        HuAudSStreamFadeOut(lbl_1_bss_1C, 100);
        fn_1_1EB4();
        HuMCListenerKill();
        HuMCClose();
        omOvlReturnEx(1, 1);
    }
}

void fn_1_1F4(void)
{
    mqFn_B664(lbl_1_bss_D4.micMode);
}

void fn_1_220(OMOBJ *obj)
{
    s32 i;
    HuVecF pos;

    if (omSysExitReq != 0) {
        for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
            HuSprAnimKill(lbl_1_bss_54.anim[i]);
        }
        HuAudSStreamFadeOut(lbl_1_bss_1C, 100);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
        obj->objFunc = (OMOBJ_FUNC)fn_1_148;
    }
    mqFn_11198();
    switch (lbl_1_bss_10A.mode) {
        case 0:
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
            lbl_1_bss_10A.mode++;
            break;
        case 1:
            if (lbl_1_bss_10A.timer++ >= 30) {
                lbl_1_bss_1C = HuAudBGMPlay(102);
                fn_1_1A4C();
                fn_1_1BAC(0);
                lbl_1_bss_10A.mode++;
                lbl_1_bss_10A.timer = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_10A.timer++ == 45) {
                lbl_1_bss_330 = GameMesMgStartCreate();
            } else if (lbl_1_bss_10A.timer > 45 && !GameMesStatGet(lbl_1_bss_330)) {
                CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_10A.mode++;
                lbl_1_bss_10A.timer = 0;
            }
            break;
        case 3:
            if (fn_1_16B4()) {
                fn_1_31CC(0);
                lbl_1_bss_10A.mode++;
            }
            break;
        case 4:
            if (fn_1_45B0(lbl_1_bss_10A.houseNo)) {
                lbl_1_bss_10A.houseNo++;
            }
            if (lbl_1_bss_10A.houseNo >= lbl_1_data_3FC[lbl_1_bss_10A.difficulty]) {
                lbl_1_bss_10A.mode++;
                lbl_1_bss_10A.scrollF = FALSE;
                lbl_1_bss_10A.walkF = TRUE;
            } else {
                fn_1_31CC(lbl_1_bss_10A.houseNo);
            }
            break;
        case 5:
            Hu3DModelPosGet(lbl_1_bss_F4.mdlId, &pos);
            if (pos.x > 600.0f) {
                CharMotionSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0]);
                lbl_1_bss_10A.mode++;
            }
            break;
        case 6:
            if (fn_1_17A8()) {
                lbl_1_bss_10A.walkF = FALSE;
                fn_1_1BAC(lbl_1_bss_D4.type + 1);
                mqFn_1DF0();
                mqFn_123C();
                lbl_1_bss_10A.mode++;
            }
            break;
        case 7:
            if (mqFn_1294() == 3) {
                lbl_1_bss_10A.mode = 9;
                fn_1_48C8();
            } else if (mqFn_1294() == 4) {
                lbl_1_bss_10A.loseF = TRUE;
                lbl_1_bss_10A.mode = 9;
                fn_1_48C8();
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_10A.mode = 12;
            }
            break;
        case 9:
            if (fn_1_16B4()) {
                fn_1_5288();
            }
            break;
        case 12:
            Hu3DAmbColorSet(0.01f, 0.01f, 0.01f);
            lbl_1_bss_10A.mode = 13;
            break;
        case 13:
            if (fn_1_16B4()) {
                lbl_1_bss_10A.mode = 14;
            }
            break;
        case 14:
            if (fn_1_7FAC()) {
                lbl_1_bss_10A.mode = 15;
            }
            break;
        case 15:
            if (fn_1_17A8()) {
                lbl_1_bss_10A.mode = 7;
                Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
                fn_1_8200();
                mqFn_1250();
            }
            break;
    }
    fn_1_1898();
}

void fn_1_938(void)
{
    HuVecF shadowPos = { 0.0f, 3000.0f, 0.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, -1000.0f };
    s32 i;
    HU3D_MODELID mdlId;
    HU3D_LIGHTID lightId;

    for (i = 0; i < MYOKO_HOUSE_MAX; i++) {
        lbl_1_bss_2A4[i] = NULL;
    }
    memset(&lbl_1_bss_10A, 0, sizeof(lbl_1_bss_10A));
    Hu3DCameraCreate(2);
    Hu3DCameraPerspectiveSet(2, 30.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    Hu3DCameraPosSet(2, 0.0f, 543.0f, 1615.03f, 0.0f, 1.0f, 0.0f, 0.0f, 202.32f, -31.21f);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 192.0f, 164.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 192, 164);
    Hu3DCameraPosSet(1, 0.0f, 543.0f, 1615.03f, 0.0f, 1.0f, 0.0f, 0.0f, 202.32f, -31.21f);
    mqFn_2DA0();
    mqFn_261C(lbl_1_bss_2B8);
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    lbl_1_bss_10A.difficulty = mqFn_90D4();
    lightId = Hu3DGLightCreateV(&lbl_1_data_408, &lbl_1_data_414, &lbl_1_data_420);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    for (i = 0; i < 2; i++) {
        mdlId = Hu3DModelCreateData(lbl_1_data_47C[lbl_1_bss_10A.difficulty]);
        Hu3DModelPosSet(mdlId, -1300.0f + 2600.0f * i, 0.0f, 0.0f);
        lbl_1_bss_10A.nearMdlId[i] = mdlId;
        mdlId = Hu3DModelCreateData(lbl_1_data_490[lbl_1_bss_10A.difficulty]);
        Hu3DModelPosSet(mdlId, -1000.0f + 2000.0f * i, 0.0f, 0.0f);
        Hu3DModelShadowMapSet(mdlId);
        lbl_1_bss_10A.farMdlId[i] = mdlId;
    }
    mdlId = Hu3DModelCreateData(lbl_1_data_4A4[lbl_1_bss_10A.difficulty]);
    lbl_1_bss_10A.groundMdlId = mdlId;
    mdlId = Hu3DModelCreateData(0xA5002D);
    Hu3DModelPosSet(mdlId, 0.0f, -150.0f, 50.0f);
    Hu3DModelLayerSet(mdlId, 1);
    lbl_1_bss_10A.frameMdlId = mdlId;
    mdlId = Hu3DModelCreateData(0xA5002E);
    Hu3DModelLayerSet(mdlId, 1);
    lbl_1_bss_10A.doorLMdlId = mdlId;
    mdlId = Hu3DModelCreateData(0xA5002F);
    Hu3DModelLayerSet(mdlId, 1);
    lbl_1_bss_10A.doorRMdlId = mdlId;
    mdlId = Hu3DModelCreateData(0xA50030);
    lbl_1_bss_10A.unk10 = mdlId;
    lbl_1_bss_F4.charNo = GwPlayerConf[mqFn_9134()].charNo;
    mdlId = CharModelCreate(lbl_1_bss_F4.charNo, 8);
    Hu3DModelPosSet(mdlId, 0.0f, 15.0f, -350.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 90.0f, 0.0f);
    Hu3DModelShadowSet(mdlId);
    lbl_1_bss_F4.mdlId = mdlId;
    for (i = 0; i < MYOKO_MOTION_MAX; i++) {
        HU3D_MOTIONID motId = CharMotionCreate(lbl_1_bss_F4.charNo, lbl_1_data_4B8[i]);
        lbl_1_bss_F4.motId[i] = motId;
    }
    CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_10A.scrollF = TRUE;
    for (i = 0; i < MYOKO_NPC_MAX; i++) {
        lbl_1_bss_98[i].mdlId = -1;
    }
    for (i = 0; i < MYOKO_ITEM_MAX; i++) {
        lbl_1_bss_48[i] = -1;
    }
    fn_1_1F04();
    mqFn_B4A0(lbl_1_bss_D4.micMode);
    HuPrcChildCreate(fn_1_1F4, 10, 0x1800, 0, lbl_1_bss_2B8);
}

s16 fn_1_16B4(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_10A.doorRMdlId, &pos);
        pos.x += 10.0f;
        if (pos.x >= 450.0f) {
            pos.x = 450.0f;
        }
        Hu3DModelPosSet(lbl_1_bss_10A.doorRMdlId, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(lbl_1_bss_10A.doorLMdlId, -pos.x, pos.y, pos.z);
    }
    if (pos.x >= 450.0f) {
        return 1;
    } else {
        return 0;
    }
}

s16 fn_1_17A8(void)
{
    s32 i;
    HuVecF pos;

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_10A.doorRMdlId, &pos);
        pos.x -= 10.0f;
        if (pos.x < 0.0f) {
            pos.x = 0.0f;
        }
        Hu3DModelPosSet(lbl_1_bss_10A.doorRMdlId, pos.x, pos.y, pos.z);
        Hu3DModelPosSet(lbl_1_bss_10A.doorLMdlId, -pos.x, pos.y, pos.z);
    }
    if (pos.x <= 0.0f) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_1898(void)
{
    s32 i;
    HuVecF pos;

    if (lbl_1_bss_10A.scrollF) {
        for (i = 0; i < 2; i++) {
            Hu3DModelPosGet(lbl_1_bss_10A.nearMdlId[i], &pos);
            pos.x -= 1.8f;
            if (pos.x < -2600.0f) {
                pos.x += 5200.0f;
            }
            Hu3DModelPosSetV(lbl_1_bss_10A.nearMdlId[i], &pos);
            Hu3DModelPosGet(lbl_1_bss_10A.farMdlId[i], &pos);
            pos.x -= 3.6f;
            if (pos.x < -2000.0f) {
                pos.x += 4000.0f;
            }
            Hu3DModelPosSetV(lbl_1_bss_10A.farMdlId[i], &pos);
        }
    } else if (lbl_1_bss_10A.walkF) {
        Hu3DModelPosGet(lbl_1_bss_F4.mdlId, &pos);
        pos.x += 3.6f;
        Hu3DModelPosSetV(lbl_1_bss_F4.mdlId, &pos);
    }
}

void fn_1_1A4C(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
    } else {
        mqFn_1CD0(3);
    }
}

void fn_1_1BAC(s32 messNo)
{
    s32 winNo;
    s32 no;

    if (mqBss_1E4->unk50 == 0) {
        winNo = 2;
        no = 0;
    } else {
        winNo = 3;
        no = 1;
    }
    mqFn_1BAC(lbl_1_data_394[messNo][no], 1, winNo);
    switch (messNo) {
        case 1:
            mqFn_1E64(winNo, lbl_1_data_3BC[lbl_1_bss_D4.no], 0);
            break;
        case 2:
            mqFn_1E64(winNo, lbl_1_data_3D0[lbl_1_bss_D4.no], 0);
            break;
        case 3:
            mqFn_1E64(winNo, lbl_1_data_3E4[lbl_1_bss_D4.no], 0);
            break;
    }
}

void fn_1_1EB4(void)
{
    mqFn_1C80();
}

void fn_1_1F04(void)
{
    s16 charF[MYOKO_CHAR_MAX];
    s16 typeF[MYOKO_HOUSE_MAX];
    s16 npcRest[MYOKO_NPC_MAX];
    s16 itemRest[MYOKO_ITEM_MAX];
    s16 charPer[MYOKO_HOUSE_MAX] = { 9, 8, 7, 6, 5 };
    s32 i;
    s16 no;

    lbl_1_bss_10A.charNum = 0;
    for (i = 0; i < 5; i++) {
        typeF[i] = 0;
        npcRest[i] = 15;
        itemRest[i] = 15;
    }
    npcRest[5] = 15;
    no = frandmod(6);
    npcRest[no] = npcRest[(no + 2) % 6] = npcRest[(no + 4) % 6] = 0;
    no = frandmod(5);
    itemRest[no] = itemRest[(no + 3) % 5] = 0;
    for (i = 0; i < 10; i++) {
        charF[i] = 0;
    }
    charF[lbl_1_bss_F4.charNo] = 1;
    if (lbl_1_bss_F4.charNo == 0) {
        charF[4] = 1;
    } else if (lbl_1_bss_F4.charNo == 4) {
        charF[0] = 1;
    }
    charF[8] = 1;
    for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
        s32 j;

        lbl_1_bss_128[i].mode = 0;
        do {
            no = frandmod(5);
        } while (typeF[no] != 0);
        typeF[no] = 1;
        lbl_1_bss_128[i].type = no;
        while (1) {
            if (frandmod(10) < charPer[lbl_1_bss_10A.difficulty] && lbl_1_bss_10A.charNum < 3) {
                no = frandmod(11);
                if (charF[no] == 0) {
                    charF[no] = 1;
                    lbl_1_bss_10A.charNum++;
                    break;
                }
            } else {
                no = -1;
                break;
            }
        }
        lbl_1_bss_128[i].charNo = no;
        if (no != -1) {
            lbl_1_bss_128[i].charMdlId = CharModelCreate(no, 8);
            for (j = 0; j < MYOKO_MOTION_MAX; j++) {
                lbl_1_bss_128[i].charMotId[j] = CharMotionCreate(no, lbl_1_data_4B8[j]);
            }
            CharMotionShiftSet(lbl_1_bss_128[i].charNo, lbl_1_bss_128[i].charMotId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(lbl_1_bss_128[i].charMdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelShadowSet(lbl_1_bss_128[i].charMdlId);
            HuDataDirClose(lbl_1_data_4DC[lbl_1_bss_128[i].charNo]);
            HuDataDirClose(lbl_1_data_508[lbl_1_bss_128[i].charNo]);
            HuDataDirClose(lbl_1_data_534[lbl_1_bss_128[i].charNo]);
        } else {
            lbl_1_bss_128[i].charMdlId = -1;
        }
        do {
            no = frandmod(6);
        } while (npcRest[no] == 0);
        lbl_1_bss_128[i].npcNo = no;
        do {
            no = frandmod(3) + 1;
        } while (npcRest[lbl_1_bss_128[i].npcNo] - no < 0);
        npcRest[lbl_1_bss_128[i].npcNo] -= no;
        lbl_1_bss_128[i].npcNum = no;
        do {
            no = frandmod(5);
        } while (itemRest[no] <= 0);
        lbl_1_bss_128[i].itemNo = no;
        do {
            no = frandmod(3) + 1;
        } while (itemRest[lbl_1_bss_128[i].itemNo] - no < 0);
        itemRest[lbl_1_bss_128[i].itemNo] -= no;
        lbl_1_bss_128[i].itemNum = no;
        OSReport("house:%d\n", lbl_1_bss_128[i].type);
        OSReport("player:%d\n", lbl_1_bss_128[i].charNo);
        OSReport("npc:%d %d\n", lbl_1_bss_128[i].npcNo, lbl_1_bss_128[i].npcNum);
        OSReport("item:%d %d\n", lbl_1_bss_128[i].itemNo, lbl_1_bss_128[i].itemNum);
    }
    {
        s32 j;
        s16 houseNo;
        s16 type;

        memset(&lbl_1_bss_D4, 0, sizeof(lbl_1_bss_D4));
        houseNo = frandmod(lbl_1_data_3FC[lbl_1_bss_10A.difficulty]);
        while (1) {
            type = frandmod(3);
            if (type == MYOKO_QUESTION_CHAR && lbl_1_bss_128[houseNo].charNo != -1 && lbl_1_bss_128[houseNo].charNo != 8) {
                break;
            }
            if (type != MYOKO_QUESTION_CHAR) {
                break;
            }
        }
        lbl_1_bss_D4.houseNo = houseNo;
        lbl_1_bss_D4.type = type;
        switch (type) {
            case MYOKO_QUESTION_CHAR:
                lbl_1_bss_D4.no = lbl_1_bss_128[houseNo].type;
                lbl_1_bss_D4.answer = lbl_1_bss_128[houseNo].charNo;
                lbl_1_bss_D4.micMode = 3;
                mqFn_122C(lbl_1_bss_128[houseNo].charNo);
                break;
            case MYOKO_QUESTION_ITEM:
                lbl_1_bss_D4.no = lbl_1_bss_128[houseNo].itemNo;
                lbl_1_bss_D4.answer = 0;
                for (j = 0; j < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; j++) {
                    if (lbl_1_bss_128[j].itemNo == lbl_1_bss_128[houseNo].itemNo) {
                        lbl_1_bss_D4.answer += lbl_1_bss_128[j].itemNum;
                    }
                }
                lbl_1_bss_D4.micMode = 1;
                mqFn_122C(lbl_1_bss_D4.answer);
                break;
            case MYOKO_QUESTION_NPC:
                lbl_1_bss_D4.no = lbl_1_bss_128[houseNo].npcNo;
                lbl_1_bss_D4.answer = 0;
                for (j = 0; j < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; j++) {
                    if (lbl_1_bss_128[j].npcNo == lbl_1_bss_128[houseNo].npcNo) {
                        lbl_1_bss_D4.answer += lbl_1_bss_128[j].npcNum;
                    }
                }
                lbl_1_bss_D4.micMode = 0;
                mqFn_122C(lbl_1_bss_D4.answer);
                break;
        }
    }
    {
        s32 j;
        HU3D_MODELID mdlId;
        u32 size;

        size = GXGetTexBufferSize(192, 164, GX_TF_RGBA8, GX_FALSE, 0);
        for (j = 0; j < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; j++) {
            mdlId = Hu3DModelCreateData(0xA50031);
            Hu3DModelPosSet(mdlId, 0.0f, 1000.0f, -30.0f);
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_54.mdlId[j] = mdlId;
            lbl_1_bss_54.mode[j] = 0;
            HuMemMemoryNumSet(lbl_1_bss_54.anim[j] = HuSprAnimMake(192, 164, 0), HU_MEMNUM_OVL);
            lbl_1_bss_54.anim[j]->bmp->palData = NULL;
            lbl_1_bss_54.anim[j]->bmp->palNum = 0;
            lbl_1_bss_54.anim[j]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
            lbl_1_bss_54.animId[j] = Hu3DAnimCreate(lbl_1_bss_54.anim[j], mdlId, "v75G_hint");
        }
        Hu3DCameraLayerHookSet(2, 0, fn_1_829C);
        lbl_1_bss_54.no = lbl_1_bss_54.timer = 0;
    }
}

void fn_1_2B14(s16 houseNo)
{
    MYOKO_HOUSE *house;
    s16 mdlId;
    s32 i;
    s32 no;
    s32 j;
    s16 posX;
    s16 motId;
    s32 num;
    s16 posY;
    s16 posZ;
    HuVecF pos;

    house = &lbl_1_bss_128[houseNo];
    for (i = 0; i < 5; i++) {
        house->npcMdlId[i] = -1;
        house->itemMdlId[i] = -1;
    }
    mdlId = Hu3DModelCreateData(lbl_1_data_454[house->type]);
    pos.x = 800.0f;
    pos.y = 15.0f + lbl_1_data_388[house->type];
    pos.z = -650.0f;
    Hu3DModelPosSetV(mdlId, &pos);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelShadowSet(mdlId);
    house->mdlId = mdlId;
    if (house->type == 2) {
        mdlId = Hu3DModelCreateData(0xA50035);
        pos.y += 200.0f;
        Hu3DModelPosSetV(mdlId, &pos);
        house->partMdlId = mdlId;
    } else {
        house->partMdlId = -1;
    }
    if (house->type == 3) {
        motId = Hu3DJointMotionData(house->mdlId, 0xA50037);
        Hu3DMotionSet(house->mdlId, motId);
        Hu3DMotionSpeedSet(house->mdlId, 0.0f);
    } else {
        house->motId = -1;
    }
    num = house->npcNum;
    no = house->npcNo;
    posX = frandmod(100) + 1000;
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_98[no].mdlId == -1) {
            mdlId = Hu3DModelCreateData(lbl_1_data_424[no]);
            lbl_1_bss_98[no].mdlId = mdlId;
            for (j = 0; j < 4; j++) {
                motId = Hu3DJointMotionData(mdlId, lbl_1_data_424[no] + 1 + j);
                lbl_1_bss_98[no].motId[j] = motId;
            }
        } else {
            mdlId = Hu3DModelLink(lbl_1_bss_98[no].mdlId);
        }
        if (no == 5) {
            Hu3DModelScaleSet(mdlId, 0.5f, 0.5f, 0.5f);
        }
        house->npcMdlId[i] = mdlId;
        Hu3DMotionSet(mdlId, lbl_1_bss_98[no].motId[2]);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(mdlId, posX + 80.0f * i + frandmod(50), 15.0f, -200.0f - (i & 1) * 200);
        Hu3DModelRotSet(mdlId, 0.0f, 270.0f, 0.0f);
        Hu3DModelShadowSet(mdlId);
    }
    num = house->itemNum;
    no = house->itemNo;
    if (house->type == 0) {
        posX = 900.0f + frandmod(200);
    } else {
        posX = 850.0f + frandmod(250);
    }
    for (i = 0; i < num; i++) {
        if (no < 2) {
            posY = 60.0f + frandmod(100);
        } else {
            posY = 15;
        }
        if (lbl_1_bss_48[no] == -1) {
            mdlId = Hu3DModelCreateData(lbl_1_data_468[no]);
            lbl_1_bss_48[no] = mdlId;
        } else {
            mdlId = Hu3DModelLink(lbl_1_bss_48[no]);
        }
        house->itemMdlId[i] = mdlId;
        posZ = frandmod(5) * 20 - 600;
        Hu3DModelPosSet(mdlId, posX + i * 100 + frandmod(10), posY, posZ);
        Hu3DModelShadowSet(mdlId);
    }
}

void fn_1_31CC(s16 houseNo)
{
    if (!lbl_1_bss_2A4[houseNo]) {
        fn_1_2B14(houseNo);
        lbl_1_bss_2A4[houseNo] = HuPrcChildCreate(fn_1_3258, 100, 0x1800, 0, lbl_1_bss_2B8);
    }
}

void fn_1_3258(void)
{
    MYOKO_HOUSE *house;
    s32 i;
    HuVecF pos;
    HuVecF smokePos;
    HuVecF memberPos;

    house = &lbl_1_bss_128[lbl_1_bss_10A.houseNo];
    while (1) {
        for (i = 0; i < 5; i++) {
            if (house->itemMdlId[i] != -1) {
                Hu3DModelPosGet(house->itemMdlId[i], &pos);
                pos.x -= 3.6f;
                Hu3DModelPosSetV(house->itemMdlId[i], &pos);
            }
        }
        for (i = 0; i < 5; i++) {
            if (house->npcMdlId[i] != -1) {
                Hu3DModelPosGet(house->npcMdlId[i], &pos);
                pos.x -= 7.2f;
                Hu3DModelPosSetV(house->npcMdlId[i], &pos);
            }
        }
        Hu3DModelPosGet(house->mdlId, &pos);
        pos.x -= 3.6f;
        Hu3DModelPosSetV(house->mdlId, &pos);
        if (lbl_1_bss_54.copyF[lbl_1_bss_10A.houseNo] == 0) {
            switch (lbl_1_bss_D4.type) {
                case 0:
                    if (lbl_1_bss_128[lbl_1_bss_10A.houseNo].type == 3) {
                        if (pos.x <= 250.0f) {
                            fn_1_8280(lbl_1_bss_10A.houseNo);
                        }
                    } else if (pos.x <= -100.0f) {
                        fn_1_8280(lbl_1_bss_10A.houseNo);
                    }
                    break;
                case 1:
                    Hu3DModelPosGet(house->itemMdlId[house->itemNum / 2], &memberPos);
                    if (memberPos.x <= 200.0f) {
                        fn_1_8280(lbl_1_bss_10A.houseNo);
                    }
                    break;
                case 2:
                    Hu3DModelPosGet(house->npcMdlId[house->npcNum / 2], &memberPos);
                    if (memberPos.x <= 150.0f) {
                        fn_1_8280(lbl_1_bss_10A.houseNo);
                    }
                    break;
            }
        }
        if (house->charMdlId != -1) {
            switch (house->type) {
                case 0:
                    pos.z -= 50.0f;
                    switch (house->mode) {
                        case 0:
                            Hu3DModelAttrReset(house->charMdlId, HU3D_ATTR_DISPOFF);
                            CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                            house->mode++;
                            break;
                        case 1:
                            if (pos.x < 300.0f) {
                                Hu3DMotionSpeedSet(house->mdlId, 1.0f);
                                HuAudFXPlay(1316);
                                house->mode++;
                            }
                            break;
                        case 2:
                            if (pos.x < 150.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[3], 0.0f, 8.0f, 0);
                                house->mode++;
                                break;
                            }
                            break;
                    }
                    break;
                case 1:
                    pos.y += house->work[0] + house->work[3];
                    pos.z += -100.0f + house->work[1];
                    switch (house->mode) {
                        case 0:
                            Hu3DModelAttrReset(house->charMdlId, HU3D_ATTR_DISPOFF);
                            if (pos.x < 500.0f) {
                                house->mode++;
                            }
                            break;
                        case 1:
                            house->work[0] += 4.0f;
                            if (house->work[0] >= lbl_1_data_560[house->charNo]) {
                                HuAudFXPlay(1318);
                                house->mode++;
                            }
                            break;
                        case 2:
                            house->work[2] += 8.0f;
                            Hu3DModelRotSet(house->charMdlId, 0.0f, 40.0 * HuSin(house->work[2]), 0.0f);
                            if (house->work[2] >= 360.0f) {
                                house->mode++;
                                house->work[2] = 0.0f;
                            }
                            break;
                        case 3:
                            house->work[0] -= 8.0f;
                            if (house->work[0] <= 0.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[5], 0.0f, 8.0f, 0);
                                house->mode++;
                            }
                            break;
                        case 4:
                            house->work[2] += 1.0f;
                            house->work[0] += 6.6666665f;
                            house->work[1] += 3.3333333f;
                            house->work[3] = 160.0 * HuSin(6.0f * house->work[2]);
                            if (house->work[2] >= 30.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[6], 0.0f, 8.0f, 0);
                                house->mode++;
                            }
                            break;
                        case 5:
                            if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                house->mode++;
                                break;
                            }
                            break;
                    }
                    break;
                case 2:
                    Hu3DModelPosSet(house->partMdlId, pos.x, 330.0f + (pos.y + house->work[0]), pos.z);
                    pos.y += 100.0f;
                    switch (house->mode) {
                        case 0:
                            Hu3DModelAttrReset(house->charMdlId, HU3D_ATTR_DISPOFF);
                            if (pos.x < 200.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[7], 0.0f, 8.0f, 0);
                                house->mode++;
                            }
                            break;
                        case 1:
                            if ((s16)CharModelTimingHookNoGet(house->charNo) != 0) {
                                HuAudFXPlay(1314);
                                house->mode++;
                            }
                            break;
                        case 2:
                            house->work[0] += 4.0f;
                            if (house->work[0] > 40.0f) {
                                house->mode++;
                            }
                            break;
                        case 3:
                            house->work[0] -= 4.0f;
                            if (house->work[0] <= 0.0f) {
                                house->work[0] = 0.0f;
                                house->work[1] = (u32)(frandmod(60) + 60);
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                house->mode++;
                            }
                            break;
                        case 4:
                            house->work[1] -= 1.0f;
                            if (house->work[1] <= 0.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[7], 0.0f, 8.0f, 0);
                                house->mode = 1;
                                break;
                            }
                            break;
                    }
                    break;
                case 3:
                    pos.x += house->work[0];
                    pos.y += 130.0f + house->work[1];
                    pos.z -= 100.0f;
                    switch (house->mode) {
                        case 0:
                            if (pos.x < 450.0f) {
                                Hu3DMotionSpeedSet(house->mdlId, 8.0f);
                                house->mode++;
                            }
                            break;
                        case 1:
                            if (Hu3DMotionTimeGet(house->mdlId) >= 200.0f) {
                                Hu3DModelAttrReset(house->charMdlId, HU3D_ATTR_DISPOFF);
                                CharMotionShiftSet(house->charNo, house->charMotId[8], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                                Hu3DModelRotSet(house->charMdlId, 90.0f, 270.0f, 0.0f);
                                house->mode++;
                            }
                            break;
                        case 2:
                            house->work[0] -= 9.0f;
                            house->work[1] += 2.3f;
                            if (house->work[0] < -30.0f) {
                                Hu3DModelPosGet(house->mdlId, &smokePos);
                                smokePos.x -= 175.0f;
                                smokePos.y = 220.0f + smokePos.y;
                                smokePos.z = 50.0f + smokePos.z;
                                CharEffectSmokeCreateScale(-1, &smokePos, 2.0f);
                                HuAudFXPlay(1315);
                                house->mode++;
                            }
                            break;
                        case 3:
                            house->work[0] -= 9.0f;
                            house->work[1] += 2.3f;
                            if (pos.x < -800.0f) {
                                house->mode++;
                                break;
                            }
                            break;
                    }
                    break;
                case 4:
                    switch (house->mode) {
                        case 0:
                            pos.y = 660.0f;
                            pos.z -= 30.0f;
                            if (pos.x < 100.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[5], 0.0f, 0.0f, 0);
                                Hu3DModelAttrReset(house->charMdlId, HU3D_ATTR_DISPOFF);
                                house->work[0] = house->work[1] = house->work[2] = house->work[3] = 0.0f;
                                house->mode++;
                            }
                            break;
                        case 1:
                            house->work[1] += 2.0f;
                            house->work[0] += house->work[1];
                            if (house->work[0] >= 470.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[6], 0.0f, 8.0f, 0);
                                HuAudFXPlay(1317);
                                house->work[0] = 470.0f;
                                house->mode++;
                            }
                            pos.y = 710.0f - house->work[0] - 50.0f;
                            pos.z -= 30.0f;
                            break;
                        case 2:
                            pos.y = 190.0f;
                            pos.z -= 30.0f;
                            if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                house->mode++;
                                house->work[2] = 4.0f;
                                house->work[3] = 0.0f;
                            }
                            break;
                        case 3:
                            pos.y += house->work[2] * HuSin(house->work[3]);
                            Hu3DModelPosSetV(house->mdlId, &pos);
                            pos.y += 80.0f;
                            pos.z -= 30.0f;
                            house->work[3] += 8.0f;
                            house->work[2] -= 0.04f;
                            if (house->work[2] < 0.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[5], 0.0f, 8.0f, 0);
                                house->work[0] = 16.0f;
                                house->work[1] = 0.0f;
                                house->work[2] = 4.0f;
                                house->work[3] = 180.0f;
                                house->mode++;
                            }
                            break;
                        case 4:
                            pos.y += house->work[2] * HuSin(house->work[3]);
                            Hu3DModelPosSetV(house->mdlId, &pos);
                            house->work[3] += 8.0f;
                            house->work[2] -= 0.04f;
                            house->work[1] += house->work[0];
                            house->work[0] -= 1.0f;
                            if (house->work[1] <= 0.0f && house->work[0] < 0.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[6], 0.0f, 8.0f, 0);
                                house->work[1] = 0.0f;
                                house->mode++;
                            }
                            pos.y = 190.0f + house->work[1];
                            pos.z -= 30.0f;
                            break;
                        case 5:
                            if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                house->mode++;
                            }
                            pos.y += house->work[2] * HuSin(house->work[3]);
                            Hu3DModelPosSetV(house->mdlId, &pos);
                            house->work[3] += 8.0f;
                            house->work[2] -= 0.04f;
                            if (house->work[2] < 0.0f) {
                                house->work[2] = 0.0f;
                            }
                            pos.y += 80.0f;
                            pos.z -= 30.0f;
                            break;
                        case 6:
                            pos.y += house->work[2] * HuSin(house->work[3]);
                            Hu3DModelPosSetV(house->mdlId, &pos);
                            house->work[3] += 8.0f;
                            house->work[2] -= 0.04f;
                            if (house->work[2] < 0.0f) {
                                house->work[2] = 0.0f;
                            }
                            pos.y += 80.0f;
                            pos.z -= 30.0f;
                            break;
                    }
                    break;
            }
            Hu3DModelPosSetV(house->charMdlId, &pos);
        } else if (house->type == 2) {
            Hu3DModelPosGet(house->mdlId, &pos);
            pos.y += 330.0f;
            Hu3DModelPosSetV(house->partMdlId, &pos);
        }
        HuPrcVSleep();
    }
}

s16 fn_1_45B0(s16 houseNo)
{
    MYOKO_HOUSE *house;
    s32 i;
    HuVecF pos;

    house = &lbl_1_bss_128[houseNo];
    Hu3DModelPosGet(house->mdlId, &pos);
    if (pos.x > -900.0f) {
        return 0;
    } else {
        Hu3DModelAttrSet(house->mdlId, HU3D_ATTR_DISPOFF);
        for (i = 0; i < 5; i++) {
            if (house->itemMdlId[i] != -1) {
                Hu3DModelPosGet(house->itemMdlId[i], &pos);
                if (pos.x > -700.0f) {
                    return 0;
                }
            }
        }
        for (i = 0; i < 5; i++) {
            if (house->npcMdlId[i] != -1) {
                Hu3DModelPosGet(house->npcMdlId[i], &pos);
                if (pos.x > -700.0f) {
                    return 0;
                }
            }
        }
        HuPrcKill(lbl_1_bss_2A4[houseNo]);
        lbl_1_bss_2A4[houseNo] = NULL;
        return 1;
    }
}

s16 fn_1_4728(s16 houseNo)
{
    MYOKO_HOUSE *house;
    s32 i;
    HuVecF pos;

    house = &lbl_1_bss_128[houseNo];
    Hu3DModelPosGet(house->mdlId, &pos);
    if (pos.x > -900.0f) {
        return 0;
    } else {
        Hu3DModelAttrSet(house->mdlId, HU3D_ATTR_DISPOFF);
        for (i = 0; i < 5; i++) {
            if (house->itemMdlId[i] != -1) {
                Hu3DModelPosGet(house->itemMdlId[i], &pos);
                if (pos.x > -700.0f) {
                    return 0;
                }
                Hu3DModelAttrSet(house->itemMdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
        for (i = 0; i < 5; i++) {
            if (house->npcMdlId[i] != -1) {
                Hu3DModelPosGet(house->npcMdlId[i], &pos);
                if (pos.x > -700.0f) {
                    return 0;
                }
                Hu3DModelAttrSet(house->npcMdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
        HuPrcKill(lbl_1_bss_2A4[houseNo]);
        lbl_1_bss_2A4[houseNo] = NULL;
        return 1;
    }
}

void fn_1_48C8(void)
{
    s32 i;
    MYOKO_HOUSE *house;
    s32 j;
    s32 num;
    float angle;
    float step;
    float radius;
    HuVecF pos;

    house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];
    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
            pos.x = 0.0f;
            pos.y = 15.0f + lbl_1_data_388[house->type];
            pos.z = -650.0f;
            Hu3DModelPosSetV(house->mdlId, &pos);
            Hu3DMotionTimeSet(house->mdlId, 0.0f);
            Hu3DMotionSpeedSet(house->mdlId, 0.0f);
            CharMotionSet(house->charNo, house->charMotId[0]);
            switch (house->type) {
                case 0:
                    pos.z -= 50.0f;
                    break;
                case 1:
                    pos.z -= 50.0f;
                    break;
                case 2:
                    Hu3DModelPosSet(house->partMdlId, pos.x, 330.0f + pos.y, pos.z);
                    pos.y += 100.0f;
                    break;
                case 3:
                    pos.y += 100.0f;
                    pos.z -= 100.0f;
                    break;
                case 4:
                    pos.y += 80.0f;
                    break;
            }
            Hu3DModelAttrReset(house->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(house->charMdlId, &pos);
            break;
        case MYOKO_QUESTION_ITEM:
            Hu3DModelPosSet(lbl_1_bss_F4.mdlId, -800.0f, 15.0f, -350.0f);
            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            radius = 150.0f;
            angle = 0.0f;
            if (lbl_1_bss_D4.answer < 3) {
                step = 180.0f;
            } else if (lbl_1_bss_D4.answer == 3) {
                step = 120.0f;
            } else if (lbl_1_bss_D4.answer == 4) {
                step = 90.0f;
            } else if (lbl_1_bss_D4.answer == 5) {
                step = 72.0f;
            } else {
                step = 60.0f;
            }
            for (i = 0; i < 20; i++) {
                lbl_1_bss_20[i] = -1;
            }
            i = 0;
            num = 0;
            while (i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]) {
                if (lbl_1_bss_D4.no == lbl_1_bss_128[i].itemNo) {
                    for (j = 0; j < lbl_1_bss_128[i].itemNum; j++) {
                        lbl_1_bss_20[num++] = lbl_1_bss_128[i].itemMdlId[j];
                        Hu3DModelAttrSet(lbl_1_bss_128[i].itemMdlId[j], HU3D_ATTR_DISPOFF);
                        Hu3DModelPosGet(lbl_1_bss_128[i].itemMdlId[j], &pos);
                        pos.x = radius * HuSin(30.0f + angle);
                        if (lbl_1_bss_D4.no <= 1) {
                            pos.y = 80.0 - 30.0 * HuCos(30.0f + angle);
                        }
                        pos.z = -350.0 + radius * HuCos(30.0f + angle);
                        Hu3DModelPosSetV(lbl_1_bss_128[i].itemMdlId[j], &pos);
                        angle += step;
                        if (angle >= 360.0f) {
                            angle -= 330.0f;
                            radius += 100.0f;
                        }
                    }
                }
                i++;
            }
            break;
        case MYOKO_QUESTION_NPC:
            Hu3DModelPosSet(lbl_1_bss_F4.mdlId, -800.0f, 15.0f, -350.0f);
            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            for (i = 0; i < 20; i++) {
                lbl_1_bss_20[i] = -1;
            }
            pos.x = 700.0f;
            pos.z = -200.0f;
            step = 1000.0f;
            i = 0;
            num = 0;
            while (i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]) {
                if (lbl_1_bss_D4.no == lbl_1_bss_128[i].npcNo) {
                    for (j = 0; j < lbl_1_bss_128[i].npcNum; j++) {
                        lbl_1_bss_20[num++] = lbl_1_bss_128[i].npcMdlId[j];
                        Hu3DModelPosSet(lbl_1_bss_128[i].npcMdlId[j], pos.x, 15.0f, pos.z);
                        Hu3DModelAttrReset(lbl_1_bss_128[i].npcMdlId[j], HU3D_ATTR_DISPOFF);
                        pos.x += 200.0f;
                        if (pos.x > step) {
                            pos.x = 600.0f + frandmod(100);
                            if (pos.z > -350.0f) {
                                pos.z = -600.0f;
                            } else {
                                pos.z -= 200.0f;
                            }
                            step = 1200.0f;
                        }
                    }
                }
                i++;
            }
            break;
    }
}

void fn_1_5194(void)
{
    MYOKO_HOUSE *house;

    house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];
    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
            Hu3DModelPosSet(house->mdlId, 0.0f, 30.0f + lbl_1_data_388[house->type], -900.0f);
            Hu3DMotionTimeSet(house->mdlId, 0.0f);
            Hu3DMotionSpeedSet(house->mdlId, 0.0f);
            break;
        case MYOKO_QUESTION_ITEM:
        case MYOKO_QUESTION_NPC:
            break;
    }
}

void fn_1_5288(void)
{
    MYOKO_HOUSE *house;
    s32 i;
    HuVecF pos;
    HuVecF smokePos;

    house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];
    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
            Hu3DModelPosGet(house->mdlId, &pos);
            switch (lbl_1_bss_D4.no) {
                case 0:
                    switch (lbl_1_bss_D4.mode) {
                        case 0:
                            if (lbl_1_bss_D4.timer++ > 30) {
                                Hu3DMotionSpeedSet(house->mdlId, 1.0f);
                                HuAudFXPlay(1316);
                                lbl_1_bss_D4.timer = 0;
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 1:
                            if (lbl_1_bss_D4.timer++ > 30) {
                                mqFn_935C();
                                if (lbl_1_bss_10A.loseF == 0) {
                                    CharMotionShiftSet(house->charNo, house->charMotId[2], 0.0f, 8.0f, 0);
                                } else {
                                    CharMotionShiftSet(house->charNo, house->charMotId[4], 0.0f, 8.0f, 0);
                                }
                                lbl_1_bss_D4.timer = 0;
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 2:
                            if (lbl_1_bss_D4.timer++ > 30) {
                                if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                    fn_1_834C();
                                    lbl_1_bss_D4.mode++;
                                }
                            }
                            break;
                        case 3:
                            fn_1_148();
                            break;
                    }
                    break;
                case 1:
                    switch (lbl_1_bss_D4.mode) {
                        case 0:
                            if (lbl_1_bss_D4.timer++ > 30) {
                                CharMotionShiftSet(house->charNo, house->charMotId[5], 0.0f, 8.0f, 0);
                                lbl_1_bss_D4.mode++;
                                lbl_1_bss_D4.timer = 0;
                            }
                            break;
                        case 1:
                            lbl_1_bss_D4.work[2] += 1.0f;
                            lbl_1_bss_D4.work[0] += 6.6666665f;
                            lbl_1_bss_D4.work[1] += 3.3333333f;
                            lbl_1_bss_D4.work[3] = 200.0 * HuSin(6.0f * lbl_1_bss_D4.work[2]);
                            if (lbl_1_bss_D4.work[2] >= 30.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[6], 0.0f, 8.0f, 0);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 2:
                            if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                mqFn_935C();
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 3:
                            if (lbl_1_bss_D4.timer++ > 60) {
                                fn_1_834C();
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 4:
                            fn_1_148();
                            break;
                    }
                    Hu3DModelPosSet(house->charMdlId, pos.x, lbl_1_bss_D4.work[3] + (pos.y + lbl_1_bss_D4.work[0]), pos.z + lbl_1_bss_D4.work[1] - 100.0f);
                    break;
                case 2:
                    switch (lbl_1_bss_D4.mode) {
                        case 0:
                            if (lbl_1_bss_D4.timer++ > 30) {
                                CharMotionShiftSet(house->charNo, house->charMotId[7], 0.0f, 8.0f, 0);
                                lbl_1_bss_D4.timer = 0;
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 1:
                            if ((s16)CharModelTimingHookNoGet(house->charNo) != 0) {
                                HuAudFXPlay(1314);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 2:
                            lbl_1_bss_D4.work[0] += 4.0f;
                            if (lbl_1_bss_D4.work[0] > 40.0f) {
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 3:
                            lbl_1_bss_D4.work[0] -= 4.0f;
                            if (lbl_1_bss_D4.work[0] <= 0.0f) {
                                lbl_1_bss_D4.work[0] = 0.0f;
                                mqFn_935C();
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 4:
                            if (lbl_1_bss_D4.timer++ > 60) {
                                fn_1_834C();
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 5:
                            fn_1_148();
                            break;
                    }
                    Hu3DModelPosSet(house->partMdlId, pos.x, 330.0f + pos.y + lbl_1_bss_D4.work[0], pos.z);
                    break;
                case 3:
                    switch (lbl_1_bss_D4.mode) {
                        case 0:
                            Hu3DMotionSpeedSet(house->mdlId, 8.0f);
                            lbl_1_bss_D4.mode++;
                            break;
                        case 1:
                            if (Hu3DMotionTimeGet(house->mdlId) > 190.0f) {
                                smokePos.x = pos.x - 200.0f;
                                smokePos.y = 200.0f + pos.y;
                                smokePos.z = 10.0f + pos.z;
                                CharMotionShiftSet(house->charNo, house->charMotId[8], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                CharEffectSmokeCreateScale(-1, &smokePos, 2.0f);
                                HuAudFXPlay(1315);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 2:
                            lbl_1_bss_D4.work[0] -= 9.0f;
                            lbl_1_bss_D4.work[1] += 2.5f;
                            if (lbl_1_bss_D4.work[0] < -200.0f) {
                                mqFn_935C();
                            }
                            if (lbl_1_bss_D4.work[0] < -800.0f) {
                                fn_1_834C();
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 3:
                            fn_1_148();
                            break;
                    }
                    Hu3DModelPosSet(house->charMdlId, pos.x + lbl_1_bss_D4.work[0], 130.0f + pos.y + lbl_1_bss_D4.work[1], pos.z - 100.0f);
                    break;
                case 4:
                    switch (lbl_1_bss_D4.mode) {
                        case 0:
                            if (lbl_1_bss_D4.timer++ > 0) {
                                CharMotionShiftSet(house->charNo, house->charMotId[5], 0.0f, 8.0f, 0);
                                lbl_1_bss_D4.timer = 0;
                                lbl_1_bss_D4.work[0] = 16.0f;
                                lbl_1_bss_D4.work[1] = 0.0f;
                                lbl_1_bss_D4.work[2] = 180.0f;
                                lbl_1_bss_D4.work[3] = 4.0f;
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 1:
                            lbl_1_bss_D4.work[2] += 8.0f;
                            pos.y += lbl_1_bss_D4.work[3] * HuSin(lbl_1_bss_D4.work[2]);
                            lbl_1_bss_D4.work[3] -= 0.04f;
                            lbl_1_bss_D4.work[1] += lbl_1_bss_D4.work[0];
                            lbl_1_bss_D4.work[0] -= 1.0f;
                            if (lbl_1_bss_D4.work[1] <= 0.0f && lbl_1_bss_D4.work[0] < 0.0f) {
                                CharMotionShiftSet(house->charNo, house->charMotId[6], 0.0f, 8.0f, 0);
                                HuAudFXPlay(1317);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 2:
                            lbl_1_bss_D4.work[1] = 70.0f + (pos.y - 180.0f);
                            lbl_1_bss_D4.work[2] += 8.0f;
                            pos.y += lbl_1_bss_D4.work[3] * HuSin(lbl_1_bss_D4.work[2]);
                            lbl_1_bss_D4.work[3] -= 0.04f;
                            if (CharMotionMaxTimeGet(house->charNo) <= CharMotionTimeGet(house->charNo)) {
                                mqFn_935C();
                                CharMotionShiftSet(house->charNo, house->charMotId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 3:
                            lbl_1_bss_D4.work[1] = 70.0f + (pos.y - 180.0f);
                            lbl_1_bss_D4.work[2] += 8.0f;
                            pos.y += lbl_1_bss_D4.work[3] * HuSin(lbl_1_bss_D4.work[2]);
                            lbl_1_bss_D4.work[3] -= 0.04f;
                            if (lbl_1_bss_D4.timer++ > 30) {
                                fn_1_834C();
                                lbl_1_bss_D4.mode++;
                            }
                            break;
                        case 4:
                            lbl_1_bss_D4.work[1] = 70.0f + (pos.y - 180.0f);
                            lbl_1_bss_D4.work[2] += 8.0f;
                            pos.y += lbl_1_bss_D4.work[3] * HuSin(lbl_1_bss_D4.work[2]);
                            lbl_1_bss_D4.work[3] -= 0.04f;
                            fn_1_148();
                            break;
                    }
                    Hu3DModelPosSet(house->mdlId, pos.x, pos.y, pos.z);
                    Hu3DModelPosSet(house->charMdlId, pos.x, 180.0f + lbl_1_bss_D4.work[1], pos.z - 50.0f);
                    break;
            }
            break;
        case MYOKO_QUESTION_ITEM:
            switch (lbl_1_bss_D4.mode) {
                case 0:
                    Hu3DModelPosGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.x += 3.6f;
                    if (pos.x >= 0.0f) {
                        pos.x = 0.0f;
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_F4.mdlId, &pos);
                    break;
                case 1:
                    Hu3DModelRotGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.y -= 5.0f;
                    if (pos.y <= 0.0f) {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        pos.y = 0.0f;
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelRotSetV(lbl_1_bss_F4.mdlId, &pos);
                    break;
                case 2:
                    lbl_1_bss_D4.work[0] += 1.0f;
                    if (lbl_1_bss_D4.work[0] >= 10.0f) {
                        Hu3DModelPosGet(lbl_1_bss_20[lbl_1_bss_D4.timer], &pos);
                        pos.z += 50.0f;
                        pos.y += 50.0f;
                        CharEffectSmokeCreateScale(2, &pos, 1.0f);
                        HuAudFXPlay(1319);
                        OSReport("smoke\n");
                        lbl_1_bss_D4.work[0] = 0.0f;
                        lbl_1_bss_D4.timer++;
                        if (lbl_1_bss_D4.timer >= lbl_1_bss_D4.answer) {
                            lbl_1_bss_D4.mode++;
                        }
                    }
                    if (5.0f == lbl_1_bss_D4.work[0] && lbl_1_bss_D4.timer != 0) {
                        Hu3DModelAttrReset(lbl_1_bss_20[lbl_1_bss_D4.timer - 1], HU3D_ATTR_DISPOFF);
                    }
                    break;
                case 3:
                    lbl_1_bss_D4.work[0] += 1.0f;
                    if (5.0f == lbl_1_bss_D4.work[0]) {
                        if (lbl_1_bss_20[lbl_1_bss_D4.timer - 1] != -1) {
                            Hu3DModelAttrReset(lbl_1_bss_20[lbl_1_bss_D4.timer - 1], HU3D_ATTR_DISPOFF);
                        }
                        mqFn_935C();
                        lbl_1_bss_D4.timer = 0;
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 4:
                    if (lbl_1_bss_D4.timer++ > 30) {
                        if (lbl_1_bss_10A.loseF == 0) {
                            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[2], 0.0f, 8.0f, 0);
                        } else {
                            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[4], 0.0f, 8.0f, 0);
                        }
                        lbl_1_bss_D4.timer = 0;
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 5:
                    if (CharMotionMaxTimeGet(lbl_1_bss_F4.charNo) <= CharMotionTimeGet(lbl_1_bss_F4.charNo)) {
                        fn_1_834C();
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 6:
                    fn_1_148();
                    break;
            }
            break;
        case MYOKO_QUESTION_NPC:
            switch (lbl_1_bss_D4.mode) {
                case 0:
                    Hu3DModelPosGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.x += 3.6f;
                    if (pos.x >= 0.0f) {
                        pos.x = 0.0f;
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_F4.mdlId, &pos);
                    for (i = 0; i < lbl_1_bss_D4.answer; i++) {
                        Hu3DModelPosGet(lbl_1_bss_20[i], &pos);
                        pos.x -= 3.6f;
                        Hu3DModelPosSetV(lbl_1_bss_20[i], &pos);
                    }
                    break;
                case 1:
                    Hu3DModelRotGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.y -= 5.0f;
                    if (pos.y <= 0.0f) {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        pos.y = 0.0f;
                        for (i = 0; i < lbl_1_bss_D4.answer; i++) {
                            Hu3DMotionShiftSet(lbl_1_bss_20[i], lbl_1_bss_98[lbl_1_bss_D4.no].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        }
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelRotSetV(lbl_1_bss_F4.mdlId, &pos);
                    for (i = 0; i < lbl_1_bss_D4.answer; i++) {
                        Hu3DModelRotGet(lbl_1_bss_20[i], &pos);
                        pos.y += 5.0f;
                        Hu3DModelRotSetV(lbl_1_bss_20[i], &pos);
                    }
                    break;
                case 2:
                    lbl_1_bss_D4.mode++;
                    break;
                case 3:
                    mqFn_935C();
                    lbl_1_bss_D4.mode++;
                    break;
                case 4:
                    if (lbl_1_bss_10A.loseF == 0) {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[2], 0.0f, 8.0f, 0);
                    } else {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[4], 0.0f, 8.0f, 0);
                    }
                    for (i = 0; i < lbl_1_bss_D4.answer; i++) {
                        if (lbl_1_bss_10A.loseF == 0) {
                            Hu3DMotionShiftSet(lbl_1_bss_20[i], lbl_1_bss_98[lbl_1_bss_D4.no].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                            if (i == 0 && lbl_1_bss_D4.no != 4) {
                                HuAudFXPlay(lbl_1_data_43C[lbl_1_bss_D4.no]);
                            }
                        } else {
                            Hu3DMotionShiftSet(lbl_1_bss_20[i], lbl_1_bss_98[lbl_1_bss_D4.no].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        }
                    }
                    lbl_1_bss_D4.mode++;
                    break;
                case 5:
                    if (CharMotionMaxTimeGet(lbl_1_bss_F4.charNo) <= CharMotionTimeGet(lbl_1_bss_F4.charNo)) {
                        fn_1_834C();
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 6:
                    fn_1_148();
                    break;
            }
            break;
    }
}

void fn_1_7188(void)
{
    MYOKO_HOUSE *house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];

    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
        case MYOKO_QUESTION_ITEM:
        case MYOKO_QUESTION_NPC:
            break;
    }
}

void fn_1_71D0(void)
{
    s32 i;
    MYOKO_HOUSE *house;
    s32 j;
    s32 num;
    float angle;
    float step;
    float radius;
    HuVecF pos;

    house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];
    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
            pos.x = 0.0f;
            pos.y = 15.0f + lbl_1_data_388[house->type];
            pos.z = -650.0f;
            Hu3DModelPosSetV(house->mdlId, &pos);
            Hu3DMotionTimeSet(house->mdlId, 0.0f);
            Hu3DMotionSpeedSet(house->mdlId, 0.0f);
            if (house->type == 2) {
                Hu3DModelPosSet(house->partMdlId, pos.x, 330.0f + pos.y, pos.z);
            }
            break;
        case MYOKO_QUESTION_ITEM:
            Hu3DModelPosSet(lbl_1_bss_F4.mdlId, 0.0f, 15.0f, -350.0f);
            Hu3DModelRotSet(lbl_1_bss_F4.mdlId, 0.0f, 0.0f, 0.0f);
            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            radius = 150.0f;
            angle = 0.0f;
            if (lbl_1_bss_D4.answer < 3) {
                step = 180.0f;
            } else if (lbl_1_bss_D4.answer == 3) {
                step = 120.0f;
            } else if (lbl_1_bss_D4.answer == 4) {
                step = 90.0f;
            } else if (lbl_1_bss_D4.answer == 5) {
                step = 72.0f;
            } else {
                step = 60.0f;
            }
            for (i = 0; i < 20; i++) {
                lbl_1_bss_20[i] = -1;
            }
            i = 0;
            num = 0;
            while (i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]) {
                if (lbl_1_bss_D4.no == lbl_1_bss_128[i].itemNo) {
                    for (j = 0; j < lbl_1_bss_128[i].itemNum; j++) {
                        lbl_1_bss_20[num++] = lbl_1_bss_128[i].itemMdlId[j];
                        Hu3DModelAttrSet(lbl_1_bss_128[i].itemMdlId[j], HU3D_ATTR_DISPOFF);
                        Hu3DModelPosGet(lbl_1_bss_128[i].itemMdlId[j], &pos);
                        pos.x = radius * HuSin(30.0f + angle);
                        pos.z = -350.0 + radius * HuCos(30.0f + angle);
                        Hu3DModelPosSetV(lbl_1_bss_128[i].itemMdlId[j], &pos);
                        angle += step;
                        if (angle >= 360.0f) {
                            angle -= 330.0f;
                            radius += 100.0f;
                        }
                    }
                }
                i++;
            }
            break;
        case MYOKO_QUESTION_NPC:
            Hu3DModelPosSet(lbl_1_bss_F4.mdlId, -800.0f, 15.0f, -350.0f);
            CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            break;
    }
}

void fn_1_7754(void)
{
    MYOKO_HOUSE *house = &lbl_1_bss_128[lbl_1_bss_D4.houseNo];
    s32 seNo[MYOKO_CHAR_MAX] = { 0x249, 0x231, 0x2C1, 0x321, 0x2F1, 0x1E9, 0x309, 0x201, 0x2D9, 0x291, 0x219 };
    HuVecF pos;

    switch (lbl_1_bss_D4.type) {
        case MYOKO_QUESTION_CHAR:
            switch (lbl_1_bss_D4.mode) {
                case 0:
                    Hu3DMotionSpeedSet(house->mdlId, 1.0f);
                    lbl_1_bss_D4.mode++;
                    break;
                case 1:
                    fn_1_834C();
                    lbl_1_bss_D4.mode++;
                    break;
                case 2:
                    fn_1_148();
                    break;
            }
            break;
        case MYOKO_QUESTION_ITEM:
            switch (lbl_1_bss_D4.mode) {
                case 0:
                    lbl_1_bss_D4.mode++;
                    break;
                case 1:
                    CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[4], 0.0f, 8.0f, 0);
                    HuAudFXPlay(seNo[lbl_1_bss_F4.charNo]);
                    lbl_1_bss_D4.mode++;
                    break;
                case 2:
                    if (CharMotionMaxTimeGet(lbl_1_bss_F4.charNo) <= CharMotionTimeGet(lbl_1_bss_F4.charNo)) {
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 3:
                    lbl_1_bss_D4.work[0] += 1.0f;
                    if (lbl_1_bss_D4.work[0] >= 10.0f) {
                        Hu3DModelAttrReset(lbl_1_bss_20[(s16)lbl_1_bss_D4.work[1]], HU3D_ATTR_DISPOFF);
                        lbl_1_bss_D4.work[0] = 0.0f;
                        lbl_1_bss_D4.work[1] += 1.0f;
                        if (lbl_1_bss_D4.work[1] >= lbl_1_bss_D4.answer) {
                            lbl_1_bss_D4.mode++;
                        }
                    }
                    break;
                case 4:
                    lbl_1_bss_D4.mode++;
                    break;
                case 5:
                    if (lbl_1_bss_D4.timer++ > 30) {
                        fn_1_834C();
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 6:
                    fn_1_148();
                    break;
            }
            break;
        case MYOKO_QUESTION_NPC:
            switch (lbl_1_bss_D4.mode) {
                case 0:
                    lbl_1_bss_D4.mode++;
                    break;
                case 1:
                    Hu3DModelPosGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.x += 3.6f;
                    if (pos.x >= 0.0f) {
                        pos.x = 0.0f;
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelPosSetV(lbl_1_bss_F4.mdlId, &pos);
                    break;
                case 2:
                    Hu3DModelRotGet(lbl_1_bss_F4.mdlId, &pos);
                    pos.y -= 5.0f;
                    if (pos.y <= 0.0f) {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        pos.y = 0.0f;
                        lbl_1_bss_D4.mode++;
                    }
                    Hu3DModelRotSetV(lbl_1_bss_F4.mdlId, &pos);
                    break;
                case 3:
                    if (lbl_1_bss_D4.timer++ > 30) {
                        CharMotionShiftSet(lbl_1_bss_F4.charNo, lbl_1_bss_F4.motId[4], 0.0f, 8.0f, 0);
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 4:
                    if (CharMotionMaxTimeGet(lbl_1_bss_F4.charNo) <= CharMotionTimeGet(lbl_1_bss_F4.charNo)) {
                        fn_1_834C();
                        lbl_1_bss_D4.mode++;
                    }
                    break;
                case 5:
                    fn_1_148();
                    break;
            }
            break;
    }
}

s16 fn_1_7FAC(void)
{
    s32 i;
    s16 time;
    HuVecF pos;

    time = 180 / lbl_1_data_3FC[lbl_1_bss_10A.difficulty];
    if (lbl_1_bss_54.timer++ == 0) {
        lbl_1_bss_54.mode[lbl_1_bss_54.no] = 1;
        Hu3DModelAttrReset(lbl_1_bss_54.mdlId[lbl_1_bss_54.no], HU3D_ATTR_DISPOFF);
    }
    if (lbl_1_bss_54.timer >= time) {
        lbl_1_bss_54.timer = 0;
        lbl_1_bss_54.no++;
        if (lbl_1_bss_54.no >= lbl_1_data_3FC[lbl_1_bss_10A.difficulty]) {
            return 1;
        }
    }
    for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
        if (lbl_1_bss_54.mode[i] == 1) {
            Hu3DModelPosGet(lbl_1_bss_54.mdlId[i], &pos);
            pos.y -= lbl_1_bss_54.timer * 4;
            if (pos.y <= 30.0f) {
                pos.y = 30.0f;
                lbl_1_bss_54.mode[i] = 2;
            }
            Hu3DModelPosSetV(lbl_1_bss_54.mdlId[i], &pos);
        }
    }
    return 0;
}

void fn_1_8200(void)
{
    s32 i;

    for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
        Hu3DModelAttrSet(lbl_1_bss_54.mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DCameraLayerHookReset(2, 8);
}

void fn_1_8280(s32 no)
{
    lbl_1_bss_54.copyF[no] = 1;
}

void fn_1_829C(s16 layerNo)
{
    s32 i;

    for (i = 0; i < lbl_1_data_3FC[lbl_1_bss_10A.difficulty]; i++) {
        if (lbl_1_bss_54.copyF[i] == 0) {
            Hu3DFbCopyExec(0, 0, 192, 164, GX_TF_RGBA8, FALSE, lbl_1_bss_54.anim[i]->bmp->data);
        }
    }
    Hu3DZClear();
}

void fn_1_834C(void)
{
    HuPrcSleep(60);
    HuAudSStreamFadeOut(lbl_1_bss_1C, 100);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
}

