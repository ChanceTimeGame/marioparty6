#define _MATH_H
#include "REL/m676Dll/m676.h"
#include "string.h"

#define M_PI 3.141592653589793

extern int __float_nan[];
extern int __float_huge[];
#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

double cos(double x);
double sin(double x);
double tan(double x);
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

#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float tanf(float x)
{
    return (float)tan((double)x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

#include "datadir_enum.h"

OMOBJ *lbl_1_bss_430;
OMOBJ *lbl_1_bss_42C;
OMOBJ *lbl_1_bss_428;
OMOBJ *lbl_1_bss_424;
OMOBJ *lbl_1_bss_420;
s32 lbl_1_bss_2E0[80];
s32 lbl_1_bss_1A0[80];

HuVecF lbl_1_data_120 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_12C = { 0, 0, 0, 0 };

void fn_1_16A0(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_1764);
    lbl_1_bss_430 = obj;
    lbl_1_bss_42C = lbl_1_bss_428 = lbl_1_bss_424 = lbl_1_bss_420 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_4FCC();
}

void fn_1_1760(void) { }

void fn_1_1764(OMOBJ *obj) { }

void fn_1_1768(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M676_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_1870);
    lbl_1_bss_42C = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M676_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_1870(OMOBJ *obj)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_18C8(void)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_2E40(&light->dir);
}

void fn_1_192C(s32 modelId, char *name)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_2E40(&light->dir);
    }
}

void fn_1_19E0(OMOBJ_FUNC hook)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    light->hook = hook;
}

void fn_1_1A08(HuVecF *pos)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_1A70(HuVecF *dir)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_1AD8(void)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    return &light->dir;
}

void fn_1_1B00(s32 r, s32 g, s32 b, s32 a)
{
    M676_LIGHT *light = lbl_1_bss_42C->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_1B84(OMOBJMAN *objman, M676_FOG *fogTbl)
{
    s32 i;
    M676_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_1C84);
    lbl_1_bss_428 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_1CDC);
    }
}

void fn_1_1C84(OMOBJ *obj)
{
    M676_FOGWORK *work = lbl_1_bss_428->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_1CDC(s16 layerNo)
{
    M676_FOGWORK *work;
    M676_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_428->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_1DD0(OMOBJ_FUNC hook)
{
    M676_FOGWORK *work;

    if (lbl_1_bss_428 != NULL) {
        work = lbl_1_bss_428->data;
        work->hook = hook;
    }
}

void fn_1_1E10(float time)
{
    M676_FOGWORK *work;

    if (lbl_1_bss_428 != NULL) {
        work = lbl_1_bss_428->data;
        work->time = time;
    }
}

void fn_1_1E50(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_21BC);
    lbl_1_bss_424 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_12C;
    if (lbl_1_bss_42C == NULL) {
        work->shadowDir = lbl_1_data_120;
    } else {
        work->shadowDir = *fn_1_1AD8();
    }
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            num = i + 1;
            cam = &work->cam[i];
            cam->view = *view;
            cam->viewTarget = *view;
            cam->pos = view->center;
            cam->pos.z -= 1000.0;
            cam->up.x = cam->up.z = 0.0f;
            cam->up.y = 1.0f;
            cam->target = view->center;
            cam->fov = fov;
            cam->near = near;
            cam->far = far;
            cam->aspect = 1.2f;
            cam->vpX = cam->scX = 0.0f;
            cam->vpY = cam->scY = 0.0f;
            cam->vpW = cam->scW = 640.0f;
            cam->vpH = cam->scH = 480.0f;
        }
    }
    Hu3DCameraCreate(bits);
    Hu3DCameraPerspectiveSet(bits, fov, near, far, 1.2f);
    omCameraViewSetMulti(bits, view);
    obj = omAddObjEx(objman, 29, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, num);
    omOutViewMulti(obj);
}

void fn_1_21BC(OMOBJ *obj)
{
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 shadowF;
    s32 i;
    u32 bit;

    work = obj->data;
    shadowF = FALSE;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (work->bits & bit) {
            cam = &work->cam[i];
            Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
            Hu3DCameraPerspectiveGet(bit, &cam->fov, &cam->near, &cam->far);
            if (!shadowF) {
                if (work->shadowDist > 0.0) {
                    fn_1_28BC(work->bits, &work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                    Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
                }
                shadowF = TRUE;
            }
            if (work->cam[i].motF) {
                fn_1_23E0(obj, bit, i);
            }
            if (work->hook != NULL) {
                work->hook(obj, bit, i);
            }
            CenterM[i] = cam->view.center;
            CRotM[i] = cam->view.rot;
            CZoomM[i] = cam->view.zoom;
            Hu3DCameraPerspectiveSet(bit, cam->fov, cam->near, cam->far, cam->aspect);
            Hu3DCameraViewportSet(bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, 0.0f, 1.0f);
            Hu3DCameraScissorSet(bit, cam->scX, cam->scY, cam->scW, cam->scH);
        }
    }
}

