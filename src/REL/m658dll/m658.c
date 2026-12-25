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
    u16 no;

    if (playerP->motNo != motNo) {
        CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[motNo], start, end, attr);
        no = motNo;
        playerP->motNo = no;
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
/* Part 2's types and declarations (fn_1_3BC0 on). */
#include "game/hsfex.h"

typedef struct M658EffUnused_s {
    u32 unk0[16];
} M658_EFFUNUSED;

typedef struct M658ParParam_s {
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
} M658_PARPARAM;

typedef struct M658ParDef_s {
    u32 attr;
    s32 dataNum;
    s32 maxCnt;
    s32 blendMode;
    s32 mdlId;
    ANIMDATA *anim;
    u32 unk18;
} M658_PARDEF;

typedef struct M658AnimDef_s {
    s32 dataNum;
    ANIMDATA *anim;
} M658_ANIMDEF;

typedef struct M658Key_s {
    s32 time;
    float *value;
} M658_KEY;

typedef struct M658KeyTrack_s {
    s16 type;
    s16 num;
    u32 unk4;
    M658_KEY *key;
} M658_KEYTRACK;

typedef struct M658TimeObj_s {
    u32 unk0;
    s16 time;
} M658_TIMEOBJ;

extern unsigned int CharSeTable[];
extern unsigned int CharVoiceSeTable[];

