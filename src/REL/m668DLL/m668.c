/* @@HEAD@@ */
/* Provisional HEAD (part 2): replaced by part 1's on a splice. */
#define _MATH_H
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/seqman.h"
#include "game/wipe.h"
#include "dolphin.h"
#include "string.h"

#include "datadir_enum.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double acos(double x);
double atan2(double y, double x);
double fmod(double x, double y);

#pragma cplusplus on
extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}
#pragma cplusplus reset

static inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fabsf(float x)
{
    return fabs(x);
}



static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

typedef struct M668Main_s {
    s32 pause;
    s16 streamNo;
} M668_MAIN;

typedef struct M668Player_s {
    s16 playerNo;
    s16 mateNo;
    s16 charNo;
    s16 grpNo;
    s16 posNo;
    MGPLAYER *player;
    s16 state;
    HuVecF pos;
    HuVecF oldPos;
    HuVecF vel;
    s16 barNo;
    s32 jumpFlag;
    s32 timer;
    HuVecF startPos;
    s32 dir;
} M668_PLAYER; /* size 0x54 */

typedef struct M668Bar_s {
    s16 no;
    HU3D_MODELID mdlId;
    HU3D_MODELID linkMdlId;
    float angle;
    float hist[16];
    float speed;
    float speedMul;
    int seNo;
} M668_BAR; /* size 0x58 */

typedef struct M668Camera_s {
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;
    s32 timer;
} M668_CAMERA;

typedef struct M668Sphere_s {
    HuVecF pos;
    float radius;
} M668_SPHERE;

/* .bss is laid out in reverse definition order */
void *lbl_1_bss_644;
void *lbl_1_bss_640;
HuVecF lbl_1_bss_340[64];
HuVecF lbl_1_bss_40[64];
void *lbl_1_bss_3C;
M668_PLAYER *lbl_1_bss_2C[4];
M668_BAR *lbl_1_bss_28[1];
s32 lbl_1_bss_24;
M668_MAIN *lbl_1_bss_20;
s32 lbl_1_bss_18[2];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
void *lbl_1_bss_0;

void fn_1_3CE4(s16 layerNo);

/* @@PART1@@ */
/* Provisional part 1 helpers (rough; part 1 owns them) */
#pragma auto_inline off
void fn_1_218(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

float fn_1_220(float x)
{
    if (-1.0f < x) {
        if (x < 1.0f) {
            return acos(x);
        }
        return 0.0f;
    }
    return 3.1415927f;
}

void fn_1_2A4(HuVecF *vec, float x, float y, float z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

float fn_1_404(HuVecF *a, HuVecF *b)
{
    return VECDotProduct(a, b);
}

void fn_1_434(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECCrossProduct(a, b, out);
}

void fn_1_46C(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECAdd(a, b, out);
}

void fn_1_4A4(HuVecF *out, HuVecF *a, HuVecF *b)
{
    VECSubtract(a, b, out);
}

float fn_1_4DC(HuVecF *out, HuVecF *in)
{
    float len = sqrtf(in->x * in->x + in->y * in->y + in->z * in->z);
    if (len > 1.0e-7f) {
        float inv = 1.0f / len;
        out->x = in->x * inv;
        out->y = in->y * inv;
        out->z = in->z * inv;
    } else {
        len = 0.0f;
        out->x = out->y = out->z = 0.0f;
    }
    return len;
}

void fn_1_6BC(HuVecF *out, HuVecF *in, float scale)
{
    VECScale(in, out, scale);
}

float fn_1_16B4(float min, float max)
{
    return min + (max - min) * frandf();
}

BOOL fn_1_1844(M668_SPHERE *a, M668_SPHERE *b)
{
    return fn_1_404(&a->pos, &b->pos) <= a->radius + b->radius;
}
#pragma auto_inline reset

M668_PLAYER *fn_1_18B4(int no)
{
    return lbl_1_bss_2C[no];
}

M668_BAR *fn_1_18CC(int no)
{
    return lbl_1_bss_28[no];
}

#pragma auto_inline off
void fn_1_3CE4(s16 layerNo)
{
}
#pragma auto_inline reset

/* @@PART2@@ */
void fn_1_4BFC(OMOBJ *obj);
void fn_1_4C64(OMOBJ *obj);
void fn_1_4EE8(OMOBJ *obj);
void fn_1_54CC(OMOBJ *obj);
void fn_1_664C(OMOBJ *obj);
void fn_1_6778(OMOBJ *obj);
void fn_1_6924(OMOBJ *obj);
void fn_1_6C24(OMOBJ *obj);
void fn_1_6DF8(OMOBJ *obj);
void fn_1_7014(OMOBJ *obj);
void fn_1_70A0(OMOBJ *obj);
void fn_1_7240(OMOBJ *obj);
void fn_1_7508(OMOBJ *obj);
void fn_1_758C(OMOBJ *obj);
void fn_1_7B30(OMOBJ *obj);
void fn_1_7BE8(OMOBJ *obj);

unsigned int lbl_1_data_3C[10] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mario, 0x17),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x14),
    0,
};

