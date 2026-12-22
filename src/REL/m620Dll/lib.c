#define _MATH_H
#include "REL/m620Dll/m620.h"
#include "string.h"

#define M_PI 3.141592653589793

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

extern inline double fabs(double x)
{
    return __fabs(x);
}

static inline float fmodf(float x, float m)
{
    return (float)fmod((double)x, (double)m);
}

static inline float tanf(float x)
{
    return (float)tan((double)x);
}

#include "datadir_enum.h"

OMOBJ *lbl_1_bss_300;
OMOBJ *lbl_1_bss_2FC;
OMOBJ *lbl_1_bss_2F8;
OMOBJ *lbl_1_bss_2F4;
OMOBJ *lbl_1_bss_2F0;
s32 lbl_1_bss_1B0[80];
s32 lbl_1_bss_70[80];

HuVecF lbl_1_data_C0 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_CC = { 0, 0, 0, 0 };

void fn_1_117C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_1240);
    lbl_1_bss_300 = obj;
    lbl_1_bss_2FC = lbl_1_bss_2F8 = lbl_1_bss_2F4 = lbl_1_bss_2F0 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_432C();
}

void fn_1_123C(void) { }

void fn_1_1240(OMOBJ *obj) { }

void fn_1_1244(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M620_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_134C);
    lbl_1_bss_2FC = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M620_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_134C(OMOBJ *obj)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_13A4(void)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_2640(&light->dir);
}

void fn_1_1408(s32 modelId, char *name)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_2640(&light->dir);
    }
}

void fn_1_14BC(OMOBJ_FUNC hook)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    light->hook = hook;
}

void fn_1_14E4(HuVecF *pos)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_154C(HuVecF *dir)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_15B4(void)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    return &light->dir;
}

void fn_1_15DC(s32 r, s32 g, s32 b, s32 a)
{
    M620_LIGHT *light = lbl_1_bss_2FC->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_1660(OMOBJMAN *objman, M620_FOG *fogTbl)
{
    s32 i;
    M620_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_1760);
    lbl_1_bss_2F8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_17B8);
    }
}

void fn_1_1760(OMOBJ *obj)
{
    M620_FOGWORK *work = lbl_1_bss_2F8->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_17B8(s16 layerNo)
{
    M620_FOGWORK *work;
    M620_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_2F8->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_18AC(OMOBJ_FUNC hook)
{
    M620_FOGWORK *work;

    if (lbl_1_bss_2F8 != NULL) {
        work = lbl_1_bss_2F8->data;
        work->hook = hook;
    }
}

void fn_1_18EC(float time)
{
    M620_FOGWORK *work;

    if (lbl_1_bss_2F8 != NULL) {
        work = lbl_1_bss_2F8->data;
        work->time = time;
    }
}

void fn_1_192C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_1C88);
    lbl_1_bss_2F4 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_CC;
    if (lbl_1_bss_2FC == NULL) {
        work->shadowDir = lbl_1_data_C0;
    } else {
        work->shadowDir = *fn_1_15B4();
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
            cam->vpX = 0.0f;
            cam->vpY = 0.0f;
            cam->vpW = 640.0f;
            cam->vpH = 480.0f;
        }
    }
    Hu3DCameraCreate(bits);
    Hu3DCameraPerspectiveSet(bits, fov, near, far, 1.2f);
    omCameraViewSetMulti(bits, view);
    obj = omAddObjEx(objman, 29, 0, 0, -1, omOutViewMulti);
    omOutViewMultiCntSet(obj, num);
    omOutViewMulti(obj);
}

void fn_1_1C88(OMOBJ *obj)
{
    M620_CAMWORK *work;
    M620_CAMERA *cam;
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
                    fn_1_2320(&work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                    Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
                }
                shadowF = TRUE;
            }
            if (work->cam[i].motF) {
                fn_1_1EAC(obj, bit, i);
            } else {
                if (work->hook != NULL) {
                    work->hook(obj, bit, i);
                }
                CenterM[i] = cam->view.center;
                CRotM[i] = cam->view.rot;
                CZoomM[i] = cam->view.zoom;
            }
            Hu3DCameraPerspectiveSet(bit, cam->fov, cam->near, cam->far, cam->aspect);
            Hu3DCameraViewportSet(bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH, 0.0f, 1.0f);
            Hu3DCameraScissorSet(bit, cam->vpX, cam->vpY, cam->vpW, cam->vpH);
        }
    }
}

void fn_1_1EAC(OMOBJ *obj, s32 bit, u32 no)
{
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    float xz;
    float len;
    HuVecF dir;

    work = obj->data;
    cam = &work->cam[no];
    CenterM[no] = cam->target;
    dir.x = cam->pos.x - cam->target.x;
    dir.y = cam->pos.y - cam->target.y;
    dir.z = cam->pos.z - cam->target.z;
    xz = dir.x * dir.x + dir.z * dir.z;
    CRotM[no].x = 180.0 * (atan2(-dir.y, sqrtf(xz)) / M_PI);
    CRotM[no].y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    CRotM[no].z = 0.0f;
    len = dir.z * dir.z + (dir.x * dir.x + dir.y * dir.y);
    CZoomM[no] = sqrtf(len);
    cam->view.center = CenterM[no];
    cam->view.rot = CRotM[no];
    cam->view.zoom = CZoomM[no];
    if (Hu3DMotionEndCheck(cam->modelId)) {
        Hu3DModelKill(cam->modelId);
        cam->viewTarget.center = CenterM[no];
        cam->viewTarget.rot = CRotM[no];
        cam->viewTarget.zoom = CZoomM[no];
        cam->motF = FALSE;
    }
}

