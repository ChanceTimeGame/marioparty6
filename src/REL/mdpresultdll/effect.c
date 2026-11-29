/* @@HEAD@@ */
/* Retail's effect.c does not carry math.h's sqrtf statics in .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
float sqrtf(float x);
double atan2(double y, double x);
/* callers in mdpresult.c pass an s16 memberNo (the header's view); the definitions here
   take an int, as their code shows */
#define fn_1_20208 fn_1_20208_proto
#define fn_1_2035C fn_1_2035C_proto
#include "REL/mdpresultdll.h"
#undef fn_1_20208
#undef fn_1_2035C
void fn_1_20208(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
void fn_1_2035C(HUSPR_GROUPID grpId, s32 memberNo, s16 value);
#include "game/data.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

/* .bss is laid out in reverse definition order */
ANIMDATA *lbl_1_bss_14C8[7];
HU3D_MODELID lbl_1_bss_14C6;
HU3D_MODELID lbl_1_bss_14C4;
HU3D_MODELID lbl_1_bss_14C2;
HU3D_MODELID lbl_1_bss_14B0[9];
HU3D_MODELID lbl_1_bss_1490[4][4];
HU3D_MODELID lbl_1_bss_1480[8];
MDPRESULT_TRAIL lbl_1_bss_1320[8];
ANIMDATA *lbl_1_bss_131C;
s16 lbl_1_bss_131A;
s16 lbl_1_bss_1318;

s32 lbl_1_data_788[7] = {
    DATANUM(DATA_mdpresult, 54),
    DATANUM(DATA_mdpresult, 51),
    DATANUM(DATA_mdpresult, 52),
    DATANUM(DATA_mdpresult, 53),
    DATANUM(DATA_mdpresult, 55),
    DATANUM(DATA_mdpresult, 57),
    DATANUM(DATA_mdpresult, 56),
};

/* @@PART1@@ */
void fn_1_1F868(HuVecF *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

float fn_1_1F878(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

float fn_1_1F8BC(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

float fn_1_1F8EC(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return c * (t * t) + (a * (u * u) + 2.0f * (b * (u * t)));
}

void fn_1_1F948(HuVecF *out, HuVecF *a, HuVecF *b, HuVecF *c, float t)
{
    out->x = fn_1_1F8EC(a->x, b->x, c->x, t);
    out->y = fn_1_1F8EC(a->y, b->y, c->y, t);
    out->z = fn_1_1F8EC(a->z, b->z, c->z, t);
}

void fn_1_1FB50(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = fn_1_1F8BC(cur->x, target->x, speed);
    cur->y = fn_1_1F8BC(cur->y, target->y, speed);
    cur->z = fn_1_1F8BC(cur->z, target->z, speed);
}

float fn_1_1FC94(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * HuSin((90.0f / maxTime) * time);
}

float fn_1_1FD7C(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (end - start) * (1.0 - HuCos((90.0f / maxTime) * time));
}

float fn_1_1FE74(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

float fn_1_1FF48(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f || time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((360.0f / maxTime) * time);
}

void fn_1_2001C(HU3D_MODELID mdlId, HuVecF *a, HuVecF *b)
{
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    HuVecF out;
    if (a) {
        pos.x += a->x;
        pos.y += a->y;
        pos.z += a->z;
    }
    if (b) {
        pos.x += b->x;
        pos.y += b->y;
        pos.z += b->z;
    }
    Hu3D2Dto3D(&pos, 1, &out);
    Hu3DModelPosSet(mdlId, out.x, out.y, out.z);
}

void fn_1_20108(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

void fn_1_20188(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

void fn_1_20208(HUSPR_GROUPID grpId, s32 memberNo, s16 value)
{
    s16 digit = value / 100;
    HuSprBankSet(grpId, memberNo, digit);
    if (digit == 0) {
        HuSprBankSet(grpId, memberNo, 10);
    }
    digit = (value - digit * 100) / 10;
    HuSprBankSet(grpId, memberNo + 1, digit);
    if (digit == 0 && value / 100 == 0) {
        HuSprAttrSet(grpId, memberNo + 1, HUSPR_ATTR_DISPOFF);
    }
    digit = value - (value / 10) * 10;
    HuSprBankSet(grpId, memberNo + 2, digit);
}

void fn_1_2035C(HUSPR_GROUPID grpId, s32 memberNo, s16 value)
{
    s16 digit = value / 100;
    HuSprBankSet(grpId, memberNo, digit);
    if (digit == 0) {
        HuSprAttrSet(grpId, memberNo, HUSPR_ATTR_DISPOFF);
    }
    digit = (value - digit * 100) / 10;
    HuSprBankSet(grpId, memberNo + 1, digit);
    if (digit == 0 && value / 100 == 0) {
        HuSprAttrSet(grpId, memberNo + 1, HUSPR_ATTR_DISPOFF);
    }
    digit = value - (value / 10) * 10;
    HuSprBankSet(grpId, memberNo + 2, digit);
}

void fn_1_204B0(float speed)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14C6];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    Hu3DModelLayerSet(lbl_1_bss_14C6, 1);
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->colorIdx = speed;
    }
}

void fn_1_20554(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *glow;
    s16 i;
    s16 alpha;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt / 2; i++, data++) {
        if (data->time == 0) {
            glow = &particle->data[particle->maxCnt / 2 + i];
            glow->vel.x = 0.0f;
            glow->vel.y = frandmod(10) + 5;
            data->time = 1;
            data->scale = frandmod(5) + 5;
            data->pos.x = frandmod(2000) - 1000;
            data->pos.y = frandmod(1000);
            data->pos.z = -frandmod(2000) + 1000;
            data->color.r = 0x88;
            data->color.g = 0x88;
            data->color.b = 0xFF;
            data->color.a = 0;
            data->vel.x = 0.0f;
            data->vel.y = frandmod(120) + 120;
            data->vel.z = frandmod(80) + 80;
            data->accel.x = 1.0f;
            data->colorIdx = 0.0f;
        } else if (data->time == 1) {
            glow = &particle->data[particle->maxCnt / 2 + i];
            if (i % 2 == 0) {
                data->pos.x += 0.01f * frandmod(10);
            } else {
                data->pos.x -= 0.01f * frandmod(10);
            }
            data->pos.y += 0.25f + 0.01f * frandmod(10);
            data->pos.y += data->colorIdx;
            if (data->pos.y < -400.0f) {
                data->pos.y = 1000.0f;
            }
            data->accel.x = fn_1_1FE74(0.0f, 1.0f, data->vel.x, data->vel.y);
            data->scale = 3.0f;
            glow->scale = fn_1_1F8BC(glow->scale, 20.0f + data->scale, 10.0f);
            glow->pos.x = data->pos.x;
            glow->pos.y = data->pos.y;
            glow->pos.z = data->pos.z;
            glow->color.r = 0x88;
            glow->color.g = 0x88;
            glow->color.b = 0xFF;
            glow->color.a = 0x40;
            data->color.r = 0x88;
            data->color.g = 0x88;
            data->color.b = 0xFF;
            data->color.a = 0xFF;
            alpha = data->vel.z * data->accel.x;
            data->color.a = alpha;
            alpha = 0.8f * (data->color.a * data->accel.x);
            glow->color.a = alpha;
            data->vel.x += 1.0f;
            if (data->vel.x > data->vel.y) {
                data->time = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_20BC8(void)
{
    lbl_1_bss_14C6 = Hu3DParticleCreate(lbl_1_bss_14C8[0], 600);
    Hu3DModelPosSet(lbl_1_bss_14C6, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_14C6, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_14C6, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_14C6, 2);
    Hu3DParticleHookSet(lbl_1_bss_14C6, fn_1_20554);
    Hu3DParticleBlendModeSet(lbl_1_bss_14C6, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_20CE0(void)
{
    Hu3DModelKill(lbl_1_bss_14C6);
}

void fn_1_20D0C(s16 no, HuVecF *pos, float alpha)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14C4];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    float a;
    data->vel.x = pos->x;
    data->vel.y = pos->y;
    data->vel.z = pos->z;
    a = 64.0f * alpha;
    data->color.a = a;
}

void fn_1_20DAC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    s16 no = 0;
    HuVecF posTbl[4] = {
        { -270.0f, 140.0f, 0.0f },
        { -90.0f, 140.0f, 0.0f },
        { 90.0f, 140.0f, 0.0f },
        { 270.0f, 140.0f, 0.0f }
    };
    HU3D_PARTICLE_DATA *data;
    s16 i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->scale = 400.0f;
        data->color.r = 0xFF;
        data->color.g = 0xFF;
        data->color.b = 0xFF;
        data->pos.x = data->vel.x;
        data->pos.y = data->vel.y;
        data->pos.z = data->vel.z;
    }
}

void fn_1_20E9C(void)
{
    lbl_1_bss_14C4 = Hu3DParticleCreate(lbl_1_bss_14C8[0], 4);
    Hu3DModelPosSet(lbl_1_bss_14C4, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_14C4, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_14C4, 2);
    Hu3DParticleHookSet(lbl_1_bss_14C4, fn_1_20DAC);
    Hu3DParticleBlendModeSet(lbl_1_bss_14C4, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_20F80(void)
{
    Hu3DModelKill(lbl_1_bss_14C4);
}

void fn_1_20FAC(void)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14C2];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    Hu3DModelAttrReset(lbl_1_bss_14C2, HU3D_ATTR_DISPOFF);
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
    }
}

void fn_1_2104C(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    GXColor colorTbl[7] = {
        { 0xFF, 0x5A, 0x5A, 0x00 },
        { 0xFF, 0x5A, 0xFF, 0x00 },
        { 0x64, 0x5A, 0xFF, 0x00 },
        { 0x5A, 0xFF, 0xFF, 0x00 },
        { 0x5A, 0xFF, 0x5A, 0x00 },
        { 0xFF, 0xFF, 0x5A, 0x00 },
        { 0xFF, 0xB4, 0x5A, 0x00 }
    };
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 colorNo;
    float t;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 1;
            if (i % 2 == 0) {
                data->speedDecay = frandmod(50);
            } else {
                data->speedDecay = -frandmod(50);
            }
            data->colorIdx = frandmod(100) - 50;
            data->scaleBase = 0.0f;
            PSVECNormalize((Vec *)&data->speedDecay, (Vec *)&data->speedDecay);
            data->scale = frandmod(50) + 50;
            colorNo = rand8() % 7;
            data->color.r = colorTbl[colorNo].r;
            data->color.g = colorTbl[colorNo].g;
            data->color.b = colorTbl[colorNo].b;
            data->color.a = 0xFF;
            data->vel.x = 0.0f;
            data->vel.y = frandmod(90) + 60;
            data->vel.z = 0.005f * (frandmod(100) - 50);
            data->accel.y = frandmod(10) + 10;
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
        } else if (data->time == 1) {
            t = fn_1_1FC94(1.0f, 0.0f, data->vel.x, data->vel.y);
            data->zRot += data->vel.z;
            data->color.a = 255.0f * t;
            data->pos.x += data->speedDecay * data->accel.y;
            data->pos.y += data->colorIdx * data->accel.y;
            data->pos.z += data->scaleBase * data->accel.y;
            if ((data->vel.x += 1.0f) > data->vel.y) {
                data->time = 0;
                data->color.a = 0;
                data->scale = 0.0f;
            }
        }
    }
}

void fn_1_21604(void)
{
    lbl_1_bss_14C2 = Hu3DParticleCreate(lbl_1_bss_14C8[5], 128);
    Hu3DModelPosSet(lbl_1_bss_14C2, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_14C2, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_14C2, 1);
    Hu3DModelAttrSet(lbl_1_bss_14C2, HU3D_ATTR_DISPOFF);
    Hu3DParticleHookSet(lbl_1_bss_14C2, fn_1_2104C);
}

void fn_1_216E8(void)
{
    Hu3DModelKill(lbl_1_bss_14C2);
}

void fn_1_21714(s16 no, s16 num, HuVecF *pos, float range, GXColor *color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14B0[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = particle->data;
    if (num > 0) {
        data->parManId = num;
    }
    if (pos) {
        data->vel.x = pos->x;
        data->vel.y = pos->y;
        data->vel.z = pos->z;
    }
    if (range > 0.0f) {
        data->accel.x = range;
    }
    if (color) {
        data->color.r = color->r;
        data->color.g = color->g;
        data->color.b = color->b;
        data->color.a = 0;
    }
    data->accel.y = 0.0f;
}

void fn_1_217EC(s16 no, s16 num, HuVecF *pos, float range, GXColor *color, float gravity)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14B0[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = particle->data;
    fn_1_21714(no, num, pos, range, color);
    data->accel.y = gravity;
}

void fn_1_21904(s16 no, s16 num, HuVecF *pos, float range, GXColor *color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14B0[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
        data->parManId = 0;
        data->scale = 0.0f;
    }
    data = particle->data;
    data->time = 1;
    fn_1_21714(no, num, pos, range, color);
    modelP->attr &= ~HU3D_ATTR_DISPOFF;
}

void fn_1_21A70(s16 no)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14B0[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = particle->data;
    data->time = 0;
}

void fn_1_21AD0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE_DATA *first;
    s16 i;
    s16 num;
    u16 ofs;
    u16 color;
    num = 0;
    first = particle->data;
    for (i = 1, data = particle->data + 1; i < particle->maxCnt; i++, data++) {
        if (first->time == 1 && data->time == 0 && num < first->parManId) {
            num++;
            data->time = 1;
            data->parManId = (rand8() % 30) + 30;
            data->vel.x = (first->vel.x + frandmod((u32)first->accel.x)) - first->accel.x / 2.0f;
            data->vel.y = (first->vel.y + frandmod((u32)first->accel.x)) - first->accel.x / 2.0f;
            data->vel.z = (first->vel.z + frandmod((u32)first->accel.x)) - first->accel.x / 2.0f;
            data->accel.x = 0.0f;
            data->accel.z = 0.1f * (frandmod(10) - 5);
            data->speedDecay = 0.1f * (frandmod(10) - 5);
            data->colorIdx = -1.0f * (frandmod(5) + 1);
            data->scaleBase = 0.1f * (frandmod(10) - 5);
            ofs = rand8() % 128;
            color = first->color.r + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = first->color.g + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = first->color.b + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = 0;
            data->zRot += data->accel.z;
            data->scale = 0.0f;
            data->pos.x = data->vel.x;
            data->pos.y = data->vel.y;
            data->pos.z = data->vel.z;
        }
        if (data->time >= 1) {
            data->pos.x += data->speedDecay;
            data->pos.y += data->colorIdx + first->accel.y;
            data->pos.z += data->scaleBase;
            data->scale = frandmod(13);
            data->color.a = fn_1_1F878(255.0f, 0.0f, data->time, data->parManId);
            if (++data->time > data->parManId) {
                data->time = 0;
                data->scale = 0.0f;
            }
        }
    }
    if (first->time == 0) {
        for (i = 1, data = particle->data + 1; i < particle->maxCnt; i++, data++) {
            if (data->time != 0) {
                break;
            }
        }
        if (i == particle->maxCnt) {
            modelP->attr |= HU3D_ATTR_DISPOFF;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_22080(void)
{
    s16 i;
    for (i = 0; i < 9; i++) {
        lbl_1_bss_14B0[i] = Hu3DParticleCreate(lbl_1_bss_14C8[0], 64);
        Hu3DModelPosSet(lbl_1_bss_14B0[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_14B0[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_14B0[i], 2);
        Hu3DModelAttrSet(lbl_1_bss_14B0[i], HU3D_ATTR_DISPOFF);
        Hu3DParticleHookSet(lbl_1_bss_14B0[i], fn_1_21AD0);
        Hu3DParticleBlendModeSet(lbl_1_bss_14B0[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_221EC(void)
{
    s16 i;
    for (i = 0; i < 9; i++) {
        Hu3DModelKill(lbl_1_bss_14B0[i]);
    }
}

void fn_1_22244(s16 no, HuVecF *pos)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 j;
    for (i = 0; i < 4; i++) {
        modelP = &Hu3DData[lbl_1_bss_1490[no][i]];
        particle = modelP->hookData;
        for (j = 0, data = particle->data; j < particle->maxCnt; j++, data++) {
            data->time = 0;
            data->parManId = 0;
            data->scale = 0.0f;
        }
        modelP->attr &= ~HU3D_ATTR_DISPOFF;
        Hu3DModelPosSetV(lbl_1_bss_1490[no][i], pos);
    }
}

void fn_1_22348(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    u16 i;
    u16 color;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 1;
            data->parManId = frandmod(30) + 20;
            color = rand8() + 128;
            color = color & 0xFF;
            data->color.r = color;
            color = rand8() + 128;
            color = color & 0xFF;
            data->color.g = color;
            color = rand8() % 204;
            color = color & 0xFF;
            data->color.b = color;
            data->color.a = 0;
            data->scale = 25.0f + frandmod(20);
            data->vel.x = frandmod(100) - 50;
            data->vel.y = frandmod(100) - 50;
            data->vel.z = frandmod(100) - 50;
            PSVECNormalize((Vec *)&data->vel, (Vec *)&data->vel);
            data->accel.x = 0.0f;
            data->accel.y = frandmod(50) + 150;
            data->zRot = 0.1f * (frandmod(10) - 5);
            data->speedDecay = 0.1f * (frandmod(10) - 5);
            data->colorIdx = -1.0f * (frandmod(5) + 1);
            data->scaleBase = 0.1f * (frandmod(10) - 5);
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
        } else if (data->time < 100) {
            data->accel.x = fn_1_1FC94(0.0f, data->accel.y, data->time, data->parManId);
            data->pos.x = data->speedDecay + data->vel.x * data->accel.x;
            data->pos.y = data->colorIdx + data->vel.y * data->accel.x;
            data->pos.z = data->scaleBase + data->vel.z * data->accel.x;
            data->speedDecay += data->speedDecay / 20.0f;
            data->colorIdx += data->colorIdx / 20.0f;
            data->scaleBase += data->scaleBase / 20.0f;
            data->color.a = fn_1_1FC94(255.0f, 0.0f, data->time, data->parManId);
            if (++data->time > data->parManId) {
                data->time = 100;
            }
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time != 100) {
            break;
        }
    }
    if (i == particle->maxCnt) {
        modelP->attr |= HU3D_ATTR_DISPOFF;
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_22A4C(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            lbl_1_bss_1490[i][j] = Hu3DParticleCreate(lbl_1_bss_14C8[j], 16);
            Hu3DModelPosSet(lbl_1_bss_1490[i][j], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_1490[i][j], 1.0f, 1.0f, 1.0f);
            Hu3DModelLayerSet(lbl_1_bss_1490[i][j], 2);
            Hu3DModelAttrSet(lbl_1_bss_1490[i][j], HU3D_ATTR_DISPOFF);
            Hu3DParticleHookSet(lbl_1_bss_1490[i][j], fn_1_22348);
            Hu3DParticleBlendModeSet(lbl_1_bss_1490[i][j], HU3D_PARTICLE_BLEND_ADDCOL);
        }
    }
}

void fn_1_22C38(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelKill(lbl_1_bss_1490[i][j]);
        }
    }
}

void fn_1_22CBC(MDPRESULT_TRAIL *work)
{
    s16 i;
    for (i = work->num - 1; i >= 1; i--) {
        work->pos[i - 1].y -= 0.001f;
        work->pos[i].x = work->ofs.x + work->pos[i - 1].x;
        work->pos[i].y = work->ofs.y + work->pos[i - 1].y;
        work->pos[i].z = work->ofs.z + work->pos[i - 1].z;
    }
    if (work->type == 0) {
        if (work->mode == 1) {
            work->color.a += 5;
            if (work->color.a >= 255) {
                work->color.a = 255;
            }
        } else {
            work->color.a -= 5;
            if (work->color.a <= 0) {
                work->color.a = 0;
                Hu3DModelAttrSet(lbl_1_bss_1480[work->mdlNo], HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_22E48(MDPRESULT_TRAIL *work)
{
    work->pos[0].x += 25.0f * work->vel.x;
    work->pos[0].y += 25.0f * work->vel.y;
    work->pos[0].z += 25.0f * work->vel.z;
    if (work->pos[0].y < -2000.0f) {
        Hu3DModelAttrSet(lbl_1_bss_1480[work->mdlNo], HU3D_ATTR_DISPOFF);
    }
    work->vel.x += 0.001f * (frandmod(100) - 50);
    work->vel.y -= 0.025f;
}

void fn_1_22F80(HU3D_MODEL *modelP, Mtx *mtx)
{
    MDPRESULT_TRAIL *work = modelP->hookData;
    HuVecF dir;
    u8 alpha[100];
    HuVecF vtx[100][2];
    float a;
    s16 i;
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    if (work->type == 0) {
        HuSprTexLoad(lbl_1_bss_131C, 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else {
        HuSprTexLoad(lbl_1_bss_14C8[6], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    for (i = 0; i < work->num; i++) {
        if (i < work->num - 1) {
            dir.x = (work->pos[i + 1].x - work->pos[i].x) - 0.001f;
            dir.y = work->pos[i + 1].y - work->pos[i].y;
            dir.z = 0.0f;
            PSVECNormalize((Vec *)&dir, (Vec *)&dir);
        }
        vtx[i][0].x = work->pos[i].x + -dir.y * work->width;
        vtx[i][0].y = work->pos[i].y + dir.x * work->width;
        vtx[i][0].z = work->pos[i].z;
        vtx[i][1].x = work->pos[i].x + dir.y * work->width;
        vtx[i][1].y = work->pos[i].y + -dir.x * work->width;
        vtx[i][1].z = work->pos[i].z;
        if (work->type == 0) {
            a = 255.0f - (255.0f / (work->num - 2)) * i;
            if (a < 0.0f) {
                a = 0.0f;
            }
            if (a > 255.0f) {
                a = 255.0f;
            }
            alpha[i] = a;
        } else {
            alpha[i] = 255;
        }
    }
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (work->num - 2) * 2);
    for (i = 0; i < work->num - 2; i++) {
        GXPosition3f32(vtx[i][0].x, vtx[i][0].y, vtx[i][0].z);
        GXColor4u8(work->color.r, work->color.g, work->color.b, alpha[i]);
        GXTexCoord2f32((1.0f / work->num) * i, 1.0f);
        GXPosition3f32(vtx[i][1].x, vtx[i][1].y, vtx[i][1].z);
        GXColor4u8(work->color.r, work->color.g, work->color.b, alpha[i]);
        GXTexCoord2f32((1.0f / work->num) * i, 0.0f);
    }
    GXEnd();
    fn_1_22CBC(work);
    if (work->type == 1) {
        fn_1_22E48(work);
    }
}

/* @@PART2@@ */
void fn_1_23AA8(void)
{
    MDPRESULT_TRAIL *work;
    HU3D_MODEL *modelP;
    s16 i;
    s16 j;
    lbl_1_bss_131C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mdpresult, 54), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 8; i++) {
        work = &lbl_1_bss_1320[i];
        lbl_1_bss_1480[i] = Hu3DHookFuncCreate(fn_1_22F80);
        Hu3DModelLayerSet(lbl_1_bss_1480[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_1480[i], HU3D_ATTR_DISPOFF);
        work->mdlNo = i;
        work->mode = 0;
        work->width = 30;
        work->num = 50;
        work->pos = HuMemDirectMallocNum(HEAP_MODEL, work->num * sizeof(HuVecF), HU_MEMNUM_OVL);
        work->ofs.x = work->ofs.y = work->ofs.z = 0.0f;
        work->color.r = work->color.g = work->color.b = work->color.a = 0;
        for (j = 0; j < work->num; j++) {
            work->pos[j].x = work->pos[j].y = work->pos[j].z = 0.0f;
        }
        modelP = &Hu3DData[lbl_1_bss_1480[i]];
        modelP->hookData = work;
    }
}

void fn_1_23C88(void)
{
    HU3D_MODEL *modelP;
    s16 i;
    for (i = 0; i < 8; i++) {
        HuMemDirectFree(lbl_1_bss_1320[i].pos);
        modelP = &Hu3DData[lbl_1_bss_1480[i]];
        modelP->hookData = NULL;
        Hu3DModelKill(lbl_1_bss_1480[i]);
    }
}

void fn_1_23D38(s16 no, HuVecF *pos, float ofsY)
{
    MDPRESULT_TRAIL *work = &lbl_1_bss_1320[no];
    work->pos[0].x = pos->x;
    work->pos[0].y = pos->y;
    work->pos[0].z = pos->z;
    work->ofs.x = work->ofs.y = work->ofs.z = 0.0f;
    work->ofs.y = ofsY;
}

void fn_1_23DA0(s16 no, GXColor *color, HuVecF *pos)
{
    MDPRESULT_TRAIL *work = &lbl_1_bss_1320[no];
    s16 i;
    work->mode = 1;
    work->color.r = color->r;
    work->color.g = color->g;
    work->color.b = color->b;
    work->color.a = 0;
    work->type = 0;
    for (i = 0; i < work->num; i++) {
        work->pos[i].x = pos->x;
        work->pos[i].y = pos->y;
        work->pos[i].z = pos->z;
        work->pos[i].y -= 0.001f * i;
    }
    Hu3DModelAttrReset(lbl_1_bss_1480[no], HU3D_ATTR_DISPOFF);
}

void fn_1_23EF0(HuVecF *pos)
{
    GXColor colorTbl[8] = {
        { 0xFF, 0x00, 0x00, 0x00 },
        { 0xFF, 0x00, 0xFF, 0x00 },
        { 0x32, 0x00, 0xFF, 0x00 },
        { 0x00, 0xFF, 0xFF, 0x00 },
        { 0x00, 0xFF, 0x00, 0x00 },
        { 0xFF, 0xFF, 0x00, 0x00 },
        { 0xFF, 0x96, 0x00, 0x00 },
        { 0xFF, 0xFF, 0xFF, 0x00 }
    };
    MDPRESULT_TRAIL *work;
    s16 i;
    s16 j;
    for (i = 0; i < 8; i++) {
        work = &lbl_1_bss_1320[i];
        work->mode = 1;
        work->color.r = colorTbl[i].r;
        work->color.g = colorTbl[i].g;
        work->color.b = colorTbl[i].b;
        work->color.a = 0;
        work->type = 1;
        work->ofs.x = work->ofs.y = work->ofs.z = 0.0f;
        work->ofs.y -= 5.0f;
        work->width = 10;
        if (i % 2 == 0) {
            work->vel.x = frandmod(50);
        } else {
            work->vel.x = -frandmod(50);
        }
        work->vel.y = frandmod(100);
        work->vel.z = 0.0f;
        PSVECNormalize((Vec *)&work->vel, (Vec *)&work->vel);
        for (j = 0; j < work->num; j++) {
            work->pos[j].x = pos->x;
            work->pos[j].y = pos->y;
            work->pos[j].z = pos->z;
            work->pos[j].y -= 0.001f * j;
        }
        Hu3DModelAttrReset(lbl_1_bss_1480[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_2429C(s16 no)
{
    MDPRESULT_TRAIL *work = &lbl_1_bss_1320[no];
    work->mode = 0;
    Hu3DModelAttrSet(lbl_1_bss_1480[no], HU3D_ATTR_DISPOFF);
}

void fn_1_24308(s16 no, float time)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_131A];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    data->time = 2;
    data->vel.z = time;
}

void fn_1_2436C(s16 no, HuVecF *pos)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_131A];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    data->pos.x = pos->x;
    data->pos.y = pos->y;
    data->pos.z = pos->z;
}

void fn_1_243DC(s16 no, HuVecF *pos, GXColor *color, float maxTime, float outTime, float scale, s16 type)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_131A];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    data->time = 1;
    if (type == 1) {
        data->time = 3;
    }
    data->pos.x = pos->x;
    data->pos.y = pos->y;
    data->pos.z = pos->z;
    data->scale = 0.0f;
    data->color.r = color->r;
    data->color.g = color->g;
    data->color.b = color->b;
    data->color.a = color->a;
    data->vel.x = 0.0f;
    data->vel.y = maxTime;
    data->vel.z = outTime;
    data->speedDecay = color->r;
    data->colorIdx = color->g;
    data->scaleBase = color->b;
    data->accel.x = scale;
    data->accel.y = color->a;
}

void fn_1_24554(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    u16 ofs;
    u16 color;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 1) {
            if (data->vel.y > 0.0f) {
                data->scale = fn_1_1FC94(0.0f, data->accel.x, data->vel.x, data->vel.y);
                data->color.a = fn_1_1FC94(0.0f, data->accel.y, data->vel.x, data->vel.y);
                if ((data->vel.x += 1.0f) > data->vel.y) {
                    data->time = 2;
                    data->vel.x = 0.0f;
                }
            }
        } else if (data->time == 2) {
            if (data->vel.z > 0.0f) {
                data->color.a = fn_1_1FC94(data->accel.y, 0.0f, data->vel.x, data->vel.y);
                if ((data->vel.x += 1.0f) > data->vel.z) {
                    data->time = 0;
                    data->scale = 0.0f;
                }
            }
        } else if (data->time == 3) {
            data->scale = data->accel.x + rand8() % 20;
            ofs = rand8() % 128;
            color = data->speedDecay + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = data->colorIdx + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = data->scaleBase + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = data->accel.y;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_24AD0(void)
{
    lbl_1_bss_131A = Hu3DParticleCreate(lbl_1_bss_14C8[0], 100);
    Hu3DModelPosSet(lbl_1_bss_131A, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_131A, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_131A, 2);
    Hu3DParticleHookSet(lbl_1_bss_131A, fn_1_24554);
    Hu3DParticleBlendModeSet(lbl_1_bss_131A, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_24BB4(void)
{
    Hu3DModelKill(lbl_1_bss_131A);
}

void fn_1_24BE0(HuVecF *pos)
{
    Hu3DModelPosSetV(lbl_1_bss_1318, pos);
    Hu3DModelAttrReset(lbl_1_bss_1318, HU3D_ATTR_DISPOFF);
}

void fn_1_24C28(void)
{
    Hu3DModelAttrSet(lbl_1_bss_1318, HU3D_ATTR_DISPOFF);
}

void fn_1_24C58(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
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
        if (data->time == 0) {
            data->attr |= HU3D_PARTICLE_ATTR_SCALEY;
            data->accel.x = 0.0f;
            data->accel.y = frandmod(60) + 60;
            data->accel.z = frandmod(360);
            data->scaleBase = -(frandmod(2) + 1);
            data->zRot = MTXDegToRad(data->accel.z);
            if (i < 16) {
                data->vel.z = frandmod(25) + 350;
            } else {
                data->vel.z = frandmod(25) + 150;
            }
            data->vel.x = data->vel.z * -HuSin(MTXRadToDeg(data->zRot));
            data->vel.y = data->vel.z * HuCos(MTXRadToDeg(data->zRot));
            data->scale = 0.4f * data->vel.z;
            data->scaleY = 3.0f * data->vel.z;
            data->color.r = 0xFF;
            data->color.g = 0xFF;
            data->color.b = 0xFF;
            data->color.a = 0xCC;
            data->pos.x = data->vel.x;
            data->pos.y = data->vel.y;
            data->pos.z = 0.0f;
            data->time = 1;
        } else {
            t = fn_1_1FE74(0.0f, 1.0f, data->accel.x, data->accel.y);
            data->color.a = 255.0f * t;
            data->accel.z += data->scaleBase;
            data->zRot = MTXDegToRad(data->accel.z);
            data->vel.x = data->vel.z * -HuSin(MTXRadToDeg(data->zRot));
            data->vel.y = data->vel.z * HuCos(MTXRadToDeg(data->zRot));
            data->pos.x = data->vel.x;
            data->pos.y = data->vel.y;
            data->pos.z = 0.0f;
            if ((data->accel.x += 1.0f) > data->accel.y) {
                data->accel.x = 0.0f;
                data->accel.y = frandmod(60) + 60;
                data->accel.z = frandmod(360);
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_251D4(void)
{
    lbl_1_bss_1318 = Hu3DParticleCreate(lbl_1_bss_14C8[6], 32);
    Hu3DModelPosSet(lbl_1_bss_1318, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1318, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_1318, 2);
    Hu3DModelAttrSet(lbl_1_bss_1318, HU3D_ATTR_DISPOFF);
    Hu3DParticleHookSet(lbl_1_bss_1318, fn_1_24C58);
    Hu3DParticleBlendModeSet(lbl_1_bss_1318, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_252CC(void)
{
    Hu3DModelKill(lbl_1_bss_1318);
}

void fn_1_252F8(void)
{
    s16 i;
    for (i = 0; i < 7; i++) {
        lbl_1_bss_14C8[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_788[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    fn_1_20BC8();
    fn_1_20E9C();
    fn_1_22080();
    fn_1_22A4C();
    fn_1_21604();
    fn_1_23AA8();
    fn_1_24AD0();
}

void fn_1_25B90(void)
{
    fn_1_20CE0();
    fn_1_20F80();
    fn_1_221EC();
    fn_1_22C38();
    fn_1_216E8();
    fn_1_23C88();
    fn_1_24BB4();
}

void fn_1_25D0C(float value)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_14C6];
    HU3D_PARTICLE *particle = modelP->hookData;
    Hu3DModelLayerSet(lbl_1_bss_14C6, 1);
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->colorIdx = value;
    }
}

void fn_1_25DB0(s16 no, HuVecF *pos, float alpha)
{
    if (no < 0 || no > 3) {
        return;
    }
    fn_1_20D0C(no, pos, alpha);
}

void fn_1_25E6C(s16 no, s16 num, HuVecF *pos, float range, GXColor *color)
{
    if (no < 0 || no > 8) {
        return;
    }
    fn_1_21904(no, num, pos, range, color);
}

void fn_1_25FF4(s16 no)
{
    if (no < 0 || no > 8) {
        return;
    }
    fn_1_21A70(no);
}

void fn_1_26070(s16 no, s16 num, HuVecF *pos, float range, GXColor *color)
{
    if (no < 0 || no > 8) {
        return;
    }
    fn_1_21714(no, num, pos, range, color);
}

void fn_1_26164(s16 no, HuVecF *pos)
{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0x40 };
    s16 i;
    if (no < 0 || no > 3) {
        return;
    }
    fn_1_22244(no, pos);
    pos->z += 100.0f;
    for (i = 0; i < 3; i++) {
        fn_1_243DC(no * 3 + i, pos, &color, 4.0f, 4.0f, rand8() + 200, 0);
    }
}

void fn_1_26478(s16 no, HuVecF *pos, GXColor *color)
{
    s16 i;
    pos->z += 100.0f;
    for (i = 0; i < 3; i++) {
        fn_1_243DC(no * 3 + i, pos, color, 4.0f, 4.0f, (i + 1) * 200 + rand8(), 0);
    }
}

void fn_1_2668C(s16 no, s16 num, HuVecF *pos, float range, GXColor *color)
{
    u8 tbl[5][3] = {
        { 0x0A, 0xFF, 0x01 },
        { 0x0A, 0xFF, 0x01 },
        { 0x28, 0x80, 0x00 },
        { 0x64, 0x40, 0x00 },
        { 0xC8, 0x20, 0x00 }
    };
    GXColor color2 = { 0xFF, 0xFF, 0xFF, 0x20 };
    s16 i;
    fn_1_21904(no, num, pos, range, color);
    fn_1_23DA0(no, color, pos);
    for (i = 0; i < 5; i++) {
        color->a = tbl[i][1];
        fn_1_243DC(no * 5 + i, pos, color, 1.0f, -1.0f, tbl[i][0], tbl[i][2]);
    }
}

void fn_1_26BE4(s16 no)
{
    s16 i;
    fn_1_21A70(no);
    fn_1_2429C(no);
    for (i = 0; i < 5; i++) {
        fn_1_24308(no * 5 + i, 1.0f);
    }
}

void fn_1_26CF8(s16 no, HuVecF *pos, float ofsY)
{
    s16 i;
    fn_1_217EC(no, 0, pos, 0.0f, NULL, ofsY);
    fn_1_23D38(no, pos, ofsY);
    for (i = 0; i < 5; i++) {
        fn_1_2436C(no * 5 + i, pos);
    }
}

void fn_1_26EAC(float speed)
{
}

void fn_1_26EB0(HuVecF *pos)
{
    fn_1_23EF0(pos);
    fn_1_20FAC();
    Hu3DModelPosSetV(lbl_1_bss_14C2, pos);
    Hu3DModelAttrReset(lbl_1_bss_14C2, HU3D_ATTR_DISPOFF);
}

void fn_1_26F74(void)
{
    Hu3DModelAttrSet(lbl_1_bss_14C2, HU3D_ATTR_DISPOFF);
}

/* @@END@@ */