HuVecF lbl_1_data_64[4] = {
    { -650.0f, 0.0f, 0.0f },
    { -450.0f, 0.0f, 0.0f },
    { 450.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_94[2] = {
    { -550.0f, 0.0f, 0.0f },
    { 550.0f, 0.0f, 0.0f },
};

void fn_1_4508(OMOBJ *obj)
{
    void *work = obj->data;
    s32 i;
    if (!lbl_1_bss_20->pause) {
        for (i = 0; i < 64; i++) {
            lbl_1_bss_340[i].x = fn_1_16B4(-0.125f, 1.125f);
            lbl_1_bss_340[i].y = fn_1_16B4(-0.125f, 1.125f);
            lbl_1_bss_340[i].z = 0.0f;
            lbl_1_bss_40[i].x = fn_1_16B4(-0.005f, 0.005f);
            lbl_1_bss_40[i].y = fn_1_16B4(-0.005f, 0.005f);
            lbl_1_bss_40[i].z = 0.0f;
        }
        Hu3DCameraLayerHookSet(HU3D_CAM0, 15, fn_1_3CE4);
        fn_1_218(obj, NULL);
    }
}

void fn_1_468C(M668_PLAYER *work, float angle, float rate, float speed)
{
    HuVecF dirA;
    HuVecF dirB;
    float cur;
    float diff;
    float cross;
    float rot;

    work->player->actor->rotY = fmodf(work->player->actor->rotY, 360.0);
    cur = M_PI * (work->player->actor->rotY / 180.0f);
    fn_1_2A4(&dirA, sin(angle), 0.0f, cos(angle));
    fn_1_2A4(&dirB, sin(cur), 0.0f, cos(cur));
    diff = fn_1_220(fn_1_404(&dirA, &dirB));
    cross = dirA.x * dirB.z - dirA.z * dirB.x;
    rot = cur;
    if (cross >= 0.0f) {
        rot += diff * rate;
    } else if (cross < 0.0f) {
        rot -= diff * rate;
    }
    while (rot > 2 * M_PI) {
        rot -= 2 * M_PI;
    }
    while (rot < -2 * M_PI) {
        rot += 2 * M_PI;
    }
    work->player->actor->rotY = 180.0f * rot / M_PI;
    fn_1_2A4(&work->player->actor->vel, 0.0f, 0.0f, speed);
}

void fn_1_494C(OMOBJ *obj)
{
    M668_PLAYER *work;
    s32 i;
    M668_PLAYER *other;

    work = obj->data;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->state = 0;
    work->jumpFlag = 0;
    for (i = 0; i < 4; i++) {
        if (i != work->playerNo) {
            other = lbl_1_bss_2C[i];
            if (work->grpNo == other->grpNo) {
                work->mateNo = i;
            }
        }
    }
    work->startPos = lbl_1_data_64[work->posNo];
    {
        MGACTOR_PARAM param = { 0 };
        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->playerNo;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->playerNo, &param, 2, 1, 0x23, lbl_1_data_3C);
        MgPlayerComStkOn(work->player);
        MgPlayerVibrateCreate(work->player);
        Hu3DModelLayerSet(work->player->actor->mdlId, 7);
        MgActorColMaskSet(work->player->actor, 7);
        Hu3DModelShadowSet(work->player->actor->mdlId);
        work->oldPos = lbl_1_data_64[work->posNo];
        work->pos = work->oldPos;
        MgActorPosSet(work->player->actor, &work->pos);
        work->dir = (rand8() % 2) ? -1.0f : 1.0f;
        fn_1_218(obj, fn_1_4BFC);
    }
}

void fn_1_4BFC(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
            fn_1_218(obj, fn_1_4C64);
            return;
        }
    }
}

