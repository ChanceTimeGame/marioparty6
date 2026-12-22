/* The four bingo cards on the stage */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfformat.h"
#include "game/memory.h"
#include "game/pad.h"
#include "humath.h"
#include "string.h"

#include "datadir_enum.h"

/* frandmod is called unprototyped (signed conversions) */
int frandmod();

/* lbl_1_bss_A30's models */
#define CARD_MODEL_MAX 71
#define CARD_MDL_STAGE 0
#define CARD_MDL_HOOK(playerNo) ((playerNo) + 3)
#define CARD_MDL_BACK(playerNo) ((playerNo) + 7)
#define CARD_MDL_FRONT(playerNo) ((playerNo) + 11)
#define CARD_MDL_OPEN(playerNo, no) (15 + (playerNo) * 2 + no)
#define CARD_MDL_REACH(playerNo, no) (23 + (playerNo) * 12 + no)

/* .bss comes out in reverse definition order */
HuVecF lbl_1_bss_A3C[4]; /* each card's center */
s16 lbl_1_bss_A34[4]; /* open effects started this frame */
OMOBJ *lbl_1_bss_A30;
HSF_OBJECT *lbl_1_bss_850[4][BINGO_SYMBOL_MAX];
HSF_OBJECT *lbl_1_bss_670[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_57E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_48E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_39E[4][BINGO_SYMBOL_MAX];
HU3D_MODELID lbl_1_bss_39C;
OMOBJ *lbl_1_bss_398;
ANIMDATA *lbl_1_bss_388[4];
HU3D_ANIMID lbl_1_bss_37E[4];
s16 lbl_1_bss_2B6[4][BINGO_SQUARE_MAX];
s16 lbl_1_bss_2B4;
ANIMDATA *lbl_1_bss_28C[10];
HUSPR_GROUPID lbl_1_bss_288;
HUSPRID lbl_1_bss_274[10];
HU3D_MODELID lbl_1_bss_24C[20];
OMOBJ *lbl_1_bss_248;
HuVecF lbl_1_bss_1AC[13];
HuVecF lbl_1_bss_110[13];
s16 lbl_1_bss_F4[13];
s16 lbl_1_bss_F2;
s16 lbl_1_bss_F0;

s32 lbl_1_data_2A8[CARD_MODEL_MAX] = {
    DATANUM(DATA_mgmbingo, 2), DATANUM(DATA_mgmbingo, 0), DATANUM(DATA_mgmbingo, 1), DATANUM(DATA_mgmbingo, 5), DATANUM(DATA_mgmbingo, 6), DATANUM(DATA_mgmbingo, 7),
    DATANUM(DATA_mgmbingo, 8), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 3),
    DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10),
    DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13),
};

s32 lbl_1_data_3C4[3] = { DATANUM(DATA_mgmbingo, 16), DATANUM(DATA_mgmbingo, 18), DATANUM(DATA_mgmbingo, 17) };

char *lbl_1_data_400[4] = { "f-itemfook1", "f-itemfook2", "f-itemfook3", "f-itemfook4" };

char *lbl_1_data_440[4] = { "f-itemfook5", "f-itemfook6", "f-itemfook7", "f-itemfook8" };

char *lbl_1_data_51C[BINGO_SYMBOL_MAX] = {
    "f-ha1", "f-ha2", "f-ha3", "f-ha4", "f-ha5", "f-ha6",
    "f-ha7", "f-ha8", "f-ha9", "f-ha10", "f-ha11", "f-ha12",
    "f-ha13", "f-ha14", "f-ha15", "f-ha16", "f-ha17", "f-ha18",
    "f-ha19", "f-ha20", "f-ha21", "f-ha22", "f-ha23", "f-ha24",
    "f-ha25", "f-ha26", "f-ha27", "f-ha28", "f-ha29", "f-ha30",
};

char *lbl_1_data_5A0 = "f-ha_top";

/* the squares, from the card's center */
HuVecF lbl_1_data_5A4[BINGO_LINE_MAX][BINGO_LINE_MAX] = {
    { { -100.0f, 100.0f, 2.0f }, { -50.0f, 100.0f, 2.0f }, { 0.0f, 100.0f, 2.0f }, { 50.0f, 100.0f, 2.0f }, { 100.0f, 100.0f, 2.0f } },
    { { -100.0f, 50.0f, 2.0f }, { -50.0f, 50.0f, 2.0f }, { 0.0f, 50.0f, 2.0f }, { 50.0f, 50.0f, 2.0f }, { 100.0f, 50.0f, 2.0f } },
    { { -100.0f, 0.0f, 2.0f }, { -50.0f, 0.0f, 2.0f }, { 0.0f, 0.0f, 2.0f }, { 50.0f, 0.0f, 2.0f }, { 100.0f, 0.0f, 2.0f } },
    { { -100.0f, -50.0f, 2.0f }, { -50.0f, -50.0f, 2.0f }, { 0.0f, -50.0f, 2.0f }, { 50.0f, -50.0f, 2.0f }, { 100.0f, -50.0f, 2.0f } },
    { { -100.0f, -100.0f, 2.0f }, { -50.0f, -100.0f, 2.0f }, { 0.0f, -100.0f, 2.0f }, { 50.0f, -100.0f, 2.0f }, { 100.0f, -100.0f, 2.0f } },
};

