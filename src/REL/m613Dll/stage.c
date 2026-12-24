#include "REL/m613Dll/m613.h"
#include "math.h"
#include "humath.h"

HuVecF lbl_1_data_210[PLAYER_MAX] = {
    { -675.0f, 0.0f, -300.0f },
    { 675.0f, 0.0f, -300.0f },
    { -675.0f, 0.0f, 300.0f },
    { 675.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_240[PLAYER_MAX] = {
    { -300.0f, 0.0f, -300.0f },
    { -100.0f, 0.0f, -300.0f },
    { 100.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
};

/* CodeWarrior emits .bss in reverse definition order. */
M613_GAUGE lbl_1_bss_1218[PLAYER_MAX];

s16 lbl_1_bss_1210[3];

s16 lbl_1_bss_D60[3][200];

s32 lbl_1_bss_400[3][200];

void fn_1_F3C4(void)
{
    s16 nightF = GWMgTimeGet();
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (nightF == 0) {
            lbl_1_bss_1218[i].mdlId = Hu3DModelCreateData(0x48000D);
        } else {
            lbl_1_bss_1218[i].mdlId = Hu3DModelCreateData(0x48000E);
        }
        Hu3DModelCameraSet(lbl_1_bss_1218[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1218[i].mdlId, 5);
        Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000001);
        Hu3DModelPosSetV(lbl_1_bss_1218[i].mdlId, &lbl_1_data_210[i]);
        lbl_1_bss_1218[i].height = 500.0f;
        lbl_1_bss_1218[i].value = 0;
    }
    fn_1_FE58();
}

void fn_1_F568(void)
{
    s32 max = -1;
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (max < lbl_1_bss_1218[i].value) {
            max = lbl_1_bss_1218[i].value;
        }
    }
    for (i = 0; i < PLAYER_MAX; i++) {
        lbl_1_bss_1218[i].value = max;
        lbl_1_bss_1218[i].startValue = max;
    }
}

void fn_1_F620(s16 no, s32 value)
{
    if (no >= 0 && no < PLAYER_MAX) {
        lbl_1_bss_1218[no].value += value;
        if (lbl_1_bss_1218[no].value > 0x8000) {
            lbl_1_bss_1218[no].value = 0x8000;
        }
        if (lbl_1_bss_1218[no].value < 0) {
            lbl_1_bss_1218[no].value = 0;
        }
    }
}

void fn_1_F6E0(s16 no, HuVecF *pos)
{
    if (no < 0) {
        no = 0;
    }
    if (no >= PLAYER_MAX) {
        no = PLAYER_MAX - 1;
    }
    *pos = lbl_1_data_210[no];
    pos->x += frandmod(50) - 25;
    pos->z += frandmod(50) - 25;
    pos->y = lbl_1_bss_1218[no].value / 32768.0f;
    pos->y *= lbl_1_bss_1218[no].height;
}

void fn_1_F84C(void)
{
}

void fn_1_F850(void)
{
    s16 i;
    s32 step;
    s32 time;
    f32 rate;

    for (i = 0; i < PLAYER_MAX; i++) {
        rate = lbl_1_bss_1218[i].value / 32768.0f;
        step = 20.0f * rate;
        if (step >= 20) {
            step = 20;
        }
        step *= 60;
        time = Hu3DMotionTimeGet(lbl_1_bss_1218[i].mdlId);
        if (time < step + 59) {
            Hu3DModelAttrReset(lbl_1_bss_1218[i].mdlId, 0x40000002);
            Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000001);
            if (time + 1 == step && lbl_1_bss_125E == 3) {
                if (i == 0 || i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x6AF), 32);
                } else {
                    HuAudFXPanning(HuAudFXPlay(0x6AF), 96);
                }
            }
        } else {
            Hu3DModelAttrReset(lbl_1_bss_1218[i].mdlId, 0x40000001);
            Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000002);
        }
    }
}

s16 fn_1_FA48(void)
{
    s32 score[PLAYER_MAX];
    s16 i;
    u8 winF = 0;
    s32 max = -1;

    for (i = 0; i < PLAYER_MAX; i++) {
        score[i] = lbl_1_bss_1218[i].value / 655.36f;
        lbl_1_bss_1218[i].startValue = lbl_1_bss_1218[i].startValue / 655.36f;
        if (max < score[i]) {
            max = score[i];
        }
    }
    for (i = 0; i < PLAYER_MAX; i++) {
        if (max <= score[i] && score[i] > lbl_1_bss_1218[i].startValue) {
            if (i == 0) {
                winF |= 1 << 0;
            }
            if (i == 1) {
                winF |= 1 << 1;
            }
            if (i == 2) {
                winF |= 1 << 2;
            }
            if (i == 3) {
                winF |= 1 << 3;
            }
        }
    }
    return winF;
}

