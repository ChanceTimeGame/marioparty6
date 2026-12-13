/* @@HEAD@@ */
/* Provisional HEAD of part 2 (fn_1_4460 on): part 1 owns the real one. */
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
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

#pragma dont_inline on

typedef struct M642Node_s {
    struct M642Node_s *prev;
    struct M642Node_s *next;
} M642_NODE;

typedef struct M642Pool_s {
    M642_NODE *used;
    M642_NODE *free;
    u32 unk8[2];
} M642_POOL;

typedef struct M642Key_s {
    s32 time;
    float value[3];
} M642_KEY;

typedef struct M642KeyTrack_s {
    s16 type;
    s16 num;
    s16 len;
    M642_KEY *key;
} M642_KEYTRACK;

typedef struct M642CamView_s {
    HuVecF pos; /* 0x00 */
    HuVecF target; /* 0x0C */
    struct M642Player_s *focus; /* 0x18 */
} M642_CAMVIEW;

/* The camera work (lbl_1_bss_14). */
typedef struct M642Camera_s {
    s16 mode; /* 0x00 */
    s16 time; /* 0x02 */
    u8 unk4[0xC];
    M642_CAMVIEW view[2]; /* 0x10 */
} M642_CAMERA;

/* A player's work (fn_1_51D4 and on). */
typedef struct M642Player_s {
    u16 flags; /* 0x00 */
    s16 comF; /* 0x02 */
    s8 mode; /* 0x04 */
    s8 modeNext; /* 0x05 */
    s32 seNo; /* 0x08 */
    s32 time; /* 0x0C */
    MGPLAYER *player; /* 0x10 */
    s16 unk14; /* 0x14 */
    s16 playerNo; /* 0x16 */
    s16 charNo; /* 0x18 */
    s8 side; /* 0x1A */
    s8 slot; /* 0x1B */
    HuVecF pos; /* 0x1C */
    s32 unk28; /* 0x28 */
    float gravity; /* 0x2C */
    HuVecF vel; /* 0x30 */
    HuVecF stick; /* 0x3C */
    float rotYEnd; /* 0x48 */
    float rotY; /* 0x4C */
    HuVecF posStart; /* 0x50 */
    HuVecF posEnd; /* 0x5C */
    s16 dif; /* 0x68 */
    s16 comMode; /* 0x6A */
    s16 comTime; /* 0x6C */
    s16 comWait; /* 0x6E */
    s32 jumpNum; /* 0x70 */
    HuVecF comStick; /* 0x74 */
    HuVecF comTarget; /* 0x80 */
    s32 *comTbl; /* 0x8C */
} M642_PLAYER;

/* The stage work (lbl_1_bss_18, fn_1_4EC4). */
typedef struct M642Stage_s {
    u8 unk0[0x18];
    u8 buf[2][0xE10]; /* 0x18 */
    M642_POOL *pool[2]; /* 0x1C38 */
    u8 unk1C40[0x1EC8 - 0x1C40];
    s32 unk1EC8; /* 0x1EC8 */
    u8 unk1ECC[0x1ED4 - 0x1ECC];
    float range[2][2]; /* 0x1ED4 */
    u8 unk1EE4[4];
    s32 effNum; /* 0x1EE8 */
} M642_STAGE;

typedef struct M642Side_s {
    u8 unk0[8];
    s32 score; /* 0x08 */
    u8 unkC[0x44 - 0xC];
} M642_SIDE;

/* The game work (lbl_1_bss_2C). */
typedef struct M642Main_s {
    u8 unk0[0xC];
    M642_SIDE side[2]; /* 0x0C */
    u8 unk94[0x120 - 0x94];
    OMOBJ *obj[8]; /* 0x120 */
    u8 unk140[0x164 - 0x140];
    s32 endF[2]; /* 0x164 */
} M642_MAIN;

typedef struct M642Effect_s M642_EFFECT;
struct M642Effect_s {
    u16 flags; /* 0x00 */
    s16 time; /* 0x02 */
    s16 unk4; /* 0x04 */
    s16 unk6; /* 0x06 */
    s16 mdlId; /* 0x08 */
    u8 unkA[0x24 - 0xA];
    void (*func)(M642_EFFECT *eff); /* 0x24 */
    M642_KEYTRACK **tracks; /* 0x28 */
    u8 unk2C[0x38 - 0x2C];
};

/* The effect manager (fn_1_7558). */
typedef struct M642EffMan_s {
    u32 unk0;
    u8 buf[0x1010]; /* 0x04 */
    M642_POOL *pool; /* 0x1014 */
} M642_EFFMAN;

typedef struct M642Data30_s {
    u8 unk0[0x54];
} M642_DATA30;

extern OMOBJMAN *lbl_1_bss_0;
extern M642_CAMERA *lbl_1_bss_14;
extern M642_STAGE *lbl_1_bss_18;
extern M642_PLAYER *lbl_1_bss_1C[4];
extern M642_MAIN *lbl_1_bss_2C;

extern M642_DATA30 lbl_1_data_30[2];
extern unsigned int lbl_1_data_D8[];
extern s32 lbl_1_data_F4[];
extern char *lbl_1_data_124[2];
extern s32 lbl_1_data_1578[5][9][9];