void fn_1_3F14(OMOBJ *obj);
void fn_1_402C(OMOBJ *obj);
void fn_1_4208(OMOBJ *obj);
void fn_1_4268(OMOBJ *obj);
void fn_1_4390(OMOBJ *obj);
void fn_1_465C(OMOBJ *obj);
void fn_1_46B4(OMOBJ *obj);
void fn_1_4918(OMOBJ *obj);
void fn_1_4A24(OMOBJ *obj);
void fn_1_4A98(OMOBJ *obj);
void fn_1_4B24(OMOBJ *obj);
void fn_1_4D1C(OMOBJ *obj);
void fn_1_4DAC(OMOBJ *obj);
void fn_1_4E50(OMOBJ *obj);
void fn_1_4FCC(OMOBJ *obj);
void fn_1_506C(OMOBJ *obj);
void fn_1_533C(OMOBJ *obj);
void fn_1_5370(OMOBJ *obj);
void fn_1_55FC(OMOBJ *obj);
s16 fn_1_5770(void);
void fn_1_5780(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_5EFC(OMOBJ *obj, M658_MDLDEF *tbl);
M658_POOL *fn_1_65E8(u8 *buf, s32 size, s32 itemSize);
void *fn_1_6680(M658_POOL *pool);
void *fn_1_6764(M658_POOL *pool);
void *fn_1_67A0(M658_POOL *pool, void *data);
float fn_1_69B8(float a, float b, float t);
void fn_1_69C8(HuVecF *a, HuVecF *b, float t, HuVecF *out);
float fn_1_6A78(float a, float b, float t);
s32 fn_1_6B58(HuVecF *in, HuVecF *out);
s8 *fn_1_6F70(s32 mdlId);
void fn_1_7244(s32 mdlId, char *objName, s32 dstMdlId);
s32 fn_1_72D0(u32 max, s32 num, u32 *tbl);
void fn_1_736C(HuVecF *pos, s32 seNo);

void fn_1_3BC0(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    MGACTOR_PARAM param = { 0 };
    HuVecF pos;
    s32 camBit;
    s32 actFlag;
    s32 playerNo;

    camBit = 1;
    actFlag = 0x32;
    playerNo = work->playerNo;
    memset(work, 0, sizeof(M658_PLAYER));
    work->playerNo = playerNo;
    work->flags |= 2;
    work->oldFlags |= 2;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = playerNo;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = (int)work;
    param.narrowHook = NULL;
    param.correctHook = fn_1_1B58;
    work->player = MgPlayerCreate(work->playerNo, &param, 2, camBit, actFlag, lbl_1_data_38);
    work->timer = 0;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->side = fn_1_730(work);
    work->mode = 1;
    work->unk14 = 0;
    work->comF = GwPlayerConf[work->playerNo].type;
    work->comDif = GwPlayerConf[work->playerNo].comDif;
    work->comTimer = 0;
    work->colorBuf = fn_1_6F70(work->player->actor->mdlId);
    work->player->omObj->work[0] = (u32)work->colorBuf;
    MgPlayerComStkOn(work->player);
    MgPlayerModeFuncSet(work->player, lbl_1_data_44C);
    MgActorColMaskSet(work->player->actor, 1);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    CharEffectLayerSet(lbl_1_bss_14);
    fn_1_1158(work);
    pos = work->pos;
    pos.x += lbl_1_data_24C.x;
    pos.y += lbl_1_data_24C.y;
    pos.z += lbl_1_data_24C.z;
    Hu3DLLightCreateV(work->player->actor->mdlId, &pos, &lbl_1_data_258, &lbl_1_data_264[fn_1_5770()]);
    if (work->comF) {
        work->comParam = &lbl_1_data_7C[work->comDif];
        work->unk78 = work->comParam->unk4 / 6;
        work->unk7C = work->unk78;
        work->unk7E = work->unk7C;
        work->unk72 = 1;
    }
    work->timer = 0;
    fn_1_140(obj, fn_1_3F14);
}

void fn_1_3F14(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    MGACTOR *actor = work->player->actor;

    work->oldFlags = work->flags;
    work->flags &= ~2;
    switch (work->mode) {
        case 1:
            fn_1_402C(obj);
            break;
        case 2:
            fn_1_4208(obj);
            break;
        case 3:
            fn_1_4268(obj);
            break;
        case 4:
            fn_1_4390(obj);
            break;
        case 5:
            fn_1_465C(obj);
            break;
        case 6:
            fn_1_46B4(obj);
            break;
        case 7:
            fn_1_4918(obj);
            break;
        case 8:
            fn_1_4A24(obj);
            break;
        case 9:
            fn_1_4A98(obj);
            break;
        case 10:
            fn_1_4B24(obj);
            break;
        case 11:
            fn_1_4D1C(obj);
            break;
        case 12:
            fn_1_4DAC(obj);
            break;
        case 13:
            fn_1_4E50(obj);
            break;
    }
}

void fn_1_402C(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    M658_EFFECT *effect;
    HuVecF pos;
    HuVecF scale;
    float t;

    if (work->timer == 0) {
        fn_1_1040(lbl_1_data_1E4[work->side][work->round], 0, &pos);
        effect = fn_1_1F04(1);
        if (effect) {
            Hu3DModelPosSetV(effect->mdlId, &pos);
        }
        work->player->actor->gravity = 150.0f;
        work->rotY = 0.0f;
        fn_1_736C(&pos, 0x82D);
    }
    work->timer++;
    if (work->timer >= 20) {
        t = (work->timer - 20) / 20.0f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        scale.x = fn_1_69B8(0.0f, 1.0f, t);
        scale.y = fn_1_69B8(1.5f, 1.0f, t);
        scale.z = fn_1_69B8(0.0f, 1.0f, t);
        Hu3DModelScaleSetV(work->player->actor->mdlId, &scale);
    }
}

void fn_1_4208(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    MgPlayerComStkOff(work->player);
    work->flags |= 1;
    work->mode = 3;
    fn_1_1D14(work, 3);
}

void fn_1_4268(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (!(work->flags & 1)) {
        if (work->player->mode == 0) {
            MgPlayerComStkOn(work->player);
            fn_1_1D14(work, 8);
        }
        return;
    }
    if (work->comF) {
        MgPlayerPadSet(work->player, 0, 0, 0, 0);
        fn_1_4FCC(obj);
    }
    if (work->flags & 8) {
        work->flags &= ~8;
        work->comMode = 0;
        fn_1_1D14(work, 7);
    } else if ((work->flags & 4) && work->player->mode != 5) {
        work->flags &= ~4;
        work->comMode = 0;
        if (work->round >= 4) {
            fn_1_EB0(work);
        }
        fn_1_1D14(work, 4);
    }
}

void fn_1_4390(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    M658_EFFECT *effect;
    HuVecF pos;
    HuVecF scale;
    float t;

    if (work->timer == 0) {
        if (work->flags & 0x40) {
            MgPlayerComStkOn(work->player);
            fn_1_1D14(work, 8);
            return;
        }
        fn_1_1040(lbl_1_data_1E4[work->side][work->round], 0, &pos);
        effect = fn_1_1F04(0);
        Hu3DModelPosSetV(effect->mdlId, &pos);
        work->player->actor->gravity = 0.0f;
        if (work->side == 0) {
            fn_1_736C(&pos, 0x82B);
        } else {
            fn_1_736C(&pos, 0x82C);
        }
    }
    work->timer++;
    if (work->timer >= 20) {
        t = (work->timer - 20) / 20.0f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        scale.x = fn_1_69B8(1.0f, 0.0f, t);
        scale.y = fn_1_69B8(1.0f, 1.5f, t);
        scale.z = fn_1_69B8(1.0f, 0.0f, t);
        Hu3DModelScaleSetV(work->player->actor->mdlId, &scale);
        if (1.0f == t) {
            if (!(work->flags & 0x40)) {
                work->round++;
            }
            fn_1_1040(lbl_1_data_1E4[work->side][work->round], 1, &pos);
            MgActorPosSet(work->player->actor, &pos);
            fn_1_1D14(work, 5);
            if (work->round >= 5) {
                fn_1_1500(work->side, 6);
                work->timer = 120;
            } else if (work->flags & 0x40) {
                work->timer = 120;
            }
        }
    }
}

void fn_1_465C(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    work->timer--;
    if (work->timer <= 0) {
        fn_1_1D14(work, 6);
    }
}

void fn_1_46B4(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    M658_EFFECT *effect;
    HuVecF pos;
    HuVecF scale;
    float t;

    if (work->timer == 0) {
        fn_1_1040(lbl_1_data_1E4[work->side][work->round], 0, &pos);
        effect = fn_1_1F04(1);
        Hu3DModelPosSetV(effect->mdlId, &pos);
        if (work->round < 5) {
            fn_1_1500(work->side, 3);
        }
        work->player->actor->gravity = 150.0f;
        work->rotY = 0.0f;
        if (work->side == 0) {
            fn_1_736C(&pos, 0x82D);
        } else {
            fn_1_736C(&pos, 0x82E);
        }
    }
    work->timer++;
    if (work->timer >= 20) {
        t = (work->timer - 20) / 20.0f;
        if (t >= 1.0f) {
            t = 1.0f;
        }
        scale.x = fn_1_69B8(0.0f, 1.0f, t);
        scale.y = fn_1_69B8(1.5f, 1.0f, t);
        scale.z = fn_1_69B8(0.0f, 1.0f, t);
        Hu3DModelScaleSetV(work->player->actor->mdlId, &scale);
        if (1.0f == t) {
            if (work->round >= 5) {
                fn_1_1D14(work, 8);
            } else {
                if (work->flags & 1) {
                    MgPlayerComStkOff(work->player);
                }
                fn_1_1D14(work, 3);
            }
        }
    }
}

void fn_1_4918(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    HuVecF pos;

    if (work->timer == 0) {
        work->effect = fn_1_1F04(2);
        work->effect->parentMdlId = work->player->actor->mdlId;
        work->effect->hookName = CharModelItemHookGet(work->player->charNo, 2, 4);
        MgPlayerModeSet(work->player, 10);
        MgActorPosGet(work->player->actor, &pos);
        if (work->side == 0) {
            fn_1_736C(&pos, 0x833);
        } else {
            fn_1_736C(&pos, 0x834);
        }
    }
    work->timer++;
    if (work->player->mode != 10) {
        fn_1_1FEC(work->effect);
        if (work->flags & 1) {
            MgPlayerComStkOff(work->player);
        }
        fn_1_1D14(work, 3);
    }
}

void fn_1_4A24(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->timer == 0) {
        MgPlayerComStkOn(work->player);
        fn_1_1C98(work, 0, 5.0f, 0x40000001);
        work->timer++;
    }
}

