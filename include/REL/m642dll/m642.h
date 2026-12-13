#ifndef _REL_M642DLL_M642_H
#define _REL_M642DLL_M642_H

#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/colman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/mgscore.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "dolphin.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

/* The util library (fn_1_78A0 and on) is m667's: same pool, model and particle helpers. */
typedef struct M642Node_s {
    struct M642Node_s *prev;
    struct M642Node_s *next;
} M642_NODE;

typedef struct M642Pool_s {
    M642_NODE *used;
    M642_NODE *free;
    u32 unk8[2];
} M642_POOL;

typedef struct M642MdlDef_s {
    s32 dataNum;
    s32 type;
    s32 attr;
    s16 linkNum;
    s16 parent;
} M642_MDLDEF;

/* An object's model table (lbl_1_data_4F0 and on); size 0x108. */
typedef struct M642MdlTbl_s {
    s16 mdlNum;
    s16 linkNum;
    s32 motNum;
    M642_MDLDEF def[16];
} M642_MDLTBL;

typedef struct M642ParParam_s {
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
} M642_PARPARAM;

typedef struct M642ParDef_s {
    u32 attr;
    s32 dataNum;
    s32 maxCnt;
    s32 blendMode;
    s32 mdlId;
    ANIMDATA *anim;
    u32 unk18;
} M642_PARDEF;

typedef struct M642AnimDef_s {
    s32 dataNum;
    ANIMDATA *anim;
} M642_ANIMDEF;

/* A key of an effect track (lbl_1_data_374). */
typedef struct M642Key_s {
    s32 time;
    float value[3];
} M642_KEY;

typedef struct M642KeyTrack_s {
    s16 type;
    s16 num;
    s16 time;
    M642_KEY *key;
} M642_KEYTRACK;

/* A score box layout (lbl_1_data_30); size 0x54. */
typedef struct M642ScoreDef_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float unk8; /* 0x08 */
    float dx; /* 0x0C */
    float dy; /* 0x10 */
    u32 unk14; /* 0x14 */
    GXColor color; /* 0x18 */
    s32 digit; /* 0x1C */
    s32 num; /* 0x20 */
    struct {
        s32 no;
        float x;
        float y;
        u32 unkC;
    } spr[3]; /* 0x24 */
} M642_SCOREDEF;

/* A team's score (fn_1_6E4); size 0x44. */
typedef struct M642Score_s {
    s32 boxId; /* 0x00 */
    MGSCORE *score; /* 0x04 */
    s32 value; /* 0x08 */
    s32 grpId; /* 0x0C */
    s32 num; /* 0x10 */
    u8 unk14[0x44 - 0x14];
} M642_SCORE;

/* The game work (fn_1_5CC, fn_1_31CC); size 0x174. */
typedef struct M642Main_s {
    s16 time; /* 0x000 */
    s16 mode; /* 0x002 */
    s16 subMode; /* 0x004 */
    s16 round; /* 0x006 */
    s16 scoreNum; /* 0x008 */
    M642_SCORE score[2]; /* 0x00C */
    u8 unk94[0x120 - 0x94];
    OMOBJ *obj[8]; /* 0x120 */
    M642_PARDEF *parDef; /* 0x140 */
    M642_ANIMDEF *animDef; /* 0x144 */
    int side[4]; /* 0x148 */
    s16 lastI; /* 0x158 */
    s16 lastJ; /* 0x15A */
    int seNo; /* 0x15C */
    s16 seMode; /* 0x160 */
    s16 seTime; /* 0x162 */
    s32 endF[2]; /* 0x164 (part 2) */
    u8 unk16C[0x174 - 0x16C];
} M642_MAIN;

typedef struct M642Player_s M642_PLAYER;

/* A coin on a seesaw (fn_1_11E4); size 0x30. */
typedef struct M642Item_s M642_ITEM;
struct M642Item_s {
    u16 flags; /* 0x00 */
    s16 mdlId; /* 0x02 */
    u32 side; /* 0x04 */
    float radius; /* 0x08 */
    float height; /* 0x0C */
    HuVecF pos; /* 0x10 */
    HuVecF rot; /* 0x1C */
    void (*update)(M642_ITEM *item); /* 0x28 */
    void (*hit)(M642_PLAYER *player, M642_ITEM *item); /* 0x2C */
};