HuVecF lbl_1_data_30C = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_318 = { 0.0f, 0.0f, -1.0f };
GXColor lbl_1_data_324[2] = { { 0xFF, 0xFF, 0xFF, 0x00 }, { 0xF2, 0xEA, 0xFF, 0x00 } };
HuVecF lbl_1_data_32C = { 0.0f, 700.0f, 0.0f };
HuVecF lbl_1_data_338 = { 0.0f, 490.0f, 0.0f };
HuVecF lbl_1_data_344 = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_350 = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_35C = { 0.0f, 0.0f, 1500.0f };
HuVecF lbl_1_data_368 = { 0.0f, 1.0f, 0.0f };
M642_KEY lbl_1_data_374[4] = {
    { 0, { 0.3f, 0.3f, 0.3f } },
    { 10, { 1.0f, 1.0f, 1.0f } },
    { 30, { 0.0f, 0.0f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f } },
};
M642_KEYTRACK lbl_1_data_3B4 = { 0, 3, 30, lbl_1_data_374 };
M642_KEYTRACK *lbl_1_data_3C0[3] = { NULL, NULL, &lbl_1_data_3B4 };
void fn_1_318(MGPLAYER *player);
void fn_1_31C(MGPLAYER *player);
MGPLAYER_MODE_FUNC lbl_1_data_3CC[MGPLAYER_MODE_MAX] = { NULL, fn_1_31C, fn_1_318 };

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func);
float fn_1_320(HuVecF *vec);
float fn_1_378(float start, float end, float t);
s32 fn_1_594(M642_PLAYER *work);
void fn_1_6E4(M642_DATA30 *def);
void fn_1_914(s32 no, s32 mode);
void fn_1_A90(M642_PLAYER *work);
BOOL fn_1_C14(M642_PLAYER *work);
s32 fn_1_CAC(s32 side);
void fn_1_E48(s32 side, s32 value);
void fn_1_11E4(s32 side, s32 no);
void fn_1_1564(M642_EFFECT *eff);
BOOL fn_1_1660(s32 side, HuVecF *from, HuVecF *to, s32 flag);
BOOL fn_1_1BC8(s32 side, HuVecF *from, HuVecF *to);
void fn_1_29BC(M642_PLAYER *work, s32 motNo, float shift, u32 attr);
float fn_1_2A38(HuVecF *pos, HuVecF *target, float range);
void fn_1_2B28(s32 side, float scale, HuVecF *pos, float dir);
s32 fn_1_30EC(s32 side, HuVecF *pos);

/* part 2 */
s16 fn_1_7890(void);
void fn_1_4E58(OMOBJ *obj);
void fn_1_4EC0(OMOBJ *obj);
void fn_1_5080(OMOBJ *obj);
void fn_1_68F0(OMOBJ *obj);
void fn_1_74B4(OMOBJ *obj);
void fn_1_7708(OMOBJ *obj);
M642_POOL *fn_1_8618(u8 *buf, s32 size, s32 itemSize);
void *fn_1_86B0(M642_POOL *pool);
void *fn_1_8794(M642_POOL *pool);
void *fn_1_87D0(M642_POOL *pool, void *data);
void fn_1_89F8(HuVecF *a, HuVecF *b, float t, HuVecF *out);
s32 fn_1_8A50(HuVecF *in, HuVecF *out);
s16 fn_1_8E68(HuVecF *pos, s32 camBit, float min, float max);
int fn_1_8F9C(HuVecF *pos, s32 camBit, float min, float max, s32 seNo);

/* @@PART1@@ */
/* @@PART2@@ */
float lbl_1_data_488[2] = { 2700.0f, 1500.0f };
float lbl_1_data_490[2] = { 2750.0f, 1450.0f };
float lbl_1_data_498[2] = { 1.0f, -1.0f };

void fn_1_4460(OMOBJ *obj)
{
    M642_CAMERA *work = obj->data;

    work->time++;
    if (work->time > 30) {
        work->time = 0;
        work->mode = 2;
    }
}