void fn_1_4A98(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->timer == 0) {
        work->player->actor->gravity = 0.0f;
        MgPlayerComStkOn(work->player);
        fn_1_1C98(work, 0, 5.0f, 0x40000001);
        work->timer++;
    }
}

void fn_1_4B24(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF rot;
    float t;

    if (work->timer == 0) {
        MgPlayerDespawn(work->player);
        fn_1_1C98(work, 1, 5.0f, 0x40000001);
    }
    Hu3DModelPosGet(work->player->actor->mdlId, &work->pos);
    fn_1_7244(lbl_1_bss_38->obj[8]->mdlId[0], "658_NOW-END", work->player->actor->mdlId);
    Hu3DModelPosGet(work->player->actor->mdlId, &pos);
    work->timer++;
    t = work->timer / 15.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    work->rotY = fn_1_6A78(0.0f, 180.0f, t);
    rot.x = 0.0f;
    rot.y = work->rotY;
    rot.z = 0.0f;
    Hu3DModelRotSetV(work->player->actor->mdlId, &rot);
    if (180.0f == work->rotY && pos.x == work->pos.x && pos.z == work->pos.z) {
        fn_1_1C98(work, 0, 4.0f, 0x40000001);
    }
}

void fn_1_4D1C(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->timer == 0) {
        MgPlayerComStkOn(work->player);
        work->rotY = 0.0f;
        MgActorRotYSet(work->player->actor, work->rotY);
        fn_1_1C98(work, 13, 5.0f, 0);
        work->timer++;
    }
}