void fn_1_FC40(void)
{
    s16 nightF = GWMgTimeGet();
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (nightF == 0) {
            lbl_1_bss_1218[i].resultMdlId = Hu3DModelCreateData(0x48000F);
        } else {
            lbl_1_bss_1218[i].resultMdlId = Hu3DModelCreateData(0x480010);
        }
        Hu3DModelCameraSet(lbl_1_bss_1218[i].resultMdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1218[i].resultMdlId, 5);
        lbl_1_data_240[i].y = lbl_1_bss_1218[i].value / 32768.0f;
        lbl_1_data_240[i].y *= 500.0f;
        lbl_1_data_240[i].y -= 500.0f;
        Hu3DModelPosSetV(lbl_1_bss_1218[i].resultMdlId, &lbl_1_data_240[i]);
        Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_FE58(void)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    ANIMDATA *anim;
    s16 i;
    s16 j;
    s16 nightF = GWMgTimeGet();

    anim = HuSprAnimDataRead(0x480011);
    lbl_1_bss_1210[0] = Hu3DParticleCreate(anim, 200);
    anim = HuSprAnimDataRead(0x480012);
    lbl_1_bss_1210[1] = Hu3DParticleCreate(anim, 200);
    anim = HuSprAnimDataRead(0x480013);
    lbl_1_bss_1210[2] = Hu3DParticleCreate(anim, 200);
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(lbl_1_bss_1210[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1210[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_1210[i], 6);
        if (nightF == 0) {
            Hu3DParticleColSet(lbl_1_bss_1210[i], 255, 255, 255);
        } else {
            Hu3DParticleColSet(lbl_1_bss_1210[i], 128, 128, 128);
        }
        Hu3DParticleScaleSet(lbl_1_bss_1210[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_1210[i], fn_1_10104);
        particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
            data->parManId = i;
        }
    }
}

void fn_1_10104(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    HuVecF vel;
    f32 rot;
    s16 i;
    s16 no;
    s32 value;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (0.0f == data->scale) {
            continue;
        }
        vel.x = data->accel.x - data->vel.x;
        vel.y = data->accel.y - data->vel.y;
        vel.z = data->accel.z - data->vel.z;
        rot = PSVECMag(&vel) / 180.0f;
        if (!fn_1_10C5C(&vel, &vel)) {
            data->scale = 0.0f;
            continue;
        }
        vel.x = 6.0f * vel.x * data->time;
        vel.y = 6.0f * vel.y * data->time;
        vel.z = 6.0f * vel.z * data->time;
        if (!fn_1_10DB4(PSVECMag(&vel), rot, &rot)) {
            rot = 0.0f;
        }
        vel.y += 500.0 * HuSin(rot);
        if (data->accel.x - data->vel.x > 0.0) {
            data->zRot = M_PI * (-1.0f * rot) / 180.0;
        } else {
            data->zRot = M_PI * rot / 180.0;
        }
        PSVECAdd(&data->vel, &vel, &data->pos);
        if (fn_1_0(data->pos, 1.0f, data->accel, 50.0f)) {
            data->scale = 0.0f;
            data->time = 0;
            value = lbl_1_bss_400[data->parManId][i];
            no = lbl_1_bss_D60[data->parManId][i];
            fn_1_F620(no, value);
        }
        data->time++;
    }
}

void fn_1_1054C(HuVecF from, HuVecF to, s16 no, s32 value)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 i;

    i = frandmod(3);
    particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (0.0f == data->scale) {
            break;
        }
    }
    if (i < particle->maxCnt) {
        data->pos = from;
        data->vel = from;
        data->accel = to;
        data->scale = 40.0f;
        data->time = 0;
        lbl_1_bss_D60[data->parManId][i] = no;
        lbl_1_bss_400[data->parManId][i] = value;
    }
}

void fn_1_106C0(void)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    HU3D_PARTICLE *particle;
    s16 j;

    for (i = 0; i < 3; i++) {
        particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
            data->parManId = i;
        }
    }
}
