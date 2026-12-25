/* mdsing.c part 3 (0x24B1C-0x2CF38): the star bank after a Solo Mode game. Joined into mdsing.c at the end. */

/* fn_1_24B1C: let the stars fall into the bank */
void fn_1_24B1C(s16 num)
{
    s16 i;
    OMOBJ *obj = lbl_1_bss_3DC;
    lbl_1_bss_3D8 = num;
    if (lbl_1_bss_3D8 > 0) {
        if (lbl_1_bss_3D8 >= 500) {
            lbl_1_bss_3D8 = 500;
        }
        for (i = 0; i < 64; i++) {
            lbl_1_bss_358[i] = 0;
        }
        obj->objFunc = fn_1_246F8;
    }
}

void fn_1_24BC8(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 64; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 142), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelScaleSet(obj->mdlId[i], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    obj->objFunc = NULL;
}

void fn_1_24CC8(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 63; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_24D44(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    float tpLvl;
    tpLvl = MdSingCosLerp90(1.0f, 0.0f, obj->work[1], 10.0f);
    pos.x = -100.0f;
    pos.y = 300.0f;
    pos.z = 0.0f;
    HuSprGrpTPLvlSet(obj->work[0], tpLvl);
    Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
    if (++obj->work[1] > 10) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        MdSingSprGrpAttrSet(obj->work[0], HUSPR_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    Hu3D3Dto2D(&pos, 1, &pos2D);
    HuSprGrpPosSet(obj->work[0], 80.0f + pos2D.x, 20.0f + pos2D.y);
}

void fn_1_24FA8(void)
{
    OMOBJ *obj = lbl_1_bss_50;
    obj->work[1] = 0;
    obj->objFunc = fn_1_24D44;
}

void fn_1_24FDC(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    float tpLvl;
    tpLvl = MdSingSinLerp90(0.0f, 1.0f, obj->work[1], 10.0f);
    pos.x = -100.0f;
    pos.y = 250.0f + 50.0f * tpLvl;
    pos.z = 0.0f;
    HuSprGrpTPLvlSet(obj->work[0], tpLvl);
    Hu3DModelTPLvlSet(obj->mdlId[0], tpLvl);
    if (++obj->work[1] > 10) {
        obj->objFunc = NULL;
    }
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    Hu3D3Dto2D(&pos, 1, &pos2D);
    HuSprGrpPosSet(obj->work[0], 80.0f + pos2D.x, 20.0f + pos2D.y);
}

void fn_1_251D8(void)
{
    OMOBJ *obj = lbl_1_bss_50;
    MdSingSprGrpAttrReset(obj->work[0], HUSPR_ATTR_DISPOFF);
    if (lbl_1_bss_40 >= 99) {
        lbl_1_bss_40 = 99;
    }
    if (lbl_1_bss_40 <= 0) {
        lbl_1_bss_40 = 0;
    }
    fn_1_22DF4(obj->work[0], 0, lbl_1_bss_40);
    HuSprBankSet(obj->work[0], 0, 10);
    HuSprAttrReset(obj->work[0], 0, HUSPR_ATTR_DISPOFF);
    Hu3DModelPosSet(obj->mdlId[0], -100.0f, 200.0f, 0.0f);
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    obj->work[1] = 0;
    obj->objFunc = fn_1_24FDC;
}

void fn_1_2542C(OMOBJ *obj)
{
    s16 i;
    HUSPRID sprId;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdsing, 143), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_54 = HuSprAnimDataRead(DATANUM(DATA_mdsing, 144));
    obj->work[0] = HuSprGrpCreate(3);
    for (i = 0; i < 3; i++) {
        sprId = HuSprCreate(lbl_1_bss_54, 0, 0);
        HuSprGrpMemberSet(obj->work[0], i, sprId);
        HuSprPosSet(obj->work[0], i, i * 22, 0.0f);
    }
    HuSprGrpPosSet(obj->work[0], 320.0f, 240.0f);
    HuSprGrpScaleSet(obj->work[0], 2.0f, 2.0f);
    MdSingSprGrpAttrSet(obj->work[0], HUSPR_ATTR_DISPOFF);
    obj->objFunc = NULL;
}

void fn_1_25648(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

s16 fn_1_256A8(void)
{
    return fn_1_2C158();
}

void fn_1_256C8(void)
{
    s16 i;
    fn_1_193B0();
    fn_1_21940();
    HuSprExecLayerSet(64, 2);
    HuSprDrawNoSet(lbl_1_bss_1292[6], 0, 64);
    HuSprDrawNoSet(lbl_1_bss_1292[6], 2, 64);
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
    lbl_1_bss_478 = HuSprAnimDataRead(DATANUM(DATA_mdsing, 150));
    lbl_1_bss_474 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_474, 0, HuSprCreate(lbl_1_bss_478, 100, 0));
    HuSprGrpPosSet(lbl_1_bss_474, 288.0f, 240.0f);
    HuSprGrpScaleSet(lbl_1_bss_474, 40.0f, 40.0f);
    HuSprDrawNoSet(lbl_1_bss_474, 0, 64);
    MdSingSprGrpAttrSet(lbl_1_bss_474, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_44 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_23C24);
    lbl_1_bss_3DC = omAddObjEx(lbl_1_bss_0, 0x1000, 64, 64, -1, fn_1_24BC8);
    lbl_1_bss_50 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 16, -1, fn_1_2542C);
}