void fn_1_3B6C(void)
{
    OMOBJ *obj;
    s32 i;
    s32 j;
    ANIMDATA *anim;
    HU3D_ANIMID animId;
    HuVecF pos;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_A34[i] = 0;
    }
    lbl_1_bss_A30 = obj = omAddObj(lbl_1_bss_B00, 0x1000, CARD_MODEL_MAX, 0, fn_1_5F58);
    obj->stat |= 0x100;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    for (i = 0; i < CARD_MODEL_MAX; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_2A8[i]);
        Hu3DModelCameraSet(obj->mdlId[i], HU3D_CAM0);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        for (j = 0; j < BINGO_REACH_MAX; j++) {
            if (j + 23 == i) {
                Hu3DModelLayerSet(obj->mdlId[i], 3);
            }
            if (j + 35 == i) {
                Hu3DModelLayerSet(obj->mdlId[i], 4);
            }
            if (j + 47 == i) {
                Hu3DModelLayerSet(obj->mdlId[i], 5);
            }
            if (j + 59 == i) {
                Hu3DModelLayerSet(obj->mdlId[i], 6);
            }
        }
        if (i != 7 && i != 8 && i != 9 && i != 10 && i != 11 && i != 12 && i != 13 && i != 14) {
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_MOTATTR_LOOP);
        }
    }
    Hu3DModelAttrSet(obj->mdlId[0], BINGO_MOTATTR_PAUSE_ALL);
    Hu3DMotionSpeedSet(obj->mdlId[1], 0.5f);
    for (i = 0; i < 4; i++) {
        Hu3DModelHookSet(obj->mdlId[0], lbl_1_data_440[i], obj->mdlId[CARD_MDL_HOOK(i)]);
        Hu3DModelAttrSet(obj->mdlId[CARD_MDL_HOOK(i)], BINGO_MOTATTR_PAUSE_ALL);
        Hu3DModelObjPosGet(obj->mdlId[0], lbl_1_data_400[i], &lbl_1_bss_A3C[i]);
        Hu3DModelPosSetV(obj->mdlId[CARD_MDL_FRONT(i)], &lbl_1_bss_A3C[i]);
        Hu3DModelPosSetV(obj->mdlId[CARD_MDL_BACK(i)], &lbl_1_bss_A3C[i]);
        for (j = 0; j < 2; j++) {
            Hu3DModelAttrSet(obj->mdlId[CARD_MDL_OPEN(i, j)], HU3D_ATTR_DISPOFF);
        }
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            pos.x = lbl_1_data_5A4[2][j].x + lbl_1_bss_A3C[i].x;
            pos.y = lbl_1_data_5A4[2][j].y + lbl_1_bss_A3C[i].y;
            pos.z = 6.0f + lbl_1_bss_A3C[i].z;
            Hu3DModelPosSetV(obj->mdlId[CARD_MDL_REACH(i, j)], &pos);
            Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, j)], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, j)], BINGO_MOTATTR_PAUSE_ALL);
        }
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            pos.x = lbl_1_bss_A3C[i].x + lbl_1_data_5A4[j][2].x;
            pos.y = lbl_1_bss_A3C[i].y + lbl_1_data_5A4[j][2].y;
            pos.z = 6.0f + lbl_1_bss_A3C[i].z;
            Hu3DModelPosSetV(obj->mdlId[CARD_MDL_REACH(i, j + 5)], &pos);
            Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, j + 5)], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, j + 5)], BINGO_MOTATTR_PAUSE_ALL);
        }
        pos = lbl_1_bss_A3C[i];
        pos.z += 6.0f;
        Hu3DModelPosSetV(obj->mdlId[CARD_MDL_REACH(i, 10)], &pos);
        Hu3DModelPosSetV(obj->mdlId[CARD_MDL_REACH(i, 11)], &pos);
        Hu3DModelRotSet(obj->mdlId[CARD_MDL_REACH(i, 11)], 0.0f, 0.0f, 270.0f);
        Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, 10)], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, 11)], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, 10)], BINGO_MOTATTR_PAUSE_ALL);
        Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(i, 11)], BINGO_MOTATTR_PAUSE_ALL);
    }
    anim = HuSprAnimDataRead(lbl_1_data_3C4[0]);
    animId = Hu3DAnimCreate(anim, obj->mdlId[12], "ha_number01");
    anim = HuSprAnimDataRead(lbl_1_data_3C4[1]);
    animId = Hu3DAnimCreate(anim, obj->mdlId[13], "ha_number01");
    anim = HuSprAnimDataRead(lbl_1_data_3C4[2]);
    animId = Hu3DAnimCreate(anim, obj->mdlId[14], "ha_number01");
    fn_1_6FE4();
    fn_1_77F0(0, obj->mdlId[CARD_MDL_HOOK(0)], "suuji_dummy");
    fn_1_77F0(1, obj->mdlId[CARD_MDL_HOOK(1)], "suuji_dummy");
    fn_1_77F0(2, obj->mdlId[CARD_MDL_HOOK(2)], "suuji_dummy");
    fn_1_77F0(3, obj->mdlId[CARD_MDL_HOOK(3)], "suuji_dummy");
    fn_1_A3A0();
    fn_1_B2F8();
}

