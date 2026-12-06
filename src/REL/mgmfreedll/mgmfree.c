/* @@HEAD@@ */
#include "REL/mgmfreedll.h"
#include "game/armem.h"
/* Retail calls these unprototyped (extsh on s16 arguments) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXVolSet HuAudFXVolSet_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
#define HuAudFXPlayVolPan HuAudFXPlayVolPan_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXVolSet
#undef HuAudFXPlayPan
#undef HuAudFXPlayVolPan
void HuAudFXPanning();
s32 HuAudFXVolSet();
int HuAudFXPlayPan();
int HuAudFXPlayVolPan();
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/thpmain.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
/* sprintf is called unprototyped (no crclr cr1eq) */
#define sprintf sprintf_proto
#include "stdio.h"
#undef sprintf
int sprintf();
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
HU3D_LIGHTID lbl_1_bss_9E0[2];
HUWINID lbl_1_bss_9DC[2];
s32 lbl_1_bss_9D8;
s16 lbl_1_bss_9D0[4];
MGMFREE_PLAYER lbl_1_bss_9A0[4];
s16 lbl_1_bss_990[8];
s16 lbl_1_bss_980[8];
MGMFREE_MGSLOT lbl_1_bss_580[8][32];
ANIMDATA *lbl_1_bss_554[11];
HUSPR_GROUPID lbl_1_bss_53E[11];
HUSPRID lbl_1_bss_518[19];
float lbl_1_bss_508[4];
float lbl_1_bss_4F8[4];
ANIMDATA *lbl_1_bss_4DC[7];
u32 lbl_1_bss_4C0[7];
HU3D_ANIMID lbl_1_bss_4B0[8];
HUSPR_GROUPID lbl_1_bss_4AE;
HUSPRID lbl_1_bss_4AA[2];
s16 lbl_1_bss_4A8;
MGMFREE_ANIM lbl_1_bss_A8[16];
float lbl_1_bss_98[4];
float lbl_1_bss_94;
HUWINID lbl_1_bss_84[8];
HUWINID lbl_1_bss_80[2];
HUWINID lbl_1_bss_7A[3];
HUWINID lbl_1_bss_78;
char lbl_1_bss_6E[10];
char lbl_1_bss_64[10];
s16 lbl_1_bss_4C[12];
float lbl_1_bss_48;
OMOBJ *lbl_1_bss_44;
ANIMDATA *lbl_1_bss_40;
s16 lbl_1_bss_3A[3];
s16 lbl_1_bss_38;
OMOBJ *lbl_1_bss_34;
OMOBJ *lbl_1_bss_30;
OMOBJ *lbl_1_bss_28[2];
OMOBJ *lbl_1_bss_24;
OMOBJ *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_C[4];
OMOBJMAN *lbl_1_bss_8;
u32 lbl_1_bss_4;
s32 lbl_1_bss_0;

s16 lbl_1_data_0[8] = { 0, 1, 2, 3, 6, 7, 4, -1 };
s32 lbl_1_data_10[11] = {
    DATANUM(DATA_mgmfree, 19), DATANUM(DATA_mgmfree, 22), DATANUM(DATA_mgmfree, 26), DATANUM(DATA_mgmfree, 23),
    DATANUM(DATA_mgmfree, 24), DATANUM(DATA_mgmfree, 25), DATANUM(DATA_mgmfree, 16), DATANUM(DATA_mgmfree, 17),
    DATANUM(DATA_mgmfree, 18), DATANUM(DATA_mgmfree, 20), DATANUM(DATA_mgmfree, 21),
};
s16 lbl_1_data_3C[10] = { 1, 1, 4, 2, 2, 2, 2, 1, 2, 2 };
MGMFREE_SPRDATA lbl_1_data_50[19] = {
    { 0, 0, 0, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 1, 6, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 2, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 2, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 2, 0, 3, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 3, 2, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 3, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 1, 4, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 4, 0, 3, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 4, 1, 4, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 5, 0, 3, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 5, 1, 4, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 6, 0, 3, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 6, 1, 4, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 7, 0, 5, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 8, 0, 9, 5, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 8, 1, 1, 3, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 9, 0, 10, 5, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 9, 1, 1, 3, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
};
s16 lbl_1_data_2B0[4] = { 4, 3, 6, 3 };
s16 lbl_1_data_2B8[4][6][4] = {
    { { 0, 1, 2, 3 }, { 1, 0, 2, 3 }, { 2, 0, 1, 3 }, { 3, 0, 1, 2 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 } },
    { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 } },
    { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 }, { 1, 2, 0, 3 }, { 1, 3, 0, 2 }, { 2, 3, 0, 1 } },
    { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 }, { 1, 2, 0, 3 }, { 1, 3, 0, 2 }, { 2, 3, 0, 1 } },
};
s16 lbl_1_data_378[4] = { 0, 1, 2, 3 };
s16 lbl_1_data_380[4] = { 0, 1, 2, 3 };
s32 lbl_1_data_388 = -1;