/* A player's work (fn_1_51D4 and on); size 0x90. */
struct M642Player_s {
    u16 flags; /* 0x00 (part 2) */
    s16 comF; /* 0x02 (part 2) */
    s8 mode; /* 0x04 */
    s8 modeNext; /* 0x05 */
    s32 seNo; /* 0x08 (part 2) */
    s32 time; /* 0x0C (part 2) */
    MGPLAYER *player; /* 0x10 */
    s16 unk14; /* 0x14 */
    s16 playerNo; /* 0x16 */
    s16 charNo; /* 0x18 */
    s8 side; /* 0x1A */
    s8 slot; /* 0x1B */
    HuVecF pos; /* 0x1C */
    int motNo; /* 0x28 */
    float gravity; /* 0x2C (part 2) */
    HuVecF vel; /* 0x30 (part 2) */
    HuVecF stick; /* 0x3C (part 2) */
    float rotYEnd; /* 0x48 */
    float rotY; /* 0x4C (part 2) */
    HuVecF posStart; /* 0x50 (part 2) */
    HuVecF posEnd; /* 0x5C (part 2) */
    s16 dif; /* 0x68 (part 2) */
    s16 comMode; /* 0x6A (part 2) */
    s16 comTime; /* 0x6C (part 2) */
    s16 comWait; /* 0x6E (part 2) */
    s32 jumpNum; /* 0x70 (part 2) */
    HuVecF comStick; /* 0x74 (part 2) */
    HuVecF comTarget; /* 0x80 (part 2) */
    s32 *comTbl; /* 0x8C (part 2) */
};

/* The stage work (fn_1_4EC4); size 0x1EEC. */
typedef struct M642Stage_s {
    u32 unk0; /* 0x0000 */
    M642_PLAYER *player[2][2]; /* 0x0004 */
    s8 num[2]; /* 0x0014 */
    s8 turn; /* 0x0016 */
    u8 unk17;
    u8 buf[2][0xE10]; /* 0x0018 (part 2) */
    M642_POOL *pool[2]; /* 0x1C38 */
    M642_ITEM *item[2][9][9]; /* 0x1C40 */
    int timingMot; /* 0x1EC8 */
    int timingStep; /* 0x1ECC */
    int timingRow; /* 0x1ED0 */
    float range[2][2]; /* 0x1ED4 */
    int itemNum; /* 0x1EE4 */
    s32 effNum; /* 0x1EE8 (part 2) */
} M642_STAGE;

/* An effect (fn_1_302C and on); size 0x38. */
typedef struct M642Effect_s M642_EFFECT;
struct M642Effect_s {
    u16 flags; /* 0x00 */
    s16 time; /* 0x02 */
    s16 type; /* 0x04 */
    s16 camBit; /* 0x06 */
    s16 mdlId; /* 0x08 */
    s16 unkA; /* 0x0A */
    u8 unkC[0x24 - 0xC];
    void (*func)(M642_EFFECT *eff); /* 0x24 (part 2) */
    M642_KEYTRACK **tracks; /* 0x28 */
    HuVecF pos; /* 0x2C */
};

/* The effect manager (lbl_1_bss_C, fn_1_7558); size 0x1018. */
typedef struct M642EffMan_s {
    u32 unk0;
    u8 buf[0x1010]; /* 0x0004 */
    M642_POOL *pool; /* 0x1014 */
} M642_EFFMAN;

/* One view of the camera work (part 2). */
typedef struct M642CamView_s {
    HuVecF pos; /* 0x00 */
    HuVecF target; /* 0x0C */
    struct M642Player_s *focus; /* 0x18 */
} M642_CAMVIEW;

