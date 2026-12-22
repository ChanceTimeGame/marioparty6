/* The score board: each player's rank, score and minigame points, and the records (0xBC00 to 0xEC20) */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/audio.h"
#include "string.h"

/* called unprototyped */
void fn_1_9AAC();

static inline s32 MgScoreGet(s16 playerNo)
{
    return GwPlayer[playerNo].mgScore;
}

s16 lbl_1_bss_BC; /* state of the count-up and of the rank change */
OMOBJ *lbl_1_bss_B8;

s32 lbl_1_data_5D8 = DATANUM(DATA_mgmdecathlon, 5);
HuVecF lbl_1_data_5DC[4] = {
    { 82.0f, 395.0f, -290.0f },
    { 82.0f, 335.0f, -290.0f },
    { 82.0f, 275.0f, -290.0f },
    { 82.0f, 215.0f, -290.0f },
};
s32 lbl_1_data_60C[4] = {
    DATANUM(DATA_mgmdecathlon, 16), DATANUM(DATA_mgmdecathlon, 17), DATANUM(DATA_mgmdecathlon, 18), DATANUM(DATA_mgmdecathlon, 19),
};
HuVecF lbl_1_data_61C[4] = {
    { -215.0f, 400.0f, -290.0f },
    { -215.0f, 340.0f, -290.0f },
    { -215.0f, 280.0f, -290.0f },
    { -215.0f, 220.0f, -290.0f },
};
s32 lbl_1_data_64C[14] = {
    DATANUM(DATA_mgmdecathlon, 20), DATANUM(DATA_mgmdecathlon, 21), DATANUM(DATA_mgmdecathlon, 22), DATANUM(DATA_mgmdecathlon, 23), DATANUM(DATA_mgmdecathlon, 24), DATANUM(DATA_mgmdecathlon, 25), DATANUM(DATA_mgmdecathlon, 26), DATANUM(DATA_mgmdecathlon, 27), DATANUM(DATA_mgmdecathlon, 28), DATANUM(DATA_mgmdecathlon, 29), DATANUM(DATA_mgmdecathlon, 30), DATANUM(DATA_mgmdecathlon, 29), DATANUM(DATA_mgmdecathlon, 29), DATANUM(DATA_mgmdecathlon, 29),
};
HuVecF lbl_1_data_684[4] = {
    { -135.0f, 400.0f, -290.0f },
    { -135.0f, 340.0f, -290.0f },
    { -135.0f, 280.0f, -290.0f },
    { -135.0f, 220.0f, -290.0f },
};
s32 lbl_1_data_6B4[10] = {
    DATANUM(DATA_mgmdecathlon, 6), DATANUM(DATA_mgmdecathlon, 7), DATANUM(DATA_mgmdecathlon, 8), DATANUM(DATA_mgmdecathlon, 9), DATANUM(DATA_mgmdecathlon, 10), DATANUM(DATA_mgmdecathlon, 11), DATANUM(DATA_mgmdecathlon, 12), DATANUM(DATA_mgmdecathlon, 13), DATANUM(DATA_mgmdecathlon, 14), DATANUM(DATA_mgmdecathlon, 15),
};
float lbl_1_data_6DC[5] = { -85.0f, -55.0f, -25.0f, 5.0f, 35.0f };
float lbl_1_data_6F0[4] = { 395.0f, 335.0f, 275.0f, 215.0f };
float lbl_1_data_700 = -290.0f;
float lbl_1_data_704[4] = { 130.0f, 160.0f, 190.0f, 220.0f };
float lbl_1_data_714[4] = { 395.0f, 335.0f, 275.0f, 215.0f };
float lbl_1_data_724 = -290.0f;

