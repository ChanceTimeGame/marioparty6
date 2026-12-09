/* @@HEAD@@ */
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

#pragma dont_inline on

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* no header declares these */
void HuMCListenerCreate(HUMC_CONTEXTID ctxId, HUMC_CONTEXT_CALLBACK cb, u8 flag);
void HuMCListenerKill(void);

typedef struct M667Node_s {
    struct M667Node_s *prev;
    struct M667Node_s *next;
} M667_NODE;

/* An item pool (fn_1_7C8C and on). */
typedef struct M667Pool_s {
    M667_NODE *used;
    M667_NODE *free;
    u32 unk8[2];
} M667_POOL;

/* An object's model/motion definition table (lbl_1_data_558 and on). */
typedef struct M667MdlDef_s {
    s32 dataNum;
    s32 type;
    s32 attr;
    s16 linkNum;
    s16 parent;
} M667_MDLDEF;

/* A COM's timing and choice weights (lbl_1_data_11C); size 0x34. */
typedef struct M667ComParam_s {
    s32 rate;
    s32 tbl[3][4];
} M667_COMPARAM;

/* An effect item (fn_1_2098 and its siblings); size 0x50. */
typedef struct M667Effect_s M667_EFFECT;
typedef void (*M667_EFFFUNC)(M667_EFFECT *eff, int mode);

struct M667Effect_s {
    u16 flags; /* 0x00 */
    s16 time; /* 0x02 */
    s16 unk4; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06 */
    s16 unk8; /* 0x08 */
    s16 num; /* 0x0A (part 2) */
    s16 count; /* 0x0C (part 2) */
    u8 unkE[0x14 - 0xE];
    float alpha; /* 0x14 (part 2) */
    u8 unk18[0x24 - 0x18];
    HuVecF pos; /* 0x24 */
    HuVecF vel; /* 0x30 (part 2) */
    u8 unk3C[0x40 - 0x3C];
    struct M667Trail_s *trail; /* 0x40 (part 2) */
    M667_EFFECT **list; /* 0x44 (part 2) */
    u8 unk48[0x50 - 0x48];
};

/* One entry of the effect table lbl_1_data_494. */
typedef struct M667EffDef_s {
    void (*pre)(void);
    M667_EFFFUNC func;
    u32 size;
    s32 num;
} M667_EFFDEF;

/* One effect type of the effect manager. */
typedef struct M667EffList_s {
    M667_POOL *pool;
    void (*pre)(void);
    M667_EFFFUNC func;
} M667_EFFLIST;

/* The effect manager (lbl_1_bss_C, fn_1_5AF8); size 0x6C. */
typedef struct M667EffMan_s {
    u32 unk0;
    M667_EFFLIST list[8];
    s32 num;
    u32 unk68;
} M667_EFFMAN;

/* A player's work (fn_1_3D74 and on); size 0xA0. */
typedef struct M667Player_s {
    u16 flags; /* 0x00 */
    u16 oldFlags; /* 0x02 */
    s16 comF; /* 0x04 */
    s8 mode; /* 0x06 */
    s8 modeNext; /* 0x07 */
    s8 unk8; /* 0x08 */
    MGPLAYER *player; /* 0x0C */
    s16 timer; /* 0x10 */
    s16 rotTime; /* 0x12 */
    s16 unk14; /* 0x14 */
    s16 playerNo; /* 0x16 */
    s16 charNo; /* 0x18 */
    s8 side; /* 0x1A */
    s8 slot; /* 0x1B */
    u32 unk1C; /* 0x1C */
    HuVecF pos; /* 0x20 */
    int motNo; /* 0x2C */
    float rotYStart; /* 0x30 */
    float rotY; /* 0x34 */
    float rotYEnd; /* 0x38 */
    u8 unk3C[0x44 - 0x3C];
    HuVecF posStart; /* 0x44 (part 2) */
    HuVecF posEnd; /* 0x50 (part 2) */
    u8 unk5C[0x68 - 0x5C];
    HuVecF dir; /* 0x68 */
    u8 unk74[0x7C - 0x74];
    s16 unk7C; /* 0x7C */
    s16 unk7E; /* 0x7E */
    s16 cloudNo; /* 0x80 */
    s16 ballNo; /* 0x82 (part 2) */
    char *hookName; /* 0x84 (part 2) */
    u8 unk88[0x8A - 0x88];
    s16 comDif; /* 0x8A */
    s16 unk8C; /* 0x8C */
    s16 unk8E; /* 0x8E */
    s16 unk90; /* 0x90 */
    s16 unk92; /* 0x92 */
    s16 unk94; /* 0x94 */
    s16 unk96; /* 0x96 */
    M667_COMPARAM *comParam; /* 0x98 */
    u32 unk9C; /* 0x9C */
} M667_PLAYER;

/* A cloud the team of three rides (fn_1_1554 and on); size 0x10. */
typedef struct M667Cloud_s {
    int on; /* 0x00 */
    s16 x; /* 0x04 */
    s16 z; /* 0x06 */
    s16 unk8; /* 0x08 */
    HU3D_MODELID mdlId; /* 0x0A */
    void *colorBuf; /* 0x0C */
} M667_CLOUD;

/* A model moving along a rail (fn_1_1258, fn_1_1338); size 0x14. */
typedef struct M667Rail_s {
    HU3D_MODELID mdlId; /* 0x00 */
    s16 time; /* 0x02 */
    s16 no; /* 0x04 */
    s16 maxTime; /* 0x06 */
    u8 unk8[0xC];
} M667_RAIL;

/* The stage work (fn_1_3ACC); size 0xC4. */
typedef struct M667Stage_s {
    s16 unk0; /* 0x00 */
    s8 num[4]; /* 0x02 */
    s16 unk6; /* 0x06 */
    M667_PLAYER *player[4][4]; /* 0x08 */
    M667_PLAYER *solo; /* 0x48 */
    M667_CLOUD cloud[4]; /* 0x4C */
    u32 unk8C; /* 0x8C */
    M667_RAIL rail[2]; /* 0x90 */
    HU3D_MODELID colMdlId[4]; /* 0xB8 */
    int colMdlNum; /* 0xC0 */
} M667_STAGE;

/* A thrown ball (fn_1_2338 and on); size 0x44. */
typedef struct M667Ball_s {
    s16 side; /* 0x00 */
    s16 mode; /* 0x02 */
    s16 time; /* 0x04 */
    HU3D_MODELID mdlId; /* 0x06 */
    s16 x; /* 0x08 */
    s16 z; /* 0x0A */
    float radius; /* 0x0C (part 2) */
    float t; /* 0x10 */
    float speed; /* 0x14 */
    HuVecF start; /* 0x18 */
    HuVecF dir; /* 0x24 */
    MGACTOR *actor; /* 0x30 */
    float curve[4]; /* 0x34 */
} M667_BALL;

/* The ball manager (lbl_1_bss_8, fn_1_6988); size 0x334. */
typedef struct M667BallMan_s {
    s16 unk0;
    s16 unk2; /* (part 2) */
    M667_BALL ball[12];
} M667_BALLMAN;

/* The game work (fn_1_2B68); size 0x68. */
typedef struct M667Main_s {
    s16 time; /* 0x00 */
    s16 mode; /* 0x02 */
    s16 subMode; /* 0x04 */
    s16 result; /* 0x06 */
    OMOBJ *obj[8]; /* 0x08 */
    int side[4]; /* 0x28 */
    int teamSide; /* 0x38 */
    M667_PLAYER *list[3]; /* 0x3C */
    u32 unk48; /* 0x48 */
    u32 unk4C; /* 0x4C */
    s16 listNum; /* 0x50 */
    s16 comNum; /* 0x52 */
    int micOn; /* 0x54 */
    int ctxId; /* 0x58 */
    int word; /* 0x5C */
    int seNo; /* 0x60 */
    s16 seMode; /* 0x64 */
    s16 seTime; /* 0x66 */
} M667_MAIN;

/* The camera work (fn_1_38E4); size 0x64. */
typedef struct M667Camera_s {
    s16 mode; /* 0x00 */
    s16 unk2; /* 0x02 */
    s16 time; /* 0x04 */
    u8 unk6[0xA];
    int motNo; /* 0x10 */
    HuVecF pos; /* 0x14 */
    HuVecF target; /* 0x20 */
    u8 unk2C[0x64 - 0x2C];
} M667_CAMERA;

/* The light work (fn_1_378C); size 0x10. */
typedef struct M667Light_s {
    s16 unk0; /* 0x00 */
    s16 mode; /* 0x02 */
    u32 unk4; /* 0x04 */
    int lightId; /* 0x08 */
    u32 unkC; /* 0x0C */
} M667_LIGHT;

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void ObjectSetup(void);
void fn_1_19C(void);
void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_1F4(s16 mode, s16 frameNo);
void fn_1_1F8(s16 mode, s16 frameNo);
void fn_1_254(s16 mode, s16 frameNo);
void fn_1_280(s16 mode, s16 frameNo);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_31C(s16 mode, s16 frameNo);
void fn_1_320(s16 mode, s16 frameNo);
void fn_1_324(s16 mode, s16 frameNo);
s32 fn_1_344(u32 max, s32 num, s32 *tbl);
void fn_1_3E0(MGPLAYER *player);
void fn_1_4A8(MGPLAYER *player);
void fn_1_55C(MGPLAYER *player);
void fn_1_5C0(M667_MAIN *work);
int fn_1_730(M667_PLAYER *work);
void fn_1_768(void);
void fn_1_7A4(void);
void fn_1_7F4(void);
BOOL fn_1_B90(void);
BOOL fn_1_BDC(void);
BOOL fn_1_C28(void);
BOOL fn_1_C74(M667_PLAYER *work);
void fn_1_CFC(int mode);
void fn_1_D6C(int no, HuVecF *pos);
BOOL fn_1_EC0(HuVecF *pos);
void fn_1_1000(M667_PLAYER *work);
void fn_1_1238(M667_STAGE *work, HU3D_MODELID mdlId);
void fn_1_1258(int no);
void fn_1_1338(int no);
void fn_1_1554(int no);
void fn_1_1628(int no);
void fn_1_16B8(int no, GXColor *color);
void fn_1_1810(int no, int x, int z);
M667_CLOUD *fn_1_1934(int no);
void fn_1_1968(int no, int dx, int dz);
void fn_1_1A5C(int no, HuVecF *pos);
BOOL fn_1_1AD4(int no, int x, int z);
void fn_1_1B98(void);
void fn_1_1BD8(int mode);
void fn_1_1C1C(int motNo);
BOOL fn_1_1D18(void);
void fn_1_1DB8(MGACTOR *actor, int param);
void fn_1_1DE0(M667_PLAYER *work, int motNo, float shift, u32 attr);
void fn_1_1E5C(M667_PLAYER *work, int mode);
void fn_1_1E8C(M667_PLAYER *work);
void fn_1_1EA0(M667_PLAYER *work, float rotYEnd);
BOOL fn_1_1EB8(M667_PLAYER *work, s16 maxTime);
void fn_1_1FB4(HUMC_RESPONSE *resp);
M667_EFFECT *fn_1_2098(int type, HuVecF *pos);
void fn_1_21B8(M667_EFFECT *eff);
void fn_1_21CC(s16 no, int mode);
M667_BALL *fn_1_2230(s16 no);
s16 fn_1_2270(int side);
void fn_1_2338(s16 no, HuVecF *from, HuVecF *to, float height);
void fn_1_25E8(void);
void fn_1_2644(s16 no);
void fn_1_2878(s16 no);
void fn_1_28D8(MGACTOR *actor);
int fn_1_2998(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_2B68(OMOBJ *obj);
void fn_1_2D3C(OMOBJ *obj);
void fn_1_2DCC(OMOBJ *obj);
void fn_1_30C4(OMOBJ *obj);
void fn_1_3300(OMOBJ *obj);
void fn_1_34EC(OMOBJ *obj);
void fn_1_378C(OMOBJ *obj);
void fn_1_38D0(OMOBJ *obj);
void fn_1_38E4(OMOBJ *obj);
void fn_1_39D4(OMOBJ *obj);
void fn_1_3ACC(OMOBJ *obj);
void fn_1_3D20(OMOBJ *obj);
void fn_1_3D74(OMOBJ *obj);
/* part 2 */
void fn_1_4170(OMOBJ *obj);
void fn_1_5AF8(OMOBJ *obj);
void fn_1_5D78(void);
void fn_1_5F74(void);
void fn_1_6060(M667_EFFECT *eff, int mode);
void fn_1_6064(M667_EFFECT *eff, int mode);
void fn_1_61A8(M667_EFFECT *eff, int mode);
void fn_1_67D8(M667_EFFECT *eff, int mode);
void fn_1_6844(M667_EFFECT *eff, int mode);
void fn_1_68B0(M667_EFFECT *eff, int mode);
void fn_1_691C(M667_EFFECT *eff, int mode);
void fn_1_6988(OMOBJ *obj);
void fn_1_6BF0(s32 playerNo, s16 coin);
s16 fn_1_6C44(void);
OMOBJ *fn_1_7868(M667_MDLDEF *tbl);
void fn_1_78F8(OMOBJ *obj);
void *fn_1_7C8C(M667_POOL *pool);
void *fn_1_7CC8(M667_POOL *pool, void *data);
void fn_1_7EF0(HuVecF *a, HuVecF *b, float t, HuVecF *out);
float fn_1_7F48(HuVecF *vec);
float fn_1_7FA0(float start, float end, float t);
float fn_1_80AC(HuVecF *a, HuVecF *b);
void fn_1_8254(float *curve, HuVecF *a, HuVecF *b, HuVecF *c);
float fn_1_84E8(float *curve, float t);
s32 fn_1_8544(HuVecF *in, HuVecF *out);
s8 *fn_1_895C(s32 mdlId);
void fn_1_8AE4(s32 mdlId, s8 *buf, float r, float g, float b);
void fn_1_8CBC(HuVecF *pos, s32 seNo);
int fn_1_8E5C(s32 seNo);
M667_MDLDEF *fn_1_8F58(s32 no);

static inline void PlayerSetMotion(MGPLAYER *playerP, u16 motNo, float start, float end, u32 attr)
{
    if (playerP->motNo != motNo) {
        CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[motNo], start, end, attr);
        playerP->motNo = motNo;
    }
}