/* Deals the cards unless they are kept, and lays out their symbols */
void fn_1_4300(s16 keepF)
{
    s16 i;
    s16 j;
    OMOBJ *obj = lbl_1_bss_A30;
    s16 useTbl[BINGO_SYMBOL_MAX];
    s16 playerNo;
    HSF_OBJECT *object;
    s16 num;
    s16 no;

    if (keepF == 0) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            num = BINGO_SYMBOL_MAX;
            for (j = 0; j < BINGO_SYMBOL_MAX; j++) {
                useTbl[j] = TRUE;
            }
            for (j = 0; j < BINGO_SQUARE_MAX; j++) {
                no = frandmod(num);
                for (i = 0; i < BINGO_SYMBOL_MAX; i++) {
                    if (useTbl[i] != 0) {
                        no--;
                        if (no < 0) {
                            useTbl[i] = FALSE;
                            break;
                        }
                    }
                }
                BINGO_CARD(playerNo, j) = i;
                num--;
            }
            BINGO_CARD(playerNo, BINGO_SQUARE_CENTER) |= BINGO_OPEN;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < BINGO_SYMBOL_MAX; j++) {
            lbl_1_bss_57E[i][j] = i * 90;
            lbl_1_bss_48E[i][j] = 0;
            lbl_1_bss_39E[i][j] = 45;
        }
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < BINGO_SYMBOL_MAX; i++) {
            lbl_1_bss_850[j][i] = Hu3DModelObjPtrGet(obj->mdlId[CARD_MDL_FRONT(j)], lbl_1_data_51C[i]);
            lbl_1_bss_670[j][i] = Hu3DModelObjPtrGet(obj->mdlId[CARD_MDL_BACK(j)], lbl_1_data_51C[i]);
        }
    }
    for (j = 0; j < 4; j++) {
        object = Hu3DModelObjPtrGet(obj->mdlId[CARD_MDL_FRONT(j)], "f-ha_hoshi");
        object->mesh.base.pos.z = -4.0f;
        object = Hu3DModelObjPtrGet(obj->mdlId[CARD_MDL_BACK(j)], "f-ha_hoshi");
        object->mesh.base.pos.z = 4.0f;
        for (i = 0; i < BINGO_SYMBOL_MAX; i++) {
            useTbl[i] = TRUE;
        }
        for (i = 0; i < BINGO_SQUARE_MAX; i++) {
            useTbl[BINGO_CARD(j, i) & BINGO_SYMBOL] = FALSE;
            lbl_1_bss_850[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.x = lbl_1_data_5A4[i / 5][i % 5].x;
            lbl_1_bss_850[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.y = lbl_1_data_5A4[i / 5][i % 5].y;
            lbl_1_bss_850[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.z = 2.0f + lbl_1_data_5A4[i / 5][i % 5].z;
            if (BINGO_CARD(j, i) & BINGO_OPEN) {
                lbl_1_bss_850[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.y = -1000.0f;
                lbl_1_bss_57E[j][BINGO_CARD(j, i) & BINGO_SYMBOL] = 10000;
                lbl_1_bss_39E[j][BINGO_CARD(j, i) & BINGO_SYMBOL] = 0;
            }
            lbl_1_bss_670[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.x = lbl_1_data_5A4[i / 5][i % 5].x;
            lbl_1_bss_670[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.y = lbl_1_data_5A4[i / 5][i % 5].y;
            lbl_1_bss_670[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.z = lbl_1_data_5A4[i / 5][i % 5].z;
            if (i == BINGO_SQUARE_CENTER) {
                lbl_1_bss_670[j][BINGO_CARD(j, i) & BINGO_SYMBOL]->mesh.base.pos.y = -1000.0f;
            }
        }
        for (i = 0; i < BINGO_SYMBOL_MAX; i++) {
            if (useTbl[i] != 0) {
                lbl_1_bss_850[j][i]->mesh.base.pos.y = -1000.0f;
                lbl_1_bss_670[j][i]->mesh.base.pos.y = -1000.0f;
                lbl_1_bss_57E[j][i] = 10000;
                lbl_1_bss_39E[j][i] = 0;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < BINGO_REACH_MAX; i++) {
            if (fn_1_8838(j, i) != 0) {
                Hu3DModelAttrReset(obj->mdlId[CARD_MDL_REACH(j, i)], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(obj->mdlId[CARD_MDL_REACH(j, i)], BINGO_MOTATTR_PAUSE_ALL);
                Hu3DMotionTimeSet(obj->mdlId[CARD_MDL_REACH(j, i)], Hu3DMotionMaxTimeGet(obj->mdlId[CARD_MDL_REACH(j, i)]));
            }
        }
    }
}

/* Starts the opening effect of a square: two a frame at most */
void fn_1_4DF8(s16 playerNo, s16 x, s16 y)
{
    OMOBJ *obj = lbl_1_bss_A30;
    s16 mdlNo;
    HuVecF pos;

    if (lbl_1_bss_A34[playerNo] < 2) {
        pos = lbl_1_bss_A3C[playerNo];
        pos.x += lbl_1_data_5A4[y][x].x;
        pos.y += lbl_1_data_5A4[y][x].y;
        pos.z += 6.0f;
        mdlNo = CARD_MDL_OPEN(playerNo, lbl_1_bss_A34[playerNo]);
        Hu3DModelPosSetV(obj->mdlId[mdlNo], &pos);
        Hu3DModelAttrReset(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(obj->mdlId[mdlNo], BINGO_MOTATTR_PAUSE_ALL);
        Hu3DMotionTimeSet(obj->mdlId[mdlNo], 0.0f);
        lbl_1_bss_A34[playerNo]++;
    }
}

void fn_1_4FB4(s16 mode)
{
    s16 i;
    HuVecF pos;

    lbl_1_bss_A30->work[0] = mode;
    if (mode < 0) {
        lbl_1_bss_A30->work[0] = 0;
    }
    if (mode == 0) {
        for (i = 0; i < 4; i++) {
            Hu3DModelObjPosGet(lbl_1_bss_A30->mdlId[0], lbl_1_data_440[i], &pos);
            pos.z -= 50.0f;
            fn_1_AAC8(pos);
        }
    }
}

void fn_1_50B4(void)
{
    lbl_1_bss_A30->work[1] = 1;
}

void fn_1_50CC(void)
{
    lbl_1_bss_A30->work[1] = 0;
}

void fn_1_50E4(s16 playerNo, s16 no)
{
    BINGO_CARD(playerNo, no) |= BINGO_OPEN;
    fn_1_4DF8(playerNo, no % 5, no / 5);
}

u8 fn_1_5358(s16 playerNo, s16 no)
{
    return BINGO_CARD(playerNo, no) & BINGO_OPEN;
}

void fn_1_5384(s16 playerNo, s16 no, HuVecF *pos)
{
    pos->x = lbl_1_bss_A3C[playerNo].x + lbl_1_data_5A4[no / 5][no % 5].x;
    pos->y = lbl_1_bss_A3C[playerNo].y + lbl_1_data_5A4[no / 5][no % 5].y;
    pos->z = lbl_1_bss_A3C[playerNo].z + lbl_1_data_5A4[no / 5][no % 5].z;
}

/* Opens a player's open symbols on the other three cards */
void fn_1_54FC(s16 playerNo)
{
    s16 i;
    s16 j;
    s16 no = playerNo;

    if (no < 0) {
        no = 0;
    }
    if (no >= 4) {
        no = 3;
    }
    for (j = 0; j < BINGO_SQUARE_MAX; j++) {
        if (fn_1_5358(no, j) && j != BINGO_SQUARE_CENTER) {
            for (i = 0; i < BINGO_SQUARE_MAX; i++) {
                if (playerNo != 0 && BINGO_CARD(0, i) == (BINGO_CARD(no, j) & BINGO_SYMBOL)) {
                    fn_1_50E4(0, i);
                    if (fn_1_CF30(0) == 0) {
                        omVibrate(0, 20, 4, 4);
                    }
                }
                if (playerNo != 1 && BINGO_CARD(1, i) == (BINGO_CARD(no, j) & BINGO_SYMBOL)) {
                    fn_1_50E4(1, i);
                    if (fn_1_CF30(1) == 0) {
                        omVibrate(1, 20, 4, 4);
                    }
                }
                if (playerNo != 2 && BINGO_CARD(2, i) == (BINGO_CARD(no, j) & BINGO_SYMBOL)) {
                    fn_1_50E4(2, i);
                    if (fn_1_CF30(2) == 0) {
                        omVibrate(2, 20, 4, 4);
                    }
                }
                if (playerNo != 3 && BINGO_CARD(3, i) == (BINGO_CARD(no, j) & BINGO_SYMBOL)) {
                    fn_1_50E4(3, i);
                    if (fn_1_CF30(3) == 0) {
                        omVibrate(3, 20, 4, 4);
                    }
                }
            }
        }
    }
    fn_1_799C(1);
    HuPrcVSleep();
    fn_1_799C(0);
    HuPrcSleep(60);
}

void fn_1_5F58(OMOBJ *obj)
{
    s16 i;
    s16 j;
    s16 no;
    float vel;
    float maxTime;

    if (obj->work[1] != 0) {
        Hu3DModelAttrReset(obj->mdlId[0], BINGO_MOTATTR_PAUSE_ALL);
    }
    else {
        maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[0]);

        if (Hu3DMotionTimeGet(obj->mdlId[0]) + Hu3DData[obj->mdlId[0]].motWork.speed >= maxTime) {
            Hu3DModelAttrSet(obj->mdlId[0], BINGO_MOTATTR_PAUSE_ALL);
        }
    }
    if (lbl_1_bss_F0 != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < BINGO_REACH_MAX; j++) {
            no = CARD_MDL_REACH(i, j);
            if (Hu3DModelAttrGet(obj->mdlId[no]) & HU3D_ATTR_DISPOFF) {
                if (fn_1_8838(i, j) != 0) {
                    Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(obj->mdlId[no], BINGO_MOTATTR_PAUSE_ALL);
                    Hu3DMotionTimeSet(obj->mdlId[no], 0.0f);
                    HuAudFXPlay(1265);
                    if (fn_1_CF30(i) == 0) {
                        omVibrate(i, 20, 20, 0);
                    }
                }
            }
            else {
                maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[no]);

                if (Hu3DMotionTimeGet(obj->mdlId[no]) + Hu3DData[obj->mdlId[no]].motWork.speed >= maxTime) {
                    Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(obj->mdlId[no], BINGO_MOTATTR_PAUSE_ALL);
                    Hu3DMotionTimeSet(obj->mdlId[no], Hu3DMotionMaxTimeGet(obj->mdlId[no]));
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < BINGO_SQUARE_MAX; j++) {
            if ((BINGO_CARD(i, j) & BINGO_OPEN) && lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] <= 0) {
                lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] = 20;
            }
            if (!(BINGO_CARD(i, j) & BINGO_OPEN) && lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] <= 0 && frandmod(1000) == 0) {
                lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] = 20;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (obj->work[0] != 0) {
            Hu3DModelAttrReset(obj->mdlId[CARD_MDL_HOOK(i)], BINGO_MOTATTR_PAUSE_ALL);
        }
        else if (Hu3DMotionShiftIDGet(obj->mdlId[CARD_MDL_HOOK(i)]) < 0) {
            maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[CARD_MDL_HOOK(i)]);

            if (Hu3DMotionTimeGet(obj->mdlId[CARD_MDL_HOOK(i)]) + Hu3DData[obj->mdlId[CARD_MDL_HOOK(i)]].motWork.speed >= maxTime) {
                Hu3DModelAttrSet(obj->mdlId[CARD_MDL_HOOK(i)], BINGO_MOTATTR_PAUSE_ALL);
                Hu3DMotionTimeSet(obj->mdlId[CARD_MDL_HOOK(i)], 0.0f);
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < BINGO_SQUARE_MAX; j++) {
            if (BINGO_CARD(i, j) & BINGO_OPEN) {
                lbl_1_bss_39E[i][BINGO_CARD(i, j) & BINGO_SYMBOL]--;
                if (lbl_1_bss_39E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] <= 0) {
                    lbl_1_bss_39E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] = 0;
                    lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.pos.z = 50.0f;
                    lbl_1_bss_57E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] += 2;
                    if (lbl_1_bss_57E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] >= 2500) {
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.pos.y = -1000.0f;
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.x = 0.0f;
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.y = 0.0f;
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.z = 0.0f;
                        lbl_1_bss_57E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] = 2500;
                    }
                    else {
                        vel = 1.5f * HuSin(lbl_1_bss_57E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] % 360);
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.pos.x += vel;
                        vel = 1.7f * HuSin(lbl_1_bss_57E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] % 360);
                        if (vel > 0.0f) {
                            vel *= -1.0f;
                        }
                        lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.pos.y += vel;
                    }
                }
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.x = 1.0f;
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.y = 1.0f;
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.z = 1.0f;
            }
            else {
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.x = 0.0f;
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.y = 0.0f;
                lbl_1_bss_670[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.scale.z = 0.0f;
            }
            no = lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] % 10;
            no *= 2;
            if (no > 10) {
                if (no <= 20) {
                    no = 10 - (no - 10);
                }
                else if (no <= 30) {
                    no = (no - 20) * -1;
                }
                else {
                    no = (10 - (no - 30)) * -1;
                }
            }
            lbl_1_bss_850[i][BINGO_CARD(i, j) & BINGO_SYMBOL]->mesh.base.rot.z = no;
            lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL]--;
            if (lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] <= 0) {
                lbl_1_bss_48E[i][BINGO_CARD(i, j) & BINGO_SYMBOL] = 0;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            no = CARD_MDL_OPEN(i, j);
            maxTime = Hu3DMotionMaxTimeGet(obj->mdlId[no]);
            if (Hu3DMotionTimeGet(obj->mdlId[no]) + Hu3DData[obj->mdlId[no]].motWork.speed >= maxTime) {
                Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            }
        }
        lbl_1_bss_A34[i] = 0;
    }
}

