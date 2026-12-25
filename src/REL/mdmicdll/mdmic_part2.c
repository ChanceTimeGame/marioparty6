/* Part 2: 0x19134-0x254B0 */

void MdMicHandicapSelectStart(OMOBJ *obj)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[lbl_1_bss_9DC.handicapCursor].charNo].mdlId, &pos);
    MdMicIconOpen(2, &pos, 0.0f, -80.0f);
    MdMicIconOpen(3, &pos, 0.0f, 80.0f);
    pos.x = 0.0f;
    switch (lbl_1_bss_9DC.playerNum) {
        case 2:
            MdMicIconOpen(4, &pos, -100.0f, 0.0f);
            MdMicIconOpen(5, &pos, 100.0f, 0.0f);
            break;
        case 3:
            MdMicIconOpen(4, &pos, -140.0f, 0.0f);
            MdMicIconOpen(5, &pos, 140.0f, 0.0f);
            break;
        case 4:
            MdMicIconOpen(4, &pos, -180.0f, 0.0f);
            MdMicIconOpen(5, &pos, 180.0f, 0.0f);
            break;
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicHandicapSelect;
    MdMicPanelStatSet(1);
}

void MdMicHandicapSelectEnd(OMOBJ *obj)
{
    MdMicIconClose(2);
    MdMicIconClose(3);
    MdMicIconClose(4);
    MdMicIconClose(5);
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicHandicapOpen(OMOBJ *obj)
{
    s16 i;

    lbl_1_bss_9DC.handicapCursor = 0;
    if (obj->work[0]++ > 10) {
        for (i = 0; i < lbl_1_bss_9DC.playerNum; i++) {
            lbl_1_bss_9A4[i].handicap = 0;
            MdMicIconBOn(i, lbl_1_bss_9A4[i].handicap);
        }
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapMoveIn(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;

    lbl_1_bss_9DC.handicapCursor = 0;
    for (i = 0, player = lbl_1_bss_9A4; i < lbl_1_bss_9DC.playerNum; i++, player++) {
        switch (lbl_1_bss_9DC.playerNum) {
            case 2:
                pos.x = lbl_1_data_8BC[i + 46].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 46].z;
                break;
            case 3:
                pos.x = lbl_1_data_8BC[i + 77].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 77].z;
                break;
            case 4:
                pos.x = lbl_1_data_8BC[i + 45].x;
                pos.y = 175.0f;
                pos.z = lbl_1_data_8BC[i + 45].z;
                break;
        }
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &pos, 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapMoveOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;
    HuVecF pos;

    for (i = 0, player = lbl_1_bss_9A4; i < lbl_1_bss_9DC.playerNum; i++, player++) {
        switch (lbl_1_bss_9DC.playerNum) {
            case 2:
                pos.x = lbl_1_data_8BC[i + 46].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 46].z;
                break;
            case 3:
                pos.x = lbl_1_data_8BC[i + 77].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 77].z;
                break;
            case 4:
                pos.x = lbl_1_data_8BC[i + 45].x;
                pos.y = 125.0f;
                pos.z = lbl_1_data_8BC[i + 45].z;
                break;
        }
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &pos, 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicHandicapClose(OMOBJ *obj)
{
    s16 i;

    if (obj->work[0] == 0) {
        for (i = 0; i < lbl_1_bss_9DC.playerNum; i++) {
            MdMicIconBOff(i);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemMoveIn(OMOBJ *obj)
{
    MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10, &lbl_1_data_8BC[0], 2.25f);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPanelOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
        MdMicIconDOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPanelOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
        MdMicIconDOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemMoveOut(OMOBJ *obj)
{
    MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10, &lbl_1_data_8BC[37], 1.5f);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndA(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicPlayerOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
            if (player->com == 0) {
                MdMicIconAOff(i);
                MdMicIconBOff(i);
            }
        }
    }
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0) {
            MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
        }
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicPlayerOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
            if (player->com == 0) {
                MdMicIconAOff(i);
                MdMicIconBOff(i);
            }
        }
    }
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        if (player->com == 0) {
            MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
        }
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndB(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicStepEndC(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicTimePanelOut(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicDescFadeOutStart();
        MdMicTimeOff();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        MdMicPlayerAppear();
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTimePanelOutAll(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicPicFadeOut();
        MdMicTimeOff();
        for (i = 0; i < 4; i++) {
            MdMicIconAOff(i);
        }
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    for (i = 0, player = lbl_1_bss_9A4; i < 4; i++, player++) {
        MdMicPanelSpinOut((s16)player->charNo, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicStepEndD(OMOBJ *obj)
{
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

/* the team whose first member is a computer player cannot be chosen */
void MdMicTeamSelect(OMOBJ *obj)
{
    HuVecF rot;
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0]++ > 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            do {
                lbl_1_bss_9DC.teamNo--;
                if (lbl_1_bss_9DC.teamNo < 0) {
                    lbl_1_bss_9DC.teamNo = 3;
                }
            } while (lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].com != 0);
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdMicIconPush(4);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            do {
                lbl_1_bss_9DC.teamNo++;
                if (lbl_1_bss_9DC.teamNo >= 4) {
                    lbl_1_bss_9DC.teamNo = 0;
                }
            } while (lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].com != 0);
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdMicIconPush(5);
        }
    }
    if (obj->work[0] < 10) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            Hu3DModelRotGet(lbl_1_bss_29C[player->charNo].mdlId, &rot);
            if (obj->work[1]) {
                rot.y += 18.0f;
                if (rot.y > 90.0f) {
                    Hu3DModelPosSetV(lbl_1_bss_29C[player->charNo].mdlId, &lbl_1_data_8BC[i + 49]);
                }
            } else {
                rot.y -= 18.0f;
                if (rot.y < -90.0f) {
                    Hu3DModelPosSetV(lbl_1_bss_29C[player->charNo].mdlId, &lbl_1_data_8BC[i + 49]);
                }
            }
            Hu3DModelRotSetV(lbl_1_bss_29C[player->charNo].mdlId, &rot);
        }
    } else {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            Hu3DModelRotGet(lbl_1_bss_29C[player->charNo].mdlId, &rot);
            rot.y = 0.0f;
            Hu3DModelRotSetV(lbl_1_bss_29C[player->charNo].mdlId, &rot);
        }
    }
}