/* @@PART1@@ */
/* fn_1_0 from mdminidll:MdMiniWinCallback */
void fn_1_0(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[1] = { -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_388 != mess) {
        lbl_1_data_388 = mess;
        for (i = 0;; i++) {
            if (messTbl[i] == -1) {
                HuAudFXPlay(seTbl[no]);
                break;
            }
            if (mess == messTbl[i]) {
                if (no >= 8) {
                    HuAudFXPlayPan(seTbl[no], 80);
                } else {
                    HuAudFXPlayPan(seTbl[no], 48);
                }
                break;
            }
        }
    }
}

void fn_1_1A4(void)
{
    s16 i;
    s16 j;
    MGMFREE_PLAYER *player;
    s16 *cursor = lbl_1_bss_9D0;
    cursor[0] = 0;
    if (lbl_1_bss_0 >= 1) {
        lbl_1_bss_9D0[0] = lbl_1_bss_0 - 1;
        lbl_1_bss_9D0[1] = 0;
        lbl_1_bss_9D0[2] = 0;
        lbl_1_bss_9D0[3] = 0;
    }
    for (i = 0, player = lbl_1_bss_9A0; i < 4; i++, player++) {
        player->no = i;
        player->unk2 = 0;
        player->type = GwPlayerConf[player->no].type;
        player->comDif = GwPlayerConf[player->no].comDif;
        player->charNo = GwPlayerConf[player->no].charNo;
        player->padNo = GwPlayerConf[player->no].padNo;
    }
    for (i = 0; i < 8; i++) {
        lbl_1_bss_990[i] = 0;
        lbl_1_bss_980[i] = 0;
        for (j = 0; j < 32; j++) {
            lbl_1_bss_580[i][j].mgNo = -1;
            lbl_1_bss_580[i][j].unlock = 0;
        }
    }
    for (i = 0; i < 100; i++) {
        if (MgDataTbl[i].ovl == 0xFFFF) {
            break;
        }
        for (j = 0; j < 7; j++) {
            if (MgDataTbl[i].flag & MG_FLAG_MIC) {
                break;
            }
            if (MgDataTbl[i].flag & MG_FLAG_RARE) {
                lbl_1_bss_580[7][lbl_1_bss_990[7]].mgNo = i;
                lbl_1_bss_580[7][lbl_1_bss_990[7]].unlock = GWMgUnlockGet(i + 601);
                if (lbl_1_bss_580[7][lbl_1_bss_990[7]].unlock == 1) {
                    lbl_1_bss_980[7]++;
                }
                lbl_1_bss_990[7]++;
                break;
            }
            if (lbl_1_data_0[j] == MgDataTbl[i].type) {
                lbl_1_bss_580[j][lbl_1_bss_990[j]].mgNo = i;
                lbl_1_bss_580[j][lbl_1_bss_990[j]].unlock = GWMgUnlockGet(i + 601);
                if (lbl_1_bss_580[j][lbl_1_bss_990[j]].unlock == 1) {
                    lbl_1_bss_980[j]++;
                }
                lbl_1_bss_990[j]++;
                break;
            }
        }
    }
}

void fn_1_624(void)
{
    Hu3DCameraCreate(HU3D_CAM_ALL);
    Hu3DCameraPerspectiveSet(HU3D_CAM_ALL, 20.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM_ALL, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPosSet(HU3D_CAM_ALL, 0.0f, 250.0f, 2150.0f, 0.0f, 1.0f, 0.0f, 0.0f, 260.0f, 0.0f);
}

void fn_1_758(void)
{
    Hu3DCameraKill(HU3D_CAM_ALL);
}

/* fn_1_780 from mdseldll:MdSelLightInit */
void fn_1_780(void)
{
    HuVecF pos[2] = { { 0.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, -1.0f } };
    HuVecF dir[2] = { { 0.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };
    GXColor color = { 255, 255, 255, 255 };
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_9E0[i] = Hu3DGLightCreateV(&pos[i], &dir[i], &color);
        Hu3DGLightInfinitytSet(lbl_1_bss_9E0[i]);
        Hu3DGLightStaticSet(lbl_1_bss_9E0[i], TRUE);
    }
}

/* fn_1_8D0 from mdseldll:MdSelLightKill */
void fn_1_8D0(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DGLightKill(lbl_1_bss_9E0[i]);
    }
}