void fn_1_2320(HuVecF *dir, HuVecF *target, float fov, float dist)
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
    Hu3DShadowCreate(fov, camDist - dist, camDist + dist);
    Hu3DShadowPosSet(&pos, (HuVecF *)up, target);
    Hu3DShadowSizeSet(480);
    Hu3DShadowTPLvlSet(0.4f);
}

s32 fn_1_24B0(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_24F4(M620_CAMHOOK hook)
{
    M620_CAMWORK *work = lbl_1_bss_2F4->data;

    work->hook = hook;
}

void fn_1_251C(u32 bits, float aspect)
{
    OMOBJ *obj;
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2F4;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_2590(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2F4;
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

void fn_1_2610(float fov)
{
    OMOBJ *obj;
    M620_CAMWORK *work;

    obj = lbl_1_bss_2F4;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_2640(HuVecF *dir)
{
    OMOBJ *obj;
    M620_CAMWORK *work;

    obj = lbl_1_bss_2F4;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_2690(void)
{
    OMOBJ *obj;
    M620_CAMWORK *work;

    obj = lbl_1_bss_2F4;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_26C0(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M620_CAMWORK *work;

    obj = lbl_1_bss_2F4;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_26F8(u32 bits, void *data)
{
    OMOBJ *obj;
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2F4;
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

s32 fn_1_27B0(u32 bits)
{
    OMOBJ *obj;
    M620_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2F4;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_2834(M620_FIT *fit, M620_SPHERE *sphere, s32 num, HuVecF *out)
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
    M620_SPHERE *p;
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

void fn_1_2D7C(OMOBJMAN *objman, M620_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M620_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_2E18);
    lbl_1_bss_2F0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M620_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M620_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_2E80(obj);
}

void fn_1_2E18(OMOBJ *obj)
{
    M620_SNDWORK *work = lbl_1_bss_2F0->data;

    fn_1_2ED8(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_2E80(OMOBJ *obj)
{
    M620_SNDWORK *work;
    M620_SND *snd;
    s32 i;

    work = lbl_1_bss_2F0->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_2ED8(OMOBJ *obj)
{
    M620_SNDWORK *work;
    M620_SND *snd;
    s32 i;

    work = lbl_1_bss_2F0->data;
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
            HuAudFXPanning(snd->seId, fn_1_315C(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_337C(snd->bits, snd->pos));
        }
    }
}

void fn_1_2FA8(OMOBJ_FUNC hook)
{
    M620_SNDWORK *work;

    if (lbl_1_bss_2F0 != NULL) {
        work = lbl_1_bss_2F0->data;
        work->hook = hook;
    }
}

s32 fn_1_2FE8(float x)
{
    return fn_1_3014(1, x);
}

s32 fn_1_3014(u32 bits, float x)
{
    M620_SNDWORK *work;
    M620_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_2F0 != NULL) {
        work = lbl_1_bss_2F0->data;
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

s32 fn_1_3130(HuVecF *pos)
{
    return fn_1_315C(1, pos);
}

s32 fn_1_315C(u32 bits, HuVecF *pos)
{
    M620_CAMWORK *work;
    M620_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_2F4->data;
    cam = &work->cam[fn_1_24B0(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_3014(bits, x);
}

s32 fn_1_3350(HuVecF *pos)
{
    return fn_1_337C(1, pos);
}

s32 fn_1_337C(u32 bits, HuVecF *pos)
{
    M620_SNDWORK *work;
    M620_CAMWORK *camWork;
    M620_CAMERA *cam;
    M620_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_2F0 != NULL) {
        work = lbl_1_bss_2F0->data;
        camWork = lbl_1_bss_2F4->data;
        cam = &camWork->cam[fn_1_24B0(bits)];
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

s32 fn_1_35E0(s32 seNo, HuVecF *pos)
{
    return fn_1_3614(1, seNo, pos);
}

s32 fn_1_3614(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_337C(bit, pos), fn_1_315C(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_3AB4(s32 seNo, HuVecF *pos)
{
    return fn_1_3AE8(1, seNo, pos);
}

s32 fn_1_3AE8(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_315C(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_3D28(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_3D6C(1, seNo, pos, panF, volF);
}

s32 fn_1_3D6C(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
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
                pan = fn_1_315C(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_337C(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_42B4(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_4268(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_42B4(1, seNo, seId, pos, panF, volF);
}

void fn_1_42B4(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M620_SNDWORK *work;
    M620_SND *snd;
    s32 i;

    work = lbl_1_bss_2F0->data;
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

void fn_1_432C(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_1B0[i] = -1;
        lbl_1_bss_70[i] = -1;
    }
}

s32 fn_1_4384(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_1B0[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_1B0[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_4408(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_4384(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_70[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_70[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_4510(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_4384(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_70[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_70[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_4620(float start, float end, float t)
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

float fn_1_473C(float start, float end)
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

float fn_1_47F0(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_488C(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_49F8(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}