/* The camera work (lbl_1_bss_14, fn_1_42D0); size 0x48. */
typedef struct M642Camera_s {
    s16 mode; /* 0x00 */
    s16 time; /* 0x02 */
    u8 unk4[0xC];
    M642_CAMVIEW view[2]; /* 0x10 */
} M642_CAMERA;

/* An object's work that only counts frames (fn_1_33D4 and on). */
typedef struct M642SeqWork_s {
    s16 time; /* 0x00 */
} M642_SEQWORK;

int abs(int x);

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void ObjectSetup(void);
void fn_1_19C(void);
void fn_1_1C0(s16 mode, s16 frameNo);
void fn_1_1F4(s16 mode, s16 frameNo);
void fn_1_1F8(s16 mode, s16 frameNo);
void fn_1_254(s16 mode, s16 frameNo);
void fn_1_280(s16 mode, s16 frameNo);
void fn_1_2E0(s16 mode, s16 frameNo);
void fn_1_30C(s16 mode, s16 frameNo);
void fn_1_310(s16 mode, s16 frameNo);
void fn_1_314(s16 mode, s16 frameNo);
void fn_1_318(MGPLAYER *player);
void fn_1_31C(MGPLAYER *player);
float fn_1_320(HuVecF *vec);
float fn_1_378(float start, float end, float t);
void fn_1_47C(M642_MAIN *work);
int fn_1_594(M642_PLAYER *work);
void fn_1_5CC(void);
void fn_1_608(void);
BOOL fn_1_64C(void);
BOOL fn_1_698(void);
void fn_1_6E4(M642_SCOREDEF *def);
void fn_1_914(s32 no, s32 disp);
void fn_1_9FC(s32 no, s32 value);
s32 fn_1_A60(s32 no);
void fn_1_A90(M642_PLAYER *work);
BOOL fn_1_C14(M642_PLAYER *work);
M642_PLAYER *fn_1_CAC(s32 side);
void fn_1_D2C(void);
M642_ITEM *fn_1_D6C(s32 side, M642_ITEM *def);
void fn_1_E48(s32 side, M642_PLAYER *work);
void fn_1_105C(void);
void fn_1_108C(void);
void fn_1_10BC(M642_ITEM *item);
void fn_1_1108(M642_PLAYER *work, M642_ITEM *item);
void fn_1_11E4(s32 side, s32 tblNo);
void fn_1_1564(M642_EFFECT *eff);
BOOL fn_1_1660(s32 side, HuVecF *from, HuVecF *out, u32 flags);
int fn_1_1ABC(s32 side, s32 i, s32 j);
BOOL fn_1_1BC8(s32 side, HuVecF *from, HuVecF *out);
void fn_1_1F98(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF);
void fn_1_29BC(M642_PLAYER *work, int motNo, float shift, u32 attr);
float fn_1_2A38(HuVecF *a, HuVecF *b, float y);
void fn_1_2AEC(M642_PLAYER *work, s32 mode);
void fn_1_2AFC(M642_PLAYER *work);
u32 fn_1_2B08(M642_EFFECT *eff, u32 mask);
void fn_1_2B28(s32 side, float scale, HuVecF *pos, float yScale);
M642_EFFECT *fn_1_302C(s32 type);
void fn_1_30D8(M642_EFFECT *eff);
M642_EFFECT *fn_1_30EC(s32 side, HuVecF *pos);
void fn_1_3190(M642_EFFECT *eff);
void fn_1_31CC(OMOBJ *obj);
void fn_1_33D4(OMOBJ *obj);
void fn_1_37B4(OMOBJ *obj);
void fn_1_3A0C(OMOBJ *obj);
void fn_1_3AC4(OMOBJ *obj);
void fn_1_3CF8(OMOBJ *obj);
void fn_1_3ED8(OMOBJ *obj);
void fn_1_403C(OMOBJ *obj);
void fn_1_40DC(OMOBJ *obj);
void fn_1_4180(OMOBJ *obj);
void fn_1_42D0(OMOBJ *obj);
/* part 2 */
void fn_1_4460(OMOBJ *obj);
void fn_1_44A0(OMOBJ *obj);
void fn_1_486C(OMOBJ *obj);
void fn_1_48E4(OMOBJ *obj);
void fn_1_4A28(OMOBJ *obj);
void fn_1_4BBC(OMOBJ *obj);
void fn_1_4C60(OMOBJ *obj);
void fn_1_4E58(OMOBJ *obj);
void fn_1_4E5C(OMOBJ *obj);
void fn_1_4EC0(OMOBJ *obj);
void fn_1_4EC4(OMOBJ *obj);
void fn_1_5080(OMOBJ *obj);
void fn_1_51D4(OMOBJ *obj);
void fn_1_5564(OMOBJ *obj);
void fn_1_577C(OMOBJ *obj);
void fn_1_5A84(OMOBJ *obj);
void fn_1_5F5C(OMOBJ *obj);
void fn_1_6268(OMOBJ *obj);
void fn_1_645C(OMOBJ *obj);
void fn_1_64B0(OMOBJ *obj);
void fn_1_65F0(OMOBJ *obj);
void fn_1_6788(OMOBJ *obj);
void fn_1_68A0(OMOBJ *obj);
void fn_1_68F0(OMOBJ *obj);
void fn_1_6A74(OMOBJ *obj);
void fn_1_6E64(OMOBJ *obj);
void fn_1_6F6C(OMOBJ *obj);
void fn_1_7018(OMOBJ *obj);
void fn_1_74B4(OMOBJ *obj);
void fn_1_7558(OMOBJ *obj);
void fn_1_7708(OMOBJ *obj);
void fn_1_7878(s32 playerNo, s16 coin);
s16 fn_1_7890(void);
void fn_1_78A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
s16 fn_1_7D1C(M642_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M642_PARPARAM *param);
BOOL fn_1_7F68(M642_PARDEF *def);
void fn_1_8024(OMOBJ *obj, M642_MDLTBL *tbl);
void fn_1_82D4(M642_PARDEF *tbl);
void fn_1_8440(M642_ANIMDEF *tbl);
OMOBJ *fn_1_84D8(M642_MDLTBL *tbl);
M642_PARDEF *fn_1_8568(M642_PARDEF *tbl);
M642_ANIMDEF *fn_1_859C(M642_ANIMDEF *tbl);
void fn_1_85D0(M642_NODE *node);
M642_POOL *fn_1_8618(u8 *buf, s32 size, s32 itemSize);
void *fn_1_86B0(M642_POOL *pool);
void fn_1_8724(M642_POOL *pool, void *data);
void *fn_1_8794(M642_POOL *pool);
void *fn_1_87D0(M642_POOL *pool, void *data);
BOOL fn_1_8814(M642_KEYTRACK **list, s32 time);
void fn_1_8870(M642_KEYTRACK **tracks, s32 time, s32 no, float *out);
float fn_1_89E8(float a, float b, float t);
void fn_1_89F8(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_8A50(HuVecF *in, HuVecF *out);
void fn_1_8BA8(Mtx mtx, s32 camBit);
s16 fn_1_8E68(HuVecF *pos, s32 camBit, float min, float max);
int fn_1_8F9C(HuVecF *pos, s32 camBit, float min, float max, s32 seNo);
int fn_1_9008(HuVecF *pos, float min, float max, s32 seNo);
int fn_1_9120(s32 seNo);
s32 fn_1_9150(u32 max, s32 num, s32 *tbl);
M642_MDLTBL *fn_1_91EC(s32 no);
M642_PARDEF *fn_1_9250(s32 no);
M642_ANIMDEF *fn_1_92B4(void);
s16 fn_1_92D4(void);

extern OMOBJMAN *lbl_1_bss_0;
extern M642_MAIN *lbl_1_bss_2C;
extern M642_PLAYER *lbl_1_bss_1C[4];
extern M642_STAGE *lbl_1_bss_18;
extern M642_CAMERA *lbl_1_bss_14;
extern void *lbl_1_bss_10;
extern M642_EFFMAN *lbl_1_bss_C;
extern void *lbl_1_bss_8;

#endif