/* fn_1_928 from mdseldll:MdSelWinOpen */
void fn_1_928(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_9DC[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_9DC[winNo]);
    }
}

void fn_1_998(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_9DC[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_9DC[winNo]);
    }
}

/* fn_1_A08 from mdbankdll:fn_1_B98 */
void fn_1_A08(s16 winNo, u32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_9DC[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_9DC[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_9DC[winNo], speed);
    if (lbl_1_data_388 != mess) {
        lbl_1_data_388 = -1;
    }
}

/* fn_1_AC4 from mdseldll:MdSelWinWait */
void fn_1_AC4(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_9DC[winNo]);
}

/* fn_1_B00 from mdseldll:MdSelWinChoiceGet */
s16 fn_1_B00(s16 winNo, s16 mode)
{
    s16 choice = 0;
    if (mode == 1) {
        HuWinAttrSet(lbl_1_bss_9DC[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_9DC[winNo], HUWIN_ATTR_NOCANCEL);
    }
    choice = HuWinChoiceGet(lbl_1_bss_9DC[winNo], -1);
    if (mode == 2 && choice == -1) {
        choice = 1;
    }
    return choice;
}

void fn_1_BD4(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_9DC[0] = HuWinExCreateFrame(16.0f, 398.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_9DC[0]);
    HuWinBGTPLvlSet(lbl_1_bss_9DC[0], 0.0f);
    lbl_1_bss_9DC[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_9DC[1]);
    HuWinBGTPLvlSet(lbl_1_bss_9DC[1], 0.9f);
    HuWinPriSet(lbl_1_bss_9DC[1], 0);
    for (i = 0; i < 2; i++) {
        winData[lbl_1_bss_9DC[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_9DC[i], (HUWIN_CALLBACK)fn_1_0);
    }
}

/* fn_1_D48 from mdseldll:MdSelWinKill */
void fn_1_D48(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        HuWinExKill(lbl_1_bss_9DC[i]);
    }
    HuWinAllKill();
}

void fn_1_DA4(void)
{
    s16 i;
    MGMFREE_SPRDATA *sprData = lbl_1_data_50;
    for (i = 0; i < 11; i++) {
        lbl_1_bss_554[i] = HuSprAnimDataRead(lbl_1_data_10[i]);
    }
    for (i = 0; i < 10; i++) {
        lbl_1_bss_53E[i] = HuSprGrpCreate(lbl_1_data_3C[i]);
    }
    for (i = 0; i < 19; i++, sprData++) {
        lbl_1_bss_518[i] = HuSprCreate(lbl_1_bss_554[sprData->animNo], sprData->prio, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_53E[sprData->grpNo], sprData->memberNo, lbl_1_bss_518[i]);
        HuSprPosSet(lbl_1_bss_53E[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_53E[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_53E[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 10; i++) {
        fn_1_E5AC(lbl_1_bss_53E[i], HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_FB8(void)
{
}

typedef struct MgmFreeCopyBuf_s {
    u16 w;
    u16 h;
    u16 fill;
} MGMFREE_COPYBUF;

void fn_1_FBC(void)
{
    MGMFREE_COPYBUF bufTbl[7] = {
        { 16, 16, 0 }, { 16, 16, 0 }, { 16, 16, 0 }, { 16, 16, 0 },
        { 16, 16, 0 }, { 128, 128, 0 }, { 16, 16, 0 }
    };
    s16 i;
    ANIMBMP *bmp;
    for (i = 0; i < 7; i++) {
        lbl_1_bss_4DC[i] = HuSprAnimMake(bufTbl[i].w, bufTbl[i].h, 0);
        lbl_1_bss_4C0[i] = GXGetTexBufferSize(bufTbl[i].w, bufTbl[i].h, GX_TF_RGBA8, GX_FALSE, 0);
        bmp = lbl_1_bss_4DC[i]->bmp;
        bmp->data = HuMemDirectMallocNum(HEAP_HEAP, lbl_1_bss_4C0[i], HU_MEMNUM_OVL);
        memset(bmp->data, bufTbl[i].fill, lbl_1_bss_4C0[i]);
    }
}

void fn_1_11C0(void)
{
    s16 i;
    for (i = 0; i < 7; i++) {
        HuSprAnimKill(lbl_1_bss_4DC[i]);
    }
}

s16 lbl_1_data_3AE = 100;

void fn_1_1218(OMOBJ *obj)
{
    switch (lbl_1_data_3AE) {
        case 0:
            HuTHPClose();
            lbl_1_data_3AE = 1;
            break;
        case 1:
            HuTHPClose();
            if (HuTHPProcCheck() == FALSE) {
                lbl_1_data_3AE = 2;
            }
            break;
        case 2:
            lbl_1_bss_4AA[1] = HuTHPSprCreateVol(MgDataTbl[lbl_1_bss_4A8].movie[0][0], 1, 200, 0.0f);
            HuSprGrpMemberSet(lbl_1_bss_4AE, 1, lbl_1_bss_4AA[1]);
            HuSprGrpDrawNoSet(lbl_1_bss_4AE, 127);
            lbl_1_data_3AE = 5;
            break;
        case 3:
            if (HuTHPStartCheck() == TRUE) {
                lbl_1_data_3AE = 4;
                obj->work[0] = 0;
                obj->work[1] = 10;
            }
            break;
        case 4:
            if (++obj->work[0] > obj->work[1]) {
                lbl_1_data_3AE = 5;
            }
            break;
        case 5:
            if (HuTHPStartCheck() == TRUE) {
                lbl_1_data_3AE = 6;
                HuSprAttrSet(lbl_1_bss_4AE, 0, HUSPR_ATTR_DISPOFF);
                obj->work[0] = 0;
                obj->work[1] = 10;
            }
            break;
        case 6:
            if (++obj->work[0] > obj->work[1]) {
                lbl_1_data_3AE = 100;
            }
            break;
    }
}

void fn_1_1400(s16 mode)
{
    s16 grpNo;
    s16 slotNo;
    if (lbl_1_data_3AE != 999) {
        if (lbl_1_bss_40) {
            HuSprKill(lbl_1_bss_4AA[0]);
            HuSprAnimKill(lbl_1_bss_40);
            lbl_1_bss_40 = NULL;
        }
        grpNo = lbl_1_bss_9D0[0];
        slotNo = lbl_1_bss_9D0[2] + lbl_1_bss_9D0[1] * 2 + lbl_1_bss_9D0[3] * 2;
        lbl_1_bss_40 = HuSprAnimDataRead(MgDataTbl[lbl_1_bss_580[grpNo][slotNo].mgNo].instPic[0][0]);
        HuSprAnimLock(lbl_1_bss_40);
        lbl_1_bss_4AA[0] = HuSprCreate(lbl_1_bss_40, 100, 0);
        HuSprGrpMemberSet(lbl_1_bss_4AE, 0, lbl_1_bss_4AA[0]);
        HuSprAttrReset(lbl_1_bss_4AE, 0, HUSPR_ATTR_DISPOFF);
        HuSprGrpDrawNoSet(lbl_1_bss_4AE, 127);
        if (mode == 2) {
            Hu3DAnimAnimSet(lbl_1_bss_4B0[5], lbl_1_bss_554[7]);
        } else if (lbl_1_bss_580[grpNo][slotNo].mgNo == -1 || lbl_1_bss_580[grpNo][slotNo].unlock == 0 || mode == 0) {
            Hu3DAnimAnimSet(lbl_1_bss_4B0[5], lbl_1_bss_554[6]);
        } else {
            lbl_1_bss_4A8 = lbl_1_bss_580[grpNo][slotNo].mgNo;
            lbl_1_data_3AE = 0;
            Hu3DAnimAnimSet(lbl_1_bss_4B0[5], lbl_1_bss_4DC[5]);
        }
    }
}

void fn_1_16B4(s16 layerNo)
{
    ANIMBMP *bmp = lbl_1_bss_4DC[5]->bmp;
    GXSetTexCopySrc(0, 320, 128, 128);
    GXSetTexCopyDst(128, 128, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(bmp->data, GX_FALSE);
}

void fn_1_171C(void)
{
    do {
        HuPrcVSleep();
    } while (lbl_1_data_3AE != 100 && lbl_1_data_3AE != 999);
    lbl_1_data_3AE = 999;
    HuTHPClose();
    while (HuTHPProcCheck()) {
        HuTHPClose();
        HuPrcVSleep();
    }
}

s16 lbl_1_data_3CC = -1;
s16 lbl_1_data_3CE = -1;

void fn_1_1790(void)
{
    lbl_1_bss_4AE = HuSprGrpCreate(2);
    HuSprGrpPosSet(lbl_1_bss_4AE, 58.0f, 384.0f);
    HuSprGrpScaleSet(lbl_1_bss_4AE, 0.5f, 0.5f);
    HuSprExecLayerSet(64, 0);
    lbl_1_data_3CC = -1;
    lbl_1_data_3CE = -1;
    lbl_1_bss_4A8 = -1;
    lbl_1_data_3AE = 100;
    lbl_1_bss_3A[0] = 0;
    fn_1_FBC();
    lbl_1_bss_44 = omAddObjEx(lbl_1_bss_8, 0x1000, 16, 16, -1, fn_1_1218);
    Hu3DLayerHookSet(8, fn_1_16B4);
}

void fn_1_1A98(s16 mode)
{
    if (mode == 1) {
        Hu3DAnimAnimSet(lbl_1_bss_4B0[2], lbl_1_bss_554[8]);
        Hu3DAnimAnimSet(lbl_1_bss_4B0[3], lbl_1_bss_554[8]);
    } else if (mode == 2) {
        Hu3DAnimAnimSet(lbl_1_bss_4B0[1], lbl_1_bss_554[8]);
        Hu3DAnimAnimSet(lbl_1_bss_4B0[2], lbl_1_bss_554[8]);
        Hu3DAnimAnimSet(lbl_1_bss_4B0[3], lbl_1_bss_554[8]);
        Hu3DModelRotSet(lbl_1_bss_20->mdlId[1], 0.0f, -210.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_20->mdlId[2], 0.0f, -210.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_20->mdlId[3], 0.0f, -210.0f, 0.0f);
    } else {
        Hu3DAnimAnimSet(lbl_1_bss_4B0[1], lbl_1_bss_4DC[0]);
        Hu3DAnimAnimSet(lbl_1_bss_4B0[2], lbl_1_bss_4DC[0]);
        Hu3DAnimAnimSet(lbl_1_bss_4B0[3], lbl_1_bss_4DC[0]);
    }
}

void fn_1_1C74(OMOBJ *obj)
{
    s16 tbl[4][6] = {
        { 4, 1080, 2, -750, 1500, 240 },
        { 7, 1080, 3, 0, 2167, 5400 },
        { 8, 1080, 3, 0, 2167, 5400 },
        { 9, 1080, 5, 0, 2167, 5400 },
    };
    HuVecF pos;
    float t;
    MGMFREE_ANIM *anim;
    s16 i;
    s16 j;
    Hu3DMotionSpeedSet(obj->mdlId[0], 0.5f);
    anim = &lbl_1_bss_A8[2];
    t = fn_1_E35C(0.0f, 2167.0f, anim->time, anim->maxTime);
    if ((anim->time += 1.0f) > anim->maxTime) {
        anim->time = 0.0f;
        anim->maxTime = 10800.0f;
    }
    Hu3DModelPosSet(obj->mdlId[2], t, 0.0f, 0.0f);
    anim = &lbl_1_bss_A8[3];
    t = fn_1_E35C(0.0f, 2167.0f, anim->time, anim->maxTime);
    if ((anim->time += 1.0f) > anim->maxTime) {
        anim->time = 0.0f;
        anim->maxTime = 5400.0f;
    }
    Hu3DModelPosSet(obj->mdlId[3], t, 0.0f, 0.0f);
    for (i = 0; i < 4; i++) {
        anim = &lbl_1_bss_A8[tbl[i][0]];
        if (anim->mode == 0) {
            if ((anim->start -= 1.0f) < 0.0f) {
                anim->start = tbl[i][1];
                if (rand8() % tbl[i][2] == 0) {
                    anim->mode = 1;
                    anim->time = 0.0f;
                    anim->maxTime = tbl[i][5];
                    if (i == 0) {
                        HuAudFXPlay(1220);
                    }
                    if (i == 0) {
                        for (j = 0; j < 3; j++) {
                            Hu3DModelAttrSet(lbl_1_bss_30->mdlId[j], HU3D_ATTR_DISPOFF);
                        }
                        Hu3DModelAttrReset(lbl_1_bss_30->mdlId[rand8() % 3], HU3D_ATTR_DISPOFF);
                        fn_1_6848(0);
                    }
                }
            }
        } else {
            t = fn_1_E35C(tbl[i][3], tbl[i][4], anim->time, anim->maxTime);
            if ((anim->time += 1.0f) > anim->maxTime) {
                anim->mode = 0;
            }
            Hu3DModelPosSet(obj->mdlId[tbl[i][0]], t, 0.0f, 0.0f);
        }
    }
    anim = &lbl_1_bss_A8[5];
    if ((anim->start -= 1.0f) < 0.0f) {
        fn_1_6848(1);
        Hu3DMotionSet(obj->mdlId[5], obj->mtnId[5]);
        anim->start = 1080.0f + Hu3DMotionTimeGet(obj->mdlId[5]);
    }
    anim = &lbl_1_bss_A8[6];
    if ((anim->start -= 1.0f) < 0.0f) {
        if (rand8() % 2 == 0) {
            Hu3DMotionSet(obj->mdlId[6], obj->mtnId[6]);
        }
        anim->start = 1080.0f + Hu3DMotionTimeGet(obj->mdlId[6]);
    }
    Hu3DModelPosGet(obj->mdlId[10], &pos);
    Hu3DModelPosSetV(obj->mdlId[11], &pos);
    Hu3DModelPosSetV(obj->mdlId[12], &pos);
    Hu3DModelPosSetV(obj->mdlId[13], &pos);
    Hu3DModelPosSetV(obj->mdlId[14], &pos);
    anim = &lbl_1_bss_A8[12];
    if ((anim->time += 1.0f) > anim->maxTime) {
        anim->time = 0.0f;
        anim->maxTime = frandmod(600) + 600;
        Hu3DMotionSet(obj->mdlId[12], obj->mtnId[12]);
    }
    anim = &lbl_1_bss_A8[11];
    if (anim->end != lbl_1_bss_9D0[0] && 0.0f == anim->active) {
        if (7.0f == anim->end && lbl_1_bss_9D0[0] == 0) {
            anim->start = 7.0f;
            anim->end = 8.0f;
        } else if (0.0f == anim->end && lbl_1_bss_9D0[0] == 7) {
            anim->start = 8.0f;
            anim->end = 7.0f;
        } else {
            anim->start = anim->end;
            anim->end = lbl_1_bss_9D0[0];
        }
        anim->time = 0.0f;
        anim->maxTime = 5.0f;
        anim->active = 1.0f;
    }
    t = fn_1_E3E8(9.8f * anim->start, 9.8f * anim->end, anim->time, anim->maxTime);
    if ((anim->time += 1.0f) > anim->maxTime) {
        anim->active = 0.0f;
        anim->end = lbl_1_bss_9D0[0];
    }
    Hu3DMotionTimeSet(obj->mdlId[11], t);
}

typedef struct MgmFreeMdlData_s {
    s32 dataNum;
    u32 loop;
    s32 layer;
    u32 camera;
} MGMFREE_MDLDATA;

void fn_1_2590(OMOBJ *obj)
{
    MGMFREE_MDLDATA mdlTbl[19] = {
        { DATANUM(DATA_mgmfree, 0), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 1), 1, 4, 64 },
        { DATANUM(DATA_mgmfree, 2), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 3), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 4), 1, 6, 64 },
        { DATANUM(DATA_mgmfree, 5), 0, 6, 64 },
        { DATANUM(DATA_mgmfree, 6), 0, 2, 64 },
        { DATANUM(DATA_mgmfree, 7), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 8), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 9), 1, 2, 64 },
        { DATANUM(DATA_mgmfree, 13), 1, 4, 64 },
        { DATANUM(DATA_mgmfree, 14), 0, 4, 64 },
        { DATANUM(DATA_mgmfree, 15), 0, 4, 64 },
        { DATANUM(DATA_mgmfree, 41), 0, 4, 64 },
        { DATANUM(DATA_mgmfree, 42), 0, 4, 64 },
        { DATANUM(DATA_mgmfree, 37), 1, 4, 64 },
        { DATANUM(DATA_mgmfree, 38), 0, 4, 64 },
        { DATANUM(DATA_mgmfree, 39), 1, 4, 64 },
        { DATANUM(DATA_mgmfree, 40), 0, 4, 64 },
    };
    char *bmpNameTbl[7] = { "chara_renda1", "chara_renda2", "chara_renda3", "chara_renda4", "chara_renda0", "mg_shot", "chara_renda5" };
    s16 i;
    s16 type;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    if (GWBankFlagGet(60)) {
        type = 1;
    } else {
        type = 0;
    }
    for (i = 0; i < 15; i++) {
        if (i == 10) {
            if (type == 0) {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[10].dataNum);
            } else if (type == 1) {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[15].dataNum);
            } else {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[17].dataNum);
            }
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        } else if (i == 11) {
            if (type == 0) {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[11].dataNum);
            } else if (type == 1) {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[16].dataNum);
            } else {
                obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[18].dataNum);
            }
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        } else {
            obj->mdlId[i] = Hu3DModelCreateData(mdlTbl[i].dataNum);
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        }
        Hu3DModelLayerSet(obj->mdlId[i], mdlTbl[i].layer);
        Hu3DModelCameraSet(obj->mdlId[i], mdlTbl[i].camera);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, mdlTbl[i].loop * HU3D_MOTATTR_LOOP);
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_4B0[i] = Hu3DAnimCreate(lbl_1_bss_4DC[i], obj->mdlId[10], bmpNameTbl[i]);
    }
    lbl_1_bss_4B0[6] = Hu3DAnimCreate(lbl_1_bss_4DC[6], obj->mdlId[4], bmpNameTbl[6]);
    lbl_1_bss_A8[11].time = lbl_1_bss_9D0[0] * 10;
    lbl_1_bss_A8[11].maxTime = lbl_1_bss_9D0[0] * 10;
    Hu3DModelAttrSet(obj->mdlId[11], HU3D_MOTATTR_PAUSE);
    Hu3DMotionTimeSet(obj->mdlId[11], lbl_1_bss_A8[11].time);
    Hu3DModelPosSet(obj->mdlId[4], -750.0f, 0.0f, 0.0f);
    fn_1_1400(2);
    obj->objFunc = fn_1_1C74;
}

