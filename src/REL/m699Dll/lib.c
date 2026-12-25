#define _MATH_H
#include "REL/m699Dll/m699.h"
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

OMOBJ *lbl_1_bss_420;
OMOBJ *lbl_1_bss_41C;
OMOBJ *lbl_1_bss_418;
OMOBJ *lbl_1_bss_414;
OMOBJ *lbl_1_bss_410;
s32 lbl_1_bss_2D0[80];
s32 lbl_1_bss_190[80];

HuVecF lbl_1_data_E8 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_F4 = { 0, 0, 0, 0 };

void fn_1_12B8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_137C);
    lbl_1_bss_420 = obj;
    lbl_1_bss_41C = lbl_1_bss_418 = lbl_1_bss_414 = lbl_1_bss_410 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_4BD4();
}

void fn_1_1378(void) { }

void fn_1_137C(OMOBJ *obj) { }

void fn_1_1380(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M699_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_1488);
    lbl_1_bss_41C = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M699_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_1488(OMOBJ *obj)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_14E0(void)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_2A48(&light->dir);
}

void fn_1_1544(s32 modelId, char *name)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_2A48(&light->dir);
    }
}

void fn_1_15F8(OMOBJ_FUNC hook)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    light->hook = hook;
}

void fn_1_1620(HuVecF *pos)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_1688(HuVecF *dir)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_16F0(void)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    return &light->dir;
}

void fn_1_1718(s32 r, s32 g, s32 b, s32 a)
{
    M699_LIGHT *light = lbl_1_bss_41C->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_179C(OMOBJMAN *objman, M699_FOG *fogTbl)
{
    s32 i;
    M699_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_189C);
    lbl_1_bss_418 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_18F4);
    }
}

