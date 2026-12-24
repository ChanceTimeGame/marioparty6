/* The quiz code that the five quiz overlays share: each has its own copy between its own functions. */

float mqBss_18; /* scroll of the pause screen's background */
ANIMDATA *mqBss_14;
HUPROCESS *mqBss_10;
HUPROCESS *mqBss_C;
HUMC_RESPONSE *mqBss_8;
s32 mqBss_4;
HUPROCESS *mqBss_0;

void mqFn_122C(s32 arg0)
{
    mqBss_220 = arg0;
}

void mqFn_123C(void)
{
    mqBss_208 = 1;
}

void mqFn_1250(void)
{
    mqFn_F820(2);
    mqBss_24C = 1;
    mqBss_214 = 1;
}

s32 mqFn_1294(void)
{
    return mqBss_214;
}

/* Lets only the players who take part answer in the windows */
void mqFn_12A4(void)
{
    u8 mask;
    s32 i;

    mask = 0;
    for (i = 0; i < 4; i++) {
        if (!mqFn_9148(i)) {
            mask |= 1 << i;
        }
    }
    HuWinDisablePlayerReset(mqBss_92[0], 255);
    HuWinDisablePlayerReset(mqBss_90, 255);
    HuWinDisablePlayerReset(mqBss_8E, 255);
    HuWinDisablePlayerReset(mqBss_8C, 255);
    HuWinDisablePlayerReset(mqBss_B6, 255);
    HuWinDisablePlayerReset(mqBss_B4, 255);
    HuWinDisablePlayerSet(mqBss_92[0], mask);
    HuWinDisablePlayerSet(mqBss_90, mask);
    HuWinDisablePlayerSet(mqBss_8E, mask);
    HuWinDisablePlayerSet(mqBss_8C, mask);
    HuWinDisablePlayerSet(mqBss_B6, mask);
    HuWinDisablePlayerSet(mqBss_B4, mask);
}

void mqFn_13F8(void)
{
    GXColor color = { 0, 0, 0, 255 };
    GXColor color2 = { 0, 255, 0, 255 };

    mqBss_92[0] = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 6, 4);
    mqBss_90 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 7, 3);
    mqBss_8E = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 23, 5);
    mqBss_8C = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 13, 0);
    mqFn_12A4();
    HuWinAttrSet(mqBss_92[0], HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(mqBss_90, HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(mqBss_8E, HUWIN_ATTR_UPAUSE);
    HuWinAttrSet(mqBss_8C, HUWIN_ATTR_UPAUSE);
    mqBss_8A = HuWinCreate(16.0f, 312.0f, 544, 32, 0);
    HuWinBGTPLvlSet(mqBss_8A, 0.0f);
    HuWinMesSpeedSet(mqBss_8A, 0);
    HuWinAttrSet(mqBss_8A, HUWIN_ATTR_ALIGN_CENTER);
    HuWinDispOff(mqBss_92[0]);
    HuWinDispOff(mqBss_90);
    HuWinDispOff(mqBss_8E);
    HuWinDispOff(mqBss_8C);
    HuWinPriSet(mqBss_92[0], 100);
    HuWinPriSet(mqBss_90, 100);
    HuWinPriSet(mqBss_8E, 100);
    HuWinPriSet(mqBss_8C, 100);
    HuWinPriSet(mqBss_8A, 100);
    HuWinCallbackSet(mqBss_92[0], (HUWIN_CALLBACK)mqFn_12E48);
    HuWinCallbackSet(mqBss_90, (HUWIN_CALLBACK)mqFn_12E48);
    HuWinCallbackSet(mqBss_8E, (HUWIN_CALLBACK)mqFn_12E48);
    HuWinCallbackSet(mqBss_8C, (HUWIN_CALLBACK)mqFn_12E48);
    mqBss_86 = -1;
}

/* The window of a speaker */
HUWINID mqFn_1858(s32 no)
{
    HUWINID winId;

    switch (no) {
        case 0:
            winId = mqBss_92[0];
            break;
        case 1:
            winId = mqBss_90;
            break;
        case 2:
            winId = mqBss_8E;
            break;
        case 3:
            winId = mqBss_8C;
            break;
    }
    return winId;
}

/* Slides the panel in */
void mqFn_18D4(void)
{
    float angle;
    float dist;
    float ofs;

    dist = 362.0f;
    HuSprAttrReset(mqBss_178, 0, HUSPR_ATTR_DISPOFF);
    angle = 0.0f;
    if (mqBss_1E8 == 0) {
        while (1) {
            HuPrcVSleep();
            ofs = dist * HuSin(angle);
            HuSprPosSet(mqBss_178, 0, mqBss_1F0, mqBss_1EC + ofs);
            angle += 3.0f;
            if (angle >= 90.0f) {
                break;
            }
        }
        mqBss_1EC = 210.0f;
        HuSprPosSet(mqBss_178, 0, mqBss_1F0, mqBss_1EC);
        mqBss_1E8 = 1;
    }
}

/* Slides the panel out */
void mqFn_1A40(void)
{
    float angle;
    float dist;
    float ofs;

    dist = -362.0f;
    angle = 0.0f;
    if (mqBss_1E8 != 0) {
        while (1) {
            HuPrcVSleep();
            ofs = dist * HuSin(angle);
            HuSprPosSet(mqBss_178, 0, mqBss_1F0, mqBss_1EC + ofs);
            angle += 3.0f;
            if (angle >= 90.0f) {
                break;
            }
        }
        mqBss_1EC = -152.0f;
        HuSprPosSet(mqBss_178, 0, mqBss_1F0, mqBss_1EC);
        HuSprAttrSet(mqBss_178, 0, HUSPR_ATTR_DISPOFF);
        mqBss_1E8 = 0;
    }
}

void mqFn_1BAC(u32 mess, s16 speed, u8 no)
{
    HUWINID winId;

    winId = mqFn_1858(no);
    HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
    HuWinMesSet(winId, mess);
    HuWinMesSpeedSet(winId, speed);
}

void mqFn_1C80(void)
{
    if (mqBss_86 != -1) {
        HuWinExClose(mqBss_86);
        mqBss_86 = -1;
    }
}

void mqFn_1CD0(s32 no)
{
    HUWINID winId;

    winId = mqFn_1858(no);
    if (mqBss_86 != winId) {
        if (mqBss_86 != -1) {
            mqFn_1C80();
        }
        HuWinExOpen(winId);
        mqBss_86 = winId;
    }
}

void mqFn_1DF0(void)
{
    if (mqBss_86 != -1) {
        HuWinMesWait(mqBss_86);
    }
}

s16 mqFn_1E30(s16 choice)
{
    return HuWinChoiceGet(mqBss_86, choice);
}

void mqFn_1E64(s32 no, u32 mess, s16 insertNo)
{
    HuWinInsertMesSet(mqFn_1858(no), mess, insertNo);
}

void mqFn_1F18(void)
{
    HuWinHomeClear(mqBss_88);
}

void mqFn_1F44(void)
{
    HuWinHomeClear(mqBss_8A);
}

void mqFn_1F70(s32 dispF)
{
    if (dispF != 0) {
        HuWinDispOn(mqBss_8A);
    } else {
        HuWinDispOff(mqBss_8A);
    }
}

void mqFn_1FC0(s32 no)
{
    s32 mess;

    if (mqData_1F4 != no) {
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
        HuWinMesSet(mqBss_8A, mess);
        mqData_1F4 = no;
    }
}

void mqFn_20AC(s32 no)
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
    HuWinMesSet(mqBss_88, mess);
}

/* Draws the scrolling background of the pause screen over the whole display */
void mqFn_2118(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;

    if (mqBss_14) {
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
        MTXTrans(mtx, -mqBss_18, -mqBss_18, 0.0f);
        GXLoadTexMtxImm(mtx, GX_TEXMTX0, GX_MTX2x4);
        HuSprTexLoad(mqBss_14, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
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
        mqBss_18 += 0.02f;
        if (mqBss_18 >= 0.999f) {
            mqBss_18 = 0.0f;
        }
    }
}

void mqFn_261C(HUPROCESS *process)
{
    s32 i;
    s32 cameraBit;
    float fov;
    float near;
    float far;

    mqBss_B0 = HuPrcChildCreate(mqFn_2700, 0xFDE8, 0x2000, 0, HuPrcCurrentGet());
    HuPrcSetStat(mqBss_B0, 12);
    mqFn_12A6C(0);
    for (i = 0; i < 16; i++) {
        Hu3DCameraPerspectiveGet(1 << i, &fov, &near, &far);
        if (-1.0f != fov) {
            cameraBit = 1 << i;
        }
    }
    mqBss_148 = cameraBit;
    mqBss_254 = process;
}

/* Opens the pause screen on START; there START closes it and X asks whether to leave the quiz */
void mqFn_2700(void)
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
            if (WipeCheck() || omCurrentOvlGet() == DLL_NONE || GameMesStatGet(-1) || HuMCSelModeGet() == HUMC_SEL_MODE_RESPONSE || omUPauseFlag + omPauseChk() != 0 || mqBss_1E4->pauseEnableF == 0) {
                continue;
            }
            for (i = 0; i < 4; i++) {
                if (omPadErrChk(i) == 0 && (HuPadBtnDown[i] & PAD_BUTTON_START) != 0) {
                    padNo = i;
                    mqBss_1E4->pauseF = TRUE;
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    HuWinDispOff(mqBss_8A);
                    mqFn_2BF4();
                    HuWinHomeClear(mqBss_88);
                    mqFn_20AC(5);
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
                mqFn_2CDC();
                HuWinHomeClear(mqBss_88);
                HuWinDispOn(mqBss_8A);
                mqBss_1E4->pauseF = FALSE;
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                break;
            }
            if ((HuPadBtnDown[padNo] & PAD_BUTTON_X) != 0) {
                HuAudFXPlay(3);
                HuWinPosSet(mqBss_88, 16.0f, 312.0f);
                mask = 0;
                for (i = 0; i < 4; i++) {
                    if (i != padNo) {
                        mask |= 1 << i;
                    }
                }
                if (mqBss_1E4->unk50 == 0) {
                    winId = mqBss_B6;
                } else {
                    winId = mqBss_B4;
                }
                HuWinDisablePlayerSet(winId, mask);
                mqFn_20AC(6);
                HuWinExOpen(winId);
                HuWinAttrSet(winId, HUWIN_ATTR_NOCANCEL);
                if (mqBss_1E4->unk50 == 0) {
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
                    HuWinHomeClear(mqBss_88);
                    mqFn_2CDC();
                    HuWinDispOn(mqBss_8A);
                    mqBss_1E4->pauseF = FALSE;
                    HuWinDisablePlayerReset(winId, HUWIN_PLAYER_ALL);
                    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 10);
                    while (WipeCheck()) {
                        HuPrcVSleep();
                    }
                    break;
                }
                HuAudSStreamFadeOut(mqBss_1F4, 600);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                while (WipeCheck()) {
                    HuPrcVSleep();
                }
                mqFn_2CDC();
                HuMCClose();
                HuMCSessionClose();
                HuWinDisablePlayerReset(winId, HUWIN_PLAYER_ALL);
                if (mqBss_1E4->unk58 != 0) {
                    omOvlReturnEx(1, 1);
                } else {
                    omOvlReturnEx(2, 1);
                }
            }
        }
    }
}