void fn_1_2BF8(void)
{
}

void fn_1_2BFC(OMOBJ *obj)
{
    MGMFREE_PLAYER *player = lbl_1_bss_9A0;
    float ofsTbl[11] = { 0.0f, 0.0f, -15.0f, 0.0f, 0.0f, -5.0f, -30.0f, 30.0f, 10.0f, 30.0f, 30.0f };
    HuVecF pos;
    HuVecF pos2D;
    s16 i;
    s16 j;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 4; i++, player++) {
        obj->mdlId[i] = CharModelCreate(player->charNo, 8);
        obj->mtnId[i] = CharMotionCreate(player->charNo, DATANUM(DATA_mariomot, 0));
        Hu3DModelPosSet(obj->mdlId[i], i * 125 - 336, 360.0f + ofsTbl[player->charNo], -100.0f);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, -30.0f, 0.0f);
        Hu3DModelLayerSet(obj->mdlId[i], 3);
        Hu3DModelCameraSet(obj->mdlId[i], 1 << (i + 1));
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    }
    for (i = 0, j = 4; i < 4; i++, j++) {
        if (i == 0) {
            obj->mdlId[j] = Hu3DModelCreateData(DATANUM(DATA_mgmfree, 10));
        } else {
            obj->mdlId[j] = Hu3DModelLink(obj->mdlId[4]);
        }
        Hu3DModelPosSet(obj->mdlId[j], i * 9 - 24, 20.0f, 0.0f);
        Hu3DModelLayerSet(obj->mdlId[j], 3);
        Hu3DModelCameraSet(obj->mdlId[j], 1 << (i + 1));
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        pos.y = 360.0f;
        Hu3D3Dto2D(&pos, 1 << (i + 1), &pos2D);
        pos2D.x *= 1.1111112f;
        Hu3DCameraScissorSet(1 << (i + 1), pos2D.x - 32.0f, pos2D.y - 96.0f, 64, 64);
    }
    obj->objFunc = NULL;
}

