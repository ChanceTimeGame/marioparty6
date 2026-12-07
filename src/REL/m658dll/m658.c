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
#include "game/mgscore.h"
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

typedef struct M658Node_s {
    struct M658Node_s *prev;
    struct M658Node_s *next;
} M658_NODE;

/* An item pool (fn_1_65E8 and on). */
typedef struct M658Pool_s {
    M658_NODE *used;
    M658_NODE *free;
    u32 unk8[2];
} M658_POOL;

/* An object's model/motion definition table (lbl_1_data_5E8 and on). */
typedef struct M658MdlDef_s {
    s32 dataNum;
    s32 type;
    s32 attr;
    s16 linkNum;
    s16 parent;
} M658_MDLDEF;

/* The COM timing of a round (lbl_1_data_7C). */
typedef struct M658ComParam_s {
    u32 unk0;
    u32 unk4;
    s32 unk8;
} M658_COMPARAM;

/* An effect item (fn_1_2000 and its siblings); size 0x40. */
typedef struct M658Effect_s M658_EFFECT;
typedef void (*M658_EFFFUNC)(M658_EFFECT *eff, int msg);

struct M658Effect_s {
    u16 flags;
    s16 time;
    s16 unk4;
    HU3D_MODELID mdlId;
    u8 unk8[0x38 - 0x8];
    int parentMdlId;
    char *hookName;
};

/* One entry of the effect table lbl_1_data_494. */
typedef struct M658EffDef_s {
    void (*pre)(void);
    M658_EFFFUNC func;
    u32 size;
    s32 num;
} M658_EFFDEF;

/* One effect type of the effect manager. */
typedef struct M658EffList_s {
    M658_POOL *pool;
    void (*pre)(void);
    M658_EFFFUNC func;
} M658_EFFLIST;

/* The effect manager (lbl_1_bss_18, fn_1_5430); size 0x5C. */
typedef struct M658EffMan_s {
    u32 unk0;
    M658_EFFLIST list[7];
    s32 num;
} M658_EFFMAN;

/* A player's work (fn_1_3BC0 and on); size 0x84. */
typedef struct M658Player_s {
    u16 flags; /* 0x00 */
    u16 oldFlags; /* 0x02 */
    s16 comF; /* 0x04 */
    s8 mode; /* 0x06 */
    s8 modeOld; /* 0x07 */
    u32 unk8; /* 0x08 */
    int timer; /* 0x0C */
    MGPLAYER *player; /* 0x10 */
    s16 unk14; /* 0x14 */
    s16 playerNo; /* 0x16 */
    s16 charNo; /* 0x18 */
    s8 side; /* 0x1A */
    s8 slot; /* 0x1B */
    int round; /* 0x1C */
    HuVecF pos; /* 0x20 */
    int motNo; /* 0x2C */
    float rotYBase; /* 0x30 */
    float rotY; /* 0x34 */
    float rotX; /* 0x38 */
    float rotYEnd; /* 0x3C */
    HuVecF posStart; /* 0x40 */
    HuVecF posEnd; /* 0x4C */
    u8 unk58[0x10];
    M658_EFFECT *effect; /* 0x68 */
    s8 *colorBuf; /* 0x6C */
    s16 comDif; /* 0x70 */
    s16 unk72; /* 0x72 */
    s16 comMode; /* 0x74 */
    s16 comTimer; /* 0x76 */
    s16 unk78; /* 0x78 */
    s16 unk7A; /* 0x7A */
    s16 unk7C; /* 0x7C */
    s16 unk7E; /* 0x7E */
    M658_COMPARAM *comParam; /* 0x80 */
} M658_PLAYER;

/* A goal: a row of five lamps and the goal model; size 0x16. */
typedef struct M658Goal_s {
    s16 mode;
    s16 time;
    s16 no;
    s16 dir;
    s16 wait;
    HU3D_MODELID mdlId[6];
} M658_GOAL;

/* The stage work (fn_1_3940); size 0x8C. */
typedef struct M658Stage_s {
    s16 unk0;
    s8 num[4];
    s16 unk6;
    M658_PLAYER *player[4][4];
    M658_GOAL goal[2];
    int mdlCnt;
    HU3D_MODELID colMdlId[4];
    int colMdlNum;
    M658_EFFECT *eff[2];
} M658_STAGE;

/* The game work (fn_1_2828); size 0x84. */
typedef struct M658Main_s {
    s16 time;
    s16 mode;
    s16 subMode;
    s16 unk6;
    OMOBJ *obj[14];
    u32 unk40;
    u32 unk44;
    int side[4];
    M658_PLAYER *winner;
    M658_PLAYER *loser;
    M658_PLAYER *list[4];
    int listNum;
    s16 hookBit;
    s16 hookOn;
    s16 unk78[2];
    int hookStep;
    int hookTbl;
} M658_MAIN;

/* The camera work (fn_1_358C); size 0x60. */
typedef struct M658Camera_s {
    s16 mode;
    s16 time;
    u8 unk4[0xC];
    HuVecF pos;
    HuVecF target;
    u8 unk28[0x60 - 0x28];
} M658_CAMERA;