void fn_1_44A0(OMOBJ *obj)
{
    M642_CAMERA *work;
    float t;
    float scissorX;
    float vpW;
    float vpX;
    float vpX2;
    HuVecF ofs;

    work = obj->data;
    t = work->time / 60.0f;
    scissorX = 640.0f + -320.0f * t;
    vpW = 640.0f * t;
    vpX = (640.0f + -304.0f * t) / 2.0f - 320.0f;
    vpX2 = 640.0f - 3.0f * vpW / 4.0f - 8.0f * t;
    fn_1_89F8(&lbl_1_data_344, &lbl_1_data_350, t, &ofs);
    work->view[0].target.x = lbl_1_data_32C.x;
    work->view[0].target.y = lbl_1_data_32C.y;
    work->view[0].target.z = lbl_1_data_32C.z;
    work->view[0].pos.x = work->view[0].target.x + ofs.x;
    work->view[0].pos.y = work->view[0].target.y + ofs.y;
    work->view[0].pos.z = work->view[0].target.z + ofs.z;
    Hu3DCameraPosSetV(1, &work->view[0].pos, &lbl_1_data_368, &work->view[0].target);
    work->view[1] = work->view[0];
    Hu3DCameraPosSetV(2, &work->view[1].pos, &lbl_1_data_368, &work->view[1].target);
    Hu3DCameraViewportSet(1, vpX, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (scissorX > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)scissorX - 2, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (work->time >= 1) {
        Hu3DCameraViewportSet(2, vpX2, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
        if (scissorX > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)scissorX + 2, 0, 638 - (u32)scissorX, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    work->time++;
    if (work->time > 60) {
        work->time = 0;
        work->mode = 3;
    }
}

void fn_1_486C(OMOBJ *obj)
{
    M642_CAMERA *work;
    HuVecF up;

    if (MgSeqModeGet() == 5) {
        work = obj->data;
        Hu3DCameraPosGet(1, &work->view[0].pos, &up, &work->view[0].target);
        Hu3DCameraPosGet(2, &work->view[1].pos, &up, &work->view[1].target);
        work->time = 0;
        work->mode = 4;
    }
}

void fn_1_48E4(OMOBJ *obj)
{
    M642_CAMERA *work;
    s32 i;
    s32 camBit;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF playerPos;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        camBit = (i == 0) ? 1 : 2;
        Hu3DCameraPosGet(camBit, &pos, &up, &target);
        if (work->view[i].focus) {
            MgActorPosGet(work->view[i].focus->player->actor, &playerPos);
            if (playerPos.y < 4900.0f) {
                target.y = playerPos.y;
            } else {
                target.y = 4900.0f;
            }
            pos.y = target.y + lbl_1_data_344.y;
            Hu3DCameraPosSetV(camBit, &pos, &up, &target);
        } else {
            target.y = 700.0f;
            pos.y = target.y + lbl_1_data_344.y;
            Hu3DCameraPosSetV(camBit, &pos, &up, &target);
        }
    }
}

void fn_1_4A28(OMOBJ *obj)
{
    M642_CAMERA *work;
    float t;
    HuVecF target;
    HuVecF ofs;

    work = obj->data;
    work->time++;
    t = work->time / 60.0f;
    if (t <= 1.0f) {
        fn_1_89F8(&lbl_1_data_32C, &lbl_1_data_338, t, &target);
        fn_1_89F8(&lbl_1_data_350, &lbl_1_data_35C, t, &ofs);
        work->view[0].target.x = target.x;
        work->view[0].target.y = target.y;
        work->view[0].target.z = target.z;
        work->view[0].pos.x = work->view[0].target.x + ofs.x;
        work->view[0].pos.y = work->view[0].target.y + ofs.y;
        work->view[0].pos.z = work->view[0].target.z + ofs.z;
        Hu3DCameraPosSetV(1, &work->view[0].pos, &lbl_1_data_368, &work->view[0].target);
        work->view[1] = work->view[0];
        Hu3DCameraPosSetV(2, &work->view[1].pos, &lbl_1_data_368, &work->view[1].target);
    } else {
        work->mode = 6;
    }
}

void fn_1_4BBC(OMOBJ *obj)
{
    M642_CAMERA *work = obj->data;

    switch (work->mode) {
        case 1:
            fn_1_4460(obj);
            break;
        case 2:
            fn_1_44A0(obj);
            break;
        case 3:
            fn_1_486C(obj);
            break;
        case 4:
            fn_1_48E4(obj);
            break;
        case 5:
            fn_1_4A28(obj);
            break;
        case 6:
            break;
    }
}

void fn_1_4C60(OMOBJ *obj)
{
    s32 x;
    s32 y;
    s32 z;
    u8 r;
    u8 g;
    u8 b;
    HU3D_LIGHTID lightId;

    if (fn_1_7890() == 0) {
        x = 0x94;
        y = 0xE0;
        z = 0x410;
        r = 0xE5;
        g = 0xF2;
        b = 0xFF;
    } else {
        x = 0x94;
        y = 0xE0;
        z = 0x410;
        r = 0x72;
        g = 0x66;
        b = 0xB2;
    }
    lightId = Hu3DGLightCreate((u8)x, (u8)y, (u8)z, -1.0f, -1.0f, -1.0f, r, g, b);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowMultiCreate(15.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(16, 16, 16, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.3f, 3);
    }
    fn_1_140(obj, fn_1_4E58);
}

void fn_1_4E58(OMOBJ *obj)
{
}

void fn_1_4E5C(OMOBJ *obj)
{
    fn_1_6E4(&lbl_1_data_30[0]);
    fn_1_6E4(&lbl_1_data_30[1]);
    fn_1_914(0, 1);
    fn_1_914(1, 1);
    fn_1_140(obj, fn_1_4EC0);
}

void fn_1_4EC0(OMOBJ *obj)
{
}

void fn_1_4EC4(OMOBJ *obj)
{
    M642_STAGE *work;
    s32 no;
    COL_ATTRPARAM param;

    work = obj->data;
    work->pool[0] = fn_1_8618(work->buf[0], 0xE10, 0x30);
    work->pool[1] = fn_1_8618(work->buf[1], 0xE10, 0x30);
    work->unk1EC8 = -1;
    Hu3DModelLayerSet(lbl_1_bss_2C->obj[4]->mdlId[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_2C->obj[5]->mdlId[0], 1);
    MgActorColMapInit(&lbl_1_bss_2C->obj[0]->mdlId[1], 0, 40);
    Hu3DModelAttrSet(lbl_1_bss_2C->obj[6]->mdlId[0], 1);
    Hu3DModelAttrSet(lbl_1_bss_2C->obj[7]->mdlId[0], 1);
    no = frand() % 5;
    fn_1_11E4(0, no);
    fn_1_11E4(1, no);
    Hu3DModelCameraSet(lbl_1_bss_2C->obj[0]->mdlId[2], 1);
    Hu3DModelCameraSet(lbl_1_bss_2C->obj[0]->mdlId[3], 2);
    MgActorColAttrParamGet(&param, 1);
    param.yDeviate = 0.0f;
    MgActorColAttrParamSet(&param, 1);
    fn_1_140(obj, fn_1_5080);
}

void fn_1_5080(OMOBJ *obj)
{
    s32 i;
    s32 j;
    M642_PLAYER *player;
    float dist;
    HuVecF pos;
    HuVecF effPos;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_1C[i];
        MgActorPosGet(player->player->actor, &pos);
        for (j = 0; j < 2; j++) {
            dist = fn_1_2A38(&player->pos, &pos, lbl_1_data_490[j]);
            if (0.0f != dist) {
                effPos = pos;
                effPos.y = lbl_1_data_488[j];
                fn_1_2B28(player->side, 2.0f, &effPos, lbl_1_data_498[j]);
                break;
            }
        }
    }
    fn_1_E48(0, fn_1_CAC(0));
    fn_1_E48(1, fn_1_CAC(1));
}

void fn_1_51D4(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    s32 camBit;
    MGACTOR_PARAM param = { 0 };
    HuVecF pos;

    work->time = 0;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->side = fn_1_594(work);
    work->dif = GwPlayerConf[work->playerNo].comDif;
    work->mode = 0;
    work->unk14 = 0;
    camBit = (work->side == 0) ? 1 : 2;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->playerNo;
    param.type = 0;
    param.attr = 14;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->playerNo, &param, 2, camBit, 1, lbl_1_data_D8);
    work->comF = GwPlayerConf[work->playerNo].type;
    work->dif = GwPlayerConf[work->playerNo].comDif;
    work->comTime = 0;
    MgPlayerComStkOn(work->player);
    MgPlayerModeFuncSet(work->player, lbl_1_data_3CC);
    MgActorColMaskSet(work->player->actor, (work->side == 0) ? 1 : 2);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    CharMotionVoiceOnSet(work->player->charNo, 3, FALSE);
    CharMotionVoiceOnSet(work->player->charNo, 4, FALSE);
    CharMotionVoiceOnSet(work->player->charNo, 0x75, FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x03), FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x04), FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x75), FALSE);
    CharEffectLayerSet(1);
    fn_1_A90(work);
    pos = work->pos;
    pos.x += lbl_1_data_30C.x;
    pos.y += lbl_1_data_30C.y;
    pos.z += lbl_1_data_30C.z;
    Hu3DLLightCreateV(work->player->actor->mdlId, &pos, &lbl_1_data_318, &lbl_1_data_324[fn_1_7890()]);
    if (work->comF != 0) {
        work->comTbl = &lbl_1_data_F4[work->dif];
    }
    work->seNo = -1;
    work->time = 0;
    fn_1_140(obj, fn_1_68F0);
}