void fn_1_4C64(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (work->jumpFlag && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
                ? work->player->actor->gravity
                    + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * (30000.0f / work->player->actor->gravity))) / 2.0f)
                : 0.0f);
        }
        if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
            work->state = 1;
            if (GwPlayerConf[work->playerNo].type != 0) {
                fn_1_218(obj, fn_1_54CC);
                return;
            }
            MgPlayerComStkOff(work->player);
            fn_1_218(obj, fn_1_4EE8);
            return;
        }
    }
}

void fn_1_4EE8(OMOBJ *obj)
{
    M668_PLAYER *work;
    M668_BAR *bar;
    float pan;
    s32 colMesh;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (lbl_1_bss_24 != -1) {
            MgPlayerComStkOn(work->player);
        }
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        work->oldPos = work->pos;
        MgActorPosGet(work->player->actor, &work->pos);
        if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh) && colMesh == 1) {
            work->state = 3;
            MgPlayerDespawn(work->player);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->grpNo] = 1;
            }
            fn_1_218(obj, fn_1_6778);
            return;
        }
        if (work->state == 2) {
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF pos;
            HuVecF center;
            HuVecF dir;
            HuVecF pos2D;
            fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
            MgActorPosGet(work->player->actor, &pos);
            fn_1_4A4(&dir, &pos, &center);
            fn_1_4DC(&dir, &dir);
            fn_1_434(&work->vel, &dir, &down);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            bar = fn_1_18CC(work->barNo);
            fn_1_6BC(&work->vel, &work->vel, 20.0f * ((bar->speedMul < 1.0f) ? 1.0f : bar->speedMul));
            work->vel.x *= (bar->speed > 0.0f) ? 1 : -1;
            work->vel.z *= (bar->speed > 0.0f) ? 1 : -1;
            if (work->vel.z > 0.0f) {
                work->vel.z = -work->vel.z;
            }
            MgPlayerDespawn(work->player);
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, 0);
            Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f * atan2f(work->vel.x, work->vel.z) / M_PI, 0.0f);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->grpNo] = 1;
            }
            omVibrate(work->playerNo, 20, 30, 0);
            Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
            pan = 64.0f * (pos2D.x / 576.0f);
            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
            pan += 32.0f;
            HuAudFXPlayPan(0x88C, pan);
            CharFXPlayPan(work->charNo, 0x240, pan);
            fn_1_218(obj, fn_1_664C);
            return;
        }
    }
}

