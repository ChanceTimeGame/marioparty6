/* torch.cpp -- a flame. The file name is ours: retail has no Id string here. */
#include "REL/m610DLL/torch.h"
#include "REL/m610DLL/random.h"
#include "REL/m610DLL/util.h"

namespace m610 {

#define FRAME_TIME (1.0 / 60.0)

/* cm per second squared, and per frame squared */
static float s_gravity = 980.665f;
static float s_gravityFrame = FRAME_TIME * (FRAME_TIME * s_gravity);

int InitTorchData(HU3D_PARTICLE_DATA *data)
{
    data->vel.x = 0.0f;
    data->vel.y = 0.0f;
    data->vel.z = 0.0f;
    data->scale = 100.0f;
    data->pos.x = CRandom::frandom(-40.0f, 40.0f);
    data->pos.y = 0.25f * data->scale;
    data->pos.z = CRandom::frandom(-40.0f, 40.0f);
    data->time = 0;
    data->parManId = 0.5f * (7.0f + CRandom::frandom(15.0f));
    data->zRot = CRandom::frandom(2.0f * (float)M_PI);
    data->color.r = 224;
    data->color.g = 96;
    data->color.b = 48;
    data->color.a = 0;
    return 0;
}

CTorch::CTorch(ANIMDATA *anim) : CGameObj(0x10), CParticle(Hook, anim, 32)
{
    Hu3DParticleColSet(GetModelId(this), 224, 96, 48);
    Hu3DParticleBlendModeSet(GetModelId(this), 1);
    ((CModel &)(CParticle &)*this).setLayer(5);
    HU3D_PARTICLE_DATA *data = begin();
    HU3D_PARTICLE_DATA *last = end();
    for (; data != last; data++) {
        data->time = 0;
        InitTorchData(data);
        data->color.a = 255;
    }
}

CTorch::~CTorch() {}

void CTorch::on_update() {}

void CTorch::Hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    CTorch *torch = (CTorch *)particle->work;
    torch->hook(modelP, particle, mtx);
}

void CTorch::hook(HU3D_MODEL *modelP, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particle->data;
    HU3D_PARTICLE_DATA *end = &particle->data[particle->maxCnt];
    int num = 10;

    for (HU3D_PARTICLE_DATA *p = particle->data, *last = &p[particle->maxCnt]; p != last; p++) {
        if (p->scale > 0.0f) {
            continue;
        }
        HU3D_PARTICLE_DATA *next = p;
        InitTorchData(next);
        if (--num < 0) {
            break;
        }
    }
    for (; data != end; data++) {
        switch (data->time) {
        case 0:
            InitTorchData(data);
            data->time++;
        case 1:
            data->color.a += data->parManId;
            if (data->color.a < 230) {
                break;
            }
            data->color.a = 255;
            data->time++;
        case 2:
            data->color.a -= data->parManId;
            if (data->color.a > 15) {
                break;
            }
            data->color.a = 0;
            data->time = 0;
            break;
        }
        data->scale -= Meter(0.3f) / 60.0;
        if (data->scale < 0.0f) {
            data->scale = 0.0f;
        }
        float vel = data->vel.y;
        data->vel.y += 0.2f * s_gravityFrame;
        if (data->vel.y > 4.0f * s_gravityFrame) {
            data->vel.y = 4.0f * s_gravityFrame;
        }
        vel = 0.5f * (vel + data->vel.y);
        data->pos.y += vel;
        data->pos.x *= 0.95f;
        data->pos.z *= 0.95f;
        data->color.r *= 0.999f;
        data->color.g *= 0.999f;
        data->color.b *= 0.999f;
    }
}

} // namespace m610