void fn_1_6FE4(void)
{
    lbl_1_bss_39C = Hu3DModelCreateData(DATANUM(DATA_mgmbingo, 0x31));
    Hu3DModelCameraSet(lbl_1_bss_39C, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_39C, 2);
    Hu3DModelAttrSet(lbl_1_bss_39C, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(lbl_1_bss_39C, 0.25f, 0.25f, 0.25f);
    Hu3DModelAttrSet(lbl_1_bss_39C, HU3D_ATTR_DISPOFF);
}

/* the cursor, from its square */
HuVecF lbl_1_data_6F4 = { -25.0f, 25.0f, 14.0f };

/* The player picks a square to open; R shows all the cards */
void fn_1_70AC(s16 playerNo)
{
    s16 no = BINGO_SQUARE_CENTER;
    s16 y;
    s16 x;
    s16 moveF;
    s16 playF = TRUE;
    u16 btn;
    HuVecF pos;
    HuVecF cursorPos;

    while (playF) {
        moveF = FALSE;
        fn_1_5384(playerNo, no, &pos);
        VECAdd(&pos, &lbl_1_data_6F4, &cursorPos);
        Hu3DModelPosSetV(lbl_1_bss_39C, &cursorPos);
        Hu3DModelAttrReset(lbl_1_bss_39C, HU3D_ATTR_DISPOFF);
        HuPrcVSleep();
        btn = fn_1_C8B8(playerNo, no);
        if ((btn & PAD_BUTTON_A) && !fn_1_5358(playerNo, no)) {
            playF = FALSE;
            HuAudFXPlay(1268);
        }
        else if ((btn & PAD_BUTTON_A) && fn_1_5358(playerNo, no)) {
            HuAudFXPlay(4);
        }
        else if (btn & PAD_TRIGGER_R) {
            Hu3DModelAttrSet(lbl_1_bss_39C, HU3D_ATTR_DISPOFF);
            fn_1_347C();
            fn_1_108C(1, 30);
            HuPrcSleep(30);
            fn_1_30C8();
            playF = TRUE;
            while (playF) {
                btn = fn_1_C8B8(playerNo, no);
                if (btn & PAD_TRIGGER_R) {
                    playF = FALSE;
                }
                HuPrcVSleep();
            }
            playF = TRUE;
            fn_1_347C();
            if (playerNo == 0) {
                fn_1_108C(2, 30);
            }
            else if (playerNo == 1) {
                fn_1_108C(3, 30);
            }
            else if (playerNo == 2) {
                fn_1_108C(4, 30);
            }
            else {
                fn_1_108C(5, 30);
            }
            HuPrcSleep(30);
            Hu3DModelAttrReset(lbl_1_bss_39C, HU3D_ATTR_DISPOFF);
            fn_1_3074();
        }
        else {
            y = no / 5;
            x = no % 5;
            if (btn & PAD_BUTTON_LEFT) {
                x--;
                moveF = TRUE;
            }
            if (btn & PAD_BUTTON_RIGHT) {
                x++;
                moveF = TRUE;
            }
            if (btn & PAD_BUTTON_UP) {
                y--;
                moveF = TRUE;
            }
            if (btn & PAD_BUTTON_DOWN) {
                y++;
                moveF = TRUE;
            }
            if (y < 0) {
                y += 5;
            }
            if (y >= 5) {
                y -= 5;
            }
            if (x < 0) {
                x += 5;
            }
            if (x >= 5) {
                x -= 5;
            }
            no = x + y * 5;
            if (moveF) {
                HuAudFXPlay(1263);
            }
        }
    }
    Hu3DModelAttrSet(lbl_1_bss_39C, HU3D_ATTR_DISPOFF);
    if (fn_1_CF30(playerNo) == 0) {
        omVibrate(playerNo, 20, 4, 4);
    }
    fn_1_799C(1);
    fn_1_50E4(playerNo, no);
    HuPrcVSleep();
    fn_1_799C(0);
    HuPrcSleep(60);
}

/* A card's line counter, and a copy of the cards before this round */
void fn_1_77F0(s16 playerNo, HU3D_MODELID modelId, char *bmpName)
{
    s16 i;

    lbl_1_bss_388[playerNo] = HuSprAnimDataRead(DATANUM(DATA_mgmbingo, 0xF));
    lbl_1_bss_37E[playerNo] = Hu3DAnimCreate(lbl_1_bss_388[playerNo], modelId, bmpName);
    if (playerNo == 0) {
        lbl_1_bss_398 = omAddObj(lbl_1_bss_B00, 0x1000, 0, 0, fn_1_79AC);
        lbl_1_bss_398->stat |= 0x100;
        lbl_1_bss_398->work[0] = lbl_1_bss_398->work[1] = lbl_1_bss_398->work[2] = lbl_1_bss_398->work[3] = 0;
    }
    for (i = 0; i < BINGO_SQUARE_MAX; i++) {
        lbl_1_bss_2B6[playerNo][i] = BINGO_CARD(playerNo, i);
    }
}

void fn_1_799C(s16 onF)
{
    lbl_1_bss_F2 = onF;
}

void fn_1_79AC(OMOBJ *obj)
{
    s16 i;

    if (lbl_1_bss_F2 != 0) {
        for (i = 0; i < 4; i++) {
            MgModeWorkInt[i] = fn_1_7AD0(i);
            if (MgModeWorkInt[i] < 0) {
                MgModeWorkInt[i] = 0;
            }
            if (MgModeWorkInt[i] > 5) {
                MgModeWorkInt[i] = 5;
            }
            Hu3DAnimBankSet(lbl_1_bss_37E[i], MgModeWorkInt[i]);
        }
    }
}

/* The number of complete lines on a card, up to 5 */
s16 fn_1_7AD0(s16 playerNo)
{
    s16 no = playerNo;
    s16 i;
    s16 num = 0;

    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if ((BINGO_CARD_XY(no, 0, i) & BINGO_OPEN)
            && (BINGO_CARD_XY(no, 1, i) & BINGO_OPEN)
            && (BINGO_CARD_XY(no, 2, i) & BINGO_OPEN)
            && (BINGO_CARD_XY(no, 3, i) & BINGO_OPEN)
            && (BINGO_CARD_XY(no, 4, i) & BINGO_OPEN)) {
            num++;
        }
        if ((BINGO_CARD(no, i) & BINGO_OPEN)
            && (BINGO_CARD(no, i + 5) & BINGO_OPEN)
            && (BINGO_CARD(no, i + 10) & BINGO_OPEN)
            && (BINGO_CARD(no, i + 15) & BINGO_OPEN)
            && (BINGO_CARD(no, i + 20) & BINGO_OPEN)) {
            num++;
        }
    }
    if ((BINGO_CARD(no, 0) & BINGO_OPEN)
        && (BINGO_CARD(no, 6) & BINGO_OPEN)
        && (BINGO_CARD(no, 12) & BINGO_OPEN)
        && (BINGO_CARD(no, 18) & BINGO_OPEN)
        && (BINGO_CARD(no, 24) & BINGO_OPEN)) {
        num++;
    }
    if ((BINGO_CARD(no, 4) & BINGO_OPEN)
        && (BINGO_CARD(no, 8) & BINGO_OPEN)
        && (BINGO_CARD(no, 12) & BINGO_OPEN)
        && (BINGO_CARD(no, 16) & BINGO_OPEN)
        && (BINGO_CARD(no, 20) & BINGO_OPEN)) {
        num++;
    }
    if (num > 5) {
        num = 5;
    }
    return num;
}

