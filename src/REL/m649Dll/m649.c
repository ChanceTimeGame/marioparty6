/* @@HEAD@@ */
#include "REL/m649Dll/m649.h"
#include "math.h"
#include "string.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJ *lbl_1_bss_334;
OMOBJ *lbl_1_bss_324[4];
M649_PLAYER *lbl_1_bss_314[4];
s32 lbl_1_bss_310;
OMOBJ *lbl_1_bss_308;
OMOBJ *lbl_1_bss_304;
OMOBJ *lbl_1_bss_300;
OMOBJ *lbl_1_bss_2FC;
OMOBJ *lbl_1_bss_2F8;
s32 lbl_1_bss_1B8[80];
s32 lbl_1_bss_78[80];
OMOBJMAN *lbl_1_bss_74;
s32 lbl_1_bss_70;
s32 lbl_1_bss_6C;
s32 lbl_1_bss_68;
s32 lbl_1_bss_64;
s32 lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_4C[4];
s32 lbl_1_bss_3C[4];
s32 lbl_1_bss_2C[4];
u32 lbl_1_bss_1C[4];
s32 lbl_1_bss_C[4];
s32 lbl_1_bss_8;
float lbl_1_bss_4;
float lbl_1_bss_0;

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, 0.0f, 0.0f }, { -60.0f, 0.0f, 0.0f }, 1000.0f };
HuVecF lbl_1_data_1C = { 0.0f, 800.0f, 0.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M649_SNDPARAM lbl_1_data_38[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 900.0f, 700.0f, 500.0f },
    { 0 },
};

MGSEQ_PARAM lbl_1_data_80 = {
    30,
    0,
    fn_1_330,
    fn_1_36C,
    fn_1_620,
    fn_1_6BC,
    fn_1_718,
    fn_1_7AC,
    fn_1_AD4,
    fn_1_B78,
    fn_1_BB0,
};

u32 lbl_1_data_A8[4] = { 1, 2, 4, 8 };
HuVecF lbl_1_data_B8 = { 0.0f, -1.0f, 0.0f };
GXColor lbl_1_data_C4 = { 0, 0, 0, 0 };
s32 lbl_1_data_C8[6] = { 0x930000, 0x930001, 0x8E005A, 0x8E00B9, 0x930006, 0x930028 };
M649_DATAE0 lbl_1_data_E0[6] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 5, -1, 0.2f, 0 },
};
HuVecF lbl_1_data_128[4] = {
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
    { 0.0f, 105.0f, 0.0f },
};
float lbl_1_data_158[7] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
M649_PLAYERPARAM lbl_1_data_174 = { 50.0f, 200.0f, 11.666667f, 0.0f, 1, 2.0f, 1, 1.5f, 2, 1, 2.0f, 1, 1.5f, 3, 4, 5 };
s32 lbl_1_data_1B4[4] = { 10, 11, 12, 13 };

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    s32 i;
    s32 dataNum;

    lbl_1_bss_70 = 0;
    lbl_1_bss_64 = -1;
    lbl_1_bss_60 = 0;
    lbl_1_bss_5C = 0;
    lbl_1_bss_8 = 0;
    lbl_1_bss_4 = 640.0f;
    lbl_1_bss_0 = 480.0f;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_3C[i] = 0;
    }
    lbl_1_bss_74 = omInitObjMan(120, 0x2000);
    omGameSysInit(lbl_1_bss_74);
    MgSeqCreate(&lbl_1_data_80);
    MgSeqModeHookAdd(4, fn_1_680);
    fn_1_13D8(lbl_1_bss_74);
    fn_1_14A0(lbl_1_bss_74, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    Hu3DBGColorSet(0, 0, 0);
    fn_1_1B88(lbl_1_bss_74, 15, 45.0f, 20.0f, 2000.0f, 0.0f, &lbl_1_data_0);
    dataNum = fn_1_1210(0);
    fn_1_2BCC(1, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(2, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(4, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2BCC(8, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2780(fn_1_C78);
    fn_1_3250(lbl_1_bss_74, lbl_1_data_38);
    fn_1_A220(lbl_1_bss_74);
    fn_1_4F24(lbl_1_bss_74);
    fn_1_6990(lbl_1_bss_74);
    fn_1_8F58(lbl_1_bss_74);
}

void fn_1_330(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    float t;

    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        lbl_1_bss_6C = 0;
    }
    switch (lbl_1_bss_6C) {
        case 0:
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            MgSeqModeChangeOff();
        case 1:
            if (++lbl_1_bss_68 < 150) {
                break;
            }
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            lbl_1_bss_8 = 1;
        case 2:
            t = 0.016666666666666666 * (float)lbl_1_bss_68;
            t = sin(M_PI * (90.0 * t) / 180.0);
            lbl_1_bss_4 = 642.0 - 322.0 * t;
            lbl_1_bss_0 = 482.0 - 242.0 * t;
            if (++lbl_1_bss_68 <= 60) {
                break;
            }
            lbl_1_bss_6C++;
            lbl_1_bss_68 = 0;
            lbl_1_bss_4 = 320.0f;
            lbl_1_bss_0 = 240.0f;
        case 3:
            if (++lbl_1_bss_68 >= 30) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_620(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && lbl_1_bss_64 == -1) {
        lbl_1_bss_64 = HuAudBGMPlay(84);
    }
}

void fn_1_680(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo)) {
        fn_1_A600();
    }
}

void fn_1_6BC(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && frameNo > 1620) {
        lbl_1_bss_5C = 1;
    }
}

void fn_1_718(s16 mode, s16 frameNo)
{
    if (!fn_1_BD8(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_64 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_64, 100);
            lbl_1_bss_64 = -1;
        }
        lbl_1_bss_5C = 1;
    }
}

