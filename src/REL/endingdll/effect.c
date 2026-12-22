/* Retail's effect.c does not carry math.h's sqrtf statics in .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/endingdll/effect.h"
#include "game/data.h"
#include "game/memory.h"
#include "humath.h"
#include "dolphin.h"

#include "datadir_enum.h"

/* frandmod and rand8 are called unprototyped: game/frand.h stays out of this unit */

typedef struct EndingEffGrp_s {
    HU3D_MODELID mdlId[5];
} ENDING_EFF_GRP; //size 0xA

/* .bss is laid out in reverse definition order */
ANIMDATA *lbl_1_bss_1E30[3];
HU3D_MODELID lbl_1_bss_1E2C;
HU3D_MODELID lbl_1_bss_1E2A;
HU3D_MODELID lbl_1_bss_1E26[2];
HU3D_MODELID lbl_1_bss_1E22[2];
HU3D_MODELID lbl_1_bss_1E1E[2];
HU3D_MODELID lbl_1_bss_1E1C;
ENDING_EFF_GRP lbl_1_bss_1DE0[6];

float fn_1_DDF8(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + (time / maxTime) * (end - start);
}

float fn_1_DE3C(float start, float end, float time, float maxTime)
{
    if (time <= 0.0f) {
        return start;
    }
    if (time >= maxTime) {
        return start;
    }
    return start + (end - start) * HuSin((180.0f / maxTime) * time);
}

float fn_1_DF18(float cur, float target, float speed)
{
    if (cur == target || speed <= 1.0f) {
        return target;
    }
    return (target + cur * (speed - 1.0f)) / speed;
}

void fn_1_DF60(HuVecF *cur, HuVecF *target, float speed)
{
    cur->x = fn_1_DF18(cur->x, target->x, speed);
    cur->y = fn_1_DF18(cur->y, target->y, speed);
    cur->z = fn_1_DF18(cur->z, target->z, speed);
}

void fn_1_E0EC(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrSet(grpId, i, (u16)attr);
    }
}

void fn_1_E16C(HUSPR_GROUPID grpId, u32 attr)
{
    HUSPR_GROUP *grpP = &HuSprGrpData[grpId];
    s16 i;
    for (i = 0; i < grpP->sprNum; i++) {
        HuSprAttrReset(grpId, i, (u16)attr);
    }
}

