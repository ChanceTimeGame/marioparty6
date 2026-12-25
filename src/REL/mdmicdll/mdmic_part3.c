/* ObjectSetup stays a call in retail; the cumulative auto-inline budget here would inline it */
#pragma dont_inline on
int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}
#pragma dont_inline reset

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void fn_1_25550(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->centerEnd.x = 0.0f;
    camera->centerEnd.y = 65.0f;
    camera->centerEnd.z = -800.0f;
    camera->rotEnd.x = -7.25f;
    camera->rotEnd.y = 0.0f;
    camera->rotEnd.z = 0.0f;
    camera->zoomEnd = 2150.0f;
    MdMicCameraSmooth(camera, 15.0f);
}

void fn_1_258B4(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->center.y = MdMicLerp(camera->centerEnd.y, 275.0f, camera->time, 60.0f);
    camera->center.z = MdMicLerp(camera->centerEnd.z, -2900.0f, camera->time, 60.0f);
    camera->rot.x = MdMicLerp(camera->rotEnd.x, 0.0f, camera->time, 60.0f);
    camera->time += 1.0f;
}

void fn_1_25ADC(OMOBJ *obj, MDMIC_CAMERA *camera)
{
    camera->time = 0.0f;
    MdMicCameraJump(camera);
    MdMicCameraFuncSet(fn_1_258B4);
}

void fn_1_25B50(void)
{
    s16 i;
    lbl_1_bss_9DC.playerNum = 0;
    lbl_1_bss_9DC.modeNo = lbl_1_bss_2A;
    if (lbl_1_bss_9DC.modeNo == 0) {
        lbl_1_bss_9DC.itemNo = 0;
    } else {
        MdMicPicSetNow(lbl_1_bss_9DC.modeNo);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_9A4[i].state = 0;
            lbl_1_bss_9A4[i].unk2 = 0;
            lbl_1_bss_9A4[i].com = GwPlayer[i].comF;
            lbl_1_bss_9A4[i].comDif = GwPlayer[i].comDif;
            lbl_1_bss_9A4[i].charNo = GwPlayer[i].charNo;
            lbl_1_bss_9A4[i].padNo = GwPlayer[i].padNo;
            if (lbl_1_bss_9A4[i].com == 0) {
                MdMicIconAOnNow(i, lbl_1_bss_9A4[i].padNo);
                lbl_1_bss_9DC.playerNum++;
            } else if (lbl_1_bss_9DC.modeNo == 1) {
                MdMicIconAOnNow(i, 4);
            } else {
                MdMicIconAOnNow(i, lbl_1_bss_9A4[i].comDif + 5);
            }
        }
        for (i = 0; i < 11; i++) {
            MdMicPanelAnimSetAll(i, i);
            MdMicPanelAnimSet(i, 1, i, 1);
            MdMicPanelAnimSet(i, 3, i, 1);
            MdMicPanelAnimSet(i, 0, i, 1);
            MdMicPanelAnimSet(i, 2, i, 1);
        }
        for (i = 0; i < 4; i++) {
            MdMicPanelPosSet((s16)lbl_1_bss_9A4[i].charNo, &lbl_1_data_8BC[i + 25], 1.25f);
        }
    }
}

s32 fn_1_262E8(void)
{
    HuPrcSleep(5);
    if (lbl_1_bss_28 == 1) {
        fn_1_25B50();
    }
    lbl_1_data_0 = HuAudSStreamPlay(5);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    return 1;
}

s16 fn_1_26364(void)
{
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0020, 1);
    return MdMicMainWinChoiceGet(2);
}

s16 fn_1_2666C(void)
{
    s16 result = 0;
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0000, 1);
    MdMicMainWinWait();
    while (1) {
        HuPrcVSleep();
        MdMicMainWinMesSet(3, 0x1B0023, 1);
        result = MdMicMainWinChoiceGet(0);
        if (result == -1) {
            if (!fn_1_26364()) {
                result = -1;
                break;
            }
        } else {
            if (result == 0) {
                MdMicMainWinMesSet(3, 0x1B0024, 1);
                MdMicMainWinWait();
            }
            result = 1;
            break;
        }
    }
    MdMicTitleFadeOutStart();
    return result;
}

s32 fn_1_27158(void) /* returns nothing; the callers ignore the result */
{
    HuVecF pos;
    Hu3DModelPosGet(lbl_1_bss_C->mdlId[0], &pos);
    if (pos.x > -200.0f) {
        MdMicHostWalkSet();
        MdMicMainWinClose();
        HuPrcSleep(60);
    }
}