void fn_1_7AC(s16 mode, s16 frameNo)
{
    s32 i;
    s32 j;
    s32 k;
    s32 score;
    s32 cur;
    s32 max;
    s32 mgScore;
    s16 rank;
    s32 scores[4];
    s32 order[4];

    max = 0;
    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
    if (_CheckFlag(0x30002)) {
        for (i = 0; i < 4; i++) {
            mgScore = fn_1_A644(i);
            GwPlayer[i].mgScore = mgScore;
        }
        MgSeqModeSet(9);
        return;
    }
    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            score = fn_1_A644(i);
            if (score > max) {
                max = score;
            }
            scores[i] = score;
            order[i] = i;
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_2C[i] = -1;
            if (max == scores[i] && max != 0) {
                lbl_1_bss_2C[i] = lbl_1_bss_C[i];
            }
        }
        if (max == 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_4C[i] = 3;
            }
        } else {
            for (k = 0; k < 4; k++) {
                for (i = 0; i < 3; i++) {
                    for (j = i + 1; j < 4; j++) {
                        if (scores[i] < scores[j]) {
                            score = scores[i];
                            scores[i] = scores[j];
                            scores[j] = score;
                            score = order[i];
                            order[i] = order[j];
                            order[j] = score;
                        }
                    }
                }
            }
            k = 0;
            score = scores[0];
            for (i = 0; i < 4; i++) {
                cur = scores[i];
                if (cur != score) {
                    k++;
                }
                score = cur;
                lbl_1_bss_4C[order[i]] = k;
            }
        }
        for (i = 0; i < 4; i++) {
            rank = lbl_1_bss_4C[i];
            if (!_CheckFlag(0x1000F)) {
                GwPlayer[i].mgCoinBonus = rank;
            }
        }
    }
    if (lbl_1_bss_60 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_AD4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 winF;

    if (!fn_1_BD8(mode, frameNo) && frameNo == 0) {
        winF = FALSE;
        for (i = 0; i < 4; i++) {
            if (fn_1_A644(i)) {
                winF = TRUE;
            }
        }
        if (winF) {
            HuAudJinglePlay(67);
        } else {
            HuAudJinglePlay(69);
        }
    }
}

