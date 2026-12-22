/* m619's third retail file (text 0xC69C-0xE05C, .rodata 0x3D8-0x468): the particle effects.
   Retail keeps include/math.h out of this file. */
#define _MATH_H
#include "REL/m619Dll/m619.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

extern OMOBJ *lbl_1_bss_0;

void fn_1_C69C(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP)
{
    M619_WORK *work = lbl_1_bss_0->data;
    HU3D_MODELID mdlId;

    effect->mdlId = mdlId = fn_1_C7E4(effect, work->anim[0], 5);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DParticleHookSet(mdlId, fn_1_C948);
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    effect->pos = *posP;
    effect->posP = posP;
    effect->rot = *rotP;
    effect->rotP = rotP;
    effect->mode = M619_EFFECT_OFF;
    effect->unk24 = 0;
}

HU3D_MODELID fn_1_C7E4(M619_EFFECT *effect, ANIMDATA *anim, s32 num)
{
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particleP;
    HU3D_PARTICLE_DATA *data;
    s32 i;

    mdlId = Hu3DParticleCreate(anim, num);
    particleP = Hu3DData[mdlId].hookData;
    particleP->work = effect;
    data = particleP->data;
    for (i = 0; i < num; i++, data++) {
        data->scale = 0.0f;
        data->time = 0;
        data->parManId = 0;
    }
    return mdlId;
}

void fn_1_C890(M619_EFFECT *effect)
{
    Hu3DModelAttrReset(effect->mdlId, HU3D_ATTR_DISPOFF);
    effect->mode = M619_EFFECT_START;
}

void fn_1_C8CC(M619_EFFECT *effect)
{
    effect->mode = M619_EFFECT_STOP;
}

void fn_1_C8D8(M619_EFFECT *effect, HuVecF pos)
{
    Hu3DModelPosSetV(effect->mdlId, &pos);
}

void fn_1_C910(M619_EFFECT *effect, HuVecF rot)
{
    Hu3DModelRotSetV(effect->mdlId, &rot);
}

/* A burst behind a foot */
void fn_1_C948(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    M619_EFFECT *effect = particleP->work;
    HU3D_PARTICLE_DATA *data;
    s32 num;
    s32 i;
    s32 doneNum;
    float t;
    float angle;
    float sinY;
    float cosY;
    float sinX;
    float cosX;
    float alpha;

    switch (effect->mode) {
        case M619_EFFECT_START:
            data = particleP->data;
            num = particleP->maxCnt;
            t = 36.0f;
            for (i = 0; i < num; i++, data++) {
                data->time = 0;
                data->parManId = 0;
                data->pos = *effect->posP;
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 255;
                angle = M_PI * (90.0f + (effect->rotP->y + (t * ((i + ((s32)frandmod(10001) / 10000.0f)) - 0.5f)))) / 180.0;
                sinY = sin(angle);
                cosY = cos(angle);
                angle = M_PI * (45.0f + (45.0f * ((s32)frandmod(10001) / 10000.0f))) / 180.0;
                sinX = sin(angle);
                cosX = sin(angle);
                data->vel.x = 2.5f * sinY * cosX;
                data->vel.y = 2.0f + (2.5f * sinX);
                data->vel.z = 2.5f * cosY * cosX;
                data->scale = 45.0f;
                data->zRot = M_PI * ((s32)frandmod(10001) / 10000.0f);
            }
            effect->mode = M619_EFFECT_STOP;
        case M619_EFFECT_STOP:
            doneNum = 0;
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                if (data->parManId == 0) {
                    data->time++;
                    t = data->time / 30.0f;
                    data->pos.x += data->vel.x;
                    data->pos.y += data->vel.y;
                    data->pos.z += data->vel.z;
                    data->vel.y -= 0.272f;
                    alpha = 255.0f * (1.0f - t);
                    data->color.a = alpha;
                    data->zRot += M_PI / 120.0;
                    if (data->time >= 30) {
                        data->parManId = 1;
                    }
                }
                else if (data->parManId == 1) {
                    data->scale = 0.0f;
                    doneNum++;
                }
            }
            DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
            if (doneNum == num) {
                Hu3DModelAttrReset(effect->mdlId, HU3D_ATTR_DISPOFF);
                effect->mode = M619_EFFECT_OFF;
            }
            break;
        case M619_EFFECT_OFF:
            break;
    }
}