void fn_1_189C(OMOBJ *obj)
{
    M699_FOGWORK *work = lbl_1_bss_418->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_18F4(s16 layerNo)
{
    M699_FOGWORK *work;
    M699_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_418->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_19E8(OMOBJ_FUNC hook)
{
    M699_FOGWORK *work;

    if (lbl_1_bss_418 != NULL) {
        work = lbl_1_bss_418->data;
        work->hook = hook;
    }
}

void fn_1_1A28(float time)
{
    M699_FOGWORK *work;

    if (lbl_1_bss_418 != NULL) {
        work = lbl_1_bss_418->data;
        work->time = time;
    }
}

void fn_1_1A68(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_1DD4);
    lbl_1_bss_414 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_F4;
    if (lbl_1_bss_41C == NULL) {
        work->shadowDir = lbl_1_data_E8;
    } else {
        work->shadowDir = *fn_1_16F0();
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

void fn_1_1DD4(OMOBJ *obj)
{
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;

    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (work->bits & bit) {
            cam = &work->cam[i];
            Hu3DCameraPosGet(bit, &cam->pos, &cam->up, &cam->target);
            Hu3DCameraPerspectiveGet(bit, &cam->fov, &cam->near, &cam->far);
            if (work->shadowDist > 0.0) {
                fn_1_24C4(work->bits, &work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
            }
            if (work->cam[i].motF) {
                fn_1_1FE8(obj, bit, i);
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

void fn_1_1FE8(OMOBJ *obj, s32 bit, u32 no)
{
    M699_CAMWORK *work;
    M699_CAMERA *cam;

    work = obj->data;
    cam = &work->cam[no];
    fn_1_20E0(obj, bit, no);
    if (Hu3DMotionEndCheck(cam->modelId)) {
        Hu3DModelKill(cam->modelId);
        cam->viewTarget.center = CenterM[no];
        cam->viewTarget.rot = CRotM[no];
        cam->viewTarget.zoom = CZoomM[no];
        cam->motF = FALSE;
    }
}

void fn_1_20E0(OMOBJ *obj, s32 bit, u32 no)
{
    M699_CAMWORK *work;
    M699_CAMERA *cam;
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

void fn_1_24C4(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist)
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

s32 fn_1_2670(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_26B4(M699_CAMHOOK hook)
{
    M699_CAMWORK *work = lbl_1_bss_414->data;

    work->hook = hook;
}

void fn_1_26DC(u32 bits, float aspect)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_2750(s32 bit, float x, float y, float w, float h)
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
    fn_1_2918(bit, x + ofsX, y + ofsY, w + sizeW, h + sizeH);
    fn_1_2998(bit, x, y, w, h);
}

void fn_1_2918(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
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

void fn_1_2998(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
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

void fn_1_2A18(float fov)
{
    OMOBJ *obj;
    M699_CAMWORK *work;

    obj = lbl_1_bss_414;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_2A48(HuVecF *dir)
{
    OMOBJ *obj;
    M699_CAMWORK *work;

    obj = lbl_1_bss_414;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_2A98(void)
{
    OMOBJ *obj;
    M699_CAMWORK *work;

    obj = lbl_1_bss_414;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_2AC8(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M699_CAMWORK *work;

    obj = lbl_1_bss_414;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_2B00(u32 bits, void *data)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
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

void fn_1_2BB8(u32 bits)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            if (cam->motF) {
                fn_1_20E0(obj, bit, i);
                Hu3DModelKill(cam->modelId);
                cam->viewTarget.center = CenterM[i];
                cam->viewTarget.rot = CRotM[i];
                cam->viewTarget.zoom = CZoomM[i];
                cam->motF = FALSE;
            }
        }
    }
}

s32 fn_1_3058(u32 bits)
{
    OMOBJ *obj;
    M699_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_414;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_30DC(M699_FIT *fit, M699_SPHERE *sphere, s32 num, HuVecF *out)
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
    M699_SPHERE *p;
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

void fn_1_3624(OMOBJMAN *objman, M699_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M699_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_36C0);
    lbl_1_bss_410 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M699_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M699_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_3728(obj);
}

void fn_1_36C0(OMOBJ *obj)
{
    M699_SNDWORK *work = lbl_1_bss_410->data;

    fn_1_3780(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_3728(OMOBJ *obj)
{
    M699_SNDWORK *work;
    M699_SND *snd;
    s32 i;

    work = lbl_1_bss_410->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_3780(OMOBJ *obj)
{
    M699_SNDWORK *work;
    M699_SND *snd;
    s32 i;

    work = lbl_1_bss_410->data;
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
            HuAudFXPanning(snd->seId, fn_1_3A04(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_3C24(snd->bits, snd->pos));
        }
    }
}

void fn_1_3850(OMOBJ_FUNC hook)
{
    M699_SNDWORK *work;

    if (lbl_1_bss_410 != NULL) {
        work = lbl_1_bss_410->data;
        work->hook = hook;
    }
}

s32 fn_1_3890(float x)
{
    return fn_1_38BC(1, x);
}

s32 fn_1_38BC(u32 bits, float x)
{
    M699_SNDWORK *work;
    M699_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_410 != NULL) {
        work = lbl_1_bss_410->data;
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

s32 fn_1_39D8(HuVecF *pos)
{
    return fn_1_3A04(1, pos);
}

s32 fn_1_3A04(u32 bits, HuVecF *pos)
{
    M699_CAMWORK *work;
    M699_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_414->data;
    cam = &work->cam[fn_1_2670(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_38BC(bits, x);
}

s32 fn_1_3BF8(HuVecF *pos)
{
    return fn_1_3C24(1, pos);
}

s32 fn_1_3C24(u32 bits, HuVecF *pos)
{
    M699_SNDWORK *work;
    M699_CAMWORK *camWork;
    M699_CAMERA *cam;
    M699_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_410 != NULL) {
        work = lbl_1_bss_410->data;
        camWork = lbl_1_bss_414->data;
        cam = &camWork->cam[fn_1_2670(bits)];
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

s32 fn_1_3E88(s32 seNo, HuVecF *pos)
{
    return fn_1_3EBC(1, seNo, pos);
}

s32 fn_1_3EBC(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_3C24(bit, pos), fn_1_3A04(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_435C(s32 seNo, HuVecF *pos)
{
    return fn_1_4390(1, seNo, pos);
}

s32 fn_1_4390(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_3A04(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_45D0(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_4614(1, seNo, pos, panF, volF);
}

s32 fn_1_4614(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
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
                pan = fn_1_3A04(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_3C24(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4B5C(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_4B10(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_4B5C(1, seNo, seId, pos, panF, volF);
}

void fn_1_4B5C(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M699_SNDWORK *work;
    M699_SND *snd;
    s32 i;

    work = lbl_1_bss_410->data;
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

void fn_1_4BD4(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_2D0[i] = -1;
        lbl_1_bss_190[i] = -1;
    }
}

s32 fn_1_4C2C(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_2D0[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_2D0[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_4CB0(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_4C2C(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_190[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_190[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_4DB8(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_4C2C(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_190[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_190[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_4EC8(float start, float end, float t)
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

float fn_1_4FE4(float start, float end)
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

float fn_1_5098(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

/* The angle in degrees (0 to 360) of the direction from a to b */
float fn_1_5134(HuVecF *a, HuVecF *b)
{
    float angle = fn_1_5098(a, b);

    if (angle < 0.0f) {
        angle += 360.0f;
    }
    return angle;
}

float fn_1_5230(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_539C(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

/* Aims a throw from start to end that rises height, and at least enough to reach the end: vel
   gets the first velocity, the result is the number of frames. */
s32 fn_1_53F4(HuVecF *start, HuVecF *end, float gravity, float height, HuVecF *vel)
{
    float dist;
    float dy;
    float div;
    float speed;

    dy = end->y - start->y;
    if (dy > 0.0) {
        div = 2.0 * gravity * dy;
        if (height < div) {
            height = div;
        }
    }
    vel->x = end->x - start->x;
    vel->y = height;
    vel->z = end->z - start->z;
    dist = PSVECMag(vel);
    if (0.0 == dist) {
        if (0.0 == dy) {
            vel->y = 0.0f;
        }
        return 1;
    }
    div = 2.0 * (dist - dy);
    if (div <= 0.0) {
        return 1;
    }
    speed = sqrt(gravity * (dist * dist) / div);
    PSVECScale(vel, vel, speed / dist);
    vel->y = speed;
    return dist / speed;
}