s32 fn_1_272D4(void)
{
    fn_1_27158();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B0001, 1);
    MdMicMainWinWait();
    return 1;
}

s16 fn_1_276E0() /* callers pass an argument it never reads */
{
    MDMIC_PLAYER *player;
    s16 i;
    s16 num;
    s16 result = 0;
    MdMicPanelFuncStart(MdMicPlayerNumSelOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicPlayerNumSelStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_bss_9DC.modeNo == 2) {
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.playerNum + 0xD0009, 0);
        } else if (lbl_1_bss_9DC.playerNum <= 1) {
            MdMicMainWinMesSet(3, 0x1B0021, 0);
        } else {
            MdMicMainWinInsertMesSet(3, 0x1B000D - (lbl_1_bss_9DC.playerNum - 1), 0);
            MdMicMainWinMesSet(3, 0x1B0005, 0);
        }
        while (1) {
            HuPrcVSleep();
            MdMicHelpWinMesSet(0x1000A);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicMainWinMesSet(3, lbl_1_bss_9DC.playerNum + 0xD0009, 0);
            } else if (lbl_1_bss_9DC.playerNum <= 1) {
                MdMicMainWinMesSet(3, 0x1B0021, 0);
            } else {
                MdMicMainWinInsertMesSet(3, 0x1B000D - (lbl_1_bss_9DC.playerNum - 1), 0);
                MdMicMainWinMesSet(3, 0x1B0005, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_bss_9DC.modeNo == 0 && lbl_1_bss_9DC.playerNum <= 1) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    num = lbl_1_bss_9DC.playerNum;
                    lbl_1_bss_9A4[0].com = FALSE;
                    num--;
                    for (i = 1, player = &lbl_1_bss_9A4[1]; i < 4; i++, player++) {
                        if (num > 0 && HuPadStatGet(i) == 0) {
                            player->com = FALSE;
                            num--;
                        } else {
                            player->com = TRUE;
                        }
                    }
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicPlayerNumSelEnd);
        if (result == -1) {
            if (fn_1_26364()) {
                continue;
            }
            result = -1;
        }
        break;
    }
    if (result != -1) {
        MdMicPanelFuncStart(MdMicComModelOut);
    }
    return result;
}

s16 fn_1_29184(void)
{
    s16 i;
    s16 num;
    for (i = 0, num = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].state == 1) {
            num++;
        }
    }
    if (lbl_1_bss_9DC.playerNum <= num) {
        return 0;
    } else if (lbl_1_bss_9A4[0].state == 0) {
        return 1;
    } else {
        return -1;
    }
}

s16 fn_1_29224(s16 resetF)
{
    s16 result = 0;
    if (resetF) {
        MdMicPanelFuncStart(MdMicCharSelReset);
    }
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0xD000E, 0);
        MdMicPanelFuncStart(MdMicCharSelInit);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinMesSet(3, 0xD000E, 0);
            result = fn_1_29184();
            if (MdMicPanelTimeCheck()) {
                if (result == 0) {
                    result = 0;
                    break;
                } else if (result == 1 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_29E70(s16 *comNo, s16 *firstComNo, s16 *lastNo)
{
    s16 i;
    s16 num = 0;
    *comNo = 0;
    *firstComNo = 0;
    *lastNo = 3;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE) {
            *firstComNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 2) {
            break;
        }
    }
    *comNo = i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 2) {
            num++;
        }
    }
    return num;
}