void fn_1_23E0(OMOBJ *obj, s32 bit, u32 no)
{
    M676_CAMWORK *work;
    M676_CAMERA *cam;

    work = obj->data;
    cam = &work->cam[no];
    fn_1_24D8(obj, bit, no);
    if (Hu3DMotionEndCheck(cam->modelId)) {
        Hu3DModelKill(cam->modelId);
        cam->viewTarget.center = CenterM[no];
        cam->viewTarget.rot = CRotM[no];
        cam->viewTarget.zoom = CZoomM[no];
        cam->motF = FALSE;
    }
}

void fn_1_24D8(OMOBJ *obj, s32 bit, u32 no)
{
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    HuVecF dir;

    work = obj->data;
    cam = &work->cam[no];
    CenterM[no] = cam->target;
    dir.x = cam->pos.x - cam->target.x;
    dir.y = cam->pos.y - cam->target.y;
    dir.z = cam->pos.z - cam->target.z;
    CRotM[no].x = 180.0 * (atan2(-dir.y, sqrtf(dir.x * dir.x + dir.z * dir.z)) / M_PI);
    CRotM[no].y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    CRotM[no].z = 0.0f;
    CZoomM[no] = sqrtf(dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y));
    cam->view.center = CenterM[no];
    cam->view.rot = CRotM[no];
    cam->view.zoom = CZoomM[no];
}

void fn_1_28BC(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist)
{
    static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const HuVecF *up = upTbl;
    float angle;
    float camDist;
    HuVecF pos;
    HuVecF dirN;

    angle = (M_PI * (fov / 2.0f)) / 180.0;
    camDist = dist / tanf(angle);
    PSVECNormalize(dir, &dirN);
    PSVECScale(&dirN, &pos, camDist);
    PSVECSubtract(target, &pos, &pos);
    if (fabs(dirN.y) > 0.5) {
        up++;
    }
    Hu3DShadowMultiCreate(fov, camDist - dist, camDist + dist, bits);
    Hu3DShadowMultiPosSet(&pos, (HuVecF *)up, target, bits);
    Hu3DShadowMultiSizeSet(480, bits);
    Hu3DShadowMultiTPLvlSet(0.4f, bits);
}

s32 fn_1_2A68(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_2AAC(M676_CAMHOOK hook)
{
    M676_CAMWORK *work = lbl_1_bss_424->data;

    work->hook = hook;
}

void fn_1_2AD4(u32 bits, float aspect)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_2B48(s32 bit, float x, float y, float w, float h)
{
    float sizeW;
    float sizeH;
    float ofsX;
    float ofsY;

    ofsX = 0.0f;
    ofsY = 0.0f;
    sizeW = 32.0 * (1.0 - w / 640.0f);
    sizeH = 80.0 * (1.0 - h / 480.0f);
    if (x + 0.5 * w >= 320.0) {
        ofsX = -sizeW;
    }
    if (y + 0.5 * h >= 240.0) {
        ofsY = -sizeH;
    }
    fn_1_2D10(bit, x + ofsX, y + ofsY, w + sizeW, h + sizeH);
    fn_1_2D90(bit, x, y, w, h);
}

void fn_1_2D10(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->vpX = x;
            cam->vpY = y;
            cam->vpW = w;
            cam->vpH = h;
        }
    }
}

void fn_1_2D90(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->scX = x;
            cam->scY = y;
            cam->scW = w;
            cam->scH = h;
        }
    }
}

void fn_1_2E10(float fov)
{
    OMOBJ *obj;
    M676_CAMWORK *work;

    obj = lbl_1_bss_424;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_2E40(HuVecF *dir)
{
    OMOBJ *obj;
    M676_CAMWORK *work;

    obj = lbl_1_bss_424;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_2E90(void)
{
    OMOBJ *obj;
    M676_CAMWORK *work;

    obj = lbl_1_bss_424;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_2EC0(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M676_CAMWORK *work;

    obj = lbl_1_bss_424;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_2EF8(u32 bits, void *data)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    motId = Hu3DMotionCreate(data);
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->motId = motId;
            cam->modelId = Hu3DModelCameraCreate(motId, bit);
            Hu3DCameraMotionStart(cam->modelId, bit);
            cam->motF = TRUE;
        }
    }
}

void fn_1_2FB0(u32 bits)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            if (cam->motF) {
                fn_1_24D8(obj, bit, i);
                Hu3DModelKill(cam->modelId);
                cam->viewTarget.center = CenterM[i];
                cam->viewTarget.rot = CRotM[i];
                cam->viewTarget.zoom = CZoomM[i];
                cam->motF = FALSE;
            }
        }
    }
}