void fn_1_B78(s16 mode, s16 frameNo)
{
    if (fn_1_BD8(mode, frameNo)) {
        return;
    }
}

void fn_1_BB0(s16 mode, s16 frameNo)
{
    fn_1_6A84();
    fn_1_5020();
    fn_1_A2A8();
}

s32 fn_1_BD8(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_BE0(OM_CAMERA_VIEW *a, OM_CAMERA_VIEW *b, OM_CAMERA_VIEW *out, float t)
{
    fn_1_4ECC(&a->center, &b->center, t, &out->center);
    fn_1_4ECC(&a->rot, &b->rot, t, &out->rot);
    out->zoom = a->zoom + t * (b->zoom - a->zoom);
}

void fn_1_C78(OMOBJ *obj, s32 bit, u32 no)
{
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    OM_CAMERA_VIEW *view;
    OM_CAMERA_VIEW *target;
    float t;
    float vpX;
    float vpY;
    float vpW;
    float vpH;

    work = obj->data;
    cam = &work->cam[no];
    view = &cam->view;
    target = &cam->viewTarget;
    vpX = 0.0f;
    vpY = 0.0f;
    vpW = 640.0f;
    vpH = 480.0f;
    if (work->shadowInitF == 0) {
        work->shadowInitF++;
        fn_1_2590(work->bits, &work->shadowDir, &cam->target, work->shadowFov, 500.0f);
        Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
    }
    switch (cam->state) {
        case 0:
            if (fn_1_2C84(bit)) {
                break;
            }
            if (no != 0) {
                cam->state = -1;
                break;
            }
            cam->state++;
            cam->time = 0;
            *view = lbl_1_data_0;
        case 1:
            if (!lbl_1_bss_8) {
                break;
            }
            cam->state++;
            cam->time = 0;
        case 2:
            t = 0.016666666666666666 * (float)cam->time;
            t = sin(M_PI * (90.0 * t) / 180.0);
            fn_1_BE0(&lbl_1_data_0, target, view, t);
            if (++cam->time >= 60) {
                cam->state++;
                cam->time = 0;
                *view = *target;
            }
            break;
    }
    switch (bit) {
        case 1:
            vpX = 0.0f;
            vpY = 0.0f;
            vpW = lbl_1_bss_4 - 2.0;
            vpH = lbl_1_bss_0 - 2.0;
            break;
        case 2:
            vpX = (s32)(2.0 + lbl_1_bss_4);
            vpY = 0.0f;
            vpW = 640.0 - vpX;
            vpH = lbl_1_bss_0 - 2.0;
            break;
        case 4:
            vpX = 0.0f;
            vpY = (s32)(2.0 + lbl_1_bss_0);
            vpW = lbl_1_bss_4 - 2.0;
            vpH = 480.0 - vpY;
            break;
        case 8:
            vpX = (s32)(2.0 + lbl_1_bss_4);
            vpY = (s32)(2.0 + lbl_1_bss_0);
            vpW = 640.0 - vpX;
            vpH = 480.0 - vpY;
            break;
    }
    fn_1_281C(bit, vpX, vpY, vpW, vpH);
}

s32 fn_1_1210(s32 fileNo)
{
    return fileNo + DATA_m649;
}

u32 fn_1_1218(u32 playerNo)
{
    return lbl_1_data_A8[playerNo & 3];
}

s32 fn_1_1234(void)
{
    return lbl_1_bss_5C;
}

s32 fn_1_1244(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_1264(s32 playerNo)
{
    return lbl_1_bss_2C[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_127C(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_2C[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_1C[i]) {
            if (lbl_1_bss_2C[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_1338(u32 playerNo, u32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_1C[playerNo] = no;
    lbl_1_bss_C[playerNo] = charNo;
}

void fn_1_1368(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_3C[playerNo] = 1;
}

s32 fn_1_1388(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_3C[i] == 0) {
            return 0;
        }
    }
    return 1;
}

void fn_1_13D8(OMOBJMAN *objman)
{
    OMOBJ *obj;
    void *work;

    obj = omAddObjEx(objman, 22, 0, 0, -1, fn_1_149C);
    lbl_1_bss_308 = obj;
    lbl_1_bss_304 = lbl_1_bss_300 = lbl_1_bss_2FC = lbl_1_bss_2F8 = NULL;
    work = HuMemDirectMallocNum(HEAP_HEAP, 4, HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, 4);
    fn_1_4800();
}

void fn_1_1498(void) { }

void fn_1_149C(OMOBJ *obj) { }

void fn_1_14A0(OMOBJMAN *objman, HuVecF *pos, HuVecF *target, GXColor *color)
{
    M649_LIGHT *light;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 24, 0, 0, -1, fn_1_15A8);
    lbl_1_bss_304 = obj;
    light = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_LIGHT), HU_MEMNUM_OVL);
    obj->data = light;
    memset(light, 0, sizeof(M649_LIGHT));
    light->pos = *pos;
    light->target = *target;
    light->color = *color;
    light->lightId = -1;
    PSVECSubtract(&light->target, &light->pos, &light->dir);
    PSVECNormalize(&light->dir, &light->dir);
}

void fn_1_15A8(OMOBJ *obj)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    if (light->hook != NULL) {
        light->hook(obj);
    }
}

void fn_1_1600(void)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    light->lightId = Hu3DGLightCreateV(&light->pos, &light->dir, &light->color);
    Hu3DGLightInfinitytSet(light->lightId);
    Hu3DGLightStaticSet(light->lightId, 1);
    fn_1_2B14(&light->dir);
}

void fn_1_1664(s32 modelId, char *name)
{
    M649_LIGHT *light = lbl_1_bss_304->data;
    HU3D_LIGHT *gLight = Hu3DGlobalLight;

    Hu3DModelLightInfoSet(modelId, 1);
    if (name != NULL) {
        light->lightId = Hu3DModelLightIdGet(modelId, name);
    } else {
        light->lightId = 0;
    }
    if (light->lightId >= 0) {
        Hu3DGLightParamGet(light->lightId, &light->pos, &light->dir, &light->color);
        fn_1_2B14(&light->dir);
    }
}

void fn_1_1718(OMOBJ_FUNC hook)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    light->hook = hook;
}