void fn_1_BC00(void)
{
    MGD_BOARD *board;
    OMOBJ *obj;
    s16 i;
    s16 j;
    s16 k;

    lbl_1_bss_B8 = obj = omAddObjEx(lbl_1_bss_C0, 0x1100, 0, 0, OM_GRP_NONE, fn_1_C6C8);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MGD_BOARD) * 4, HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(MGD_BOARD) * 4);
    board = obj->data;
    for (i = 0; i < 4; i++) {
        board[0].rankMdl[i] = Hu3DModelCreateData(lbl_1_data_60C[i]);
        Hu3DModelCameraSet(board[0].rankMdl[i], 1);
        Hu3DModelLayerSet(board[0].rankMdl[i], 2);
    }
    board[0].charMdl = Hu3DModelCreateData(lbl_1_data_64C[fn_1_9744(0)]);
    Hu3DModelCameraSet(board[0].charMdl, 1);
    Hu3DModelLayerSet(board[0].charMdl, 2);
    for (i = 0; i < 10; i++) {
        board[0].scoreMdl[0][i] = Hu3DModelCreateData(lbl_1_data_6B4[i]);
        Hu3DModelCameraSet(board[0].scoreMdl[0][i], 1);
        Hu3DModelLayerSet(board[0].scoreMdl[0][i], 2);
    }
    for (i = 1; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            board[0].scoreMdl[i][j] = Hu3DModelLink(board[0].scoreMdl[0][j]);
            Hu3DModelCameraSet(board[0].scoreMdl[i][j], 1);
            Hu3DModelLayerSet(board[0].scoreMdl[i][j], 2);
        }
    }
    board[0].plusMdl = Hu3DModelCreateData(lbl_1_data_5D8);
    Hu3DModelCameraSet(board[0].plusMdl, 1);
    Hu3DModelLayerSet(board[0].plusMdl, 2);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            board[0].pointMdl[i][j] = Hu3DModelLink(board[0].scoreMdl[0][j]);
            Hu3DModelCameraSet(board[0].pointMdl[i][j], 1);
            Hu3DModelLayerSet(board[0].pointMdl[i][j], 2);
        }
    }
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            board[i].rankMdl[j] = Hu3DModelLink(board[0].rankMdl[j]);
            Hu3DModelCameraSet(board[i].rankMdl[j], 1);
            Hu3DModelLayerSet(board[i].rankMdl[j], 2);
        }
        board[i].charMdl = Hu3DModelCreateData(lbl_1_data_64C[fn_1_9744(i)]);
        Hu3DModelCameraSet(board[i].charMdl, 1);
        Hu3DModelLayerSet(board[i].charMdl, 2);
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 10; k++) {
                board[i].scoreMdl[j][k] = Hu3DModelLink(board[0].scoreMdl[0][k]);
                Hu3DModelCameraSet(board[i].scoreMdl[j][k], 1);
                Hu3DModelLayerSet(board[i].scoreMdl[j][k], 2);
            }
        }
        board[i].plusMdl = Hu3DModelLink(board[0].plusMdl);
        Hu3DModelCameraSet(board[i].plusMdl, 1);
        Hu3DModelLayerSet(board[i].plusMdl, 2);
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 10; k++) {
                board[i].pointMdl[j][k] = Hu3DModelLink(board[0].scoreMdl[0][k]);
                Hu3DModelCameraSet(board[i].pointMdl[j][k], 1);
                Hu3DModelLayerSet(board[i].pointMdl[j][k], 2);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        fn_1_D518(i, i);
    }
    for (i = 0; i < 4; i++) {
        fn_1_D788(i);
    }
    for (i = 0; i < 4; i++) {
        fn_1_DAEC(i);
    }
    fn_1_C344(FALSE);
    fn_1_DCF8();
    lbl_1_bss_BC = 0;
}

void fn_1_C2FC(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        fn_1_D788(i);
    }
    fn_1_DCF8();
}

