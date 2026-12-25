/* The glow and sparks at the lanes (0xC2C0-0xD950) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"

int rand8(void);

void fn_1_C5F4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);
void fn_1_CE44(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx);

/* .bss comes out in reverse definition order */
HU3D_MODELID lbl_1_bss_DE[MIKE_LANE_MAX];
HU3D_MODELID lbl_1_bss_D8[MIKE_LANE_MAX];

void fn_1_C2C0(void)
{
    fn_1_CA6C();
    fn_1_D444();
}

void fn_1_C2E4(s16 no, HuVecF *pos)
{
    fn_1_D5F4(no, pos, 1);
}

void fn_1_C318(s16 no)
{
    fn_1_D5F4(no, NULL, 0);
}

void fn_1_C348(s16 no)
{
    fn_1_D5F4(no, NULL, 2);
}

float fn_1_C378(float start, float end, float time, float maxTime)
{
    if (time <= 0) {
        return start;
    }
    if (time >= maxTime) {
        return end;
    }
    return start + ((time / maxTime) * (end - start));
}

float fn_1_C3BC(float cur, float target, float speed)
{
    if (cur == target) {
        return target;
    }
    return (target + cur * (speed - 1)) / speed;
}

void fn_1_C3EC(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_DE[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_DE[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_C468(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_DE[no]];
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
        Hu3DModelPosSetV(lbl_1_bss_DE[no], pos);
    }
    Hu3DModelAttrReset(lbl_1_bss_DE[no], HU3D_ATTR_DISPOFF);
}

void fn_1_C56C(s16 no)
{
    HU3D_MODEL *modelP = &Hu3DData[lbl_1_bss_DE[no]];
    HU3D_PARTICLE *particle = modelP->hookData;
    s16 i;
    HU3D_PARTICLE_DATA *data;
    for (i = 0, data = particle->data; i < particle->maxCnt; i++, data++) {
        data->time = 2;
    }
}

void fn_1_C5F4(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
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
            data->color.a = fn_1_C3BC(data->color.a, data->vel.x, 10.0f);
            data->scale = fn_1_C3BC(data->scale, data->vel.y, 10.0f);
        } else if (data->time == 2) {
            data->pos.x = 0.0f;
            data->pos.y = 0.0f;
            data->pos.z = 0.0f;
            data->vel.x = 0.0f;
            data->vel.y = 0.0f;
            data->color.a = fn_1_C3BC(data->color.a, data->vel.x, 10.0f);
            data->scale = fn_1_C3BC(data->scale, data->vel.y, 10.0f);
        } else {
            data->color.a = 0;
            data->scale = 0.0f;
        }
    }
    DCFlushRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

void fn_1_CA6C(void)
{
    s16 i;
    for (i = 0; i < MIKE_LANE_MAX; i++) {
        lbl_1_bss_DE[i] = Hu3DParticleCreate(HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 19), HU_MEMNUM_OVL, HEAP_MODEL)), 10);
        Hu3DModelPosSet(lbl_1_bss_DE[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_DE[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_DE[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_DE[i], 7);
        Hu3DParticleHookSet(lbl_1_bss_DE[i], fn_1_C5F4);
        Hu3DParticleBlendModeSet(lbl_1_bss_DE[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_CBE4(void)
{
    s16 i;
    for (i = 0; i < MIKE_LANE_MAX; i++) {
        Hu3DModelKill(lbl_1_bss_DE[i]);
    }
}

void fn_1_CC3C(s16 no, s16 dispF)
{
    if (dispF) {
        Hu3DModelAttrReset(lbl_1_bss_D8[no], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_D8[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_CCB8(s16 no, HuVecF *pos, GXColor *color)
{
    HU3D_PARTICLE *particle;
    HU3D_MODEL *modelP;
    modelP = &Hu3DData[lbl_1_bss_D8[no]];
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
    Hu3DModelAttrReset(lbl_1_bss_D8[no], HU3D_ATTR_DISPOFF);
}

void fn_1_CDF0(s16 no)
{
    HU3D_MODEL *modelP;
    HU3D_PARTICLE *particle;
    modelP = &Hu3DData[lbl_1_bss_D8[no]];
    particle = modelP->hookData;
    particle->dataCnt = 0;
}

void fn_1_CE44(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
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
        if (data->time == 0 && particle->dataCnt == 1 && num < 2) {
            num++;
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
                data->color.a = frandmod(64) + 128;
            }
            ofs = fn_1_C378(1, 0, data->vel.x, data->vel.y);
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

void fn_1_D444(void)
{
    s16 i;
    for (i = 0; i < MIKE_LANE_MAX; i++) {
        lbl_1_bss_D8[i] = Hu3DParticleCreate(HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mikeact, 20), HU_MEMNUM_OVL, HEAP_MODEL)), 128);
        Hu3DModelPosSet(lbl_1_bss_D8[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_D8[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelAttrSet(lbl_1_bss_D8[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_D8[i], 7);
        Hu3DParticleHookSet(lbl_1_bss_D8[i], fn_1_CE44);
        Hu3DParticleBlendModeSet(lbl_1_bss_D8[i], HU3D_PARTICLE_BLEND_ADDCOL);
    }
}

void fn_1_D59C(void)
{
    s16 i;
    for (i = 0; i < MIKE_LANE_MAX; i++) {
        Hu3DModelKill(lbl_1_bss_D8[i]);
    }
}

void fn_1_D5F4(s16 no, HuVecF *pos, s16 mode)
{
    GXColor colorTbl[2] = { { 255, 178, 110, 0 }, { 109, 207, 246, 0 } };
    if (mode == 1 && pos != NULL) {
        fn_1_C468(no, pos, &colorTbl[0]);
        fn_1_CCB8(no, pos, &colorTbl[0]);
    } else if (mode == 0) {
        fn_1_C56C(no);
        fn_1_CDF0(no);
    } else if (mode == 2) {
        fn_1_C3EC(no, FALSE);
        fn_1_CC3C(no, FALSE);
    }
}