s16 fn_1_29FA4() /* called with 0, which it never reads */
{
    s16 result = 0;
    s16 comNo = 0;
    s16 firstComNo = 0;
    s16 lastNo = 0;
    s16 num = 0;
    num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        if (lbl_1_bss_9A4[comNo].state == 0) {
            MdMicMainWinInsertMesSet(3, 0xD0013 - (num - 1), 0);
            MdMicMainWinMesSet(3, 0xD000F, 0);
        } else {
            MdMicMainWinMesSet(3, 0xD0014, 0);
        }
        MdMicPanelFuncStart(MdMicComSelInit);
        while (1) {
            HuPrcVSleep();
            if (lbl_1_bss_9A4[comNo].state == 0) {
                MdMicMainWinInsertMesSet(3, 0xD0013 - (num - 1), 0);
                MdMicMainWinMesSet(3, 0xD000F, 0);
            } else {
                MdMicMainWinMesSet(3, 0xD0014, 0);
            }
            if (MdMicPanelTimeCheck()) {
                num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
                if (comNo > lastNo) {
                    result = 0;
                    break;
                } else if (firstComNo == comNo && lbl_1_bss_9A4[comNo].state == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicComSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_2B590(s16 hideF)
{
    s16 result = 0;
    s16 resetF = 0;
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    switch (lbl_1_bss_9DC.playerNum) {
        case 0:
            result = fn_1_29FA4(0);
            break;
        case 4:
            result = fn_1_29224(0);
            break;
        default:
            while (1) {
                HuPrcVSleep();
                result = fn_1_29224(resetF);
                if (result != 0) {
                    break;
                }
                result = fn_1_29FA4(0);
                if (result != 1) {
                    break;
                }
                resetF = 1;
            }
            break;
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicPlayerMoveIn);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2B844(s16 hideF)
{
    s16 result = 0;
    s16 resetF = 0;
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    result = fn_1_29224(0);
    if (result == 0) {
        MdMicPanelFuncStart(MdMicHumanMoveIn);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2BA88(s16 *comNo, s16 *firstComNo, s16 *lastNo)
{
    s16 i;
    s16 num = 0;
    *comNo = 0;
    *firstComNo = 0;
    *lastNo = 3;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE) {
            *firstComNo = i;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 1) {
            break;
        }
    }
    *comNo = i;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_9A4[i].com == TRUE && lbl_1_bss_9A4[i].state != 1) {
            num++;
        }
    }
    return num;
}

s16 fn_1_2BBBC() /* called with 0, which it never reads */
{
    s16 result = 0;
    s16 comNo = 0;
    s16 firstComNo = 0;
    s16 lastNo = 0;
    s16 num = 0;
    num = fn_1_29E70(&comNo, &firstComNo, &lastNo);
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        MdMicHostReactSet();
        MdMicMainWinInsertMesSet(3, 0x1B000D - (num - 1), 0);
        MdMicMainWinMesSet(3, 0x1B0009, 0);
        MdMicPanelFuncStart(MdMicComCharSelInit);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinInsertMesSet(3, 0x1B000D - (num - 1), 0);
            MdMicMainWinMesSet(3, 0x1B0009, 0);
            if (MdMicPanelTimeCheck()) {
                num = fn_1_2BA88(&comNo, &firstComNo, &lastNo);
                if (comNo > lastNo) {
                    result = 0;
                    break;
                }
                if (firstComNo == comNo && lbl_1_bss_9A4[comNo].state == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                }
                if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicComCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_2CD28(s16 hideF)
{
    MDMIC_PLAYER *player;
    s16 i;
    s16 num;
    s16 result = 0;
    s16 resetF = 0;
    lbl_1_bss_9DC.playerNum = 1;
    num = lbl_1_bss_9DC.playerNum;
    lbl_1_bss_9A4[0].com = FALSE;
    num--;
    for (i = 1, player = &lbl_1_bss_9A4[1]; i < 4; i++, player++) {
        if (num > 0 && HuPadStatGet(i) == 0) {
            player->com = FALSE;
            num--;
        } else {
            player->com = TRUE;
        }
    }
    if (hideF) {
        MdMicPanelFuncStart(MdMicPlayerHide);
    }
    MdMicPanelFuncStart(MdMicCharSelOpen);
    switch (lbl_1_bss_9DC.playerNum) {
        case 0:
            result = fn_1_2BBBC(0);
            break;
        case 4:
            result = fn_1_29224(0);
            break;
        default:
            while (1) {
                HuPrcVSleep();
                result = fn_1_29224(resetF);
                if (result != 0) {
                    break;
                }
                result = fn_1_2BBBC(0);
                if (result != 1) {
                    break;
                }
                resetF = 1;
            }
            break;
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicPlayerMoveInDesc);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicCharAllHide);
    }
    return result;
}

s16 fn_1_2D06C(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicPicClose);
    }
    MdMicPanelFuncStart(MdMicBoardAppear);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicBoardSelStart);
        MdMicHelpWinMesSet(0x1000A);
        MdMicMainWinMesSet(3, lbl_1_bss_9DC.modeNo + 0x1B0002, 0);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.modeNo + 0x1B0002, 0);
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicBoardRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicBoardDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicMdlSpinHide);
    }
    return result;
}