void MdMicTeamSelectStart(OMOBJ *obj)
{
    HuVecF pos;

    Hu3DModelPosGet(lbl_1_bss_29C[lbl_1_bss_9A4[0].charNo].mdlId, &pos);
    pos.x = 0.0f;
    MdMicIconOpen(4, &pos, -210.0f, 0.0f);
    MdMicIconOpen(5, &pos, 210.0f, 0.0f);
    obj->work[0] = 10;
    obj->objFunc = MdMicTeamSelect;
    MdMicPanelStatSet(1);
}

void MdMicTeamSelectEnd(OMOBJ *obj)
{
    MdMicIconClose(4);
    MdMicIconClose(5);
    obj->objFunc = NULL;
    MdMicPanelStatSet(1);
}

void MdMicTeamOpen(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    lbl_1_bss_9DC.teamNo = 0;
    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[i];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 1, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 2, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 3, player->charNo, 1);
        }
        MdMicIconDOn();
    }
    for (i = 0; i < 4; i++) {
        MdMicPanelMove((s16)lbl_1_bss_9A4[i].charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 49], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamReset(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[i];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 1);
            MdMicPanelAnimSet(player->charNo, 2, player->charNo, 1);
        }
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 49], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamDecide(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        for (i = 0; i < 4; i++) {
            player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
            MdMicPanelAnimSet(player->charNo, 0, player->charNo, 3);
        }
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][0]].charNo, 2, 25, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][1]].charNo, 2, 26, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][2]].charNo, 2, 26, -1);
        MdMicPanelAnimSet(lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][3]].charNo, 2, 26, -1);
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[lbl_1_data_4[lbl_1_bss_9DC.teamNo][i]];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 53], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicTeamClose(OMOBJ *obj)
{
    s16 i;
    MDMIC_PLAYER *player;

    if (obj->work[0] == 0) {
        MdMicIconDOff();
    }
    for (i = 0; i < 4; i++) {
        player = &lbl_1_bss_9A4[i];
        MdMicPanelMove((s16)player->charNo, obj->work[0], 10, &lbl_1_data_8BC[i + 25], 1.25f);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemFocus(s16 no)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[no + 11];
    HuVecF vec;

    Hu3DModelPosGet(panel->mdlId, &vec);
    if (lbl_1_bss_9DC.modeNo == 1) {
        MdMicSmoothV(&vec, &lbl_1_data_8BC[no + 7], 5.0f);
    } else {
        MdMicSmoothV(&vec, &lbl_1_data_8BC[no + 72], 5.0f);
    }
    Hu3DModelPosSetV(panel->mdlId, &vec);
    if (panel->time++ > 30) {
        panel->time = 35;
        Hu3DModelRotGet(panel->mdlId, &vec);
        vec.y += 3.0f;
        if (vec.y >= 360.0f) {
            vec.y -= 360.0f;
        }
        Hu3DModelRotSetV(panel->mdlId, &vec);
    }
    Hu3DModelScaleGet(panel->mdlId, &vec);
    vec.y = vec.x = MdMicSmooth(vec.x, 2.25f, 5.0f);
    Hu3DModelScaleSetV(panel->mdlId, &vec);
    Hu3DModelLayerSet(panel->mdlId, 2);
}

void MdMicItemUnfocus(s16 no)
{
    MDMIC_MODEL *panel = &lbl_1_bss_29C[no + 11];

    if (lbl_1_bss_9DC.modeNo == 1) {
        Hu3DModelPosSetV(panel->mdlId, &lbl_1_data_8BC[no + 1]);
    } else {
        Hu3DModelPosSetV(panel->mdlId, &lbl_1_data_8BC[no + 67]);
    }
    Hu3DModelRotSet(panel->mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(panel->mdlId, 1.25f, 1.25f, 1.0f);
    panel->time = 0;
    Hu3DModelLayerSet(panel->mdlId, 1);
}

/* mode 1: the three courses of the action game, otherwise the five minigames */
void MdMicItemSelect(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0]++ >= 10) {
        if (HuPadDStkRep[0] & PAD_BUTTON_LEFT) {
            lbl_1_bss_9DC.itemNo--;
            if (lbl_1_bss_9DC.itemNo < 0) {
                lbl_1_bss_9DC.itemNo += num;
            }
            obj->work[0] = 0;
            obj->work[1] = 0;
            MdMicIconPush(0);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
            }
        } else if (HuPadDStkRep[0] & PAD_BUTTON_RIGHT) {
            lbl_1_bss_9DC.itemNo++;
            if (lbl_1_bss_9DC.itemNo >= num) {
                lbl_1_bss_9DC.itemNo -= num;
            }
            obj->work[0] = 0;
            obj->work[1] = 1;
            MdMicIconPush(1);
            if (lbl_1_bss_9DC.modeNo == 2) {
                MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
            }
        }
    }
    for (i = 0; i < num; i++) {
        if (i == lbl_1_bss_9DC.itemNo) {
            if (lbl_1_data_CA2[i] == 0) {
                MdMicTimeOff();
            } else {
                MdMicTimeSet(lbl_1_data_CB4[i], lbl_1_bss_29C[i + 11].mdlId);
            }
            MdMicItemFocus(i);
        } else {
            MdMicItemUnfocus(i);
        }
    }
}