void fn_1_4DAC(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->timer == 0) {
        work->rotY = 0.0f;
        MgActorRotYSet(work->player->actor, work->rotY);
        fn_1_1C98(work, 10, 0.0f, 0x40000001);
        Hu3DMotionAttrSet(work->player->omObj->mtnId[10], 1);
        work->timer++;
    }
}

void fn_1_4E50(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF dir;
    float t;

    if (work->timer == 0) {
        VECSubtract(&work->posEnd, &work->posStart, &dir);
        work->rotYEnd = 180.0 * (atan2(-dir.x, dir.y) / 3.141592653589793);
        work->rotX = 0.0f;
    }
    Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, work->rotX, work->rotYEnd);
    work->rotX += 5.0f;
    t = work->timer / 240.0f;
    if (t >= 1.0f) {
        t = 1.0f;
    }
    fn_1_69C8(&work->posStart, &work->posEnd, t, &pos);
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    work->timer++;
}

void fn_1_4FCC(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->comTimer != 0) {
        work->comTimer--;
    }
    switch (work->comMode) {
        case 0:
            fn_1_506C(obj);
            break;
        case 1:
            fn_1_533C(obj);
            break;
        case 2:
            fn_1_5370(obj);
            break;
        case 3:
            break;
    }
    work->unk7A++;
}

void fn_1_506C(OMOBJ *obj)
{
    M658_PLAYER *work;
    s32 time;
    s32 jumpF;
    s32 rnd;
    s32 ofsA;
    s32 lastF;
    s32 rate;
    s32 ofs;
    s32 ofsB;
    s32 ofsC;
    s32 old;

    work = obj->data;
    time = fn_1_1AA0(work->side, work->round) - 45;
    if (time < 0) {
        return;
    }
    work->flags &= ~0x30;
    jumpF = FALSE;
    lastF = FALSE;
    ofs = time + lbl_1_bss_24->goal[work->side].wait;
    if (work->unk7A >= work->unk7E - ofs) {
        work->unk72++;
        if (work->unk72 > 1) {
            jumpF = TRUE;
        }
        if (work->unk7A >= work->unk7E) {
            lastF = TRUE;
        }
    }
    if (work->round == 4 && work->unk7A >= work->unk7C - ofs && work->unk72 != 0) {
        jumpF = TRUE;
    }
    if (!jumpF) {
        rnd = frandmod(50) + frandmod(50);
        rate = work->comParam->unk8;
        jumpF = rnd <= rate;
        if (work->unk72 == 0) {
            jumpF = FALSE;
        }
    }
    if (work->round == 4 && work->unk72 == 1 && work->unk7A < work->comParam->unk0 - ofs) {
        jumpF = FALSE;
    }
    if (jumpF == TRUE) {
        work->comTimer = time;
        work->comMode = 1;
        if (work->unk72 != 0) {
            work->unk72--;
        }
        old = work->unk7C;
        work->unk7C = work->unk78 * (work->round + 2);
        work->unk7E = old;
        return;
    }
    ofsA = lbl_1_bss_24->goal[work->side].wait;
    ofsB = lbl_1_bss_24->goal[work->side].no;
    ofsC = lbl_1_bss_24->goal[work->side].dir;
    switch (fn_1_72D0(100, 1, (u32 *)lbl_1_data_F4)) {
        case 0:
            time += ofsA;
            work->flags |= 0x10;
            break;
        case 1:
            time += frandmod(5);
            work->flags |= 0x20;
            break;
        case 2:
            time -= ofsA;
            break;
        case 3:
            time += ofsA;
            break;
    }
    work->comTimer = time;
    work->comMode = 1;
}