void fn_1_5564(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    MGACTOR *actor;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    actor = work->player->actor;
    if (!Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &pos);
        if (fn_1_C14(work)) {
            if (pos.y < 700.0f) {
                work->flags |= 1;
            } else if (!lbl_1_bss_14->view[work->side].focus && (work->flags & 1) && pos.y >= 700.0f
                && work->vel.y > 0.0f) {
                lbl_1_bss_14->view[work->side].focus = work;
            }
        }
        MgActorPosSet(actor, &pos);
        work->vel.y = pos.y - work->pos.y;
    } else {
        pos = work->pos;
        pos.y += work->vel.y;
        MgActorPosSet(actor, &pos);
        work->comTime = 0;
        work->comWait = 0;
        work->time = 0;
        work->modeNext = 0;
        work->mode = 0;
        work->flags &= ~4;
    }
}

void fn_1_577C(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 camBit;
    s32 seNo;
    float min;
    float max;
    HuVecF pos;
    HuVecF dir;
    HuVecF effPos;

    work = obj->data;
    pos = work->pos;
    if (pos.y < 2600.0f) {
        pos.y += work->vel.y;
    }
    work->vel.y += 0.5f;
    if (work->vel.y > 56.0f) {
        work->vel.y = 56.0f;
    }
    if (work->time == 0 && work->seNo == -1) {
        camBit = work->player->camBit;
        seNo = (camBit == 1) ? 0x79A : 0x79B;
        min = 0.0f;
        max = 640.0f;
        work->seNo = fn_1_8F9C(&pos, camBit, min, max, seNo);
    }
    if (pos.y >= 1500.0f && pos.y <= 2300.0f && work->time % 2 == 0) {
        dir = work->vel;
        VECNormalize(&dir, &dir);
        effPos.x = pos.x + 2.0f * (100.0f * dir.x);
        effPos.y = pos.y + 2.0f * (100.0f * dir.y);
        effPos.z = pos.z + 2.0f * (100.0f * dir.z);
        fn_1_30EC(work->side, &effPos);
    }
    work->time++;
    MgActorPosSet(work->player->actor, &pos);
    if (pos.y < 2600.0f) {
        return;
    }
    if (work->seNo != -1) {
        HuAudFXStop(work->seNo);
        work->seNo = -1;
    }
    work->time = 0;
    work->modeNext = 3;
    work->mode = 0;
    work->comMode = 0;
    work->stick.x = 0.0f;
    work->stick.z = 1.0f;
    work->flags &= ~4;
    work->flags &= ~0x1000;
}

void fn_1_5A84(OMOBJ *obj)
{
    M642_PLAYER *work;
    MGPLAYER *player;
    float dir;
    float height;
    float mag;
    HuVecF pos;

    work = obj->data;
    player = work->player;
    MgActorPosGet(work->player->actor, &pos);
    if (work->time == 0) {
        height = 5400.0f - pos.y;
        work->gravity = (work->vel.y * work->vel.y) / height / 2.0f;
        work->vel.x = 0.0f;
        work->vel.z = 0.0f;
        work->comStick.x = 0.0f;
        work->comStick.z = 0.0f;
    }
    work->stick.x = 0.0f;
    work->stick.z = 0.0f;
    if (work->comF != 0) {
        fn_1_74B4(obj);
    } else {
        work->stick.x = HuPadStkX[player->padNo];
        work->stick.y = 0.0f;
        work->stick.z = -HuPadStkY[player->padNo];
    }
    mag = sqrtf(work->stick.x * work->stick.x + work->stick.z * work->stick.z);
    if (0.0f != mag) {
        work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
    }
    MgActorRotYSet(work->player->actor, work->rotY);
    dir = 0.0f;
    if (work->stick.x > 0.0f) {
        dir = 1.0f;
    } else if (work->stick.x < 0.0f) {
        dir = -1.0f;
    }
    work->vel.x += 0.3f * dir;
    if (work->vel.x * dir > 0.0f && fabs(work->vel.x) > 7.0) {
        work->vel.x = 7.0f * dir;
    }
    if (work->vel.y > 0.0f && work->vel.y <= work->gravity) {
        work->flags &= ~4;
    }
    pos.x += work->vel.x;
    pos.y += work->vel.y;
    work->vel.y -= work->gravity;
    if (pos.x < lbl_1_bss_18->range[work->side][0]) {
        work->vel.x = 0.0f;
        pos.x = lbl_1_bss_18->range[work->side][0];
    } else if (pos.x > lbl_1_bss_18->range[work->side][1]) {
        work->vel.x = 0.0f;
        pos.x = lbl_1_bss_18->range[work->side][1];
    }
    MgActorPosSet(work->player->actor, &pos);
    work->time++;
    if (pos.y > 2400.0f) {
        return;
    }
    player = work->player;
    player->actor->gravity = 0.0f;
    player->actor->velY = 0.0f;
    MgPlayerComStkOn(player);
    work->jumpNum++;
    work->comMode = 0;
    work->time = 0;
    work->modeNext = 4;
    work->mode = 0;
    work->flags &= ~4;
}