void fn_1_C344(s16 dispF)
{
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (dispF) {
            Hu3DModelAttrReset(board[i].plusMdl, HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(board[i].plusMdl, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_C3DC(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        fn_1_D788(i);
    }
    HuAudFXPlay(1242);
}

void fn_1_C428(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        fn_1_DAEC(i);
    }
}

void fn_1_C46C(void)
{
    lbl_1_bss_BC = 1;
    lbl_1_bss_B8->work[0] = lbl_1_bss_B8->work[1] = lbl_1_bss_B8->work[2] = lbl_1_bss_B8->work[3] = 0;
}

void fn_1_C4C4(void)
{
    lbl_1_bss_BC = 4;
    lbl_1_bss_B8->work[0] = lbl_1_bss_B8->work[1] = lbl_1_bss_B8->work[2] = lbl_1_bss_B8->work[3] = 0;
}

s16 fn_1_C51C(void)
{
    if (lbl_1_bss_BC == 0) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_C540(void)
{
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (board[i].rank < board[i].prevRank) {
            fn_1_9AAC(i, TRUE);
        }
        if (board[i].rank > board[i].prevRank) {
            fn_1_9AAC(i, FALSE);
        }
    }
}

void fn_1_C5FC(void)
{
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (board[i].rank < board[i].prevRank) {
            omVibrate(i, 20, 7, 3);
        }
        if (board[i].rank > board[i].prevRank) {
            omVibrate(i, 20, 7, 3);
        }
    }
}

void fn_1_C6C8(OMOBJ *obj)
{
    HuVecF pos;
    s16 i;
    MGD_BOARD *board = obj->data;
    s16 num;

    switch (lbl_1_bss_BC) {
        case 0:
            break;
        case 1:
            lbl_1_bss_BC = 2;
            for (i = 0; i < 4; i++) {
                if (MgModeWorkInt[i] > 0) {
                    lbl_1_data_C78[i] = HuAudFXPlay(1243);
                    break;
                }
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                if (MgModeWorkInt[i] > 10) {
                    MgModeScore[i] += 10;
                    MgModeWorkInt[i] -= 10;
                } else {
                    MgModeScore[i] += MgModeWorkInt[i];
                    MgModeWorkInt[i] = 0;
                }
                fn_1_D788(i);
            }
            num = 1;
            for (i = 0; i < 4; i++) {
                if (MgModeWorkInt[i] > 0) {
                    num = 0;
                }
            }
            if (num) {
                lbl_1_bss_BC = 3;
                if (lbl_1_data_C78[0] >= 0) {
                    HuAudFXStop(lbl_1_data_C78[0]);
                    lbl_1_data_C78[0] = -1;
                }
                if (lbl_1_data_C78[1] >= 0) {
                    HuAudFXStop(lbl_1_data_C78[1]);
                    lbl_1_data_C78[1] = -1;
                }
                if (lbl_1_data_C78[2] >= 0) {
                    HuAudFXStop(lbl_1_data_C78[2]);
                    lbl_1_data_C78[2] = -1;
                }
                if (lbl_1_data_C78[3] >= 0) {
                    HuAudFXStop(lbl_1_data_C78[3]);
                    lbl_1_data_C78[3] = -1;
                }
            }
            break;
        case 3:
            for (i = 0; i < 4; i++) {
                fn_1_D788(i);
            }
            lbl_1_bss_BC = 0;
            break;
        case 4:
            fn_1_DFB0();
            for (i = 0, num = 0; i < 4; i++) {
                if (board[i].nextPos != board[i].pos) {
                    num++;
                }
            }
            if (obj->work[0] < 80 && num != 0) {
                for (i = 0; i < 4; i++) {
                    fn_1_DAEC(i);
                }
                if (obj->work[0] % 20 == 0) {
                    num = obj->work[0] / 20;
                    num = 3 - num;
                    for (i = 0; i < 4; i++) {
                        if (num == board[i].pos && board[i].pos != board[i].nextPos) {
                            fn_1_DB94(i);
                        }
                    }
                }
                obj->work[0]++;
            } else {
                lbl_1_bss_BC = 5;
                if (num == 0) {
                    lbl_1_bss_BC = 6;
                }
                obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
            }
            break;
        case 5:
            num = 0;
            for (i = 0; i < 4; i++) {
                if (board[i].nextPos != board[i].pos) {
                    num++;
                    Hu3DModelPosGet(board[i].charMdl, &pos);
                    if (board[i].nextPos > board[i].pos) {
                        if (obj->work[i] == 0) {
                            if (30.0f + lbl_1_data_684[board[i].pos].x > pos.x) {
                                pos.x += 5.0f;
                            }
                            if (30.0f + lbl_1_data_684[board[i].pos].x <= pos.x) {
                                pos.x = 30.0f + lbl_1_data_684[board[i].pos].x;
                                obj->work[i]++;
                            }
                        } else if (obj->work[i] == 1) {
                            if (lbl_1_data_684[board[i].nextPos].y < pos.y) {
                                pos.y -= 5.0f;
                            }
                            if (lbl_1_data_684[board[i].nextPos].y >= pos.y) {
                                pos.y = lbl_1_data_684[board[i].nextPos].y;
                                obj->work[i]++;
                            }
                        } else if (obj->work[i] == 2) {
                            if (lbl_1_data_684[board[i].nextPos].x < pos.x) {
                                pos.x -= 5.0f;
                            }
                            if (lbl_1_data_684[board[i].nextPos].x >= pos.x) {
                                pos.x = lbl_1_data_684[board[i].nextPos].x;
                                obj->work[i] = 0;
                                board[i].prevPos = board[i].pos;
                                board[i].pos = board[i].nextPos;
                            }
                        }
                    }
                    if (board[i].nextPos < board[i].pos) {
                        if (obj->work[i] == 0) {
                            if (lbl_1_data_684[board[i].pos].x - 30.0f < pos.x) {
                                pos.x -= 5.0f;
                            }
                            if (lbl_1_data_684[board[i].pos].x - 30.0f >= pos.x) {
                                pos.x = lbl_1_data_684[board[i].pos].x - 30.0f;
                                obj->work[i]++;
                            }
                        } else if (obj->work[i] == 1) {
                            if (lbl_1_data_684[board[i].nextPos].y > pos.y) {
                                pos.y += 5.0f;
                            }
                            if (lbl_1_data_684[board[i].nextPos].y <= pos.y) {
                                pos.y = lbl_1_data_684[board[i].nextPos].y;
                                obj->work[i]++;
                            }
                        } else if (obj->work[i] == 2) {
                            if (lbl_1_data_684[board[i].nextPos].x > pos.x) {
                                pos.x += 5.0f;
                            }
                            if (lbl_1_data_684[board[i].nextPos].x <= pos.x) {
                                pos.x = lbl_1_data_684[board[i].nextPos].x;
                                obj->work[i] = 0;
                                board[i].prevPos = board[i].pos;
                                board[i].pos = board[i].nextPos;
                            }
                        }
                    }
                    Hu3DModelPosSetV(board[i].charMdl, &pos);
                }
            }
            if (num == 0) {
                lbl_1_bss_BC = 6;
                obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
            }
            break;
        case 6: {
            s16 changeNum;
            for (i = 0, changeNum = 0; i < 4; i++) {
                if (board[i].nextPos != board[i].pos) {
                    changeNum++;
                }
                if (board[i].nextRank != board[i].rank) {
                    changeNum++;
                }
            }
            if (obj->work[0] < 60 && changeNum != 0) {
                if (obj->work[0] % 15 == 0) {
                    num = obj->work[0] / 15;
                    num = 3 - num;
                    for (i = 0; i < 4; i++) {
                        if (num == board[i].pos) {
                            fn_1_D788(i);
                            fn_1_DAEC(i);
                            fn_1_DE84(i);
                            if (board[i].nextRank != board[i].rank) {
                                HuAudFXPlay(1244);
                            }
                        }
                    }
                }
                obj->work[0]++;
            } else {
                fn_1_DCF8();
                lbl_1_bss_BC = 0;
                obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
                fn_1_C5FC();
            }
            break;
        }
        default:
            lbl_1_bss_BC = 0;
            break;
    }
}

/* the previous rank of the player at each position */
void fn_1_D484(s16 *rank)
{
    s16 order[4];
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;

    fn_1_E058(order, rank);
    for (i = 0; i < 4; i++) {
        rank[i] = board[order[i]].prevRank;
    }
}

void fn_1_D518(s16 playerNo, s16 posNo)
{
    HuVecF pos;
    s16 i;
    s16 j;
    MGD_BOARD *board = lbl_1_bss_B8->data;

    board[playerNo].prevPos = board[playerNo].pos;
    board[playerNo].pos = posNo;
    board[playerNo].nextPos = posNo;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosSetV(board[playerNo].rankMdl[i], &lbl_1_data_61C[posNo]);
    }
    Hu3DModelPosSetV(board[playerNo].charMdl, &lbl_1_data_684[posNo]);
    pos.y = lbl_1_data_6F0[posNo];
    pos.z = lbl_1_data_700;
    for (i = 0; i < 5; i++) {
        pos.x = lbl_1_data_6DC[i];
        for (j = 0; j < 10; j++) {
            Hu3DModelPosSetV(board[playerNo].scoreMdl[i][j], &pos);
        }
    }
    Hu3DModelPosSetV(board[playerNo].plusMdl, &lbl_1_data_5DC[posNo]);
    pos.y = lbl_1_data_714[posNo];
    pos.z = lbl_1_data_724;
    for (i = 0; i < 4; i++) {
        pos.x = lbl_1_data_704[i];
        for (j = 0; j < 10; j++) {
            Hu3DModelPosSetV(board[playerNo].pointMdl[i][j], &pos);
        }
    }
}