MGSEQ_PARAM lbl_1_data_0 = {
    60, MGSEQ_TIMER_RIGHT,
    fn_1_1C0, fn_1_1F4, fn_1_1F8, fn_1_254, fn_1_280, fn_1_2F0, fn_1_31C, fn_1_320, fn_1_324
};
s32 lbl_1_data_28[2] = { -1, 0 };
unsigned int lbl_1_data_30[] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x01), DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38), DATANUM(DATA_mariomot, 0x08), DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09), DATANUM(DATA_mariomot, 0x06), DATANUM(DATA_mariomot, 0x20),
    DATANUM(DATA_mariomot, 0x5A), DATANUM(DATA_mariomot, 0x59), DATANUM(DATA_mariomot, 0x14),
    DATANUM(DATA_mariomot, 0x22), 0
};
float lbl_1_data_74[14] = {
    50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 30.0f, 75.0f, 30.0f, 30.0f, 30.0f, 30.0f, 30.0f
};
float lbl_1_data_AC[14] = {
    12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f
};
float lbl_1_data_E4[14] = {
    12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f, 12.0f
};
M667_COMPARAM lbl_1_data_11C[4] = {
    { 30, { { 30, 20, 80, -1 }, { 30, 70, -1, 0 }, { 70, 30, -1, 0 } } },
    { 40, { { 40, 40, 60, -1 }, { 45, 55, -1, 0 }, { 55, 45, -1, 0 } } },
    { 50, { { 50, 60, 40, -1 }, { 60, 40, -1, 0 }, { 40, 60, -1, 0 } } },
    { 60, { { 80, 100, 0, -1 }, { 75, 25, -1, 0 }, { 25, 75, -1, 0 } } },
};
s32 lbl_1_data_1EC[5] = { 8, 4, 1, 2, 0 };
HuVecF lbl_1_data_200[4] = {
    { -600.0f, 100.0f, -300.0f },
    { -600.0f, 100.0f, 300.0f },
    { 600.0f, 100.0f, 300.0f },
    { 600.0f, 100.0f, -300.0f },
};
HuVecF lbl_1_data_230[4][2] = {
    { { -1800.0f, 50.0f, -1300.0f }, { 1800.0f, 50.0f, -1300.0f } },
    { { 1800.0f, 50.0f, -1300.0f }, { -1800.0f, 50.0f, -1300.0f } },
    { { -1400.0f, -400.0f, 400.0f }, { 1200.0f, -400.0f, 400.0f } },
    { { 1200.0f, -400.0f, 400.0f }, { -1400.0f, -400.0f, 400.0f } },
};
s32 lbl_1_data_290[2] = { 600, 540 };
char *lbl_1_data_334[12] = {
    "667kumo-kumo1P", "667kumo-kumo2P", "667kumo-kumo3P", "667kumo-kumo4P",
    "667start-1p01", "667start-3p01", "667start-1p02", "667start-3p02",
    "667-1PEND", "667-2PEND", "667-3PEND", "667-4PEND"
};
/* type (0: object matrix, 1: object position), obj[] index, mdlId[] index */
s8 lbl_1_data_364[12][4] = {
    { 0, 2, 0 }, { 0, 2, 1 }, { 0, 2, 2 }, { 0, 2, 3 },
    { 1, 4, 3 }, { 1, 4, 3 }, { 1, 4, 3 }, { 1, 4, 3 },
    { 1, 5, 2 }, { 1, 6, 0 }, { 1, 6, 0 }, { 1, 6, 0 },
};
HuVecF lbl_1_data_394[4] = {
    { 0.0f, 2.0f, 0.0f },
    { 0.0f, 5.0f, 0.0f },
    { 3.0f, 5.0f, 0.0f },
    { 3.0f, 2.0f, 0.0f },
};
GXColor lbl_1_data_3C4[4] = {
    { 255, 0, 0, 255 },
    { 0, 0, 255, 255 },
    { 255, 255, 0, 255 },
    { 0, 255, 0, 255 },
};
HuVecF lbl_1_data_3D4 = { 0.0f, 2000.0f, 2000.0f };
HuVecF lbl_1_data_3E0 = { -0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_3EC = { 255, 255, 255, 255 };
HuVecF lbl_1_data_3F0 = { 0.0f, 200.0f, 0.0f };
HuVecF lbl_1_data_3FC = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_408 = { 255, 255, 210, 255 };
HuVecF lbl_1_data_40C = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_418 = { 0.0f, 0.0f, -1.0f };
GXColor lbl_1_data_424[2] = { { 255, 255, 255, 0 }, { 242, 234, 255, 0 } };
float lbl_1_data_42C[4] = { 120.0f, 120.0f, 120.0f, 120.0f };
float lbl_1_data_43C[4] = { 20.0f, 20.0f, 20.0f, 100.0f };
MGPLAYER_MODE_FUNC lbl_1_data_44C[MGPLAYER_MODE_MAX] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    fn_1_3E0, fn_1_4A8, fn_1_55C, NULL, NULL, NULL, NULL, NULL
};
M667_EFFDEF lbl_1_data_494[8] = {
    { NULL, fn_1_67D8, sizeof(M667_EFFECT), 15 },
    { NULL, fn_1_6844, sizeof(M667_EFFECT), 15 },
    { NULL, fn_1_68B0, sizeof(M667_EFFECT), 15 },
    { NULL, fn_1_691C, sizeof(M667_EFFECT), 15 },
    { NULL, fn_1_6060, sizeof(M667_EFFECT), 1 },
    { NULL, fn_1_6064, sizeof(M667_EFFECT), 10 },
    { fn_1_5D78, fn_1_61A8, sizeof(M667_EFFECT), 64 },
    { NULL, NULL, 0, 0 },
};

/* .bss is laid out in reverse definition order */
M667_MAIN *lbl_1_bss_2C;
M667_PLAYER *lbl_1_bss_1C[4];
M667_STAGE *lbl_1_bss_18;
M667_LIGHT *lbl_1_bss_14;
M667_CAMERA *lbl_1_bss_10;
M667_EFFMAN *lbl_1_bss_C;
M667_BALLMAN *lbl_1_bss_8;
s32 lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

/* @@PART1@@ */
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

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_0, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgActorColCylReset();
    HuPrcChildCreate(fn_1_19C, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_19C(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    lbl_1_data_28[0] = -1;
    fn_1_768();
    MgSeqModeNext();
}

void fn_1_1F4(s16 mode, s16 frameNo)
{
}

void fn_1_1F8(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_28[0] = HuAudSStreamPlay(0x49);
    }
}

void fn_1_254(s16 mode, s16 frameNo)
{
    if (fn_1_B90()) {
        MgSeqModeNext();
    }
}

void fn_1_280(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 100);
        lbl_1_data_28[0] = -1;
    }
    if (fn_1_BDC()) {
        MgSeqModeNext();
    }
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_C28()) {
        MgSeqModeNext();
    }
}

void fn_1_31C(s16 mode, s16 frameNo)
{
}

void fn_1_320(s16 mode, s16 frameNo)
{
}

void fn_1_324(s16 mode, s16 frameNo)
{
    fn_1_7A4();
}

s32 fn_1_344(u32 max, s32 num, s32 *tbl)
{
    u32 sum;
    s32 i;
    u32 total;

    sum = 0;
    for (i = 0; i < num; i++) {
        sum += frandmod(max);
    }
    total = 0;
    for (i = 0;; i++) {
        total += tbl[i];
        if (total >= sum) {
            return i;
        }
    }
}

#pragma dont_inline reset
void fn_1_3E0(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            MgPlayerComStkOn(player);
            PlayerSetMotion(player, 14, 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrSet(player->omObj->mtnId[14], 1);
            player->timer = 0.0f;
            player->subMode = 1;
            break;
        case 1:
            break;
    }
}

void fn_1_4A8(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            MgPlayerComStkOn(player);
            PlayerSetMotion(player, 15, 0.0f, 4.0f, HU3D_MOTATTR_LOOP);
            player->timer = 0.0f;
            player->subMode = 1;
            break;
        case 1:
            break;
    }
}

#pragma dont_inline on

void fn_1_55C(MGPLAYER *player)
{
    switch (player->subMode) {
        case 0:
            MgPlayerComStkOn(player);
            player->timer = 0.0f;
            player->subMode = 1;
            break;
        case 1:
            break;
    }
}

void fn_1_5C0(M667_MAIN *work)
{
    s32 num[4];
    s32 i;
    s32 team;
    s32 side;

    if (lbl_1_bss_2C != NULL) {
        for (i = 0; i < 4; i++) {
            num[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            team = GwPlayerConf[i].grpNo;
            lbl_1_bss_2C->side[i] = team;
            num[team]++;
        }
        if (!(num[0] == 3 && num[1] == 1) && !(num[0] == 1 && num[1] == 3)) {
            num[0] = 3;
            lbl_1_bss_2C->side[0] = 1;
            lbl_1_bss_2C->side[1] = 0;
            lbl_1_bss_2C->side[2] = 0;
            num[1] = 1;
            lbl_1_bss_2C->side[3] = 0;
        }
        if (num[0] > num[1]) {
            side = 0;
        } else {
            side = 1;
        }
        lbl_1_bss_2C->teamSide = side;
    }
}

int fn_1_730(M667_PLAYER *work)
{
    if (lbl_1_bss_2C == NULL) {
        return;
    }
    return lbl_1_bss_2C->side[work->playerNo];
}

void fn_1_768(void)
{
    lbl_1_bss_2C = fn_1_A0(100, sizeof(M667_MAIN), fn_1_2B68);
}

void fn_1_7A4(void)
{
    if (lbl_1_bss_2C->micOn) {
        HuMCResponseResultGet();
        lbl_1_bss_2C->micOn = 0;
    }
    HuMCClose();
}

void fn_1_7F4(void)
{
    s32 unused = 0;
    HuVecF pos;
    M667_PLAYER *player;
    s32 i;
    HU3D_MODELID mdlId;
    HU3D_MODELID mdlId2;

    if (lbl_1_bss_2C != NULL) {
        fn_1_25E8();
        fn_1_1B98();
        fn_1_5F74();
        fn_1_78F8(lbl_1_bss_2C->obj[4]);
        fn_1_78F8(lbl_1_bss_2C->obj[3]);
        if (lbl_1_bss_2C->listNum == 1) {
            fn_1_78F8(lbl_1_bss_2C->obj[2]);
            lbl_1_bss_2C->obj[5] = fn_1_7868(fn_1_8F58(5));
            mdlId = lbl_1_bss_2C->obj[5]->mdlId[0];
            Hu3DMotionSpeedSet(mdlId, 0.0f);
            Hu3DMotionTimeSet(mdlId, 0.0f);
            mdlId = lbl_1_bss_2C->obj[5]->mdlId[1];
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            mdlId = lbl_1_bss_2C->obj[5]->mdlId[6];
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            fn_1_1C1C(2);
            Hu3DModelShadowMapSet(lbl_1_bss_2C->obj[5]->mdlId[3]);
            player = lbl_1_bss_2C->list[0];
            player->rotY = 0.0f;
            MgActorRotYSet(player->player->actor, player->rotY);
            fn_1_D6C(8, &pos);
            MgActorPosSet(player->player->actor, &pos);
            for (i = 0; i < 3; i++) {
                player = lbl_1_bss_18->player[lbl_1_bss_2C->teamSide][i];
                Hu3DModelAttrSet(player->player->actor->mdlId, HU3D_ATTR_DISPOFF);
            }
            for (i = 0; i < 1; i++) {
                lbl_1_bss_2C->list[i]->modeNext = 10;
            }
        } else {
            lbl_1_bss_2C->obj[6] = fn_1_7868(fn_1_8F58(6));
            mdlId = lbl_1_bss_2C->obj[6]->mdlId[0];
            mdlId = lbl_1_bss_2C->obj[6]->mdlId[2];
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            fn_1_1C1C(3);
            Hu3DModelAttrSet(lbl_1_bss_18->solo->player->actor->mdlId, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 3; i++) {
                player = lbl_1_bss_2C->list[i];
                mdlId = lbl_1_bss_2C->obj[2]->mdlId[player->playerNo];
                fn_1_D6C(i + 9, &pos);
                Hu3DModelPosSetV(mdlId, &pos);
                mdlId2 = player->playerNo;
                fn_1_D6C(mdlId2, &pos);
                MgActorPosSet(player->player->actor, &pos);
                MgActorRotYSet(player->player->actor, 0.0f);
                player->modeNext = 10;
            }
        }
    }
}

BOOL fn_1_B90(void)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    return lbl_1_bss_2C->mode == 3;
}

BOOL fn_1_BDC(void)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    return lbl_1_bss_2C->mode == 4;
}

BOOL fn_1_C28(void)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    return lbl_1_bss_2C->mode == 5;
}

BOOL fn_1_C74(M667_PLAYER *work)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    if (lbl_1_bss_2C->listNum < 3) {
        lbl_1_bss_2C->list[lbl_1_bss_2C->listNum] = work;
        lbl_1_bss_2C->listNum++;
        return TRUE;
    }
    return FALSE;
}

void fn_1_CFC(int mode)
{
    if (lbl_1_bss_2C != NULL && lbl_1_bss_2C->mode != mode) {
        lbl_1_bss_2C->mode = mode;
        lbl_1_bss_2C->time = 0;
        lbl_1_bss_2C->subMode = 0;
    }
}