/* The same for the cards before this round */
s16 fn_1_7E6C(s16 playerNo)
{
    s16 no = playerNo;
    s16 i;
    s16 num = 0;

    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if ((lbl_1_bss_2B6[no][i * 5] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i * 5 + 1] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i * 5 + 2] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i * 5 + 3] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i * 5 + 4] & BINGO_OPEN)) {
            num++;
        }
        if ((lbl_1_bss_2B6[no][i] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i + 5] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i + 10] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i + 15] & BINGO_OPEN)
            && (lbl_1_bss_2B6[no][i + 20] & BINGO_OPEN)) {
            num++;
        }
    }
    if ((lbl_1_bss_2B6[no][0] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][6] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][12] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][18] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][24] & BINGO_OPEN)) {
        num++;
    }
    if ((lbl_1_bss_2B6[no][4] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][8] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][12] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][16] & BINGO_OPEN)
        && (lbl_1_bss_2B6[no][20] & BINGO_OPEN)) {
        num++;
    }
    if (num > 5) {
        num = 5;
    }
    return num;
}

/* The most lines one more square would complete, up to 5 */
s16 fn_1_8250(s16 playerNo)
{
    s16 i;
    s16 openNum;
    s16 j;
    s16 no = playerNo;
    s16 closeNo;
    s16 max = 0;
    u8 numTbl[BINGO_SQUARE_MAX];

    memset(numTbl, 0, sizeof(numTbl));
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        openNum = 0;
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (BINGO_CARD_XY(no, j, i) & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeNo = j;
            }
        }
        if (openNum == 4) {
            numTbl[closeNo + i * 5]++;
        }
        openNum = 0;
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (BINGO_CARD_XY(no, i, j) & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeNo = j;
            }
        }
        if (openNum == 4) {
            numTbl[i + closeNo * 5]++;
        }
    }
    openNum = 0;
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (BINGO_CARD_XY(no, i, i) & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeNo = i;
        }
    }
    if (openNum == 4) {
        numTbl[closeNo + closeNo * 5]++;
    }
    openNum = 0;
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (BINGO_CARD_XY(no, 4 - i, i) & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeNo = i;
        }
    }
    if (openNum == 4) {
        numTbl[(4 - closeNo) + closeNo * 5]++;
    }
    for (max = 0, no = 0; no < BINGO_SQUARE_MAX; no++) {
        if (max < numTbl[no]) {
            max = numTbl[no];
        }
    }
    if (max > 5) {
        max = 5;
    }
    return max;
}

/* The same for the cards before this round */
s16 fn_1_853C(s16 playerNo)
{
    s16 i;
    s16 openNum;
    s16 j;
    s16 no = playerNo;
    s16 closeNo;
    s16 max = 0;
    u8 numTbl[BINGO_SQUARE_MAX];

    memset(numTbl, 0, sizeof(numTbl));
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        openNum = 0;
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (lbl_1_bss_2B6[no][j + i * 5] & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeNo = j;
            }
        }
        if (openNum == 4) {
            numTbl[closeNo + i * 5]++;
        }
        openNum = 0;
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (lbl_1_bss_2B6[no][i + j * 5] & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeNo = j;
            }
        }
        if (openNum == 4) {
            numTbl[i + closeNo * 5]++;
        }
    }
    openNum = 0;
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (lbl_1_bss_2B6[no][i + i * 5] & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeNo = i;
        }
    }
    if (openNum == 4) {
        numTbl[closeNo + closeNo * 5]++;
    }
    openNum = 0;
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (lbl_1_bss_2B6[no][(4 - i) + i * 5] & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeNo = i;
        }
    }
    if (openNum == 4) {
        numTbl[(4 - closeNo) + closeNo * 5]++;
    }
    for (max = 0, no = 0; no < BINGO_SQUARE_MAX; no++) {
        if (max < numTbl[no]) {
            max = numTbl[no];
        }
    }
    if (max > 5) {
        max = 5;
    }
    return max;
}

/* Whether a line is complete: 5 columns, 5 rows, 2 diagonals */
s16 fn_1_8838(s16 playerNo, s16 lineNo)
{
    s16 result = FALSE;

    if (lineNo < 5) {
        if ((BINGO_CARD(playerNo, lineNo) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, lineNo + 5) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, lineNo + 10) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, lineNo + 15) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, lineNo + 20) & BINGO_OPEN)) {
            result = TRUE;
        }
    }
    else if (lineNo < 10) {
        lineNo = (s16)(lineNo - 5);
        if ((BINGO_CARD_XY(playerNo, 0, lineNo) & BINGO_OPEN)
            && (BINGO_CARD_XY(playerNo, 1, lineNo) & BINGO_OPEN)
            && (BINGO_CARD_XY(playerNo, 2, lineNo) & BINGO_OPEN)
            && (BINGO_CARD_XY(playerNo, 3, lineNo) & BINGO_OPEN)
            && (BINGO_CARD_XY(playerNo, 4, lineNo) & BINGO_OPEN)) {
            result = TRUE;
        }
    }
    else if (lineNo == 10) {
        if ((BINGO_CARD(playerNo, 0) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 6) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 12) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 18) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 24) & BINGO_OPEN)) {
            result = TRUE;
        }
    }
    else if (lineNo == 11) {
        if ((BINGO_CARD(playerNo, 4) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 8) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 12) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 16) & BINGO_OPEN)
            && (BINGO_CARD(playerNo, 20) & BINGO_OPEN)) {
            result = TRUE;
        }
    }
    return result;
}