void fn_1_5F5C(OMOBJ *obj)
{
    M642_PLAYER *work;
    float t;
    s32 camBit;
    s32 seNo;
    s16 pan;
    float min;
    float max;
    HuVecF pos;
    HuVecF dir;
    s32 effNo;

    work = obj->data;
    if (work->time == 0) {
        work->posStart = work->pos;
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &work->posEnd);
    }
    t = work->time / 60.0f;
    fn_1_89F8(&work->posStart, &work->posEnd, t, &pos);
    camBit = work->player->camBit;
    seNo = (camBit == 1) ? 0x79A : 0x79B;
    min = 0.0f;
    max = 640.0f;
    if (work->time == 0) {
        if (work->seNo == -1) {
            work->seNo = fn_1_8F9C(&pos, camBit, min, max, seNo);
        }
    } else if (work->seNo != -1) {
        pan = fn_1_8E68(&pos, camBit, min, max);
        HuAudFXPanning(work->seNo, pan);
    }
    MgActorPosSet(work->player->actor, &pos);
    work->time++;
    if (pos.y >= 1650.0f && work->time % 5 == 0) {
        VECSubtract(&work->posStart, &work->posEnd, &dir);
        VECNormalize(&dir, &dir);
        pos.x -= 30.0f * dir.x;
        pos.y -= 30.0f * dir.y;
        pos.z -= 30.0f * dir.z;
        effNo = fn_1_30EC(work->side, &pos);
    }
    if (t < 1.0f) {
        return;
    }
    if (work->seNo != -1) {
        HuAudFXStop(work->seNo);
        work->seNo = -1;
    }
    MgActorRotYSet(work->player->actor, work->rotYEnd);
    work->time = 0;
    work->modeNext = 5;
    work->mode = 0;
    work->flags &= ~4;
}

void fn_1_6268(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    MGACTOR *actor;
    s32 side;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    actor = work->player->actor;
    if (!Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &pos);
        side = work->side;
        if (lbl_1_bss_14->view[side].focus == work) {
            if (pos.y <= 700.0f) {
                lbl_1_bss_14->view[side].focus = NULL;
            }
        } else if (pos.y >= 700.0f) {
            lbl_1_bss_14->view[side].focus = work;
        }
        MgActorPosSet(work->player->actor, &pos);
        work->vel.y = pos.y - work->pos.y;
    } else {
        if (work->vel.y > 0.0f) {
            pos = work->pos;
            pos.y += work->vel.y;
            MgActorPosSet(actor, &pos);
        }
        work->time = 0;
        work->mode = 0;
        work->flags &= ~4;
    }
}

void fn_1_645C(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused = { 0.0f, 0.0f, 0.0f };

    if (work->unk28 == 0) {
        work->time = 0;
        work->mode = 0;
    }
}

void fn_1_64B0(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused1 = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF target;
    HuVecF unused2 = { 0.0f, 0.0f, 0.0f };

    pos = work->pos;
    target = pos;
    target.x = 0.0f;
    fn_1_29BC(work, 2, 4.0f, HU3D_MOTATTR_LOOP);
    CharNpcDustVoiceOffSet(work->player->actor->mdlId, work->player->omObj->mtnId[2], 1);
    VECSubtract(&target, &pos, &work->stick);
    fn_1_8A50(&work->stick, &work->stick);
    work->posEnd = target;
    work->time = 0;
    work->mode = 8;
}

void fn_1_65F0(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    float distSq;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    HuVecF diff = { 0.0f, 0.0f, 0.0f };

    work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
    MgActorRotYSet(work->player->actor, work->rotY);
    MgActorPosGet(work->player->actor, &pos);
    pos.x += 5.6f * work->stick.x;
    pos.z += 5.6f * work->stick.z;
    MgActorPosSet(work->player->actor, &pos);
    VECSubtract(&work->posEnd, &pos, &diff);
    distSq = diff.z * diff.z + (diff.x * diff.x + diff.y * diff.y);
    if (distSq <= 8100.0f) {
        fn_1_29BC(work, 0, 4.0f, 0);
        work->time = 0;
        work->mode = 9;
    }
}

void fn_1_6788(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused1 = { 0.0f, 0.0f, 0.0f };
    HuVecF unused2 = { 0.0f, 0.0f, 0.0f };

    work->time++;
    if (work->time > 0) {
        work->stick.x = 0.0f;
        work->stick.z = 1.0f;
        work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
        MgActorRotYSet(work->player->actor, work->rotY);
    }
    if (work->time > 40) {
        fn_1_29BC(work, 5, 4.0f, 0);
        work->time = 0;
        work->mode = 10;
    }
}

void fn_1_68A0(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    if (CharMotionEndCheck(work->player->charNo)) {
        work->mode = 0;
    }
}