void fn_1_D6C(int no, HuVecF *pos)
{
    HSF_OBJECT *hsfObj = NULL;
    Mtx mtx;
    s32 type;
    s32 mdlId;

    if (lbl_1_bss_18 != NULL) {
        (void)lbl_1_data_364[no];
        type = lbl_1_data_364[no][0];
        mdlId = lbl_1_bss_2C->obj[lbl_1_data_364[no][1]]->mdlId[lbl_1_data_364[no][2]];
        switch (type) {
            case 0:
                Hu3DModelObjMtxGet(mdlId, lbl_1_data_334[no], mtx);
                Hu3DMtxTransGet(mtx, pos);
                break;
            case 1:
                hsfObj = Hu3DModelObjPtrGet(mdlId, lbl_1_data_334[no]);
                if (hsfObj) {
                    pos->x = hsfObj->mesh.base.pos.x;
                    pos->y = hsfObj->mesh.base.pos.y;
                    pos->z = hsfObj->mesh.base.pos.z;
                }
                break;
        }
    }
}

BOOL fn_1_EC0(HuVecF *pos)
{
    s32 minX = -400;
    s32 maxX = 400;
    s32 minY = -800;
    s32 maxY = 800;

    if (pos->x < minX) {
        return FALSE;
    }
    if (pos->x > maxX) {
        return FALSE;
    }
    if (pos->y < minY) {
        return FALSE;
    }
    if (pos->x > maxY) {
        return FALSE;
    }
    if (pos->y > 0.0f) {
        return FALSE;
    }
    return TRUE;
}

void fn_1_1000(M667_PLAYER *work)
{
    s32 unused = 0;
    HuVecF pos;
    s32 playerNo;
    s32 side;
    s32 slot;

    if (lbl_1_bss_18 != NULL) {
        playerNo = work->playerNo;
        side = work->side;
        slot = lbl_1_bss_18->num[side];
        lbl_1_bss_18->player[side][slot] = work;
        if (lbl_1_bss_2C->teamSide == side) {
            fn_1_D6C(playerNo, &pos);
            pos.y -= lbl_1_data_74[work->charNo];
            MgActorPosSet(work->player->actor, &pos);
            work->rotYStart = work->rotY = work->rotYEnd = 0.0f;
            MgActorRotYSet(work->player->actor, work->rotY);
            work->cloudNo = work->playerNo;
            fn_1_1554(work->cloudNo);
            fn_1_16B8(work->cloudNo, &lbl_1_data_3C4[work->playerNo]);
            fn_1_1810(work->cloudNo, lbl_1_data_394[work->playerNo].x, lbl_1_data_394[work->playerNo].y);
        } else {
            fn_1_D6C(work->playerNo / 2 + 4, &pos);
            MgActorPosSet(work->player->actor, &pos);
            if (playerNo <= 1) {
                work->unk7C = 1;
                work->unk7E = 7;
            } else {
                work->unk7C = 2;
                work->unk7E = 7;
            }
            lbl_1_bss_18->solo = work;
            work->cloudNo = -1;
        }
        work->slot = slot;
        lbl_1_bss_18->num[side]++;
    }
}

void fn_1_1238(M667_STAGE *work, HU3D_MODELID mdlId)
{
    work->colMdlId[work->colMdlNum] = mdlId;
    work->colMdlNum++;
}

void fn_1_1258(int no)
{
    M667_RAIL *rail;

    if (lbl_1_bss_18 != NULL) {
        rail = &lbl_1_bss_18->rail[no];
        rail->mdlId = lbl_1_bss_2C->obj[4]->mdlId[no + 5];
        rail->time = 0;
        rail->no = no;
        rail->maxTime = lbl_1_data_290[no];
        Hu3DMotionSet(rail->mdlId, lbl_1_bss_2C->obj[4]->mtnId[2]);
        Hu3DModelAttrSet(rail->mdlId, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_1338(int no)
{
    M667_RAIL *rail;
    s16 idx;
    HuVecF pos;
    HuVecF dir;
    float angle;
    float t;

    if (lbl_1_bss_18 != NULL) {
        rail = &lbl_1_bss_18->rail[no];
        idx = rail->no + no * 2;
        if (rail->time == 0) {
            PSVECSubtract(&lbl_1_data_230[idx][0], &lbl_1_data_230[idx][1], &dir);
            angle = fn_1_7F48(&dir);
            Hu3DModelRotSet(rail->mdlId, 0.0f, 180.0f + angle, 0.0f);
        }
        rail->time++;
        t = (float)rail->time / rail->maxTime;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        fn_1_7EF0(&lbl_1_data_230[idx][0], &lbl_1_data_230[idx][1], t, &pos);
        Hu3DModelPosSetV(rail->mdlId, &pos);
        if (t >= 1.0f) {
            rail->no = (rail->no + 1) % 2;
            rail->time = 0;
        }
    }
}

void fn_1_1554(int no)
{
    M667_CLOUD *cloud;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        cloud->on = TRUE;
        cloud->mdlId = lbl_1_bss_2C->obj[3]->mdlId[no + 16];
        Hu3DMotionSet(cloud->mdlId, lbl_1_bss_2C->obj[3]->mtnId[4]);
        Hu3DModelAttrReset(cloud->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(cloud->mdlId, HU3D_MOTATTR_LOOP);
        cloud->colorBuf = fn_1_895C(cloud->mdlId);
    }
}

void fn_1_1628(int no)
{
    M667_CLOUD *cloud = NULL;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        if (cloud->on) {
            Hu3DModelAttrSet(cloud->mdlId, HU3D_ATTR_DISPOFF);
            HuMemDirectFree(cloud->colorBuf);
            cloud->colorBuf = NULL;
            cloud->on = FALSE;
        }
    }
}

void fn_1_16B8(int no, GXColor *color)
{
    M667_CLOUD *cloud;
    float r;
    float g;
    float b;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        if (cloud->on) {
            r = color->r / 255.0f;
            g = color->g / 255.0f;
            b = color->b / 255.0f;
            fn_1_8AE4(cloud->mdlId, cloud->colorBuf, r, g, b);
        }
    }
}

void fn_1_1810(int no, int x, int z)
{
    M667_CLOUD *cloud;
    HuVecF pos;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        if (cloud->on) {
            cloud->x = x;
            cloud->z = z;
            pos.x = -300.0f + cloud->x * 200;
            pos.y = 2.0f;
            pos.z = -700.0f + cloud->z * 200;
            Hu3DModelPosSetV(cloud->mdlId, &pos);
        }
    }
}

M667_CLOUD *fn_1_1934(int no)
{
    if (lbl_1_bss_18 == NULL) {
        return;
    }
    return &lbl_1_bss_18->cloud[no];
}

void fn_1_1968(int no, int dx, int dz)
{
    M667_CLOUD *cloud;
    s32 x;
    s32 z;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        if (cloud->on) {
            x = cloud->x + dx;
            z = cloud->z + dz;
            if (x < 0) {
                x = 0;
            }
            if (x >= 4) {
                x = 3;
            }
            if (z < 0) {
                z = 0;
            }
            if (z >= 8) {
                z = 7;
            }
            if (!fn_1_1AD4(no, x, z)) {
                fn_1_1810(no, x, z);
            }
        }
    }
}

void fn_1_1A5C(int no, HuVecF *pos)
{
    M667_CLOUD *cloud;

    if (lbl_1_bss_18 != NULL) {
        cloud = &lbl_1_bss_18->cloud[no];
        if (cloud->on) {
            Hu3DModelPosGet(cloud->mdlId, pos);
        }
    }
}