void fn_1_3004(void)
{
    HuVecF pos;
    HuVecF pos2D;
    s16 i;
    OMOBJ *obj = lbl_1_bss_20;
    for (i = 0; i < 4; i++) {
        Hu3DModelPosGet(obj->mdlId[lbl_1_data_380[i]], &pos);
        pos.y = 360.0f;
        Hu3D3Dto2D(&pos, 1 << (i + 1), &pos2D);
        pos2D.x *= 1.1111112f;
        Hu3DCameraScissorSet(1 << (i + 1), pos2D.x - 32.0f, pos2D.y - 96.0f, 64, 64);
    }
}

void fn_1_3124(OMOBJ *obj)
{
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmfree, 27));
    obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[0], DATANUM(DATA_mgmfree, 28));
    Hu3DModelPosSet(obj->mdlId[0], -310.0f, 220.0f, -100.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, -90.0f, 0.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    Hu3DModelCameraSet(obj->mdlId[0], 64);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    obj->mdlId[1] = Hu3DModelCreateData(DATANUM(DATA_mgmfree, 11));
    Hu3DModelLayerSet(obj->mdlId[1], 3);
    Hu3DModelCameraSet(obj->mdlId[1], 64);
    obj->objFunc = NULL;
}

/* fn_1_32D0 from mdseldll:MdSelCursorKill */
void fn_1_32D0(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mtnId[0]);
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_8, obj);
    }
    obj = NULL;
}