/* Stops the game and shows the pause screen */
void mqFn_2BF4(void)
{
    mqBss_A8 = omSysPauseEnableFlag;
    mqBss_AC = (u8)omPauseChk();
    omUPauseFlag = 1;
    omSysPauseEnable(0);
    Hu3DCameraLayerHookSet(mqBss_148, 15, mqFn_2118);
    if (mqBss_1E4->unk58 != 0) {
        mqFn_7740();
        mqFn_6C90();
    } else {
        mqFn_7380();
    }
    mqFn_6DE4();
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
void mqFn_2CDC(void)
{
    omUPauseFlag = 0;
    omSysPauseEnable(mqBss_A8);
    omObjManPause(0);
    Hu3DCameraLayerHookReset(mqBss_148, 15);
    if (mqBss_1E4->unk58 != 0) {
        mqFn_7684();
    } else {
        mqFn_707C();
    }
    mqFn_6F38();
    if (mqBss_AC == 0) {
        HuPrcAllPause(0);
        Hu3DPauseSet(0);
        HuSprPauseSet(0);
        HuAudFXPauseAll(0);
        HuAudSStreamPauseAll(0);
    }
}

/* Creates the sprites and windows of a quiz */
void mqFn_2DA0(void)
{
    s32 i;
    s32 type;
    s32 charNo;

    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    mqBss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(mqBss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (!mqFn_9148(i)) {
            mqBss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            mqBss_15C[i] = HuSprAnimDataRead(mqData_1C[charNo]);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        }
    }
    mqBss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(mqBss_2D8[0], 0, HuSprCreate(mqBss_158, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 0, 0.0f, 0.0f);
    mqBss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(mqBss_2D8[0], 1, HuSprCreate(mqBss_154, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 1, 8.0f, 12.0f);
    mqBss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(mqBss_2D8[0], 2, HuSprCreate(mqBss_150, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 2, 13.0f, 9.0f);
    mqBss_14C = HuSprAnimDataRead(0xA20020);
    HuSprGrpMemberSet(mqBss_2D8[0], 3, HuSprCreate(mqBss_14C, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 3, -23.0f, -25.0f);
    mqBss_19C = HuSprAnimDataRead(0xA20024);
    mqBss_176 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_176, 0, HuSprCreate(mqBss_19C, 50, 0));
    HuSprPosSet(mqBss_176, 0, 288.0f, 68.0f);
    HuSprAttrSet(mqBss_176, 0, HUSPR_ATTR_DISPOFF);
    mqBss_198 = HuSprAnimDataRead(0xA20025);
    mqBss_174 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_174, 0, HuSprCreate(mqBss_198, 50, 0));
    HuSprPosSet(mqBss_174, 0, 288.0f, 68.0f);
    HuSprBankSet(mqBss_174, 0, 1);
    mqBss_194 = HuSprAnimDataRead(0xA20026);
    mqBss_172 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_172, 0, HuSprCreate(mqBss_194, 50, 0));
    HuSprPosSet(mqBss_172, 0, 288.0f, 68.0f);
    HuSprTPLvlSet(mqBss_172, 0, 0.0f);
    mqBss_16C[0] = HuSprGrpCreate(2);
    mqBss_18C[0] = HuSprAnimDataRead(0xA20056);
    HuSprGrpMemberSet(mqBss_16C[0], 0, HuSprCreate(mqBss_18C[0], 50, 0));
    HuSprPosSet(mqBss_16C[0], 0, -16.0f, 0.0f);
    HuSprBankSet(mqBss_16C[0], 0, 0);
    mqBss_18C[1] = HuSprAnimDataRead(0xA20056);
    HuSprGrpMemberSet(mqBss_16C[0], 1, HuSprCreate(mqBss_18C[1], 50, 0));
    HuSprPosSet(mqBss_16C[0], 1, 16.0f, 0.0f);
    HuSprBankSet(mqBss_16C[0], 1, 0);
    HuSprGrpAttrSet(mqBss_16C[0], HUSPR_ATTR_DISPOFF);
    HuSprGrpPosSet(mqBss_16C[0], 271.0f, 68.0f);
    type = mqFn_9330();
    if (type != 8) {
        mqBss_1E0 = HuSprAnimDataRead(0xA20015);
        mqBss_18A = HuSprGrpCreate(1);
        HuSprGrpMemberSet(mqBss_18A, 0, HuSprCreate(mqBss_1E0, 50, 0));
        HuSprPosSet(mqBss_18A, 0, 401.0f, 62.0f);
        HuSprBankSet(mqBss_18A, 0, type + 1);
        if (type == 3) {
            mqBss_1D8[0] = HuSprAnimDataRead(0xA20036);
            mqBss_1D8[1] = HuSprAnimDataRead(0xA20037);
            mqBss_1B8 = HuSprAnimDataRead(0xA20038);
            mqBss_1B4 = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqBss_1B4, 0, HuSprCreate(mqBss_1B8, 49, 0));
            HuSprPosSet(mqBss_1B4, 0, 401.0f, 62.0f);
            HuSprAttrSet(mqBss_1B4, 0, HUSPR_ATTR_DISPOFF);
        } else if (type == 2) {
            mqBss_1D4 = HuSprAnimDataRead(0xA20039);
            mqData_20A = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_20A, 0, HuSprCreate(mqBss_1D4, 51, 0));
            HuSprPosSet(mqData_20A, 0, 401.0f, 62.0f);
            mqBss_4C[0] = HuPrcChildCreate(mqFn_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[0]->property = (void *)mqData_20A;
        } else if (type == 4) {
            mqBss_1D0 = HuSprAnimDataRead(0xA2003A);
            mqData_20C = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_20C, 0, HuSprCreate(mqBss_1D0, 51, 0));
            HuSprPosSet(mqData_20C, 0, 401.0f, 62.0f);
            mqBss_4C[0] = HuPrcChildCreate(mqFn_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[0]->property = (void *)mqData_20C;
            mqBss_1CC = HuSprAnimDataRead(0xA2003B);
            mqData_20E = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_20E, 0, HuSprCreate(mqBss_1CC, 51, 0));
            HuSprPosSet(mqData_20E, 0, 288.0f, 68.0f);
            mqBss_1C8 = HuSprAnimDataRead(0xA2003C);
            for (i = 0; i < 4; i++) {
                mqData_210[i] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(mqData_210[i], 0, HuSprCreate(mqBss_1C8, 52, 0));
                HuSprPosSet(mqData_210[i], 0, mqData_21C[i].x, mqData_21C[i].y);
                HuSprAttrSet(mqData_210[i], 0, HUSPR_ATTR_NOANIM);
                mqBss_4C[i + 2] = HuPrcChildCreate(mqFn_5294, 100, 0x1800, 0, HuPrcCurrentGet());
                mqBss_4C[i + 2]->property = (void *)mqData_210[i];
            }
            mqBss_1C4 = HuSprAnimDataRead(0xA2003D);
            mqData_218 = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_218, 0, HuSprCreate(mqBss_1C4, 53, 0));
            HuSprPosSet(mqData_218, 0, 248.0f, 52.0f);
            HuPrcChildCreate(mqFn_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[0] = HuPrcChildCreate(mqFn_507C, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[0]->property = (void *)mqData_218;
            mqBss_1C0 = HuSprAnimDataRead(0xA2003E);
            mqData_21A = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_21A, 0, HuSprCreate(mqBss_1C0, 54, 0));
            HuSprPosSet(mqData_21A, 0, 328.0f, 84.0f);
            mqBss_4C[1] = HuPrcChildCreate(mqFn_507C, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[1]->property = (void *)mqData_21A;
        } else if (type == 5 || type == 7) {
            mqBss_1D0 = HuSprAnimDataRead(0xA2003A);
            mqData_20C = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqData_20C, 0, HuSprCreate(mqBss_1D0, 51, 0));
            HuSprPosSet(mqData_20C, 0, 401.0f, 62.0f);
            mqBss_4C[0] = HuPrcChildCreate(mqFn_5600, 100, 0x1800, 0, HuPrcCurrentGet());
            mqBss_4C[0]->property = (void *)mqData_20C;
        } else if (type == 0 || type == 1) {
            mqBss_1BC = HuSprAnimDataRead(0xA20035);
        } else if (type == 6) {
            mqBss_1BC = HuSprAnimDataRead(0xA2003F);
        }
    }
    mqBss_1B0 = HuSprAnimDataRead(0xA20021);
    mqBss_180[0] = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_180[0], 0, HuSprCreate(mqBss_1B0, 50, 0));
    HuSprPosSet(mqBss_180[0], 0, 506.0f, 65.0f);
    HuSprBankSet(mqBss_180[0], 0, 0);
    mqBss_1AC = HuSprAnimDataRead(0xA2002D);
    mqBss_17E = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_17E, 0, HuSprCreate(mqBss_1AC, 50, 0));
    HuSprPosSet(mqBss_17E, 0, 504.0f, 99.0f);
    HuSprBankSet(mqBss_17E, 0, 0);
    mqBss_1A8 = HuSprAnimDataRead(0xA2002E);
    mqBss_17C = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_17C, 0, HuSprCreate(mqBss_1A8, 50, 0));
    HuSprPosSet(mqBss_17C, 0, 504.0f, 99.0f);
    HuSprBankSet(mqBss_17C, 0, 0);
    HuSprGrpAttrSet(mqBss_17C, HUSPR_ATTR_DISPOFF);
    mqBss_1A4 = HuSprAnimDataRead(0xA2002C);
    mqBss_17A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_17A, 0, HuSprCreate(mqBss_1A4, 50, 0));
    HuSprPosSet(mqBss_17A, 0, 102.0f, 67.0f);
    HuSprBankSet(mqBss_17A, 0, mqBss_1E4->type);
    mqBss_A4 = HuSprAnimDataRead(0xA2002A);
    mqBss_9C = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_9C, 0, HuSprCreate(mqBss_A4, 50, 0));
    HuSprPosSet(mqBss_9C, 0, 292.0f, 208.0f);
    HuSprAttrSet(mqBss_9C, 0, HUSPR_ATTR_DISPOFF);
    mqBss_A0 = HuSprAnimDataRead(0xA2002B);
    mqBss_9A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_9A, 0, HuSprCreate(mqBss_A0, 50, 0));
    HuSprPosSet(mqBss_9A, 0, 292.0f, 208.0f);
    HuSprAttrSet(mqBss_9A, 0, HUSPR_ATTR_DISPOFF);
    mqBss_1A0 = HuSprAnimDataRead(0xA20067);
    mqBss_178 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_178, 0, HuSprCreate(mqBss_1A0, 1500, 0));
    mqBss_1F0 = 285.0f;
    mqBss_1EC = -152.0f;
    HuSprPosSet(mqBss_178, 0, mqBss_1F0, mqBss_1EC);
    HuSprAttrSet(mqBss_178, 0, HUSPR_ATTR_DISPOFF);
    mqBss_1E8 = 0;
    mqFn_13F8();
    mqFn_638C();
    mqFn_E8A4(0);
}

void mqFn_48A4(void)
{
    s32 i;
    s32 charNo;

    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    mqBss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(mqBss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (!mqFn_9148(i)) {
            mqBss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            mqBss_15C[i] = HuSprAnimDataRead(mqData_1C[charNo]);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            break;
        }
    }
    mqBss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(mqBss_2D8[0], 0, HuSprCreate(mqBss_158, 49, 1));
    HuSprPosSet(mqBss_2D8[0], 0, 0.0f, 0.0f);
    mqBss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(mqBss_2D8[0], 1, HuSprCreate(mqBss_154, 49, 1));
    HuSprPosSet(mqBss_2D8[0], 1, 8.0f, 12.0f);
    mqBss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(mqBss_2D8[0], 2, HuSprCreate(mqBss_150, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 2, 13.0f, 9.0f);
    mqFn_13F8();
    mqFn_638C();
}

void mqFn_507C(void)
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

void mqFn_5294(void)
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

void mqFn_53F0(void)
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
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(mqBss_1BC, 51, 0));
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

void mqFn_5600(void)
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

