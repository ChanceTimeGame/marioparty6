#ifndef _REL_M667DLL_M667_H
#define _REL_M667DLL_M667_H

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

extern OMOBJMAN *lbl_1_bss_0;

#endif
