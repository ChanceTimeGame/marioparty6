/* @@HEAD@@ */
/* Retail calls these unprototyped (int results taken with mr; extsh on s16 arguments) */
#define Hu3D3Dto2D Hu3D3Dto2D_proto
#define HuAudFXStop HuAudFXStop_proto
#include "REL/mdbankdll.h"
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
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "humath.h"
#include "string.h"
#define sprintf sprintf_proto
#include "stdio.h"
#undef sprintf
int sprintf();
#include "dolphin.h"

#include "datadir_enum.h"
#undef Hu3D3Dto2D
#undef HuAudFXStop
int Hu3D3Dto2D();
int HuAudFXStop();

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
MDBANK_CAMERA lbl_1_bss_1998;
HU3D_LIGHTID lbl_1_bss_1994[2];
HUWINID lbl_1_bss_198C[4];
s32 lbl_1_bss_1988;
ANIMDATA *lbl_1_bss_1958[12];
HUSPR_GROUPID lbl_1_bss_194E[4];
HUSPRID lbl_1_bss_1938[11];
MDBANK_STATE lbl_1_bss_1930;
ANIMDATA *lbl_1_bss_18A0[36];
MDBANK_179C lbl_1_bss_179C[10];
MDBANK_PATH lbl_1_bss_175C;
MDBANK_PATH lbl_1_bss_171C;
HuVecF lbl_1_bss_1710;
float lbl_1_bss_1700[4];
MDBANK_PATH lbl_1_bss_300[80];
HuVecF lbl_1_bss_210[20];
HuVecF lbl_1_bss_204;
s16 lbl_1_bss_200;
MDBANK_PATH lbl_1_bss_1C0;
MDBANK_GLOW lbl_1_bss_40[6];
s16 lbl_1_bss_34[6]; /* only [0] is referenced; retail .bss has 0xC bytes here */
u32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
OMOBJ *lbl_1_bss_24[2];
OMOBJ *lbl_1_bss_20;
OMOBJ *lbl_1_bss_1C;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_14;
OMOBJ *lbl_1_bss_10;
OMOBJ *lbl_1_bss_C;
OMOBJ *lbl_1_bss_8;
OMOBJ *lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