/* The light work (fn_1_34E0); size 0x10. */
typedef struct M658Light_s {
    s16 unk0;
    s16 mode;
    u8 unk4[8];
    int lightId;
} M658_LIGHT;

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func);
void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
void ObjectSetup(void);
void fn_1_264(void);
void fn_1_288(s16 mode, s16 frameNo);
void fn_1_2BC(s16 mode, s16 frameNo);
void fn_1_31C(s16 mode, s16 frameNo);
void fn_1_320(s16 mode, s16 frameNo);
void fn_1_34C(s16 mode, s16 frameNo);
void fn_1_3C4(s16 mode, s16 frameNo);
void fn_1_3F8(s16 mode, s16 frameNo);
void fn_1_3FC(s16 mode, s16 frameNo);
void fn_1_400(s16 mode, s16 frameNo);
void fn_1_404(MGPLAYER *player);
void fn_1_61C(M658_MAIN *work);
int fn_1_730(M658_PLAYER *work);
void fn_1_768(void);
void fn_1_7A4(void);
BOOL fn_1_C38(void);
BOOL fn_1_C84(void);
BOOL fn_1_CD0(void);
BOOL fn_1_D40(void);
void fn_1_D8C(void);
void fn_1_EB0(M658_PLAYER *work);
void fn_1_EF4(int type);
void fn_1_1040(int no, int mode, HuVecF *pos);
void fn_1_1158(M658_PLAYER *work);
void fn_1_12CC(M658_STAGE *work, HU3D_MODELID mdlId);
void fn_1_12EC(int no);
void fn_1_1500(int no, int mode);
void fn_1_1574(int no, int dispOn);
void fn_1_162C(int no);
int fn_1_1AA0(int no, int lampNo);
void fn_1_1B58(MGACTOR *actor, int param);
void fn_1_1C54(int mode);
void fn_1_1C98(M658_PLAYER *work, int motNo, float shift, u32 attr);
void fn_1_1D14(M658_PLAYER *work, int mode);
void fn_1_1D3C(M658_PLAYER *work);
void fn_1_1D50(void);
void fn_1_1D94(int on);
void fn_1_1DC4(int tbl);
void fn_1_1E18(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF);
M658_EFFECT *fn_1_1F04(int type);
void fn_1_1FEC(M658_EFFECT *eff);
void fn_1_2000(M658_EFFECT *eff, int mode);
void fn_1_2188(M658_EFFECT *eff, int mode);
void fn_1_2310(M658_EFFECT *eff, int mode);
void fn_1_24F0(M658_EFFECT *eff, int mode);
void fn_1_260C(M658_EFFECT *eff, int mode);
void fn_1_2728(M658_EFFECT *eff, int mode);
void fn_1_2828(OMOBJ *obj);
void fn_1_2A58(OMOBJ *obj);
void fn_1_2AF4(OMOBJ *obj);
void fn_1_2BB4(OMOBJ *obj);
void fn_1_2DAC(OMOBJ *obj);
void fn_1_31E8(OMOBJ *obj);
void fn_1_3294(OMOBJ *obj);
void fn_1_33CC(OMOBJ *obj);
void fn_1_34E0(OMOBJ *obj);
void fn_1_3578(OMOBJ *obj);
void fn_1_358C(OMOBJ *obj);
void fn_1_3684(OMOBJ *obj);
void fn_1_3714(OMOBJ *obj);
void fn_1_380C(OMOBJ *obj);
void fn_1_385C(OMOBJ *obj);
void fn_1_3860(OMOBJ *obj);
void fn_1_3940(OMOBJ *obj);
void fn_1_3B94(OMOBJ *obj);
/* part 2 */
void fn_1_3BC0(OMOBJ *obj);
void fn_1_5430(OMOBJ *obj);
void fn_1_571C(s32 playerNo, s16 coin);
OMOBJ *fn_1_6384(M658_MDLDEF *tbl);
void fn_1_6414(OMOBJ *obj);
void *fn_1_6764(M658_POOL *pool);
void *fn_1_67A0(M658_POOL *pool, void *data);
void fn_1_7048(s32 mdlId, s8 *buf);
void fn_1_70F8(s32 mdlId, s8 *buf, float scale);
void fn_1_7244(s32 mdlId, char *objName, s32 dstMdlId);
void fn_1_736C(HuVecF *pos, s32 seNo);
void fn_1_7468(s32 seNo);
M658_MDLDEF *fn_1_753C(s32 no);

static inline void PlayerSetMotion(MGPLAYER *playerP, u16 motNo, float start, float end, u32 attr)
{
    if (playerP->motNo != motNo) {
        CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[motNo], start, end, attr);
        playerP->motNo = motNo;
    }
}

MGSEQ_PARAM lbl_1_data_0 = {
    300, MGSEQ_TIMER_BOTTOM,
    fn_1_288, fn_1_2BC, fn_1_31C, fn_1_320, fn_1_34C, fn_1_3C4, fn_1_3F8, fn_1_3FC, fn_1_400
};
s32 lbl_1_data_28[2] = { -1, 0 };
int lbl_1_data_30 = 2;
int lbl_1_data_34 = 4;
unsigned int lbl_1_data_38[] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x01), DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38), DATANUM(DATA_mariomot, 0x08), DATANUM(DATA_mariomot, 0x0A),
    DATANUM(DATA_mariomot, 0x09), DATANUM(DATA_mariomot, 0x55), DATANUM(DATA_mariomot, 0x1E),
    DATANUM(DATA_mario, 0x20), DATANUM(DATA_mariomot, 0x28), DATANUM(DATA_mariomot, 0x16),
    DATANUM(DATA_mariomot, 0x16), 0
};
M658_COMPARAM lbl_1_data_7C[4] = {
    { 5400, 7200, 60 },
    { 3600, 5400, 60 },
    { 3000, 4200, 60 },
    { 2100, 2700, 60 },
};
HuVecF lbl_1_data_AC[6] = {
    { 1400.0f, 0.0f, -1000.0f },
    { -1400.0f, 700.0f, -1000.0f },
    { 1400.0f, 200.0f, -1000.0f },
    { -1400.0f, 700.0f, -1000.0f },
    { -1400.0f, -300.0f, -1000.0f },
    { 1400.0f, 200.0f, -1000.0f },
};
s32 lbl_1_data_F4[5] = { 60, 20, 10, 10, -1 };
char *lbl_1_data_1A4[16] = {
    "658-1P-1", "658-1P-2", "658-1P-3", "658-1P-4", "658-1P-5",
    "658-2P-1", "658-2P-2", "658-2P-3", "658-2P-4", "658-2P-5",
    "658-gole", "658ENDNEW", "658-EFF2-1", "658-EFF2-2", "658-EFF03", "658-Rocket2"
};
s32 lbl_1_data_1E4[2][6] = {
    { 0, 1, 2, 3, 4, 10 },
    { 5, 6, 7, 8, 9, 10 },
};
float lbl_1_data_214[6] = { 0.0f, 2000.0f, 2000.0f, 0.0f, -1.0f, -1.0f };
s32 lbl_1_data_22C = -1;
HuVecF lbl_1_data_230 = { 0.0f, 200.0f, 0.0f };
HuVecF lbl_1_data_23C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_248 = { 255, 255, 210, 255 };
HuVecF lbl_1_data_24C = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_258 = { 0.0f, 0.0f, -1.0f };
GXColor lbl_1_data_264[2] = { { 255, 255, 255, 0 }, { 242, 234, 255, 0 } };
s32 lbl_1_data_26C[6][20] = {
    { 1, 0, 2, 0, 3, 0 },
    { 4, 0 },
};
MGPLAYER_MODE_FUNC lbl_1_data_44C[MGPLAYER_MODE_MAX] = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    fn_1_404, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
M658_EFFDEF lbl_1_data_494[7] = {
    { NULL, fn_1_2000, sizeof(M658_EFFECT), 2 },
    { NULL, fn_1_2188, sizeof(M658_EFFECT), 2 },
    { NULL, fn_1_2310, sizeof(M658_EFFECT), 2 },
    { NULL, fn_1_24F0, sizeof(M658_EFFECT), 1 },
    { NULL, fn_1_260C, sizeof(M658_EFFECT), 1 },
    { NULL, fn_1_2728, sizeof(M658_EFFECT), 1 },
    { NULL, NULL, 0, 0 },
};