void fn_1_25BF4(void)
{
    fn_1_22C9C();
    fn_1_24674(lbl_1_bss_44);
    fn_1_24CC8(lbl_1_bss_3DC);
    fn_1_25648(lbl_1_bss_50);
}

void fn_1_25D48(void)
{
    s16 i;
    float posY;
    MdSingSprGrpAttrReset(lbl_1_bss_1292[6], HUSPR_ATTR_DISPOFF);
    HuSprGrpPosSet(lbl_1_bss_1292[6], 288.0f, 1000.0f);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        posY = MdSingSinLerp90(1000.0f, 240.0f, i, 30.0f);
        HuSprGrpPosSet(lbl_1_bss_1292[6], 288.0f, posY);
    }
    for (i = 0; i < 10; i++) {
        HuWinDispOn(lbl_1_bss_C80[i]);
    }
    HuSprGrpPosSet(lbl_1_bss_1292[6], 288.0f, 240.0f);
}

void fn_1_25FD4(void)
{
    s16 i;
    s16 j;
    float posY;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        posY = MdSingCosLerp90(240.0f, -760.0f, i, 30.0f);
        HuSprGrpPosSet(lbl_1_bss_1292[6], 288.0f, posY);
        for (j = 0; j < 8; j++) {
            HuWinPosSet(lbl_1_bss_C80[j], 38.0f, 8.0f + (136.0f + (-240.0f + posY) + (j * 26) - 2.0f - 6.0f));
        }
        HuWinPosSet(lbl_1_bss_C80[8], 138.0f, 12.0f + (128.0f + (-240.0f + posY) - 56.0f - 5.0f));
        HuWinPosSet(lbl_1_bss_C80[9], 138.0f, 252.0f + (128.0f + (-240.0f + posY)) - 5.0f);
        fn_1_23924(-240.0f + posY);
    }
    for (i = 0; i < 10; i++) {
        HuWinDispOff(lbl_1_bss_C80[i]);
    }
    for (i = 0; i < 8; i++) {
        fn_1_23164(i, -1);
    }
    fn_1_23498(-1);
    MdSingSprGrpAttrSet(lbl_1_bss_1292[6], HUSPR_ATTR_DISPOFF);
}

s16 lbl_1_data_CC8[2] = { -1, -1 };
s16 lbl_1_data_CCC = -1;