BOOL fn_1_1AD4(int no, int x, int z)
{
    M667_CLOUD *cloud;
    M667_CLOUD *other;
    s32 i;

    if (lbl_1_bss_18 == NULL) {
        return;
    }
    cloud = &lbl_1_bss_18->cloud[no];
    if (!cloud->on) {
        return;
    }
    for (i = 0; i < 4; i++) {
        other = &lbl_1_bss_18->cloud[i];
        if (cloud != other && other->on && other->x == x && other->z == z) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_1B98(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_1628(i);
    }
}

void fn_1_1BD8(int mode)
{
    if (lbl_1_bss_10 != NULL) {
        lbl_1_bss_10->time = 0;
        lbl_1_bss_10->mode = mode;
    }
}

void fn_1_1C1C(int motNo)
{
    if (lbl_1_bss_10 != NULL && lbl_1_bss_10->motNo != motNo) {
        if (lbl_1_bss_10->motNo >= 0) {
            Hu3DCameraMotionOff(lbl_1_bss_2C->obj[0]->mdlId[lbl_1_bss_10->motNo]);
        }
        Hu3DCameraMotionStart(lbl_1_bss_2C->obj[0]->mdlId[motNo], 1);
        lbl_1_bss_10->motNo = motNo;
        lbl_1_bss_10->time = 0;
        lbl_1_bss_10->mode = 1;
    }
}

BOOL fn_1_1D18(void)
{
    if (lbl_1_bss_10 == NULL) {
        return TRUE;
    }
    if (lbl_1_bss_10->motNo < 0) {
        return TRUE;
    }
    if (Hu3DMotionEndCheck(lbl_1_bss_2C->obj[0]->mdlId[lbl_1_bss_10->motNo])) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_1DB8(MGACTOR *actor, int param)
{
    M667_PLAYER *work = (M667_PLAYER *)param;

    work->flags |= 2;
}

void fn_1_1DE0(M667_PLAYER *work, int motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_1E5C(M667_PLAYER *work, int mode)
{
    if (work->mode != mode) {
        work->timer = 0;
        work->unk8 = 0;
        work->mode = work->modeNext = mode;
    }
}

void fn_1_1E8C(M667_PLAYER *work)
{
    work->timer = 0;
    work->mode = work->modeNext;
}

void fn_1_1EA0(M667_PLAYER *work, float rotYEnd)
{
    work->rotYStart = work->rotY;
    work->rotYEnd = rotYEnd;
    work->rotTime = 0;
}

BOOL fn_1_1EB8(M667_PLAYER *work, s16 maxTime)
{
    float t;

    work->rotTime++;
    t = (float)work->rotTime / maxTime;
    if (t > 1.0f) {
        t = 1.0f;
    }
    work->rotY = fn_1_7FA0(work->rotYStart, work->rotYEnd, t);
    MgActorRotYSet(work->player->actor, work->rotY);
    return t >= 1.0f;
}

void fn_1_1FB4(HUMC_RESPONSE *resp)
{
    if (resp->result != HUMC_RESPONSE_READY || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        return;
    }
    lbl_1_bss_2C->word = 0;
    switch (resp->itemP[0]) {
        case 0:
            lbl_1_bss_2C->word = 8;
            break;
        case 1:
            lbl_1_bss_2C->word = 4;
            break;
        case 2:
            lbl_1_bss_2C->word = 2;
            break;
        case 3:
            lbl_1_bss_2C->word = 1;
            break;
        default:
            lbl_1_bss_2C->word = 0;
            break;
    }
}

M667_EFFECT *fn_1_2098(int type, HuVecF *pos)
{
    M667_EFFECT *eff;
    M667_EFFLIST *effList;
    M667_POOL *pool;

    if (lbl_1_bss_C == NULL) {
        return NULL;
    }
    effList = &lbl_1_bss_C->list[type];
    pool = effList->pool;
    for (eff = fn_1_7C8C(pool); eff; eff = fn_1_7CC8(pool, eff)) {
        if (!(eff->flags & 1)) {
            eff->flags |= 1;
            eff->time = 0;
            eff->unk8 = 0;
            if (pos != NULL) {
                eff->pos = *pos;
            }
            effList->func(eff, 2);
            return eff;
        }
    }
    return NULL;
}

void fn_1_21B8(M667_EFFECT *eff)
{
    eff->flags |= 2;
}

void fn_1_21CC(s16 no, int mode)
{
    M667_BALL *ball = fn_1_2230(no);

    if (ball && ball->mode != mode) {
        ball->time = 0;
        ball->mode = mode;
    }
}

M667_BALL *fn_1_2230(s16 no)
{
    if (lbl_1_bss_8 == NULL) {
        return NULL;
    }
    return &lbl_1_bss_8->ball[no];
}

s16 fn_1_2270(int side)
{
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    M667_BALLMAN *work;
    s16 i;
    M667_BALL *ball;

    work = lbl_1_bss_8;
    for (i = 0; i < 12; i++) {
        ball = &work->ball[i];
        if (ball->mode == 0 && ball->side == side) {
            ball->mode = 1;
            Hu3DModelPosSetV(ball->mdlId, &pos);
            return i;
        }
    }
    return -1;
}

void fn_1_2338(s16 no, HuVecF *from, HuVecF *to, float height)
{
    M667_BALL *ball;
    HuVecF mid;
    HuVecF ofs;
    HuVecF dir;
    HuVecF start;
    HuVecF end;
    float dist;
    float y;
    float len;

    ball = fn_1_2230(no);
    if (ball) {
        ball->x = (to->x - -300.0f) / 200.0f;
        ball->z = (to->z - -700.0f) / 200.0f;
        dist = fn_1_80AC(from, to);
        start = *from;
        end = *to;
        end.y = start.y;
        PSVECSubtract(&end, &start, &ofs);
        len = PSVECMag(&ofs);
        y = from->y + height;
        fn_1_8544(&ofs, &dir);
        mid.x = from->x + dir.x * dist;
        mid.y = y;
        mid.z = from->z + dir.z * dist;
        fn_1_8254(ball->curve, from, &mid, to);
        ball->start = *from;
        ball->t = 0.0f;
        ball->speed = len / 105.0f;
        PSVECSubtract(to, from, &ball->dir);
        ball->dir.y = 0.0f;
        fn_1_8544(&ball->dir, &ball->dir);
        ball->actor->pos = *from;
        ball->actor->vel.x = 0.0f;
        ball->actor->vel.y = 0.0f;
        ball->actor->vel.z = 0.0f;
        ball->actor->velWorld.x = 0.0f;
        ball->actor->velWorld.y = 0.0f;
        ball->actor->velWorld.z = 0.0f;
        ball->mode = 2;
    }
}

void fn_1_25E8(void)
{
    s32 i;
    M667_BALL *ball;

    for (i = 0; i < 12; i++) {
        ball = fn_1_2230(i);
        if (ball) {
            MgActorKill(ball->actor);
        }
    }
}

void fn_1_2644(s16 no)
{
    M667_BALL *ball;
    HuVecF pos;
    float h;
    float t;
    float scale;

    ball = fn_1_2230(no);
    if (ball) {
        switch (ball->mode) {
            case 0:
            case 1:
                break;
            case 2:
                ball->time++;
                h = fn_1_84E8(ball->curve, ball->t);
                pos.x = ball->start.x + ball->dir.x * ball->t;
                pos.y = ball->start.y - h;
                pos.z = ball->start.z + ball->dir.z * ball->t;
                MgActorPosSet(ball->actor, &pos);
                if (pos.y < 18.0f) {
                    fn_1_2098(ball->side, &pos);
                    pos.y = 0.0f;
                    fn_1_2098(5, &pos);
                    fn_1_21CC(no, 3);
                    fn_1_8CBC(&pos, 0x88A);
                } else {
                    ball->t += ball->speed;
                }
                break;
            case 3:
                fn_1_2878(no);
                break;
            case 4:
                ball->time++;
                t = ball->time / 60.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                scale = 1.0f - t;
                Hu3DModelScaleSet(ball->mdlId, scale, scale, scale);
                if (t >= 1.0f) {
                    Hu3DModelAttrSet(ball->mdlId, HU3D_ATTR_DISPOFF);
                    ball->mode = 0;
                }
                break;
        }
    }
}

void fn_1_2878(s16 no)
{
    M667_BALL *ball = fn_1_2230(no);

    fn_1_21CC(no, 0);
    MgActorColAttrSet(ball->actor, 4);
    Hu3DModelAttrSet(ball->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_28D8(MGACTOR *actor)
{
    M667_BALL *ball;
    s16 no;
    M667_EFFECT *eff;
    HuVecF pos;

    no = actor->type & 0xFF;
    ball = fn_1_2230(no);
    MgActorPosGet(ball->actor, &pos);
    eff = fn_1_2098(no / 3, &pos);
    eff = fn_1_2098(5, &pos);
    MgActorColAttrSet(ball->actor, 0x40000010);
    MgActorColAttrReset(ball->actor, 1);
    fn_1_21CC(no, 3);
}

int fn_1_2998(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    M667_PLAYER *player;
    M667_BALL *ball;
    s16 no;
    s16 playerNo;
    HuVecF start;
    HuVecF playerPos;
    HuVecF up;
    HuVecF pos;

    if (a->type == b->type) {
        return FALSE;
    }
    if (((a->paramB >> 8) & 0xFF) == ((b->paramB >> 8) & 0xFF)) {
        return FALSE;
    }
    if (a->type == 5) {
        no = a->paramB & 0xFF;
        ball = fn_1_2230(no);
        fn_1_21CC(no, 3);
        playerNo = b->paramB & 0xFF;
        player = lbl_1_bss_1C[playerNo];
        MgActorColAttrSet(player->player->actor, 0x40000010);
        MgActorColAttrReset(player->player->actor, 1);
        MgActorColAttrSet(ball->actor, 0x40000010);
        MgActorColAttrReset(ball->actor, 1);
        player->player->actor->gravity = 0.0f;
        start = ball->start;
        MgActorPosGet(player->player->actor, &playerPos);
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        fn_1_8544(&up, &player->dir);
        fn_1_1E5C(player, 8);
        omVibrate(player->playerNo, 20, 20, 0);
        MgActorPosGet(ball->actor, &pos);
        fn_1_2098(ball->side, &pos);
        fn_1_8CBC(&pos, 0x88A);
        CharFXPlay(player->player->charNo, 0x240);
    }
    return TRUE;
}

void fn_1_2B68(OMOBJ *obj)
{
    M667_MAIN *work;
    s32 i;

    work = obj->data;
    fn_1_5C0(work);
    frandom(OSGetTick());
    HuMCInit(0);
    lbl_1_bss_2C->ctxId = HuMCContextCreate("/mic/ctx/m667_words");
    work->obj[0] = fn_1_7868(fn_1_8F58(0));
    work->obj[4] = fn_1_7868(fn_1_8F58(4));
    work->obj[3] = fn_1_7868(fn_1_8F58(3));
    work->obj[1] = fn_1_7868(fn_1_8F58(1));
    work->obj[2] = fn_1_7868(fn_1_8F58(2));
    lbl_1_bss_10 = fn_1_A0(10, sizeof(M667_CAMERA), fn_1_38E4);
    lbl_1_bss_14 = fn_1_A0(10, sizeof(M667_LIGHT), fn_1_378C);
    lbl_1_bss_18 = fn_1_A0(10, sizeof(M667_STAGE), fn_1_3ACC);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1C[i] = fn_1_A0(20, sizeof(M667_PLAYER), fn_1_3D74);
        lbl_1_bss_1C[i]->playerNo = i;
    }
    lbl_1_bss_C = fn_1_A0(30, sizeof(M667_EFFMAN), fn_1_5AF8);
    lbl_1_bss_8 = fn_1_A0(30, sizeof(M667_BALLMAN), fn_1_6988);
    work->mode = 1;
    fn_1_140(obj, fn_1_2D3C);
}

void fn_1_2D3C(OMOBJ *obj)
{
    M667_MAIN *work = obj->data;

    switch (work->mode) {
        case 1:
            fn_1_2DCC(obj);
            break;
        case 2:
            fn_1_30C4(obj);
            break;
        case 3:
            fn_1_3300(obj);
            break;
        case 4:
            fn_1_34EC(obj);
            break;
        case 0:
            break;
    }
}

void fn_1_2DCC(OMOBJ *obj)
{
    M667_MAIN *work;
    s32 i;
    s32 mdlId;

    work = obj->data;
    if (MgSeqModeGet() == 2) {
        work->seTime++;
        switch (lbl_1_bss_2C->seMode) {
            case 0:
                lbl_1_bss_2C->seNo = fn_1_8E5C(0x88B);
                work->seMode = 1;
                break;
            case 1:
                if (work->seTime >= 210) {
                    HuAudFXFadeOut(work->seNo, 500);
                    work->seMode = 2;
                }
                break;
        }
    }
    switch (work->subMode) {
        case 0:
            fn_1_1C1C(0);
            work->subMode++;
            break;
        case 1:
            if (!fn_1_1D18()) {
                break;
            }
            mdlId = lbl_1_bss_2C->obj[4]->mdlId[3];
            Hu3DMotionTimeSet(mdlId, 0.0f);
            Hu3DMotionSpeedSet(mdlId, 1.0f);
            fn_1_8E5C(0x886);
            for (i = 0; i < 4; i++) {
                fn_1_1E5C(lbl_1_bss_1C[i], 1);
            }
            work->subMode++;
        case 2:
            for (i = 0; i < 4; i++) {
                if (!(lbl_1_bss_1C[i]->flags & 4)) {
                    return;
                }
            }
            fn_1_1C1C(1);
            work->subMode++;
        case 3:
            if (MgSeqModeGet() == 5) {
                if (lbl_1_bss_18->solo->comF == 0) {
                    HuMCListenerCreate(lbl_1_bss_2C->ctxId, fn_1_1FB4, lbl_1_bss_18->solo->player->padNo);
                    HuMCSelWinCreate(HUMC_SEL_POS_LEFT, HUMC_SEL_POS_TOP);
                    HuMCSelWinItemSet(0x45000D, 4, lbl_1_bss_18->solo->player->padNo);
                    lbl_1_bss_2C->micOn = 1;
                }
                for (i = 0; i < 4; i++) {
                    fn_1_1E5C(lbl_1_bss_1C[i], 2);
                }
                work->seNo = 0;
                work->seMode = 0;
                work->seTime = 0;
                work->mode = 2;
            }
            break;
    }
}

void fn_1_30C4(OMOBJ *obj)
{
    M667_MAIN *work;
    s32 i;

    work = obj->data;
    if (lbl_1_bss_18->solo->mode == 3 && lbl_1_bss_18->solo->unk7E < 0) {
        lbl_1_bss_2C->result = 4;
    } else if (lbl_1_bss_18->solo->mode == 8) {
        lbl_1_bss_2C->result = 1;
    } else if (lbl_1_bss_18->solo->mode == 9) {
        lbl_1_bss_2C->result = 2;
    } else if (MgSeqModeGet() == 6) {
        lbl_1_bss_2C->result = 3;
    }
    if (lbl_1_bss_2C->result != 0) {
        if (lbl_1_bss_2C->result == 4) {
            fn_1_C74(lbl_1_bss_18->solo);
        } else {
            for (i = 0; i < 3; i++) {
                fn_1_C74(lbl_1_bss_18->player[lbl_1_bss_2C->teamSide][i]);
            }
        }
        fn_1_CFC(3);
    }
    if (work->mode == 3) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_1C[i]->mode != 8 && lbl_1_bss_1C[i]->mode != 9) {
                fn_1_1E5C(lbl_1_bss_1C[i], 7);
            }
        }
    }
}

void fn_1_3300(OMOBJ *obj)
{
    M667_MAIN *work = obj->data;
    s32 unused = 0;
    s32 charNo[3];
    s32 i;

    MgSeqModeChangeOff();
    switch (work->subMode) {
        case 0:
            if (lbl_1_bss_2C->micOn) {
                HuMCListenerKill();
            }
            work->time = lbl_1_data_42C[lbl_1_bss_2C->result - 1];
            work->subMode++;
            break;
        case 1:
            work->time--;
            if (work->time > 0) {
                break;
            }
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            work->time = 60;
            for (i = 0; i < 3; i++) {
                if (lbl_1_bss_2C->list[i]) {
                    fn_1_6BF0(lbl_1_bss_2C->list[i]->playerNo, 10);
                    charNo[i] = lbl_1_bss_2C->list[i]->charNo;
                } else {
                    charNo[i] = -1;
                }
            }
            MgSeqWinnerSet(charNo[0], charNo[1], charNo[2], -1);
            work->subMode++;
            break;
        case 2:
            work->time--;
            if (work->time > 0) {
                break;
            }
            MgSeqModeChangeOn();
            fn_1_CFC(4);
            break;
    }
}

void fn_1_34EC(OMOBJ *obj)
{
    M667_MAIN *work = obj->data;
    s32 unused = 0;
    s32 i;
    HU3D_MODELID mdlId;

    if (lbl_1_bss_2C->obj[5]) {
        work->seTime++;
        switch (lbl_1_bss_2C->seMode) {
            case 0:
                lbl_1_bss_2C->seNo = fn_1_8E5C(0x88B);
                work->seMode = 1;
                break;
            case 1:
                if (work->seTime >= 170) {
                    HuAudFXFadeOut(work->seNo, 500);
                    work->seMode = 2;
                }
                break;
        }
    }
    MgSeqModeChangeOff();
    switch (work->subMode) {
        case 0:
            fn_1_7F4();
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
            work->time = 60;
            work->subMode++;
            break;
        case 1:
            work->time--;
            if (work->time > 0) {
                break;
            }
            if (lbl_1_bss_2C->obj[5]) {
                mdlId = lbl_1_bss_2C->obj[5]->mdlId[0];
                Hu3DMotionTimeSet(mdlId, 0.0f);
                Hu3DMotionSpeedSet(mdlId, 1.0f);
            } else {
                mdlId = lbl_1_bss_2C->obj[6]->mdlId[0];
            }
            work->time = lbl_1_data_43C[lbl_1_bss_2C->result - 1];
            work->subMode++;
            break;
        case 2:
            if (lbl_1_bss_2C->listNum > 1) {
                work->time--;
                if (work->time > 0) {
                    break;
                }
            } else if (lbl_1_bss_10->mode != 0) {
                break;
            }
            for (i = 0; i < lbl_1_bss_2C->listNum; i++) {
                fn_1_1E8C(lbl_1_bss_2C->list[i]);
            }
            MgSeqModeChangeOn();
            fn_1_CFC(5);
            break;
    }
}

void fn_1_378C(OMOBJ *obj)
{
    M667_LIGHT *work = obj->data;

    work->lightId = Hu3DGLightCreateV(&lbl_1_data_3D4, &lbl_1_data_3E0, &lbl_1_data_3EC);
    Hu3DGLightInfinitytSet(work->lightId);
    {
        HuVecF pos = { 100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(15.0f, 10.0f, 10000.0f, 1);
        Hu3DShadowMultiColSet(16, 16, 16, 1);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 1);
        Hu3DShadowMultiTPLvlSet(0.3f, 1);
    }
    work->mode = 0;
    fn_1_140(obj, fn_1_38D0);
}

void fn_1_38D0(OMOBJ *obj)
{
    M667_LIGHT *work;

    work = obj->data;
}

void fn_1_38E4(OMOBJ *obj)
{
    M667_CAMERA *work = obj->data;
    s16 camBit = 1;

    Hu3DCameraCreate(camBit);
    Hu3DCameraPerspectiveSet(camBit, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(camBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->motNo = -1;
    work->time = 0;
    fn_1_140(obj, fn_1_39D4);
}

void fn_1_39D4(OMOBJ *obj)
{
    M667_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    switch (work->mode) {
        case 0:
            break;
        case 1:
            if (work->motNo < 0) {
                work->motNo = -1;
                work->mode = 0;
                break;
            }
            Hu3DCameraPosGet(1, &pos, &up, &target);
            work->target = target;
            work->pos = pos;
            Hu3DCameraPosSetV(1, &pos, &up, &target);
            if (Hu3DMotionEndCheck(lbl_1_bss_2C->obj[0]->mdlId[work->motNo])) {
                work->mode = 0;
            }
            break;
    }
}

void fn_1_3ACC(OMOBJ *obj)
{
    M667_STAGE *work = obj->data;
    s32 unused = 0;
    COL_ATTRPARAM attrParam;
    MGACTOR_PARAM param = { 0 };
    s32 i;
    s32 mdlId;

    fn_1_1238(work, lbl_1_bss_2C->obj[1]->mdlId[0]);
    MgActorColMapInit(work->colMdlId, lbl_1_bss_18->colMdlNum, 40);
    for (i = 0; i < 4; i++) {
        mdlId = lbl_1_bss_2C->obj[2]->mdlId[i];
        if (lbl_1_bss_2C->side[i] == lbl_1_bss_2C->teamSide) {
            Hu3DModelPosSetV(mdlId, &lbl_1_data_200[i]);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        } else {
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    mdlId = lbl_1_bss_2C->obj[4]->mdlId[0];
    Hu3DModelShadowMapSet(mdlId);
    mdlId = lbl_1_bss_2C->obj[4]->mdlId[1];
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    mdlId = lbl_1_bss_2C->obj[4]->mdlId[3];
    Hu3DMotionTimeSet(mdlId, 0.0f);
    Hu3DMotionSpeedSet(mdlId, 0.0f);
    Hu3DModelShadowMapSet(mdlId);
    if (fn_1_6C44() == 0) {
        fn_1_1258(0);
        fn_1_1258(1);
    }
    MgActorColAttrParamGet(&attrParam, 1);
    attrParam.yDeviate = 0.0f;
    MgActorColAttrParamSet(&attrParam, 1);
    fn_1_140(obj, fn_1_3D20);
}

void fn_1_3D20(OMOBJ *obj)
{
    if (fn_1_6C44() == 0 && lbl_1_bss_2C->mode < 4) {
        fn_1_1338(0);
        fn_1_1338(1);
    }
}

void fn_1_3D74(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    MGACTOR_PARAM param = { 0 };
    HuVecF pos;
    s32 camBit;
    s32 side;
    s32 actFlag;
    s16 time;
    s16 step;

    side = fn_1_730(work);
    camBit = 1;
    actFlag = 0x20;
    work->flags |= 2;
    work->oldFlags |= 2;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = (side << 8) | work->playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = (int)work;
    param.narrowHook = NULL;
    param.correctHook = fn_1_1DB8;
    work->player = MgPlayerCreate(work->playerNo, &param, 2, camBit, actFlag, lbl_1_data_30);
    work->timer = 0;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->side = side;
    work->comDif = GwPlayerConf[work->playerNo].comDif;
    work->mode = 0;
    work->unk14 = 0;
    work->comF = GwPlayerConf[work->playerNo].type;
    work->comDif = GwPlayerConf[work->playerNo].comDif;
    work->unk8E = 0;
    MgPlayerComStkOn(work->player);
    MgPlayerModeFuncSet(work->player, lbl_1_data_44C);
    MgActorColMaskSet(work->player->actor, 1);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    fn_1_1000(work);
    if (lbl_1_bss_2C->teamSide == work->side) {
        work->player->actor->gravity = 0.0f;
    } else {
        work->player->actor->gravity = 0.0f;
    }
    pos = work->pos;
    pos.x += lbl_1_data_40C.x;
    pos.y += lbl_1_data_40C.y;
    pos.z += lbl_1_data_40C.z;
    Hu3DLLightCreateV(work->player->actor->mdlId, &pos, &lbl_1_data_418, lbl_1_data_424);
    if (work->comF) {
        work->comParam = &lbl_1_data_11C[work->comDif];
        if (lbl_1_bss_2C->teamSide == work->side) {
            time = 1800 / (work->comParam->rate + 1);
            step = time / 4;
            work->unk8E = step + step * lbl_1_bss_2C->comNum;
            work->unk90 = time;
            work->unk92 = step;
            work->unk94 = frandmod(5) + 5;
            work->unk96 = work->unk92 * frandmod(4);
            lbl_1_bss_2C->comNum++;
        } else {
            work->unk90 = 0;
            work->unk92 = 0;
        }
    }
    work->timer = 0;
    fn_1_140(obj, fn_1_4170);
}

/* @@PART2@@ */
/* Part 2's types and declarations (fn_1_4170 on). */
typedef struct M667Trail_s {
    HuVecF pos;
    GXColor color;
} M667_TRAIL;

typedef struct M667EffUnused_s {
    u32 unk0[20];
} M667_EFFUNUSED;

typedef struct M667ParParam_s {
    u32 attr;
    GXColor colorEnd;
    GXColor colorStart;
    HuVecF vel;
    HuVecF velMul;
    float gravity;
    float unk28;
    float scaleSpeed;
    float alphaSpeed;
    float colorT;
} M667_PARPARAM;

typedef struct M667ParDef_s {
    u32 attr;
    s32 dataNum;
    s32 maxCnt;
    s32 blendMode;
    s32 mdlId;
    ANIMDATA *anim;
    u32 unk18;
} M667_PARDEF;

typedef struct M667AnimDef_s {
    s32 dataNum;
    ANIMDATA *anim;
} M667_ANIMDEF;

typedef struct M667Key_s {
    s32 time;
    float *value;
} M667_KEY;

typedef struct M667KeyTrack_s {
    s16 type;
    s16 num;
    u32 unk4;
    M667_KEY *key;
} M667_KEYTRACK;

typedef struct M667TimeObj_s {
    u32 unk0;
    s16 time;
} M667_TIMEOBJ;

int abs(int x);

void fn_1_42CC(OMOBJ *obj);
void fn_1_47A8(OMOBJ *obj);
void fn_1_481C(OMOBJ *obj);
void fn_1_4990(OMOBJ *obj);
void fn_1_4C44(OMOBJ *obj);
void fn_1_4E6C(OMOBJ *obj);
void fn_1_5110(OMOBJ *obj);
void fn_1_51DC(OMOBJ *obj);
void fn_1_5330(OMOBJ *obj);
void fn_1_5458(OMOBJ *obj);
void fn_1_54E4(OMOBJ *obj);
void fn_1_551C(OMOBJ *obj);
void fn_1_5580(OMOBJ *obj);
void fn_1_5898(OMOBJ *obj);
void fn_1_5C6C(OMOBJ *obj);
void fn_1_5E64(HU3D_MODEL *model, Mtx *mtx);
void fn_1_66AC(M667_EFFECT *eff, int mode);
void fn_1_6B84(OMOBJ *obj);
void fn_1_6C88(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
M667_POOL *fn_1_7B10(u8 *buf, s32 size, s32 itemSize);
void *fn_1_7BA8(M667_POOL *pool);
float fn_1_7EE0(float a, float b, float t);
void fn_1_8C30(s32 mdlId, char *objName, s32 dstMdlId);
s16 fn_1_8FC4(void);

void fn_1_4170(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    MGACTOR *actor = work->player->actor;
    M667_BALL *ball;
    HuVecF pos;

    if ((work->flags & 8) && work->ballNo >= 0) {
        ball = fn_1_2230(work->ballNo);
        fn_1_8C30(work->player->actor->mdlId, work->hookName, ball->mdlId);
        Hu3DModelPosGet(ball->mdlId, &pos);
        MgActorPosSet(ball->actor, &pos);
    }
    switch (work->mode) {
        case 1:
            fn_1_42CC(obj);
            break;
        case 2:
            fn_1_47A8(obj);
            break;
        case 4:
            fn_1_481C(obj);
            break;
        case 3:
            fn_1_4990(obj);
            break;
        case 5:
            fn_1_4C44(obj);
            break;
        case 6:
            fn_1_4E6C(obj);
            break;
        case 7:
            fn_1_5110(obj);
            break;
        case 8:
            fn_1_51DC(obj);
            break;
        case 9:
            fn_1_5330(obj);
            break;
        case 10:
            fn_1_5458(obj);
            break;
    }
    if (work->flags & 1) {
        work->flags &= ~2;
    }
}

void fn_1_42CC(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF dir;
    HuVecF pos0;
    HuVecF pos1;
    HuVecF dir2;
    float rotY;
    BOOL done;

    if (work->flags & 4) {
        return;
    }
    if (work->cloudNo < 0) {
        switch (work->unk8) {
            case 0:
                MgPlayerModeSet(work->player, 12);
                MgActorColAttrSet(work->player->actor, 0x10);
                fn_1_D6C(work->playerNo / 2 + 4, &work->posStart);
                fn_1_D6C(work->playerNo / 2 + 6, &work->posEnd);
                work->player->actor->gravity = 0.0f;
                work->posEnd.y = 0.0f;
                MgActorPosSet(work->player->actor, &work->posStart);
                work->rotY = 180.0f;
                MgActorRotYSet(work->player->actor, work->rotY);
                fn_1_1DE0(work, 2, 4.0f, 0x40000001);
                work->unk8++;
                break;
            case 1:
                MgActorPosGet(work->player->actor, &pos);
                VECSubtract(&work->posEnd, &pos, &dir);
                if (VECMag(&dir) > 10.0f) {
                    fn_1_8544(&dir, &dir);
                    pos.x += 10.0f * dir.x;
                    pos.y += 10.0f * dir.y;
                    pos.z += 10.0f * dir.z;
                    MgActorPosSet(work->player->actor, &pos);
                } else {
                    MgActorPosSet(work->player->actor, &work->posEnd);
                    work->posStart.x = work->posEnd.x;
                    work->posStart.y = 0.0f;
                    work->posStart.z = work->posEnd.z;
                    work->posEnd.x = -300.0f + work->unk7C * 200;
                    work->posEnd.y = 0.0f;
                    work->posEnd.z = -700.0f + work->unk7E * 200;
                    work->player->actor->gravity = 150.0f;
                    MgActorColAttrReset(work->player->actor, 0x10);
                    work->unk8++;
                }
                break;
            case 2:
                if (MgPlayerVecChase(work->player, &work->posEnd, 10.0f, 5.0f)) {
                    MgActorPosSet(work->player->actor, &work->posEnd);
                    MgPlayerModeSet(work->player, 0);
                    fn_1_1DE0(work, 0, 4.0f, 0x40000001);
                    work->flags |= 4;
                }
                break;
        }
    } else {
        switch (work->unk8) {
            case 0:
                MgActorPosGet(lbl_1_bss_18->solo->player->actor, &pos0);
                MgActorPosGet(work->player->actor, &pos1);
                VECSubtract(&pos0, &pos1, &dir2);
                fn_1_8544(&dir2, &dir2);
                rotY = fn_1_7F48(&dir2);
                if (work->rotYEnd != rotY) {
                    fn_1_1EA0(work, rotY);
                }
                done = fn_1_1EB8(work, 10);
                if (lbl_1_bss_18->solo->flags & 4) {
                    work->rotYStart = work->rotY;
                    if (work->playerNo <= 1) {
                        rotY = 90.0f;
                    } else {
                        rotY = 270.0f;
                    }
                    fn_1_1EA0(work, rotY);
                    work->unk8++;
                }
                break;
            case 1:
                done = fn_1_1EB8(work, 10);
                if (done) {
                    work->rotYStart = work->rotY;
                    work->flags |= 4;
                }
                break;
        }
    }
}

void fn_1_47A8(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;

    work->flags |= 1;
    work->mode = 3;
    if (work->cloudNo >= 0) {
        fn_1_1E5C(work, 4);
    } else {
        fn_1_1E5C(work, 3);
    }
}

void fn_1_481C(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    M667_BALL *ball;
    char *hookName;

    if (work->timer == 0) {
        fn_1_1DE0(work, 11, 5.0f, 0);
        work->ballNo = fn_1_2270(work->playerNo);
        ball = fn_1_2230(work->ballNo);
        if (work->ballNo >= 0) {
            hookName = CharModelItemHookGet(work->charNo, 2, 0);
            work->hookName = hookName;
            work->flags |= 8;
        }
    } else {
        if (work->timer == lbl_1_data_AC[work->charNo]) {
            ball = fn_1_2230(work->ballNo);
            Hu3DModelAttrReset(ball->mdlId, 1);
        }
        if (Hu3DMotionEndCheck(work->player->actor->mdlId)) {
            fn_1_1DE0(work, 13, 5.0f, 0x40000001);
            fn_1_1E5C(work, 3);
            return;
        }
    }
    work->timer++;
}

void fn_1_4990(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    u32 btn = 0;
    int dx;
    int dz;
    HuVecF pos;
    HuVecF dir;
    HuVecF target;

    if (work->comF) {
        fn_1_54E4(obj);
        btn = work->unk9C;
    } else if (work->cloudNo >= 0) {
        btn = HuPadDStkRep[work->player->padNo];
        btn |= HuPadBtn[work->player->padNo] & ~0xF;
    } else {
        btn = lbl_1_bss_2C->word & (work->unk9C ^ lbl_1_bss_2C->word);
        work->unk9C = lbl_1_bss_2C->word;
        lbl_1_bss_2C->word = 0;
    }
    if (work->cloudNo >= 0) {
        dx = dz = 0;
        if (btn & 2) {
            dx = 1;
        } else if (btn & 1) {
            dx = -1;
        }
        if (btn & 4) {
            dz = 1;
        } else if (btn & 8) {
            dz = -1;
        }
        fn_1_1968(work->cloudNo, dx, dz);
        if (btn & 0xF) {
            MgActorPosGet(work->player->actor, &pos);
            fn_1_1A5C(work->cloudNo, &target);
            VECSubtract(&target, &pos, &dir);
            fn_1_8544(&dir, &dir);
            fn_1_1EA0(work, fn_1_7F48(&dir));
        }
        fn_1_1EB8(work, 10);
        if (work->ballNo >= 0 && (btn & 0x100)) {
            fn_1_1E5C(work, 5);
        }
    } else {
        if (btn & 8) {
            work->rotY = 180.0f;
            work->unk7E--;
        } else if (btn & 4) {
            work->rotY = 0.0f;
            work->unk7E++;
        } else if (btn & 1) {
            work->rotY = 270.0f;
            work->unk7C--;
        } else if (btn & 2) {
            work->rotY = 90.0f;
            work->unk7C++;
        }
        if (btn & 0xF) {
            fn_1_1E5C(work, 6);
        }
    }
}

void fn_1_4C44(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    M667_BALL *ball;
    HuVecF target;
    HuVecF pos;

    if (work->ballNo >= 0) {
        if (work->timer == 0) {
            fn_1_1DE0(work, 12, 5.0f, 0);
        } else if (work->timer == lbl_1_data_E4[work->charNo]) {
            work->flags &= ~8;
            ball = fn_1_2230(work->ballNo);
            Hu3DModelPosGet(ball->mdlId, &pos);
            switch (work->slot) {
                case 0:
                    fn_1_8CBC(&pos, 0x887);
                case 1:
                    fn_1_8CBC(&pos, 0x888);
                case 2:
                    fn_1_8CBC(&pos, 0x889);
            }
            MgActorColAttrReset(ball->actor, 4);
            fn_1_1A5C(work->cloudNo, &target);
            target.y = 0.0f;
            target.y += 18.0f;
            fn_1_2338(work->ballNo, &pos, &target, 350.0f);
            work->ballNo = -1;
        }
    }
    if (Hu3DMotionEndCheck(work->player->actor->mdlId)) {
        fn_1_1DE0(work, 0, 5.0f, 0x40000001);
    }
    work->timer++;
    if (work->timer > 100.0f) {
        fn_1_1E5C(work, 4);
    }
}

void fn_1_4E6C(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    s16 time;
    BOOL done;

    switch (work->unk8) {
        case 0:
            work->flags |= 2;
            fn_1_1DE0(work, 2, 5.0f, 0x40000001);
            MgActorPosGet(work->player->actor, &work->posStart);
            work->posEnd.x = -300.0f + work->unk7C * 200;
            work->posEnd.y = 0.0f;
            work->posEnd.z = -700.0f + work->unk7E * 200;
            work->unk8++;
        case 1:
            if (!(work->flags & 2)) {
                fn_1_1E5C(work, 9);
                break;
            }
            if (MgPlayerVecChase(work->player, &work->posEnd, 10.0f, 0.0f)) {
                if (180.0f != work->rotY) {
                    fn_1_1DE0(work, 1, 4.0f, 0x40000001);
                    fn_1_1EA0(work, 180.0f);
                    work->unk8++;
                } else {
                    fn_1_1DE0(work, 0, 4.0f, 0x40000001);
                    fn_1_1E5C(work, 3);
                }
            }
            break;
        case 2:
            time = (int)(fabs(work->rotYStart - 180.0f) / 90.0) * 10;
            done = fn_1_1EB8(work, time);
            if (done) {
                fn_1_1DE0(work, 0, 4.0f, 0x40000001);
                fn_1_1E5C(work, 3);
            }
            break;
    }
}

void fn_1_5110(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;

    if (work->timer == 0) {
        work->player->actor->gravity = 0.0f;
        MgPlayerComStkOn(work->player);
        fn_1_1DE0(work, 0, 5.0f, 0x40000001);
        if (work->ballNo >= 0 && (work->flags & 8)) {
            fn_1_21CC(work->ballNo, 4);
            work->ballNo = -1;
        }
        work->flags &= ~8;
    }
    work->timer++;
}

void fn_1_51DC(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF pos2D;

    switch (work->unk8) {
        case 0:
            MgPlayerModeSet(work->player, 10);
            work->unk8++;
        case 1:
            MgActorPosGet(work->player->actor, &pos);
            pos.x += 40.0f * work->dir.x;
            pos.y += 40.0f * work->dir.y;
            pos.z += 40.0f * work->dir.z;
            MgActorPosSet(work->player->actor, &pos);
            Hu3D3Dto2D(&pos, 1, &pos2D);
            if (!(pos2D.y >= -100.0f)) {
                Hu3DModelAttrSet(work->player->actor->mdlId, 1);
                work->player->actor->gravity = 0.0f;
                work->unk8++;
            }
            break;
    }
}

void fn_1_5330(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    HuVecF dir;
    HuVecF pos;

    if (work->timer == 0) {
        omVibrate(work->playerNo, 20, 20, 0);
        MgPlayerModeSet(work->player, 11);
        MgPlayerComStkOn(work->player);
        work->timer++;
        VECSubtract(&work->posEnd, &work->posStart, &dir);
        fn_1_8544(&dir, &dir);
        work->dir = dir;
    }
    MgActorPosGet(work->player->actor, &pos);
    pos.x += 1.5f * (10.0f * work->dir.x);
    pos.z += 1.5f * (10.0f * work->dir.z);
    MgActorPosSet(work->player->actor, &pos);
}

void fn_1_5458(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;

    work->rotY = 0.0f;
    MgActorRotYSet(work->player->actor, work->rotY);
    switch (work->timer) {
        case 0:
            fn_1_1DE0(work, 10, 5.0f, 0);
            work->timer++;
            break;
    }
}

void fn_1_54E4(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;

    fn_1_551C(obj);
}

void fn_1_551C(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;

    if (work->mode == 3) {
        if (work->cloudNo >= 0) {
            fn_1_5898(obj);
        } else {
            fn_1_5580(obj);
        }
    }
}

void fn_1_5580(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    s32 tbl[6];
    int choice;
    int num;
    u32 mask;
    int i;
    M667_BALL *ball;
    u32 type;

    if (work->unk8E != 0) {
        work->unk8E--;
        return;
    }
    if (work->unk90 == 0) {
        choice = fn_1_344(100, 1, &work->comParam->tbl[0][1]);
        switch (choice) {
            case 0:
                type = 3;
                break;
            case 1:
                type = 3;
                break;
        }
        mask = 1;
        if (type & 1) {
            mask = 0x10;
            if (work->unk7C > 0) {
                mask |= 4;
            }
            if (work->unk7C < 3) {
                mask |= 8;
            }
            if (work->unk7E < 7) {
                mask |= 2;
            }
            if (work->unk7E >= 0) {
                mask |= 1;
            }
        }
        if (type & 2) {
            mask |= 0x10;
            for (i = 0; i < 12; i++) {
                ball = &lbl_1_bss_8->ball[i];
                if (ball->mode == 2) {
                    if ((s16)ball->x == work->unk7C && (s16)ball->z == work->unk7E) {
                        mask &= ~0x10;
                    }
                    if (choice == 0) {
                        if (ball->x == work->unk7C - 1) {
                            mask &= ~4;
                        }
                        if (ball->x == work->unk7C + 1) {
                            mask &= ~8;
                        }
                        if (ball->z == work->unk7E - 1) {
                            mask &= ~1;
                        }
                        if (ball->z == work->unk7E + 1) {
                            mask &= ~2;
                        }
                    } else {
                        if (ball->x == work->unk7C - 1) {
                            mask |= 4;
                        }
                        if (ball->x == work->unk7C + 1) {
                            mask |= 8;
                        }
                        if (ball->z == work->unk7E - 1) {
                            mask |= 1;
                        }
                        if (ball->z == work->unk7E + 1) {
                            mask |= 2;
                        }
                    }
                }
            }
            if (mask & 1) {
                if (frandmod(100) < work->comParam->tbl[0][0]) {
                    mask = 1;
                }
            }
        }
        num = 0;
        for (i = 0; i < 5; i++) {
            if (mask & (1 << i)) {
                tbl[i] = 20;
                num++;
            } else {
                tbl[i] = 0;
            }
        }
        tbl[5] = -1;
        choice = fn_1_344(num * 20, 1, tbl);
        work->unk9C |= lbl_1_data_1EC[choice];
        work->unk90 = 1;
    } else {
        work->unk9C = 0;
        if (work->mode == 3) {
            work->unk90 = 0;
            work->unk8E = 20;
        }
    }
}

void fn_1_5898(OMOBJ *obj)
{
    M667_PLAYER *work = obj->data;
    s32 tbl[8];
    int dx;
    int dz;
    M667_CLOUD *cloud;
    int adx;
    int adz;
    int num;
    int i;
    int result;

    work->unk9C = 0;
    work->unk94--;
    if (work->unk94 <= 0) {
        work->unk94 = 10;
        cloud = fn_1_1934(work->cloudNo);
        if (frandmod(100) < 5) {
            dx = lbl_1_bss_18->solo->unk7C - cloud->x;
            dz = lbl_1_bss_18->solo->unk7E - cloud->z;
        } else {
            dx = lbl_1_bss_18->solo->unk7C + frandmod(3) - 1 - cloud->x;
            dz = (lbl_1_bss_18->solo->unk7E - 1 - frandmod(2)) - cloud->z;
        }
        if (dz < 0) {
            work->unk9C |= 8;
        } else if (dz > 0) {
            work->unk9C |= 4;
        } else if (dx < 0) {
            work->unk9C |= 1;
        } else if (dx > 0) {
            work->unk9C |= 2;
        }
    }
    work->unk96--;
    if (work->unk96 <= 0) {
        work->unk96 = work->unk90 - work->unk92 / 4 + frandmod(work->unk92 / 2);
        adx = abs(dx);
        adz = abs(dz);
        num = 0;
        if (adx + adz <= 3) {
            num++;
        }
        if (adx + adz == 1) {
            num++;
        }
        if (num > 0) {
            for (i = 0; i < num; i++) {
                tbl[i] = work->comParam->tbl[1][i];
            }
            tbl[i] = -1;
            result = fn_1_344(100, 1, tbl);
            if (result >= 0) {
                work->unk9C |= 0x100;
            }
        }
    }
}

void fn_1_5AF8(OMOBJ *obj)
{
    M667_EFFMAN *work = obj->data;
    M667_EFFUNUSED unused = { 0 };
    s32 i;
    M667_EFFDEF *def;
    void *buf;
    s32 j;
    M667_EFFECT *item;
    s32 size;

    work->unk68 = Hu3DHookFuncCreate(fn_1_5E64);
    for (i = 0;; i++) {
        def = &lbl_1_data_494[i];
        if (def->func == NULL) {
            break;
        }
        size = ((def->size + 8) * def->num) + 0x10;
        buf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        work->list[i].pool = fn_1_7B10(buf, size, def->size);
        work->list[i].pre = def->pre;
        work->list[i].func = def->func;
        work->num = 0;
        for (j = 0; j < def->num; j++) {
            item = fn_1_7BA8(work->list[i].pool);
            if (item != NULL) {
                def->func(item, 0);
                work->num++;
            }
        }
    }
    fn_1_140(obj, fn_1_5C6C);
}

void fn_1_5C6C(OMOBJ *obj)
{
    M667_EFFMAN *work;
    s32 unused;
    s32 i;
    M667_EFFECT *item;
    void *pool;
    M667_EFFLIST *list;

    work = obj->data;
    unused = 15;
    if (lbl_1_bss_2C->mode >= 4) {
        return;
    }
    for (i = 0;; i++) {
        list = &lbl_1_bss_C->list[i];
        if (!list->func) {
            break;
        }
        pool = list->pool;
        for (item = fn_1_7C8C(pool); item; item = fn_1_7CC8(pool, item)) {
            if (item->flags & 2) {
                list->func(item, 1);
                item->flags &= ~3;
            }
            if (item->flags & 1) {
                list->func(item, 3);
            }
        }
    }
}

void fn_1_5D78(void)
{
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

void fn_1_5E64(HU3D_MODEL *model, Mtx *mtx)
{
    s32 unused;
    Mtx modelMtx;
    s32 i;
    M667_EFFLIST *list;
    M667_EFFECT *item;
    void *pool;

    unused = 15;
    MTXIdentity(modelMtx);
    MTXConcat(*mtx, modelMtx, modelMtx);
    GXLoadPosMtxImm(modelMtx, GX_PNMTX0);
    for (i = 0;; i++) {
        list = &lbl_1_bss_C->list[i];
        if (!list->func) {
            break;
        }
        if (list->pre) {
            list->pre();
        }
        pool = list->pool;
        for (item = fn_1_7C8C(pool); item; item = fn_1_7CC8(pool, item)) {
            if (item->flags & 1) {
                list->func(item, 4);
                item->time++;
            }
        }
    }
}

void fn_1_5F74(void)
{
    s32 unused;
    s32 i;
    M667_EFFLIST *list;
    M667_EFFECT *item;
    void *pool;

    unused = 15;
    for (i = 0;; i++) {
        list = &lbl_1_bss_C->list[i];
        if (!list->func) {
            break;
        }
        pool = list->pool;
        for (item = fn_1_7C8C(pool); item; item = fn_1_7CC8(pool, item)) {
            if (item->flags & 1) {
                list->func(item, 1);
                item->flags &= ~3;
            }
        }
    }
    Hu3DModelKill(lbl_1_bss_C->unk68);
}

void fn_1_6060(M667_EFFECT *eff, int mode)
{
}

void fn_1_6064(M667_EFFECT *eff, int mode)
{
    s32 max;
    s32 i;
    M667_EFFECT *item;
    s32 rate;

    max = 10;
    switch (mode) {
        case 0:
            eff->list = HuMemDirectMallocNum(HEAP_HEAP, max * sizeof(M667_EFFECT *), HU_MEMNUM_OVL);
            break;
        case 2:
            eff->count = 0;
            break;
        case 3:
            if (eff->count >= max) {
                for (i = 0; i < max; i++) {
                    if (eff->list[i]->unk8 == 0) {
                        break;
                    }
                }
                if (i == max) {
                    fn_1_21B8(eff);
                    for (i = 0; i < max; i++) {
                        fn_1_21B8(eff->list[i]);
                    }
                    break;
                }
            }
            if (eff->time % 1 == 0 && eff->count < max) {
                item = fn_1_2098(6, &eff->pos);
                if (item) {
                    eff->list[eff->count] = item;
                    eff->count++;
                }
            }
            break;
    }
}

void fn_1_61A8(M667_EFFECT *eff, int mode)
{
    s32 unused;
    s32 i;
    float t;
    float speed;
    s32 num;
    u8 width;
    GXTexOffset texOfs;

    unused = 15;
    if (eff->unk8 == 1) {
        return;
    }
    switch (mode) {
        case 0:
            eff->mdlId = 0;
            eff->num = 3;
            eff->trail = HuMemDirectMallocNum(HEAP_HEAP, eff->num * sizeof(M667_TRAIL), HU_MEMNUM_OVL);
            break;
        case 2:
            eff->vel.x = -50.0f + frandmod(100);
            eff->vel.y = 20.0f + frandmod(25);
            eff->vel.z = -50.0f + frandmod(100);
            fn_1_8544(&eff->vel, &eff->vel);
            speed = 25.0f;
            eff->vel.x *= speed;
            eff->vel.y *= speed;
            eff->vel.z *= speed;
            for (i = 0; i < eff->num; i++) {
                eff->trail[i].pos = eff->pos;
                eff->trail[i].color.a = 200;
                eff->trail[i].color.r = 200;
                eff->trail[i].color.g = 40;
                eff->trail[i].color.b = 40;
            }
            eff->count = 0;
            eff->alpha = 200.0f;
            eff->unk8 = 0;
            break;
        case 3:
            memmove(&eff->trail[2], &eff->trail[1], (eff->num - 2) * sizeof(M667_TRAIL));
            eff->trail[1] = eff->trail[0];
            VECAdd(&eff->trail[0].pos, &eff->vel, &eff->trail[0].pos);
            eff->vel.y -= 0.49f;
            eff->alpha -= 7.0f;
            if (eff->alpha < 0.0f) {
                eff->alpha = 0.0f;
            }
            for (i = 0; i < eff->num; i++) {
                t = 1.0f - (float)i / (float)(eff->num - 1);
                eff->trail[i].color.a = eff->alpha * t;
            }
            if (eff->vel.y < 0.0f) {
                if (fn_1_EC0(&eff->trail[0].pos)) {
                    if (eff->count >= 3) {
                        eff->unk8 = 1;
                        break;
                    }
                    eff->vel.x *= 0.7f;
                    eff->vel.y *= -0.7f;
                    eff->vel.z *= 0.7f;
                    eff->trail[0].pos.y = 0.0f;
                    eff->count++;
                }
                if (eff->trail[0].pos.y < -500.0f) {
                    eff->unk8 = 1;
                }
            }
            break;
        case 4:
            width = 24;
            texOfs = GX_TO_ZERO;
            GXSetLineWidth(width, texOfs);
            num = eff->num;
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, num);
            for (i = 0; i < num; i++) {
                GXPosition3f32(eff->trail[i].pos.x, eff->trail[i].pos.y, eff->trail[i].pos.z);
                GXColor1u32(*(u32 *)&eff->trail[i].color);
            }
            GXEnd();
            break;
    }
}

void fn_1_66AC(M667_EFFECT *eff, int mode)
{
    switch (mode) {
        case 0:
            eff->mdlId = -1;
            break;
        case 2:
            if (eff->mdlId >= 0) {
                Hu3DModelPosSetV(eff->mdlId, &eff->pos);
                Hu3DModelAttrReset(eff->mdlId, 1);
                Hu3DMotionTimeSet(eff->mdlId, 0.0f);
                Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
            }
            break;
        case 3:
            if (eff->mdlId >= 0 && Hu3DMotionEndCheck(eff->mdlId)) {
                Hu3DMotionTimeSet(eff->mdlId, 0.0f);
                Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
                Hu3DModelAttrSet(eff->mdlId, 1);
                fn_1_21B8(eff);
            }
            break;
        case 1:
            if (eff->mdlId >= 0) {
                Hu3DModelKill(eff->mdlId);
                eff->mdlId = -1;
            }
            break;
    }
}

void fn_1_67D8(M667_EFFECT *eff, int mode)
{
    switch (mode) {
        case 2:
            eff->mdlId = Hu3DModelLink(lbl_1_bss_2C->obj[3]->mdlId[12]);
            break;
    }
    fn_1_66AC(eff, mode);
}

void fn_1_6844(M667_EFFECT *eff, int mode)
{
    switch (mode) {
        case 2:
            eff->mdlId = Hu3DModelLink(lbl_1_bss_2C->obj[3]->mdlId[13]);
            break;
    }
    fn_1_66AC(eff, mode);
}

void fn_1_68B0(M667_EFFECT *eff, int mode)
{
    switch (mode) {
        case 2:
            eff->mdlId = Hu3DModelLink(lbl_1_bss_2C->obj[3]->mdlId[14]);
            break;
    }
    fn_1_66AC(eff, mode);
}

void fn_1_691C(M667_EFFECT *eff, int mode)
{
    switch (mode) {
        case 2:
            eff->mdlId = Hu3DModelLink(lbl_1_bss_2C->obj[3]->mdlId[15]);
            break;
    }
    fn_1_66AC(eff, mode);
}

void fn_1_6988(OMOBJ *obj)
{
    M667_BALLMAN *work = obj->data;
    MGACTOR_PARAM param = { 0 };
    M667_BALL unused = { 0 };
    s32 i;
    s32 j;
    s32 no;
    s32 mdlNo;
    M667_BALL *ball;

    work->unk2 = 0;
    mdlNo = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            no = j + i * 3;
            ball = &lbl_1_bss_8->ball[no];
            ball->side = i;
            ball->mdlId = lbl_1_bss_2C->obj[3]->mdlId[mdlNo];
            ball->radius = 36.0f;
            ball->t = 0.0f;
            ball->speed = 0.0f;
            mdlNo++;
            param.height = ball->radius;
            param.radius = ball->radius;
            param.param = (lbl_1_bss_2C->teamSide << 8) | no;
            param.type = 5;
            param.attr = 4;
            param.correctHookParam = (int)ball;
            param.narrowHook = fn_1_2998;
            param.correctHook = NULL;
            ball->actor = MgActorCreate(&param, ball->mdlId);
            ball->actor->gravity = 0.0f;
            Hu3DModelAttrSet(ball->mdlId, 1);
            Hu3DModelShadowSet(ball->mdlId);
        }
    }
    fn_1_140(obj, fn_1_6B84);
}

void fn_1_6B84(OMOBJ *obj)
{
    M667_BALLMAN *work = obj->data;
    s32 i;

    if (lbl_1_bss_2C->mode < 4) {
        for (i = 0; i < 12; i++) {
            fn_1_2644(i);
        }
    }
}

void fn_1_6BF0(s32 playerNo, s16 mgCoin)
{
    if (_CheckFlag(FLAG_MG_PRACTICE)) {
        return;
    }
    GwPlayer[playerNo].mgCoinBonus = mgCoin;
}

s16 fn_1_6C44(void)
{
    return GwMgTime;
}

/* File 2 (0x6C88 on, rodata from 0x200): the shared minigame library, as in m658dll. */
void fn_1_6C88(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M667_PARPARAM *param;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float alpha;
    float alphaSpeed;

    param = particle->work;
    if (particle->count == 0) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            data->scale = 0.0f;
        }
    }
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            continue;
        }
        if (data->parManId != -1) {
            continue;
        }
        data->vel.x *= param[i].velMul.x;
        data->vel.y *= param[i].velMul.y;
        data->vel.z *= param[i].velMul.z;
        VECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.y += param[i].gravity;
        data->color.r = fn_1_7EE0(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_7EE0(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_7EE0(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
        alpha = data->color.a;
        alphaSpeed = param[i].alphaSpeed;
        alpha = data->color.a + param[i].alphaSpeed;
        if (alpha <= 0.0f) {
            data->scale = 0.0f;
        }
        data->color.a = alpha;
        if (data->scale) {
            if (param[i].attr & 1) {
                data->scale = data->scaleBase * (((data->time + i) & 1) ? 1.0 : 0.5);
            } else {
                data->scale = data->scaleBase;
            }
            data->scaleBase += param[i].scaleSpeed;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
        data->time++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

s16 fn_1_7104(M667_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M667_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M667_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 result;
    s16 mdlId;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = &particle->data[particle->emitCnt];
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            break;
        }
    }
    if (i >= particle->maxCnt) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (!data->scale) {
                break;
            }
        }
    }
    if (i != particle->maxCnt) {
        work[i] = *param;
        data->cameraBit = camBit;
        data->pos.x = x;
        data->pos.y = y;
        data->pos.z = z;
        data->vel = param->vel;
        data->color.r = param->colorEnd.r;
        data->color.g = param->colorEnd.g;
        data->color.b = param->colorEnd.b;
        data->color.a = param->colorEnd.a;
        data->scaleBase = scale;
        data->scale = scale;
        data->time = 0;
        data->parManId = -1;
        particle->emitCnt = i;
        result = i;
    } else {
        result = -1;
    }
    Hu3DModelLayerSet(mdlId, 1);
    return result;
}

void fn_1_7350(M667_MDLDEF *tbl, s32 *mdlNum, s32 *motNum)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M667_MDLDEF *def;
    s32 unused;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        unused = 0;
        if (def->type == 8) {
            break;
        }
        switch (def->type) {
            case 0:
            case 2:
                if (def->linkNum > 0) {
                    mdlCnt += def->linkNum;
                } else {
                    mdlCnt++;
                }
                break;
            case 3:
                mdlCnt++;
                motCnt++;
                break;
            case 1:
                if (def->parent >= 0) {
                    motCnt++;
                }
                break;
            case 5:
                break;
        }
    }
    *mdlNum = mdlCnt;
    *motNum = motCnt;
}