void fn_1_54CC(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    s16 comDif = GwPlayerConf[work->playerNo].comDif;
    float jumpTbl[4] = { 7.0f, 5.0f, 3.0f, 1.0f };
    HuVecF toMate;
    HuVecF toBase;
    HuVecF toBase2;
    HuVecF side;
    HuVecF target;
    s32 i;
    s32 colMesh;
    float dist;
    float dist2;
    float angSpeed;
    float ofs;
    float cross;
    float pan;

    if (!lbl_1_bss_20->pause) {
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        work->oldPos = work->pos;
        MgActorPosGet(work->player->actor, &work->pos);
        if (100.0f * frandf() < 1.0f) {
            work->dir = -work->dir;
        }
        if (lbl_1_bss_24 != -1) {
            MgPlayerComStkOn(work->player);
        } else if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            fn_1_4A4(&toMate, &work->pos, &fn_1_18B4(work->mateNo)->pos);
            dist = fn_1_4DC(&toMate, &toMate);
            if (dist <= 100.0f) {
                fn_1_4A4(&toBase, &lbl_1_data_94[work->grpNo], &work->pos);
                fn_1_4DC(&toBase, &toBase);
                fn_1_46C(&toMate, &toMate, &toBase);
                fn_1_468C(work, atan2f(toMate.x, toMate.z), 0.1f, 7.0f);
            } else {
                fn_1_2A4(&side, 0.0f, work->dir, 0.0f);
                fn_1_4A4(&toBase2, &lbl_1_data_94[work->grpNo], &work->pos);
                dist2 = fn_1_4DC(&toBase2, &toBase2);
                fn_1_434(&target, &side, &toBase2);
                fn_1_6BC(&toBase2, &toBase2, -(200.0f - dist2) / 7.0f);
                fn_1_46C(&target, &target, &toBase2);
                fn_1_4DC(&target, &target);
                fn_1_468C(work, atan2f(target.x, target.z), 0.1f, 7.0f);
            }
        }
        if (!MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
            work->jumpFlag = 0;
            for (i = 0; i < 1; i++) {
                s32 ofsTbl[4] = { 19, 21, 23, 25 };
                M668_BAR *bar;
                bar = fn_1_18CC(i);
                angSpeed = (M_PI / 180.0) * (bar->speed * bar->speedMul);
                ofs = angSpeed * ofsTbl[comDif];
                {
                    HuVecF zero = { 0.0f, 0.0f, 0.0f };
                    HuVecF barDir;
                    HuVecF barDirOfs;
                    HuVecF pos;
                    HuVecF dir;
                    fn_1_2A4(&barDir, sin(bar->angle), 0.0f, cos(bar->angle));
                    fn_1_2A4(&barDirOfs, sin(bar->angle + ofs), 0.0f, cos(bar->angle + ofs));
                    MgActorPosGet(work->player->actor, &pos);
                    if (pos.y > 150.0f) {
                        continue;
                    }
                    pos.y = 0.0f;
                    fn_1_4A4(&dir, &pos, &zero);
                    fn_1_4DC(&dir, &dir);
                    cross = bar->speed * (barDir.x * dir.z - barDir.z * dir.x);
                    if (cross < 0.0f) {
                        if (fn_1_404(&barDir, &dir) > 0.0f) {
                            if (fn_1_404(&barDir, &dir) >= fn_1_404(&barDir, &barDirOfs)) {
                                work->jumpFlag = 1;
                                break;
                            }
                        }
                    }
                }
            }
            if (work->jumpFlag) {
                float heightTbl[4] = { 300.0f, 270.0f, 250.0f, 220.0f };
                float missTbl[4] = { 80.0f, 64.0f, 32.0f, 0.0f };
                if (100.0f * frandf() >= missTbl[comDif]) {
                    MgActorVelYSet(work->player->actor, (work->player->actor->gravity)
                        ? work->player->actor->gravity
                            + work->player->actor->gravity * ((-1.0f + sqrtf(1.0f + 8.0f * ((100.0f * heightTbl[comDif]) / work->player->actor->gravity))) / 2.0f)
                        : 0.0f);
                }
            }
        }
        if (MgActorColMeshGet(work->player->actor, (u32 *)&colMesh) && colMesh == 1) {
            work->state = 3;
            MgPlayerDespawn(work->player);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->grpNo] = 1;
            }
            fn_1_218(obj, fn_1_6778);
            return;
        }
        if (work->state == 2) {
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF pos;
            HuVecF center;
            HuVecF dir;
            HuVecF pos2D;
            M668_BAR *bar;
            fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
            MgActorPosGet(work->player->actor, &pos);
            fn_1_4A4(&dir, &pos, &center);
            fn_1_4DC(&dir, &dir);
            fn_1_434(&work->vel, &dir, &down);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            fn_1_46C(&work->vel, &work->vel, &up);
            fn_1_4DC(&work->vel, &work->vel);
            bar = fn_1_18CC(work->barNo);
            fn_1_6BC(&work->vel, &work->vel, 20.0f * ((bar->speedMul < 1.0f) ? 1.0f : bar->speedMul));
            work->vel.x *= (bar->speed > 0.0f) ? 1 : -1;
            work->vel.z *= (bar->speed > 0.0f) ? 1 : -1;
            if (work->vel.z > 0.0f) {
                work->vel.z = -work->vel.z;
            }
            MgPlayerDespawn(work->player);
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[5], 0.0f, 4.0f, 0);
            Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 180.0f * atan2f(work->vel.x, work->vel.z) / M_PI, 0.0f);
            if (fn_1_18B4(work->mateNo)->state != 1 && lbl_1_bss_24 == -1) {
                lbl_1_bss_18[work->grpNo] = 1;
            }
            Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
            pan = 64.0f * (pos2D.x / 576.0f);
            pan = (pan < 0.0f) ? 0.0f : ((pan > 64.0f) ? 64.0f : pan);
            pan += 32.0f;
            HuAudFXPlayPan(0x88C, pan);
            CharFXPlayPan(work->charNo, 0x240, pan);
            fn_1_218(obj, fn_1_664C);
            return;
        }
    }
}