void fn_1_CE20(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP)
{
    M619_WORK *work = lbl_1_bss_0->data;
    HU3D_MODELID mdlId;

    mdlId = fn_1_C7E4(effect, work->anim[0], 16);
    effect->mdlId = mdlId;
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DParticleHookSet(mdlId, fn_1_D004);
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    effect->pos.x = 0.0f;
    effect->pos.y = 0.0f;
    effect->pos.z = 0.0f;
    effect->posP = posP;
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = 0.0f;
    effect->rotP = rotP;
    effect->mode = M619_EFFECT_OFF;
    effect->unk24 = 0;
}

/* A ring that bursts outward (16 particles) */
void fn_1_D004(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    M619_EFFECT *effect = particleP->work;
    HU3D_PARTICLE_DATA *data;
    s32 num;
    s32 i;
    float t;
    float angle;
    float sinY;
    float cosY;
    float step;
    float alpha;

    switch (effect->mode) {
        case M619_EFFECT_START:
            particleP->dataCnt = 0;
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                data->time = 0;
                step = 360.0f / num;
                angle = M_PI * ((step * i) + (step * (((s32)frandmod(10001) / 10000.0f) - 0.5f))) / 180.0;
                sinY = sin(angle);
                cosY = cos(angle);
                data->pos.x = 65.0f * sinY;
                data->pos.y = 0.0f;
                data->pos.z = 65.0f * cosY;
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 255;
                data->vel.x = 2.0f * sinY;
                data->vel.y = 5.0f;
                data->vel.z = 2.0f * cosY;
                data->scale = 45.0f;
                data->zRot = M_PI * ((s32)frandmod(10001) / 10000.0f);
            }
            effect->mode = M619_EFFECT_STOP;
        case M619_EFFECT_STOP:
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                data->time++;
                t = data->time / 30.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                data->pos.x += data->vel.x;
                data->pos.y += data->vel.y;
                data->pos.z += data->vel.z;
                data->vel.y -= 0.272f;
                alpha = 255.0f * (1.0f - t);
                data->color.a = alpha;
                data->zRot += M_PI / 120.0;
            }
            DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
            particleP->dataCnt++;
            if (particleP->dataCnt >= 30) {
                effect->mode = M619_EFFECT_OFF;
            }
            break;
        case M619_EFFECT_OFF:
            break;
    }
}

void fn_1_D420(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP)
{
    M619_WORK *work = lbl_1_bss_0->data;
    HU3D_MODELID mdlId;

    mdlId = fn_1_C7E4(effect, work->anim[0], 32);
    effect->mdlId = mdlId;
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DParticleHookSet(mdlId, fn_1_D604);
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    effect->pos.x = 0.0f;
    effect->pos.y = 0.0f;
    effect->pos.z = 0.0f;
    effect->posP = posP;
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = 0.0f;
    effect->rotP = rotP;
    effect->mode = M619_EFFECT_OFF;
    effect->unk24 = 0;
}