void fn_1_7424(OMOBJ *obj, M667_MDLDEF *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M667_MDLDEF *def;
    s32 motId;
    s32 linkId;
    void *data;
    s32 j;
    s32 mdlId;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->type == 8) {
            return;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
            if (data == NULL) {
                return;
            }
        }
        switch (def->type) {
            case 0:
            case 2:
                mdlId = Hu3DModelCreate(data);
                linkId = mdlId;
                obj->mdlId[mdlCnt++] = linkId;
                if (def->type == 2) {
                    Hu3DModelAttrSet(linkId, 1);
                }
                if (def->linkNum > 0) {
                    for (j = 0; j < def->linkNum - 1; j++) {
                        linkId = Hu3DModelLink(mdlId);
                        obj->mdlId[mdlCnt++] = linkId;
                        if (def->type == 2) {
                            Hu3DModelAttrSet(linkId, 1);
                        }
                    }
                }
                break;
            case 3:
                motId = Hu3DMotionCreate(data);
                obj->mtnId[motCnt++] = motId;
                linkId = Hu3DModelCameraCreate(motId, 1);
                obj->mdlId[mdlCnt++] = linkId;
                Hu3DCameraMotionOff(linkId);
                break;
            case 1:
                if (def->parent < 0) {
                    break;
                }
                linkId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(linkId, data);
                if (Hu3DData[linkId].motId < 0) {
                    Hu3DMotionSet(linkId, motId);
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(linkId, def->attr);
                }
                obj->mtnId[motCnt++] = motId;
                break;
            case 5:
                break;
        }
    }
}