/* .bss is laid out in reverse definition order */
M658_MAIN *lbl_1_bss_38;
M658_PLAYER *lbl_1_bss_28[4];
M658_STAGE *lbl_1_bss_24;
M658_LIGHT *lbl_1_bss_20;
M658_CAMERA *lbl_1_bss_1C;
M658_EFFMAN *lbl_1_bss_18;
int lbl_1_bss_14;
int lbl_1_bss_10;
int lbl_1_bss_C;
int lbl_1_bss_8;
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
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowMultiCreate(15.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(16, 16, 16, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.3f, 3);
    }
    HuPrcChildCreate(fn_1_264, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_264(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_288(s16 mode, s16 frameNo)
{
    lbl_1_data_28[0] = -1;
    fn_1_768();
    MgSeqModeNext();
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    if (fn_1_C38() && lbl_1_data_28[0] == -1 && WipeCheck() == 0) {
        lbl_1_data_28[0] = HuAudSStreamPlay(0x57);
    }
}

void fn_1_31C(s16 mode, s16 frameNo)
{
}

void fn_1_320(s16 mode, s16 frameNo)
{
    if (fn_1_C84()) {
        MgSeqModeNext();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 100);
        lbl_1_data_28[0] = -1;
    }
    MgSeqModeChangeOff();
    if (fn_1_CD0()) {
        MgSeqModeChangeOn();
        MgSeqModeNext();
    }
}

void fn_1_3C4(s16 mode, s16 frameNo)
{
    MgSeqModeChangeOff();
    if (fn_1_D40()) {
        MgSeqModeChangeOn();
        MgSeqModeNext();
    }
}

void fn_1_3F8(s16 mode, s16 frameNo)
{
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
}

void fn_1_400(s16 mode, s16 frameNo)
{
}

#pragma dont_inline reset
void fn_1_404(MGPLAYER *player)
{
    float scale;
    int time;

    switch (player->subMode) {
        case 0:
            MgPlayerComStkOn(player);
            PlayerSetMotion(player, 11, 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            player->timer = 90.0f;
            player->subMode = 1;
            break;
        case 1:
            player->timer -= 1.0f;
            if (player->timer == 70.0f) {
                omVibrate(player->playerNo, 30, 4, 4);
            }
            time = player->timer;
            if (time % 4 == 0) {
                if (time % 8 == 0) {
                    scale = 1.0f;
                } else {
                    scale = 0.0f;
                }
                fn_1_70F8(player->actor->mdlId, (s8 *)player->omObj->work[0], scale);
            }
            if (player->timer > 0.0f) {
                break;
            }
            fn_1_7048(player->actor->mdlId, (s8 *)player->omObj->work[0]);
            MgPlayerModeSet(player, 0);
            PlayerSetMotion(player, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            break;
    }
}

#pragma dont_inline on

void fn_1_61C(M658_MAIN *work)
{
    s32 num[4];
    s32 i;
    s32 team;

    if (lbl_1_bss_38 != NULL) {
        for (i = 0; i < 4; i++) {
            num[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            team = GwPlayerConf[i].grpNo;
            lbl_1_bss_38->side[i] = team;
            num[team]++;
        }
        if (num[0] != 1 || num[1] != 1) {
            lbl_1_bss_38->side[0] = 0;
            lbl_1_bss_38->side[1] = 1;
            lbl_1_bss_38->side[2] = 2;
            lbl_1_bss_38->side[3] = 2;
        }
    }
}

int fn_1_730(M658_PLAYER *work)
{
    if (lbl_1_bss_38 == NULL) {
        return;
    }
    return lbl_1_bss_38->side[work->playerNo];
}

void fn_1_768(void)
{
    lbl_1_bss_38 = fn_1_A0(100, sizeof(M658_MAIN), fn_1_2828);
}

void fn_1_7A4(void)
{
    s32 unused = 0;

    if (lbl_1_bss_38 != NULL) {
        fn_1_1500(0, 0);
        fn_1_1500(1, 0);
        fn_1_6414(lbl_1_bss_38->obj[7]);
        fn_1_6414(lbl_1_bss_38->obj[6]);
        fn_1_6414(lbl_1_bss_38->obj[11]);
        fn_1_6414(lbl_1_bss_38->obj[10]);
        fn_1_6414(lbl_1_bss_38->obj[5]);
        fn_1_6414(lbl_1_bss_38->obj[1]);
        fn_1_6414(lbl_1_bss_38->obj[0]);
        fn_1_6414(lbl_1_bss_38->obj[2]);
        fn_1_6414(lbl_1_bss_38->obj[4]);
        lbl_1_bss_38->obj[5] = NULL;
        lbl_1_bss_38->obj[10] = NULL;
        lbl_1_bss_38->obj[11] = NULL;
        lbl_1_bss_38->obj[6] = NULL;
        lbl_1_bss_38->obj[7] = NULL;
        lbl_1_bss_38->obj[2] = NULL;
        lbl_1_bss_38->obj[0] = NULL;
        lbl_1_bss_38->obj[1] = NULL;
        lbl_1_bss_38->obj[4] = NULL;
        lbl_1_bss_38->obj[12] = fn_1_6384(fn_1_753C(12));
        lbl_1_bss_38->obj[13] = fn_1_6384(fn_1_753C(13));
        fn_1_1F04(5);
        fn_1_1C54(4);
        Hu3DMotionTimeSet(lbl_1_bss_38->obj[8]->mdlId[0], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_38->obj[8]->mdlId[0], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_38->obj[8]->mdlId[1], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_38->obj[8]->mdlId[1], 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_38->obj[13]->mdlId[0], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_38->obj[13]->mdlId[0], 1.0f);
        Hu3DMotionTimeSet(lbl_1_bss_38->obj[13]->mdlId[1], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_38->obj[13]->mdlId[1], 1.0f);
        Hu3DModelAttrReset(lbl_1_bss_38->winner->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_1D14(lbl_1_bss_38->winner, 12);
        if (lbl_1_bss_38->loser) {
            MgPlayerColDisable(lbl_1_bss_38->loser->player->actor);
            lbl_1_bss_38->loser->posStart = lbl_1_data_AC[0];
            lbl_1_bss_38->loser->posEnd = lbl_1_data_AC[1];
            Hu3DModelPosSetV(lbl_1_bss_38->loser->player->actor->mdlId, &lbl_1_bss_38->loser->posStart);
            fn_1_1C98(lbl_1_bss_38->loser, 0, 0.0f, HU3D_MOTATTR_LOOP);
            fn_1_1D14(lbl_1_bss_38->loser, 0);
        }
    }
}

BOOL fn_1_C38(void)
{
    if (lbl_1_bss_38 == NULL) {
        return FALSE;
    }
    return lbl_1_bss_38->mode == 1;
}

BOOL fn_1_C84(void)
{
    if (lbl_1_bss_38 == NULL) {
        return FALSE;
    }
    return lbl_1_bss_38->mode == 3;
}

BOOL fn_1_CD0(void)
{
    if (lbl_1_bss_38 == NULL) {
        return FALSE;
    }
    return lbl_1_bss_38->mode == 5 || lbl_1_bss_38->mode == 4;
}

BOOL fn_1_D40(void)
{
    if (lbl_1_bss_38 == NULL) {
        return FALSE;
    }
    return lbl_1_bss_38->mode == 6;
}

void fn_1_D8C(void)
{
    s32 i;

    if (lbl_1_bss_38->listNum == 1) {
        lbl_1_bss_38->winner = lbl_1_bss_38->list[0];
    } else {
        i = frandmod(lbl_1_bss_38->listNum);
        if (i >= lbl_1_bss_38->listNum) {
            i = 0;
        }
        lbl_1_bss_38->winner = lbl_1_bss_38->list[i];
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_38->winner != lbl_1_bss_28[i]) {
            lbl_1_bss_38->loser = lbl_1_bss_28[i];
            break;
        }
    }
}

void fn_1_EB0(M658_PLAYER *work)
{
    lbl_1_bss_38->list[lbl_1_bss_38->listNum] = work;
    lbl_1_bss_38->listNum++;
}

void fn_1_EF4(int type)
{
    s32 i;
    s32 j;

    switch (type) {
        case 0:
            lbl_1_bss_C = 0;
            lbl_1_bss_10 = 0;
            lbl_1_bss_14 = 0;
            break;
        case 1:
            lbl_1_bss_C = 3;
            lbl_1_bss_10 = 4;
            lbl_1_bss_14 = 5;
            break;
    }
    Hu3DModelLayerSet(lbl_1_bss_38->obj[2]->mdlId[1], lbl_1_bss_C);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            Hu3DModelLayerSet(lbl_1_bss_24->goal[i].mdlId[j], lbl_1_bss_10);
        }
    }
    CharEffectLayerSet(lbl_1_bss_14);
}

void fn_1_1040(int no, int mode, HuVecF *pos)
{
    HSF_OBJECT *hsfObj = NULL;

    if (lbl_1_bss_24 != NULL) {
        hsfObj = Hu3DModelObjPtrGet(lbl_1_bss_38->obj[2]->mdlId[1], lbl_1_data_1A4[no]);
        pos->x = hsfObj->mesh.base.pos.x;
        pos->y = hsfObj->mesh.base.pos.y;
        pos->z = hsfObj->mesh.base.pos.z;
        if (mode == 1) {
            if (no == 10) {
                hsfObj = Hu3DModelObjPtrGet(lbl_1_bss_38->obj[2]->mdlId[1], "658-gole-height");
            } else {
                hsfObj = Hu3DModelObjPtrGet(lbl_1_bss_38->obj[2]->mdlId[1], "658-1P-height");
            }
            pos->y = hsfObj->mesh.base.pos.y;
        }
    }
}

void fn_1_1158(M658_PLAYER *work)
{
    HuVecF pos;
    HuVecF scale;
    s32 unused = 0;
    s32 no;
    s32 team;
    s32 slot;

    no = (work->side == 0) ? 0 : 5;
    if (lbl_1_bss_24 != NULL) {
        team = work->side;
        slot = lbl_1_bss_24->num[team];
        lbl_1_bss_24->player[team][slot] = work;
        fn_1_1040(no, 1, &pos);
        work->rotYBase = 0.0f;
        work->pos = pos;
        work->slot = slot;
        scale.x = 0.0f;
        scale.y = 1.5f;
        scale.z = 0.0f;
        Hu3DModelScaleSetV(work->player->actor->mdlId, &scale);
        MgActorPosSet(work->player->actor, &pos);
        MgActorRotYSet(work->player->actor, work->rotYBase);
        lbl_1_bss_24->num[team]++;
    }
}

void fn_1_12CC(M658_STAGE *work, HU3D_MODELID mdlId)
{
    work->colMdlId[work->colMdlNum] = mdlId;
    work->colMdlNum++;
}

void fn_1_12EC(int no)
{
    M658_GOAL *goal;
    s32 i;
    HuVecF pos;

    if (lbl_1_bss_24 != NULL) {
        goal = &lbl_1_bss_24->goal[no];
        for (i = 0; i < 5; i++) {
            goal->mdlId[i] = lbl_1_bss_38->obj[0]->mdlId[lbl_1_bss_24->mdlCnt + 1];
            fn_1_1040(lbl_1_data_1E4[no][i], 0, &pos);
            Hu3DModelPosSetV(goal->mdlId[i], &pos);
            Hu3DMotionSet(goal->mdlId[i], 0);
            Hu3DModelLayerSet(goal->mdlId[i], lbl_1_bss_10);
            lbl_1_bss_24->mdlCnt++;
        }
        goal->mdlId[i] = lbl_1_bss_38->obj[1]->mdlId[1];
        fn_1_1040(lbl_1_data_1E4[no][i], 0, &pos);
        Hu3DModelPosSetV(goal->mdlId[i], &pos);
        Hu3DMotionSet(goal->mdlId[i], 0);
        Hu3DModelLayerSet(goal->mdlId[i], lbl_1_data_34);
        goal->dir = -1;
        goal->time = 0;
        goal->no = 0;
        goal->mode = 1;
        goal->wait = 58;
        Hu3DMotionSet(goal->mdlId[goal->no], 2);
    }
}

void fn_1_1500(int no, int mode)
{
    M658_GOAL *goal;

    if (lbl_1_bss_24 != NULL) {
        goal = &lbl_1_bss_24->goal[no];
        if (goal->mode != 7) {
            if (mode != 3) {
                goal->time = 0;
            } else {
                goal->time = goal->wait;
            }
            goal->mode = mode;
        }
    }
}

void fn_1_1574(int no, int dispOn)
{
    s32 i;
    M658_GOAL *goal;
    s32 mdlId;

    if (lbl_1_bss_24 != NULL) {
        goal = &lbl_1_bss_24->goal[no];
        for (i = 0; i < 5; i++) {
            mdlId = goal->mdlId[i];
            if (dispOn) {
                Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_162C(int no)
{
    M658_GOAL *goal;
    HuVecF pos;
    s32 lampNo;

    if (lbl_1_bss_24 == NULL) {
        return;
    }
    goal = &lbl_1_bss_24->goal[no];
    switch (goal->mode) {
        case 1:
            if (goal->time >= 58) {
                Hu3DMotionSet(goal->mdlId[goal->no], 3);
                goal->time = 0;
                goal->no++;
                if (goal->no > 4) {
                    goal->mode = 0;
                } else {
                    fn_1_1040(lbl_1_data_1E4[no][goal->no], 0, &pos);
                    if (no == 0) {
                        fn_1_736C(&pos, 0x82F);
                    } else {
                        fn_1_736C(&pos, 0x830);
                    }
                    Hu3DMotionSet(goal->mdlId[goal->no], 1);
                }
            }
            goal->time++;
            break;
        case 2:
            goal->time = 0;
            goal->no = 4;
            goal->mode = 3;
            Hu3DMotionSet(goal->mdlId[goal->no], 1);
            fn_1_1040(lbl_1_data_1E4[no][goal->no], 0, &pos);
            if (no == 0) {
                fn_1_736C(&pos, 0x82F);
            } else {
                fn_1_736C(&pos, 0x830);
            }
            break;
        case 3:
            goal->time++;
            if (goal->time >= goal->wait) {
                Hu3DMotionSet(goal->mdlId[goal->no], 3);
                goal->time = 0;
                goal->no += goal->dir;
                Hu3DMotionSet(goal->mdlId[goal->no], 1);
                fn_1_1040(lbl_1_data_1E4[no][goal->no], 0, &pos);
                if (no == 0) {
                    fn_1_736C(&pos, 0x82F);
                } else {
                    fn_1_736C(&pos, 0x830);
                }
                lampNo = goal->no;
                if (lampNo == 0 || lampNo == 4) {
                    goal->dir *= -1;
                }
            }
            break;
        case 4:
            if (goal->time == 0) {
                fn_1_1040(lbl_1_data_1E4[no][goal->no], 0, &pos);
                if (no == 0) {
                    fn_1_736C(&pos, 0x831);
                } else {
                    fn_1_736C(&pos, 0x832);
                }
            }
            if (goal->time % 2 == 0) {
                if (goal->time % 4 == 0) {
                    Hu3DMotionSet(goal->mdlId[goal->no], 0);
                } else {
                    Hu3DMotionSet(goal->mdlId[goal->no], 2);
                }
            }
            goal->time++;
            if (goal->time > 60) {
                fn_1_1500(no, 0);
                Hu3DMotionSet(goal->mdlId[goal->no], 2);
                if (goal->wait > 10) {
                    goal->wait -= 12;
                }
            }
            break;
        case 5:
            Hu3DMotionSet(goal->mdlId[goal->no], 3);
            fn_1_1500(no, 7);
            break;
        case 6:
            goal->time++;
            if (goal->time >= 5) {
                Hu3DMotionSet(goal->mdlId[goal->no], 3);
                goal->time = 0;
                goal->no++;
                if (goal->no > 5) {
                    goal->no = 0;
                }
                Hu3DMotionSet(goal->mdlId[goal->no], 1);
            }
            break;
        case 0:
            break;
    }
}

int fn_1_1AA0(int no, int lampNo)
{
    M658_GOAL *goal;
    s32 time;
    s32 cur;
    s32 dir;
    s32 next;
    s32 i;
    s32 wait;

    goal = &lbl_1_bss_24->goal[no];
    if (goal->time != 0) {
        return -1;
    }
    wait = goal->wait;
    time = 0;
    cur = goal->no;
    dir = goal->dir;
    for (i = 0; i < 10; i++) {
        next = cur + dir;
        if (next < 0 || next > 4) {
            dir *= -1;
        }
        next = cur + dir;
        if (cur == lampNo && time >= 45) {
            return time;
        }
        time += wait;
        cur = next;
    }
}

void fn_1_1B58(MGACTOR *actor, int param)
{
    M658_PLAYER *work = (M658_PLAYER *)param;

    work->flags |= 2;
    if ((work->flags & 1) && work->player->mode == MGPLAYER_MODE_HIPDROP && work->player->subMode == 2 && !(work->oldFlags & 2)) {
        MgPlayerComStkOn(work->player);
        omVibrate(work->player->playerNo, 20, 4, 4);
        if (work->round == lbl_1_bss_24->goal[work->side].no) {
            fn_1_1500(work->side, 4);
            work->flags |= 4;
        } else {
            work->flags |= 8;
        }
    }
}

void fn_1_1C54(int mode)
{
    if (lbl_1_bss_1C != NULL) {
        lbl_1_bss_1C->time = 0;
        lbl_1_bss_1C->mode = mode;
    }
}

void fn_1_1C98(M658_PLAYER *work, int motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

void fn_1_1D14(M658_PLAYER *work, int mode)
{
    if (work->mode != mode) {
        work->timer = 0;
        work->mode = work->modeOld = mode;
    }
}

void fn_1_1D3C(M658_PLAYER *work)
{
    work->timer = 0;
    work->mode = work->modeOld;
}

void fn_1_1D50(void)
{
    if (lbl_1_bss_38 != NULL) {
        lbl_1_bss_38->hookOn = 0;
        lbl_1_bss_38->hookTbl = 0;
    }
}

void fn_1_1D94(int on)
{
    if (lbl_1_bss_38 != NULL) {
        lbl_1_bss_38->hookOn = on;
    }
}

void fn_1_1DC4(int tbl)
{
    if (lbl_1_bss_38 != NULL) {
        lbl_1_bss_38->hookOn = 1;
        lbl_1_bss_38->hookTbl = tbl;
        lbl_1_bss_38->hookStep = 0;
    }
}

void fn_1_1E18(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 bit;
    s32 loop;

    if (lbl_1_bss_38->hookOn != 0) {
        lbl_1_bss_38->hookBit = 0;
        if (lagF != 0) {
            loop = 1;
            while (loop) {
                bit = lbl_1_data_26C[lbl_1_bss_38->hookTbl][lbl_1_bss_38->hookStep];
                switch (bit) {
                    default:
                        lbl_1_bss_38->hookBit |= 1 << bit;
                        break;
                    case 0:
                        loop = 0;
                        break;
                }
                lbl_1_bss_38->hookStep++;
            }
        }
    }
}

M658_EFFECT *fn_1_1F04(int type)
{
    M658_EFFECT *eff;
    M658_EFFLIST *effList;
    M658_POOL *pool;

    if (lbl_1_bss_18 == NULL) {
        return NULL;
    }
    effList = &lbl_1_bss_18->list[type];
    pool = effList->pool;
    for (eff = fn_1_6764(pool); eff; eff = fn_1_67A0(pool, eff)) {
        if (!(eff->flags & 1)) {
            eff->flags |= 1;
            eff->time = 0;
            effList->func(eff, 2);
            return eff;
        }
    }
    return NULL;
}

void fn_1_1FEC(M658_EFFECT *eff)
{
    eff->flags |= 2;
}

void fn_1_2000(M658_EFFECT *eff, int mode)
{
    switch (mode) {
        case 0:
            eff->mdlId = lbl_1_bss_38->obj[5]->mdlId[lbl_1_bss_18->num + 1];
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 2:
            Hu3DModelAttrReset(eff->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(eff->mdlId, 0.88f, 1.0f, 0.88f);
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
            Hu3DModelLayerSet(eff->mdlId, lbl_1_bss_14);
            break;
        case 3:
            if (Hu3DMotionEndCheck(eff->mdlId)) {
                Hu3DMotionTimeSet(eff->mdlId, 0.0f);
                Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
                Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_1FEC(eff);
            }
            break;
    }
}

void fn_1_2188(M658_EFFECT *eff, int mode)
{
    switch (mode) {
        case 0:
            eff->mdlId = lbl_1_bss_38->obj[7]->mdlId[lbl_1_bss_18->num + 1];
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 2:
            Hu3DModelAttrReset(eff->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelScaleSet(eff->mdlId, 0.88f, 1.0f, 0.88f);
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 1.0f);
            Hu3DModelLayerSet(eff->mdlId, lbl_1_bss_14);
            break;
        case 3:
            if (Hu3DMotionEndCheck(eff->mdlId)) {
                Hu3DMotionTimeSet(eff->mdlId, 0.0f);
                Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
                Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
                fn_1_1FEC(eff);
            }
            break;
    }
}

void fn_1_2310(M658_EFFECT *eff, int mode)
{
    HuVecF pos;

    switch (mode) {
        case 0:
            eff->mdlId = lbl_1_bss_38->obj[6]->mdlId[lbl_1_bss_18->num + 1];
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAmbSet(eff->mdlId, 2.0f, 2.0f, 2.0f);
            Hu3DModelScaleSet(eff->mdlId, 0.7f, 0.7f, 0.7f);
            break;
        case 2:
            Hu3DModelLayerSet(eff->mdlId, lbl_1_bss_C);
            Hu3DModelAttrReset(eff->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 2.0f);
            break;
        case 3:
            if (eff->hookName) {
                Hu3DModelObjPosGet(eff->parentMdlId, eff->hookName, &pos);
                Hu3DModelPosSetV(eff->mdlId, &pos);
            }
            break;
        case 1:
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
    }
}

void fn_1_24F0(M658_EFFECT *eff, int mode)
{
    HuVecF pos;

    switch (mode) {
        case 2:
            eff->mdlId = lbl_1_bss_38->obj[10]->mdlId[0];
            eff->parentMdlId = lbl_1_bss_38->obj[2]->mdlId[0];
            eff->hookName = lbl_1_data_1A4[12];
            Hu3DModelLayerSet(eff->mdlId, lbl_1_data_30);
        case 3:
            if (eff->hookName) {
                Hu3DModelObjPosGet(eff->parentMdlId, eff->hookName, &pos);
                Hu3DModelPosSetV(eff->mdlId, &pos);
            }
            break;
        case 1:
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 0:
            break;
    }
}

void fn_1_260C(M658_EFFECT *eff, int mode)
{
    HuVecF pos;

    switch (mode) {
        case 2:
            eff->mdlId = lbl_1_bss_38->obj[11]->mdlId[0];
            eff->parentMdlId = lbl_1_bss_38->obj[2]->mdlId[0];
            eff->hookName = lbl_1_data_1A4[13];
            Hu3DModelLayerSet(eff->mdlId, lbl_1_data_30);
        case 3:
            if (eff->hookName) {
                Hu3DModelObjPosGet(eff->parentMdlId, eff->hookName, &pos);
                Hu3DModelPosSetV(eff->mdlId, &pos);
            }
            break;
        case 1:
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 0:
            break;
    }
}

void fn_1_2728(M658_EFFECT *eff, int mode)
{
    switch (mode) {
        case 2:
            eff->mdlId = lbl_1_bss_38->obj[12]->mdlId[0];
            eff->parentMdlId = lbl_1_bss_38->obj[13]->mdlId[1];
            eff->hookName = lbl_1_data_1A4[14];
            Hu3DModelAttrSet(eff->mdlId, HU3D_MOTATTR_LOOP);
            Hu3DModelHookSet(eff->parentMdlId, eff->hookName, eff->mdlId);
            break;
        case 3:
            return;
        case 1:
            Hu3DMotionTimeSet(eff->mdlId, 0.0f);
            Hu3DMotionSpeedSet(eff->mdlId, 0.0f);
            Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
            break;
        case 0:
            break;
    }
}

void fn_1_2828(OMOBJ *obj)
{
    M658_MAIN *work;
    s32 j;
    s32 i;
    s32 num;

    work = obj->data;
    memset(work, 0, sizeof(M658_MAIN));
    fn_1_61C(work);
    for (i = 0; i <= 9; i++) {
        work->obj[i] = fn_1_6384(fn_1_753C(i));
    }
    Hu3DMotionSpeedSet(lbl_1_bss_38->obj[8]->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_38->obj[8]->mdlId[1], 0.0f);
    Hu3DMotionTimingHookSet(lbl_1_bss_38->obj[8]->mdlId[0], fn_1_1E18);
    Hu3DMotionTimingHookSet(lbl_1_bss_38->obj[8]->mdlId[1], fn_1_1E18);
    frandom(OSGetTick());
    lbl_1_bss_1C = fn_1_A0(10, sizeof(M658_CAMERA), fn_1_358C);
    lbl_1_bss_24 = fn_1_A0(10, sizeof(M658_STAGE), fn_1_3940);
    lbl_1_bss_20 = fn_1_A0(10, sizeof(M658_LIGHT), fn_1_34E0);
    num = 0;
    for (j = 0; j < 4; j++) {
        if (lbl_1_bss_38->side[j] < 2) {
            lbl_1_bss_28[num] = fn_1_A0(20, sizeof(M658_PLAYER), fn_1_3BC0);
            lbl_1_bss_28[num]->playerNo = j;
            num++;
        }
    }
    lbl_1_bss_18 = fn_1_A0(30, sizeof(M658_EFFMAN), fn_1_5430);
    work->mode = 1;
    fn_1_140(obj, fn_1_2A58);
}

void fn_1_2A58(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;

    switch (work->mode) {
        case 1:
            fn_1_2AF4(obj);
            break;
        case 2:
            fn_1_2BB4(obj);
            break;
        case 3:
            fn_1_2DAC(obj);
            break;
        case 4:
            fn_1_31E8(obj);
            break;
        case 5:
            fn_1_3294(obj);
            break;
        case 6:
            fn_1_33CC(obj);
            break;
        case 0:
            break;
    }
}

void fn_1_2AF4(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    s32 i;

    if (work->time == 0) {
        fn_1_1C54(1);
    }
    work->time++;
    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        fn_1_EF4(1);
        fn_1_1500(0, 2);
        fn_1_1500(1, 2);
        for (i = 0; i < 2; i++) {
            fn_1_1D14(lbl_1_bss_28[i], 2);
        }
        work->mode = 2;
    }
}

void fn_1_2BB4(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    M658_PLAYER *player[2];
    BOOL done[2];

    player[0] = lbl_1_bss_24->player[0][0];
    player[1] = lbl_1_bss_24->player[1][0];
    done[0] = player[0]->mode == 9;
    done[1] = player[1]->mode == 9;
    if (MgSeqModeGet() == MGSEQ_MODE_FINISH) {
        lbl_1_bss_24->player[0][0]->flags &= ~1;
        lbl_1_bss_24->player[1][0]->flags &= ~1;
        work->time = 0;
        work->mode = 4;
        MgSeqDrawSet();
        fn_1_1500(0, 5);
        fn_1_1500(1, 5);
    } else {
        if (lbl_1_bss_38->listNum != 0) {
            fn_1_D8C();
        }
        if (lbl_1_bss_38->winner) {
            fn_1_1500(lbl_1_bss_38->loser->side, 5);
            lbl_1_bss_38->loser->flags |= 0x40;
            lbl_1_bss_38->winner->flags &= ~1;
            lbl_1_bss_38->loser->flags &= ~1;
            work->time = 0;
            work->mode = 3;
        }
    }
}

void fn_1_2DAC(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    s32 unused = 0;
    M658_PLAYER *player[2];

    player[0] = lbl_1_bss_24->player[0][0];
    player[1] = lbl_1_bss_24->player[1][0];
    switch (work->subMode) {
        case 0:
            if (lbl_1_bss_38->winner->mode == 8) {
                Hu3DMotionSet(lbl_1_bss_38->obj[2]->mdlId[0], lbl_1_bss_38->obj[2]->mtnId[2]);
                Hu3DMotionSpeedSet(lbl_1_bss_38->obj[8]->mdlId[0], 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_38->obj[8]->mdlId[0], 0.0f);
                fn_1_7468(0x835);
                fn_1_1DC4(0);
                work->time = 0;
                work->subMode++;
            }
            break;
        case 1:
            work->time++;
            if (work->time == 220) {
                fn_1_7468(0x836);
            } else if (work->time == 250) {
                Hu3DModelAttrSet(lbl_1_bss_38->winner->player->actor->mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_38->winner->rotY = 180.0f;
                MgActorRotYSet(lbl_1_bss_38->winner->player->actor, lbl_1_bss_38->winner->rotY);
                lbl_1_bss_38->obj[10] = fn_1_6384(fn_1_753C(10));
                lbl_1_bss_38->obj[11] = fn_1_6384(fn_1_753C(11));
                lbl_1_bss_24->eff[0] = fn_1_1F04(3);
                lbl_1_bss_24->eff[1] = fn_1_1F04(4);
                fn_1_7468(0x837);
                work->subMode++;
            } else if (lbl_1_bss_38->hookBit & 2) {
                fn_1_1D14(lbl_1_bss_38->winner, 10);
            } else if (lbl_1_bss_38->hookBit & 4) {
            }
            break;
        case 2:
            if (Hu3DMotionTimeGet(lbl_1_bss_38->obj[2]->mdlId[0]) < 400.0f) {
                break;
            }
            WipeCreate(WIPE_MODE_OUT, 0, 120);
            work->time = 120;
            MgSeqWinnerSet(lbl_1_bss_38->winner->charNo, -1, -1, -1);
            fn_1_571C(lbl_1_bss_38->winner->playerNo, 10);
            work->subMode++;
            break;
        case 3:
            work->time--;
            if (work->time <= 0) {
                fn_1_1FEC(lbl_1_bss_24->eff[0]);
                fn_1_1FEC(lbl_1_bss_24->eff[1]);
                Hu3DModelAttrReset(lbl_1_bss_38->winner->player->actor->mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_38->winner->rotY = 0.0f;
                MgActorRotYSet(lbl_1_bss_38->winner->player->actor, lbl_1_bss_38->winner->rotY);
                work->subMode = 0;
                work->time = 0;
                work->mode = 5;
            }
            break;
    }
}

void fn_1_31E8(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    s32 unused = 0;
    M658_PLAYER *player[2];

    player[0] = lbl_1_bss_24->player[0][0];
    player[1] = lbl_1_bss_24->player[1][0];
    switch (work->subMode) {
        case 0:
            work->time = 210;
            work->subMode++;
            break;
        case 1:
            work->time--;
            if (work->time == 0) {
                work->subMode = 0;
                work->time = 0;
                work->mode = 6;
            }
            break;
    }
}

void fn_1_3294(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    s32 unused = 0;

    switch (work->subMode) {
        case 0:
            fn_1_7A4();
            fn_1_7468(0x838);
            WipeCreate(WIPE_MODE_IN, 5, 120);
            work->time = 90;
            work->subMode++;
            break;
        case 1:
            fn_1_7244(lbl_1_bss_38->obj[13]->mdlId[1], lbl_1_data_1A4[15], lbl_1_bss_38->winner->player->actor->mdlId);
            work->time--;
            if (work->time == 0) {
                CharFXPlay(lbl_1_bss_38->winner->player->charNo, 0x241);
                fn_1_1D14(lbl_1_bss_38->loser, 13);
                work->subMode = 0;
                work->time = 0;
                work->mode = 6;
            }
            break;
    }
}

void fn_1_33CC(OMOBJ *obj)
{
    M658_MAIN *work = obj->data;
    M658_PLAYER *player[2];

    player[0] = lbl_1_bss_24->player[0][0];
    player[1] = lbl_1_bss_24->player[1][0];
    if (lbl_1_bss_38->winner != NULL) {
        fn_1_7244(lbl_1_bss_38->obj[13]->mdlId[1], lbl_1_data_1A4[15], lbl_1_bss_38->winner->player->actor->mdlId);
    }
    if (MgSeqModeGet() == MGSEQ_MODE_WINNER && lbl_1_bss_38->winner == NULL && work->subMode == 0) {
        fn_1_1D14(player[0], 11);
        fn_1_1D14(player[1], 11);
        work->subMode++;
    }
}

void fn_1_34E0(OMOBJ *obj)
{
    M658_LIGHT *work = obj->data;

    work->lightId = Hu3DGLightCreateV(&lbl_1_data_230, &lbl_1_data_23C, &lbl_1_data_248);
    Hu3DGLightPointSet(work->lightId, 400.0f, 1.0f, GX_DA_GENTLE);
    work->mode = 0;
    fn_1_140(obj, fn_1_3578);
}

void fn_1_3578(OMOBJ *obj)
{
    M658_LIGHT *work;

    work = obj->data;
}

void fn_1_358C(OMOBJ *obj)
{
    M658_CAMERA *work = obj->data;
    s16 camBit;

    memset(work, 0, sizeof(M658_CAMERA));
    camBit = 1;
    Hu3DCameraCreate(camBit);
    Hu3DCameraPerspectiveSet(camBit, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(camBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->time = 0;
    fn_1_140(obj, fn_1_3684);
}

void fn_1_3684(OMOBJ *obj)
{
    M658_CAMERA *work = obj->data;

    switch (work->mode) {
        case 1:
            fn_1_3714(obj);
            break;
        case 2:
            fn_1_380C(obj);
            break;
        case 3:
            fn_1_385C(obj);
            break;
        case 4:
            fn_1_3860(obj);
            break;
        case 5:
            break;
    }
}

void fn_1_3714(OMOBJ *obj)
{
    M658_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (work->time == 0) {
        Hu3DCameraMotionStart(lbl_1_bss_38->obj[9]->mdlId[0], 1);
    }
    work->time++;
    Hu3DCameraPosGet(1, &pos, &up, &target);
    work->target = target;
    work->pos = pos;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
    if (Hu3DMotionEndCheck(lbl_1_bss_38->obj[9]->mdlId[0])) {
        work->time = 0;
        work->mode = 2;
    }
}

void fn_1_380C(OMOBJ *obj)
{
    M658_CAMERA *work = obj->data;

    if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        work->time = 0;
        work->mode = 3;
    }
}

void fn_1_385C(OMOBJ *obj)
{
}

void fn_1_3860(OMOBJ *obj)
{
    M658_CAMERA *work = obj->data;
    HuVecF pos;
    HuVecF up;
    HuVecF target;

    if (work->time == 0) {
        Hu3DCameraMotionOff(lbl_1_bss_38->obj[9]->mdlId[0]);
        Hu3DCameraMotionStart(lbl_1_bss_38->obj[9]->mdlId[1], 1);
    }
    work->time++;
    Hu3DCameraPosGet(1, &pos, &up, &target);
    work->target = target;
    work->pos = pos;
    Hu3DCameraPosSetV(1, &pos, &up, &target);
}

void fn_1_3940(OMOBJ *obj)
{
    M658_STAGE *work = obj->data;
    s32 unused = 0;
    COL_ATTRPARAM attrParam;
    struct {
        s32 unk[8];
    } unkTbl = { 0, 0, 0, 0, 0, 0, 0, 0 };
    HuVecF pos;
    s32 i;

    memset(work, 0, sizeof(M658_STAGE));
    for (i = 0; i < 2; i++) {
        fn_1_12EC(i);
    }
    Hu3DModelAttrSet(lbl_1_bss_38->obj[4]->mdlId[0], HU3D_MOTATTR_LOOP);
    fn_1_1040(10, 0, &pos);
    Hu3DModelPosSetV(lbl_1_bss_38->obj[1]->mdlId[1], &pos);
    fn_1_12CC(work, lbl_1_bss_38->obj[3]->mdlId[0]);
    fn_1_12CC(work, lbl_1_bss_38->obj[3]->mdlId[1]);
    fn_1_12CC(work, lbl_1_bss_38->obj[3]->mdlId[2]);
    MgActorColMapInit(work->colMdlId, 3, 40);
    MgActorColAttrParamGet(&attrParam, 1);
    attrParam.yDeviate = 0.0f;
    MgActorColAttrParamSet(&attrParam, 1);
    Hu3DModelLayerSet(lbl_1_bss_38->obj[2]->mdlId[0], lbl_1_bss_8);
    Hu3DModelLayerSet(lbl_1_bss_38->obj[2]->mdlId[1], lbl_1_bss_C);
    Hu3DModelAttrSet(lbl_1_bss_38->obj[4]->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_38->obj[4]->mdlId[1], HU3D_MOTATTR_SHAPE_LOOP);
    fn_1_140(obj, fn_1_3B94);
}

void fn_1_3B94(OMOBJ *obj)
{
    fn_1_162C(0);
    fn_1_162C(1);
}

/* @@PART2@@ */
/* @@END@@ */
