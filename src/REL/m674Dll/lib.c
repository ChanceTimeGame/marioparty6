#define _MATH_H
#include "REL/m674Dll/m674.h"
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
extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

extern inline double sqrt(double x)
{
    if(x > 0.0)
    {
        double guess = __frsqrte(x);                   /* returns an approximation to    */
        guess = .5*guess*(3.0 - guess*guess*x);      /* now have 8 sig bits            */
        guess = .5*guess*(3.0 - guess*guess*x);      /* now have 16 sig bits            */
        guess = .5*guess*(3.0 - guess*guess*x);      /* now have 32 sig bits            */
        guess = .5*guess*(3.0 - guess*guess*x);      /* now have > 53 sig bits        */
        return x*guess ;
    }
    else if ( x == 0 )
        return 0;
    else if ( x )
        return NAN;

    return INFINITY;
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

#include "datadir_enum.h"

OMOBJ *lbl_1_bss_2D8;
OMOBJ *lbl_1_bss_2D4;
OMOBJ *lbl_1_bss_2D0;
OMOBJ *lbl_1_bss_2CC;
OMOBJ *lbl_1_bss_2C8;
s32 lbl_1_bss_188[80];
s32 lbl_1_bss_48[80];

HuVecF lbl_1_data_C8 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_D4 = { 0, 0, 0, 0 };

void fn_1_F8C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_1050);
    lbl_1_bss_2D8 = obj;
    lbl_1_bss_2D4 = lbl_1_bss_2D0 = lbl_1_bss_2CC = lbl_1_bss_2C8 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_48B8();
}

void fn_1_104C(void) { }

void fn_1_1050(OMOBJ *obj) { }

void fn_1_1054(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M674_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_115C);
    lbl_1_bss_2D4 = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M674_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_115C(OMOBJ *obj)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_11B4(void)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_272C(&light->dir);
}

void fn_1_1218(s32 modelId, char *name)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_272C(&light->dir);
    }
}

void fn_1_12CC(OMOBJ_FUNC hook)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    light->hook = hook;
}

void fn_1_12F4(HuVecF *pos)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_135C(HuVecF *dir)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_13C4(void)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    return &light->dir;
}

void fn_1_13EC(s32 r, s32 g, s32 b, s32 a)
{
    M674_LIGHT *light = lbl_1_bss_2D4->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_1470(OMOBJMAN *objman, M674_FOG *fogTbl)
{
    s32 i;
    M674_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_1570);
    lbl_1_bss_2D0 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_15C8);
    }
}