void fn_1_D788(s16 playerNo)
{
    s16 digit[5];
    s16 i;
    s16 j;
    s16 value;
    MGD_BOARD *board = lbl_1_bss_B8->data;

    value = MgModeScore[playerNo];
    for (i = 0; i < 5; i++) {
        digit[4 - i] = value % 10;
        if (value <= 0) {
            digit[4 - i] = -1;
        } else {
            value -= digit[4 - i];
            value /= 10;
        }
    }
    if (digit[4] < 0) {
        digit[4] = 0;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            if (j == digit[i]) {
                Hu3DModelAttrReset(board[playerNo].scoreMdl[i][j], HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(board[playerNo].scoreMdl[i][j], HU3D_ATTR_DISPOFF);
            }
        }
    }
    value = MgModeWorkInt[playerNo];
    for (i = 0; i < 4; i++) {
        digit[3 - i] = value % 10;
        if (value <= 0) {
            digit[3 - i] = -1;
        } else {
            value -= digit[3 - i];
            value /= 10;
        }
    }
    if (digit[3] < 0) {
        digit[3] = 0;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            if (j == digit[i]) {
                Hu3DModelAttrReset(board[playerNo].pointMdl[i][j], HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(board[playerNo].pointMdl[i][j], HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_DAEC(s16 playerNo)
{
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            Hu3DModelAttrSet(board[playerNo].pointMdl[i][j], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_DB94(s16 playerNo)
{
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(board[playerNo].rankMdl[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 10; j++) {
            Hu3DModelAttrSet(board[playerNo].scoreMdl[i][j], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrSet(board[playerNo].plusMdl, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            Hu3DModelAttrSet(board[playerNo].pointMdl[i][j], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_DCF8(void)
{
    s16 order[4];
    s16 rank[4];
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;
    s16 j;

    fn_1_E058(order, rank);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelAttrSet(board[order[i]].rankMdl[j], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrReset(board[order[i]].rankMdl[rank[i]], HU3D_ATTR_DISPOFF);
        board[order[i]].prevRank = board[order[i]].rank;
        board[order[i]].rank = rank[i];
        board[order[i]].nextRank = rank[i];
        fn_1_D518(order[i], i);
    }
}

void fn_1_DE84(s16 playerNo)
{
    s16 order[4];
    s16 rank[4];
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;
    s16 no; /* always found below */

    fn_1_E058(order, rank);
    for (i = 0; i < 4; i++) {
        if (playerNo == order[i]) {
            no = i;
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(board[order[no]].rankMdl[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(board[order[no]].rankMdl[rank[no]], HU3D_ATTR_DISPOFF);
    fn_1_D518(order[no], no);
}

void fn_1_DFB0(void)
{
    s16 order[4];
    s16 rank[4];
    MGD_BOARD *board = lbl_1_bss_B8->data;
    s16 i;

    fn_1_E058(order, rank);
    for (i = 0; i < 4; i++) {
        board[order[i]].nextRank = rank[i];
        board[order[i]].nextPos = i;
    }
}

/* the players in score order and the rank of each position (equal scores share one) */
void fn_1_E058(s16 *order, s16 *rank)
{
    s16 no[4];
    s16 i;
    s16 j;
    s16 tmp;

    for (i = 0; i < 4; i++) {
        order[i] = i;
        rank[i] = MgModeScore[i];
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (rank[i] < rank[j]) {
                tmp = rank[i];
                rank[i] = rank[j];
                rank[j] = tmp;
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        no[i] = i;
    }
    for (i = 1; i < 4; i++) {
        if (rank[i] == rank[i - 1]) {
            no[i] = no[i - 1];
        }
    }
    for (i = 0; i < 4; i++) {
        rank[i] = no[i];
    }
}

/* minigame result to points, for each of the ten minigames */
MGD_SCORE lbl_1_data_744[10][11] = {
    {
        { TRUE, 0, 0 },
        { TRUE, 5, 100 },
        { TRUE, 10, 300 },
        { TRUE, 15, 600 },
        { TRUE, 20, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 50, 100 },
        { TRUE, 100, 300 },
        { TRUE, 150, 500 },
        { TRUE, 170, 700 },
        { TRUE, 190, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 900, 1000 },
        { TRUE, 1200, 600 },
        { TRUE, 1800, 300 },
        { TRUE, 3600, 100 },
        { TRUE, 5400, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 900, 100 },
        { TRUE, 1800, 300 },
        { TRUE, 3600, 500 },
        { TRUE, 6300, 700 },
        { TRUE, 8460, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 10, 100 },
        { TRUE, 20, 300 },
        { TRUE, 30, 500 },
        { TRUE, 35, 700 },
        { TRUE, 40, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 10, 100 },
        { TRUE, 20, 300 },
        { TRUE, 40, 500 },
        { TRUE, 50, 750 },
        { TRUE, 65, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 5, 100 },
        { TRUE, 10, 300 },
        { TRUE, 15, 600 },
        { TRUE, 20, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 1560, 1000 },
        { TRUE, 1620, 800 },
        { TRUE, 1800, 600 },
        { TRUE, 2100, 400 },
        { TRUE, 2400, 300 },
        { TRUE, 3600, 100 },
        { TRUE, 5400, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 300, 100 },
        { TRUE, 1000, 300 },
        { TRUE, 2000, 600 },
        { TRUE, 3500, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
    {
        { TRUE, 0, 0 },
        { TRUE, 10, 100 },
        { TRUE, 15, 300 },
        { TRUE, 20, 500 },
        { TRUE, 25, 700 },
        { TRUE, 27, 1000 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
        { FALSE, 0, 0 },
    },
};

s32 fn_1_E23C(s16 mgNo, s16 playerNo)
{
    s16 i;
    s32 score;
    s32 mgScore;
    float range;
    float ofs;
    float ratio;

    if (mgNo >= 10) {
        return 0;
    }
    mgScore = MgScoreGet(playerNo);
    i = score = 0;
    for (i = 0; i < 11 && lbl_1_data_744[mgNo][i].validF; i++) {
        if (mgScore <= 0) {
            score = 0;
        } else if (lbl_1_data_744[mgNo][i].value >= mgScore && i == 0) {
            score = lbl_1_data_744[mgNo][i].score;
        } else if (lbl_1_data_744[mgNo][i].value <= mgScore && !lbl_1_data_744[mgNo][i + 1].validF) {
            score = lbl_1_data_744[mgNo][i].score;
        } else if (lbl_1_data_744[mgNo][i].value <= mgScore && mgScore <= lbl_1_data_744[mgNo][i + 1].value
            && lbl_1_data_744[mgNo][i + 1].validF) {
            range = lbl_1_data_744[mgNo][i + 1].value - lbl_1_data_744[mgNo][i].value;
            ofs = mgScore - lbl_1_data_744[mgNo][i].value;
            ratio = 0.0f;
            if (range != 0.0f) {
                ratio = ofs / range;
            }
            range = lbl_1_data_744[mgNo][i + 1].score - lbl_1_data_744[mgNo][i].score;
            range *= ratio;
            score = range + lbl_1_data_744[mgNo][i].score;
        }
    }
    return score;
}

/* store the points and the best result of the human players; minigames 2 and 7 are timed (less is better) */
void fn_1_E64C(s16 mgNo, s16 playerNo)
{
    s32 mgScore;

    GwMgDecaScore[playerNo].mgScore[mgNo] = MgModeWorkInt[playerNo];
    mgScore = MgScoreGet(playerNo);
    if (GwPlayerConf[playerNo].type == 0) {
        if ((mgNo == 2 || mgNo == 7) && MgModeWorkInt[mgNo + 4] > mgScore && mgScore > 0) {
            MgModeWorkInt[mgNo + 4] = mgScore;
        }
        if (mgNo != 2 && mgNo != 7 && MgModeWorkInt[mgNo + 4] < mgScore && mgScore > 0) {
            MgModeWorkInt[mgNo + 4] = mgScore;
        }
    }
}

void fn_1_E7A4(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        GwMgDecaScore[i].charNo = GwPlayerConf[i].charNo;
        GwMgDecaScore[i].finalScore = MgModeScore[i];
        if (GwPlayerConf[i].type == 0) {
            fn_1_E870(i);
        }
    }
}

/* insert the player's result into the save's top ten and update the best minigame results */
void fn_1_E870(s16 playerNo)
{
    GW_DECA_SCORE score;
    GW_DECA_SCORE temp;
    s16 i;

    score = GwMgDecaScore[playerNo];
    for (i = 0; i < 10; i++) {
        if (score.charNo < 0) {
            break;
        }
        if (GwCommon.decaScore[i].charNo < 0 || GwCommon.decaScore[i].finalScore <= score.finalScore) {
            temp = GwCommon.decaScore[i];
            GwCommon.decaScore[i] = score;
            score = temp;
        }
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 7 && GwCommon.decaMgRecord[i] < MgModeWorkInt[i + 4]) {
            GwCommon.decaMgRecord[i] = MgModeWorkInt[i + 4];
        }
    }
    for (i = 0; i < 10; i++) {
        if ((i == 2 || i == 7) && GwCommon.decaMgRecord[i] > MgModeWorkInt[i + 4] && MgModeWorkInt[i + 4] > 0) {
            GwCommon.decaMgRecord[i] = MgModeWorkInt[i + 4];
        }
    }
}
