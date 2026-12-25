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

void fn_1_18DB0(OMOBJ *obj, MDSING_CAMERA *camera)
{
    camera->centerEnd.x = 0.0f;
    camera->centerEnd.y = 65.0f;
    camera->centerEnd.z = -800.0f;
    camera->rotEnd.x = -7.25f;
    camera->rotEnd.y = 0.0f;
    camera->rotEnd.z = 0.0f;
    camera->zoomEnd = 2150.0f;
    MdSingCameraSmooth(camera, 15.0f);
}

void fn_1_19114(OMOBJ *obj, MDSING_CAMERA *camera)
{
    camera->center.y = MdSingLerp(camera->centerEnd.y, 275.0f, camera->time, 60.0f);
    camera->center.z = MdSingLerp(camera->centerEnd.z, -2900.0f, camera->time, 60.0f);
    camera->rot.x = MdSingLerp(camera->rotEnd.x, 0.0f, camera->time, 60.0f);
    camera->time += 1.0f;
}

void fn_1_1933C(OMOBJ *obj, MDSING_CAMERA *camera)
{
    camera->time = 0.0f;
    MdSingCameraJump(camera);
    MdSingCameraFuncSet(fn_1_19114);
}

static inline int GWMgPackGet(void)
{
    if ((u8)GwSystem.mgPack >= 5) {
        GwSystem.mgPack = 0;
    }
    return GwSystem.mgPack;
}

void fn_1_193B0(void)
{
    lbl_1_bss_1340.boardNo = mbBoardNoGet() - 6;
    lbl_1_bss_1340.comDif = GWStoryComDifGet();
    lbl_1_bss_1340.mgPack = GWMgPackGet();
    lbl_1_bss_1308[0].state = 0;
    lbl_1_bss_1308[0].unk2 = 0;
    lbl_1_bss_1308[0].com = GwPlayer[0].comF;
    lbl_1_bss_1308[0].comDif = GwPlayer[0].comDif;
    lbl_1_bss_1308[0].charNo = GwPlayer[0].charNo;
    lbl_1_bss_1308[0].padNo = GwPlayer[0].padNo;
    lbl_1_bss_1308[1].state = 0;
    lbl_1_bss_1308[1].unk2 = 0;
    lbl_1_bss_1308[1].com = 1;
    lbl_1_bss_1308[1].comDif = 0;
    lbl_1_bss_1308[1].charNo = lbl_1_bss_2C;
    lbl_1_bss_1308[1].padNo = 0;
}

static inline s16 GWMgCoinBonusGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

s32 fn_1_19570(void)
{
    HuPrcSleep(5);
    if (lbl_1_bss_28 == 0 || lbl_1_bss_28 == 2) {
        lbl_1_data_320[0] = HuAudSStreamPlay(5);
    } else if (lbl_1_bss_28 == 1 && GWMgCoinBonusGet(0) == 1) {
        lbl_1_data_320[1] = HuAudSStreamPlay(48);
    } else {
        lbl_1_data_320[2] = HuAudSStreamPlay(49);
    }
    if (lbl_1_bss_28 == 1) {
        Hu3DModelAttrReset(lbl_1_bss_10->mdlId[lbl_1_bss_22], HU3D_ATTR_DISPOFF);
        Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[35], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelPosSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], 0.0f, 0.0f, 0.0f);
    }
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
    while (WipeCheck()) {
        HuPrcVSleep();
    }
    return 1;
}

s32 fn_1_19748(void)
{
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0xF0000, 1);
    MdSingMainWinWait();
    MdSingTitleFadeOutStart();
    return 1;
}

s16 fn_1_19A20(void)
{
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0xF0002, 1);
    return MdSingMainWinChoiceGet(2);
}

s16 fn_1_19D28(void)
{
    s16 result = 0;
    while (1) {
        HuPrcVSleep();
        MdSingHostAReactSet();
        MdSingMainWinMesSet(3, 0xF0001, 1);
        result = MdSingMainWinChoiceGet(0);
        if (result != -1) {
            if (result == 0) {
                MdSingMainWinClose();
                MdSingGameWorkSet2();
                MdSingReadInit();
            }
            break;
        }
        if (!fn_1_19A20()) {
            result = -1;
            break;
        }
    }
    return result;
}