void fn_1_664C(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        if (pos.y <= -200.0f) {
            pos.y = -200.0f;
            Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
            work->state = 3;
            fn_1_218(obj, fn_1_6778);
            return;
        }
        fn_1_46C(&pos, &pos, &work->vel);
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    }
}

void fn_1_6778(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;
    HuVecF center;
    HuVecF dir;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        fn_1_2A4(&center, 0.0f, 0.0f, 0.0f);
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        fn_1_4A4(&dir, &pos, &center);
        fn_1_4DC(&dir, &dir);
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[8], 0.0f, 0.0f, 0x40000001);
        work->vel.x = 7.0f * dir.x;
        work->vel.y = 30.0f;
        work->vel.z = 7.0f * dir.z;
        if (work->vel.z > 0.0f) {
            work->vel.z = -work->vel.z;
        }
        omVibrate(work->playerNo, 30, 30, 0);
        fn_1_218(obj, fn_1_6924);
    }
}

void fn_1_6924(OMOBJ *obj)
{
    M668_PLAYER *work;
    HuVecF pos;
    HuVecF dir;
    HuVecF vel;
    float len;
    s32 i;
    float dist;
    float velY;
    float power;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_C) {
            fn_1_218(obj, fn_1_6C24);
            return;
        }
        Hu3DModelPosGet(work->player->actor->mdlId, &pos);
        fn_1_46C(&pos, &pos, &work->vel);
        for (i = 0; i < 2; i++) {
            fn_1_4A4(&dir, &pos, &lbl_1_data_94[i]);
            dist = fn_1_4DC(&dir, &dir);
            if (dist <= 350.0f) {
                velY = work->vel.y;
                work->vel.y = 0.0f;
                len = fn_1_4DC(&work->vel, &work->vel);
                vel = work->vel;
                power = fabsf(2.0f * fn_1_404(&work->vel, &dir));
                work->vel.x += work->vel.x + dir.x * power;
                work->vel.y = 0.0f;
                work->vel.z += work->vel.z + dir.z * power;
                fn_1_4DC(&work->vel, &work->vel);
                fn_1_6BC(&work->vel, &work->vel, 7.0f);
                work->vel.y += velY;
                fn_1_6BC(&dir, &dir, 351.0f);
                fn_1_46C(&pos, &lbl_1_data_94[i], &dir);
                break;
            }
        }
        Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
        if (pos.y < -180.0f && work->vel.y < 0.0f) {
            work->vel.y = 0.8f * -work->vel.y;
        }
    }
}

void fn_1_6C24(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        work->timer = 0;
        MgPlayerDespawn(work->player);
        Hu3DModelPosSetV(work->player->actor->mdlId, &lbl_1_data_64[work->posNo]);
        Hu3DModelRotSet(work->player->actor->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(work->player->actor->mdlId, 1.0f, 1.0f, 1.0f);
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[0], 0.0f, 0.0f, 0x40000001);
        Hu3DModelScaleSet(work->player->actor->mdlId, 1.0f, 1.0f, 1.0f);
        work->timer = 0;
        if (lbl_1_bss_24 == work->grpNo) {
            fn_1_218(obj, fn_1_6DF8);
            return;
        }
        Hu3DModelAttrSet(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_218(obj, NULL);
    }
}

void fn_1_6DF8(OMOBJ *obj)
{
    M668_PLAYER *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (work->timer++ >= 60) {
            CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[6], 0.0f, 4.0f, 0);
            fn_1_218(obj, NULL);
            return;
        }
    }
}

void fn_1_6E9C(OMOBJ *obj)
{
    void *work = obj->data;
    if (!lbl_1_bss_20->pause) { (void)0; }
}