void fn_1_1740(HuVecF *pos)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    light->pos = *pos;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

void fn_1_17A8(HuVecF *dir)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    light->dir = *dir;
    Hu3DGLightPosSetV(light->lightId, &light->pos, &light->dir);
}

HuVecF *fn_1_1810(void)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    return &light->dir;
}

void fn_1_1838(s32 r, s32 g, s32 b, s32 a)
{
    M649_LIGHT *light = lbl_1_bss_304->data;

    light->color.r = r;
    light->color.g = g;
    light->color.b = b;
    light->color.a = a;
    Hu3DGLightColorSet(light->lightId, r, g, b, a);
}

void fn_1_18BC(OMOBJMAN *objman, M649_FOG *fogTbl)
{
    s32 i;
    M649_FOGWORK *work;
    OMOBJ *obj;

    obj = omAddObjEx(objman, 26, 0, 0, -1, fn_1_19BC);
    lbl_1_bss_300 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_FOGWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_FOGWORK));
    work->fogTbl = fogTbl;
    work->time = 1.0f;
    for (i = 0; fogTbl->layer != -1; i++, fogTbl++) {
        if (i == 0) {
            Hu3DFogSet(fogTbl->start, fogTbl->end, fogTbl->color.r, fogTbl->color.g, fogTbl->color.b);
        }
        Hu3DLayerHookSet(fogTbl->layer, fn_1_1A14);
    }
}