s32 fn_1_1A494(void) /* returns nothing; the callers ignore the result */
{
    HuVecF pos;
    Hu3DModelPosGet(lbl_1_bss_C->mdlId[0], &pos);
    if (pos.x > -200.0f) {
        MdSingHostAWalkSet();
        MdSingMainWinClose();
        HuPrcSleep(90);
    }
}

s32 fn_1_1A610(void)
{
    fn_1_1A494();
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0xF0003, 1);
    MdSingMainWinWait();
    return 1;
}

s16 fn_1_1AA1C(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdSingPanelFuncStart(MdSingCharSelReset);
    }
    while (1) {
        HuPrcVSleep();
        MdSingPanelFuncStart(MdSingCharSelInit);
        MdSingHelpWinMesSet(0x1000A);
        MdSingHostAReactSet();
        MdSingMainWinMesSet(3, 0xF0004, 0);
        while (1) {
            HuPrcVSleep();
            MdSingMainWinMesSet(3, 0xF0004, 0);
            if (MdSingPanelTimeCheck()) {
                if (lbl_1_bss_1308[0].state == 1) {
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
        MdSingHelpWinClose();
        MdSingPanelFuncStart(MdSingCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_19A20()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_1B5EC(s16 flag) /* called with 0, which it never reads */
{
    s16 result = 0;
    while (1) {
        HuPrcVSleep();
        MdSingPanelFuncStart(MdSingComCharSelInit);
        MdSingHelpWinMesSet(0x1000A);
        MdSingHostAReactSet();
        MdSingMainWinMesSet(3, 0xF0005, 0);
        while (1) {
            HuPrcVSleep();
            MdSingMainWinMesSet(3, 0xF0005, 0);
            if (MdSingPanelTimeCheck()) {
                if (lbl_1_bss_1308[1].state == 1) {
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
        MdSingHelpWinClose();
        MdSingPanelFuncStart(MdSingComCharSelClose);
        if (result != -1) {
            break;
        }
        if (!fn_1_19A20()) {
            result = -1;
            break;
        }
    }
    return result;
}

s16 fn_1_1C138(s16 backF)
{
    s16 result = 0;
    s16 back = 0;
    if (backF) {
        MdSingPanelFuncStart(MdSingPlayerHide);
    }
    MdSingPanelFuncStart(MdSingCharSelOpen);
    while (1) {
        HuPrcVSleep();
        result = fn_1_1AA1C(back);
        if (result != 0) {
            break;
        }
        result = fn_1_1B5EC(0);
        if (result != 1) {
            break;
        }
        back = 1;
    }
    if (result == 0) {
        MdSingPanelFuncStart(MdSingCharSelOutB);
    } else if (result == 1) {
        MdSingPanelFuncStart(MdSingComModelOut);
    }
    return result;
}

s16 fn_1_1C3A8(s16 backF)
{
    s16 result = 0;
    if (backF) {
        MdSingPanelFuncStart(MdSingBoardSelWait);
    }
    MdSingPanelFuncStart(MdSingBoardAppear);
    while (1) {
        HuPrcVSleep();
        MdSingPanelFuncStart(MdSingBoardSelStart);
        MdSingHelpWinMesSet(0x1000A);
        MdSingHostAReactSet();
        MdSingMainWinMesSet(3, lbl_1_bss_1340.boardNo + 0xF0006, 0);
        while (1) {
            HuPrcVSleep();
            MdSingMainWinMesSet(3, lbl_1_bss_1340.boardNo + 0xF0006, 0);
            if (MdSingPanelTimeCheck()) {
                if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                    if (lbl_1_data_912[lbl_1_bss_1340.boardNo] == 0) {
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
        MdSingHelpWinClose();
        MdSingPanelFuncStart(MdSingBoardRotReset);
        if (result != -1) {
            break;
        }
        if (!fn_1_19A20()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdSingPanelFuncStart(MdSingBoardDecide);
    } else if (result == 1) {
        MdSingPanelFuncStart(MdSingMdlSpinHide);
    }
    return result;
}

s16 fn_1_1D174(void)
{
    s16 result = 0;
    MdSingPanelFuncStart(MdSingRulePlayerMoveIn);
    HuPrcVSleep();
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0xF000A, 1);
    if ((result = MdSingMainWinChoiceGet(2)) == 0) {
        MdSingMainWinMesSet(3, 0xF000C, 1);
        HuPrcSleep(60);
        MdSingHostItemThrowSet();
        HuPrcSleep(60);
        MdSingMainWinClose();
        MdSingPanelFuncStart(MdSingRuleDecide);
        result = 0;
    } else {
        MdSingHostAReactSet();
        MdSingMainWinMesSet(3, 0xF000B, 1);
        if ((result = MdSingMainWinChoiceGet(2)) == 0) {
            MdSingPanelFuncStart(MdSingRulePlayerClose);
            result = 1;
        } else {
            MdSingPanelFuncStart(MdSingRulePlayerMoveOut);
            result = 2;
        }
    }
    return result;
}

void fn_1_1DCE0(void)
{
    MdSingGameWorkSet();
    MdSingReadInit();
    HuPrcSleep(10);
    MdSingPlayerJumpStart();
    MdSingHostAFlySet();
    HuPrcSleep(10);
    fn_1_34958();
    if (lbl_1_data_320[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_320[0], 3000);
        lbl_1_data_320[0] = -1;
    }
    HuAudFXPlay(0x4A3);
    HuPrcSleep(90);
    MdSingCameraFuncSet(fn_1_19114);
    HuPrcSleep(60);
}

s16 fn_1_1E104(s16 backF)
{
    s16 result = 0;
    if (backF == 0) {
        MdSingPanelFuncStart(MdSingRuleOpen);
    } else {
        MdSingPanelFuncStart(MdSingRuleMoveIn);
    }
    while (1) {
        HuPrcVSleep();
        MdSingPanelFuncStart(MdSingRuleSelectStart);
        MdSingHelpWinMesSet(0x1000A);
        MdSingHostAReactSet();
        switch (lbl_1_bss_1340.ruleNo) {
            case 0:
                MdSingMainWinMesSet(3, 0xF0009, 0);
                break;
            case 1:
                MdSingMainWinMesSet(3, lbl_1_bss_1340.mgPack + 0x40000, 0);
                break;
        }
        while (1) {
            HuPrcVSleep();
            switch (lbl_1_bss_1340.ruleNo) {
                case 0:
                    MdSingMainWinMesSet(3, 0xF0009, 0);
                    break;
                case 1:
                    MdSingMainWinMesSet(3, lbl_1_bss_1340.mgPack + 0x40000, 0);
                    break;
            }
            if (MdSingPanelTimeCheck()) {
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
        MdSingHelpWinClose();
        MdSingPanelFuncStart(MdSingRuleSelectEnd);
        if (result != -1) {
            break;
        }
        if (!fn_1_19A20()) {
            result = -1;
            break;
        }
    }
    if (result == 0) {
        MdSingPanelFuncStart(MdSingRuleMoveOut);
    } else if (result == 1) {
        MdSingPanelFuncStart(MdSingRuleClose);
    }
    return result;
}

void fn_1_1F30C(void)
{
    s16 no;
    s16 i;
    no = lbl_1_bss_1308[0].charNo;
    MdSingPanelAnimSetAll(no, no);
    MdSingPanelAnimSet(no, 1, no, 2);
    MdSingPanelAnimSet(no, 3, no, 2);
    MdSingPanelAnimSet(no, 0, no, 1);
    MdSingPanelAnimSet(no, 2, no, 1);
    no = lbl_1_bss_1308[1].charNo;
    MdSingPanelAnimSetAll(no, no);
    MdSingPanelAnimSet(no, 1, no, 2);
    MdSingPanelAnimSet(no, 3, no, 2);
    MdSingPanelAnimSet(no, 0, no, 1);
    MdSingPanelAnimSet(no, 2, no, 1);
    MdSingPanelAnimSetAll(14, lbl_1_bss_1340.comDif + 15);
    MdSingPanelAnimSetAll(15, lbl_1_bss_1340.mgPack + 19);
    for (i = 0; i < 11; i++) {
        HuPrcVSleep();
        MdSingPanelSpinIn(14, i, 10, &lbl_1_data_7A8[1], 1.0f);
        MdSingPanelSpinIn(15, i, 10, &lbl_1_data_7A8[2], 1.0f);
        MdSingPanelSpinIn((s16)lbl_1_bss_1308[0].charNo, i, 10, &lbl_1_data_7A8[21], 1.25f);
        MdSingPanelSpinIn((s16)lbl_1_bss_1308[1].charNo, i, 10, &lbl_1_data_7A8[22], 1.25f);
        if (i == 0) {
            MdSingIconAOn(0, lbl_1_bss_1308[0].padNo);
            MdSingIconAOn(1, 4);
        }
    }
}

s16 fn_1_20624(s16 flag) /* called with 0, which it never reads */
{
    s16 mode = 0;
    s16 result = 0;
    s16 back = 0;
    fn_1_19570();
    if (lbl_1_bss_28 == 0) {
        fn_1_19748();
    } else if (lbl_1_bss_28 == 2) {
        mode = 1;
    } else {
        if (fn_1_256A8() == -1) {
            return 0;
        }
        MdSingMainWinClose();
        HuPrcSleep(30);
        fn_1_1A494();
        fn_1_1F30C();
        mode = 4;
        back = 0;
    }
    omGameSysInit(lbl_1_bss_0);
    do {
        HuPrcVSleep();
        switch (mode) {
            case 0:
                result = fn_1_19D28();
                if (result == 0) {
                    return 1;
                } else if (result == 1) {
                    mode = 1;
                    back = 0;
                }
                break;
            case 1:
                fn_1_1A610();
                mode = 2;
                back = 0;
                break;
            case 2:
                result = fn_1_1E104(back);
                if (result == 0) {
                    mode = 3;
                    back = 0;
                } else if (result == 1) {
                    mode = 0;
                    back = 1;
                }
                break;
            case 3:
                result = fn_1_1C138(back);
                if (result == 0) {
                    mode = 4;
                    back = 0;
                } else if (result == 1) {
                    mode = 2;
                    back = 1;
                }
                break;
            case 4:
                result = fn_1_1C3A8(back);
                if (result == 0) {
                    mode = 6;
                    back = 0;
                } else if (result == 1) {
                    mode = 3;
                    back = 1;
                }
                break;
            case 6:
                result = fn_1_1D174();
                if (result == 0) {
                    mode = 7;
                    back = 0;
                } else if (result == 1) {
                    mode = 1;
                    back = 0;
                } else if (result == 2) {
                    mode = 4;
                    back = 1;
                }
                break;
            case 7:
                fn_1_1DCE0();
                return 2;
        }
    } while (result != -1);
    return 0;
}

/* solo result list: the prizes and minigames won on the last board */
void fn_1_21940(void)
{
    s16 typeTbl[6] = { MG_TYPE_4P, MG_TYPE_1VS3, MG_TYPE_2VS2, MG_TYPE_BATTLE, MG_TYPE_KETTOU, -1 };
    s16 i;
    s16 num;
    s16 j;
    s16 findF;
    s16 endF;
    lbl_1_bss_48 = 0;
    lbl_1_bss_4A = 0;
    lbl_1_bss_4C = 0;
    for (i = 0; i < 128; i++) {
        lbl_1_bss_880[i].mess = -1;
        lbl_1_bss_880[i].num = -1;
        lbl_1_bss_880[i].titleF = -1;
        lbl_1_bss_480[i].mess = -1;
        lbl_1_bss_480[i].num = -1;
        lbl_1_bss_480[i].titleF = -1;
    }
    lbl_1_bss_47C[0] = 0;
    lbl_1_bss_47C[1] = 0;
    i = num = endF = 0;
    do {
        switch (lbl_1_data_0[i].type) {
            case 10:
                lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                lbl_1_bss_880[num].num = (GwSystem.turnNo - 1) * lbl_1_data_0[i].num;
                if (lbl_1_bss_880[num].num <= 0) {
                    lbl_1_bss_880[num].num = 0;
                }
                num++;
                break;
            case 11:
                lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                lbl_1_bss_880[num].num = GwPlayer[0].coin;
                num++;
                break;
            case 12:
                if (GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 0) {
                    GWSinglePrizeFlagSet(1);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 13:
                if (GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 1) {
                    GWSinglePrizeFlagSet(2);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 14:
                if (GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 2) {
                    GWSinglePrizeFlagSet(3);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 15:
                if (GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 3) {
                    GWSinglePrizeFlagSet(4);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 16:
                if (GwPlayer[0].hatenaMasuNum > 0) {
                    GWSinglePrizeFlagSet(31);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwPlayer[0].hatenaMasuNum * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 17:
                if (GwPlayer[0].koopaMasuNum > 0) {
                    GWSinglePrizeFlagSet(32);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GwPlayer[0].koopaMasuNum * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 18:
                if (GWSingleMgRecordNumGet()) {
                    GWSinglePrizeFlagSet(5);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GWSingleMgRecordNumGet() * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 19:
                if (GWSingleMgWinNumGet()) {
                    GWSinglePrizeFlagSet(6);
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = GWSingleMgWinNumGet() * lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case 1:
                j = i + 1;
                findF = 0;
                while (1) {
                    if (GWSinglePrizeFlagGet(lbl_1_data_0[j].flagNo)) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 1) {
                        findF = 0;
                        break;
                    }
                    if (lbl_1_data_0[j].type == -1) {
                        findF = 0;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 12 && GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 0) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 13 && GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 1) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 14 && GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 2) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 15 && GwCommon.singleMgWinNum[lbl_1_bss_1340.comDif] && lbl_1_bss_1340.comDif == 3) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 16 && GwPlayer[0].hatenaMasuNum > 0) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 17 && GwPlayer[0].koopaMasuNum > 0) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 18 && GWSingleMgRecordNumGet()) {
                        findF = 1;
                        break;
                    }
                    if (lbl_1_data_0[j].type == 19 && GWSingleMgWinNumGet()) {
                        findF = 1;
                        break;
                    }
                    j++;
                }
                if (findF == 1) {
                    lbl_1_bss_880[num].mess = -1;
                    lbl_1_bss_880[num].num = -1;
                    num++;
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = -1;
                    lbl_1_bss_880[num].titleF = 1;
                    num++;
                }
                break;
            case 0:
                if (GWSinglePrizeFlagGet(lbl_1_data_0[i].flagNo)) {
                    lbl_1_bss_880[num].mess = lbl_1_data_0[i].mess;
                    lbl_1_bss_880[num].num = lbl_1_data_0[i].num;
                    num++;
                }
                break;
            case -1:
                endF = 1;
                break;
        }
        i++;
    } while (endF != 1);
    lbl_1_bss_47C[0] = num;
    num = endF = 0;
    for (j = 0; j < 6; j++) {
        findF = 0;
        for (i = 0; i < 100; i++) {
            if (MgDataTbl[i].ovl == 0xFFFF) {
                break;
            }
            if (GWSingleMgFlagGet(i + 601)) {
                if (j == 5 && (MgDataTbl[i].flag & MG_FLAG_RARE)) {
                    if (findF == 0) {
                        findF = 1;
                        if (endF == 1) {
                            lbl_1_bss_480[num].mess = -1;
                            lbl_1_bss_480[num].num = -1;
                            num++;
                        }
                        lbl_1_bss_480[num].mess = j + 0x19006D;
                        lbl_1_bss_480[num].num = -1;
                        lbl_1_bss_480[num].titleF = 1;
                        num++;
                        endF = 1;
                    }
                    lbl_1_bss_480[num].mess = MgDataTbl[i].nameMes;
                    lbl_1_bss_480[num].num = -1;
                    num++;
                } else if (typeTbl[j] == MgDataTbl[i].type) {
                    if (findF == 0) {
                        findF = 1;
                        if (endF == 1) {
                            lbl_1_bss_480[num].mess = -1;
                            lbl_1_bss_480[num].num = -1;
                            num++;
                        }
                        lbl_1_bss_480[num].mess = j + 0x19006D;
                        lbl_1_bss_480[num].num = -1;
                        lbl_1_bss_480[num].titleF = 1;
                        num++;
                        endF = 1;
                    }
                    lbl_1_bss_480[num].mess = MgDataTbl[i].nameMes;
                    lbl_1_bss_480[num].num = -1;
                    num++;
                }
            }
        }
    }
    lbl_1_bss_47C[1] = num;
    lbl_1_bss_3E = 0;
    for (i = 0; i < lbl_1_bss_47C[0]; i++) {
        if (lbl_1_bss_880[i].num > 0) {
            lbl_1_bss_3E += lbl_1_bss_880[i].num;
        }
    }
    lbl_1_bss_40 = lbl_1_bss_3E / 20;
    if (lbl_1_bss_40 > 99) {
        lbl_1_bss_40 = 99;
    }
}

void fn_1_229D8(void)
{
    s16 i;
    for (i = 0; i < 8; i++) {
        lbl_1_bss_C80[i] = HuWinExCreateFrame(38.0f, i * 26 + 136, 500, 42, -1, 0);
    }
    lbl_1_bss_C80[8] = HuWinExCreateFrame(138.0f, 79.0f, 300, 42, -1, 0);
    lbl_1_bss_C80[9] = HuWinExCreateFrame(138.0f, 375.0f, 300, 42, -1, 0);
    for (i = 0; i < 10; i++) {
        HuWinDispOff(lbl_1_bss_C80[i]);
        HuWinPriSet(lbl_1_bss_C80[i], 0);
        HuWinBGTPLvlSet(lbl_1_bss_C80[i], 0.0f);
    }
    lbl_1_bss_478 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 150), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_474 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_474, 0, HuSprCreate(lbl_1_bss_478, 100, 0));
    HuSprGrpPosSet(lbl_1_bss_474, 288.0f, 240.0f);
    HuSprGrpScaleSet(lbl_1_bss_474, 40.0f, 40.0f);
    HuSprDrawNoSet(lbl_1_bss_474, 0, 64);
    MdSingSprGrpAttrSet(lbl_1_bss_474, HUSPR_ATTR_DISPOFF);
}

void fn_1_22C9C(void)
{
    s16 i;
    for (i = 0; i < 10; i++) {
        HuWinExKill(lbl_1_bss_C80[i]);
    }
}

/* puts a model at the screen position (x, y) relative to base */
void fn_1_22CF4(HU3D_MODELID mdlId, HuVecF *base, float x, float y)
{
    HuVecF pos2D = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF ofs;
    ofs.x = x;
    ofs.y = y;
    ofs.z = 1500.0f;
    if (base) {
        pos2D.x += base->x;
        pos2D.y += base->y;
        pos2D.z += base->z;
    }
    pos2D.x += ofs.x;
    pos2D.y += ofs.y;
    pos2D.z += ofs.z;
    Hu3D2Dto3D(&pos2D, 1, &pos);
    Hu3DModelPosSet(mdlId, pos.x, pos.y, pos.z);
}

/* three digit counter */
void fn_1_22DF4(HUSPR_GROUPID grpId, s32 memberNo, s16 value)
{
    s16 digit = value / 100;
    HuSprBankSet(grpId, memberNo, digit);
    if (digit == 0) {
        HuSprAttrSet(grpId, memberNo, HUSPR_ATTR_DISPOFF);
    }
    digit = (value - digit * 100) / 10;
    HuSprBankSet(grpId, memberNo + 1, digit);
    if (digit == 0 && value / 100 == 0) {
        HuSprAttrSet(grpId, memberNo + 1, HUSPR_ATTR_DISPOFF);
    }
    digit = value % 10;
    HuSprBankSet(grpId, memberNo + 2, digit);
}

/* five digit counter */
void fn_1_22F48(HUSPR_GROUPID grpId, s32 memberNo, s16 value)
{
    s16 digit5;
    s16 digit4;
    s16 digit3;
    s16 digit2;
    s16 digit1;
    digit5 = value / 10000;
    HuSprBankSet(grpId, memberNo, digit5);
    if (digit5 == 0) {
        HuSprAttrSet(grpId, memberNo, HUSPR_ATTR_DISPOFF);
    }
    value -= digit5 * 10000;
    digit4 = value / 1000;
    HuSprBankSet(grpId, memberNo + 1, digit4);
    if (digit4 == 0 && digit5 == 0) {
        HuSprAttrSet(grpId, memberNo + 1, HUSPR_ATTR_DISPOFF);
    }
    value -= digit4 * 1000;
    digit3 = value / 100;
    HuSprBankSet(grpId, memberNo + 2, digit3);
    if (digit3 == 0 && digit4 == 0 && digit5 == 0) {
        HuSprAttrSet(grpId, memberNo + 2, HUSPR_ATTR_DISPOFF);
    }
    value -= digit3 * 100;
    digit2 = value / 10;
    HuSprBankSet(grpId, memberNo + 3, digit2);
    if (digit2 == 0 && digit3 == 0 && digit5 == 0 && digit4 == 0) {
        HuSprAttrSet(grpId, memberNo + 3, HUSPR_ATTR_DISPOFF);
    }
    digit1 = value % 10;
    HuSprBankSet(grpId, memberNo + 4, digit1);
}

/* number on line no of the list, -1 hides it */
void fn_1_23164(s16 no, s16 value)
{
    MDSING_NUM *num = &lbl_1_bss_3E4[no];
    if (value == -1) {
        MdSingSprGrpAttrSet(num->grpId, HUSPR_ATTR_DISPOFF);
        Hu3DModelAttrSet(num->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        MdSingSprGrpAttrReset(num->grpId, HUSPR_ATTR_DISPOFF);
        Hu3DModelAttrReset(num->mdlId, HU3D_ATTR_DISPOFF);
        if (value <= 0) {
            value = 0;
        }
        if (value >= 999) {
            value = 999;
        }
        HuSprBankSet(num->grpId, 0, 10);
        fn_1_22DF4(num->grpId, 1, value);
        fn_1_22CF4(num->mdlId, NULL, 427.0f, no * 26 + 160);
    }
}

/* total, -1 hides it */
void fn_1_23498(s16 value)
{
    MDSING_NUM *num = &lbl_1_bss_3E4[8];
    if (value == -1) {
        MdSingSprGrpAttrSet(num->grpId, HUSPR_ATTR_DISPOFF);
        Hu3DModelAttrSet(num->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        MdSingSprGrpAttrReset(num->grpId, HUSPR_ATTR_DISPOFF);
        Hu3DModelAttrReset(num->mdlId, HU3D_ATTR_DISPOFF);
        if (value <= 0) {
            value = 0;
        }
        if (value >= 99999) {
            value = 99999;
        }
        HuSprBankSet(num->grpId, 0, 10);
        fn_1_22F48(num->grpId, 1, value);
        fn_1_22CF4(num->mdlId, NULL, 312.0f, 397.0f);
    }
}

void fn_1_23874(OMOBJ *obj)
{
    MDSING_NUM *num;
    s16 i;
    HuVecF rot;
    for (i = 0, num = lbl_1_bss_3E4; i < 9; i++, num++) {
        Hu3DModelRotGet(num->mdlId, &rot);
        rot.y += 1.0f;
        if (rot.y > 360.0f) {
            rot.y -= 360.0f;
        }
        Hu3DModelRotSetV(num->mdlId, &rot);
    }
}

void fn_1_23924(float ofsY)
{
    MDSING_NUM *num;
    s16 i;
    for (i = 0, num = lbl_1_bss_3E4; i < 8; i++, num++) {
        HuSprGrpPosSet(num->grpId, 451.0f, 8.0f + (ofsY + (i * 26 + 151)));
        fn_1_22CF4(num->mdlId, NULL, 427.0f, 8.0f + (ofsY + (i * 26 + 152)));
    }
    num = &lbl_1_bss_3E4[8];
    HuSprGrpPosSet(num->grpId, 336.0f, 396.0f + ofsY);
    fn_1_22CF4(num->mdlId, NULL, 312.0f, 397.0f + ofsY);
}

void fn_1_23C24(OMOBJ *obj)
{
    MDSING_NUM *num;
    s16 i;
    s16 j;
    lbl_1_bss_3E0 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 144), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0, num = lbl_1_bss_3E4; i < 8; i++, num++) {
        num->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 142), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelScaleSet(num->mdlId, 0.4f, 0.4f, 0.4f);
        Hu3DModelLayerSet(num->mdlId, 3);
        num->grpId = HuSprGrpCreate(6);
        for (j = 0; j < 4; j++) {
            num->sprId[j] = HuSprCreate(lbl_1_bss_3E0, 0, 0);
            HuSprGrpMemberSet(num->grpId, j, num->sprId[j]);
            HuSprPosSet(num->grpId, j, j * 22, 0.0f);
        }
        HuSprGrpPosSet(num->grpId, 451.0f, i * 26 + 159);
        HuSprGrpScaleSet(num->grpId, 0.8f, 0.8f);
        fn_1_23164(i, -1);
    }
    num = &lbl_1_bss_3E4[8];
    num->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 142), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(num->mdlId, 0.4f, 0.4f, 0.4f);
    Hu3DModelLayerSet(num->mdlId, 3);
    num->grpId = HuSprGrpCreate(6);
    for (j = 0; j < 6; j++) {
        num->sprId[j] = HuSprCreate(lbl_1_bss_3E0, 0, 0);
        HuSprGrpMemberSet(num->grpId, j, num->sprId[j]);
        HuSprPosSet(num->grpId, j, j * 22, 0.0f);
    }
    HuSprGrpPosSet(num->grpId, 336.0f, 396.0f);
    HuSprGrpScaleSet(num->grpId, 0.8f, 0.8f);
    fn_1_23498(-1);
    obj->objFunc = fn_1_23874;
}

void fn_1_24674(OMOBJ *obj)
{
    MDSING_NUM *num;
    s16 i;
    if (obj) {
        for (i = 0, num = lbl_1_bss_3E4; i < 9; i++, num++) {
            Hu3DModelKill(num->mdlId);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

/* drops the stars that are still to come, one a frame */
void fn_1_246F8(OMOBJ *obj)
{
    HuVecF vec;
    s16 i;
    s16 dropF = 0;
    float posZ;
    for (i = 0; i < 64; i++) {
        if (lbl_1_bss_358[i] == 0 && lbl_1_bss_3D8 > 0 && dropF == 0) {
            dropF = 1;
            lbl_1_bss_358[i] = 1;
            lbl_1_bss_3D8--;
            posZ = frandmod(100) - 150;
            Hu3DModelPosSet(obj->mdlId[i], frandmod(150) - 75, 500.0f, posZ);
            Hu3DModelRotSet(obj->mdlId[i], 0.0f, frandmod(360), 0.0f);
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            lbl_1_bss_58[i].y = frandmod(5);
            lbl_1_bss_58[i].z = frandmod(30) - 15;
        } else if (lbl_1_bss_358[i] == 1) {
            Hu3DModelPosGet(obj->mdlId[i], &vec);
            vec.y -= 15.0f + lbl_1_bss_58[i].y;
            Hu3DModelPosSetV(obj->mdlId[i], &vec);
            if (vec.y <= 150.0f) {
                HuAudFXPlay(7);
                vec.y = 150.0f;
                Hu3DModelPosSetV(obj->mdlId[i], &vec);
                fn_1_34A18(&vec);
                lbl_1_bss_358[i] = 0;
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelRotGet(obj->mdlId[i], &vec);
            vec.y += lbl_1_bss_58[i].z;
            Hu3DModelRotSetV(obj->mdlId[i], &vec);
        }
    }
    if (lbl_1_bss_3D8 == 0) {
        for (i = 0; i < 64; i++) {
            if (lbl_1_bss_358[i] != 0) {
                break;
            }
        }
        if (i == 64) {
            obj->objFunc = NULL;
        }
    }
}