/* Scores each closed square by the lines that have num squares open */
void fn_1_8BDC(s16 playerNo, s16 num, s16 *point)
{
    s16 i;
    s16 j;
    s16 openNum;
    s16 no = playerNo;
    u8 closeF[BINGO_LINE_MAX];

    memset(point, 0, BINGO_SQUARE_MAX * sizeof(s16));
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        openNum = 0;
        memset(closeF, 0, sizeof(closeF));
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (BINGO_CARD_XY(no, j, i) & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeF[j] = 1;
            }
        }
        if (openNum == num) {
            for (j = 0; j < BINGO_LINE_MAX; j++) {
                if (closeF[j]) {
                    point[j + i * 5]++;
                }
            }
        }
        openNum = 0;
        memset(closeF, 0, sizeof(closeF));
        for (j = 0; j < BINGO_LINE_MAX; j++) {
            if (BINGO_CARD_XY(no, i, j) & BINGO_OPEN) {
                openNum++;
            }
            else {
                closeF[j] = 1;
            }
        }
        if (openNum == num) {
            for (j = 0; j < BINGO_LINE_MAX; j++) {
                if (closeF[j]) {
                    point[i + j * 5]++;
                }
            }
        }
    }
    openNum = 0;
    memset(closeF, 0, sizeof(closeF));
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (BINGO_CARD_XY(no, i, i) & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeF[i] = 1;
        }
    }
    if (openNum == num) {
        for (i = 0; i < BINGO_LINE_MAX; i++) {
            if (closeF[i]) {
                point[i + i * 5]++;
            }
        }
    }
    openNum = 0;
    memset(closeF, 0, sizeof(closeF));
    for (i = 0; i < BINGO_LINE_MAX; i++) {
        if (BINGO_CARD_XY(no, 4 - i, i) & BINGO_OPEN) {
            openNum++;
        }
        else {
            closeF[i] = 1;
        }
    }
    if (openNum == num) {
        for (i = 0; i < BINGO_LINE_MAX; i++) {
            if (closeF[i]) {
                point[(4 - i) + i * 5]++;
            }
        }
    }
}

/* The square with the most points, -1 if none has any */
s16 fn_1_8FA8(s16 *point)
{
    s16 i;
    s16 no = -1;
    s16 max = 0;

    for (i = 0; i < BINGO_SQUARE_MAX; i++) {
        if (point[i] > max) {
            max = point[i];
            no = i;
        }
    }
    return no;
}

/* Any square with points, -1 if none has any */
s16 fn_1_901C(s16 *point)
{
    s16 i;
    s16 num;
    s16 no = -1;

    for (i = 0, num = 0; i < BINGO_SQUARE_MAX; i++) {
        if (point[i] > 0) {
            num++;
        }
    }
    if (num > 0) {
        num = frandmod(num);
        for (i = 0; i < BINGO_SQUARE_MAX; i++) {
            if (point[i] > 0) {
                num--;
                if (num < 0) {
                    no = i;
                    break;
                }
            }
        }
    }
    return no;
}

s32 lbl_1_data_700[5] = {
    -1, -1, DATANUM(DATA_mgmbingo, 0x1C), DATANUM(DATA_mgmbingo, 0x1D), DATANUM(DATA_mgmbingo, 0x1E),
};

s32 lbl_1_data_714[14] = {
    DATANUM(DATA_mgmbingo, 0x1F), DATANUM(DATA_mgmbingo, 0x20), DATANUM(DATA_mgmbingo, 0x21), DATANUM(DATA_mgmbingo, 0x22),
    DATANUM(DATA_mgmbingo, 0x23), DATANUM(DATA_mgmbingo, 0x24), DATANUM(DATA_mgmbingo, 0x25), DATANUM(DATA_mgmbingo, 0x26),
    DATANUM(DATA_mgmbingo, 0x27), DATANUM(DATA_mgmbingo, 0x28), DATANUM(DATA_mgmbingo, 0x29), DATANUM(DATA_mgmbingo, 0x28),
    DATANUM(DATA_mgmbingo, 0x28), DATANUM(DATA_mgmbingo, 0x28),
};

/* the winners' faces in the balloon, by their number */
HuVecF lbl_1_data_74C[5][4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -32.0f, 0.0f, 0.0f }, { 32.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -32.0f, -16.0f, 0.0f }, { 32.0f, -16.0f, 0.0f }, { 0.0f, 32.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -24.0f, -24.0f, 0.0f }, { 24.0f, -24.0f, 0.0f }, { -24.0f, 24.0f, 0.0f }, { 24.0f, 24.0f, 0.0f } },
};

s16 lbl_1_data_83C[4] = { -1, -1, -1, -1 };

/* The balloon that draws the lot between several winners */
void fn_1_90F4(void)
{
    s16 i;
    s16 no;
    s16 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (MgModeScore[i] > 0) {
            lbl_1_data_83C[i] = fn_1_CEF0(i);
            num++;
        }
    }
    lbl_1_bss_2B4 = num;
    if (lbl_1_bss_2B4 == 2 || lbl_1_bss_2B4 == 3 || lbl_1_bss_2B4 == 4) {
        lbl_1_bss_288 = HuSprGrpCreate(lbl_1_bss_2B4 + 2);
        lbl_1_bss_28C[0] = HuSprAnimDataRead(lbl_1_data_700[lbl_1_bss_2B4]);
        lbl_1_bss_274[0] = HuSprCreate(lbl_1_bss_28C[0], 10, 0);
        HuSprGrpMemberSet(lbl_1_bss_288, 0, lbl_1_bss_274[0]);
        HuSprPosSet(lbl_1_bss_288, 0, 0.0f, 0.0f);
        HuSprScaleSet(lbl_1_bss_288, 0, 1.2f, 1.2f);
        for (i = 0, no = 0; i < 4; i++) {
            if (lbl_1_data_83C[i] >= 0) {
                lbl_1_bss_28C[no + 2] = HuSprAnimDataRead(lbl_1_data_714[lbl_1_data_83C[i]]);
                lbl_1_bss_274[no + 2] = HuSprCreate(lbl_1_bss_28C[no + 2], 9, 0);
                HuSprGrpMemberSet(lbl_1_bss_288, no + 2, lbl_1_bss_274[no + 2]);
                HuSprPosSet(lbl_1_bss_288, no + 2, lbl_1_data_74C[lbl_1_bss_2B4][no].x, lbl_1_data_74C[lbl_1_bss_2B4][no].y);
                no++;
            }
        }
        lbl_1_bss_28C[1] = HuSprAnimDataRead(DATANUM(DATA_mgmbingo, 0x1B));
        lbl_1_bss_274[1] = HuSprCreate(lbl_1_bss_28C[1], 8, 0);
        HuSprGrpMemberSet(lbl_1_bss_288, 1, lbl_1_bss_274[1]);
        HuSprData[lbl_1_bss_274[1]].data->pat->centerY = 48;
        HuSprZRotSet(lbl_1_bss_288, 1, 0.0f);
        HuSprGrpScaleSet(lbl_1_bss_288, 0.0f, 0.0f);
        HuSprGrpPosSet(lbl_1_bss_288, 288.0f, 138.4f);
    }
}