void fn_1_19BC(OMOBJ *obj)
{
    M649_FOGWORK *work = lbl_1_bss_300->data;

    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_1A14(s16 layerNo)
{
    M649_FOGWORK *work;
    M649_FOG *fog;
    float end;
    float fov;
    float near;
    float far;

    work = lbl_1_bss_300->data;
    for (fog = work->fogTbl; fog->layer != -1; fog++) {
        if (fog->layer == layerNo) {
            Hu3DCameraPerspectiveGet(fog->camBit, &fov, &near, &far);
            end = fog->start + work->time * (fog->end - fog->start);
            GXSetFog(fog->type, fog->start, end, near, far, fog->color);
            break;
        }
    }
}

void fn_1_1B08(OMOBJ_FUNC hook)
{
    M649_FOGWORK *work;

    if (lbl_1_bss_300 != NULL) {
        work = lbl_1_bss_300->data;
        work->hook = hook;
    }
}

void fn_1_1B48(float time)
{
    M649_FOGWORK *work;

    if (lbl_1_bss_300 != NULL) {
        work = lbl_1_bss_300->data;
        work->time = time;
    }
}

void fn_1_1B88(OMOBJMAN *objman, u32 bits, float fov, float near, float far, float shadowDist, OM_CAMERA_VIEW *view)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    s32 i;
    u32 bit;
    s32 num;

    num = 0;
    obj = omAddObjEx(objman, 28, 0, 0, -1, fn_1_1EF4);
    lbl_1_bss_2FC = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_CAMWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_CAMWORK));
    work->bits = bits;
    work->shadowDist = shadowDist;
    work->shadowFov = 20.0f;
    work->shadowCol = lbl_1_data_C4;
    if (lbl_1_bss_304 == NULL) {
        work->shadowDir = lbl_1_data_B8;
    } else {
        work->shadowDir = *fn_1_1810();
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

void fn_1_1EF4(OMOBJ *obj)
{
    M649_CAMWORK *work;
    M649_CAMERA *cam;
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
                    fn_1_2590(work->bits, &work->shadowDir, &cam->target, work->shadowFov, work->shadowDist);
                    Hu3DShadowColSet(work->shadowCol.r, work->shadowCol.g, work->shadowCol.b);
                }
                shadowF = TRUE;
            }
            if (work->cam[i].motF) {
                fn_1_211C(obj, bit, i);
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
            Hu3DCameraScissorSet(bit, cam->scX, cam->scY, cam->scW, cam->scH);
        }
    }
}

void fn_1_211C(OMOBJ *obj, s32 bit, u32 no)
{
    M649_CAMWORK *work;
    M649_CAMERA *cam;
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

void fn_1_2590(u32 bits, HuVecF *dir, HuVecF *target, float fov, float dist)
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

s32 fn_1_273C(u32 bits)
{
    s32 i;

    for (i = 0; i < 16; i++, bits >>= 1) {
        if (bits & 1) {
            return i;
        }
    }
    return 0;
}

void fn_1_2780(M649_CAMHOOK hook)
{
    M649_CAMWORK *work = lbl_1_bss_2FC->data;

    work->hook = hook;
}

void fn_1_27A8(u32 bits, float aspect)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2FC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            cam = &work->cam[i];
            cam->aspect = aspect;
        }
    }
}

void fn_1_281C(s32 bit, float x, float y, float w, float h)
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
    fn_1_29E4(bit, x + ofsX, y + ofsY, w + sizeW, h + sizeH);
    fn_1_2A64(bit, x, y, w, h);
}