void MdMicItemSelectStart(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    for (i = 0; i < num; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
    }
    if (lbl_1_bss_9DC.modeNo == 1) {
        MdMicIconOpen(0, &lbl_1_data_8BC[0], -200.0f, 0.0f);
        MdMicIconOpen(1, &lbl_1_data_8BC[0], 200.0f, 0.0f);
    } else {
        MdMicIconOpen(0, &lbl_1_data_8BC[0], -210.0f, 0.0f);
        MdMicIconOpen(1, &lbl_1_data_8BC[0], 210.0f, 0.0f);
    }
    obj->work[0] = 10;
    obj->objFunc = MdMicItemSelect;
    MdMicPanelStatSet(1);
}

void MdMicItemRotReset(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        MdMicIconClose(0);
        MdMicIconClose(1);
    }
    for (i = 0; i < num; i++) {
        lbl_1_bss_29C[i + 11].time = 0;
        MdMicPanelRotReset(i + 11, 0.0f, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

s16 lbl_1_data_F56[5] = { 665, 666, 667, 669, 670 };

static inline int MdMicMgNoGet(void)
{
    return GwSystem.mgNo + 601;
}

void MdMicItemOpen(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        lbl_1_bss_9DC.itemNo = 0;
        if (lbl_1_bss_9DC.modeNo == 2 && lbl_1_bss_28 == 1) {
            for (i = 0; i < 5; i++) {
                if (lbl_1_data_F56[i] == MdMicMgNoGet()) {
                    break;
                }
            }
            if (i < 5) {
                lbl_1_bss_9DC.itemNo = i;
            }
        } else if (lbl_1_bss_9DC.modeNo == 1 && lbl_1_bss_28 == 1) {
            lbl_1_bss_9DC.itemNo = GWSubGameNoGet();
        }
    }
    if (obj->work[0] == 0) {
        for (i = 0; i < num; i++) {
            if (lbl_1_bss_9DC.modeNo == 1) {
                MdMicPanelAnimSetAll(i + 11, i + 15);
                if (lbl_1_data_CA2[i] == 0) {
                    MdMicPanelAnimSet(i + 11, 2, 27, -1);
                    MdMicPanelAnimSet(i + 11, 3, 27, -1);
                }
            } else {
                MdMicPanelAnimSetAll(i + 11, i + 20);
                if (lbl_1_data_CA8[i] == 0) {
                    MdMicPanelAnimSet(i + 11, 2, 28, -1);
                    MdMicPanelAnimSet(i + 11, 3, 28, -1);
                }
            }
        }
    }
    for (i = 0; i < num; i++) {
        if (lbl_1_bss_9DC.modeNo == 1) {
            MdMicPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_8BC[i + 1], 1.25f);
        } else {
            MdMicPanelSpinIn(i + 11, obj->work[0], 10, &lbl_1_data_8BC[i + 67], 1.25f);
        }
    }
    if (obj->work[0]++ > 10) {
        Hu3DZClearLayerSet(2);
        if (lbl_1_bss_9DC.modeNo == 2) {
            MdMicDescFadeIn(lbl_1_bss_9DC.itemNo + 3);
        } else if (lbl_1_bss_28 == 1 && lbl_1_bss_44 == 0) {
            lbl_1_bss_44 = 1;
            MdMicDescFadeIn(lbl_1_bss_9DC.modeNo);
        }
        lbl_1_bss_28 = 0;
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemSpinOut(OMOBJ *obj)
{
    if (obj->work[0] == 0) {
        MdMicTimeOff();
    }
    MdMicPanelSpinOut(lbl_1_bss_9DC.itemNo + 11, obj->work[0], 10);
    if (obj->work[0]++ > 10) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemDecide(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    for (i = 0; i < num; i++) {
        if (i != lbl_1_bss_9DC.itemNo) {
            MdMicPanelSpinOut(i + 11, obj->work[0], 10);
        }
    }
    if (obj->work[0] >= 10) {
        if (lbl_1_bss_9DC.modeNo == 1) {
            MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0] - 10, 10, &lbl_1_data_8BC[0], 2.25f);
        } else {
            MdMicPanelMove(lbl_1_bss_9DC.itemNo + 11, obj->work[0] - 10, 10, &lbl_1_data_8BC[37], 1.25f);
        }
    }
    if (obj->work[0] == 20) {
        Hu3DLayerHookReset(2);
        lbl_1_bss_9DC.modeNo == 2;
    }
    if (obj->work[0]++ > 20) {
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicItemClose(OMOBJ *obj)
{
    s16 i;
    s16 num;

    if (lbl_1_bss_9DC.modeNo == 1) {
        num = 3;
    } else {
        num = 5;
    }
    if (obj->work[0] == 0) {
        lbl_1_bss_9DC.modeNo == 2;
        MdMicTimeOff();
    }
    for (i = 0; i < num; i++) {
        MdMicPanelSpinOut(i + 11, obj->work[0], 10);
    }
    if (obj->work[0]++ > 10) {
        Hu3DLayerHookReset(2);
        obj->objFunc = NULL;
        MdMicPanelStatSet(1);
    }
}

void MdMicAllKill(void)
{
    MdMicStageKill(lbl_1_bss_4);
    MdMicPicKill(lbl_1_bss_8);
    MdMicHostKill(lbl_1_bss_C);
    MdMicCharMdlKill(lbl_1_bss_14);
    MdMicInfoWinKill();
    MdMicMarkerObjKill(lbl_1_bss_1C[0]);
    MdMicDescWinKill();
    fn_1_3BE34();
    MdMicPanelKill();
    MdMicWinKill();
    MdMicLightKill();
    MdMicCameraKill();
}

void MdMicExitWait(OMOBJ *obj)
{
    if (!WipeCheck()) {
        MdMicAllKill();
        omOvlReturnEx(1, 1);
    }
}

void MdMicExitCheck(OMOBJ *obj)
{
    if (omSysExitReq) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        obj->objFunc = MdMicExitWait;
    }
}

void MdMicMainProc(void)
{
    s16 result = 0;

    result = fn_1_34C78(0);
    if (lbl_1_data_0 != -1) {
        HuAudSStreamFadeOut(lbl_1_data_0, 1000);
        lbl_1_data_0 = -1;
    }
    switch (result) {
        case 0:
        case 1:
            _ClearFlag(0x30001);
            _ClearFlag(0x30004);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
        case 2:
        case 3:
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            while (WipeCheck()) {
                HuPrcVSleep();
            }
            break;
    }
    MdMicAllKill();
    if (result == 2) {
        MdMicOvlGoto();
    } else {
        MgPauseExitF = 0;
        MdMicARamFree();
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void MdMicInit(void)
{
    lbl_1_bss_0 = omInitObjMan(27, 0x2000);
    omGameSysInit(lbl_1_bss_0);
    MdMicCameraInit(fn_1_25550);
    MdMicLightInit();
    MdMicWinInit();
    MdMicShadowInit();
    MdMicSprInit();
    MdMicPanelInit();
    MdMicTimeInit();
    fn_1_3B3E4(lbl_1_bss_0);
    MdMicDescWinCreate();
    lbl_1_bss_4 = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 4, -1, MdMicStageCreate);
    lbl_1_bss_8 = omAddObjEx(lbl_1_bss_0, 0x1000, 2, 4, -1, MdMicPicCreate);
    lbl_1_bss_C = omAddObjEx(lbl_1_bss_0, 0x1000, 1, 4, -1, MdMicHostCreate);
    lbl_1_bss_14 = omAddObjEx(lbl_1_bss_0, 0x1000, 16, 32, -1, MdMicCharMdlCreate);
    lbl_1_bss_18 = omAddObjEx(lbl_1_bss_0, 0x1000, 0, 0, -1, MdMicIconInit);
    lbl_1_bss_1C[0] = omAddObjEx(lbl_1_bss_0, 0x1000, 4, 1, -1, MdMicMarkerObjInit);
    HuPrcChildCreate(MdMicMainProc, 0x3000, 0x3000, 0, lbl_1_bss_0);
}

void ObjectSetup(void)
{
    OSReport("\n-----===== MARIO PARTY 6 :: MICROPHONE MODE =====-----\n\n");
    MdMicARamDump();
    MgInstExitF = 0;
    MgPauseExitF = 0;
    MgExitReq = 0;
    MdMicUnlockInit();
    lbl_1_bss_28 = omovlevtno;
    lbl_1_bss_2A = omovlstat;
    _ClearFlag(0x30001);
    _ClearFlag(0x30004);
    MdMicInit();
}