void fn_1_3330(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF pos2D;
    float x;
    float w;
    float y;
    float h;
    s16 i;
    Hu3DModelPosGet(lbl_1_bss_C[0]->mdlId[4], &pos);
    for (i = 0; i < 3; i++) {
        if (i == 2) {
            Hu3DModelPosSet(obj->mdlId[i], 60.0f + pos.x, 170.0f, 86.0f);
        } else {
            Hu3DModelPosSet(obj->mdlId[i], 40.0f + pos.x, 170.0f, 86.0f);
        }
    }
    Hu3DModelPosSet(obj->mdlId[3], pos.x, 0.0f, 0.0f);
    Hu3DModelPosGet(lbl_1_bss_C[0]->mdlId[4], &pos);
    pos.x = 1.1111112f * (20.0f + pos.x);
    pos.y = 300.0f;
    pos.z = 150.0f;
    Hu3D3Dto2D(&pos, 32, &pos2D);
    x = pos2D.x;
    w = 90.0f;
    if (x <= 0.0f) {
        x = 0.0f;
        w = 90.0f + pos2D.x;
        if (w <= 0.0f) {
            w = 1.0f;
        }
    }
    y = pos2D.y;
    h = 128.0f;
    if (y <= 0.0f) {
        y = 0.0f;
        h = 128.0f + pos2D.y;
        /* retail tests and clamps y here, not h */
        if (y <= 0.0f) {
            y = 1.0f;
        }
    }
    Hu3DCameraScissorSet(32, x, y, w, h);
}