/* A larger ring that bursts outward (32 particles) */
void fn_1_D604(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    M619_EFFECT *effect = particleP->work;
    HU3D_PARTICLE_DATA *data;
    s32 num;
    s32 i;
    float t;
    float alpha;
    float angle;
    float sinY;
    float cosY;
    float step;

    switch (effect->mode) {
        case M619_EFFECT_START:
            particleP->dataCnt = 0;
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                data->time = 0;
                step = 360.0f / num;
                angle = M_PI * (step * i) / 180.0;
                sinY = sin(angle);
                cosY = cos(angle);
                data->pos.x = 130.0f * sinY;
                data->pos.y = 0.0f;
                data->pos.z = 130.0f * cosY;
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 255;
                data->vel.x = 5.0f * sinY;
                data->vel.y = 9.0f;
                data->vel.z = 5.0f * cosY;
                data->scale = 45.0f;
                data->zRot = M_PI * ((s32)frandmod(10001) / 10000.0f);
            }
            effect->mode = M619_EFFECT_STOP;
        case M619_EFFECT_STOP:
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                data->time++;
                t = data->time / 45.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                data->pos.x += data->vel.x;
                data->pos.y += data->vel.y;
                data->pos.z += data->vel.z;
                data->vel.y -= 0.272f;
                alpha = 255.0f * (1.0f - t);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                data->color.a = alpha;
                data->zRot += M_PI / 120.0;
            }
            DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
            particleP->dataCnt++;
            if (particleP->dataCnt >= 45) {
                effect->mode = M619_EFFECT_OFF;
            }
            break;
        case M619_EFFECT_OFF:
            break;
    }
}

void fn_1_D9EC(M619_EFFECT *effect, HuVecF *posP, HuVecF *rotP)
{
    M619_WORK *work = lbl_1_bss_0->data;
    HU3D_MODELID mdlId;

    mdlId = fn_1_C7E4(effect, work->anim[0], 6);
    effect->mdlId = mdlId;
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DParticleHookSet(mdlId, fn_1_DBD0);
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParticleColSet(mdlId, 255, 255, 255);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    effect->pos.x = 0.0f;
    effect->pos.y = 0.0f;
    effect->pos.z = 0.0f;
    effect->posP = posP;
    effect->rot.x = 0.0f;
    effect->rot.y = 0.0f;
    effect->rot.z = 0.0f;
    effect->rotP = rotP;
    effect->mode = M619_EFFECT_OFF;
    effect->unk24 = 0;
}

/* A small spray that repeats until it is stopped (6 particles) */
void fn_1_DBD0(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    M619_EFFECT *effect = particleP->work;
    HU3D_PARTICLE_DATA *data;
    s32 num;
    s32 i;
    float angle;
    float t;
    float alpha;
    float baseAngle;

    switch (effect->mode) {
        case M619_EFFECT_START:
            particleP->dataCnt = 0;
            data = particleP->data;
            num = particleP->maxCnt;
            baseAngle = 360.0f * ((s32)frandmod(10001) / 10000.0f);
            for (i = 0; i < num; i++, data++) {
                data->time = 0;
                angle = M_PI * ((15.0f * i) + (baseAngle + (10.0f * (((s32)frandmod(10001) / 10000.0f) - 0.5f)))) / 180.0;
                data->pos.x = 130.0 * sin(angle);
                data->pos.y = 0.0f;
                data->pos.z = 130.0 * cos(angle);
                data->color.r = 255;
                data->color.g = 255;
                data->color.b = 255;
                data->color.a = 255;
                data->vel.x = 2.0 * sin(angle);
                data->vel.y = 6.0f;
                data->vel.z = 2.0 * cos(angle);
                data->scale = 45.0f;
                data->zRot = M_PI * ((s32)frandmod(10001) / 10000.0f);
            }
            effect->mode = M619_EFFECT_LOOP;
        case M619_EFFECT_LOOP:
        case M619_EFFECT_STOP:
            data = particleP->data;
            num = particleP->maxCnt;
            for (i = 0; i < num; i++, data++) {
                data->time++;
                t = data->time / 60.0f;
                if (t > 1.0f) {
                    t = 1.0f;
                }
                data->pos.x += data->vel.x;
                data->pos.y += data->vel.y;
                data->pos.z += data->vel.z;
                data->vel.y -= 0.272f;
                alpha = 255.0f * (1.0f - t);
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                data->color.a = alpha;
                data->zRot += M_PI / 120.0;
            }
            DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3D_PARTICLE_DATA));
            particleP->dataCnt++;
            if (particleP->dataCnt >= 60) {
                if (effect->mode == M619_EFFECT_STOP) {
                    effect->mode = M619_EFFECT_OFF;
                }
                else {
                    effect->mode = M619_EFFECT_START;
                }
            }
            break;
        case M619_EFFECT_OFF:
            break;
    }
}