void fn_1_29E4(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2FC;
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

void fn_1_2A64(u32 bits, float x, float y, float w, float h)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2FC;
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

void fn_1_2AE4(float fov)
{
    OMOBJ *obj;
    M649_CAMWORK *work;

    obj = lbl_1_bss_2FC;
    work = obj->data;
    work->shadowFov = fov;
}

void fn_1_2B14(HuVecF *dir)
{
    OMOBJ *obj;
    M649_CAMWORK *work;

    obj = lbl_1_bss_2FC;
    if (obj != NULL) {
        work = obj->data;
        work->shadowDir = *dir;
    }
}

HuVecF *fn_1_2B64(void)
{
    OMOBJ *obj;
    M649_CAMWORK *work;

    obj = lbl_1_bss_2FC;
    work = obj->data;
    return &work->shadowDir;
}

void fn_1_2B94(u8 r, u8 g, u8 b)
{
    OMOBJ *obj;
    M649_CAMWORK *work;

    obj = lbl_1_bss_2FC;
    work = obj->data;
    work->shadowCol.r = r;
    work->shadowCol.g = g;
    work->shadowCol.b = b;
}

void fn_1_2BCC(u32 bits, void *data)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    s32 motId;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2FC;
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

s32 fn_1_2C84(u32 bits)
{
    OMOBJ *obj;
    M649_CAMWORK *work;
    s32 i;
    u32 bit;

    obj = lbl_1_bss_2FC;
    work = obj->data;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if ((bits & bit) && work->cam[i].motF) {
            return TRUE;
        }
    }
    return FALSE;
}

double fn_1_2D08(M649_FIT *fit, M649_SPHERE *sphere, s32 num, HuVecF *out)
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
    M649_SPHERE *p;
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

void fn_1_3250(OMOBJMAN *objman, M649_SNDPARAM *paramTbl)
{
    OMOBJ *obj;
    M649_SNDWORK *work;

    obj = omAddObjEx(objman, 30, 0, 0, -1, fn_1_32EC);
    lbl_1_bss_2F8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_SNDWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_SNDWORK));
    work->paramTbl = paramTbl;
    fn_1_3354(obj);
}

void fn_1_32EC(OMOBJ *obj)
{
    M649_SNDWORK *work = lbl_1_bss_2F8->data;

    fn_1_33AC(obj);
    if (work->hook != NULL) {
        work->hook(obj);
    }
}

void fn_1_3354(OMOBJ *obj)
{
    M649_SNDWORK *work;
    M649_SND *snd;
    s32 i;

    work = lbl_1_bss_2F8->data;
    snd = work->snd;
    for (i = 0; i < 64; i++, snd++) {
        snd->seId = -1;
    }
}

void fn_1_33AC(OMOBJ *obj)
{
    M649_SNDWORK *work;
    M649_SND *snd;
    s32 i;

    work = lbl_1_bss_2F8->data;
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
            HuAudFXPanning(snd->seId, fn_1_3630(snd->bits, snd->pos));
        }
        if (snd->volF) {
            HuAudFXVolSet(snd->seId, fn_1_3850(snd->bits, snd->pos));
        }
    }
}

void fn_1_347C(OMOBJ_FUNC hook)
{
    M649_SNDWORK *work;

    if (lbl_1_bss_2F8 != NULL) {
        work = lbl_1_bss_2F8->data;
        work->hook = hook;
    }
}

s32 fn_1_34BC(float x)
{
    return fn_1_34E8(1, x);
}