s32 fn_1_3450(u32 bits)
{
    OMOBJ *obj;
    M676_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_424;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_34D4(M676_FIT *fit, M676_SPHERE *sphere, s32 num, HuVecF *out)
{
    Mtx view;
    Mtx viewInv;
    HuVecF min;
    HuVecF max;
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF pos2;
    HuVecF center;
    HuVecF dirN;
    M676_SPHERE *p;
    s32 i;
    double aspect;
    double tanV;
    double scaleX;
    double scaleY;
    double minZ;
    double rX;
    double rY;
    double distX;
    double distY;
    double dist;
    double h;

    C_MTXLookAt(view, &zero, &fit->up, &fit->dir);
    PSMTXInverse(view, viewInv);
    aspect = (double)fit->w / (double)fit->h;
    tanV = tan(fit->fov / 2.0f);
    scaleX = aspect * (tanV * ((double)(fit->w - fit->marginX * 2) / (double)fit->w));
    scaleY = tanV * ((double)(fit->h - fit->marginY * 2) / (double)fit->h);
    p = sphere;
    PSMTXMultVecSR(view, &p->pos, &min);
    max = min;
    minZ = min.z - p->radius;
    p++;
    for (i = 1; i < num; i++, p++) {
        PSMTXMultVecSR(view, &p->pos, &pos);
        minZ = (minZ < pos.z - p->radius) ? minZ : pos.z - p->radius;
    }
    p = sphere;
    for (i = 0; i < num; i++, p++) {
        PSMTXMultVecSR(view, &p->pos, &pos2);
        rX = p->radius + scaleX * (pos2.z - minZ);
        rY = p->radius + scaleY * (pos2.z - minZ);
        min.x = (min.x < pos2.x - rX) ? min.x : pos2.x - rX;
        min.y = (min.y < pos2.y - rY) ? min.y : pos2.y - rY;
        max.x = (max.x > pos2.x + rX) ? max.x : pos2.x + rX;
        max.y = (max.y > pos2.y + rY) ? max.y : pos2.y + rY;
    }
    distX = ((max.x - min.x) / 2.0f) / scaleX;
    distY = ((max.y - min.y) / 2.0f) / scaleY;
    dist = (distX > distY) ? distX : distY;
    if (distX > distY) {
        h = (max.x - min.x) * (scaleY / scaleX);
        max.y = min.y + h;
    }
    center.x = (min.x + max.x) / 2.0f;
    center.y = (min.y + max.y) / 2.0f;
    center.z = minZ;
    PSMTXMultVecSR(viewInv, &center, &center);
    PSVECNormalize(&fit->dir, &dirN);
    PSVECScale(&dirN, &dirN, dist);
    PSVECSubtract(&center, &dirN, out);
    return dist;
}

void fn_1_3A1C(OMOBJMAN *objman, M676_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M676_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_3AB8);
    lbl_1_bss_420 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M676_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M676_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_3B20(obj);
}