void fn_1_68F0(OMOBJ *obj)
{
    M642_PLAYER *work;
    MGACTOR *actor;
    M642_SIDE *side;

    work = obj->data;
    actor = work->player->actor;
    if (work->mode != 0) {
        MgActorPosGet(work->player->actor, &work->pos);
    }
    side = &lbl_1_bss_2C->side[work->side];
    if (work->comF != 0 && work->comTbl && *work->comTbl >= 0 && side->score >= *work->comTbl) {
        lbl_1_bss_2C->endF[work->side] = TRUE;
    }
    switch (work->mode) {
        case 1:
            fn_1_5564(obj);
            break;
        case 2:
            fn_1_577C(obj);
            break;
        case 3:
            fn_1_5A84(obj);
            break;
        case 4:
            fn_1_5F5C(obj);
            break;
        case 5:
            fn_1_6268(obj);
            break;
        case 6:
            fn_1_645C(obj);
            break;
        case 7:
            fn_1_64B0(obj);
            break;
        case 8:
            fn_1_65F0(obj);
            break;
        case 9:
            fn_1_6788(obj);
            break;
        case 10:
            fn_1_68A0(obj);
            break;
    }
}

void fn_1_6A74(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 row;
    s32 flag;
    float dx;
    float time;
    float riseTime;
    float moveTime;
    float riseDist;
    HuVecF pos;
    HuVecF from;
    HuVecF target;
    HuVecF diff;

    work = obj->data;
    MgActorPosGet(work->player->actor, &pos);
    work->comStick.x = 0.0f;
    work->comStick.y = 0.0f;
    from.x = pos.x;
    from.y = 5400.0f;
    from.z = 0.0f;
    row = (5400.0f - from.y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return;
    }
    if (lbl_1_bss_2C->endF[work->side] == FALSE) {
        flag = 1;
        if (work->comF != 0 && work->comTbl && *work->comTbl == -1) {
            flag |= 4;
        }
        if (!fn_1_1660(work->side, &from, &target, flag)) {
            return;
        }
        if (work->jumpNum == 0) {
            work->comTarget = target;
        }
    } else if (work->jumpNum == 0) {
        if (!fn_1_1660(work->side, &from, &target, 2)) {
            return;
        }
        if (work->jumpNum == 0) {
            work->comTarget = target;
        }
    } else {
        target = work->comTarget;
    }
    VECSubtract(&target, &pos, &diff);
    dx = fabs(diff.x);
    time = fabs(work->vel.y / work->gravity);
    if (time < 23.333332f) {
        riseTime = time;
        moveTime = 0.0f;
    } else {
        riseTime = 23.333332f;
        riseDist = 7.0f * riseTime / 2.0f;
        moveTime = (dx - riseDist) / 7.0f;
    }
    if (time > riseTime + moveTime) {
        work->comWait = (s16)(s32)((riseTime + moveTime) - riseTime / 2.0f);
        work->flags |= 0x800;
    } else {
        work->comWait = (s16)(s32)(riseTime + moveTime);
        work->flags &= ~0x800;
    }
    work->comTime = time;
    if (diff.x < 0.0f) {
        work->comStick.x = -1.0f;
        work->comStick.z = 0.0f;
    }
    if (diff.x > 0.0f) {
        work->comStick.x = 1.0f;
        work->comStick.z = 0.0f;
    }
    work->flags &= ~0x800;
    work->flags |= 0x800;
    work->comMode = 1;
}

void fn_1_6E64(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;

    work->stick = work->comStick;
    if (work->comWait > 0.0) {
        work->comWait--;
        return;
    }
    if (work->flags & 0x800) {
        if (work->comStick.x < 0.0f) {
            work->comStick.x = 1.0f;
            work->comStick.z = 0.0f;
        } else if (work->comStick.x > 0.0f) {
            work->comStick.x = -1.0f;
            work->comStick.z = 0.0f;
        }
    }
    work->comMode = 2;
}

void fn_1_6F6C(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    work->stick = work->comStick;
    if (work->flags & 0x800) {
        if (fabs(work->vel.x) < 0.3f) {
            work->comStick.x = 0.0f;
            work->comStick.z = 1.0f;
            work->comMode = 3;
        }
    } else {
        work->comMode = 3;
    }
}

void fn_1_7018(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 row;
    s32 flag;
    float riseTime;
    float time;
    float moveTime;
    float vy;
    float a;
    float disc;
    float t0;
    float t1;
    float dx;
    float dy;
    float riseDist;
    HuVecF pos;
    HuVecF from;
    HuVecF target;
    HuVecF diff;

    work = obj->data;
    if (work->vel.y > 0.0f) {
        return;
    }
    if (work->comTime > 0) {
        return;
    }
    MgActorPosGet(work->player->actor, &pos);
    work->comStick.x = 0.0f;
    work->comStick.z = 1.0f;
    row = (5400.0f - pos.y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return;
    }
    if (lbl_1_bss_2C->endF[work->side] == FALSE) {
        flag = 0;
        if (work->comF != 0 && work->comTbl && *work->comTbl == -1) {
            flag = 4;
        }
        if (!fn_1_1660(work->side, &pos, &target, flag)) {
            return;
        }
    } else if (!(work->flags & 0x1000)) {
        from = pos;
        if (!fn_1_1BC8(work->side, &from, &target)) {
            return;
        }
    } else {
        return;
    }
    VECSubtract(&target, &pos, &diff);
    dx = fabs(diff.x);
    a = work->gravity / 2.0f;
    vy = work->vel.y;
    dy = fabs(diff.y);
    disc = sqrtf(vy * vy - 4.0f * a * dy);
    t0 = a * ((-vy - disc) / 2.0f);
    t1 = a * ((-vy + disc) / 2.0f);
    if (t0 > t1) {
        time = t0;
    } else {
        time = t1;
    }
    if (time < 23.333332f) {
        riseTime = time;
        moveTime = 0.0f;
    } else {
        riseTime = 23.333332f;
        riseDist = 7.0f * riseTime / 2.0f;
        moveTime = (dx - riseDist) / 7.0f;
    }
    if (time >= riseTime + moveTime) {
        work->comWait = (s16)(s32)((riseTime + moveTime) - riseTime / 2.0f);
    } else {
        work->comWait = (s16)(s32)(riseTime + moveTime);
    }
    work->comTime = time;
    if (work->comWait > 10) {
        work->flags |= 0x800;
    } else {
        work->flags &= ~0x800;
    }
    if (fabs(diff.x) >= 40.0) {
        if (diff.x < 0.0f) {
            work->comStick.x = -1.0f;
            work->comStick.z = 0.0f;
        }
        if (diff.x > 0.0f) {
            work->comStick.x = 1.0f;
            work->comStick.z = 0.0f;
        }
    }
    work->comMode = 1;
}