void fn_1_6EC8(OMOBJ *obj)
{
    M668_CAMERA *work;
    HuVecF target;
    HuVecF pos;
    HuVecF up;

    work = obj->data;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 40.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->motId = Hu3DMotionCreate(HuDataSelHeapReadNum(DATANUM(DATA_m668, 0x0A), HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
    Hu3DModelKill(work->mdlId);
    Hu3DCameraPosSetV(HU3D_CAM0, &pos, &up, &target);
    work->mdlId = Hu3DModelCameraCreate(work->motId, HU3D_CAM0);
    Hu3DCameraMotionStart(work->mdlId, HU3D_CAM0);
    fn_1_218(obj, fn_1_7014);
}

void fn_1_7014(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (MgSeqModeGet() == MGSEQ_MODE_PREWIN) {
            Hu3DModelKill(work->mdlId);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
            work->timer = 0;
            fn_1_218(obj, fn_1_70A0);
            return;
        }
    }
}

void fn_1_70A0(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (work->timer++ >= 60) {
            HuVecF posTbl[2] = { { -550.0f, 200.0f, 950.0f }, { 550.0f, 200.0f, 950.0f } };
            HuVecF targetTbl[2] = { { -550.0f, 200.0f, 0.0f }, { 550.0f, 200.0f, 0.0f } };
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            Hu3DCameraPerspectiveSet(HU3D_CAM0, 40.0f, 20.0f, 15000.0f, 1.2f);
            Hu3DCameraPosSetV(HU3D_CAM0, &posTbl[lbl_1_bss_24], &up, &targetTbl[lbl_1_bss_24]);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREV, 60);
            work->timer = 0;
            lbl_1_bss_C = 1;
            fn_1_218(obj, fn_1_7240);
            return;
        }
    }
}

void fn_1_7240(OMOBJ *obj)
{
    M668_CAMERA *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (work->timer++ >= 60) {
            lbl_1_bss_8++;
            fn_1_218(obj, NULL);
            return;
        }
    }
}

void fn_1_72CC(OMOBJ *obj)
{
    M668_BAR *work;
    s32 i;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        work->speedMul = 1.0f;
        work->speed = 1.5f;
        if (rand8() % 2 == 1) {
            work->speed *= -1.0f;
        }
        work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m668, 0x09));
        Hu3DModelLayerSet(work->mdlId, 0);
        Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
        work->linkMdlId = Hu3DModelLink(work->mdlId);
        Hu3DModelLayerSet(work->linkMdlId, 2);
        Hu3DModelLayerSet(work->linkMdlId, 6);
        work->angle = (M_PI / 180.0) * (10.0f * work->no);
        for (i = 0; i < 16; i++) {
            work->hist[i] = work->angle;
        }
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelShadowSet(work->linkMdlId);
        fn_1_218(obj, fn_1_7508);
    }
}

void fn_1_7508(OMOBJ *obj)
{
    M668_BAR *work = obj->data;
    if (!lbl_1_bss_20->pause) {
        if (MgSeqModeGet() == MGSEQ_MODE_FADEIN) {
            work->seNo = HuAudFXPlay(0x88E);
            HuAudFXPitchSet(work->seNo, 2000);
            fn_1_218(obj, fn_1_758C);
            return;
        }
    }
}

void fn_1_758C(OMOBJ *obj)
{
    M668_BAR *work = obj->data;
    float speed = (M_PI / 180.0) * (work->speed * work->speedMul);
    s32 i;
    s32 j;
    M668_PLAYER *player;
    float width;
    float midAngle;

    if (!lbl_1_bss_20->pause) {
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        work->angle += speed;
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        {
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF dirA;
            HuVecF dirB;
            HuVecF mid;
            M668_SPHERE planeA;
            M668_SPHERE planeB;
            HuVecF center = { 0.0f, 0.0f, 0.0f };
            HuVecF dir;
            M668_SPHERE sphere;
            width = 25.0f * speed;
            if (speed > 0.0f) {
                fn_1_2A4(&dirA, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirB, sin(work->angle + width), 0.0f, cos(work->angle + width));
            } else {
                fn_1_2A4(&dirB, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirA, sin(work->angle + width), 0.0f, cos(work->angle + width));
            }
            fn_1_434(&planeA.pos, &dirA, &up);
            fn_1_434(&planeB.pos, &dirB, &down);
            planeA.radius = 25.0f;
            planeB.radius = 25.0f;
            midAngle = work->angle + 0.5f * width;
            fn_1_2A4(&mid, sin(midAngle), 0.0f, cos(midAngle));
            fn_1_6BC(&mid, &mid, -100.0f);
            fn_1_46C(&center, &center, &mid);
            fn_1_4DC(&mid, &mid);
            for (j = 0; j < 4; j++) {
                player = fn_1_18B4(j);
                sphere.pos = player->pos;
                sphere.radius = 40.0f;
                fn_1_4A4(&dir, &center, &player->pos);
                fn_1_4DC(&dir, &dir);
                if (fn_1_404(&dir, &mid) > 0.0f && fn_1_1844(&planeA, &sphere) && fn_1_1844(&planeB, &sphere)
                    && player->pos.y < 100.0f) {
                    player->jumpFlag = 1;
                } else {
                    player->jumpFlag = 0;
                }
            }
            if (work->angle >= 2 * M_PI || work->angle <= -2 * M_PI) {
                for (i = 15; i >= 1; i--) {
                    work->hist[i] = work->hist[i - 1];
                }
                work->hist[0] = work->angle;
                work->angle = 0.0f;
                Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
                Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
                HuAudFXStop(work->seNo);
                fn_1_218(obj, fn_1_7B30);
                return;
            }
        }
    }
}