s32 fn_1_34E8(u32 bits, float x)
{
    M649_SNDWORK *work;
    M649_SNDPARAM *param;
    s32 pan;

    pan = 64;
    if (lbl_1_bss_2F8 != NULL) {
        work = lbl_1_bss_2F8->data;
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

s32 fn_1_3604(HuVecF *pos)
{
    return fn_1_3630(1, pos);
}

s32 fn_1_3630(u32 bits, HuVecF *pos)
{
    M649_CAMWORK *work;
    M649_CAMERA *cam;
    float x;
    HuVecF pos2D;

    work = lbl_1_bss_2FC->data;
    cam = &work->cam[fn_1_273C(bits)];
    Hu3D3Dto2D(pos, bits, &pos2D);
    x = pos2D.x / 576.0f;
    x = 0.9f * cam->vpX + x * (0.9f * cam->vpW);
    return fn_1_34E8(bits, x);
}

s32 fn_1_3824(HuVecF *pos)
{
    return fn_1_3850(1, pos);
}

s32 fn_1_3850(u32 bits, HuVecF *pos)
{
    M649_SNDWORK *work;
    M649_CAMWORK *camWork;
    M649_CAMERA *cam;
    M649_SNDPARAM *param;
    float z;
    float t;
    s32 vol;
    Mtx mtx;
    HuVecF viewPos;

    vol = 127;
    if (lbl_1_bss_2F8 != NULL) {
        work = lbl_1_bss_2F8->data;
        camWork = lbl_1_bss_2FC->data;
        cam = &camWork->cam[fn_1_273C(bits)];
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

s32 fn_1_3AB4(s32 seNo, HuVecF *pos)
{
    return fn_1_3AE8(1, seNo, pos);
}

s32 fn_1_3AE8(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    s32 pan;
    s32 vol;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayVolPan(seNo, fn_1_3850(bit, pos), fn_1_3630(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_3F88(s32 seNo, HuVecF *pos)
{
    return fn_1_3FBC(1, seNo, pos);
}

s32 fn_1_3FBC(u32 bits, s32 seNo, HuVecF *pos)
{
    s32 seId;
    s32 i;
    u32 bit;
    s32 pan;

    seId = -1;
    for (i = 0, bit = 1; i < 16; i++, bit <<= 1) {
        if (bits & bit) {
            seId = HuAudFXPlayPan(seNo, fn_1_3630(bit, pos));
        }
    }
    return seId;
}

s32 fn_1_41FC(s32 seNo, HuVecF *pos, s32 panF, s32 volF)
{
    return fn_1_4240(1, seNo, pos, panF, volF);
}

s32 fn_1_4240(u32 bits, s32 seNo, HuVecF *pos, s32 panF, s32 volF)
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
                pan = fn_1_3630(bit, pos);
            } else {
                pan = 64;
            }
            if (volF) {
                vol = fn_1_3850(bit, pos);
            } else {
                vol = 127;
            }
            seId = HuAudFXPlayVolPan(seNo, vol, pan);
            fn_1_4788(bit, seNo, seId, pos, panF, volF);
        }
    }
    return seId;
}

void fn_1_473C(s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    fn_1_4788(1, seNo, seId, pos, panF, volF);
}

void fn_1_4788(u32 bits, s32 seNo, s32 seId, HuVecF *pos, s32 panF, s32 volF)
{
    M649_SNDWORK *work;
    M649_SND *snd;
    s32 i;

    work = lbl_1_bss_2F8->data;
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

void fn_1_4800(void)
{
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_1_bss_1B8[i] = -1;
        lbl_1_bss_78[i] = -1;
    }
}

s32 fn_1_4858(s32 dataNum)
{
    s32 i;
    s32 cur;

    if (dataNum != -1) {
        for (i = 0; i < 80; i++) {
            cur = lbl_1_bss_1B8[i];
            if (dataNum == cur) {
                return i;
            }
            if (cur == -1) {
                lbl_1_bss_1B8[i] = dataNum;
                return i;
            }
        }
    }
    return -1;
}

s32 fn_1_48DC(s32 dataNum)
{
    s32 idx;
    s32 modelId;

    idx = fn_1_4858(dataNum);
    if (idx >= 0) {
        modelId = lbl_1_bss_78[idx];
        if (modelId == -1) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_78[idx] = modelId;
            return modelId;
        }
        return Hu3DModelLink(modelId);
    }
    return -1;
}

s32 fn_1_49E4(s32 modelId, s32 dataNum)
{
    s32 idx;
    s32 motId;

    idx = fn_1_4858(dataNum);
    if (idx >= 0) {
        motId = lbl_1_bss_78[idx];
        if (motId == -1) {
            motId = Hu3DJointMotion(modelId, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_78[idx] = motId;
            return motId;
        }
        return motId;
    }
    return -1;
}

float fn_1_4AF4(float start, float end, float t)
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

float fn_1_4C10(float start, float end)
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

float fn_1_4CC4(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return 180.0 * (atan2(dx, dz) / M_PI);
}

float fn_1_4D60(HuVecF *a, HuVecF *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dz * dz);
}

void fn_1_4ECC(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

/* Retail: fn_1_4F24 on is another source file, so file 1's fn_1_1338 stays a call
   (scoring stand-in until the unit is split). */
#pragma push
#pragma dont_inline on
void fn_1_4F24(OMOBJMAN *objman)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_334 = omAddObjEx(objman, 14, 0, 0, -1, fn_1_5094);
    fn_1_5044(lbl_1_bss_334);
    omMakeGroupEx(objman, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_324[i] = omAddObjEx(objman, 10, 2, 6, 0, fn_1_51FC);
        obj->work[0] = i;
        obj->work[1] = i;
        obj->work[2] = i;
        fn_1_1338(i, i, GwPlayerConf[i].charNo);
    }
}

#pragma pop
void fn_1_5020(void)
{
    CharModelKill(-1);
}

void fn_1_5044(OMOBJ *obj)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_314[i] = NULL;
    }
    lbl_1_bss_310 = 0;
}