void fn_1_1570(OMOBJ *obj)
{
    M674_FOGWORK *work = lbl_1_bss_2D0->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_15C8(s16 layerNo)
{
    M674_FOGWORK *work;
    M674_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_2D0->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_16BC(OMOBJ_FUNC hook)
{
    M674_FOGWORK *work;

    if (lbl_1_bss_2D0 != NULL) {
        work = lbl_1_bss_2D0->data;
        work->hook = hook;
    }
}

void fn_1_16FC(float time)
{
    M674_FOGWORK *work;

    if (lbl_1_bss_2D0 != NULL) {
        work = lbl_1_bss_2D0->data;
        work->time = time;
    }
}

void fn_1_173C(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_1AA8);
    lbl_1_bss_2CC = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_D4;
    if (lbl_1_bss_2D4 == NULL) {
        work->shadowDir = lbl_1_data_C8;
    } else {
        work->shadowDir = *fn_1_13C4();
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

void fn_1_1AA8(OMOBJ *obj)
{
    M674_CAMWORK *work;
    M674_CAMERA *cam;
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
                    fn_1_21A8(work->bits, &work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                    Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
                }
                shadowF = TRUE;
            }
            if (work->cam[i].motF) {
                fn_1_1CCC(obj, bit, i);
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

void fn_1_1CCC(OMOBJ *obj, s32 bit, u32 no)
{
    M674_CAMWORK *work;
    M674_CAMERA *cam;

    work = obj->data;
    cam = &work->cam[no];
    fn_1_1DC4(obj, bit, no);
    if (Hu3DMotionEndCheck(cam->modelId)) {
        Hu3DModelKill(cam->modelId);
        cam->viewTarget.center = CenterM[no];
        cam->viewTarget.rot = CRotM[no];
        cam->viewTarget.zoom = CZoomM[no];
        cam->motF = FALSE;
    }
}

void fn_1_1DC4(OMOBJ *obj, s32 bit, u32 no)
{
    M674_CAMWORK *work;
    M674_CAMERA *cam;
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
}

void fn_1_21A8(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist)
{
    static const HuVecF upTbl[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const HuVecF *up = upTbl;
    float angle;
    float tanV;
    float camDist;
    HuVecF pos;
    HuVecF dirN;

    angle = (M_PI * (fov / 2.0f)) / 180.0;
    tanV = tan(angle);
    camDist = dist / tanV;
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

s32 fn_1_2354(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_2398(M674_CAMHOOK hook)
{
    M674_CAMWORK *work = lbl_1_bss_2CC->data;

    work->hook = hook;
}

void fn_1_23C0(u32 bits, float aspect)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_2434(s32 bit, float x, float y, float w, float h)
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
    fn_1_25FC(bit, x + ofsX, y + ofsY, w + sizeW, h + sizeH);
    fn_1_267C(bit, x, y, w, h);
}

void fn_1_25FC(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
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

void fn_1_267C(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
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

void fn_1_26FC(float fov)
{
    OMOBJ *obj;
    M674_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_272C(HuVecF *dir)
{
    OMOBJ *obj;
    M674_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_277C(void)
{
    OMOBJ *obj;
    M674_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_27AC(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M674_CAMWORK *work;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_27E4(u32 bits, void *data)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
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

void fn_1_289C(u32 bits)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            if (cam->motF) {
                fn_1_1DC4(obj, bit, i);
                Hu3DModelKill(cam->modelId);
                cam->viewTarget.center = CenterM[i];
                cam->viewTarget.rot = CRotM[i];
                cam->viewTarget.zoom = CZoomM[i];
                cam->motF = FALSE;
            }
        }
    }
}

s32 fn_1_2D3C(u32 bits)
{
    OMOBJ *obj;
    M674_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2CC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_2DC0(M674_FIT *fit, M674_SPHERE *sphere, s32 num, HuVecF *out)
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
    M674_SPHERE *p;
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

void fn_1_3308(OMOBJMAN *objman, M674_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M674_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_33A4);
    lbl_1_bss_2C8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M674_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M674_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_340C(obj);
}

void fn_1_33A4(OMOBJ *obj)
{
    M674_SNDWORK *work = lbl_1_bss_2C8->data;

    fn_1_3464(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_340C(OMOBJ *obj)
{
    M674_SNDWORK *work;
    M674_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_3464(OMOBJ *obj)
{
    M674_SNDWORK *work;
    M674_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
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
            HuAudFXPanning(snd->seId, fn_1_36E8(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_3908(snd->bits, snd->pos));
        }
    }
}

void fn_1_3534(OMOBJ_FUNC hook)
{
    M674_SNDWORK *work;

    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
        work->hook = hook;
    }
}

s32 fn_1_3574(float x)
{
    return fn_1_35A0(1, x);
}

s32 fn_1_35A0(u32 bits, float x)
{
    M674_SNDWORK *work;
    M674_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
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

s32 fn_1_36BC(HuVecF *pos)
{
    return fn_1_36E8(1, pos);
}

s32 fn_1_36E8(u32 bits, HuVecF *pos)
{
    M674_CAMWORK *work;
    M674_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_2CC->data;
    cam = &work->cam[fn_1_2354(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_35A0(bits, x);
}

s32 fn_1_38DC(HuVecF *pos)
{
    return fn_1_3908(1, pos);
}

s32 fn_1_3908(u32 bits, HuVecF *pos)
{
    M674_SNDWORK *work;
    M674_CAMWORK *camWork;
    M674_CAMERA *cam;
    M674_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_2C8 != NULL) {
        work = lbl_1_bss_2C8->data;
        camWork = lbl_1_bss_2CC->data;
        cam = &camWork->cam[fn_1_2354(bits)];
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

s32 fn_1_3B6C(s32 seNo, HuVecF *pos)
{
    return fn_1_3BA0(1, seNo, pos);
}

s32 fn_1_3BA0(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_3908(bit, pos), fn_1_36E8(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_4040(s32 seNo, HuVecF *pos)
{
    return fn_1_4074(1, seNo, pos);
}

s32 fn_1_4074(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_36E8(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_42B4(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_42F8(1, seNo, pos, panF, volF);
}

s32 fn_1_42F8(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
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
                pan = fn_1_36E8(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_3908(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4840(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_47F4(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_4840(1, seNo, seId, pos, panF, volF);
}

void fn_1_4840(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M674_SNDWORK *work;
    M674_SND *snd;
    s32 i;

    work = lbl_1_bss_2C8->data;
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

void fn_1_48B8(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_188[i] = -1;
        lbl_1_bss_48[i] = -1;
    }
}

s32 fn_1_4910(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_188[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_188[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_4994(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_4910(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_48[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_48[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_4A9C(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_4910(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_48[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_48[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_4BAC(float start, float end, float t)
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

float fn_1_4CC8(float start, float end)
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

float fn_1_4D7C(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_4E18(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_4F84(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

s32 fn_1_4FDC(HuVecF *from, HuVecF *to, float gravity, float height, HuVecF *vel)
{
    float dist;
    float dy;
    float speed;
    float denom;

    vel->x = to->x - from->x;
    vel->y = height;
    vel->z = to->z - from->z;
    dist = PSVECMag(vel);
    if (0.0 == dist) {
        return 0;
    }
    dy = to->y - from->y;
    denom = 2.0f * (dist - dy);
    if (0.0 == denom) {
        speed = 0.0f;
    } else {
        speed = sqrt(gravity * (dist * dist) / denom);
    }
    PSVECScale(vel, vel, speed / dist);
    vel->y = speed;
    if (0.0 == speed) {
        return 0;
    }
    return dist / speed;
}