void fn_1_7B30(OMOBJ *obj)
{
    M668_BAR *work = obj->data;
    s32 i;
    if (!lbl_1_bss_20->pause) {
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
            work->seNo = HuAudFXPlay(0x88E);
            fn_1_218(obj, fn_1_7BE8);
            return;
        }
    }
}

void fn_1_7BE8(OMOBJ *obj)
{
    M668_BAR *work;
    float speed;
    s16 pitch;
    s32 i;
    s32 j;
    M668_PLAYER *player;
    float width;
    float midAngle;

    work = obj->data;
    if (!lbl_1_bss_20->pause) {
        speed = (M_PI / 180.0) * (work->speed * work->speedMul);
        if (lbl_1_bss_24 == -1) {
            work->speedMul += 0.004f;
        } else {
            work->speedMul += -work->speedMul / 10.0f;
            if (work->speedMul < 0.0f) {
                work->speedMul = 0.0f;
            }
        }
        if (work->speedMul > 0.01f) {
            pitch = 2000.0f + 1000.0f * work->speedMul;
            if (pitch > 0x2000) {
                pitch = 0x2000;
            }
            HuAudFXPitchSet(work->seNo, pitch);
        } else if (work->seNo != -1) {
            HuAudFXStop(work->seNo);
            work->seNo = -1;
        }
        for (i = 15; i >= 1; i--) {
            work->hist[i] = work->hist[i - 1];
        }
        work->hist[0] = work->angle;
        work->angle += speed;
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        Hu3DModelRotSet(work->linkMdlId, 0.0f, 180.0f * work->angle / M_PI, 0.0f);
        {
            HuVecF up = { 0.0f, 1.0f, 0.0f };
            HuVecF down = { 0.0f, -1.0f, 0.0f };
            HuVecF dirA;
            HuVecF dirB;
            HuVecF mid;
            M668_SPHERE planeA;
            M668_SPHERE planeB;
            HuVecF center = { 0.0f, 0.0f, 0.0f };
            HuVecF dir;
            M668_SPHERE sphere;
            width = 3.0f * speed;
            if (speed > 0.0f) {
                fn_1_2A4(&dirA, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirB, sin(work->angle + width), 0.0f, cos(work->angle + width));
            } else {
                fn_1_2A4(&dirB, sin(work->angle), 0.0f, cos(work->angle));
                fn_1_2A4(&dirA, sin(work->angle + width), 0.0f, cos(work->angle + width));
            }
            fn_1_434(&planeA.pos, &dirA, &up);
            fn_1_434(&planeB.pos, &dirB, &down);
            planeA.radius = 25.0f;
            planeB.radius = 25.0f;
            midAngle = work->angle + 0.5f * width;
            fn_1_2A4(&mid, sin(midAngle), 0.0f, cos(midAngle));
            fn_1_6BC(&mid, &mid, -100.0f);
            fn_1_46C(&center, &center, &mid);
            fn_1_4DC(&mid, &mid);
            for (j = 0; j < 4; j++) {
                player = fn_1_18B4(j);
                if (player->state == 1) {
                    sphere.pos = player->pos;
                    sphere.radius = 40.0f;
                    fn_1_4A4(&dir, &center, &player->pos);
                    fn_1_4DC(&dir, &dir);
                    if (fn_1_404(&dir, &mid) > 0.0f && fn_1_1844(&planeA, &sphere) && fn_1_1844(&planeB, &sphere)
                        && player->pos.y < 100.0f) {
                        player->state = 2;
                        player->barNo = work->no;
                    }
                }
            }
            if (lbl_1_bss_C) {
                Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->linkMdlId, HU3D_ATTR_DISPOFF);
                fn_1_218(obj, NULL);
                return;
            }
        }
    }
}
/* @@END@@ */