/* show the page of the prize list */
void fn_1_26DFC(void)
{
    s16 i;
    if (lbl_1_data_CCC != lbl_1_bss_48) {
        lbl_1_data_CC8[0] = -1;
        lbl_1_data_CC8[1] = -1;
        lbl_1_data_CCC = lbl_1_bss_48;
    }
    if (lbl_1_bss_48 == 0) {
        if (lbl_1_data_CC8[0] != 1) {
            MdSingIconOpen(2, NULL, 288.0f, 130.0f);
            lbl_1_data_CC8[0] = 1;
        }
        if (lbl_1_data_CC8[1] != 1) {
            MdSingIconOpen(3, NULL, 288.0f, 364.0f);
            lbl_1_data_CC8[1] = 1;
        }
        if (lbl_1_bss_4A <= 0) {
            MdSingIconClose(2);
            lbl_1_data_CC8[0] = 0;
        }
        if (lbl_1_bss_4A >= lbl_1_bss_47C[lbl_1_bss_48] - 8) {
            MdSingIconClose(3);
            lbl_1_data_CC8[1] = 0;
        }
    } else {
        if (lbl_1_data_CC8[0] != 1) {
            MdSingIconOpen(2, NULL, 288.0f, 130.0f);
            lbl_1_data_CC8[0] = 1;
        }
        if (lbl_1_data_CC8[1] != 1) {
            MdSingIconOpen(3, NULL, 288.0f, 364.0f);
            lbl_1_data_CC8[1] = 1;
        }
        if (lbl_1_bss_4C == 0) {
            MdSingIconClose(2);
            lbl_1_data_CC8[0] = 0;
        }
        if (lbl_1_bss_4C >= lbl_1_bss_47C[lbl_1_bss_48] - 8) {
            MdSingIconClose(3);
            lbl_1_data_CC8[1] = 0;
        }
    }
    HuWinAttrSet(lbl_1_bss_C80[8], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_C80[8], lbl_1_bss_48 + 0x190066);
    HuWinMesSpeedSet(lbl_1_bss_C80[8], 0);
    HuWinMesSet(lbl_1_bss_C80[9], 0x100006);
    HuWinMesSpeedSet(lbl_1_bss_C80[9], 0);
    fn_1_23498(lbl_1_bss_3E);
    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_48 == 0) {
            HuWinAttrReset(lbl_1_bss_C80[i], HUWIN_ATTR_ALIGN_CENTER);
            if (lbl_1_bss_880[i + lbl_1_bss_4A].mess == -1) {
                HuWinHomeClear(lbl_1_bss_C80[i]);
            } else {
                if (lbl_1_bss_880[i + lbl_1_bss_4A].colF == 1) {
                    HuWinAttrSet(lbl_1_bss_C80[i], HUWIN_ATTR_OUTLINE);
                    HuWinMesColSet(lbl_1_bss_C80[i], 4);
                } else {
                    HuWinAttrReset(lbl_1_bss_C80[i], HUWIN_ATTR_OUTLINE);
                    HuWinMesColSet(lbl_1_bss_C80[i], 7);
                }
                HuWinMesSet(lbl_1_bss_C80[i], lbl_1_bss_880[i + lbl_1_bss_4A].mess);
            }
            HuWinMesSpeedSet(lbl_1_bss_C80[i], 0);
            fn_1_23164(i, lbl_1_bss_880[i + lbl_1_bss_4A].num);
        } else {
            HuWinAttrSet(lbl_1_bss_C80[i], HUWIN_ATTR_ALIGN_CENTER);
            if (lbl_1_bss_480[i + lbl_1_bss_4C].mess == -1) {
                HuWinHomeClear(lbl_1_bss_C80[i]);
            } else {
                if (lbl_1_bss_480[i + lbl_1_bss_4C].colF == 1) {
                    HuWinAttrSet(lbl_1_bss_C80[i], HUWIN_ATTR_OUTLINE);
                    HuWinMesColSet(lbl_1_bss_C80[i], 4);
                } else {
                    HuWinAttrReset(lbl_1_bss_C80[i], HUWIN_ATTR_OUTLINE);
                    HuWinMesColSet(lbl_1_bss_C80[i], 7);
                }
                HuWinMesSet(lbl_1_bss_C80[i], lbl_1_bss_480[i + lbl_1_bss_4C].mess);
            }
            HuWinMesSpeedSet(lbl_1_bss_C80[i], 0);
            fn_1_23164(i, lbl_1_bss_480[i + lbl_1_bss_4C].num);
        }
    }
}