s16 fn_1_2DD78(s16 backF)
{
    s16 result = 0;
    if (backF == 0) {
        MdMicPanelFuncStart(MdMicHandicapOpen);
    } else {
        MdMicPanelFuncStart(MdMicHandicapMoveIn);
    }
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicHandicapSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        MdMicMainWinInsertMesSet(3, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo, 0);
        MdMicMainWinMesSet(3, 0xD0022, 0);
        while (1) {
            HuPrcVSleep();
            MdMicMainWinInsertMesSet(3, lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo, 0);
            MdMicMainWinMesSet(3, 0xD0022, 0);
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicHandicapSelectEnd);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicHandicapMoveOut);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicHandicapClose);
    }
    return result;
}

s16 fn_1_2EE38(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicItemMoveIn);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001F, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicPanelOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicPanelOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicItemMoveOut);
            result = 2;
        }
    }
    return result;
}

s16 fn_1_2F9A4(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicStepEndA);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001D, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicPlayerOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicPlayerOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicStepEndB);
            result = 2;
        }
    }
    return result;
}

s16 fn_1_30510(void)
{
    s16 result = 0;
    MdMicPanelFuncStart(MdMicStepEndC);
    HuPrcVSleep();
    MdMicHostReactSet();
    MdMicMainWinMesSet(3, 0x1B001B, 1);
    if ((result = MdMicMainWinChoiceGet(2)) == 0) {
        MdMicMainWinMesSet(3, 0x1B001E, 1);
        HuPrcSleep(60);
        MdMicHostItemThrowSet();
        HuPrcSleep(60);
        MdMicMainWinClose();
        MdMicPanelFuncStart(MdMicTimePanelOut);
        result = 0;
    } else {
        MdMicHostReactSet();
        MdMicMainWinMesSet(3, 0x1B001C, 1);
        if ((result = MdMicMainWinChoiceGet(2)) == 0) {
            MdMicPanelFuncStart(MdMicTimePanelOutAll);
            result = 1;
        } else {
            MdMicPanelFuncStart(MdMicStepEndD);
            result = 2;
        }
    }
    return result;
}

s32 fn_1_3107C(void) /* returns nothing; the caller ignores the result */
{
    MdMicGameWorkSet();
    MdMicReadInit();
    HuPrcSleep(10);
    MdMicPlayerJumpStart();
    MdMicHostFlySet();
    HuPrcSleep(10);
    fn_1_3C9F8();
    if (lbl_1_data_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0, 3000);
        lbl_1_data_0 = -1;
    }
    HuAudFXPlay(0x4A3);
    HuPrcSleep(90);
    MdMicCameraFuncSet(fn_1_258B4);
    HuPrcSleep(60);
}

s16 fn_1_31770(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicItemSpinOut);
    }
    MdMicPanelFuncStart(MdMicItemOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicItemSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 1) {
            MdMicMainWinMesSet(3, lbl_1_bss_9DC.itemNo + 0x1B0011, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0026, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 1) {
                MdMicMainWinMesSet(3, lbl_1_bss_9DC.itemNo + 0x1B0011, 0);
            } else {
                MdMicMainWinMesSet(3, 0x1B0026, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_CA2[lbl_1_bss_9DC.itemNo] == 0) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicItemRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicItemDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicItemClose);
    }
    return result;
}

s16 fn_1_32934(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdMicPanelFuncStart(MdMicItemSpinOut);
    }
    MdMicPanelFuncStart(MdMicItemOpen);
    while (1) {
        HuPrcVSleep();
        MdMicPanelFuncStart(MdMicItemSelectStart);
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
            MdMicMainWinMesSet(3, 0x1B0019, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0022, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
                MdMicMainWinMesSet(3, 0x1B0019, 0);
            } else {
                MdMicMainWinMesSet(3, 0x1B0022, 0);
            }
            if (MdMicPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_CA8[lbl_1_bss_9DC.itemNo] == 0) {
                        HuAudFXPlay(4);
                        continue;
                    }
                    HuAudFXPlay(2);
                    result = 0;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                    HuAudFXPlay(3);
                    result = 1;
                    break;
                } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                    HuAudFXPlay(3);
                    result = -1;
                    break;
                }
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicItemRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicItemDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicItemClose);
    }
    return result;
}