void fn_1_74B4(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    if (work->comTime != 0) {
        work->comTime--;
    }
    switch (work->comMode) {
        case 0:
            fn_1_6A74(obj);
            break;
        case 1:
            fn_1_6E64(obj);
            break;
        case 2:
            fn_1_6F6C(obj);
            break;
        case 3:
            fn_1_7018(obj);
            break;
    }
}

void fn_1_7558(OMOBJ *obj)
{
    M642_EFFMAN *work = obj->data;
    M642_EFFECT *eff;
    s32 i;
    s32 mdlId;
    M642_EFFECT unused = { 0 };

    work->pool = fn_1_8618(work->buf, 0x1010, sizeof(M642_EFFECT));
    for (i = 0; i < 30; i++) {
        eff = fn_1_86B0(work->pool);
        if (eff == NULL) {
            return;
        }
        mdlId = lbl_1_bss_2C->obj[7]->mdlId[lbl_1_bss_18->effNum + 1];
        eff->unk4 = 0;
        eff->mdlId = mdlId;
        eff->func = fn_1_1564;
        eff->tracks = lbl_1_data_3C0;
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelScaleSet(mdlId, 0.0f, 0.0f, 0.0f);
        lbl_1_bss_18->effNum++;
    }
    fn_1_140(obj, fn_1_7708);
}

void fn_1_7708(OMOBJ *obj)
{
    M642_EFFMAN *work;
    M642_EFFECT *eff;

    work = obj->data;
    for (eff = fn_1_8794(work->pool); eff; eff = fn_1_87D0(work->pool, eff)) {
        if ((eff->flags & 1) && eff->func) {
            eff->func(eff);
            eff->time++;
        }
    }
}

void fn_1_7878(s32 playerNo, s16 coin)
{
    GwPlayer[playerNo].mgCoin = coin;
}

s16 fn_1_7890(void)
{
    return GwMgTime;
}

/* File 2 (0x78A0 on, .rodata from 0x288, .data 0x4D0): the shared minigame library (m667dll's util.c). */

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

typedef struct M642TimeObj_s {
    u32 unk0;
    s16 time;
} M642_TIMEOBJ;

float fn_1_89E8(float a, float b, float t);