void fn_1_282C0(void)
{
    s16 i;
    float tpLvl;
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        tpLvl = MdSingLerp(1.0f, 0.0f, i, 30.0f);
        HuSprGrpTPLvlSet(lbl_1_bss_474, tpLvl);
    }
    HuSprGrpTPLvlSet(lbl_1_bss_474, 0.0f);
    MdSingSprGrpAttrSet(lbl_1_bss_474, HUSPR_ATTR_DISPOFF);
    HuPrcSleep(30);
    Hu3DModelAttrReset(lbl_1_bss_10->mdlId[lbl_1_bss_22], HU3D_MOTATTR_PAUSE);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrReset(lbl_1_bss_4->mdlId[i], HU3D_MOTATTR_PAUSE);
    }
    Hu3DModelAttrReset(lbl_1_bss_C->mdlId[0], HU3D_MOTATTR_PAUSE);
    lbl_1_bss_8->objFunc = MdSingPicUpdate;
    HuPrcSleep(30);
}

void fn_1_28568(void)
{
    s16 i;
    float tpLvl;
    HuPrcSleep(30);
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(lbl_1_bss_4->mdlId[i], HU3D_MOTATTR_PAUSE);
    }
    Hu3DModelAttrSet(lbl_1_bss_C->mdlId[0], HU3D_MOTATTR_PAUSE);
    lbl_1_bss_8->objFunc = NULL;
    Hu3DModelAttrSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], HU3D_MOTATTR_PAUSE);
    HuSprGrpTPLvlSet(lbl_1_bss_474, 0.0f);
    MdSingSprGrpAttrReset(lbl_1_bss_474, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
        tpLvl = MdSingLerp(0.0f, 1.0f, i, 30.0f);
        HuSprGrpTPLvlSet(lbl_1_bss_474, tpLvl);
    }
    HuSprGrpTPLvlSet(lbl_1_bss_474, 1.0f);
    HuPrcSleep(30);
}

s16 fn_1_28828(void)
{
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0x100000, 1);
    MdSingMainWinWait();
    MdSingMainWinClose();
    return 1;
}