void fn_1_7664(M667_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M667_PARDEF *def;
    void *data;
    ANIMDATA *anim;
    s32 blendMode;
    void *work;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *pdata;
    s32 j;
    s32 maxCnt;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        if (!(def->attr & 1)) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = def->anim = HuSprAnimRead(data);
            maxCnt = def->maxCnt;
            blendMode = def->blendMode;
        }
        if (!(def->attr & 2)) {
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M667_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M667_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_6C88);
        particle = Hu3DData[def->mdlId].hookData;
        particle->emitCnt = 0;
        particle->work = work;
        particle->count = 1;
        pdata = particle->data;
        for (j = 0; j < particle->maxCnt; j++, pdata++) {
            pdata->scale = 0.0f;
        }
    }
}

void fn_1_77D0(M667_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M667_ANIMDEF *def;
    void *data;
    ANIMDATA *anim;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        anim = def->anim = HuSprAnimRead(data);
        def->anim = anim;
    }
}

OMOBJ *fn_1_7868(M667_MDLDEF *tbl)
{
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    fn_1_7350(tbl, &mdlNum, &motNum);
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    obj->stat |= 0x100;
    fn_1_7424(obj, tbl);
    return obj;
}

void fn_1_78F8(OMOBJ *obj)
{
    s32 i;

    if (obj != NULL) {
        for (i = obj->mdlcnt - 1; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        for (i = 0; i < obj->mtncnt; i++) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
}

M667_PARDEF *fn_1_7998(M667_PARDEF *tbl)
{
    fn_1_7664(tbl);
    return tbl;
}

M667_ANIMDEF *fn_1_79CC(M667_ANIMDEF *tbl)
{
    fn_1_77D0(tbl);
    return tbl;
}

void fn_1_7A00(M667_ANIMDEF *def)
{
    if (def->anim) {
        HuSprAnimKill(def->anim);
        def->anim = NULL;
    }
}

void fn_1_7A44(OMOBJ *obj, s32 dispF)
{
    s32 i;

    for (i = 0; i < obj->mdlcnt; i++) {
        if (dispF == 0) {
            Hu3DModelAttrSet(obj->mdlId[i], 1);
        } else {
            Hu3DModelAttrReset(obj->mdlId[i], 1);
        }
    }
}

void fn_1_7AC8(M667_NODE *node)
{
    M667_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M667_POOL *fn_1_7B10(u8 *buf, s32 size, s32 itemSize)
{
    M667_POOL *pool;
    M667_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M667_POOL *)buf;
    buf += sizeof(M667_POOL);
    size -= sizeof(M667_POOL);
    while (size > 0) {
        node = (M667_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M667_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_7BA8(M667_POOL *pool)
{
    M667_NODE *node;
    u8 *data;

    if (!pool->free) {
        return NULL;
    }
    node = pool->free;
    pool->free = pool->free->next;
    if (pool->used) {
        pool->used->prev = node;
    }
    node->prev = NULL;
    node->next = pool->used;
    pool->used = node;
    data = (u8 *)node;
    data += sizeof(M667_NODE);
    return data;
}

void fn_1_7C1C(M667_POOL *pool, void *data)
{
    M667_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M667_NODE);
    node = (M667_NODE *)p;
    fn_1_7AC8(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_7C8C(M667_POOL *pool)
{
    M667_NODE *node;
    M667_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M667_NODE);
}

void *fn_1_7CC8(M667_POOL *pool, void *data)
{
    M667_NODE *node;
    M667_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M667_NODE);
}

BOOL fn_1_7D0C(M667_TIMEOBJ **list, s32 time)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_7D68(M667_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M667_KEYTRACK *track;
    M667_KEY *key;
    M667_KEY *prev;
    M667_KEY *next;
    s32 i;
    s32 elapsed;
    s32 len;
    float t;
    s32 j;

    track = tracks[no];
    key = track->key;
    prev = NULL;
    next = NULL;
    for (i = 0;; i++) {
        if (key[i].time < 0) {
            next = prev;
            break;
        }
        if (time >= key[i].time) {
            prev = &key[i];
        } else {
            next = &key[i];
            break;
        }
    }
    switch (track->type) {
        case 0:
            elapsed = time - prev->time;
            len = next->time - prev->time;
            if (len == 0) {
                t = 0.0f;
            } else {
                t = (float)elapsed / (float)len;
            }
            for (j = 0; j < track->num; j++) {
                out[j] = fn_1_7EE0(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_7EE0(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_7EF0(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

float fn_1_7F48(HuVecF *vec)
{
    return 180.0 * atan2(vec->x, vec->z) / 3.141592653589793;
}

float fn_1_7FA0(float a, float b, float t)
{
    float start;
    float end;
    float diff;

    start = fmod(a, 360.0);
    if (start < 0.0f) {
        start += 360.0f;
    }
    end = fmod(b, 360.0);
    if (end < 0.0f) {
        end += 360.0f;
    }
    diff = end - start;
    if (fabs(diff) > 180.0) {
        diff -= 360.0f;
    }
    return start + diff * t;
}

float fn_1_80AC(HuVecF *start, HuVecF *end)
{
    float x0;
    float a;
    float y0;
    float dist;
    float dy;
    float b;
    float vtx;
    float c;
    float peak;
    HuVecF dir;

    a = 1.0f;
    VECSubtract(end, start, &dir);
    x0 = 0.0f;
    y0 = 0.0f;
    dist = sqrtf(dir.x * dir.x + dir.z * dir.z);
    dy = end->y - start->y;
    b = ((x0 * (-a * x0) + dist * (a * dist)) + y0 - dy) / (x0 - dist);
    c = y0 - x0 * (a * x0) - b * x0;
    vtx = -(b / 2.0f * a);
    peak = -(a * ((b * b - 4.0f * a * c) / 4.0f));
    return vtx;
}

void fn_1_8254(float *curve, HuVecF *origin, HuVecF *p1, HuVecF *p2)
{
    float d12sq;
    float b;
    float x0;
    float x1;
    float x2;
    float sq0;
    float sq1;
    float nx0;
    float nx1;
    float ny0;
    float ny1;
    float d01sq;
    float d12x;
    float d12y;
    float sq2;
    float nx2;
    float ny2;
    float d01x;
    float d01y;
    float den;
    float num;
    float a;
    float c;
    float y0;
    float y1;
    float y2;
    HuVecF dir1;
    HuVecF dir2;

    VECSubtract(p1, origin, &dir1);
    VECSubtract(p2, origin, &dir2);
    x0 = 0.0f;
    y0 = 0.0f;
    x1 = sqrtf(dir1.x * dir1.x + dir1.z * dir1.z);
    y1 = dir1.y;
    x2 = sqrtf(dir2.x * dir2.x + dir2.z * dir2.z);
    y2 = dir2.y;
    sq0 = x0 * x0;
    nx0 = x0;
    ny0 = -y0;
    sq1 = x1 * x1;
    nx1 = x1;
    ny1 = -y1;
    sq2 = x2 * x2;
    nx2 = x2;
    ny2 = -y2;
    d01sq = sq0 - sq1;
    d01x = nx0 - nx1;
    d01y = ny0 - ny1;
    d12sq = sq1 - sq2;
    d12x = nx1 - nx2;
    d12y = ny1 - ny2;
    den = d01x + d01sq * (-d12x / d12sq);
    num = d01sq * (d12y / d12sq) - d01y;
    b = -num / den;
    a = (d12y + -d12x * b) / d12sq;
    c = -sq0 * a - nx0 * b + ny0;
    curve[0] = a;
    curve[1] = b;
    curve[2] = c;
}

float fn_1_84E8(float *curve, float x)
{
    float a;
    float b;
    float c;

    a = curve[0];
    b = curve[1];
    c = curve[2];
    return c + (x * (a * x) + b * x);
}

s32 fn_1_8544(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    } else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}

void fn_1_869C(Mtx mtx, s32 camBit)
{
    HuVecF eye;
    HuVecF center;
    HuVecF camUp;
    HuVecF x;
    HuVecF y;
    HuVecF z;
    HuVecF tmp;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(camBit, &pos, &up, &target);
    eye.x = pos.x;
    eye.y = pos.y;
    eye.z = pos.z;
    center.x = target.x;
    center.y = target.y;
    center.z = target.z;
    camUp.x = up.x;
    camUp.y = up.y;
    camUp.z = up.z;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    y.x = 0.0f;
    y.y = 1.0f;
    y.z = 0.0f;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    VECSubtract(&center, &eye, &dir);
    tmp = dir;
    tmp.y = 0.0f;
    if (VECSquareMag(&tmp) < 0.001) {
        tmp = dir;
        dir = camUp;
        VECScale(&tmp, &camUp, -1.0f);
    }
    dir.y = 0.0f;
    fn_1_8544(&dir, &dir);
    if (VECDotProduct(&y, &camUp) < 0.0f) {
        y.y *= -1.0f;
        z.z *= -1.0f;
    }
    VECCrossProduct(&dir, &y, &x);
    z = dir;
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

s8 *fn_1_895C(s32 mdlId)
{
    s16 unused;
    s8 *buf;
    s8 *p;
    HU3D_MODEL *model;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    buf = HuMemDirectMallocNum(HEAP_HEAP, model->hsf->materialNum * 3, HU_MEMNUM_OVL);
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        *p = mat->color[0];
        p++;
        *p = mat->color[1];
        p++;
        *p = mat->color[2];
        p++;
    }
    return buf;
}

void fn_1_8A34(s32 mdlId, s8 *buf)
{
    s16 unused;
    HU3D_MODEL *model;
    s8 *p;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        mat->color[0] = *p;
        p++;
        mat->color[1] = *p;
        p++;
        mat->color[2] = *p;
        p++;
    }
}

void fn_1_8AE4(s32 mdlId, s8 *buf, float r, float g, float b)
{
    s16 unused;
    HU3D_MODEL *model;
    s8 *p;
    s16 i;
    HSF_MATERIAL *mat;

    unused = 0;
    model = &Hu3DData[mdlId];
    p = buf;
    for (i = 0, mat = model->hsf->material; i < model->hsf->materialNum; i++, mat++) {
        mat->color[0] = *p * r;
        p++;
        mat->color[1] = *p * g;
        p++;
        mat->color[2] = *p * b;
        p++;
    }
}

void fn_1_8C30(s32 mdlId, char *objName, s32 dstMdlId)
{
    Mtx mtx;
    HuVecF pos;
    HuVecF rot;
    HuVecF scale;

    Hu3DModelObjMtxGet(mdlId, objName, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DMtxScaleGet(mtx, &scale);
    Hu3DModelPosSetV(dstMdlId, &pos);
    Hu3DModelRotSetV(dstMdlId, &rot);
    Hu3DModelScaleSetV(dstMdlId, &scale);
}

void fn_1_8CBC(HuVecF *pos, s32 seNo)
{
    s32 camBit;
    s16 pan;
    s16 vol;
    HuVecF pos2D;
    float t;
    float dist;

    camBit = 1;
    Hu3D3Dto2D(pos, camBit, &pos2D);
    if (pos2D.x > 608.0f) {
        pan = 96;
    } else if (pos2D.x < 32.0f) {
        pan = 32;
    } else {
        t = (pos2D.x - 32.0f) / 576.0f;
        pan = (int)(64.0f * t) + 32;
    }
    if (pos->z > 700.0f) {
        vol = 110;
    } else if (pos->z < -700.0f) {
        vol = 64;
    } else {
        dist = fabs(pos->z - 110.0f);
        t = dist / 1400.0f;
        vol = 110 - (int)(46.0f * t);
    }
    HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_8E5C(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}


/* File 3 data (0x558 on): the model tables of fn_1_8F58. */
M667_MDLDEF lbl_1_data_558[] = {
    { DATANUM(DATA_m667, 0x36), 3, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x37), 3, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x38), 3, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x39), 3, 0, 0, -1 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_5A8[] = {
    { DATANUM(DATA_m667, 0x00), 2, 0, 0, -1 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_5C8[] = {
    { DATANUM(DATA_m667, 0x01), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x07), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x02), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x05), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x09), 0, 0, 2, -1 },
    { DATANUM(DATA_m667, 0x03), 1, 0, 0, 3 },
    { DATANUM(DATA_m667, 0x06), 1, 0, 0, 4 },
    { DATANUM(DATA_m667, 0x0A), 1, 0, 0, 5 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_668[] = {
    { DATANUM(DATA_m667, 0x0B), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x0D), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x0C), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x03), 1, 0, 0, 3 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_6C8[] = {
    { DATANUM(DATA_m667, 0x25), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x26), 1, 0, 0, 0 },
    { DATANUM(DATA_m667, 0x08), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x21), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x22), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x23), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x24), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x05), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x06), 1, 0, 0, 7 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_778[] = {
    { DATANUM(DATA_m667, 0x2B), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x26), 1, 0, 0, 0 },
    { DATANUM(DATA_m667, 0x0E), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x27), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x28), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x29), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x2A), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_808[] = {
    { DATANUM(DATA_m667, 0x2C), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x07), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x05), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x06), 1, 0, 0, 3 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_868[] = {
    { DATANUM(DATA_m667, 0x2D), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x0D), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x04), 0, 0, 0, -1 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_8A8[] = {
    { DATANUM(DATA_m667, 0x0F), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x11), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x13), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x15), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x10), 1, 0, 0, 0 },
    { DATANUM(DATA_m667, 0x12), 1, 0, 0, 1 },
    { DATANUM(DATA_m667, 0x14), 1, 0, 0, 2 },
    { DATANUM(DATA_m667, 0x16), 1, 0, 0, 3 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_938[] = {
    { DATANUM(DATA_m667, 0x17), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x18), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x19), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x1A), 0, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x10), 1, 0, 0, 0 },
    { DATANUM(DATA_m667, 0x12), 1, 0, 0, 1 },
    { DATANUM(DATA_m667, 0x14), 1, 0, 0, 2 },
    { DATANUM(DATA_m667, 0x16), 1, 0, 0, 3 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF lbl_1_data_9C8[] = {
    { DATANUM(DATA_m667, 0x1B), 0, 0, 3, -1 },
    { DATANUM(DATA_m667, 0x1C), 0, 0, 3, -1 },
    { DATANUM(DATA_m667, 0x1D), 0, 0, 3, -1 },
    { DATANUM(DATA_m667, 0x1E), 0, 0, 3, -1 },
    { DATANUM(DATA_m667, 0x2E), 2, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x30), 2, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x32), 2, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x34), 2, 0, 0, -1 },
    { DATANUM(DATA_m667, 0x1F), 2, 0, 4, -1 },
    { DATANUM(DATA_m667, 0x2F), 1, 0, 0, 12 },
    { DATANUM(DATA_m667, 0x31), 1, 0, 0, 13 },
    { DATANUM(DATA_m667, 0x33), 1, 0, 0, 14 },
    { DATANUM(DATA_m667, 0x35), 1, 0, 0, 15 },
    { DATANUM(DATA_m667, 0x20), 1, 0, 0, 16 },
    { 0, 8, 0, -1, -1 },
};
M667_MDLDEF *lbl_1_data_AB8[] = {
    lbl_1_data_558, lbl_1_data_5A8, lbl_1_data_8A8, lbl_1_data_9C8, lbl_1_data_5C8, lbl_1_data_6C8, lbl_1_data_808,
};
M667_MDLDEF *lbl_1_data_AD4[] = {
    lbl_1_data_558, lbl_1_data_5A8, lbl_1_data_938, lbl_1_data_9C8, lbl_1_data_668, lbl_1_data_778, lbl_1_data_868,
};

M667_MDLDEF *fn_1_8F58(s32 no)
{
    if (fn_1_8FC4() == 0) {
        return lbl_1_data_AB8[no];
    } else {
        return lbl_1_data_AD4[no];
    }
}

s32 fn_1_8FBC(void)
{
    return 0;
}

s16 fn_1_8FC4(void)
{
    return GwMgTime;
}

/* @@END@@ */