void fn_1_533C(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->comTimer <= 0) {
        work->comTimer = 13;
        work->comMode = 2;
    }
}

void fn_1_5370(OMOBJ *obj)
{
    M658_PLAYER *work = obj->data;

    if (work->comTimer > 3 && !(work->flags & 0x10)) {
        MgPlayerPadSet(work->player, 0, 0, 0x100, 0x100);
    }
    if (work->comTimer <= 0) {
        if (!(work->flags & 0x30)) {
            MgPlayerPadSet(work->player, 0, 0, 0x100, 0);
        }
        if (work->flags & 0x30) {
            work->comMode = 0;
        } else {
            work->comMode = 3;
        }
    }
}

void fn_1_5430(OMOBJ *obj)
{
    M658_EFFMAN *work = obj->data;
    M658_EFFUNUSED unused = { 0 };
    s32 i;
    M658_EFFDEF *def;
    void *buf;
    s32 j;
    M658_EFFECT *item;
    s32 size;

    memset(work, 0, sizeof(M658_EFFMAN));
    for (i = 0;; i++) {
        def = &lbl_1_data_494[i];
        if (def->func == NULL) {
            break;
        }
        size = ((def->size + 8) * def->num) + 0x10;
        buf = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        work->list[i].pool = fn_1_65E8(buf, size, def->size);
        work->list[i].pre = def->pre;
        work->list[i].func = def->func;
        work->num = 0;
        for (j = 0; j < def->num; j++) {
            item = fn_1_6680(work->list[i].pool);
            if (item != NULL) {
                def->func(item, 0);
                work->num++;
            }
        }
    }
    fn_1_140(obj, fn_1_55FC);
}

void fn_1_55FC(OMOBJ *obj)
{
    M658_EFFMAN *work;
    s32 unused;
    s32 i;
    M658_EFFECT *item;
    void *pool;
    M658_EFFLIST *list;

    work = obj->data;
    unused = 15;
    for (i = 0;; i++) {
        list = &work->list[i];
        if (list->func == NULL) {
            break;
        }
        if (list->pre) {
            list->pre();
        }
        pool = list->pool;
        for (item = fn_1_6764(pool); item; item = fn_1_67A0(pool, item)) {
            if (item->flags & 2) {
                list->func(item, 1);
                item->flags &= ~3;
            }
            if (item->flags & 1) {
                list->func(item, 3);
                list->func(item, 4);
                item->time++;
            }
        }
    }
}

void fn_1_571C(s32 playerNo, s16 mgCoin)
{
    if (_CheckFlag(FLAG_MG_PRACTICE)) {
        return;
    }
    GwPlayer[playerNo].mgCoinBonus = mgCoin;
}

s16 fn_1_5770(void)
{
    return GwMgTime;
}