void fn_1_3AB8(OMOBJ *obj)
{
    M676_SNDWORK *work = lbl_1_bss_420->data;

    fn_1_3B78(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_3B20(OMOBJ *obj)
{
    M676_SNDWORK *work;
    M676_SND *snd;
    s32 i;

    work = lbl_1_bss_420->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_3B78(OMOBJ *obj)
{
    M676_SNDWORK *work;
    M676_SND *snd;
    s32 i;

    work = lbl_1_bss_420->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        if (snd->seId == -1) {
            continue;
        }
        if (HuAudFXStatusGet(snd->seId) != 2) {
            snd->seId = -1;
            continue;
        }
        if (snd->panF) {
            HuAudFXPanning(snd->seId, fn_1_3DFC(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_401C(snd->bits, snd->pos));
        }
    }
}

void fn_1_3C48(OMOBJ_FUNC hook)
{
    M676_SNDWORK *work;

    if (lbl_1_bss_420 != NULL) {
        work = lbl_1_bss_420->data;
        work->hook = hook;
    }
}

s32 fn_1_3C88(float x)
{
    return fn_1_3CB4(1, x);
}

s32 fn_1_3CB4(u32 bits, float x)
{
    M676_SNDWORK *work;
    M676_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_420 != NULL) {
        work = lbl_1_bss_420->data;
        for (param = work->paramTbl; param->bits != 0; param++) {
            if (param->bits & bits) {
                x *= (param->panMax - param->panMin) / 576.0f;
                pan = param->panMin + x;
                if (pan < param->panMin) {
                    pan = param->panMin;
                }
                if (pan > param->panMax) {
                    pan = param->panMax;
                }
                break;
            }
        }
    }
    return pan;
}

s32 fn_1_3DD0(HuVecF *pos)
{
    return fn_1_3DFC(1, pos);
}

s32 fn_1_3DFC(u32 bits, HuVecF *pos)
{
    M676_CAMWORK *work;
    M676_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_424->data;
    cam = &work->cam[fn_1_2A68(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_3CB4(bits, x);
}

s32 fn_1_3FF0(HuVecF *pos)
{
    return fn_1_401C(1, pos);
}

s32 fn_1_401C(u32 bits, HuVecF *pos)
{
    M676_SNDWORK *work;
    M676_CAMWORK *camWork;
    M676_CAMERA *cam;
    M676_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_420 != NULL) {
        work = lbl_1_bss_420->data;
        camWork = lbl_1_bss_424->data;
        cam = &camWork->cam[fn_1_2A68(bits)];
        for (param = work->paramTbl; param->bits != 0; param++) {
            if (param->bits & bits) {
                C_MTXLookAt(mtx, &cam->pos, &cam->up, &cam->target);
                PSMTXMultVec(mtx, pos, &viewPos);
                z = -viewPos.z;
                if (z < param->mid) {
                    t = (param->mid - z) / (param->mid - param->near);
                    t *= param->volMax - param->volMid;
                    vol = param->volMid + t;
                } else {
                    t = (z - param->mid) / (param->far - param->mid);
                    t *= param->volMid - param->volMin;
                    vol = param->volMid - t;
                }
                if (vol < param->volMin) {
                    vol = param->volMin;
                }
                if (vol > param->volMax) {
                    vol = param->volMax;
                }
                break;
            }
        }
    }
    return vol;
}

s32 fn_1_4280(s32 seNo, HuVecF *pos)
{
    return fn_1_42B4(1, seNo, pos);
}

s32 fn_1_42B4(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_401C(bit, pos), fn_1_3DFC(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_4754(s32 seNo, HuVecF *pos)
{
    return fn_1_4788(1, seNo, pos);
}

s32 fn_1_4788(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_3DFC(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_49C8(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_4A0C(1, seNo, pos, panF, volF);
}

s32 fn_1_4A0C(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    s32 i;
    s32 seId;
    u32 bit;
    s32 pan;
    s32 vol;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            if (panF) {
                pan = fn_1_3DFC(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_401C(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4F54(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_4F08(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_4F54(1, seNo, seId, pos, panF, volF);
}

void fn_1_4F54(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M676_SNDWORK *work;
    M676_SND *snd;
    s32 i;

    work = lbl_1_bss_420->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        if (snd->seId == -1) {
            snd->seId = seId;
            snd->seNo = seNo;
            snd->bits = bits;
            snd->panF = panF;
            snd->volF = volF;
            snd->pos = pos;
            break;
        }
    }
}

void fn_1_4FCC(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_2E0[i] = -1;
        lbl_1_bss_1A0[i] = -1;
    }
}

s32 fn_1_5024(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_2E0[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_2E0[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_50A8(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_5024(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_1A0[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1A0[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_51B0(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_5024(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_1A0[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_1A0[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_52C0(float start, float end, float t)
{
    float result = fmodf(end - start, 360.0);

    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(start + (t * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

float fn_1_53DC(float start, float end)
{
    float result = fmodf(end - start, 360.0);

    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    return result;
}

float fn_1_5490(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_552C(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_5698(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

/* Aims a throw from start to end that rises height above the higher end: vel gets the first
   velocity, the result is the number of frames (0 when there is no throw). */
s32 fn_1_56F0(HuVecF *start, HuVecF *end, float gravity, float height, HuVecF *vel)
{
    float dist;
    float dy;
    float div;
    float speed;

    vel->x = end->x - start->x;
    vel->y = height;
    vel->z = end->z - start->z;
    dist = PSVECMag(vel);
    if (dist == 0.0) {
        return 0;
    }
    dy = end->y - start->y;
    div = 2.0f * (dist - dy);
    if (div == 0.0) {
        speed = 0.0f;
    } else {
        speed = sqrt(gravity * (dist * dist) / div);
    }
    PSVECScale(vel, vel, speed / dist);
    vel->y = speed;
    if (speed == 0.0) {
        return 0;
    }
    return dist / speed;
}
