/* @@HEAD@@ */
/* Retail's effect.c does not carry math.h's sqrtf statics in .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
float sqrtf(float x);
double atan2(double y, double x);
#include "REL/mdbankdll.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

/* .bss is laid out in reverse definition order */
ANIMDATA *lbl_1_bss_19F0[2];
HU3D_MODELID lbl_1_bss_19EC;
HU3D_MODELID lbl_1_bss_19EA;
HU3D_MODELID lbl_1_bss_19E8;

s32 lbl_1_data_A20[2] = {
    DATANUM(DATA_mdbank, 73),
    DATANUM(DATA_mdbank, 74),
};

/* @@PART1@@ */
float fn_1_11064(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * (1.0 - HuCos((90.0f / maxTime) * time));
}

void fn_1_1115C(HuVecF *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

float fn_1_1116C(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

float fn_1_111B0(float cur, float target, float speed)
{
    if (cur == target || speed <= 1.0f) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

void fn_1_111F8(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = fn_1_111B0(cur->x, target->x, speed);
    cur->y = fn_1_111B0(cur->y, target->y, speed);
    cur->z = fn_1_111B0(cur->z, target->z, speed);
}

float fn_1_11384(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

float fn_1_11458(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

float fn_1_11540(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((360.0f / maxTime) * time);
}

float fn_1_1161C(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

void fn_1_11678(HuVecF *out, float t, HuVecF *a, HuVecF *b, HuVecF *c)
{
    out->x = fn_1_1161C(a->x, b->x, c->x, t);
    out->y = fn_1_1161C(a->y, b->y, c->y, t);
    out->z = fn_1_1161C(a->z, b->z, c->z, t);
}

void fn_1_11880(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

void fn_1_11900(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

void fn_1_11980(float x, float y, float z)
{
    Hu3DModelPosSet(lbl_1_bss_19EC, x, y, z);
}

void fn_1_119C4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 created = 0;
    float angle;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && created == 0) {
            created = 1;
            data->time = 1;
            data->parManId = 0;
            data->vel.x = frandmod(3) + 1;
            data->vel.y = frandmod(3) + 1;
            data->vel.z = frandmod(3) + 1;
            data->accel.x = 0.0f;
            data->accel.y = frandmod(720) + 360;
            data->accel.z = frandmod(80) + 100;
            data->accel.x = frandmod(360);
            data->speedDecay = 0.0f;
            data->colorIdx = frandmod(180) + 60;
            data->speedDecay = frandmod(60);
            data->scale = 10.0f;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
        } else if (data->time == 1) {
            angle = fn_1_1116C(0.0f, 360.0f, data->accel.x, data->accel.y);
            data->pos.x = data->accel.z * HuSin(angle * data->vel.x);
            data->pos.y = data->accel.z * HuCos(angle * data->vel.y);
            data->pos.z = data->accel.z * HuSin(angle * data->vel.z);
            data->scale = frandmod(30) + 10;
            if (rand8() % 10 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
            }
            data->color.a = fn_1_11384(0.0f, 255.0f, data->speedDecay, data->colorIdx);
            data->accel.x += 1.0f;
            if (data->accel.x > data->accel.y) {
                data->vel.x = frandmod(4) + 1;
                data->vel.y = frandmod(4) + 1;
                data->vel.z = frandmod(4) + 1;
                data->accel.z = frandmod(80) + 100;
                data->accel.x = 0.0f;
                data->accel.y = frandmod(720) + 360;
            }
            data->speedDecay += 1.0f;
            if (data->speedDecay > data->colorIdx) {
                data->speedDecay = 0.0f;
                data->colorIdx = frandmod(180) + 60;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_12120(void)
{
    lbl_1_bss_19EC = Hu3DParticleCreate(lbl_1_bss_19F0[0], 32);
    Hu3DModelPosSet(lbl_1_bss_19EC, 0.0f, 375.0f, -100.0f);
    Hu3DModelScaleSet(lbl_1_bss_19EC, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_19EC, 6);
    Hu3DParticleHookSet(lbl_1_bss_19EC, fn_1_119C4);
    Hu3DParticleBlendModeSet(lbl_1_bss_19EC, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_12204(void)
{
    Hu3DModelKill(lbl_1_bss_19EC);
}

void fn_1_12230(HuVecF *pos, GXColor *color, float maxTime, float scale)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_19EA];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 1;
            break;
        }
    }
    if (i != particle->maxCnt) {
        data->color.r = color->r;
        data->color.g = color->g;
        data->color.b = color->b;
        data->color.a = 0;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        data->scale = 0.0f;
        data->vel.x = 0.0f;
        data->vel.y = maxTime;
        data->accel.x = scale;
        data->accel.y = color->a;
    }
}

void fn_1_12354(HuVecF *pos, GXColor *color, float maxTime, float speed)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_19EA];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 2;
            break;
        }
    }
    if (i != particle->maxCnt) {
        data->color.r = color->r;
        data->color.g = color->g;
        data->color.b = color->b;
        data->color.a = color->a;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        data->vel.x = 0.0f;
        data->vel.y = maxTime;
        data->vel.z = speed;
        data->accel.x = pos->x;
        data->accel.y = pos->y;
        data->accel.z = pos->z;
        data->speedDecay = frandmod(100) - 50;
        data->colorIdx = frandmod(100) - 50;
        data->scaleBase = 0.0f;
        PSVECNormalize((Vec *)&data->speedDecay, (Vec *)&data->speedDecay);
    }
}

void fn_1_124F4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float t;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 1) {
            data->scale = fn_1_11458(0.0f, data->accel.x, data->vel.x, data->vel.y);
            data->color.a = fn_1_11384(0.0f, data->accel.y, data->vel.x, data->vel.y);
            data->vel.x += 1.0f;
            if (data->vel.x > data->vel.y) {
                data->scale = 0.0f;
                data->time = 0;
            }
        } else if (data->time == 2) {
            t = fn_1_11458(0.0f, data->vel.z, data->vel.x, data->vel.y);
            data->scale = frandmod(6) + 1;
            data->pos.x = data->accel.x + data->speedDecay * t;
            data->pos.y = data->accel.y + data->colorIdx * t;
            data->pos.z = data->accel.z + data->scaleBase * t;
            data->vel.x += 1.0f;
            if (data->vel.x > data->vel.y) {
                data->scale = 0.0f;
                data->time = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_12984(void)
{
    lbl_1_bss_19EA = Hu3DParticleCreate(lbl_1_bss_19F0[1], 1000);
    Hu3DModelPosSet(lbl_1_bss_19EA, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_19EA, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_19EA, 6);
    Hu3DParticleHookSet(lbl_1_bss_19EA, fn_1_124F4);
    Hu3DParticleBlendModeSet(lbl_1_bss_19EA, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_12A68(void)
{
    Hu3DModelKill(lbl_1_bss_19EA);
}

void fn_1_12A94(float x, float y, float z)
{
    Hu3DModelPosSet(lbl_1_bss_19E8, x, y, 100.0f + z);
}

void fn_1_12AE8(s16 time)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_19E8];
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = time;
    }
}

void fn_1_12B60(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            if (rand8() % 5 == 0) {
                data->color.r = 0x30;
                data->color.g = 0x30;
                data->color.b = 0x30;
                data->color.a = frandmod(24) + 0x30;
                data->scale = frandmod(100) + 600;
            }
        } else if (data->time == 1) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            if (rand8() % 5 == 0) {
                data->color.r = 0x40;
                data->color.g = 0x40;
                data->color.b = 0x40;
                data->color.a = frandmod(24) + 0x5C;
                data->scale = frandmod(100) + 600;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_12D98(void)
{
    lbl_1_bss_19E8 = Hu3DParticleCreate(lbl_1_bss_19F0[1], 4);
    Hu3DModelPosSet(lbl_1_bss_19E8, 0.0f, 375.0f, 100.0f);
    Hu3DModelScaleSet(lbl_1_bss_19E8, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_19E8, 6);
    Hu3DParticleHookSet(lbl_1_bss_19E8, fn_1_12B60);
    Hu3DParticleBlendModeSet(lbl_1_bss_19E8, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_12E7C(void)
{
    Hu3DModelKill(lbl_1_bss_19E8);
}

void fn_1_12EA8(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_19F0[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_A20[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    fn_1_12120();
    fn_1_12984();
    fn_1_12D98();
}

void fn_1_1317C(void)
{
    fn_1_12204();
    fn_1_12A68();
    fn_1_12E7C();
}

void fn_1_131C8(HuVecF *pos)
{
    GXColor color1 = { 0x28, 0x28, 0x28, 0xFF };
    GXColor color2 = { 0xFF, 0xFF, 0xFF, 0xFF };
    s16 i;
    pos->z += 20.0f;
    fn_1_12230(pos, &color1, frandmod(6) + 6, frandmod(300) + 300);
    for (i = 0; i < 30; i++) {
        fn_1_12354(pos, &color2, 10.0f, frandmod(70) + 80);
    }
}

void fn_1_13598(HuVecF *pos)
{
    GXColor color = { 0x40, 0x40, 0x40, 0x80 };
    s16 i;
    pos->z += 20.0f;
    for (i = 0; i < 10; i++) {
        fn_1_12230(pos, &color, 60.0f, frandmod(500) + 500);
    }
}

void fn_1_13764(s16 time)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_19E8];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = time;
    }
}

/* @@END@@ */