void fn_1_E1EC(s16 dispF, HuVecF *pos)
{
    if (pos != NULL) {
        Hu3DModelPosSetV(lbl_1_bss_1E2C, pos);
    }
    if (dispF == 0) {
        Hu3DModelAttrSet(lbl_1_bss_1E2C, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_1E2C, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_E270(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float angle;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0) {
            data->time = 1;
            data->parManId = 0;
            data->vel.x = frandmod(4) + 1;
            data->vel.y = frandmod(4) + 1;
            data->vel.z = frandmod(4) + 1;
            data->accel.x = frandmod(360);
            data->accel.y = frandmod(720) + 360;
            data->accel.z = frandmod(40) + 80;
            data->speedDecay = 0.0f;
            data->colorIdx = frandmod(180) + 60;
            data->speedDecay = frandmod(60);
            data->scale = 10.0f;
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 0;
        } else if (data->time == 1) {
            angle = fn_1_DDF8(0.0f, 360.0f, data->accel.x, data->accel.y);
            data->pos.x = data->accel.z * HuSin(angle * data->vel.x);
            data->pos.y = data->accel.z * HuCos(angle * data->vel.y);
            data->pos.z = data->accel.z * HuSin(angle * data->vel.z);
            data->scale = frandmod(30) + 10;
            if (rand8() % 10 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
            }
            data->color.a = fn_1_DE3C(0.0f, 255.0f, data->speedDecay, data->colorIdx);
            if ((data->accel.x += 1.0f) > data->accel.y) {
                data->vel.x = frandmod(4) + 1;
                data->vel.y = frandmod(4) + 1;
                data->vel.z = frandmod(4) + 1;
                data->accel.x = 0.0f;
                data->accel.y = frandmod(720) + 360;
                data->accel.z = frandmod(40) + 80;
            }
            if ((data->speedDecay += 1.0f) > data->colorIdx) {
                data->speedDecay = 0.0f;
                data->colorIdx = frandmod(180) + 60;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_E9A8(void)
{
    lbl_1_bss_1E2C = Hu3DParticleCreate(lbl_1_bss_1E30[0], 16);
    Hu3DModelPosSet(lbl_1_bss_1E2C, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1E2C, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_1E2C, 6);
    Hu3DParticleHookSet(lbl_1_bss_1E2C, fn_1_E270);
    Hu3DParticleBlendModeSet(lbl_1_bss_1E2C, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_EA8C(void)
{
    Hu3DModelKill(lbl_1_bss_1E2C);
}

void fn_1_EAB8(s16 dispF, HuVecF *pos)
{
    if (pos != NULL) {
        Hu3DModelPosSet(lbl_1_bss_1E2A, pos->x, pos->y, 100.0f + pos->z);
    }
    if (dispF == 0) {
        Hu3DModelAttrSet(lbl_1_bss_1E2A, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_1E2A, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_EB54(s16 time)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E2A];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = time;
    }
}

void fn_1_EBCC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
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
                data->color.r = 64;
                data->color.g = 64;
                data->color.b = 64;
                data->vel.x = frandmod(32) + 64;
                data->vel.y = frandmod(100) + 300;
            }
        } else if (data->time == 1) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            if (rand8() % 5 == 0) {
                data->color.r = 64;
                data->color.g = 64;
                data->color.b = 64;
                data->vel.x = frandmod(32) + 160;
                data->vel.y = frandmod(100) + 600;
            }
        }
        data->color.a = fn_1_DF18(data->color.a, data->vel.x, 10.0f);
        data->scale = fn_1_DF18(data->scale, data->vel.y, 10.0f);
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_EF58(void)
{
    lbl_1_bss_1E2A = Hu3DParticleCreate(lbl_1_bss_1E30[1], 4);
    Hu3DModelPosSet(lbl_1_bss_1E2A, 0.0f, 100.0f, 200.0f);
    Hu3DModelScaleSet(lbl_1_bss_1E2A, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_1E2A, 6);
    Hu3DParticleHookSet(lbl_1_bss_1E2A, fn_1_EBCC);
    Hu3DParticleBlendModeSet(lbl_1_bss_1E2A, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_F03C(void)
{
    Hu3DModelKill(lbl_1_bss_1E2A);
}

void fn_1_F068(s16 no, s16 dispF, HuVecF *pos)
{
    if (pos != NULL) {
        Hu3DModelPosSetV(lbl_1_bss_1E26[no], pos);
    }
    if (dispF == 0) {
        Hu3DModelAttrSet(lbl_1_bss_1E26[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_1E26[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_F11C(s16 no, s16 type)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E26[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    particle->dataCnt = type;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
        data->scale = 0.0f;
    }
}

void fn_1_F1B8(s16 dispF, HuVecF *pos)
{
    if (pos != NULL) {
        Hu3DModelPosSetV(lbl_1_bss_1E26[0], pos);
    }
    if (dispF == 0) {
        Hu3DModelAttrSet(lbl_1_bss_1E26[0], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_1E26[0], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_F23C(s16 type)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E26[0]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    particle->dataCnt = type;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 0;
        data->scale = 0.0f;
    }
}

void fn_1_F2CC(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
            particle->dataCnt = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && num == 0) {
            num = 1;
            data->time = 1;
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            if (particle->dataCnt == 0) {
                data->vel.x = frandmod(100) - 50;
                data->vel.y = frandmod(50) + 25;
                data->vel.z = frandmod(100) - 50;
                PSVECNormalize(&data->vel, &data->vel);
                data->vel.x *= 3.0f;
                data->vel.y *= 2.0f;
                data->vel.z *= 3.0f;
            } else if (particle->dataCnt == 1) {
                data->vel.x = frandmod(100) - 50;
                data->vel.y = frandmod(100) - 50;
                data->vel.z = frandmod(100) - 50;
                PSVECNormalize(&data->vel, &data->vel);
                data->vel.x *= 1.5f;
                data->vel.y *= 1.5f;
                data->vel.z *= 1.5f;
            } else if (particle->dataCnt == 2) {
                data->pos.x = frandmod(2000) - 1000;
                data->pos.y = frandmod(1000);
                data->pos.z = frandmod(2000) - 1000;
                data->vel.x = frandmod(100) - 50;
                data->vel.y = -frandmod(50) - 25;
                data->vel.z = frandmod(100) - 50;
                PSVECNormalize(&data->vel, &data->vel);
            }
            data->speedDecay = 0.0f;
            data->colorIdx = frandmod(180) + 180;
        } else if (data->time == 1) {
            data->pos.x += data->vel.x;
            data->pos.y += data->vel.y;
            data->pos.z += data->vel.z;
            if (particle->dataCnt == 0 || ((particle->dataCnt == 2 || particle->dataCnt == 1) && rand8() % 5 == 0)) {
                data->zRot = 0.017453292f * frandmod(360);
            }
            if (particle->dataCnt == 0) {
                data->scale = frandmod(10) + 5;
            } else {
                data->scale = frandmod(10) + 5;
            }
            data->color.a = fn_1_DDF8(255.0f, 0.0f, data->speedDecay, data->colorIdx);
            if ((data->speedDecay += 1.0f) > data->colorIdx) {
                data->time = 0;
                data->scale = 0.0f;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_F9B8(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1E26[i] = Hu3DParticleCreate(lbl_1_bss_1E30[0], 360);
        Hu3DModelPosSet(lbl_1_bss_1E26[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1E26[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_1E26[i], 6);
        Hu3DParticleHookSet(lbl_1_bss_1E26[i], fn_1_F2CC);
        Hu3DParticleBlendModeSet(lbl_1_bss_1E26[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
    fn_1_F068(0, FALSE, NULL);
    fn_1_F068(1, FALSE, NULL);
}

void fn_1_FB74(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(lbl_1_bss_1E26[i]);
    }
}

void fn_1_FBCC(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_1E22[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_1E22[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_FC48(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E22[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 1;
        if (color != NULL) {
            data->color.r = color->r;
            data->color.g = color->g;
            data->color.b = color->b;
        }
    }
    if (pos != NULL) {
        Hu3DModelPosSetV(lbl_1_bss_1E22[no], pos);
    }
    Hu3DModelAttrReset(lbl_1_bss_1E22[no], HU3D_ATTR_DISPOFF);
}

void fn_1_FD4C(s16 no)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E22[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 2;
    }
}

void fn_1_FDD4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    u8 tbl[5][2] = { { 16, 255 }, { 16, 255 }, { 48, 128 }, { 128, 64 }, { 255, 32 } };
    s16 i;
    HU3D_PARTICLE_DATA *data;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 1) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->vel.x = tbl[i % 5][1];
            data->vel.y = tbl[i % 5][0];
            data->color.a = fn_1_DF18(data->color.a, data->vel.x, 10);
            data->scale = fn_1_DF18(data->scale, data->vel.y, 10);
        } else if (data->time == 2) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->color.a = fn_1_DF18(data->color.a, data->vel.x, 10);
            data->scale = fn_1_DF18(data->scale, data->vel.y, 10);
        } else {
            data->color.a = 0;
            data->scale = 0.0f;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_1025C(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1E22[i] = Hu3DParticleCreate(lbl_1_bss_1E30[1], 10);
        Hu3DModelPosSet(lbl_1_bss_1E22[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1E22[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_1E22[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_1E22[i], 2);
        Hu3DParticleHookSet(lbl_1_bss_1E22[i], fn_1_FDD4);
        Hu3DParticleBlendModeSet(lbl_1_bss_1E22[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_103C8(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(lbl_1_bss_1E22[i]);
    }
}

void fn_1_10420(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_1E1E[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_1E1E[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1049C(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_PARTICLE *particle;
    HU3D_MODEL *modelP;
    modelP = &Hu3DData[lbl_1_bss_1E1E[no]];
    particle = modelP->hookData;
    particle->dataCnt = 1;
    if (color != NULL) {
        particle->pos.x = color->r;
        particle->pos.y = color->g;
        particle->pos.z = color->b;
    }
    if (pos != NULL) {
        particle->unk_10.x = pos->x;
        particle->unk_10.y = pos->y;
        particle->unk_10.z = pos->z;
    }
    Hu3DModelAttrReset(lbl_1_bss_1E1E[no], HU3D_ATTR_DISPOFF);
}

void fn_1_105D4(s16 no)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    modelP = &Hu3DData[lbl_1_bss_1E1E[no]];
    particle = modelP->hookData;
    particle->dataCnt = 0;
}

void fn_1_10628(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num;
    float ofs;
    float color;
    num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
        particle->dataCnt = 1;
        particle->pos.x = 255;
        particle->pos.y = 255;
        particle->pos.z = 255;
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && particle->dataCnt == 1 && num == 0) {
            num = 1;
            data->time = 1;
            data->vel.x = 0;
            data->vel.y = frandmod(30) + 30;
            data->accel.x = frandmod(100) - 50;
            data->accel.y = -frandmod(100) - 50;
            data->accel.z = frandmod(100) - 50;
            PSVECNormalize(&data->accel, &data->accel);
            data->accel.x *= 2;
            data->accel.y *= 5;
            data->accel.z *= 2;
            data->pos.x = particle->unk_10.x + frandmod(100) - 50;
            data->pos.y = particle->unk_10.y + frandmod(100) - 50;
            data->pos.z = particle->unk_10.z + frandmod(100) - 50;
            ofs = frandmod(128);
            color = particle->pos.x + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = particle->pos.y + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = particle->pos.z + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = 0;
        } else if (data->time == 1) {
            data->pos.x += data->accel.x;
            data->pos.y += data->accel.y;
            data->pos.z += data->accel.z;
            if (rand8() % 5 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
                data->color.a = frandmod(127) + 128;
            }
            ofs = fn_1_DDF8(1, 0, data->vel.x, data->vel.y);
            data->scale = ofs * frandmod(60);
            if ((data->vel.x += 1) > data->vel.y) {
                data->time = 0;
                data->scale = 0;
                data->color.a = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_10C28(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1E1E[i] = Hu3DParticleCreate(lbl_1_bss_1E30[0], 128);
        Hu3DModelPosSet(lbl_1_bss_1E1E[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1E1E[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_1E1E[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_1E1E[i], 2);
        Hu3DParticleHookSet(lbl_1_bss_1E1E[i], fn_1_10628);
        Hu3DParticleBlendModeSet(lbl_1_bss_1E1E[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_10D94(void)
{
    s16 i;
    for (i = 0; i < 2; i++) {
        Hu3DModelKill(lbl_1_bss_1E1E[i]);
    }
}

void fn_1_10DEC(s16 no, HuVecF *pos, s16 mode)
{
    GXColor colorTbl[2] = { { 255, 114, 46, 0 }, { 109, 207, 246, 0 } };
    if (mode == 1) {
        fn_1_FC48(no, pos, &colorTbl[no]);
        fn_1_1049C(no, pos, &colorTbl[no]);
    } else if (mode == 0) {
        fn_1_FD4C(no);
        fn_1_105D4(no);
    } else if (mode == 2) {
        fn_1_FBCC(no, FALSE);
        fn_1_10420(no, FALSE);
    }
}

void fn_1_111B0(s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_1E1C, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_1E1C, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_11208(s16 no, HuVecF *pos, s16 dispF)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_1E1C];
    HU3D_PARTICLE *particle = modelP->hookData;
    HU3D_PARTICLE_DATA *data = &particle->data[no];
    if (dispF == 0) {
        data->time = 0;
        data->color.a = 0;
        data->scale = 0.0f;
    } else {
        data->time = 1;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        /* retail stores all three to r */
        data->color.r = 255;
        data->color.r = 255;
        data->color.r = 255;
        data->color.a = 32;
        data->scale = 100.0f;
    }
}

void fn_1_112E0(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_11368(void)
{
    lbl_1_bss_1E1C = Hu3DParticleCreate(lbl_1_bss_1E30[1], 100);
    Hu3DModelPosSet(lbl_1_bss_1E1C, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1E1C, 1.0f, 1.0f, 1.0f);
    Hu3DModelLayerSet(lbl_1_bss_1E1C, 6);
    Hu3DParticleHookSet(lbl_1_bss_1E1C, fn_1_112E0);
    Hu3DParticleBlendModeSet(lbl_1_bss_1E1C, HU3D_PARTICLE_BLEND_ADDCOL);
}

void fn_1_1144C(void)
{
    Hu3DModelKill(lbl_1_bss_1E1C);
}

void fn_1_11478(s16 grpNo, s16 dispF)
{
    s16 i;
    for (i = 0; i < 5; i++) {
        if (dispF) {
            Hu3DModelAttrReset(lbl_1_bss_1DE0[grpNo].mdlId[i], HU3D_ATTR_DISPOFF);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_1DE0[grpNo].mdlId[i], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_1152C(s16 grpNo, HuVecF *pos, GXColor *color)
{
    HU3D_PARTICLE *particle;
    HU3D_MODEL *modelP;
    s16 i;
    for (i = 0; i < 5; i++) {
        modelP = &Hu3DData[lbl_1_bss_1DE0[grpNo].mdlId[i]];
        particle = modelP->hookData;
        particle->dataCnt = 1;
        if (color != NULL) {
            particle->pos.x = color->r;
            particle->pos.y = color->g;
            particle->pos.z = color->b;
        }
        if (pos != NULL) {
            particle->unk_10.x = pos->x;
            particle->unk_10.y = pos->y;
            particle->unk_10.z = pos->z;
        }
        Hu3DModelAttrReset(lbl_1_bss_1DE0[grpNo].mdlId[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_11694(s16 grpNo)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    s16 i;
    for (i = 0; i < 5; i++) {
        modelP = &Hu3DData[lbl_1_bss_1DE0[grpNo].mdlId[i]];
        particle = modelP->hookData;
        particle->dataCnt = 0;
    }
}

void fn_1_11714(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 num;
    float ofs;
    float color;
    num = 0;
    if (particle->count == 0) {
        for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
            data->time = 0;
        }
        particle->dataCnt = 1;
        particle->pos.x = 255;
        particle->pos.y = 255;
        particle->pos.z = 255;
    }
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        if (data->time == 0 && particle->dataCnt == 1 && num < 1) {
            num++;
            data->time = 1;
            data->vel.x = 0;
            data->vel.y = frandmod(30) + 30;
            data->accel.x = frandmod(100) - 50;
            data->accel.y = -frandmod(100) - 50;
            data->accel.z = frandmod(100) - 50;
            PSVECNormalize(&data->accel, &data->accel);
            data->accel.x *= 2;
            data->accel.y *= 4;
            data->accel.z *= 2;
            data->pos.x = particle->unk_10.x + frandmod(100) - 50;
            data->pos.y = particle->unk_10.y;
            data->pos.z = particle->unk_10.z + frandmod(100) - 50;
            ofs = frandmod(32);
            color = particle->pos.x + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.r = color;
            color = particle->pos.y + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.g = color;
            color = particle->pos.z + ofs;
            if (color > 255) {
                color = 255;
            }
            data->color.b = color;
            data->color.a = 0;
        } else if (data->time == 1) {
            data->pos.y += data->accel.y;
            if (rand8() % 5 == 0) {
                data->zRot = 0.017453292f * frandmod(360);
                data->color.a = frandmod(127) + 128;
            }
            ofs = fn_1_DDF8(1, 0, data->vel.x, data->vel.y);
            data->scale = 40 * ofs;
            if ((data->vel.x += 1) > data->vel.y) {
                data->time = 0;
                data->scale = 0;
                data->color.a = 0;
            }
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_11C94(void)
{
    s16 maxCnt[5] = { 10, 10, 10, 10, 256 };
    s16 i;
    s16 j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            lbl_1_bss_1DE0[i].mdlId[j] = Hu3DParticleCreate(lbl_1_bss_1E30[2], maxCnt[j]);
            Hu3DModelPosSet(lbl_1_bss_1DE0[i].mdlId[j], 0, 0, 0);
            Hu3DModelScaleSet(lbl_1_bss_1DE0[i].mdlId[j], 1, 1, 1);
            Hu3DModelAttrSet(lbl_1_bss_1DE0[i].mdlId[j], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(lbl_1_bss_1DE0[i].mdlId[j], 2);
            Hu3DParticleHookSet(lbl_1_bss_1DE0[i].mdlId[j], fn_1_11714);
            Hu3DParticleBlendModeSet(lbl_1_bss_1DE0[i].mdlId[j], HU3D_PARTICLE_BLEND_ADDCOL);
        }
    }
}

void fn_1_11EB0(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            Hu3DModelKill(lbl_1_bss_1DE0[i].mdlId[j]);
        }
    }
}

s32 lbl_1_data_128[3] = {
    DATANUM(DATA_ending, 129),
    DATANUM(DATA_ending, 130),
    DATANUM(DATA_ending, 131),
};

void fn_1_11F34(void)
{
    s16 i;
    for (i = 0; i < 3; i++) {
        lbl_1_bss_1E30[i] = HuSprAnimDataRead(lbl_1_data_128[i]);
    }
    fn_1_E9A8();
    fn_1_EF58();
    fn_1_F9B8();
    fn_1_11368();
    fn_1_1025C();
    fn_1_10C28();
    fn_1_11C94();
}

void fn_1_12838(void)
{
    fn_1_EA8C();
    fn_1_F03C();
    fn_1_FB74();
    fn_1_1144C();
    fn_1_103C8();
    fn_1_10D94();
    fn_1_11EB0();
}

void fn_1_12988(s16 grpNo, HuVecF *pos, s16 mode, s16 colorNo)
{
    GXColor colorTbl[7] = {
        { 254, 77, 75, 0 },
        { 50, 127, 200, 0 },
        { 199, 175, 0, 0 },
        { 52, 192, 63, 0 },
        { 159, 93, 200, 0 },
        { 255, 114, 46, 0 },
        { 109, 207, 246, 0 }
    };
    if (mode == 1) {
        fn_1_1152C(grpNo, pos, &colorTbl[colorNo]);
    } else if (mode == 0) {
        fn_1_11694(grpNo);
    } else if (mode == 2) {
        fn_1_11478(grpNo, 0);
    }
}