void fn_1_5094(OMOBJ *obj)
{
    M649_PLAYER *player;
    s32 i;

    if (lbl_1_bss_310 == 0) {
        lbl_1_bss_310 = 1;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_314[i];
        if (player != NULL) {
            fn_1_512C(player);
            player->time++;
        }
    }
}

void fn_1_512C(M649_PLAYER *player) { }

void fn_1_5130(M649_PLAYER *player)
{
    M649_PLAYERPARAM *param = &player->param;
    s32 i;
    s32 no;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_314[i] == NULL) {
            lbl_1_bss_314[i] = player;
            no = player->unk8;
            player->pos = lbl_1_data_128[no];
            player->vel.x = player->vel.y = player->vel.z = 0.0f;
            player->rotY = lbl_1_data_158[no];
            break;
        }
    }
}

void fn_1_51FC(OMOBJ *obj)
{
    M649_PLAYER *work;
    M649_PLAYER *player;
    s32 playerNo;
    s32 charNo;
    s32 no;
    s32 unk8;
    s32 modelId;
    char *hookName;
    s32 i;
    s32 motId;
    M649_PLAYERPARAM *param;

    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_PLAYER), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_PLAYER));
    obj->stat |= 0x100;
    player = work;
    playerNo = obj->work[0];
    work->playerNo = playerNo;
    charNo = GwPlayerConf[playerNo].charNo;
    work->charNo = charNo;
    no = obj->work[1];
    player->no = no;
    unk8 = obj->work[2];
    player->unk4 = player->unk8 = unk8;
    player->unkC = 1;
    player->type = GwPlayerConf[playerNo].type;
    player->comDif = GwPlayerConf[playerNo].comDif & 3;
    player->unk78 = 0;
    modelId = CharModelCreate(charNo, 8);
    obj->mdlId[0] = modelId;
    Hu3DModelCameraSet(modelId, fn_1_1218(no));
    Hu3DModelLayerSet(modelId, 4);
    Hu3DModelShadowSet(modelId);
    CharEffectLayerSet(4);
    player->itemMdlId = fn_1_48DC(fn_1_1210(lbl_1_data_1B4[playerNo]));
    Hu3DModelCameraSet(player->itemMdlId, fn_1_1218(no));
    Hu3DModelLayerSet(player->itemMdlId, 4);
    Hu3DModelShadowSet(player->itemMdlId);
    hookName = CharModelItemHookGet(charNo, 8, 0);
    Hu3DModelHookSet(modelId, hookName, player->itemMdlId);
    for (i = 0; i < 6; i++) {
        motId = CharMotionCreate(charNo, lbl_1_data_C8[i]);
        obj->mtnId[i] = motId;
    }
    CharMotionDataClose(charNo);
    player->motNo = -1;
    fn_1_6068(obj, 2);
    param = &player->param;
    *param = lbl_1_data_174;
    param->height = CharModelHeightGet(charNo);
    fn_1_5130(player);
    work->unkEC = 0;
    work->unkF8 = 1;
    obj->objFunc = fn_1_5564;
}

/* @@PART2@@ */
/* @@END@@ */