void fn_1_361C(OMOBJ *obj)
{
    s32 dataTbl[3][2] = {
        { DATANUM(DATA_mgmfree, 31), DATANUM(DATA_mgmfree, 33) },
        { DATANUM(DATA_mgmfree, 31), DATANUM(DATA_mgmfree, 33) },
        { DATANUM(DATA_mgmfree, 34), DATANUM(DATA_mgmfree, 36) },
    };
    s16 i;
    omSetStatBit(obj, OM_STAT_MODELPAUSE);
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = Hu3DModelCreateData(dataTbl[i][0]);
        obj->mtnId[i] = Hu3DJointMotionData(obj->mdlId[i], dataTbl[i][1]);
        Hu3DModelPosSet(obj->mdlId[i], 30.0f, 170.0f, 86.0f);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, 60.0f, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[i], 0.8f, 0.8f, 0.8f);
        Hu3DModelLayerSet(obj->mdlId[i], 5);
        Hu3DModelCameraSet(obj->mdlId[i], 32);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[i], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrReset(obj->mdlId[rand8() % 3], HU3D_ATTR_DISPOFF);
    obj->mdlId[3] = Hu3DModelCreateData(DATANUM(DATA_mgmfree, 12));
    Hu3DModelLayerSet(obj->mdlId[3], 4);
    Hu3DModelCameraSet(obj->mdlId[3], 32);
    obj->objFunc = fn_1_3330;
}

void fn_1_3904(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 3; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
            Hu3DModelKill(obj->mdlId[i]);
        }
        Hu3DModelKill(obj->mdlId[3]);
        omDelObjEx(lbl_1_bss_8, obj);
    }
    obj = NULL;
}

/* fn_1_39A0: mdpartydll:MdPartyIconDOff shape */
void fn_1_39A0(void)
{
    lbl_1_bss_94 = 2.0f;
}

void fn_1_39BC(OMOBJ *obj)
{
    float scale;
    lbl_1_bss_94 = fn_1_E3A0(lbl_1_bss_94, 0.5f, 5.0f);
    scale = fn_1_E4D0(0.5f, 1.0f, lbl_1_bss_48, 30.0f);
    if ((lbl_1_bss_48 += 1.0f) > 30.0f) {
        lbl_1_bss_48 = 0.0f;
    }
    scale = fn_1_E3A0(lbl_1_bss_94, scale, 5.0f);
    HuSprScaleSet(lbl_1_bss_53E[7], 0, scale, scale);
}

/* @@PART2@@ */
/* @@PART3@@ */
/* @@PART4@@ */
/* @@END@@ */