void fn_1_5780(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M658_PARPARAM *param;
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
        data->color.r = fn_1_69B8(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_69B8(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_69B8(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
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

s16 fn_1_5BFC(M658_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M658_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M658_PARPARAM *work;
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

void fn_1_5E48(M658_MDLDEF *tbl, s32 *mdlNum, s32 *motNum)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M658_MDLDEF *def;
    s32 unused;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        unused = 0;
        if (def->type == 9) {
            break;
        }
        switch (def->type) {
            case 0:
            case 2:
                mdlCnt += def->linkNum + 1;
                break;
            case 3:
                mdlCnt++;
                motCnt++;
                break;
            case 1:
            case 8:
                if (def->parent >= 0) {
                    motCnt++;
                }
                /* fall through: retail's jump table shows a statement here that compiled to nothing */
            case 4:
            case 5:
            case 6:
                ASSERT(def->type != 9);
            case 7:
                break;
        }
    }
    *mdlNum = mdlCnt;
    *motNum = motCnt;
}

void fn_1_5EFC(OMOBJ *obj, M658_MDLDEF *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M658_MDLDEF *def;
    void *data;
    s32 linkId;
    s32 motId;
    s32 j;
    s32 mdlId;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->type == 9) {
            break;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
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
                for (j = 0; j < def->linkNum; j++) {
                    linkId = Hu3DModelLink(mdlId);
                    obj->mdlId[mdlCnt++] = linkId;
                    if (def->type == 2) {
                        Hu3DModelAttrSet(linkId, 1);
                    }
                }
                if (def->linkNum > 0) {
                    Hu3DModelAttrSet(mdlId, 1);
                    obj->work[0] |= 1;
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
            case 8:
                if (def->parent < 0) {
                    break;
                }
                linkId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(linkId, data);
                switch (def->type) {
                    case 1:
                        if (Hu3DData[linkId].motId < 0) {
                            Hu3DMotionSet(linkId, motId);
                        }
                        break;
                    case 8:
                        if (Hu3DMotionShapeIDGet(linkId) < 0) {
                            Hu3DMotionSet(linkId, motId);
                            Hu3DMotionShapeSet(linkId, motId);
                        }
                        break;
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(linkId, def->attr);
                }
                obj->mtnId[motCnt++] = motId;
                /* fall through: retail's jump table shows a statement here that compiled to nothing */
            case 4:
            case 5:
            case 6:
                ASSERT(def->type != 9);
            case 7:
                break;
        }
    }
}

void fn_1_6180(M658_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M658_PARDEF *def;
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
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M658_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M658_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_5780);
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

void fn_1_62EC(M658_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M658_ANIMDEF *def;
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

OMOBJ *fn_1_6384(M658_MDLDEF *tbl)
{
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    fn_1_5E48(tbl, &mdlNum, &motNum);
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    obj->stat |= 0x100;
    fn_1_5EFC(obj, tbl);
    return obj;
}

void fn_1_6414(OMOBJ *obj)
{
    s32 i;

    if (obj != NULL) {
        for (i = obj->mdlcnt - 1; i >= 0; i--) {
            Hu3DModelKill(obj->mdlId[i]);
        }
        for (i = obj->mtncnt - 1; i >= 0; i--) {
            Hu3DMotionKill(obj->mtnId[i]);
        }
        omDelObjEx(lbl_1_bss_0, obj);
    }
}

M658_PARDEF *fn_1_64B4(M658_PARDEF *tbl)
{
    fn_1_6180(tbl);
    return tbl;
}

M658_ANIMDEF *fn_1_64E8(M658_ANIMDEF *tbl)
{
    fn_1_62EC(tbl);
    return tbl;
}

void fn_1_651C(OMOBJ *obj, s32 dispF)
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

void fn_1_65A0(M658_NODE *node)
{
    M658_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M658_POOL *fn_1_65E8(u8 *buf, s32 size, s32 itemSize)
{
    M658_POOL *pool;
    M658_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M658_POOL *)buf;
    buf += sizeof(M658_POOL);
    size -= sizeof(M658_POOL);
    while (size > 0) {
        node = (M658_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M658_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_6680(M658_POOL *pool)
{
    M658_NODE *node;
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
    data += sizeof(M658_NODE);
    return data;
}

void fn_1_66F4(M658_POOL *pool, void *data)
{
    M658_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M658_NODE);
    node = (M658_NODE *)p;
    fn_1_65A0(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_6764(M658_POOL *pool)
{
    M658_NODE *node;
    M658_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M658_NODE);
}

void *fn_1_67A0(M658_POOL *pool, void *data)
{
    M658_NODE *node;
    M658_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M658_NODE);
}

BOOL fn_1_67E4(M658_TIMEOBJ **list, s32 time)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_6840(M658_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M658_KEYTRACK *track;
    M658_KEY *key;
    M658_KEY *prev;
    M658_KEY *next;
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
                out[j] = fn_1_69B8(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_69B8(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_69C8(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

float fn_1_6A20(HuVecF *vec)
{
    return 180.0 * atan2(vec->x, vec->z) / 3.141592653589793;
}

float fn_1_6A78(float a, float b, float t)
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
    return start + diff * t;
}

s32 fn_1_6B58(HuVecF *in, HuVecF *out)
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

void fn_1_6CB0(Mtx mtx, s32 camBit)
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
    fn_1_6B58(&dir, &dir);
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

s8 *fn_1_6F70(s32 mdlId)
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

void fn_1_7048(s32 mdlId, s8 *buf)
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

void fn_1_70F8(s32 mdlId, s8 *buf, float scale)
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
        mat->color[0] = *p * scale;
        p++;
        mat->color[1] = *p * scale;
        p++;
        mat->color[2] = *p * scale;
        p++;
    }
}

void fn_1_7244(s32 mdlId, char *objName, s32 dstMdlId)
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

s32 fn_1_72D0(u32 max, s32 num, u32 *tbl)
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

void fn_1_736C(HuVecF *pos, s32 seNo)
{
    s16 vol;
    s32 camBit;
    s16 pan;
    HuVecF pos2D;
    float t;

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
    vol = 127;
    HuAudFXPlayVolPan(seNo, vol, pan);
}

void fn_1_7468(s32 seNo)
{
    HuAudFXPlayVolPan(seNo, 127, 64);
}

s32 fn_1_7498(s16 charNo, s32 seNo)
{
    if (omSysExitReq) {
        return 0;
    }
    if (seNo < 0x23D) {
        seNo -= 0xB1;
        seNo += CharSeTable[charNo];
    } else {
        seNo -= 0x23D;
        seNo += CharVoiceSeTable[charNo];
    }
    return HuAudFXPlay(seNo);
}

M658_MDLDEF lbl_1_data_5E8[] = {
    { 0x750023, 3, 0, 0, -1 },
    { 0x750024, 3, 0, 0, -1 },
    { 0x750025, 3, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_628[] = {
    { 0x750014, 0, 0, 0, -1 },
    { 0x750015, 0, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_658[] = {
    { 0x750000, 2, 0, 0, -1 },
    { 0x750001, 2, 0, 0, -1 },
    { 0x750002, 2, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_698[] = {
    { 0x750003, 0, 0, 0, -1 },
    { 0x750004, 0, 0, 0, -1 },
    { 0x750005, 1, 0, 0, 0 },
    { 0x750006, 1, 0, 0, 0 },
    { 0x750007, 1, 0, 0, 0 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_6F8[] = {
    { 0x75000A, 0, 0, 10, -1 },
    { 0x75000B, 1, 0, 0, 0 },
    { 0x75000C, 1, 0, 0, 0 },
    { 0x75000D, 1, 0, 0, 0 },
    { 0x75000E, 1, 0, 0, 0 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_758[] = {
    { 0x75000F, 0, 0, 1, -1 },
    { 0x750010, 1, 0, 0, 0 },
    { 0x750011, 1, 0, 0, 0 },
    { 0x750012, 1, 0, 0, 0 },
    { 0x750013, 1, 0, 0, 0 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_7B8[] = {
    { 0x750008, 0, 0, 0, -1 },
    { 0x750009, 0, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_7E8[] = {
    { 0x750016, 0, 0, 0, -1 },
    { 0x750017, 0, 0, 0, -1 },
    { 0x750018, 1, 0, 0, 0 },
    { 0x750019, 1, 0, 0, 1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_838[] = {
    { 0x75001A, 0, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_858[] = {
    { 0x75001B, 0, 0, 2, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_878[] = {
    { 0x75001C, 0, 0, 2, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_898[] = {
    { 0x75001E, 0, 0, 0, -1 },
    { 0x75001F, 1, 0, 0, 0 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_8C8[] = {
    { 0x750020, 0, 0, 0, -1 },
    { 0x750021, 1, 0, 0, 0 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_8F8[] = {
    { 0x75001D, 0, 0, 2, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF lbl_1_data_918[] = {
    { 0x750022, 0, 0, 0, -1 },
    { 0, 9, 0, -1, -1 },
};

M658_MDLDEF *lbl_1_data_938[] = {
    lbl_1_data_6F8,
    lbl_1_data_758,
    lbl_1_data_698,
    lbl_1_data_658,
    lbl_1_data_7B8,
    lbl_1_data_858,
    lbl_1_data_8F8,
    lbl_1_data_878,
    lbl_1_data_628,
    lbl_1_data_5E8,
    lbl_1_data_898,
    lbl_1_data_8C8,
    lbl_1_data_918,
    lbl_1_data_7E8,
    lbl_1_data_838,
};

M658_MDLDEF *fn_1_753C(s32 no)
{
    return lbl_1_data_938[no];
}
/* @@END@@ */