s16 fn_1_28B78(void)
{
    s16 delay = 0;
    fn_1_28568();
    Hu3DZClearLayerSet(10);
    fn_1_25D48();
    fn_1_26DFC();
    MdSingSubWinMesSet(0x10020);
    while (1) {
        HuPrcVSleep();
        if (delay > 5) {
            HuSprBankSet(lbl_1_bss_1292[6], 4, 0);
            HuSprBankSet(lbl_1_bss_1292[6], 5, 0);
        }
        if (++delay < 10) {
            continue;
        }
        delay = 20;
        if (HuPadBtnDown[0] & PAD_TRIGGER_L) {
            HuAudFXPlay(1207);
            lbl_1_bss_48--;
            if (lbl_1_bss_48 < 0) {
                lbl_1_bss_48 = 1;
            }
            fn_1_26DFC();
            HuSprBankSet(lbl_1_bss_1292[6], 4, 1);
            delay = 0;
            continue;
        }
        if (HuPadBtnDown[0] & PAD_TRIGGER_R) {
            HuAudFXPlay(1207);
            lbl_1_bss_48++;
            if (lbl_1_bss_48 > 1) {
                lbl_1_bss_48 = 0;
            }
            fn_1_26DFC();
            HuSprBankSet(lbl_1_bss_1292[6], 5, 1);
            delay = 0;
            continue;
        }
        if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            if (lbl_1_bss_48 == 0) {
                if (lbl_1_bss_4A >= lbl_1_bss_47C[0] - 8) {
                    continue;
                }
                lbl_1_bss_4A++;
                MdSingIconPush(3);
                fn_1_26DFC();
                delay = 5;
                continue;
            }
            if (lbl_1_bss_4C >= lbl_1_bss_47C[1] - 8) {
                continue;
            }
            lbl_1_bss_4C++;
            MdSingIconPush(3);
            fn_1_26DFC();
            delay = 5;
            continue;
        }
        if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            if (lbl_1_bss_48 == 0) {
                if (lbl_1_bss_4A <= 0) {
                    continue;
                }
                lbl_1_bss_4A--;
                MdSingIconPush(2);
                fn_1_26DFC();
                delay = 5;
                continue;
            }
            if (lbl_1_bss_4C <= 0) {
                continue;
            }
            lbl_1_bss_4C--;
            MdSingIconPush(2);
            fn_1_26DFC();
            delay = 5;
            continue;
        }
        if (HuPadBtnDown[0] & PAD_BUTTON_A) {
            break;
        }
    }
    HuAudFXPlay(2);
    MdSingIconClose(2);
    MdSingIconClose(3);
    MdSingHelpWinClose();
    fn_1_25FD4();
    Hu3DLayerHookReset(10);
    MdSingTitleFadeOutStart();
    fn_1_282C0();
    return 1;
}

s16 fn_1_2987C(void)
{
    char buf[16];
    fn_1_24B1C(lbl_1_bss_3E);
    HuPrcSleep(30);
    do {
        HuPrcVSleep();
    } while (lbl_1_bss_3DC->objFunc != NULL);
    HuPrcSleep(30);
    if (lbl_1_bss_40 == 0) {
        Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[38], 0.0f, 10.0f, 0);
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[6], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
        Hu3DMotionShiftStartEndSet(lbl_1_bss_C->mdlId[0], 20.0f, 100.0f);
        MdSingMainWinMesSet(3, 0x100002, 1);
        HuPrcSleep(30);
        CharFXPlay(lbl_1_bss_22, 585);
        HuPrcSleep(150);
        MdSingMainWinWait();
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[0], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
        HuAudSStreamFadeOut(lbl_1_data_320[1], 1000);
    } else {
        HuAudSStreamFadeOut(lbl_1_data_320[1], 1000);
        Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[37], 0.0f, 10.0f, 0);
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[4], 0.0f, 10.0f, 0);
        HuPrcSleep(30);
        HuAudJinglePlay(39);
        CharFXPlay(lbl_1_bss_22, 573);
        fn_1_251D8();
        sprintf(buf, "%d", lbl_1_bss_40);
        MdSingMainWinInsertMesSet(3, (s32)buf, 0);
        MdSingMainWinMesSet(3, 0x100001, 1);
        HuPrcSleep(240);
        MdSingMainWinWait();
        fn_1_24FA8();
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[0], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
        HuPrcSleep(20);
    }
    return 1;
}

void fn_1_2A4F4(void)
{
    fn_1_25BF4();
    GWBankStarAdd(lbl_1_bss_40);
    if (SLSaveFlagGet() && SLSaveCheck()) {
        MdSingMainWinClose();
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        while (WipeCheck()) {
            HuPrcVSleep();
        }
        HuSprPriSet(lbl_1_bss_1292[8], 0, 5500);
        MdSingSprGrpAttrReset(lbl_1_bss_1292[8], HUSPR_ATTR_DISPOFF);
        HuPrcSleep(5);
        SLSaveModeExec(0);
        MdSingSprGrpAttrSet(lbl_1_bss_1292[8], HUSPR_ATTR_DISPOFF);
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 60);
        while (WipeCheck()) {
            HuPrcVSleep();
        }
    }
}