void fn_1_78A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M642_PARPARAM *param;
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
        data->color.r = fn_1_89E8(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_89E8(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_89E8(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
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

s16 fn_1_7D1C(M642_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M642_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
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

BOOL fn_1_7F68(M642_PARDEF *def)
{
    s16 result;
    HU3D_MODEL *model;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = particle->data;
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (data->scale) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8024(OMOBJ *obj, M642_MDLTBL *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M642_MDLDEF *def;
    void *data;
    s32 mdlId;
    s32 motId;
    s32 j;
    ANIMDATA *anim;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl->def[i];
        data = NULL;
        if (def->type == 8) {
            break;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        }
        switch (def->type) {
            case 0:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                if (def->linkNum != 0) {
                    for (j = 0; j < def->linkNum; j++) {
                        obj->mdlId[mdlCnt++] = Hu3DModelLink(mdlId);
                    }
                }
                break;
            case 2:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 3:
                motId = Hu3DMotionCreate(data);
                obj->mtnId[motCnt++] = motId;
                mdlId = Hu3DModelCameraCreate(motId, 1);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 1:
                if (def->parent < 0) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(mdlId, data);
                if (Hu3DData[mdlId].motId < 0) {
                    Hu3DMotionSet(mdlId, motId);
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
                }
                obj->mtnId[motCnt++] = motId;
                break;
            case 6:
                anim = HuSprAnimRead(data);
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 7:
                if (!anim) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 4:
            case 5:
                break;
        }
    }
}

void fn_1_82D4(M642_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_PARDEF *def;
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
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M642_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M642_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_78A0);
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

void fn_1_8440(M642_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_ANIMDEF *def;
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

OMOBJ *fn_1_84D8(M642_MDLTBL *tbl)
{
    s32 unused;
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    unused = 1;
    mdlNum = tbl->mdlNum + tbl->linkNum;
    motNum = tbl->motNum;
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    fn_1_8024(obj, tbl);
    return obj;
}

M642_PARDEF *fn_1_8568(M642_PARDEF *tbl)
{
    fn_1_82D4(tbl);
    return tbl;
}

M642_ANIMDEF *fn_1_859C(M642_ANIMDEF *tbl)
{
    fn_1_8440(tbl);
    return tbl;
}

void fn_1_85D0(M642_NODE *node)
{
    M642_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M642_POOL *fn_1_8618(u8 *buf, s32 size, s32 itemSize)
{
    M642_POOL *pool;
    M642_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M642_POOL *)buf;
    buf += sizeof(M642_POOL);
    size -= sizeof(M642_POOL);
    while (size > 0) {
        node = (M642_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M642_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_86B0(M642_POOL *pool)
{
    M642_NODE *node;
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
    data += sizeof(M642_NODE);
    return data;
}

void fn_1_8724(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M642_NODE);
    node = (M642_NODE *)p;
    fn_1_85D0(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_8794(M642_POOL *pool)
{
    M642_NODE *node;
    M642_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

void *fn_1_87D0(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    M642_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

BOOL fn_1_8814(M642_TIMEOBJ **list, s32 time)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8870(M642_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M642_KEYTRACK *track;
    M642_KEY *key;
    M642_KEY *prev;
    M642_KEY *next;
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
                out[j] = fn_1_89E8(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_89E8(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_89F8(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

s32 fn_1_8A50(HuVecF *in, HuVecF *out)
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

void fn_1_8BA8(Mtx mtx, s32 camBit)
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
    fn_1_8A50(&dir, &dir);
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

s16 fn_1_8E68(HuVecF *pos, s32 camBit, float min, float max)
{
    s32 cam;
    s16 pan;
    s32 ofs;
    float t;
    HuVecF pos2D;
    HuVecF p;

    cam = camBit;
    ofs = (cam == 1) ? 0 : 32;
    p = *pos;
    p.z += 1000.0f;
    Hu3D3Dto2D(&p, cam, &pos2D);
    if (pos2D.x > max) {
        pan = ofs + 64;
    } else if (pos2D.x < min) {
        pan = ofs + 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = ofs + 32 + (int)(32.0f * t);
    }
    return pan;
}

int fn_1_8F9C(HuVecF *pos, s32 camBit, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;

    pan = fn_1_8E68(pos, camBit, min, max);
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9008(HuVecF *pos, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;
    s32 camBit;
    float t;
    HuVecF pos2D;
    HuVecF p;

    camBit = 1;
    p = *pos;
    Hu3D3Dto2D(&p, camBit, &pos2D);
    if (pos2D.x > max) {
        pan = 96;
    } else if (pos2D.x < min) {
        pan = 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = (int)(64.0f * t) + 32;
    }
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9120(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}

s32 fn_1_9150(u32 max, s32 num, s32 *tbl)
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

/* File 3 (0x91EC on, .data from 0x4F0): the model, particle and animation tables. */

M642_MDLTBL lbl_1_data_4F0 = {
    1, 0, 1,
    {
        { DATANUM(DATA_m642, 0x2D), 3, 0, 0, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_5F8 = {
    3, 1, 1,
    {
        { DATANUM(DATA_m642, 0x01), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x00), 2, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x02), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x03), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x13), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_700 = {
    3, 1, 1,
    {
        { DATANUM(DATA_m642, 0x0B), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x00), 2, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x0C), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x0D), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x14), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_808 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x05), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x1A), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1B), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1C), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1D), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1E), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1F), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x20), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_910 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x0F), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x1A), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1B), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1C), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1D), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1E), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1F), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x20), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_A18 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x04), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x15), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x16), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x17), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x18), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x19), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_B20 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x0E), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x15), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x16), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x17), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x18), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x19), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_C28 = {
    1, 0, 6,
    {
        { DATANUM(DATA_m642, 0x06), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x21), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x22), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x23), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x24), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x25), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x26), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x27), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x28), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_D30 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x07), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x29), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2A), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_E38 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x11), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x29), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2A), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_F40 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x08), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x2B), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2C), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1048 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x10), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x2B), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2C), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1150 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x0A), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1258 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x09), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1360 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x12), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL *lbl_1_data_1468[9] = {
    &lbl_1_data_4F0, &lbl_1_data_5F8, &lbl_1_data_808, &lbl_1_data_A18, &lbl_1_data_C28,
    &lbl_1_data_D30, &lbl_1_data_F40, &lbl_1_data_1150, &lbl_1_data_1258,
};
M642_MDLTBL *lbl_1_data_148C[9] = {
    &lbl_1_data_4F0, &lbl_1_data_700, &lbl_1_data_910, &lbl_1_data_B20, &lbl_1_data_C28,
    &lbl_1_data_E38, &lbl_1_data_1048, &lbl_1_data_1150, &lbl_1_data_1360,
};
M642_PARDEF lbl_1_data_14B0[3] = {
    { 0, DATANUM(DATA_m642, 0x2E), 40, 0, 0, NULL, 0 },
    { 1, 0, 0, 0, -1, NULL, 0 },
    { 0, -1, 0, 0, -1, NULL, 0 },
};
M642_PARDEF lbl_1_data_1504[3] = {
    { 0, DATANUM(DATA_m642, 0x2F), 40, 0, 0, NULL, 0 },
    { 1, 0, 0, 0, -1, NULL, 0 },
    { 0, -1, 0, 0, -1, NULL, 0 },
};
M642_PARDEF *lbl_1_data_1558[1] = { lbl_1_data_14B0 };
M642_PARDEF *lbl_1_data_155C[1] = { lbl_1_data_1504 };
M642_ANIMDEF lbl_1_data_1560[3] = {
    { DATANUM(DATA_mgconst, 0x1C), NULL },
    { DATANUM(DATA_mgconst, 0x46), NULL },
    { -1, NULL },
};
s32 lbl_1_data_1578[5][9][9] = {
    {
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 0, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 0 },
    },
    {
        { 1, 0, 1, 0, 0, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 0, 1, 0, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
};

s16 fn_1_92D4(void);

M642_MDLTBL *fn_1_91EC(s32 no)
{
    if (fn_1_92D4() == 0) {
        return lbl_1_data_1468[no];
    } else {
        return lbl_1_data_148C[no];
    }
}

M642_PARDEF *fn_1_9250(s32 no)
{
    if (fn_1_92D4() == 0) {
        return lbl_1_data_1558[no];
    } else {
        return lbl_1_data_155C[no];
    }
}

M642_ANIMDEF *fn_1_92B4(void)
{
    return lbl_1_data_1560;
}

s32 (*fn_1_92C0(s32 no))[9]
{
    return lbl_1_data_1578[no];
}

s16 fn_1_92D4(void)
{
    return GwMgTime;
}

/* @@END@@ */