/* the wheel that picks the winner among the players who drew: spin it to a random angle */
#define WHEEL_SCORE_SET() \
    for (i = 0; i < 4; i++) { \
        if (lbl_1_data_83C[i] >= 0) { \
            no--; \
            if (no == 0) { \
                MgModeScore[i] = 10; \
            } else { \
                MgModeScore[i] = 0; \
            } \
        } \
    }

#define WHEEL_BLINK() \
    for (i = 0; i < 100; i++) { \
        if (i / 5 % 2) { \
            HuSprAttrSet(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF); \
        } else { \
            HuSprAttrReset(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF); \
        } \
        HuPrcVSleep(); \
    } \
    HuSprAttrReset(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF);

void fn_1_9554(void)
{
    s16 no; /* also the "still turning" flag */
    s16 i;
    float speed; /* also the scale and the final angle */
    float dist;
    float rot;
    float brakeDist;

    if (lbl_1_bss_2B4 == 2 || lbl_1_bss_2B4 == 3 || lbl_1_bss_2B4 == 4) {
        HuAudFXPlay(1212);
        for (speed = 0.0f; speed < 1.0f; speed += 0.1f) {
            HuSprGrpScaleSet(lbl_1_bss_288, speed, speed);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_288, 1.0f, 1.0f);
        brakeDist = 0.0f;
        speed = 18.0f;
        while (speed > 0.0f) {
            speed -= 0.4f;
            if (speed <= 0.0f) {
                speed = 0.0f;
            }
            brakeDist += speed;
        }
        dist = 720.0f + frandmod(36) * 10;
        speed = dist + brakeDist;
        speed = (s32)speed % 360;
        if (lbl_1_bss_2B4 == 2) {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (160.0 <= speed && speed < 180.0f) {
                dist -= 20.0f;
            } else if (180.0f <= speed && speed <= 200.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        } else if (lbl_1_bss_2B4 == 3) {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (100.0f <= speed && speed < 120.0f) {
                dist -= 20.0f;
            } else if (120.0f <= speed && speed <= 140.0f) {
                dist += 20.0f;
            } else if (220.0f <= speed && speed < 240.0f) {
                dist -= 20.0f;
            } else if (240.0f <= speed && speed <= 260.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        } else {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (70.0f <= speed && speed < 90.0f) {
                dist -= 20.0f;
            } else if (90.0f <= speed && speed <= 110.0f) {
                dist += 20.0f;
            } else if (160.0f <= speed && speed < 180.0f) {
                dist -= 20.0f;
            } else if (180.0f <= speed && speed <= 200.0f) {
                dist += 20.0f;
            } else if (250.0f <= speed && speed < 270.0f) {
                dist -= 20.0f;
            } else if (270.0f <= speed && speed <= 290.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        }
        lbl_1_data_AD8 = HuAudFXPlay(1215);
        no = TRUE;
        rot = speed = 0.0f;
        while (no) {
            rot += speed;
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            HuSprZRotSet(lbl_1_bss_288, 1, rot);
            HuPrcVSleep();
            dist -= speed;
            if (dist > 0.0f) {
                speed += 0.4f;
                if (speed > 18.0f) {
                    speed = 18.0f;
                }
            } else {
                speed -= 0.4f;
                if (speed <= 0.0f) {
                    speed = 0.0f;
                    no = FALSE;
                }
            }
        }
        if (lbl_1_data_AD8 >= 0) {
            HuAudFXStop(lbl_1_data_AD8);
        }
        lbl_1_data_AD8 = -1;
        HuPrcVSleep();
        HuAudFXPlay(1214);
    }
    if (lbl_1_bss_2B4 == 2) {
        if (rot < 180.0f) {
            no = 2;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 180.0f) {
            no = 3;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    } else if (lbl_1_bss_2B4 == 3) {
        if (rot < 120.0f) {
            no = 2;
        } else if (rot < 240.0f) {
            no = 3;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 120.0f) {
            no = 3;
        } else if (rot < 240.0f) {
            no = 4;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    } else if (lbl_1_bss_2B4 == 4) {
        if (rot < 90.0f) {
            no = 2;
        } else if (rot < 180.0f) {
            no = 4;
        } else if (rot < 270.0f) {
            no = 3;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 90.0f) {
            no = 3;
        } else if (rot < 180.0f) {
            no = 5;
        } else if (rot < 270.0f) {
            no = 4;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    }
    HuPrcVSleep();
}

void fn_1_A2A4(void)
{
    float scale;

    if (lbl_1_bss_2B4 == 2 || lbl_1_bss_2B4 == 3 || lbl_1_bss_2B4 == 4) {
        HuAudFXPlay(1212);
        for (scale = 1.0f; scale > 0.0f; scale -= 0.1f) {
            HuSprGrpScaleSet(lbl_1_bss_288, scale, scale);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_288, 0.0f, 0.0f);
        HuSprGrpAttrSet(lbl_1_bss_288, HUSPR_ATTR_DISPOFF);
    }
}

/* the 20 puffs of confetti */
void fn_1_A3A0(void)
{
    ANIMDATA *anim;
    s16 i;
    s16 j;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;

    anim = HuSprAnimDataRead(DATANUM(DATA_mgmbingo, 14));
    for (i = 0; i < 20; i++) {
        lbl_1_bss_24C[i] = Hu3DParticleCreate(anim, 10);
        Hu3DModelPosSet(lbl_1_bss_24C[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_24C[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_24C[i], 2);
        Hu3DParticleTPLvlSet(lbl_1_bss_24C[i], 1.0f);
        Hu3DParticleBlendModeSet(lbl_1_bss_24C[i], HU3D_PARTICLE_BLEND_NORMAL);
        Hu3DParticleColSet(lbl_1_bss_24C[i], 255, 255, 255);
        Hu3DParticleScaleSet(lbl_1_bss_24C[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_24C[i], fn_1_A704);
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        data = particle->data;
        particle->work = NULL;
        particle->dataCnt = particle->emitCnt = 0;
        particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->unk_10.x = particle->unk_10.y = particle->unk_10.z = 0.0f;
        for (j = 0; j < particle->maxCnt; j++) {
            data[j].scale = 0.0f;
            data[j].time = data[j].parManId = 0;
            data[j].vel.x = data[j].vel.y = data[j].vel.z = 0.0f;
            data[j].accel.x = data[j].accel.y = data[j].accel.z = 0.0f;
            data[j].speedDecay = data[j].colorIdx = data[j].scaleBase = 0.0f;
        }
    }
}

/* time and parManId are the phases, speedDecay and colorIdx the widths of the sway across and down */
void fn_1_A704(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 activeF;
    float fall;

    data = particle->data;
    for (i = 0, activeF = FALSE; i < particle->maxCnt; i++) {
        if (data[i].scale) {
            activeF = TRUE;
            data[i].pos.x += data[i].vel.x;
            data[i].pos.z += data[i].vel.z;
            data[i].vel.x *= 0.9f;
            data[i].vel.z *= 0.9f;
            data[i].pos.y += data[i].accel.y;
            data[i].accel.y -= 0.4f;
            if (data[i].accel.y <= 0.0f) {
                data[i].accel.y = 0.0f;
                fall = data[i].colorIdx * HuSin(data[i].time);
                if (fall > 0.0f) {
                    fall *= -1.0f;
                }
                data[i].pos.y += fall;
                fall = data[i].speedDecay * HuSin(data[i].parManId);
                data[i].pos.x += fall;
                data[i].time = (data[i].time + 1) % 360;
                data[i].parManId = (data[i].parManId + 1) % 360;
            }
            if (particle->pos.y >= data[i].pos.y) {
                data[i].scale = 0.0f;
            }
        }
    }
    particle->dataCnt = activeF;
}

/* a puff at pos, falling 1000 units */
void fn_1_AAC8(HuVecF pos)
{
    HuVecF dir;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float rotY;

    data = NULL;
    for (i = 0; i < 20; i++) {
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        if (particle->dataCnt == 0) {
            data = particle->data;
            break;
        }
    }
    if (data != NULL) {
        particle->dataCnt = 1;
        particle->pos.y = pos.y - 1000.0f;
        for (i = 0; i < particle->maxCnt; i++) {
            data[i].scale = 10.0f;
            data[i].pos = pos;
            data[i].time = frandmod(4) * 90;
            data[i].parManId = data[i].time;
            rotY = 30.0f * frandmod(12);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_12BE0(0.0f, rotY, 0.0f, dir, &dir);
            data[i].vel.x = 10.0f * dir.x;
            data[i].vel.y = 0.0f;
            data[i].vel.z = 10.0f * dir.z;
            data[i].accel.x = 0.0f;
            data[i].accel.y = 11.1f + 0.1f * frandmod(20);
            data[i].accel.z = 0.0f;
            data[i].speedDecay = 1.0f + 0.1f * frandmod(10);
            data[i].colorIdx = 1.0f + 0.1f * frandmod(10);
            data[i].scaleBase = 0.0f;
            data[i].zRot = 45.0f * frandmod(8);
        }
    }
}

/* a larger puff at pos that ends at its height */
void fn_1_AEE8(HuVecF pos)
{
    HuVecF dir;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float rotY;

    data = NULL;
    for (i = 0; i < 20; i++) {
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        if (particle->dataCnt == 0) {
            data = particle->data;
            break;
        }
    }
    if (data != NULL) {
        particle->dataCnt = 1;
        particle->pos.y = pos.y;
        for (i = 0; i < particle->maxCnt; i++) {
            data[i].scale = 15.0f;
            data[i].pos = pos;
            data[i].time = frandmod(4) * 90;
            data[i].parManId = data[i].time;
            rotY = 30.0f * frandmod(12);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_12BE0(0.0f, rotY, 0.0f, dir, &dir);
            data[i].vel.x = 10.0f * dir.x;
            data[i].vel.y = 0.0f;
            data[i].vel.z = 10.0f * dir.z;
            data[i].accel.x = 0.0f;
            data[i].accel.y = 11.1f + 0.1f * frandmod(20);
            data[i].accel.z = 0.0f;
            data[i].speedDecay = 1.0f + 0.1f * frandmod(10);
            data[i].colorIdx = 1.0f + 0.1f * frandmod(10);
            data[i].scaleBase = 0.0f;
            data[i].zRot = 45.0f * frandmod(8);
        }
    }
}

/* the 13 rockets of the final scene */
void fn_1_B2F8(void)
{
    s16 i;
    OMOBJ *obj;

    lbl_1_bss_248 = obj = omAddObjEx(lbl_1_bss_B00, 0x1000, 13, 0, OM_GRP_NONE, fn_1_B524);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbingo, 9));
    Hu3DModelCameraSet(obj->mdlId[0], 1);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(obj->mdlId[0], 3.0f, 3.0f, 3.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    for (i = 1; i < 13; i++) {
        obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        Hu3DModelScaleSet(obj->mdlId[i], 3.0f, 3.0f, 3.0f);
    }
}

void fn_1_B498(void)
{
    s16 i;

    lbl_1_bss_248->work[0] = 1;
    for (i = 0; i < 13; i++) {
        lbl_1_bss_F4[i] = frandmod(5) * 8;
    }
    lbl_1_bss_A30->work[1] = 0;
}

void fn_1_B524(OMOBJ *obj)
{
    HuVecF pos;
    s16 i;
    float rotX;
    float rotY;

    if (obj->work[0] == 0) {
        for (i = 0; i < 13; i++) {
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        }
        return;
    }
    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_F4[i] > 0) {
            if (lbl_1_bss_F4[i] != 0x7FFF) {
                lbl_1_bss_F4[i]--;
            }
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        } else if (lbl_1_bss_F4[i] == 0) {
            lbl_1_bss_F4[i] = -1;
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            pos.x = -300.0f + frandmod(601);
            pos.y = 2150.0f;
            pos.z = frandmod(300) - 150.0f;
            if (pos.z < 0.0f) {
                pos.z -= 150.0f;
            } else {
                pos.z += 150.0f;
            }
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            lbl_1_bss_1AC[i].x = lbl_1_bss_1AC[i].y = 0.0f;
            lbl_1_bss_1AC[i].z = 1.0f;
            rotX = frandmod(21) + 310;
            if (pos.z > 0.0f) {
                rotY = 20 + frandmod(71) + frandmod(2) * 250;
            } else {
                rotY = 90 + frandmod(31) + frandmod(2) * 150;
            }
            fn_1_12BE0(rotX, rotY, 0.0f, lbl_1_bss_1AC[i], &lbl_1_bss_1AC[i]);
            Hu3DModelRotSet(obj->mdlId[i], rotX, rotY, 0.0f);
            lbl_1_bss_110[i].x = 0.1 * lbl_1_bss_1AC[i].x;
            lbl_1_bss_110[i].y = 0.1 * lbl_1_bss_1AC[i].y;
            lbl_1_bss_110[i].z = 0.1 * lbl_1_bss_1AC[i].z;
            fn_1_AEE8(pos);
        } else {
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelPosGet(obj->mdlId[i], &pos);
            lbl_1_bss_110[i].x += 0.1 * lbl_1_bss_1AC[i].x;
            if (lbl_1_bss_110[i].x > 5.0f * lbl_1_bss_1AC[i].x) {
                lbl_1_bss_110[i].x = 5.0f * lbl_1_bss_1AC[i].x;
            }
            lbl_1_bss_110[i].y += 0.1 * lbl_1_bss_1AC[i].y;
            if (lbl_1_bss_110[i].y > 5.0f * lbl_1_bss_1AC[i].y) {
                lbl_1_bss_110[i].y = 5.0f * lbl_1_bss_1AC[i].y;
            }
            lbl_1_bss_110[i].z += 0.1 * lbl_1_bss_1AC[i].z;
            if (lbl_1_bss_110[i].z > 5.0f * lbl_1_bss_1AC[i].z) {
                lbl_1_bss_110[i].z = 5.0f * lbl_1_bss_1AC[i].z;
            }
            pos.x += lbl_1_bss_110[i].x;
            pos.y += lbl_1_bss_110[i].y;
            pos.z += lbl_1_bss_110[i].z;
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            if (pos.x < -600.0f || 600.0f < pos.x) {
                lbl_1_bss_F4[i] = 0x7FFF;
            }
        }
    }
}

/* hide the cards for the final scene */
void fn_1_BDB4(void)
{
    s16 i;
    s16 j;

    lbl_1_bss_F0 = 1;
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 7], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 11], HU3D_ATTR_DISPOFF);
        for (j = 0; j < 12; j++) {
            Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[23 + i * 12 + j], HU3D_ATTR_DISPOFF);
        }
        for (j = 0; j < 2; j++) {
            Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[15 + i * 2 + j], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 3], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelShadowMapObjSet(lbl_1_bss_A30->mdlId[0], lbl_1_data_5A0);
}