s16 fn_1_33AD8(s16 backF)
{
    s16 result = 0;
    if (backF == 0) {
        MdMicPanelFuncStart(MdMicTeamOpen);
    } else {
        MdMicPanelFuncStart(MdMicTeamReset);
    }
    while (1) {
        HuPrcVSleep();
        MdMicHelpWinMesSet(0x1000A);
        if (lbl_1_bss_9DC.playerNum != 1) {
            MdMicPanelFuncStart(MdMicTeamSelectStart);
            MdMicHostReactSet();
            MdMicMainWinMesSet(3, 0x1B000F, 0);
        } else {
            MdMicMainWinMesSet(3, 0x1B0010, 0);
        }
        while (1) {
            HuPrcVSleep();
            if (lbl_1_bss_9DC.playerNum != 1) {
                MdMicMainWinMesSet(3, 0x1B000F, 0);
                if (!MdMicPanelTimeCheck()) {
                    continue;
                }
            } else {
                MdMicMainWinMesSet(3, 0x1B0010, 0);
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                HuAudFXPlay(2);
                result = 0;
                break;
            } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                HuAudFXPlay(3);
                result = 1;
                break;
            } else if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                HuAudFXPlay(3);
                result = -1;
                break;
            }
        }
        MdMicHelpWinClose();
        MdMicPanelFuncStart(MdMicTeamSelectEnd);
        if (result != -1) {
            break;
        }
        if (!fn_1_26364()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdMicPanelFuncStart(MdMicTeamDecide);
    } else if (result == 1) {
        MdMicPanelFuncStart(MdMicTeamClose);
    }
    return result;
}

s16 fn_1_34C78(void)
{
    s16 mode = 0;
    s16 result = 0;
    s16 back = 0;
    fn_1_262E8();
    if (lbl_1_bss_28 == 0) {
        result = fn_1_2666C();
        if (result == -1) {
            return 0;
        }
        result = 0;
        mode = 0;
        back = 0;
    } else if (lbl_1_bss_9DC.modeNo == 0) {
        mode = 1;
        back = 0;
        lbl_1_bss_28 = 0;
    } else if (lbl_1_bss_9DC.modeNo == 1) {
        mode = 801;
        back = 0;
    } else {
        mode = 902;
        back = 0;
    }
    do {
        HuPrcVSleep();
        switch (mode) {
            case 0:
                fn_1_272D4();
                mode = 1;
                back = 0;
                break;
            case 1:
                result = fn_1_2D06C(back);
                if (result == 1) {
                    mode = 0;
                    back = 1;
                } else if (result == 0) {
                    mode = lbl_1_bss_9DC.modeNo * 100 + 700;
                    back = 0;
                }
                break;
            case 2:
                fn_1_3107C();
                return 2;
            case 700:
                result = fn_1_276E0(back);
                if (result == 0) {
                    mode = 701;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 701:
                result = fn_1_2B844(back);
                if (result == 0) {
                    mode = 703;
                    back = 0;
                } else if (result == 1) {
                    mode = 700;
                    back = 1;
                }
                break;
            case 703:
                result = fn_1_2F9A4();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 701;
                    back = 1;
                }
                break;
            case 800:
                result = fn_1_2CD28(back);
                if (result == 0) {
                    mode = 801;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 801:
                result = fn_1_31770(back);
                if (result == 0) {
                    mode = 802;
                    back = 0;
                } else if (result == 1) {
                    mode = 800;
                    back = 1;
                }
                break;
            case 802:
                result = fn_1_30510();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 801;
                    back = 1;
                }
                break;
            case 900:
                result = fn_1_276E0(back);
                if (result == 0) {
                    mode = 901;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 1;
                }
                break;
            case 901:
                result = fn_1_2B590(back);
                if (result == 0) {
                    mode = 902;
                    back = 0;
                } else if (result == 1) {
                    mode = 900;
                    back = 1;
                }
                break;
            case 902:
                result = fn_1_32934(back);
                if (result == 0) {
                    mode = 903;
                    back = 0;
                } else if (result == 1) {
                    mode = 901;
                    back = 1;
                }
                break;
            case 903:
                result = fn_1_33AD8(back);
                if (result == 0) {
                    mode = 904;
                    back = 0;
                } else if (result == 1) {
                    mode = 902;
                    back = 1;
                }
                break;
            case 904:
                result = fn_1_2EE38();
                if (result == 0) {
                    mode = 2;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 0;
                } else if (result == 2) {
                    mode = 903;
                    back = 1;
                }
                break;
        }
    } while (result != -1);
    return 0;
}