void mqFn_571C(void)
{
    s32 i;
    s32 charNo;

    mqBss_254 = HuPrcCurrentGet();
    mqBss_1E4 = (MICQUIZ_WORK *)MgModeWork;
    mqBss_2D8[0] = HuSprGrpCreate(8);
    HuSprGrpPosSet(mqBss_2D8[0], 493.0f, 386.0f);
    for (i = 0; i < 4; i++) {
        if (!mqFn_9148(i)) {
            mqBss_15C[i] = HuSprAnimDataRead(0x9B0000);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        } else {
            charNo = GwPlayerConf[i].charNo;
            mqBss_15C[i] = HuSprAnimDataRead(mqData_1C[charNo]);
            HuSprGrpMemberSet(mqBss_2D8[0], i + 4, HuSprCreate(mqBss_15C[i], 48, 0));
            HuSprPosSet(mqBss_2D8[0], i + 4, -23.0f, -25.0f);
            HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
        }
    }
    mqBss_158 = HuSprAnimDataRead(0xA2001C);
    HuSprGrpMemberSet(mqBss_2D8[0], 0, HuSprCreate(mqBss_158, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 0, 0.0f, 0.0f);
    mqBss_154 = HuSprAnimDataRead(0xA2001D);
    HuSprGrpMemberSet(mqBss_2D8[0], 1, HuSprCreate(mqBss_154, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 1, 8.0f, 12.0f);
    mqBss_150 = HuSprAnimDataRead(0xA2001E);
    HuSprGrpMemberSet(mqBss_2D8[0], 2, HuSprCreate(mqBss_150, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 2, 13.0f, 9.0f);
    mqBss_14C = HuSprAnimDataRead(0xA20020);
    HuSprGrpMemberSet(mqBss_2D8[0], 3, HuSprCreate(mqBss_14C, 49, 0));
    HuSprPosSet(mqBss_2D8[0], 3, -23.0f, -23.0f);
    HuSprAttrSet(mqBss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(mqBss_2D8[0], 0, 0);
    HuSprBankSet(mqBss_2D8[0], 1, 0);
    HuSprGrpAttrSet(mqBss_2D8[0], HUSPR_ATTR_DISPOFF);
}

void mqFn_5BB0(s32 playerNo)
{
    s32 i;
    float angle;
    float scale;

    scale = 0.0f;
    angle = 0.0f;
    HuSprGrpAttrReset(mqBss_2D8[0], HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(mqBss_2D8[0], i + 4, HUSPR_ATTR_DISPOFF);
    }
    HuSprAttrSet(mqBss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
    HuSprGrpScaleSet(mqBss_2D8[0], 0.0f, 0.0f);
    mqFn_12B68(playerNo);
    while (1) {
        HuPrcVSleep();
        scale = 1.2f * HuSin(angle);
        HuSprGrpScaleSet(mqBss_2D8[0], scale, scale);
        angle += 4.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(mqBss_2D8[0], 1.2f, 1.2f);
    scale = 1.2f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.2f - 0.4f * HuSin(angle);
        HuSprGrpScaleSet(mqBss_2D8[0], scale, scale);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(mqBss_2D8[0], 0.8f, 0.8f);
    scale = 1.2f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 0.8f + 0.2f * HuSin(angle);
        HuSprGrpScaleSet(mqBss_2D8[0], scale, scale);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(mqBss_2D8[0], 1.0f, 1.0f);
}

void mqFn_5EF0(void)
{
    float angle;
    float scale;

    scale = 0.0f;
    angle = 0.0f;
    HuSprGrpScaleSet(mqBss_2D8[0], 1.0f, 1.0f);
    while (1) {
        HuPrcVSleep();
        scale = 1.0 - HuSin(angle);
        HuSprGrpScaleSet(mqBss_2D8[0], scale, scale);
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprGrpAttrSet(mqBss_2D8[0], HUSPR_ATTR_DISPOFF);
    HuSprGrpScaleSet(mqBss_2D8[0], 0.0f, 0.0f);
}

void mqFn_6024(void)
{
    s32 i;
    s32 j;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            for (j = 0; j < 3; j++) {
                mqBss_F8[i][j] = HuSprAnimDataRead(0xA20056);
                mqBss_E0[i][j] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(mqBss_E0[i][j], 0, HuSprCreate(mqBss_F8[i][j], 1500, 0));
                HuSprPosSet(mqBss_E0[i][j], 0, i * 128 + 64 + j * 32, 275.0f);
                HuSprAttrSet(mqBss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
            }
            score = mqBss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(mqBss_E0[i][0], 0, digit100);
            HuSprBankSet(mqBss_E0[i][1], 0, digit10);
            HuSprBankSet(mqBss_E0[i][2], 0, digit1);
        }
    }
}

/* Sets the digits of the scores on the pause screen */
void mqFn_627C(void)
{
    s32 i;
    s32 score;
    s32 digit100;
    s32 digit10;
    s32 digit1;

    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            score = mqBss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(mqBss_E0[i][0], 0, digit100);
            HuSprBankSet(mqBss_E0[i][1], 0, digit10);
            HuSprBankSet(mqBss_E0[i][2], 0, digit1);
        }
    }
}

/* Creates the pause screen */
void mqFn_638C(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 digit100;
    s32 score;
    s32 digit10;
    s32 charNo;
    s32 digit1;

    mqBss_14 = HuSprAnimDataRead(0xA20065);
    mqBss_144 = HuSprAnimDataRead(0xA20066);
    mqBss_140 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_140, 0, HuSprCreate(mqBss_144, 1500, 0));
    HuSprPosSet(mqBss_140, 0, 288.0f, 64.0f);
    HuSprAttrSet(mqBss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        mqBss_130[i] = HuSprAnimDataRead(i + 0xA20068);
        mqBss_128[i] = HuSprGrpCreate(1);
        HuSprGrpMemberSet(mqBss_128[i], 0, HuSprCreate(mqBss_130[i], 1500, 0));
        HuSprPosSet(mqBss_128[i], 0, (i * 128 + 96), 248.0f);
        HuSprAttrSet(mqBss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (j = 0; j < 4; j++) {
        if (mqFn_9148(j) != 0) {
            for (k = 0; k < 3; k++) {
                mqBss_F8[j][k] = HuSprAnimDataRead(0xA20056);
                mqBss_E0[j][k] = HuSprGrpCreate(1);
                HuSprGrpMemberSet(mqBss_E0[j][k], 0, HuSprCreate(mqBss_F8[j][k], 1500, 0));
                HuSprPosSet(mqBss_E0[j][k], 0, j * 128 + 64 + k * 32, 275.0f);
                HuSprAttrSet(mqBss_E0[j][k], 0, HUSPR_ATTR_DISPOFF);
            }
            score = mqBss_1E4->score[j];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(mqBss_E0[j][0], 0, digit100);
            HuSprBankSet(mqBss_E0[j][1], 0, digit10);
            HuSprBankSet(mqBss_E0[j][2], 0, digit1);
        }
    }
    mqBss_B8[0] = MgScoreInit(0xA20078);
    HuPrcSetStat(mqBss_B8[0]->proc, 4);
    MgScoreMaxDigitSet(mqBss_B8[0], 2);
    MgScoreValueSet(mqBss_B8[0], mqBss_1E4->quizNo);
    MgScorePosSet(mqBss_B8[0], 186.0f, 135.0f);
    MgScoreDispOff(mqBss_B8[0]);
    MgScorePriSet(mqBss_B8[0], 50);
    mqBss_DC = HuSprAnimDataRead(0xA2006C);
    mqBss_D8 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(mqBss_D8, 0, HuSprCreate(mqBss_DC, 1500, 0));
    HuSprPosSet(mqBss_D8, 0, 288.0f, 140.0f);
    HuSprAttrSet(mqBss_D8, 0, HUSPR_ATTR_DISPOFF);
    mqBss_B8[1] = MgScoreInit(0xA20078);
    HuPrcSetStat(mqBss_B8[1]->proc, 4);
    MgScoreMaxDigitSet(mqBss_B8[1], 2);
    MgScoreValueSet(mqBss_B8[1], mqBss_1E4->playerNum * 5);
    MgScorePosSet(mqBss_B8[1], 338.0f, 145.0f);
    MgScoreDispOff(mqBss_B8[1]);
    MgScorePriSet(mqBss_B8[1], 50);
    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            charNo = mqBss_1E4->charNo[i];
            mqBss_C8[i] = HuSprAnimDataRead(charNo + 0xA2006D);
            mqBss_C0[i] = HuSprGrpCreate(1);
            HuSprGrpMemberSet(mqBss_C0[i], 0, HuSprCreate(mqBss_C8[i], 1500, 0));
            HuSprPosSet(mqBss_C0[i], 0, (i * 128 + 95), 214.0f);
            HuSprAttrSet(mqBss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    mqBss_B6 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 23, 5);
    mqBss_B4 = HuWinExCreateFrame(16.0f, 344.0f, 544, 96, 13, 0);
    HuWinDispOff(mqBss_B6);
    HuWinPriSet(mqBss_B6, 50);
    HuWinDispOff(mqBss_B4);
    HuWinPriSet(mqBss_B4, 50);
    mqBss_88 = HuWinCreate(16.0f, 352.0f, 544, 128, 0);
    HuWinPosSet(mqBss_88, 16.0f, 352.0f);
    HuWinBGTPLvlSet(mqBss_88, 0.0f);
    HuWinMesSpeedSet(mqBss_88, 0);
    HuWinPriSet(mqBss_88, 50);
    HuWinAttrSet(mqBss_88, HUWIN_ATTR_ALIGN_CENTER);
}

void mqFn_6C90(void)
{
    s32 i;
    s32 digit100;
    s32 score;
    s32 digit10;
    s32 digit1;

    MgScoreValueSet(mqBss_B8[0], mqBss_1E4->quizNo);
    MgScoreValueSet(mqBss_B8[1], mqBss_1E4->playerNum * 5);
    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            score = mqBss_1E4->score[i];
            digit100 = score / 100;
            digit10 = (score - digit100 * 100) / 10;
            digit1 = score - digit100 * 100 - digit10 * 10;
            HuSprBankSet(mqBss_E0[i][0], 0, digit100);
            HuSprBankSet(mqBss_E0[i][1], 0, digit10);
            HuSprBankSet(mqBss_E0[i][2], 0, digit1);
        }
    }
}

void mqFn_6DE4(void)
{
    s32 i;
    s32 j;

    HuSprAttrReset(mqBss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrReset(mqBss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            for (j = 0; j < 3; j++) {
                HuSprAttrReset(mqBss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
            }
        }
    }
    HuSprAttrReset(mqBss_D8, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            HuSprAttrReset(mqBss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    MgScoreDispOn(mqBss_B8[0]);
    MgScoreDispOn(mqBss_B8[1]);
}

void mqFn_6F38(void)
{
    s32 i;
    s32 j;

    HuSprAttrSet(mqBss_140, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(mqBss_128[i], 0, HUSPR_ATTR_DISPOFF);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            HuSprAttrSet(mqBss_E0[i][j], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    HuSprAttrSet(mqBss_D8, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        if (mqFn_9148(i) != 0) {
            HuSprAttrSet(mqBss_C0[i], 0, HUSPR_ATTR_DISPOFF);
        }
    }
    MgScoreDispOff(mqBss_B8[0]);
    MgScoreDispOff(mqBss_B8[1]);
}

/* Draws the quiz on its normal layer again */
void mqFn_707C(void)
{
    s32 i;

    HuSprGrpDrawNoSet(mqBss_2D8[0], 0);
    HuSprDrawNoSet(mqBss_176, 0, 0);
    HuSprDrawNoSet(mqBss_174, 0, 0);
    HuSprDrawNoSet(mqBss_172, 0, 0);
    HuSprGrpDrawNoSet(mqBss_16C[0], 0);
    if (mqFn_9330() != 8) {
        HuSprDrawNoSet(mqBss_18A, 0, 0);
    }
    if (mqData_208 != -1) {
        HuWinDrawNoSet(mqData_208, 0);
    }
    HuWinDrawNoSet(mqBss_92[0], 0);
    HuWinDrawNoSet(mqBss_90, 0);
    HuWinDrawNoSet(mqBss_8E, 0);
    HuWinDrawNoSet(mqBss_8C, 0);
    HuSprDrawNoSet(mqBss_180[0], 0, 0);
    HuSprDrawNoSet(mqBss_17E, 0, 0);
    HuSprDrawNoSet(mqBss_17C, 0, 0);
    HuSprDrawNoSet(mqBss_17A, 0, 0);
    HuSprDrawNoSet(mqBss_9C, 0, 0);
    HuSprDrawNoSet(mqBss_9A, 0, 0);
    HuSprDrawNoSet(mqBss_178, 0, 0);
    if (mqData_20A != -1) {
        HuSprDrawNoSet(mqData_20A, 0, 0);
    }
    if (mqData_20C != -1) {
        HuSprDrawNoSet(mqData_20C, 0, 0);
    }
    if (mqData_20E != -1) {
        HuSprDrawNoSet(mqData_20E, 0, 0);
    }
    for (i = 0; i < 4; i++) {
        if (mqData_210[i] != -1) {
            HuSprDrawNoSet(mqData_210[i], 0, 0);
        }
    }
    if (mqData_218 != -1) {
        HuSprDrawNoSet(mqData_218, 0, 0);
    }
    if (mqData_21A != -1) {
        HuSprDrawNoSet(mqData_21A, 0, 0);
    }
}

/* Moves the quiz to a layer the pause screen does not show */
void mqFn_7380(void)
{
    s32 i;

    HuSprGrpDrawNoSet(mqBss_2D8[0], 64);
    if (mqData_208 != -1) {
        HuWinDrawNoSet(mqData_208, 64);
    }
    HuWinDrawNoSet(mqBss_92[0], 64);
    HuWinDrawNoSet(mqBss_90, 64);
    HuWinDrawNoSet(mqBss_8E, 64);
    HuWinDrawNoSet(mqBss_8C, 64);
    HuSprDrawNoSet(mqBss_176, 0, 64);
    HuSprDrawNoSet(mqBss_174, 0, 64);
    HuSprDrawNoSet(mqBss_172, 0, 64);
    HuSprGrpDrawNoSet(mqBss_16C[0], 64);
    if (mqFn_9330() != 8) {
        HuSprDrawNoSet(mqBss_18A, 0, 64);
    }
    HuSprDrawNoSet(mqBss_180[0], 0, 64);
    HuSprDrawNoSet(mqBss_17E, 0, 64);
    HuSprDrawNoSet(mqBss_17C, 0, 64);
    HuSprDrawNoSet(mqBss_17A, 0, 64);
    HuSprDrawNoSet(mqBss_9C, 0, 64);
    HuSprDrawNoSet(mqBss_9A, 0, 64);
    HuSprDrawNoSet(mqBss_178, 0, 64);
    if (mqData_20A != -1) {
        HuSprDrawNoSet(mqData_20A, 0, 64);
    }
    if (mqData_20C != -1) {
        HuSprDrawNoSet(mqData_20C, 0, 64);
    }
    if (mqData_20E != -1) {
        HuSprDrawNoSet(mqData_20E, 0, 64);
    }
    for (i = 0; i < 4; i++) {
        if (mqData_210[i] != -1) {
            HuSprDrawNoSet(mqData_210[i], 0, 64);
        }
    }
    if (mqData_218 != -1) {
        HuSprDrawNoSet(mqData_218, 0, 64);
    }
    if (mqData_21A != -1) {
        HuSprDrawNoSet(mqData_21A, 0, 64);
    }
}

void mqFn_7684(void)
{
    HuSprGrpDrawNoSet(mqBss_1F8[0], 0);
    HuSprGrpDrawNoSet(mqBss_2D8[0], 0);
    if (mqData_208 != -1) {
        HuWinDrawNoSet(mqData_208, 0);
    }
    HuWinDrawNoSet(mqBss_92[0], 0);
    HuWinDrawNoSet(mqBss_90, 0);
    HuWinDrawNoSet(mqBss_8E, 0);
    HuWinDrawNoSet(mqBss_8C, 0);
}

void mqFn_7740(void)
{
    HuSprGrpDrawNoSet(mqBss_1F8[0], 64);
    HuSprGrpDrawNoSet(mqBss_2D8[0], 64);
    if (mqData_208 != -1) {
        HuWinDrawNoSet(mqData_208, 64);
    }
    HuWinDrawNoSet(mqBss_92[0], 64);
    HuWinDrawNoSet(mqBss_90, 64);
    HuWinDrawNoSet(mqBss_8E, 64);
    HuWinDrawNoSet(mqBss_8C, 64);
}

void mqFn_77FC(s32 mode)
{
    if (mode == 0) {
        if (mqBss_C) {
            HuPrcKill(mqBss_C);
            mqBss_C = NULL;
        }
        HuSprAttrSet(mqBss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(mqBss_17E, 0, HUSPR_ATTR_DISPOFF);
    } else if (mode == 1) {
        HuSprAttrReset(mqBss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(mqBss_17E, 0, HUSPR_ATTR_DISPOFF);
        if (!mqBss_C) {
            mqBss_C = HuPrcChildCreate(mqFn_E388, 100, 0x1800, 0, mqBss_254);
        }
    } else if (mode == 3) {
        mqFn_7B1C();
        HuPrcSleep(20);
        HuSprAttrSet(mqBss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(mqBss_180[0], 0, 0.0f, 0.0f);
        HuSprGrpAttrSet(mqBss_17E, HUSPR_ATTR_DISPOFF);
        HuSprGrpAttrReset(mqBss_17C, HUSPR_ATTR_DISPOFF);
    } else if (mode == 2) {
        if (mqBss_C) {
            HuPrcKill(mqBss_C);
            mqBss_C = NULL;
        }
        mqFn_7BD0();
        HuPrcSleep(30);
        HuSprAttrSet(mqBss_17E, 0, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(mqBss_17C, 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(mqBss_17E, 0, 0.0f, 0.0f);
    } else if (mode == 4) {
        if (mqBss_C) {
            HuPrcKill(mqBss_C);
            mqBss_C = NULL;
        }
        HuAudFXPlay(1049);
        mqFn_7B1C();
        mqFn_7B78();
        HuPrcSleep(30);
        HuSprAttrSet(mqBss_180[0], 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(mqBss_180[0], 0, 0.0f, 0.0f);
        HuSprAttrSet(mqBss_17E, 0, HUSPR_ATTR_DISPOFF);
        HuSprScaleSet(mqBss_17E, 0, 0.0f, 0.0f);
    }
}

void mqFn_7B1C(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        HuPrcChildCreate(mqFn_7C28, 100, 0x1800, 0, mqBss_254);
    }
}

void mqFn_7B78(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        HuPrcChildCreate(mqFn_7F34, 100, 0x1800, 0, HuPrcCurrentGet());
    }
}

void mqFn_7BD0(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        HuPrcChildCreate(mqFn_81CC, 100, 0x1800, 0, HuPrcCurrentGet());
    }
}

void mqFn_7C28(void)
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
        if (mqBss_1E4->pauseF != 0) {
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

void mqFn_7F34(void)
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
        if (mqBss_1E4->pauseF != 0) {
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

void mqFn_81CC(void)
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
        if (mqBss_1E4->pauseF != 0) {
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

void mqFn_8464(void)
{
    while (1) {
        HuPrcChildCreate(mqFn_84A0, 100, 0x1800, 0, mqBss_254);
        HuPrcSleep(20);
    }
}

void mqFn_84A0(void)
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
        if (mqBss_1E4->pauseF != 0) {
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
void mqFn_868C(s32 correctF)
{
    if (correctF != 0) {
        HuAudFXPlay(10);
        mqBss_84 = mqBss_9C;
        mqFn_F820(3);
    } else {
        HuAudFXPlay(11);
        mqBss_84 = mqBss_9A;
    }
    HuPrcChildCreate(mqFn_8728, 100, 0x1800, 0, mqBss_254);
}

void mqFn_8728(void)
{
    HuSprAttrReset(mqBss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrSet(mqBss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrReset(mqBss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    HuSprAttrSet(mqBss_84, 0, HUSPR_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_87B8(void)
{
    s32 time;
    float angle;
    float scale;

    time = 0;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + 0.3f * HuSin(angle);
        HuSprScaleSet(mqBss_2D8[0], 1, scale, scale);
        angle += 5.0f;
        if (angle >= 180.0f) {
            angle = 0.0f;
        }
        time++;
    }
}

void mqFn_888C(s32 result, s32 mode)
{
    s32 i;

    if (mode == 0 || mode == 1) {
        if (result != 0) {
            for (i = 0; i < 15; i++) {
                HuPrcChildCreate(mqFn_53F0, 100, 0x1800, 0, mqBss_254);
            }
            mqFn_8E1C();
        } else {
            mqFn_8F74();
        }
    } else if (mode == 3) {
        if (result != 0) {
            mqFn_8F74();
        } else {
            mqFn_899C();
        }
    } else if (mode == 6) {
        if (result != 0) {
            for (i = 0; i < 15; i++) {
                HuPrcChildCreate(mqFn_53F0, 100, 0x1800, 0, mqBss_254);
            }
            mqFn_8E1C();
        } else {
            mqFn_8F74();
        }
    }
}

void mqFn_899C(void)
{
    s32 i;
    float angle;
    float tpLvl;

    angle = 0.0f;
    HuAudFXPlay(1301);
    for (i = 0; i < 15; i++) {
        HuPrcChildCreate(mqFn_8BAC, 100, 0x1800, 0, mqBss_254);
    }
    HuPrcSleep(45);
    HuSprTPLvlSet(mqBss_1B4, 0, 0.0f);
    HuSprAttrReset(mqBss_1B4, 0, HUSPR_ATTR_DISPOFF);
    while (1) {
        if (mqBss_1E4->pauseF != 0) {
            HuSprGrpDrawNoSet(mqBss_1B4, 64);
        } else {
            HuSprGrpDrawNoSet(mqBss_1B4, 0);
        }
        HuPrcVSleep();
        tpLvl = HuSin(angle);
        HuSprTPLvlSet(mqBss_1B4, 0, tpLvl);
        angle += 18.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    mqFn_12A6C(0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITE, 5);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    HuSprAttrSet(mqBss_18A, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_1B4, 0, HUSPR_ATTR_DISPOFF);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_WHITE, 5);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    mqFn_12A6C(1);
}

void mqFn_8BAC(void)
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
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(mqBss_1D8[0], 49, 0));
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
        if (mqBss_1E4->pauseF != 0) {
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
            HuSprGrpMemberSet(grpId, 0, HuSprCreate(mqBss_1D8[1], 49, 0));
            HuSprPosSet(grpId, 0, posX, posY);
        }
    }
    HuSprGrpKill(grpId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_8E1C(void)
{
    float angle;
    float scale;
    float tpLvl;

    scale = 1.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        HuSprScaleSet(mqBss_18A, 0, scale, scale);
        HuSprTPLvlSet(mqBss_18A, 0, tpLvl);
        scale = 1.0 + HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        angle += 1.5f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprAttrSet(mqBss_18A, 0, HUSPR_ATTR_DISPOFF);
}

void mqFn_8F74(void)
{
    float angle;
    float scale;
    float tpLvl;

    scale = 1.0f;
    tpLvl = 1.0f;
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        HuSprScaleSet(mqBss_18A, 0, scale, scale);
        HuSprTPLvlSet(mqBss_18A, 0, tpLvl);
        scale = 1.0 - HuSin(angle);
        tpLvl = 1.0 - HuSin(angle);
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
    }
    HuSprAttrSet(mqBss_18A, 0, HUSPR_ATTR_DISPOFF);
}

void mqFn_90CC(void)
{
}

void mqFn_90D0(void)
{
}

u8 mqFn_90D4(void)
{
    return mqBss_1E4->difficulty;
}

u8 mqFn_90E8(void)
{
    return mqBss_1E4->type;
}

void mqFn_90FC(s8 player, u16 time, s32 result)
{
    mqBss_1E4->winPlayer = player;
    mqBss_1E4->unk1C = time;
    mqBss_1E4->unk18 = result;
}

s32 mqFn_9134(void)
{
    return mqBss_1E4->turnPlayer;
}

s32 mqFn_9148(s32 playerNo)
{
    return mqBss_1E4->playerF[playerNo];
}

/* the time left, 1 to 0 */
float mqFn_9160(void)
{
    s32 no;

    if (mqFn_9330() == 2) {
        no = mqFn_90D4() + 1;
    } else if (mqFn_9330() == 5) {
        no = mqFn_90D4() - 1;
    } else {
        no = mqFn_90D4();
    }
    return ((float)mqBss_22C - (float)mqBss_224 / (float)mqBss_228) / (float)mqData_48[no];
}

void mqFn_92D4(void)
{
    HuPrcSleep(120);
}

void mqFn_92F8(void)
{
    HuPrcSleep(60);
}

s32 mqFn_931C(void)
{
    return mqBss_1E4->unk50;
}

s32 mqFn_9330(void)
{
    return mqBss_1E4->event;
}

void mqFn_9344(void)
{
    mqBss_1E4->unk54 = 1;
}

void mqFn_935C(void)
{
    mqBss_1E4->unk54 = 0;
}

void mqFn_9374(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
        mqFn_1BAC(0x1C000D, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[mqBss_1E4->turnPlayer]], 0);
        mqFn_1BAC(0x1C004C, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_9620(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mesNum, 0);
        mqFn_1BAC(0x1C0010, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1C004F, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_9860(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1E64(1, mesNum, 0);
        mqFn_1BAC(0x1C001B, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1C0053, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_9AA0(void)
{
    OSReport("SSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSScoreMode:%d\n", mqBss_230);
    if (mqBss_230 != 2) {
        if (mqBss_1E4->unk50 == 0) {
            mqFn_1CD0(1);
            mqFn_1BAC(0x1C0030, 1, 1);
        } else {
            mqFn_1CD0(3);
            mqFn_1BAC(0x1C0066, 1, 3);
        }
        mqFn_1DF0();
    }
}

void mqFn_9CCC(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0011, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0050, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_9EC8(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0019, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0051, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_A0C4(s32 playerNo)
{
    if (mqBss_230 != 2) {
        if (mqBss_1E4->unk50 == 0) {
            mqFn_1CD0(0);
            mqFn_1E64(0, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
            mqFn_1BAC(0x1C001A, 1, 0);
        } else {
            mqFn_1CD0(3);
            mqFn_1E64(3, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
            mqFn_1BAC(0x1C0052, 1, 3);
        }
        mqFn_1DF0();
    }
}

void mqFn_A368(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C001C, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0054, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_A564(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1E64(0, mesNum, 0);
        mqFn_1BAC(0x1C001D, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1C0055, 1, 3);
    }
    mqFn_1DF0();
    mqFn_1C80();
}

void mqFn_A7D8(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0028, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0060, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_A9D4(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0031, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0067, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_ABD0(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0032, 1, 1);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0068, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_ADCC(void)
{
    if (mqBss_230 != 2) {
        if (mqBss_1E4->unk50 == 0) {
            mqFn_1CD0(0);
            mqFn_1BAC(0x1C0037, 1, 0);
        } else {
            mqFn_1CD0(3);
            mqFn_1BAC(0x1C0072, 1, 3);
        }
        mqFn_1DF0();
    }
}

void mqFn_AFDC(void)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1E0002, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1E002A, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_B1D8(s32 playerNo)
{
    mqFn_1CD0(0);
    mqFn_1BAC(0x1D0014, 1, 0);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[mqBss_1E4->charNo[playerNo]], 0);
    mqFn_1BAC(0x1D0004, 1, 1);
    mqFn_1DF0();
}

void mqFn_B434(char *path, s32 mode)
{
    mqBss_204 = mode;
    HuMCInit(0);
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, 88.0f);
    mqBss_218 = HuMCContextCreate(path);
}

void mqFn_B4A0(s32 mode)
{
    mqBss_204 = mode;
    HuMCInit(0);
    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, 88.0f);
    if (mode == 0) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_num");
    } else if (mode == 1) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_num2");
    } else if (mode == 2) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    } else if (mode == 3) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    } else if (mode == 4) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_npc");
    } else if (mode == 5) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_kurabe1");
    } else if (mode == 6) {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_fruit");
    } else {
        mqBss_218 = HuMCContextCreate("/mic/ctx/micquiz_chara");
    }
}

void mqFn_B60C(void)
{
    mqBss_254 = HuPrcCurrentGet();
}

void mqFn_B638(void)
{
    mqBss_254 = HuPrcCurrentGet();
}

void mqFn_B664(s32 mode)
{
    s32 i;
    BOOL retryF;
    HUPROCESS *timeProc;
    HUPROCESS *selProc;

    retryF = FALSE;
    if (mode == 3 || mode == 2) {
        if (mqBss_220 >= 9) {
            mqBss_220--;
        }
    } else if (mode == 4) {
        if (mqBss_220 >= 15) {
            mqBss_220--;
        }
    }
    mqBss_208 = 0;
    mqBss_234 = 0;
    mqBss_250 = mode;
    mqBss_24C = 0;
    mqBss_244 = 0;
    mqBss_240 = 1;
    mqBss_4 = 0;
    mqFn_935C();
    mqBss_1E4->unk16[0] = mqBss_248 = mqFn_9134();
    mqFn_EC18(mqBss_204, mqBss_248);
    mqFn_12D78();
    mqFn_E8A4(0);
    mqFn_12A6C(0);
    mqBss_230 = 1;
    do {
        HuPrcVSleep();
    } while (mqBss_208 == 0);
    mqFn_F820(0);
    mqBss_214 = 0;
    HuPrcVSleep();
    mqBss_214 = 1;
    HuPrcSleep(30);
    mqBss_230 = 0;
    mqFn_77FC(1);
    mqFn_12D78();
    mqFn_E8A4(1);
    timeProc = HuPrcChildCreate(mqFn_EE48, 100, 0x1800, 0, mqBss_254);
    selProc = HuPrcChildCreate(mqFn_E4A8, 100, 0x1800, 0, mqBss_254);
    mqFn_12A6C(1);
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck()) {
            mqFn_1FC0(1);
        }
        mqBss_234 = 1;
        mqBss_23C = mqFn_DF28(mqBss_248, mode);
        mqFn_12A6C(1);
        mqBss_234 = 0;
        mqFn_12D78();
        if (HuMCSelWinCheck()) {
            mqFn_1F44();
        }
        if (mqBss_230 == 2) {
            while (1) {
                HuPrcVSleep();
            }
        }
        mqFn_E8A4(0);
        if (mqBss_23C == 0) {
            if (mqBss_244 == 0) {
                mqFn_1A40();
                mqBss_214 = 2;
                mqFn_77FC(3);
                mqFn_AFDC();
                HuPrcVSleep();
                while (1) {
                    HuPrcVSleep();
                    if (mqBss_24C != 0) {
                        mqFn_77FC(2);
                        mqBss_244 = 1;
                        mqBss_240 = 0;
                        mqBss_230 = 0;
                        mqFn_12D78();
                        mqFn_E8A4(1);
                        mqFn_F820(2);
                        break;
                    }
                    mqFn_1A40();
                }
                mqFn_A0C4(mqBss_248);
                mqFn_E8A4(1);
            } else {
                mqFn_ABD0();
                mqFn_92D4();
                mqFn_A0C4(mqBss_248);
                mqFn_E8A4(1);
            }
        } else if (mqBss_23C == 1) {
            mqBss_230 = 1;
            mqBss_240 = 0;
            if (mqBss_24C == 0) {
                mqFn_77FC(4);
            }
            mqFn_868C(1);
            mqBss_238 = 1;
            mqFn_888C(1, mqFn_9330());
            mqBss_1E4->unk14[0] = 0;
            goto end;
        } else if (mqBss_23C == 2) {
            if (mqFn_9330() == 3 && !retryF) {
                mqFn_888C(0, 3);
                mqBss_230 = 1;
                retryF = TRUE;
                mqFn_B1D8(mqBss_248);
                HuSprAttrSet(mqBss_18A, 0, HUSPR_ATTR_DISPOFF);
                mqFn_E8A4(1);
            } else if (!retryF) {
                mqBss_230 = 1;
                mqBss_240 = 0;
                mqFn_868C(0);
                mqFn_100E0(mode, 0);
                mqFn_92D4();
                mqBss_238 = 0;
                mqBss_1E4->unk14[0] = 1;
                if (mqBss_24C == 0) {
                    mqFn_77FC(4);
                }
                break;
            } else {
                mqBss_230 = 1;
                mqBss_240 = 0;
                mqFn_868C(0);
                mqFn_100E0(mode, 1);
                mqFn_92F8();
                mqBss_238 = 0;
                mqBss_1E4->unk14[0] = 1;
                if (mqBss_24C == 0) {
                    mqFn_77FC(4);
                }
                goto end;
            }
        } else if (mqBss_23C == -2) {
            mqFn_9AA0();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -3) {
            mqFn_ADCC();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -4) {
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        }
    }
    mqBss_240 = 0;
    if (HuMCSelWinCheck()) {
        mqFn_1FC0(3);
    }
    HuPrcVSleep();
    mqFn_12C7C();
    mqFn_E8A4(2);
    mqFn_12A80(mqBss_248);
    mqFn_1A40();
    mqFn_F820(2);
    mqBss_230 = 0;
    HuPrcKill(timeProc);
    mqFn_9EC8();
    while (1) {
        HuPrcVSleep();
        if (mqBss_230 == 2) {
            mqFn_9CCC();
            mqFn_92F8();
            mqBss_238 = 0;
            mqBss_1E4->unk14[1] = 2;
            goto end;
        }
        for (i = 0; i < GW_PLAYER_MAX; i++) {
            if (mqFn_9148(i) && i != mqFn_9134() && (HuPadBtnDown[i] & PAD_BUTTON_A)) {
                HuAudFXPlay(0x4F7);
                mqBss_1E4->unk16[1] = mqBss_248 = i;
                mqBss_230 = 1;
                mqFn_12D78();
                mqFn_E8A4(1);
                mqFn_12A80(mqFn_9134());
                mqFn_12B68(mqBss_248);
                mqFn_18D4();
                mqFn_A0C4(mqBss_248);
                mqFn_EC18(mqBss_204, mqBss_248);
                goto answer;
            }
        }
    }
answer:
    if (HuMCSelWinCheck()) {
        mqFn_1FC0(4);
    }
    while (1) {
        mqBss_234 = 1;
        mqBss_23C = mqFn_DF28(i, mode);
        mqFn_12A6C(1);
        mqBss_234 = 0;
        if (HuMCSelWinCheck()) {
            mqFn_1F44();
        }
        mqFn_E8A4(0);
        if (mqBss_23C == 0) {
            mqFn_ABD0();
            mqFn_92D4();
            if (HuMCSelWinCheck()) {
                mqFn_1FC0(4);
            }
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == 1) {
            mqBss_230 = 1;
            mqBss_238 = 1;
            mqFn_868C(1);
            mqBss_1E4->unk14[1] = 0;
            mqFn_888C(1, mqFn_9330());
            break;
        } else if (mqBss_23C == 2) {
            mqBss_230 = 1;
            mqFn_868C(0);
            mqFn_100E0(mode, 1);
            mqFn_92F8();
            mqBss_238 = 0;
            mqBss_1E4->unk14[1] = 1;
            mqFn_888C(1, mqFn_9330());
            break;
        } else if (mqBss_23C == -2) {
            mqFn_9AA0();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -3) {
            mqFn_ADCC();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -4) {
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        }
    }
end:
    if (HuMCSelWinCheck()) {
        mqFn_1F44();
    }
    mqFn_90FC(mqBss_248, mqBss_22C, mqBss_238);
    mqFn_12A6C(0);
    mqFn_E8A4(0);
    if (mqBss_238 != 0) {
        mqFn_A7D8();
    } else if (mqBss_4 == 0) {
        mqFn_1A40();
        mqFn_E8A4(0);
        mqBss_4 = 1;
        if (mode == 0) {
            mqFn_108C8(mqBss_220);
        } else if (mode == 1) {
            mqFn_10B40(mqBss_220);
        } else if (mode == 2) {
            mqFn_10688(mqData_E8[mqBss_220]);
        } else if (mode == 3) {
            mqFn_10688(mqData_E8[mqBss_220]);
        } else if (mode == 4) {
            mqFn_10688(mqData_5C[mqBss_220]);
        } else if (mode == 5) {
            mqFn_10688(mqData_1CC[mqBss_220]);
        } else if (mode == 6) {
            mqFn_10688(mqData_1D4[mqBss_220]);
        }
    }
    HuPrcSleep(100);
    mqFn_1A40();
    HuPrcSleep(30);
    if (mqBss_238 != 0) {
        mqBss_214 = 3;
        do {
            HuPrcVSleep();
        } while (mqBss_1E4->unk54);
    } else {
        mqBss_214 = 4;
        do {
            HuPrcVSleep();
        } while (mqBss_1E4->unk54);
    }
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_CD50(s32 mode)
{
    s32 i;
    HUPROCESS *timeProc;
    HUPROCESS *selProc;

    mqBss_208 = 0;
    mqBss_234 = 0;
    mqBss_250 = mode;
    mqBss_24C = 0;
    mqBss_244 = 0;
    mqBss_240 = 1;
    mqFn_935C();
    mqBss_1E4->unk16[0] = mqBss_248 = mqFn_9134();
    mqFn_EC18(mqBss_204, mqBss_248);
    mqFn_12D78();
    mqFn_E8A4(0);
    mqFn_12A6C(0);
    mqFn_B638();
    do {
        HuPrcVSleep();
    } while (mqBss_208 == 0);
    mqFn_F820(0);
    mqBss_214 = 0;
    HuPrcVSleep();
    mqBss_214 = 1;
    HuPrcSleep(30);
    mqBss_230 = 0;
    mqFn_77FC(1);
    mqFn_12D78();
    mqFn_E8A4(1);
    HuPrcChildCreate(mqFn_12724, 100, 0x1800, 0, mqBss_254);
    timeProc = HuPrcChildCreate(mqFn_F40C, 100, 0x1800, 0, mqBss_254);
    selProc = HuPrcChildCreate(mqFn_E4A8, 100, 0x1800, 0, mqBss_254);
    mqFn_12A6C(1);
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck()) {
            mqFn_1FC0(1);
        }
        mqBss_234 = 1;
        mqBss_23C = mqFn_DF28(mqBss_248, mode);
        mqFn_12A6C(1);
        mqBss_234 = 0;
        mqFn_12D78();
        if (HuMCSelWinCheck()) {
            mqFn_1F44();
        }
        if (mqBss_230 == 2) {
            while (1) {
                HuPrcVSleep();
            }
        }
        mqFn_E8A4(0);
        if (mqBss_23C == 0) {
            if (mqBss_244 == 0) {
                mqFn_12D78();
                mqFn_E8A4(0);
                mqFn_1A40();
                mqBss_214 = 2;
                mqFn_77FC(3);
                mqFn_AFDC();
                HuPrcVSleep();
                while (1) {
                    HuPrcVSleep();
                    if (mqBss_24C != 0) {
                        mqFn_77FC(2);
                        mqBss_244 = 1;
                        mqBss_240 = 0;
                        mqBss_230 = 0;
                        mqFn_12D78();
                        mqFn_E8A4(1);
                        mqFn_F820(2);
                        break;
                    }
                    mqFn_1A40();
                }
                mqFn_A0C4(mqBss_248);
                mqFn_E8A4(1);
            } else {
                mqFn_ABD0();
                mqFn_92D4();
                mqFn_A0C4(mqBss_248);
                mqFn_E8A4(1);
            }
        } else if (mqBss_23C == 1) {
            mqBss_230 = 1;
            mqBss_240 = 0;
            if (mqBss_24C == 0) {
                mqFn_77FC(4);
            }
            mqBss_238 = 1;
            mqFn_888C(1, mqFn_9330());
            mqBss_1E4->unk14[0] = 0;
            mqFn_1224C(mqBss_238, mqBss_1E4->unk16[0]);
            goto end;
        } else if (mqBss_23C == 2) {
            mqFn_888C(0, mqFn_9330());
            mqBss_230 = 1;
            mqBss_240 = 0;
            mqBss_238 = 0;
            mqBss_1E4->unk14[0] = 1;
            if (mqBss_24C == 0) {
                mqFn_77FC(4);
            }
            mqFn_1224C(mqBss_238, mqBss_1E4->unk16[0]);
            mqFn_92D4();
            break;
        } else if (mqBss_23C == -2) {
            mqFn_9AA0();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -3) {
            mqFn_ADCC();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -4) {
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        }
    }
    mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
    mqBss_240 = 0;
    if (HuMCSelWinCheck()) {
        mqFn_1FC0(3);
    }
    HuPrcVSleep();
    mqFn_12C7C();
    mqFn_E8A4(2);
    mqFn_12A80(mqBss_248);
    mqFn_1A40();
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    mqFn_F820(2);
    mqBss_230 = 0;
    HuPrcKill(timeProc);
    mqFn_9EC8();
    while (1) {
        HuPrcVSleep();
        if (mqBss_230 == 2) {
            mqFn_9CCC();
            mqFn_92F8();
            mqBss_238 = 0;
            mqBss_1E4->unk14[1] = 2;
            goto end;
        }
        for (i = 0; i < GW_PLAYER_MAX; i++) {
            if (mqFn_9148(i) && i != mqFn_9134() && (HuPadBtnDown[i] & PAD_BUTTON_A)) {
                HuAudFXPlay(0x4F7);
                mqBss_1E4->unk16[1] = mqBss_248 = i;
                mqBss_230 = 1;
                mqFn_12D78();
                mqFn_E8A4(1);
                mqFn_12A80(mqFn_9134());
                mqFn_12B68(mqBss_248);
                mqFn_18D4();
                mqFn_A0C4(mqBss_248);
                mqFn_EC18(mqBss_204, mqBss_248);
                goto answer;
            }
        }
    }
answer:
    if (HuMCSelWinCheck()) {
        mqFn_1FC0(4);
    }
    while (1) {
        mqBss_234 = 1;
        mqBss_23C = mqFn_DF28(i, mode);
        mqFn_12A6C(1);
        mqBss_234 = 0;
        mqFn_12D78();
        if (HuMCSelWinCheck()) {
            mqFn_1F44();
        }
        mqFn_E8A4(0);
        if (mqBss_23C == 0) {
            mqFn_ABD0();
            mqFn_92D4();
            if (HuMCSelWinCheck()) {
                mqFn_1FC0(4);
            }
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == 1) {
            mqBss_230 = 1;
            mqBss_238 = 1;
            mqBss_1E4->unk14[1] = 0;
            mqFn_1224C(mqBss_238, mqBss_1E4->unk16[1]);
            break;
        } else if (mqBss_23C == 2) {
            mqBss_230 = 1;
            mqBss_238 = 0;
            mqBss_1E4->unk14[1] = 1;
            mqFn_1224C(mqBss_238, mqBss_1E4->unk16[1]);
            break;
        } else if (mqBss_23C == -2) {
            mqFn_9AA0();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -3) {
            mqFn_ADCC();
            mqFn_92D4();
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        } else if (mqBss_23C == -4) {
            mqFn_A0C4(mqBss_248);
            mqFn_E8A4(1);
        }
    }
end:
    if (HuMCSelWinCheck()) {
        mqFn_1F44();
    }
    mqFn_90FC(mqBss_248, mqBss_22C, mqBss_238);
    mqFn_12A6C(0);
    mqFn_1A40();
    mqFn_E8A4(0);
    if (mqBss_238 != 0) {
        mqBss_214 = 3;
    } else {
        mqFn_92D4();
        mqBss_214 = 4;
    }
    while (1) {
        HuPrcVSleep();
    }
}

s32 mqFn_DF28(s32 playerNo, s32 mode)
{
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
    HuMCListenerMQCreate(mqBss_218, NULL, playerNo);
    HuMCListenerMQWait();
    if (mqBss_230 == 2) {
        return -1;
    }
    mqBss_8 = HuMCCurResponseGet();
    if (mqBss_8->result == HUMC_RESPONSE_READY) {
        mqBss_21C = mqBss_8->val;
    } else if (mqBss_8->result == HUMC_RESPONSE_DROPPED) {
        return -2;
    } else if (mqBss_8->result == HUMC_RESPONSE_ABNORMCOND) {
        return -2;
    } else if (mqBss_8->result == HUMC_RESPONSE_OVERLOAD) {
        return -3;
    } else {
        return -2;
    }
    if (HuMCRetypeResponseCheck()) {
        mqFn_12A6C(0);
        mqFn_E8A4(1);
        HuPrcVSleep();
        mqFn_E8A4(1);
        mqFn_10DFC(mqBss_254);
        no = HuMCRetypeResponse(mesNum);
        if (no == -1) {
            mqFn_E8A4(0);
            mqFn_10DBC();
            mqFn_12A6C(1);
            return -4;
        }
        mqBss_21C = no;
        mqFn_12A6C(1);
        mqFn_E8A4(0);
    }
    if (HuMCSelWinCheck()) {
        mqBss_21C--;
    }
    if (mqBss_21C == 0) {
        return 0;
    }
    if (mode == 0) {
        if (HuMCSelWinCheck()) {
            result = mqFn_E370(mqBss_21C + mqBss_20C, mqBss_220);
        } else {
            result = mqFn_E370(mqBss_21C, mqBss_220);
        }
    } else if (mode == 1) {
        if (HuMCSelWinCheck()) {
            result = mqFn_E370(mqBss_21C + mqBss_20C, mqBss_220);
        } else {
            result = mqFn_E370(mqBss_21C, mqBss_220);
        }
    } else if (mode == 2) {
        result = mqFn_E370(mqBss_21C - 1, mqBss_220);
    } else if (mode == 3) {
        result = mqFn_E370(mqBss_21C - 1, mqBss_220);
    } else if (mode == 4) {
        result = mqFn_E370(mqBss_21C - 1, mqBss_220);
    } else if (mode == 5) {
        result = mqFn_E370(mqBss_21C - 1, mqBss_220);
    } else if (mode == 6) {
        result = mqFn_E370(mqBss_21C - 1, mqBss_220);
    }
    return result;
}

s32 mqFn_E370(s32 answer, s32 correct)
{
    if (answer == correct) {
        return 1;
    } else {
        return 2;
    }
}

void mqFn_E388(void)
{
    float time;
    float base;
    float rot;
    BOOL backF;
    HUSPR_GROUPID grpId = mqBss_17E;

    time = 0.0f;
    backF = FALSE;
    base = 0.0f;
    while (1) {
        HuPrcVSleep();
        rot = 10.0 * HuSin(time);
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

void mqFn_E4A8(void)
{
    BOOL selF = FALSE;

    while (1) {
        HuPrcVSleep();
        if (mqBss_230 == 2) {
            mqFn_E8A4(0);
            continue;
        }
        if (mqBss_234 == 0) {
            continue;
        }
        if (HuMCSelWinCheck()) {
            if (HuMCSelModeGet() == HUMC_SEL_MODE_RESPONSE) {
                if (!selF) {
                    mqFn_12A6C(0);
                    mqFn_EB68();
                    mqFn_F820(1);
                    mqFn_1FC0(2);
                    mqFn_E8A4(3);
                    if (mqBss_230 != 2) {
                        mqBss_230 = 1;
                    }
                    mqFn_18D4();
                    selF = TRUE;
                }
            } else {
                mqFn_EBC8();
                selF = FALSE;
            }
            continue;
        }
        if (HuMCButtonGet()) {
            mqFn_12A6C(0);
            mqFn_EB68();
            mqFn_E8A4(3);
            mqFn_18D4();
            mqFn_F820(1);
            if (mqBss_230 != 2) {
                mqBss_230 = 1;
            }
        } else {
            mqFn_EBC8();
        }
        if (HuMCButtonGet()) {
            if (!selF) {
                mqFn_12A6C(0);
                mqFn_EB68();
                selF = TRUE;
            }
        } else {
            selF = FALSE;
        }
    }
}

void mqFn_E8A4(s32 mode)
{
    if (mode == 0) {
        if (mqData_1F8 != mode) {
            mqData_1F8 = mode;
            HuSprAttrReset(mqBss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(mqBss_2D8[0], 0, 1);
            HuSprBankSet(mqBss_2D8[0], 1, 1);
            mqFn_EB18();
            HuSprScaleSet(mqBss_2D8[0], 1, 1.0f, 1.0f);
            mqFn_EBC8();
        }
    } else if (mode == 1) {
        if (mqData_1F8 != mode) {
            mqData_1F8 = mode;
            HuSprAttrSet(mqBss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(mqBss_2D8[0], 0, 0);
            HuSprBankSet(mqBss_2D8[0], 1, 0);
            mqFn_EAB8();
        }
    } else if (mode == 2) {
        if (mqData_1F8 != mode) {
            mqData_1F8 = mode;
            HuSprAttrReset(mqBss_2D8[0], 2, HUSPR_ATTR_DISPOFF);
            HuSprBankSet(mqBss_2D8[0], 0, 1);
            HuSprBankSet(mqBss_2D8[0], 1, 1);
        }
    } else if (mode == 3) {
        if (mqData_1F8 != mode) {
            mqData_1F8 = mode;
            mqFn_EB18();
            HuSprScaleSet(mqBss_2D8[0], 1, 1.0f, 1.0f);
        }
    }
}

void mqFn_EAB8(void)
{
    if (!mqBss_10) {
        mqBss_10 = HuPrcChildCreate(mqFn_87B8, 100, 0x2000, 0, mqBss_254);
    }
}

void mqFn_EB18(void)
{
    if (mqBss_10) {
        HuPrcKill(mqBss_10);
        mqBss_10 = NULL;
    }
}

void mqFn_EB68(void)
{
    if (!mqBss_0) {
        mqBss_0 = HuPrcChildCreate(mqFn_8464, 100, 0x2000, 0, mqBss_254);
    }
}

void mqFn_EBC8(void)
{
    if (mqBss_0) {
        HuPrcKill(mqBss_0);
        mqBss_0 = NULL;
    }
}

void mqFn_EC18(s32 mode, s32 playerNo)
{
    if (mode == 0 || mode == 1) {
        mqFn_ED58(playerNo, mode);
    } else if (mode == 2) {
        mqBss_210 = (s16)HuMCSelWinItemSet(0x210000, 11, playerNo);
    } else if (mode == 3) {
        mqBss_210 = (s16)HuMCSelWinItemSet(0x210000, 11, playerNo);
    } else if (mode == 4) {
        mqBss_210 = (s16)HuMCSelWinItemSet(0x21000B, 7, playerNo);
    } else if (mode == 5) {
        mqBss_210 = (s16)HuMCSelWinItemSet(0x210036, 3, playerNo);
    } else if (mode == 6) {
        mqBss_210 = (s16)HuMCSelWinItemSet(0x490076, 9, playerNo);
    }
    HuMCSessionSet(playerNo);
}

void mqFn_ED58(s32 playerNo, s32 mode)
{
    u32 mesNum;

    if (mode == 0) {
        if (mqBss_220 <= 10) {
            mesNum = 0x210051;
            mqBss_20C = 0;
        } else {
            mesNum = 0x21005C;
            mqBss_20C = 10;
        }
    } else {
        if (mqBss_220 <= 10) {
            mesNum = 0x210067;
            mqBss_20C = 0;
        } else {
            mesNum = 0x210072;
            mqBss_20C = 10;
        }
    }
    mqBss_210 = (s16)HuMCSelWinItemSet(mesNum, 11, playerNo);
}

/* time over */
void mqFn_EE48(void)
{
    do {
        HuPrcVSleep();
    } while (mqBss_230 != 2);
    mqFn_F820(1);
    mqFn_77FC(0);
    HuMCListenerMQKill();
    mqFn_9CCC();
    mqFn_92D4();
    mqBss_238 = 0;
    mqBss_1E4->unk14[0] = 2;
    mqFn_90FC(mqBss_248, mqBss_22C, mqBss_238);
    mqBss_214 = 4;
    do {
        HuPrcVSleep();
    } while (mqBss_1E4->unk54);
    if (mqBss_4 == 0) {
        mqBss_4 = 1;
        mqFn_1A40();
        if (mqBss_250 == 0) {
            mqFn_108C8(mqBss_220);
        } else if (mqBss_250 == 1) {
            mqFn_10B40(mqBss_220);
        } else if (mqBss_250 == 2) {
            mqFn_10688(mqData_E8[mqBss_220]);
        } else if (mqBss_250 == 3) {
            mqFn_10688(mqData_E8[mqBss_220]);
        } else if (mqBss_250 == 4) {
            mqFn_10688(mqData_5C[mqBss_220]);
        } else if (mqBss_250 == 5) {
            mqFn_10688(mqData_1CC[mqBss_220]);
        } else if (mqBss_250 == 6) {
            mqFn_10688(mqData_1D4[mqBss_220]);
        }
    }
    do {
        HuPrcVSleep();
    } while (mqBss_1E4->unk54);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_F40C(void)
{
    do {
        HuPrcVSleep();
    } while (mqBss_230 != 2);
    mqFn_F820(1);
    mqFn_77FC(0);
    HuMCListenerMQKill();
    mqFn_1A40();
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    mqFn_9CCC();
    mqFn_92D4();
    mqBss_238 = 0;
    mqBss_1E4->unk14[0] = 2;
    mqFn_90FC(mqBss_248, mqBss_22C, mqBss_238);
    mqFn_92D4();
    mqBss_214 = 4;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_F820(s32 mode)
{
    if (mode == 0) {
        if (mqData_1FC[0] != mode) {
            mqData_1FC[0] = mode;
            HuPrcChildCreate(mqFn_F984, 100, 0x1800, 0, mqBss_254);
        }
    } else if (mode == 1) {
        if (mqData_1FC[0] != mode) {
            mqData_1FC[0] = mode;
            HuPrcChildCreate(mqFn_FBFC, 100, 0x1800, 0, mqBss_254);
        }
    } else if (mode == 2) {
        if (mqData_1FC[0] != mode) {
            mqData_1FC[0] = mode;
            HuPrcChildCreate(mqFn_FD0C, 100, 0x1800, 0, mqBss_254);
        }
    } else if (mode == 3) {
        if (mqData_1FC[0] != mode) {
            mqData_1FC[0] = mode;
            HuPrcChildCreate(mqFn_FE04, 100, 0x1800, 0, mqBss_254);
        }
    }
}

void mqFn_F984(void)
{
    float tpLvl;
    float time;
    s32 i;
    float scale;

    HuSprGrpAttrReset(mqBss_16C[0], HUSPR_ATTR_DISPOFF);
    scale = 0.0f;
    time = 0.0f;
    for (i = 0; i < 20; i++) {
        HuPrcVSleep();
        scale = 2.0 - HuSin(time);
        HuSprGrpScaleSet(mqBss_16C[0], scale, scale);
        time += 4.5f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprGrpScaleSet(mqBss_16C[0], 1.0f, 1.0f);
    HuSprBankSet(mqBss_174, 0, 1);
    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprAttrReset(mqBss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_174, 0, HUSPR_ATTR_DISPOFF);
    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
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

void mqFn_FBFC(void)
{
    float tpLvl;
    float time;
    s32 i;

    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = 0.5 * HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time += 9.0f;
        if (time <= 0.0f) {
            break;
        }
    }
    HuSprAttrSet(mqBss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(mqBss_174, 0, HUSPR_ATTR_DISPOFF);
    HuSprBankSet(mqBss_174, 0, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_FD0C(void)
{
    float tpLvl;
    float time;
    s32 i;

    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = 0.5 * HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprAttrReset(mqBss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_174, 0, HUSPR_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_FE04(void)
{
    float tpLvl;
    float time;
    s32 i;

    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprBankSet(mqBss_174, 0, 1);
    time = 90.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
    HuSprBankSet(mqBss_174, 0, 0);
    time = 90.0f;
    for (i = 0; i < 3; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
        time -= 30.0f;
        if (time <= 0.0f) {
            break;
        }
    }
    HuSprAttrReset(mqBss_176, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(mqBss_174, 0, HUSPR_ATTR_DISPOFF);
    HuSprSpeedSet(mqBss_176, 0, 3.0f);
    time = 0.0f;
    for (i = 0; i < 10; i++) {
        HuPrcVSleep();
        tpLvl = HuSin(time);
        HuSprTPLvlSet(mqBss_172, 0, tpLvl);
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

void mqFn_100E0(s32 mode, s32 lastF)
{
    u32 mesNum;
    s32 no;

    if (HuMCSelWinCheck()) {
        if (mode == 0 || mode == 1) {
            no = mqBss_21C + (no = mqBss_20C - 1);
        } else {
            no = mqBss_21C - 1;
        }
    } else {
        no = mqBss_21C - 1;
    }
    switch (mode) {
        case 0:
            mesNum = no + 0x210022;
            break;
        case 1:
            mesNum = no + 0x21003A;
            break;
        case 2:
            mesNum = mqData_E8[no];
            break;
        case 3:
            mesNum = mqData_E8[no];
            break;
        case 4:
            mesNum = mqData_5C[no];
            break;
        case 5:
            mesNum = mqData_1CC[no];
            break;
        case 6:
            mesNum = mqData_1D4[no];
            break;
    }
    if (lastF == 0) {
        mqFn_9620(mesNum);
    } else {
        mqFn_9860(mesNum);
    }
}

void mqFn_10688(u32 mesNum)
{
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mesNum, 0);
        mqFn_1BAC(0x1C001D, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mesNum, 0);
        mqFn_1BAC(0x1C0055, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_108C8(s32 no)
{
    if (no == 0) {
    }
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_12C[no - 1], 0);
        mqFn_1BAC(0x1C001D, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_12C[no - 1], 0);
        mqFn_1BAC(0x1C0055, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_10B40(s32 no)
{
    if (no == 0) {
    }
    if (mqBss_1E4->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_17C[no - 1], 0);
        mqFn_1BAC(0x1C001D, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_17C[no - 1], 0);
        mqFn_1BAC(0x1C0055, 1, 3);
    }
    mqFn_1DF0();
}

void mqFn_10DB8(void)
{
}

void mqFn_10DBC(void)
{
    HuPrcChildCreate(mqFn_10E84, 100, 0x1800, 0, mqBss_254);
}

void mqFn_10DFC(HUPROCESS *parent)
{
    if (mqData_208 != HUWIN_NONE) {
        HuPrcChildCreate(mqFn_10E4C, 100, 0x1800, 0, parent);
    }
}

void mqFn_10E4C(void)
{
    HuWinKill(mqData_208);
    mqData_208 = HUWIN_NONE;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_10E84(void)
{
    HuVec2f size;

    HuWinMesMaxSizeGet(1, &size, 0x1C003A);
    if (mqData_208 != HUWIN_NONE) {
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
    mqData_208 = HuWinExCreateFrame(-10000.0f, 200.0f, size.x, size.y, -1, 0);
    HuWinExOpen(mqData_208);
    HuWinMesSpeedSet(mqData_208, 0);
    HuWinAttrSet(mqData_208, 0x800);
    HuWinMesSet(mqData_208, 0x1C003A);
    HuWinMesWait(mqData_208);
    HuPrcSleep(180);
    if (mqData_208 != HUWIN_NONE) {
        HuWinExClose(mqData_208);
        HuWinKill(mqData_208);
        mqData_208 = HUWIN_NONE;
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void mqFn_10FD0(void)
{
    mqBss_230 = 1;
    mqBss_22C = mqData_48[mqFn_90D4()];
    if (mqFn_9330() == 2) {
        mqBss_22C = mqData_48[mqFn_90D4() + 1];
    } else if (mqFn_9330() == 5) {
        mqBss_22C = mqData_48[mqFn_90D4() - 1];
    } else {
        mqBss_22C = mqData_48[mqFn_90D4()];
    }
    if (mqFn_9330() == 4) {
        mqBss_228 = 900 / mqBss_22C;
    } else {
        mqBss_228 = 1800 / mqBss_22C;
    }
    mqBss_224 = 0;
    mqFn_11278(mqBss_22C);
}

s32 mqFn_11198(void)
{
    if (mqBss_230 == 0) {
        mqBss_224++;
        if (mqBss_224 >= mqBss_228) {
            HuAudFXPlay(0x4F5);
            mqBss_22C--;
            mqBss_224 = 0;
            mqFn_11278(mqBss_22C);
            if (mqBss_22C <= 0) {
                mqBss_230 = 2;
            }
        }
    }
    return mqBss_230;
}

void mqFn_11278(s32 time)
{
    s32 ten;
    s32 one;

    if (time >= 0) {
        ten = time / 10;
        one = time - ten * 10;
        HuSprBankSet(mqBss_16C[0], 0, ten);
        HuSprBankSet(mqBss_16C[0], 1, one);
    }
}

s32 mqFn_11308(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

BOOL mqFn_11344(s32 per)
{
    s32 value = frandmod(100);

    if (per == 0) {
        return FALSE;
    }
    if (value < per) {
        return TRUE;
    }
    return FALSE;
}

void mqFn_113A4(s32 charNo, s32 itemNo)
{
    s32 type = frandmod(3);
    s32 mode = mqBss_214;

    mqFn_12120();
    mqBss_214 = 5;
    mqFn_9344();
    do {
        HuPrcVSleep();
    } while (mqBss_1E4->unk54);
    mqBss_214 = mode;
    HuPrcSleep(60);
    mqFn_1CD0(3);
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        mqFn_1E64(3, mqData_1D4[itemNo], 0);
        mqFn_1E64(3, mqData_A0[charNo], 1);
        mqFn_1BAC(0x1E003F, 1, 3);
        mqFn_1DF0();
    } else if (type == 1) {
        mqFn_1E64(3, mqData_1D4[itemNo], 0);
        mqFn_1BAC(0x1E0040, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1BAC(0x1E0041, 1, 3);
        mqFn_1DF0();
    } else {
        mqFn_1BAC(0x1E0042, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1E64(3, mqData_A0[charNo], 0);
        mqFn_1BAC(0x1E0043, 1, 3);
        mqFn_1DF0();
    }
}

void mqFn_117FC(s32 charNo, s32 itemNo)
{
    s32 type = frandmod(4);

    if (type != 0) {
        s32 mode = mqBss_214;

        mqFn_12120();
        mqBss_214 = 5;
        mqFn_9344();
        do {
            HuPrcVSleep();
        } while (mqBss_1E4->unk54);
        mqBss_214 = mode;
        HuPrcSleep(60);
    }
    mqFn_1CD0(3);
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        mqFn_1E64(3, mqData_1D4[itemNo], 0);
        mqFn_1BAC(0x1E0044, 1, 3);
    } else if (type == 1) {
        mqFn_1E64(3, mqData_A0[charNo], 0);
        mqFn_1BAC(0x1E0045, 1, 3);
    } else if (type == 2) {
        mqFn_1BAC(0x1E0046, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1BAC(0x1E0047, 1, 3);
        mqFn_1DF0();
    } else {
        mqFn_1E64(3, mqData_1D4[itemNo], 0);
        mqFn_1BAC(0x1E0048, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1BAC(0x1E0049, 1, 3);
        mqFn_1DF0();
    }
    mqFn_1DF0();
}

void mqFn_11C68(s32 charNo, s32 itemNo)
{
    s32 type = frandmod(2);

    if (type != 0) {
        s32 mode = mqBss_214;

        mqFn_12120();
        mqBss_214 = 5;
        mqFn_9344();
        do {
            HuPrcVSleep();
        } while (mqBss_1E4->unk54);
        mqBss_214 = mode;
        HuPrcSleep(60);
    }
    mqFn_1CD0(3);
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        mqFn_1E64(3, mqData_1D4[itemNo], 0);
        mqFn_1E64(3, mqData_A0[charNo], 1);
        mqFn_1BAC(0x1E004A, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1BAC(0x1E004B, 1, 3);
        mqFn_1DF0();
    } else {
        mqFn_1BAC(0x1E004C, 1, 3);
        mqFn_1DF0();
        mqFn_92D4();
        mqFn_1BAC(0x1E004D, 1, 3);
        mqFn_92D4();
    }
}

void mqFn_11FB0(s32 itemNo)
{
    mqFn_1CD0(3);
    mqFn_129C8(1, 16.0f, HU3D_MOTATTR_LOOP);
    mqFn_1E64(3, mqData_1D4[itemNo], 0);
    mqFn_1BAC(0x1E004F, 1, 3);
    mqFn_1DF0();
}

void mqFn_12120(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1E003E, 1, 3);
    mqFn_1DF0();
}

s32 mqFn_12238(void)
{
    return mqBss_21C - 1;
}

void mqFn_1224C(s32 correctF, s32 playerNo)
{
    mqFn_1A40();
    HuPrcSleep(30);
    if (correctF) {
        mqFn_113A4(mqBss_1E4->charNo[playerNo], mqBss_21C - 1);
        mqFn_868C(1);
        HuAudFXPlay(0x3CB);
        mqFn_129C8(3, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_92D4();
    } else {
        if (mqFn_12850(mqBss_21C - 1)) {
            s32 no = mqFn_12800(mqBss_21C - 1);

            if (mqBss_258[no].unk4 != 0) {
                mqFn_11C68(mqBss_1E4->charNo[playerNo], mqBss_21C - 1);
            } else {
                mqFn_117FC(mqBss_1E4->charNo[playerNo], mqBss_21C - 1);
            }
        } else {
            mqFn_11FB0(mqBss_21C - 1);
        }
        mqFn_868C(0);
        mqFn_129C8(6, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_92D4();
    }
}

/* the steps of the host's walk */
void mqFn_12724(void)
{
    float time;
    HU3D_MOTIONID motId;

    while (1) {
        HuPrcVSleep();
        time = Hu3DMotionTimeGet(mqBss_82);
        motId = Hu3DMotionIDGet(mqBss_82);
        if (motId == mqBss_74[6]) {
            if (20.0f == time || 55.0f == time) {
                HuAudFXPlay(0x3C9);
            }
        } else if (motId == mqBss_74[2]) {
            if (10.0f == time || 60.0f == time) {
                HuAudFXPlay(0x3C9);
            }
        }
    }
}

s32 mqFn_12800(s32 itemNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == mqBss_258[i].unk0) {
            return i;
        }
    }
    return -1;
}

BOOL mqFn_12850(s32 itemNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == mqBss_258[i].unk0 && mqBss_258[i].unkC == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

void mqFn_128BC(void)
{
    s32 i;

    mqBss_82 = Hu3DModelCreateData(0xA40079);
    for (i = 0; i < 7; i++) {
        mqBss_74[i] = Hu3DJointMotionData(mqBss_82, mqData_0[i]);
    }
    Hu3DModelAttrSet(mqBss_82, HU3D_MOTATTR_LOOP);
    mqFn_129C8(0, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(mqBss_82, 0.0f, 0.0f, -410.0f);
}

void mqFn_129C8(s32 no, float time, u32 attr)
{
    HU3D_MOTIONID motId = Hu3DMotionIDGet(mqBss_82);

    if (motId != mqBss_74[no]) {
        Hu3DMotionShiftSet(mqBss_82, mqBss_74[no], 0.0f, time, attr);
    }
}

void mqFn_12A6C(s32 flag)
{
    mqBss_1E4->pauseEnableF = flag;
}

void mqFn_12A80(s32 playerNo)
{
    float scale;
    float time;
    s16 memberNo = playerNo + 4;

    time = 90.0f;
    while (1) {
        HuPrcVSleep();
        scale = HuSin(time);
        HuSprScaleSet(mqBss_2D8[0], memberNo, scale, scale);
        time += 9.0f;
        if (time >= 180.0f) {
            break;
        }
    }
    HuSprAttrSet(mqBss_2D8[0], memberNo, HUSPR_ATTR_DISPOFF);
}

void mqFn_12B68(s32 playerNo)
{
    float scale;
    float time;
    s16 memberNo = playerNo + 4;

    time = 0.0f;
    HuSprScaleSet(mqBss_2D8[0], memberNo, 0.0f, 0.0f);
    HuSprAttrReset(mqBss_2D8[0], memberNo, HUSPR_ATTR_DISPOFF);
    while (1) {
        HuPrcVSleep();
        scale = HuSin(time);
        HuSprScaleSet(mqBss_2D8[0], memberNo, scale, scale);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
}

void mqFn_12C7C(void)
{
    float scale;
    float time;

    time = 0.0f;
    HuSprScaleSet(mqBss_2D8[0], 3, 0.0f, 0.0f);
    HuSprAttrReset(mqBss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
    while (1) {
        HuPrcVSleep();
        scale = HuSin(time);
        HuSprScaleSet(mqBss_2D8[0], 3, scale, scale);
        time += 9.0f;
        if (time >= 90.0f) {
            break;
        }
    }
}

void mqFn_12D78(void)
{
    float scale;
    float time;

    time = 90.0f;
    while (1) {
        HuPrcVSleep();
        scale = HuSin(time);
        HuSprScaleSet(mqBss_2D8[0], 3, scale, scale);
        time += 9.0f;
        if (time >= 180.0f) {
            break;
        }
    }
    HuSprAttrSet(mqBss_2D8[0], 3, HUSPR_ATTR_DISPOFF);
}

/* Window callback: the voice of a character in a message, panned left or right for some of them */
void mqFn_12E48(HUWINID winId, u32 mess, s16 voiceNo)
{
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
        if (mess == mesNumTbl[i]) {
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