s32 lbl_1_data_0 = -1;
s32 lbl_1_data_4[12] = {
    DATANUM(DATA_mdbank, 3), DATANUM(DATA_mdbank, 4), DATANUM(DATA_mdbank, 6), DATANUM(DATA_mdbank, 7),
    DATANUM(DATA_mdbank, 24), DATANUM(DATA_mdbank, 9), DATANUM(DATA_mdbank, 28), DATANUM(DATA_mdbank, 19),
    DATANUM(DATA_mdbank, 20), DATANUM(DATA_mdbank, 21), DATANUM(DATA_mdbank, 22), DATANUM(DATA_mdbank, 75),
};
s16 lbl_1_data_34[4] = { 2, 4, 4, 1 };
MDBANK_SPRDATA lbl_1_data_3C[11] = {
    { 0, 0, 2, 10, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 0, 1, 3, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 0, 5, 0, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 1, 5, 0, 2, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 2, 5, 0, 3, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 1, 3, 5, 0, 1, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 0, 4, 20, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 1, 4, 21, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 2, 4, 22, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 2, 3, 4, 23, 0, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
    { 3, 0, 11, 0, 0, 288.0f, 240.0f, 10.0f, 10.0f, 0.0f },
};
s32 lbl_1_data_19C[36] = {
    DATANUM(DATA_mdbank, 28), DATANUM(DATA_mdbank, 30), DATANUM(DATA_mdbank, 29), DATANUM(DATA_mdbank, 54),
    DATANUM(DATA_mdbank, 31), DATANUM(DATA_mdbank, 32), DATANUM(DATA_mdbank, 33), DATANUM(DATA_mdbank, 34),
    DATANUM(DATA_mdbank, 35), DATANUM(DATA_mdbank, 36), DATANUM(DATA_mdbank, 41), DATANUM(DATA_mdbank, 42),
    DATANUM(DATA_mdbank, 43), DATANUM(DATA_mdbank, 44), DATANUM(DATA_mdbank, 45), DATANUM(DATA_mdbank, 46),
    DATANUM(DATA_mdbank, 47), DATANUM(DATA_mdbank, 48), DATANUM(DATA_mdbank, 49), DATANUM(DATA_mdbank, 50),
    DATANUM(DATA_mdbank, 51), DATANUM(DATA_mdbank, 37), DATANUM(DATA_mdbank, 38), DATANUM(DATA_mdbank, 39),
    DATANUM(DATA_mdbank, 40), DATANUM(DATA_mdbank, 53), DATANUM(DATA_mdbank, 52), DATANUM(DATA_mdbank, 59),
    DATANUM(DATA_mdbank, 60), DATANUM(DATA_mdbank, 61), DATANUM(DATA_mdbank, 62), DATANUM(DATA_mdbank, 55),
    DATANUM(DATA_mdbank, 63), DATANUM(DATA_mdbank, 56), DATANUM(DATA_mdbank, 57), DATANUM(DATA_mdbank, 58),
};
MDBANK_ITEM lbl_1_data_22C[55] = {
    { 0, 1, 1, 10, 4, { -1, -1, -1, -1, -1 }, 0, 0, 0x70000, 0x70037 },
    { 0, 0, 2, 30, 5, { 5, -1, 0, 1, -1 }, 0, 0, 0x70001, 0x70039 },
    { 0, 0, 3, 30, 6, { -1, -1, -1, -1, -1 }, 0, 0, 0x70002, 0x7003A },
    { 0, 0, 4, 30, 7, { -1, -1, -1, -1, -1 }, 0, 0, 0x70003, 0x7003B },
    { 0, 0, 51, 100, 33, { -1, -1, -1, -1, -1 }, 0, 0, 0x70032, 0x7006F },
    { 0, 0, 52, 50, 34, { -1, -1, -1, -1, -1 }, 0, 0, 0x70033, 0x70070 },
    { 0, 0, 6, 50, 9, { -1, -1, -1, -1, -1 }, 0, 0, 0x70005, 0x7003E },
    { 0, 0, 7, 50, 21, { -1, -1, -1, -1, -1 }, 0, 0, 0x70006, 0x7003F },
    { 2, 0, 8, 50, 22, { -1, -1, -1, -1, -1 }, 0, 0, 0x70007, 0x70040 },
    { 0, 3, 9, 30, 23, { -1, -1, -1, -1, -1 }, 0, 0, 0x70008, 0x70042 },
    { 1, 0, 11, 10, 10, { -1, 27, -1, -1, 1 }, 0, 0, 0x7000A, 0x70046 },
    { 1, 0, 12, 10, 10, { -1, 27, -1, -1, 2 }, 0, 0, 0x7000B, 0x70048 },
    { 1, 0, 13, 10, 10, { -1, 27, -1, -1, 3 }, 0, 0, 0x7000C, 0x70049 },
    { 1, 0, 14, 10, 10, { -1, 27, -1, -1, 4 }, 0, 0, 0x7000D, 0x7004A },
    { 1, 0, 15, 10, 10, { -1, 28, -1, -1, 0 }, 0, 0, 0x7000E, 0x7004B },
    { 1, 0, 16, 20, 10, { -1, 28, -1, -1, 1 }, 0, 0, 0x7000F, 0x7004C },
    { 1, 0, 17, 20, 10, { -1, 28, -1, -1, 2 }, 0, 0, 0x70010, 0x7004D },
    { 1, 0, 18, 20, 10, { -1, 28, -1, -1, 3 }, 0, 0, 0x70011, 0x7004E },
    { 1, 0, 19, 20, 10, { -1, 28, -1, -1, 4 }, 0, 0, 0x70012, 0x7004F },
    { 1, 0, 20, 20, 10, { -1, 29, -1, -1, 0 }, 0, 0, 0x70013, 0x70050 },
    { 1, 0, 21, 30, 10, { -1, 29, -1, -1, 1 }, 0, 0, 0x70014, 0x70051 },
    { 1, 0, 22, 30, 10, { -1, 29, -1, -1, 2 }, 0, 0, 0x70015, 0x70052 },
    { 1, 0, 23, 30, 10, { -1, 29, -1, -1, 3 }, 0, 0, 0x70016, 0x70053 },
    { 1, 0, 24, 30, 10, { -1, 29, -1, -1, 4 }, 0, 0, 0x70017, 0x70054 },
    { 1, 0, 25, 30, 10, { -1, 30, -1, -1, 0 }, 0, 0, 0x70018, 0x70055 },
    { 1, 0, 26, 40, 10, { -1, 30, -1, -1, 1 }, 0, 0, 0x70019, 0x70056 },
    { 1, 0, 27, 40, 10, { -1, 30, -1, -1, 2 }, 0, 0, 0x7001A, 0x70057 },
    { 1, 0, 28, 40, 10, { -1, 30, -1, -1, 3 }, 0, 0, 0x7001B, 0x70058 },
    { 1, 0, 29, 40, 10, { -1, 30, -1, -1, 4 }, 0, 0, 0x7001C, 0x70059 },
    { 0, 0, 30, 10, 25, { -1, -1, -1, -1, -1 }, 0, 0, 0x7001D, 0x7005A },
    { 0, 0, 31, 30, 11, { -1, -1, -1, -1, -1 }, 0, 0, 0x7001E, 0x7005B },
    { 0, 0, 32, 30, 11, { -1, -1, -1, -1, -1 }, 0, 0, 0x7001F, 0x7005C },
    { 0, 0, 33, 30, 11, { -1, -1, -1, -1, -1 }, 0, 0, 0x70020, 0x7005D },
    { 0, 0, 34, 30, 11, { -1, -1, -1, -1, -1 }, 0, 0, 0x70021, 0x7005E },
    { 0, 0, 35, 30, 11, { -1, -1, -1, -1, -1 }, 0, 0, 0x70022, 0x7005F },
    { 0, 0, 36, 10, 12, { -1, -1, -1, -1, -1 }, 0, 0, 0x70023, 0x70060 },
    { 0, 0, 37, 10, 13, { -1, -1, -1, -1, -1 }, 0, 0, 0x70024, 0x70061 },
    { 0, 0, 38, 10, 14, { -1, -1, -1, -1, -1 }, 0, 0, 0x70025, 0x70062 },
    { 0, 0, 39, 10, 15, { -1, -1, -1, -1, -1 }, 0, 0, 0x70026, 0x70063 },
    { 0, 0, 40, 10, 16, { -1, -1, -1, -1, -1 }, 0, 0, 0x70027, 0x70064 },
    { 0, 0, 41, 10, 17, { -1, -1, -1, -1, -1 }, 0, 0, 0x70028, 0x70065 },
    { 0, 0, 42, 10, 18, { -1, -1, -1, -1, -1 }, 0, 0, 0x70029, 0x70066 },
    { 0, 0, 43, 10, 19, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002A, 0x70067 },
    { 0, 0, 44, 10, 20, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002B, 0x70068 },
    { 0, 0, 45, 10, 26, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002C, 0x70069 },
    { 0, 0, 46, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002D, 0x7006A },
    { 0, 0, 47, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002E, 0x7006B },
    { 0, 0, 48, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x7002F, 0x7006E },
    { 0, 0, 49, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x70030, 0x70074 },
    { 0, 0, 50, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x70031, 0x7006D },
    { 0, 0, 54, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x70035, 0x7006C },
    { 0, 0, 55, 10, 3, { -1, -1, -1, -1, -1 }, 0, 0, 0x70036, 0x70073 },
    { 0, 0, 10, 10, 24, { -1, -1, -1, -1, -1 }, 0, 0, 0x70009, 0x70045 },
    { 3, 0, 53, 10, 24, { -1, -1, -1, -1, -1 }, 0, 0, 0x70034, 0x70071 },
    { 0, 2, 5, 100, 8, { -1, -1, -1, -1, -1 }, 0, 0, 0x70004, 0x7003C },
};
s32 lbl_1_data_90C = -1;

/* .data placement: lbl_1_data_932/_938 are defined in PART1 after fn_1_0 (its string is
   lbl_1_data_910); lbl_1_data_964 before fn_1_2D98; lbl_1_data_970/_972/_974 before
   fn_1_3788. Later .data (strings, lbl_1_data_9D0, _9DC, _9E8, _A1C) belongs to the part
   whose function first uses it. */

/* @@PART1@@ */
void fn_1_0(HUWINID winId, u32 mess, s16 no)
{
    s32 messTbl[2] = { 0x180000, -1 };
    s32 seTbl[16] = {
        0x3B5, 0x3B6, 0x3B7, 0x3B8, 0x3B9, 0x3BA, 0x3BB, -1,
        0x3AD, 0x3AE, 0x3AF, 0x3B0, 0x3B1, 0x3B2, 0x3B3, -1
    };
    s16 i;
    no--;
    OSReport("# ========== win callback :: %d\n", no);
    if (lbl_1_data_90C != mess) {
        lbl_1_data_90C = mess;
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

s16 lbl_1_data_932[2] = { -1, -1 };
s32 lbl_1_data_938[3] = { -1, -1, -1 };

void fn_1_1AC(void)
{
    s16 i;
    lbl_1_bss_1930.star = GWBankStarGet();
    lbl_1_bss_1930.unk2 = 0;
    if (lbl_1_bss_2C == 0) {
        lbl_1_bss_1930.unk4 = 0;
        lbl_1_bss_1930.unk6 = 0;
    } else if (lbl_1_bss_30 == 1) {
        lbl_1_bss_1930.unk4 = 0;
        lbl_1_bss_1930.unk6 = 0;
    } else {
        lbl_1_bss_1930.unk2 = 9;
        lbl_1_bss_1930.unk4 = 4;
        lbl_1_bss_1930.unk6 = 1;
    }
    for (i = 0; i < 55; i++) {
        lbl_1_data_22C[i].ownF = 0;
        if (GWBankFlagGet(lbl_1_data_22C[i].flagNo)) {
            lbl_1_data_22C[i].ownF = 1;
        }
    }
}

void fn_1_308(void)
{
    s16 i;
    if (lbl_1_bss_1930.star < 0) {
        lbl_1_bss_1930.star = 0;
    }
    if (lbl_1_bss_1930.star > 9999) {
        lbl_1_bss_1930.star = 9999;
    }
    GwCommon.bankStar = lbl_1_bss_1930.star;
    for (i = 0; i < 55; i++) {
        if (lbl_1_data_22C[i].ownF == 1) {
            GWBankFlagSet(lbl_1_data_22C[i].flagNo);
        }
    }
    if (GWBankFlagGet(6)) {
        GWMgUnlockSet(0x2A5);
    }
}

void fn_1_3FC(MDBANK_CAMERA *camera, float speed)
{
    fn_1_111F8(&camera->center, &camera->centerEnd, speed);
    fn_1_111F8(&camera->rot, &camera->rotEnd, speed);
    camera->zoom = fn_1_111B0(camera->zoom, camera->zoomEnd, speed);
}

void fn_1_46C(OMOBJ *obj, MDBANK_CAMERA *camera)
{
    if (camera->func) {
        camera->func(obj, camera);
    }
}

void fn_1_4B8(OMOBJ *obj)
{
    MDBANK_CAMERA *camera = &lbl_1_bss_1998;
    fn_1_46C(obj, camera);
    Center.x = camera->center.x;
    Center.y = camera->center.y;
    Center.z = camera->center.z;
    CRot.x = camera->rot.x;
    CRot.y = camera->rot.y;
    CRot.z = camera->rot.z;
    CZoom = camera->zoom;
    omOutView(obj);
}

void fn_1_588(MDBANK_CAMERA_FUNC func)
{
    MDBANK_CAMERA *camera = &lbl_1_bss_1998;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 30.0f, 10.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    memset(camera, 0, sizeof(MDBANK_CAMERA));
    camera->func = func;
    camera->center.x = 0.0f;
    camera->center.y = 65.0f;
    camera->center.z = -800.0f;
    camera->rot.x = -7.25f;
    camera->rot.y = 0.0f;
    camera->rot.z = 0.0f;
    if (lbl_1_bss_2C == 0) {
        camera->zoom = 2650.0f;
    } else {
        camera->zoom = 2150.0f;
    }
    camera->obj = omAddObjEx(lbl_1_bss_0, 0x100, 0, 0, -1, fn_1_4B8);
}

void fn_1_724(void)
{
    MDBANK_CAMERA *camera = &lbl_1_bss_1998;
    Hu3DCameraKill(HU3D_CAM0);
    if (camera->obj) {
        omDelObjEx(lbl_1_bss_0, camera->obj);
    }
    camera->obj = NULL;
}

void fn_1_780(void)
{
    HuVecF pos[2] = { { 0.0f, 1.0f, 1.0f }, { -1.0f, 1.0f, -1.0f } };
    HuVecF dir[2] = { { 0.0f, -1.0f, -1.0f }, { 1.0f, -1.0f, -1.0f } };
    GXColor color = { 128, 128, 255, 32 };
    lbl_1_bss_1994[0] = Hu3DGLightCreateV(&pos[0], &dir[0], &color);
    Hu3DGLightInfinitytSet(lbl_1_bss_1994[0]);
    Hu3DGLightStaticSet(lbl_1_bss_1994[0], TRUE);
    lbl_1_bss_1994[1] = Hu3DGLightCreateV(&pos[1], &dir[1], &color);
    Hu3DGLightInfinitytSet(lbl_1_bss_1994[1]);
    Hu3DGLightStaticSet(lbl_1_bss_1994[1], TRUE);
}

void fn_1_8B4(void)
{
    Hu3DGLightKill(lbl_1_bss_1994[0]);
    Hu3DGLightKill(lbl_1_bss_1994[1]);
}

void fn_1_8F0(void)
{
    HuVecF pos = { 0.0f, 3000.0f, 600.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_9A4(void)
{
}

void fn_1_9A8(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOn(lbl_1_bss_198C[winNo]);
    } else {
        HuWinExOpen(lbl_1_bss_198C[winNo]);
    }
}

void fn_1_A18(s16 winNo)
{
    if (winNo == 0) {
        HuWinDispOff(lbl_1_bss_198C[winNo]);
    } else {
        HuWinExClose(lbl_1_bss_198C[winNo]);
    }
}

void fn_1_A88(s16 winNo)
{
    HuWinMesWait(lbl_1_bss_198C[winNo]);
}

s16 fn_1_AC4(s16 winNo, s16 mode)
{
    s16 choice = 0;
    if (mode == 1) {
        HuWinAttrSet(lbl_1_bss_198C[winNo], HUWIN_ATTR_NOCANCEL);
    } else {
        HuWinAttrReset(lbl_1_bss_198C[winNo], HUWIN_ATTR_NOCANCEL);
    }
    choice = HuWinChoiceGet(lbl_1_bss_198C[winNo], -1);
    if (mode == 2 && choice == -1) {
        choice = 1;
    }
    return choice;
}

void fn_1_B98(s16 winNo, u32 mess, s16 speed)
{
    HuWinAttrSet(lbl_1_bss_198C[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinMesSet(lbl_1_bss_198C[winNo], mess);
    HuWinMesSpeedSet(lbl_1_bss_198C[winNo], speed);
    if (lbl_1_data_90C != mess) {
        lbl_1_data_90C = -1;
    }
}

void fn_1_C54(s16 winNo, u32 mess, s16 insertNo)
{
    HuWinAttrSet(lbl_1_bss_198C[winNo], HUWIN_ATTR_ALIGN_CENTER);
    HuWinHomeClear(lbl_1_bss_198C[winNo]);
    HuWinInsertMesSet(lbl_1_bss_198C[winNo], mess, insertNo);
}

void fn_1_CE4(void)
{
    s16 i;
    HuWinInit(1);
    lbl_1_bss_198C[0] = HuWinExCreateFrame(16.0f, 337.0f, 544, 42, -1, 0);
    HuWinDispOff(lbl_1_bss_198C[0]);
    HuWinBGTPLvlSet(lbl_1_bss_198C[0], 0.0f);
    lbl_1_bss_198C[1] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 5);
    HuWinDispOff(lbl_1_bss_198C[1]);
    HuWinBGTPLvlSet(lbl_1_bss_198C[1], 0.9f);
    lbl_1_bss_198C[2] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 3);
    HuWinDispOff(lbl_1_bss_198C[2]);
    HuWinBGTPLvlSet(lbl_1_bss_198C[2], 0.9f);
    lbl_1_bss_198C[3] = HuWinExCreateFrame(16.0f, 372.0f, 544, 68, -1, 4);
    HuWinDispOff(lbl_1_bss_198C[3]);
    HuWinBGTPLvlSet(lbl_1_bss_198C[3], 0.9f);
    for (i = 0; i < 4; i++) {
        winData[lbl_1_bss_198C[i]].padMask = HUWIN_PLAYER_1;
        HuWinCallbackSet(lbl_1_bss_198C[i], (HUWIN_CALLBACK)fn_1_0);
    }
}

void fn_1_F0C(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        HuWinExKill(lbl_1_bss_198C[i]);
    }
    HuWinAllKill();
}

/* main window: lbl_1_data_932[0] is the open window, lbl_1_data_938[0..1] its message */
void fn_1_F68(s16 winNo)
{
    if (lbl_1_data_932[0] != -1 && lbl_1_data_932[0] != winNo) {
        HuWinHomeClear(lbl_1_data_932[0]); /* retail passes the window number */
        fn_1_A18(lbl_1_data_932[0]);
    }
    if (lbl_1_data_932[0] == -1 || lbl_1_data_932[0] != winNo) {
        lbl_1_data_932[0] = winNo;
        lbl_1_data_938[0] = -1;
        lbl_1_data_938[1] = -1;
        fn_1_9A8(lbl_1_data_932[0]);
    }
}

void fn_1_10E4(void)
{
    if (lbl_1_data_932[0] != -1) {
        fn_1_A18(lbl_1_data_932[0]);
    }
    lbl_1_data_932[0] = -1;
    lbl_1_data_938[0] = -1;
    lbl_1_data_938[1] = -1;
}

void fn_1_11A0(void)
{
    if (lbl_1_data_932[0] != -1) {
        fn_1_A88(lbl_1_data_932[0]);
    }
}

s16 fn_1_1200(s16 mode)
{
    if (lbl_1_data_932[0] != -1) {
        return fn_1_AC4(lbl_1_data_932[0], mode);
    }
    return 0;
}

void fn_1_12F8(s16 winNo, s32 mess, s16 speed)
{
    fn_1_F68(winNo);
    if (lbl_1_data_938[0] != mess) {
        lbl_1_data_938[0] = mess;
        lbl_1_data_938[1] = -1;
        fn_1_B98(lbl_1_data_932[0], lbl_1_data_938[0], speed);
    }
}

void fn_1_1540(s16 winNo, s32 mess, s16 insertNo)
{
    fn_1_F68(winNo);
    if (lbl_1_data_938[1] != mess) {
        lbl_1_data_938[0] = -1;
        lbl_1_data_938[1] = mess;
        fn_1_C54(lbl_1_data_932[0], lbl_1_data_938[1], insertNo);
    }
}

/* second window: lbl_1_data_932[1], message lbl_1_data_938[2] */
void fn_1_1764(s32 mess)
{
    if (lbl_1_data_932[1] == -1) {
        lbl_1_data_932[1] = 0;
        lbl_1_data_938[2] = -1;
        fn_1_9A8(lbl_1_data_932[1]);
    }
    if (lbl_1_data_938[2] != mess) {
        lbl_1_data_938[2] = mess;
        fn_1_B98(lbl_1_data_932[1], lbl_1_data_938[2], 0);
    }
}

void fn_1_18E8(void)
{
    if (lbl_1_data_932[1] != -1) {
        fn_1_A18(lbl_1_data_932[1]);
    }
    lbl_1_data_932[1] = -1;
    lbl_1_data_938[2] = -1;
}

void fn_1_1994(void)
{
    MDBANK_SPRDATA *sprData = lbl_1_data_3C;
    s16 i;
    for (i = 0; i < 12; i++) {
        lbl_1_bss_1958[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_4[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_194E[i] = HuSprGrpCreate(lbl_1_data_34[i]);
    }
    for (i = 0; i < 11; i++, sprData++) {
        lbl_1_bss_1938[i] = HuSprCreate(lbl_1_bss_1958[sprData->animNo], sprData->prio + 6000, sprData->bank);
        HuSprGrpMemberSet(lbl_1_bss_194E[sprData->grpNo], sprData->memberNo, lbl_1_bss_1938[i]);
        HuSprPosSet(lbl_1_bss_194E[sprData->grpNo], sprData->memberNo, sprData->posX, sprData->posY);
        HuSprScaleSet(lbl_1_bss_194E[sprData->grpNo], sprData->memberNo, sprData->scaleX, sprData->scaleY);
        HuSprZRotSet(lbl_1_bss_194E[sprData->grpNo], sprData->memberNo, sprData->zRot);
    }
    for (i = 0; i < 4; i++) {
        fn_1_11880(lbl_1_bss_194E[i], HUSPR_ATTR_DISPOFF);
    }
    HuSprExecLayerCameraSet(64, 1, 2);
    HuSprExecLayerCameraSet(65, 1, 4);
}

void fn_1_1BD0(void)
{
}

void fn_1_1BD4(OMOBJ *obj)
{
    if (obj->work[3]++ > 45) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_1C64(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 20.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = fn_1_1BD4;
}

void fn_1_1CD8(OMOBJ *obj)
{
    if (obj->work[3]++ > 45) {
        obj->objFunc = NULL;
        Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_1D68(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[1], 0.0f, 20.0f, 0);
    obj->work[3] = 0;
    obj->objFunc = fn_1_1CD8;
}

void fn_1_1DDC(OMOBJ *obj)
{
    MDBANK_PATH *path = &lbl_1_bss_175C;
    HuVecF pos;
    float rotY;
    fn_1_11678(&pos, fn_1_11458(0.0f, 1.0f, path->time, path->maxTime), &path->pos[0], &path->pos[1], &path->pos[2]);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    rotY = fn_1_11458(0.0f, 15.0f, path->time, path->maxTime);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, rotY, 0.0f);
    if ((path->time += 1.0f) > path->maxTime) {
        obj->objFunc = NULL;
    }
}

void fn_1_1EE8(void)
{
    OMOBJ *obj = lbl_1_bss_C;
    MDBANK_PATH *path = &lbl_1_bss_175C;
    fn_1_1115C(&path->pos[0], -100.0f, 25.0f, 0.0f);
    fn_1_1115C(&path->pos[1], -300.0f, 25.0f, 0.0f);
    fn_1_1115C(&path->pos[2], -350.0f, 150.0f, 0.0f);
    path->time = 0.0f;
    path->maxTime = 60.0f;
    obj->objFunc = fn_1_1DDC;
}

void fn_1_1FD8(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 64), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        obj->mtnId[i] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(i + DATANUM(DATA_mdbank, 65), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    if (lbl_1_bss_2C == 0) {
        Hu3DModelPosSet(obj->mdlId[0], -100.0f, 25.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    } else {
        Hu3DModelPosSet(obj->mdlId[0], -350.0f, 150.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 15.0f, 0.0f);
    }
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    Hu3DModelShadowSet(obj->mdlId[0]);
    obj->objFunc = NULL;
}

void fn_1_21E4(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 0; i < 3; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_226C(OMOBJ *obj)
{
    MDBANK_PATH *path = &lbl_1_bss_171C;
    HuVecF pos;
    float rotY;
    fn_1_11678(&pos, fn_1_11458(0.0f, 1.0f, path->time, path->maxTime), &path->pos[0], &path->pos[1], &path->pos[2]);
    Hu3DModelPosSetV(obj->mdlId[0], &pos);
    rotY = fn_1_11458(0.0f, -15.0f, path->time, path->maxTime);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, rotY, 0.0f);
    if ((path->time += 1.0f) > path->maxTime) {
        obj->objFunc = NULL;
    }
}

void fn_1_2378(void)
{
    OMOBJ *obj = lbl_1_bss_10;
    MDBANK_PATH *path = &lbl_1_bss_171C;
    fn_1_1115C(&path->pos[0], 100.0f, 25.0f, 0.0f);
    fn_1_1115C(&path->pos[1], 300.0f, 25.0f, 0.0f);
    fn_1_1115C(&path->pos[2], 350.0f, 150.0f, 0.0f);
    path->time = 0.0f;
    path->maxTime = 60.0f;
    obj->objFunc = fn_1_226C;
}

void fn_1_2468(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 68), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 69), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        obj->mtnId[i] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(i + DATANUM(DATA_mdbank, 70), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelHookSet(obj->mdlId[0], "gN01m1-itemhook_R", obj->mdlId[1]);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    if (lbl_1_bss_2C == 0) {
        Hu3DModelPosSet(obj->mdlId[0], 100.0f, 25.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    } else {
        Hu3DModelPosSet(obj->mdlId[0], 350.0f, 150.0f, 0.0f);
        Hu3DModelRotSet(obj->mdlId[0], 0.0f, -15.0f, 0.0f);
    }
    Hu3DModelScaleSet(obj->mdlId[0], 1.25f, 1.25f, 1.25f);
    Hu3DModelShadowSet(obj->mdlId[0]);
    obj->objFunc = NULL;
}

void fn_1_26B0(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        Hu3DModelHookReset(obj->mdlId[1]);
        for (i = 0; i < 3; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        Hu3DModelKill(obj->mdlId[0]);
        Hu3DModelKill(obj->mdlId[1]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_2750(OMOBJ *obj)
{
    float tpLvl = fn_1_1116C(1.0f, 0.0f, obj->work[0], 10.0f);
    HuSprGrpTPLvlSet(lbl_1_bss_194E[0], tpLvl);
    if (++obj->work[0] > 10) {
        fn_1_11880(lbl_1_bss_194E[0], HUSPR_ATTR_DISPOFF);
        obj->objFunc = NULL;
    }
}

void fn_1_281C(void)
{
    if (lbl_1_bss_2C == 0) {
        HuSprGrpPosSet(lbl_1_bss_194E[0], 288.0f, 120.0f);
        fn_1_11900(lbl_1_bss_194E[0], HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_2888(void)
{
    OMOBJ *obj = lbl_1_bss_4;
    obj->objFunc = fn_1_2750;
}

void fn_1_28B4(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 0), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    obj->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 1), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[1] = Hu3DMotionIDGet(obj->mdlId[0]); /* retail reads model 0 */
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(obj->mdlId[1], 1);
    Hu3DMotionShiftSet(obj->mdlId[1], obj->mtnId[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelTPLvlSet(obj->mdlId[1], 0.6f);
    Hu3DModelShadowMapSet(obj->mdlId[0]);
    fn_1_281C();
    obj->objFunc = NULL;
}

void fn_1_2A50(OMOBJ *obj)
{
    if (obj) {
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_2AA4(OMOBJ *obj)
{
    HuVecF rot;
    Hu3DModelRotGet(obj->mdlId[0], &rot);
    rot.z -= 0.1f;
    if (rot.z < 0.0f) {
        rot.z += 360.0f;
    }
    Hu3DModelRotSetV(obj->mdlId[0], &rot);
}

void fn_1_2B34(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 2), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(obj->mdlId[0], 0.0f, -100.0f, -850.0f);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    obj->mtnId[0] = Hu3DAnimCreate(lbl_1_bss_1958[0], obj->mdlId[0], "dpic00");
    obj->mtnId[1] = Hu3DAnimCreate(lbl_1_bss_1958[1], obj->mdlId[0], "dpic01");
    obj->objFunc = fn_1_2AA4;
}

void fn_1_2C54(OMOBJ *obj)
{
    if (obj) {
        Hu3DAnimKill(obj->mtnId[0]);
        Hu3DAnimKill(obj->mtnId[1]);
        obj->mtnId[0] = -1;
        obj->mtnId[1] = -1;
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_2CD8(s16 memberNo, HuVecF *pos, float ofsX, float ofsY)
{
    HuVecF pos2D = { 0.0f, 0.0f, 0.0f };
    if (pos) {
        Hu3D3Dto2D(pos, 1, &pos2D);
    }
    HuSprPosSet(lbl_1_bss_194E[1], memberNo, pos2D.x + ofsX, pos2D.y + ofsY);
}

void fn_1_2D70(s16 no)
{
    lbl_1_bss_1700[no] = 2.0f;
}

s16 lbl_1_data_964[6] = { 0 };

void fn_1_2D98(s16 no, HuVecF *pos, float ofsX, float ofsY)
{
    OMOBJ *obj = lbl_1_bss_14;
    if (obj->work[no] != 1) {
        fn_1_2D70(no);
        fn_1_2CD8(no, pos, ofsX, ofsY);
        HuSprScaleSet(lbl_1_bss_194E[1], no, 2.0f, 2.0f);
        HuSprAttrReset(lbl_1_bss_194E[1], no, HUSPR_ATTR_DISPOFF);
        obj->work[no] = 1;
        lbl_1_data_964[no] = 1;
    }
}

void fn_1_2EFC(s16 no)
{
    OMOBJ *obj = lbl_1_bss_14;
    obj->work[no] = 0;
    lbl_1_data_964[no] = 0;
    HuSprAttrSet(lbl_1_bss_194E[1], no, HUSPR_ATTR_DISPOFF);
}

void fn_1_2F80(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1700[i] = fn_1_111B0(lbl_1_bss_1700[i], 1.0f, 5.0f);
        HuSprScaleSet(lbl_1_bss_194E[1], i, lbl_1_bss_1700[i], lbl_1_bss_1700[i]);
    }
}

void fn_1_304C(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        fn_1_2EFC(i);
        lbl_1_data_964[i] = 0;
    }
}

void fn_1_3100(HuVecF *pos)
{
    lbl_1_bss_1710.x = pos->x - 50.0f;
    lbl_1_bss_1710.y = 50.0f + pos->y;
    lbl_1_bss_1710.z = 50.0f + pos->z;
}

void fn_1_3164(HuVecF *pos)
{
    OMOBJ *obj = lbl_1_bss_14;
    Hu3DModelPosSetV(obj->mdlId[0], pos);
    Hu3DModelRotSet(obj->mdlId[0], 0.0f, 0.0f, 180.0f);
    Hu3DModelScaleSet(obj->mdlId[0], 1.0f, 1.0f, 1.0f);
    fn_1_3100(pos);
    Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
}

void fn_1_3280(void)
{
    OMOBJ *obj = lbl_1_bss_14;
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
}

void fn_1_32C0(OMOBJ *obj)
{
    HuVecF vec;
    Hu3DModelPosGet(obj->mdlId[0], &vec);
    fn_1_111F8(&vec, &lbl_1_bss_1710, 3.0f);
    Hu3DModelPosSetV(obj->mdlId[0], &vec);
    Hu3DModelRotGet(obj->mdlId[0], &vec);
    vec.z = fn_1_111B0(vec.z, 0.0f, 3.0f);
    Hu3DModelRotSetV(obj->mdlId[0], &vec);
    Hu3DModelScaleGet(obj->mdlId[0], &vec);
    vec.x = vec.y = vec.z = fn_1_111B0(vec.x, 0.3f, 3.0f);
    Hu3DModelScaleSetV(obj->mdlId[0], &vec);
    fn_1_2F80();
    fn_1_3640();
}

void fn_1_3468(OMOBJ *obj)
{
    omSetStatBit(obj, 0x100);
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 8), HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mtnId[0] = Hu3DMotionIDGet(obj->mdlId[0]);
    Hu3DModelLayerSet(obj->mdlId[0], 5);
    Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    fn_1_3280();
    fn_1_304C();
    obj->objFunc = fn_1_32C0;
}

void fn_1_35E0(OMOBJ *obj)
{
    if (obj) {
        Hu3DMotionKill(obj->mdlId[0]); /* retail passes the model */
        Hu3DModelKill(obj->mdlId[0]);
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

void fn_1_3640(void)
{
    OMOBJ *obj = lbl_1_bss_20;
    MDBANK_PATH *path;
    s16 i;
    HuVecF pos;
    float ofsY;
    for (i = 0; i < 20; i++) {
        path = &lbl_1_bss_300[i];
        ofsY = fn_1_11384(0.0f, 0.25f, path->time, path->maxTime);
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        pos.y += ofsY;
        Hu3DModelPosSetV(obj->mdlId[i], &pos);
        if ((path->time += 1.0f) > path->maxTime) {
            path->time = 0.0f;
            path->maxTime = frandmod(180) + 180;
        }
    }
}

s16 lbl_1_data_970 = 100;
s16 lbl_1_data_972 = 100;
s16 lbl_1_data_974 = 60;

void fn_1_3788(OMOBJ *obj)
{
    MDBANK_PATH *path;
    s16 i;
    s16 start;
    s16 end;
    s16 mdlNo;
    float y;
    HuVecF pos;
    if (lbl_1_data_970 > 0) {
        start = 20;
        end = 80;
        for (i = start; i < end; i++) {
            path = &lbl_1_bss_300[i];
            if (--lbl_1_bss_34[0] >= 0) {
                break;
            }
            if (path->mode == 0) {
                HuAudFXPlay(0x588);
                lbl_1_bss_34[0] = lbl_1_data_974;
                path->mode = 1;
                path->time = 0.0f;
                path->maxTime = 90.0f;
                if (lbl_1_bss_1930.star >= 20) {
                    fn_1_1115C(&path->pos[0], 0.0f, frandmod(50) + 350, -100.0f);
                } else {
                    mdlNo = lbl_1_bss_1930.star - 1;
                    if (mdlNo < 0) {
                        mdlNo = 0;
                    }
                    Hu3DModelPosGet(obj->mdlId[mdlNo], &path->pos[0]);
                }
                y = frandmod(50) + 675;
                fn_1_1115C(&path->pos[1], frandmod(300) - 150, y, 300.0f);
                fn_1_1115C(&path->pos[2], 0.0f, 244.0f, 600.0f);
                lbl_1_bss_1930.star--;
                if (lbl_1_bss_1930.star < 0) {
                    lbl_1_bss_1930.star = 0;
                }
                lbl_1_data_970--;
                if (lbl_1_data_970 < 0) {
                    lbl_1_data_970 = 0;
                }
                path->rotY = frandmod(5000) - 2500;
                Hu3DModelPosSetV(obj->mdlId[i], &path->pos[0]);
                Hu3DModelRotSet(obj->mdlId[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelScaleSet(obj->mdlId[i], 0.25f, 0.25f, 0.25f);
                Hu3DModelLayerSet(obj->mdlId[i], 1);
                Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                break;
            }
        }
    }
    for (i = 20; i < 80; i++) {
        path = &lbl_1_bss_300[i];
        if (path->mode != 0) {
            if (path->time > path->maxTime / 2) {
                Hu3DModelLayerSet(obj->mdlId[i], 2);
            }
            fn_1_11678(&pos, fn_1_1116C(0.0f, 1.0f, path->time, path->maxTime), &path->pos[0], &path->pos[1], &path->pos[2]);
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            Hu3DModelRotGet(obj->mdlId[i], &pos);
            pos.y = fn_1_1116C(path->rotY, 0.0f, path->time, path->maxTime);
            Hu3DModelRotSetV(obj->mdlId[i], &pos);
            pos.x = pos.y = pos.z = fn_1_1116C(0.25f, 0.8f, path->time, path->maxTime);
            Hu3DModelScaleSetV(obj->mdlId[i], &pos);
            if ((path->time += 1.0f) > 2.0f + path->maxTime) {
                Hu3DModelPosGet(obj->mdlId[i], &pos);
                fn_1_131C8(&pos);
                HuAudFXPlay(0x58A);
                path->mode = 0;
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
                lbl_1_data_22C[lbl_1_data_972].price--;
                if (lbl_1_data_22C[lbl_1_data_972].price < 0) {
                    lbl_1_data_22C[lbl_1_data_972].price = 0;
                }
            }
        }
    }
    if (lbl_1_data_22C[lbl_1_data_972].price <= 0) {
        obj->objFunc = NULL;
    }
}

void fn_1_3DBC(s16 itemNo, s16 num)
{
    OMOBJ *obj = lbl_1_bss_20;
    lbl_1_data_972 = itemNo;
    lbl_1_data_970 = num;
    if (num >= 60) {
        lbl_1_data_974 = 5;
    } else {
        lbl_1_data_974 = 5;
    }
    obj->objFunc = fn_1_3788;
}

void fn_1_3E30(OMOBJ *obj)
{
    s16 i;
    omSetStatBit(obj, 0x100);
    for (i = 0; i < 80; i++) {
        if (i == 0) {
            obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_mdbank, 23), HU_MEMNUM_OVL, HEAP_MODEL));
            obj->mtnId[i] = Hu3DMotionIDGet(obj->mdlId[i]);
        } else {
            obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        }
        Hu3DModelScaleSet(obj->mdlId[i], 0.8f, 0.8f, 0.8f);
        Hu3DModelLayerSet(obj->mdlId[i], 1);
        Hu3DMotionShiftSet(obj->mdlId[i], obj->mtnId[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
    }
    for (i = 0; i < 20; i++) {
        lbl_1_bss_210[i].x = frandmod(120) - 60;
        lbl_1_bss_210[i].y = frandmod(80) - 40;
        lbl_1_bss_210[i].z = frandmod(20);
        Hu3DModelPosSet(obj->mdlId[i], lbl_1_bss_210[i].x, lbl_1_bss_210[i].y, lbl_1_bss_210[i].z);
        Hu3DModelRotSet(obj->mdlId[i], 0.0f, frandmod(90) - 45, 0.0f);
        Hu3DModelScaleSet(obj->mdlId[i], 0.4f, 0.4f, 0.4f);
    }
    obj->objFunc = NULL;
}

void fn_1_4184(OMOBJ *obj)
{
    s16 i;
    if (obj) {
        for (i = 49; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        Hu3DMotionKill(obj->mdlId[0]); /* retail passes the model */
        omDelObjEx(lbl_1_bss_0, obj);
    }
    obj = NULL;
}

/* @@PART2@@ */

/* @@PART3@@ */

/* @@PART4@@ */

/* @@PART5@@ */

/* @@END@@ */