s16 fn_1_2A81C(void)
{
    MdSingMainWinMesSet(3, 0x100003, 1);
    if (MdSingMainWinChoiceGet(1) == 0) {
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[5], 0.0f, 20.0f, HU3D_MOTATTR_LOOP);
        MdSingMainWinMesSet(3, 0x100004, 1);
        MdSingMainWinWait();
        return -1;
    }
    return 0;
}

s16 fn_1_2AD60(void)
{
    s16 i;
    HU3D_MODELID mdlId;
    HuVecF pos[2] = {
        { 0.0f, 0.0f, 0.0f },
        { 350.0f, 0.0f, 1000.0f },
    };
    Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[6], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftStartEndSet(lbl_1_bss_C->mdlId[0], 20.0f, 100.0f);
    MdSingMainWinMesSet(3, 0x100005, 1);
    MdSingMainWinWait();
    Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[38], 0.0f, 10.0f, 0);
    HuPrcSleep(30);
    CharFXPlay(lbl_1_bss_22, 585);
    HuPrcSleep(150);
    MdSingTitleFadeOutStart();
    HuAudSStreamFadeOut(lbl_1_data_320[2], 1000);
    lbl_1_bss_40 = 0;
    fn_1_2A4F4();
    Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[0], 0.0f, 30.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_10->objFunc = MdSingCharFootStep;
    Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[36], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 120; i++) {
        HuPrcVSleep();
        mdlId = lbl_1_bss_10->mdlId[lbl_1_bss_22];
        MdSingModelMoveTurn(mdlId, &pos[0], &pos[1], i, 90.0f, 0.0f);
    }
    lbl_1_bss_10->objFunc = NULL;
    lbl_1_data_320[0] = HuAudSStreamPlay(5);
    MdSingHostAReactSet();
    MdSingMainWinMesSet(3, 0x100003, 1);
    if (MdSingMainWinChoiceGet(1) == 0) {
        Hu3DMotionShiftSet(lbl_1_bss_C->mdlId[0], lbl_1_bss_C->mtnId[5], 0.0f, 20.0f, HU3D_MOTATTR_LOOP);
        MdSingMainWinMesSet(3, 0x100004, 1);
        MdSingMainWinWait();
        return -1;
    }
    return 0;
}

static inline s16 GWMgCoinBonusGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoinBonus;
}

s16 fn_1_2C158(void)
{
    s16 i;
    HU3D_MODELID mdlId;
    s16 result = 0;
    HuVecF pos[2] = {
        { 0.0f, 0.0f, 0.0f },
        { 350.0f, 0.0f, 1000.0f },
    };
    if (GWMgCoinBonusGet(0) == -1) {
        result = fn_1_2AD60();
    } else {
        GWSinglePrizeSaveFlagSet();
        fn_1_28828();
        fn_1_28B78();
        fn_1_2987C();
        fn_1_2A4F4();
        lbl_1_bss_10->objFunc = MdSingCharFootStep;
        Hu3DMotionShiftSet(lbl_1_bss_10->mdlId[lbl_1_bss_22], lbl_1_bss_10->mtnId[36], 0.0f, 10.0f, HU3D_MOTATTR_LOOP);
        for (i = 0; i < 120; i++) {
            HuPrcVSleep();
            mdlId = lbl_1_bss_10->mdlId[lbl_1_bss_22];
            MdSingModelMoveTurn(mdlId, &pos[0], &pos[1], i, 90.0f, 0.0f);
        }
        lbl_1_bss_10->objFunc = NULL;
        lbl_1_data_320[0] = HuAudSStreamPlay(5);
        result = fn_1_2A81C();
    }
    return result;
}
