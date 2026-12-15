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
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/mgscore.h"
#include "game/pad.h"
#include "game/sprite.h"

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

/* Part 2's types, data and statics (move into HEAD/m649.h at the merge) */

/* The common head of a player's and an object's work (size 0xE4) */
typedef struct M649Obj_s {
    u32 camNo; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 unk8; /* 0x08 */
    s32 padF; /* 0x0C: reads its pad */
    HuVecF pos; /* 0x10 */
    HuVecF vel; /* 0x1C */
    HuVecF rot; /* 0x28 */
    u32 btnDown; /* 0x34 */
    u32 btn; /* 0x38 */
    float stkAngle; /* 0x3C */
    float stkMag; /* 0x40 */
    s32 motNo; /* 0x44 */
    s32 motTime; /* 0x48 */
    s32 nextMotNo; /* 0x4C */
    float nextMotSpeed; /* 0x50 */
    s32 mode; /* 0x54 */
    s32 time; /* 0x58 */
    u8 unk5C[0x10]; /* 0x5C */
    s32 unk6C; /* 0x6C */
    s32 comF; /* 0x70 */
    s32 comDif; /* 0x74 */
    s32 comMode; /* 0x78 */
    s32 comTime; /* 0x7C */
    float comAngle; /* 0x80 */
    s32 shiftF; /* 0x84 */
    s32 unk88; /* 0x88 */
    u8 unk8C[0xC]; /* 0x8C */
    s32 actTime; /* 0x98 */
    s32 itemMdlId; /* 0x9C */
    s32 side; /* 0xA0 */
    s32 motTbl[16]; /* 0xA4: M649_PLAYERPARAM, motion numbers at 3, 4, 8, 13, 14, 15 */
} M649_OBJ;

/* A COM parameter set (lbl_1_data_1C4) (size 0x14) */
typedef struct M649ComParam_s {
    float waitMin; /* 0x00 */
    float waitMin2; /* 0x04 */
    float waitRange; /* 0x08 */
    float rate; /* 0x0C */
    s32 lead; /* 0x10 */
} M649_COMPARAM;

/* A model motion of an object definition (size 0xC) */
typedef struct M649MotDef_s {
    s32 dataNum; /* 0x00: -1 none, -2 ends */
    float shift; /* 0x04 */
    u32 attr; /* 0x08 */
} M649_MOTDEF;

/* An object definition (lbl_1_data_248), the table ends with num -1 (size 0x2C) */
typedef struct M649ObjDef_s {
    s32 num; /* 0x00 */
    s32 loadF; /* 0x04 */
    s32 type; /* 0x08 */
    s16 index; /* 0x0C */
    s16 layer; /* 0x0E */
    u32 attr; /* 0x10 */
    s32 shadow; /* 0x14 */
    s32 dataNum; /* 0x18 */
    M649_MOTDEF *mot; /* 0x1C */
    HuVecF *pos; /* 0x20 */
    float rotY; /* 0x24 */
    OMOBJ_FUNC func; /* 0x28 */
} M649_OBJDEF;

/* One target on a lane (size 0x10) */
typedef struct M649LaneEntry_s {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    s16 active; /* 0x0C */
    s16 hit; /* 0x0E */
} M649_LANEENTRY;

/* A lane of targets (fn_1_7300) (size 0x424) */
typedef struct M649Lane_s {
    s32 type; /* 0x00 */
    s32 timer; /* 0x04 */
    float pos; /* 0x08 */
    float speed; /* 0x0C */
    float targetSpeed; /* 0x10 */
    s32 animNo; /* 0x14 */
    s32 laneNo; /* 0x18 */
    s32 charNo; /* 0x1C */
    s32 count; /* 0x20 */
    M649_LANEENTRY entry[64]; /* 0x24 */
} M649_LANE;

/* A shadow drawn under a model (fn_1_910C) (size 0x14) */
typedef struct M649Shadow_s {
    s32 dispF; /* 0x00 */
    u32 camNo; /* 0x04 */
    float radius; /* 0x08 */
    HuVecF *pos; /* 0x0C */
    HuVecF *ofs; /* 0x10 */
} M649_SHADOW;

/* A path node list (lbl_1_data_4C4), the table ends with time -1 (size 0x20) */
typedef struct M649Path_s {
    s32 time; /* 0x00 */
    s32 node[7]; /* 0x04: lbl_1_data_47C indices, ends with -1 */
} M649_PATH;

/* An object's work (fn_1_6A9C) (size 0x1D8) */
typedef struct M649Work_s {
    M649_OBJ obj; /* 0x00 */
    M649_OBJDEF *def; /* 0xE4 */
    s32 index; /* 0xE8 */
    s32 motCnt; /* 0xEC */
    HuVecF startPos; /* 0xF0 */
    s32 mode; /* 0xFC */
    s32 time; /* 0x100 */
    u8 unk104[0xB0]; /* 0x104 */
    union {
        M649_LANE *lane;
        s32 *node;
        float *speed;
    }; /* 0x1B4 */
    s32 seNo[2]; /* 0x1B8 */
    s32 itemMdlId; /* 0x1C0 */
    M649_SHADOW shadow; /* 0x1C4 */
} M649_WORK;

/* The object group's work (fn_1_6990) (size 0xC) */
typedef struct M649ObjMan_s {
    s32 unk0; /* 0x00 */
    s32 unk4; /* 0x04 */
    s32 side; /* 0x08 */
} M649_OBJMAN;

/* A hit effect (fn_1_99FC) (size 0x38) */
typedef struct M649Effect_s {
    s32 dispF; /* 0x00 */
    s32 score; /* 0x04 */
    s32 mode; /* 0x08 */
    s32 timer; /* 0x0C */
    s32 unk10; /* 0x10 */
    float scale; /* 0x14 */
    float *speed; /* 0x18 */
    HuVecF pos; /* 0x1C */
    HuVecF drawPos; /* 0x28 */
    GXColor color; /* 0x34 */
} M649_EFFECT;

/* A player's score display (size 0x14) */
typedef struct M649ScoreEntry_s {
    s32 value; /* 0x00 */
    float x; /* 0x04 */
    float y; /* 0x08 */
    s16 boxId; /* 0x0C */
    MGSCORE *score; /* 0x10 */
} M649_SCOREENTRY;

/* The score object's work (fn_1_A220) (size 0x54) */
typedef struct M649ScoreWork_s {
    s32 mode; /* 0x00 */
    M649_SCOREENTRY entry[4]; /* 0x04 */
} M649_SCOREWORK;

s32 fn_1_56A4(M649_OBJ *work);
void fn_1_6858(M649_OBJ *work);
void fn_1_5FD8(M649_OBJ *work);
void fn_1_6000(OMOBJ *obj);
void fn_1_5E04(OMOBJ *obj);
void fn_1_5F7C(OMOBJ *obj);
s32 fn_1_57AC(M649_OBJ *work);
s32 fn_1_5B04(M649_OBJ *work);
s32 fn_1_5CEC(M649_OBJ *work);
void fn_1_5FF4(M649_OBJ *work, s32 motNo, float speed);
BOOL fn_1_6244(OMOBJ *obj);
void fn_1_6310(M649_OBJ *work);
void fn_1_64B4(M649_OBJ *work);
void fn_1_688C(M649_OBJ *work, s32 modelId);
void fn_1_68E4(s32 playerNo);
s32 fn_1_6958(s32 playerNo);
void fn_1_6A88(OMOBJ *obj);
void fn_1_6A98(OMOBJ *obj);
void fn_1_6A9C(OMOBJMAN *objman, M649_OBJDEF *def);
void fn_1_6D5C(OMOBJ *obj);
void fn_1_7120(OMOBJ *obj);
void fn_1_71DC(OMOBJ *obj);
void fn_1_7288(OMOBJ *obj);
void fn_1_728C(OMOBJ *obj);
void fn_1_72FC(OMOBJ *obj);
void fn_1_7300(OMOBJ *obj);
void fn_1_76DC(OMOBJ *obj);
void fn_1_78D0(void);
void fn_1_7C94(OMOBJ *obj);
void fn_1_7CA4(OMOBJ *obj);
void fn_1_7DD8(OMOBJ *obj);
void fn_1_7DE8(OMOBJ *obj);
void fn_1_7FD4(OMOBJ *obj);
void fn_1_80B0(OMOBJ *obj);
void fn_1_80B4(OMOBJ *obj);
void fn_1_8154(OMOBJ *obj);
void fn_1_8278(OMOBJ *obj);
void fn_1_83BC(OMOBJ *obj);
void fn_1_88FC(u32 playerNo, s32 side);
void fn_1_8C2C(s32 hitF, s32 playerNo, HuVecF *pos, float *speed);
s32 fn_1_8D20(u32 playerNo, s32 side, s32 time);
void fn_1_9014(OMOBJ *obj);
void fn_1_9024(OMOBJ *obj);
void fn_1_904C(OMOBJ *obj);
void fn_1_910C(HU3D_MODEL *model, Mtx *mtx);
void fn_1_941C(OMOBJ *obj);
void fn_1_9500(HU3D_MODEL *model, Mtx *mtx);
void fn_1_9934(OMOBJ *obj);
void fn_1_99FC(OMOBJ *obj);
void fn_1_9C14(HU3D_MODEL *model, Mtx *mtx);
void fn_1_A018(M649_SHADOW *shadow);
void fn_1_A0BC(M649_LANE *lane);
void fn_1_A168(s32 playerNo, HuVecF *pos, float *speed, s32 score);
void fn_1_A2AC(OMOBJ *obj);
void fn_1_A2E8(OMOBJ *obj);
void fn_1_A310(OMOBJ *obj);
void fn_1_A434(OMOBJ *obj);
void fn_1_A528(M649_SCOREENTRY *entry);
void fn_1_A5A4(s32 playerNo, s32 value);

M649_COMPARAM lbl_1_data_1C4[4] = {
    { 60.0f, 60.0f, 36.0f, 0.95f, 7 },
    { 36.0f, 42.0f, 24.0f, 0.8f, 12 },
    { 24.0f, 18.0f, 12.0f, 0.6f, 19 },
    { 18.0f, 12.0f, 6.0f, 0.5f, 23 },
};
s32 lbl_1_data_214[4] = { 0, 0, 0, 0 };
M649_MOTDEF lbl_1_data_224[3] = {
    { -1, 0.2f, 0x40000001 },
    { 2, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
M649_OBJDEF lbl_1_data_248[12] = {
    { 1, 0, 0, 0, 2, 0x40000001, 0, 4, NULL, NULL, 0.0f, fn_1_728C },
    { 1, 0, 0, 1, 1, 0x40000001, 2, 5, NULL, NULL, 0.0f, fn_1_7288 },
    { 16, 0, 1, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_7300 },
    { 1, 0, 2, 0, 2, 0x40000001, 0, 6, NULL, NULL, 0.0f, fn_1_7C94 },
    { 1, 0, 2, 1, 2, 0x40000001, 0, 7, NULL, NULL, 0.0f, fn_1_7C94 },
    { 2, 0, 3, 0, 2, 0, 0, -1, NULL, NULL, 0.0f, fn_1_7DD8 },
    { 12, 1, 4, 0, 2, 0x40000001, 0, 8, NULL, NULL, 0.0f, fn_1_7FD4 },
    { 12, 1, 5, 0, 2, 0x40000001, 0, 9, NULL, NULL, 0.0f, fn_1_7FD4 },
    { 8, 1, 6, 0, 5, 0, 0, 15, NULL, NULL, 0.0f, fn_1_80B4 },
    { 8, 1, 7, 0, 5, 0, 0, 16, NULL, NULL, 0.0f, fn_1_80B4 },
    { 4, 0, 8, 0, 4, 0, 0, 1, lbl_1_data_224, NULL, 0.0f, fn_1_8278 },
    { -1 },
};
char lbl_1_data_458[] = "inf_light1";
HuVecF lbl_1_data_464 = { 5.0f, 3.0f, -5.0f };
char lbl_1_data_470[] = "itemhook_L";
HuVecF lbl_1_data_47C[6] = {
    { -500.0f, 0.0f, -200.0f },
    { -300.0f, 0.0f, -200.0f },
    { -300.0f, 0.0f, 400.0f },
    { 500.0f, 0.0f, 50.0f },
    { 320.0f, 0.0f, 50.0f },
    { 320.0f, 0.0f, -500.0f },
};
M649_PATH lbl_1_data_4C4[3] = {
    { 180, { 0, 1, 2, -1 } },
    { 630, { 3, 4, 5, -1 } },
    { -1 },
};
s32 lbl_1_data_524[5] = { 0, 210, 480, 690, 0 };
s32 lbl_1_data_538[2] = { 3, 3 };
GXColor lbl_1_data_540[8] = {
    { 0xFF, 0x00, 0x00, 0xC8 },
    { 0xFF, 0x80, 0x00, 0xC8 },
    { 0xFF, 0xFF, 0x00, 0xC8 },
    { 0x00, 0xFF, 0x00, 0xC8 },
    { 0x00, 0x80, 0xFF, 0xC8 },
    { 0x00, 0x00, 0xFF, 0xC8 },
    { 0x80, 0x00, 0xFF, 0xC8 },
    { 0x00, 0x00, 0x00, 0x00 },
};
HuVecF lbl_1_data_560[4] = {
    { 151.0f, 214.0f, 0.0f },
    { 425.0f, 214.0f, 0.0f },
    { 151.0f, 416.0f, 0.0f },
    { 425.0f, 416.0f, 0.0f },
};

OMOBJ *lbl_1_bss_338[12];
OMOBJ *lbl_1_bss_368[12];
s32 lbl_1_bss_398;
OMOBJ *lbl_1_bss_39C[128];
OMOBJ *lbl_1_bss_59C;
OMOBJ *lbl_1_bss_5A0;
OMOBJMAN *lbl_1_bss_5A4;
OMOBJ *lbl_1_bss_5A8;

void fn_1_5564(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;

    fn_1_6858(work);
    fn_1_5FD8(work);
    switch (player->unkEC) {
        case 0:
            if (fn_1_56A4(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 1:
            if (fn_1_57AC(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 2:
            if (fn_1_5B04(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
        case 3:
            if (fn_1_5CEC(work)) {
                player->unkEC++;
                work->mode = 0;
            }
            break;
    }
    fn_1_6000(obj);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_5E04(obj);
    fn_1_5F7C(obj);
}

s32 fn_1_56A4(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (work->camNo != 0) {
                work->mode = 2;
                work->time = 0;
                fn_1_88FC(work->camNo, 1);
                break;
            }
            work->mode++;
            work->time = 0;
        case 1:
            if (++work->time < 90) {
                break;
            }
            work->mode++;
            work->time = 0;
            work->btnDown |= 0x100;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    fn_1_6310(work);
    return ret;
}

/* Retail returns no value once the result phase ends (cases 3 and on): r3 is left over. */
s32 fn_1_57AC(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
        case 1:
            if (MgSeqModeGet() == 6) {
                work->mode++;
                work->time = 0;
                break;
            }
            if (work->comF) {
                fn_1_64B4(work);
                break;
            }
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                s32 padNo = GwPlayerConf[player->playerNo].padNo;
                float stkX = HuPadStkXf[padNo];
                float stkY = -HuPadStkYf[padNo];

                work->btn = HuPadBtn[padNo];
                work->btnDown = HuPadBtnDown[padNo];
                work->stkAngle = 180.0 * (atan2(stkX, stkY) / M_PI);
                work->stkMag = sqrtf(stkX * stkX + stkY * stkY);
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                break;
            }
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                char *hook = CharModelItemHookGet(player->charNo, 8, 0);
                CharModelHookDustCreate(player->charNo, hook);
            }
            work->mode++;
            work->time = 0;
            work->actTime = 6000;
        case 3:
            if (++work->time < 10) {
                return;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
            return;
    }
    fn_1_6310(work);
    return ret;
}

s32 fn_1_5B04(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = 0;
            work->shiftF = 0;
            fn_1_5FF4(work, motTbl[3], 1.0f);
        case 1:
            if (++work->time < 60) {
                break;
            }
            work->mode++;
            work->time = 0;
        case 2:
            work->rot.y = fn_1_4AF4(work->rot.y, 0.0f, 0.1f);
            if (fabs(fn_1_4C10(work->rot.y, 0.0f)) > 3.0) {
                fn_1_5FF4(work, motTbl[4], 1.0f);
                break;
            }
            fn_1_5FF4(work, motTbl[3], 1.0f);
            if (MgSeqModeGet() != 8) {
                break;
            }
            work->mode++;
            work->time = 0;
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                fn_1_1368(player->playerNo);
            }
            if (!fn_1_1388()) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

s32 fn_1_5CEC(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    s32 ret = FALSE;

    switch (work->mode) {
        case 0:
            if (work->padF) {
                M649_PLAYER *player = (M649_PLAYER *)work;
                player->unkF8 = 0;
                CharModelVoiceVolSet(player->charNo, 127);
            }
            if (fn_1_127C(work->camNo) > 0) {
                fn_1_5FF4(work, motTbl[14], 1.0f);
            } else {
                fn_1_5FF4(work, motTbl[15], 1.0f);
            }
            work->mode++;
            work->time = 0;
            break;
        case 1:
            if (++work->time < 90) {
                break;
            }
            work->mode++;
            work->time = 0;
        default:
            ret = TRUE;
    }
    return ret;
}

void fn_1_5E04(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    u32 camBit = fn_1_1218(work->camNo);

    player->unkF4++;
    if (work->shiftF) {
        if (fn_1_6244(obj)) {
            work->shiftF = 0;
            work->unk88 = 0;
        }
    } else {
        work->unk88 = 0;
    }
    CharModelVoicePanSet(player->charNo, fn_1_3630(camBit, &work->pos));
    if (player->unkF8) {
        CharModelVoiceVolSet(player->charNo, fn_1_3850(camBit, &work->pos));
    }
}

void fn_1_5EE0(OMOBJ *obj, s32 seNo)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    u32 camBit = fn_1_1218(work->camNo);
    s32 seId = CharFXPlayVolPan(player->charNo, seNo, fn_1_3850(camBit, &work->pos), fn_1_3630(camBit, &work->pos));

    fn_1_4788(camBit, seNo, seId, &work->pos, 1, 1);
}

void fn_1_5F7C(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    s32 modelId = obj->mdlId[0];

    fn_1_688C(work, modelId);
}

void fn_1_5FD8(M649_OBJ *work)
{
    work->nextMotNo = -1;
    work->nextMotSpeed = 1.0f;
}

void fn_1_5FF4(M649_OBJ *work, s32 motNo, float speed)
{
    work->nextMotNo = motNo;
    work->nextMotSpeed = speed;
}

void fn_1_6000(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;

    if (work->nextMotNo != -1) {
        fn_1_6068(obj, work->nextMotNo);
        Hu3DMotionSpeedSet(obj->mdlId[0], work->nextMotSpeed);
    }
}

void fn_1_6068(OMOBJ *obj, s32 motNo)
{
    M649_PLAYER *player = obj->data;
    M649_OBJ *work = (M649_OBJ *)player;
    u32 attr = 0;
    u32 motAttr;
    s32 modelId = obj->mdlId[0];
    float shift;
    s32 motId;
    s32 ovlNo;

    if (work->motNo != motNo && motNo < 6) {
        if (work->motNo < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_E0[motNo].unk4;
        }
        work->motNo = motNo;
        work->motTime = 0;
        motId = obj->mtnId[lbl_1_data_E0[motNo].no];
        motAttr = lbl_1_data_E0[motNo].unk8;
        Hu3DModelAttrReset(modelId, 0x40000A05);
        ovlNo = lbl_1_data_E0[motNo].unk2;
        if (ovlNo >= 0) {
            CharMotionShiftSet(player->charNo, motId, 0.0f, shift, motAttr);
            Hu3DMotionOverlaySet(modelId, obj->mtnId[ovlNo]);
            if (motAttr & 0x40000001) {
                attr |= 0x40000200;
            }
            if (motAttr & 0x40000004) {
                attr |= 0x40000800;
            }
            Hu3DModelAttrSet(modelId, attr);
        } else {
            Hu3DMotionOverlayReset(modelId);
            CharMotionShiftSet(player->charNo, motId, 0.0f, shift, motAttr);
        }
        CharMotionSpeedSet(player->charNo, 1.0f);
    }
}

BOOL fn_1_6244(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;

    if (CharMotionEndCheck(player->charNo) && CharMotionShiftIDGet(player->charNo) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_62B0(OMOBJ *obj)
{
    M649_PLAYER *player = obj->data;
    BOOL ret = FALSE;

    if (CharMotionShiftIDGet(player->charNo) < 0) {
        ret = TRUE;
    }
    return ret;
}

void fn_1_6310(M649_OBJ *work)
{
    s32 *motTbl = work->motTbl;
    float target;

    if (work->actTime == 0) {
        if (!work->shiftF) {
            fn_1_5FF4(work, motTbl[8], 1.0f);
        }
        if (work->motNo != motTbl[13]) {
            work->rot.y = fn_1_4AF4(work->rot.y, 0.0f, 0.3f);
        }
        if (work->btnDown & 0x300) {
            if (work->btnDown & 0x100) {
                work->side = 1;
            } else {
                work->side = 0;
            }
            work->motNo = motTbl[8];
            fn_1_5FF4(work, motTbl[13], 1.0f);
            work->shiftF = 1;
            work->actTime = 24;
        }
    } else {
        if (work->actTime == 6) {
            fn_1_88FC(work->camNo, work->side);
            fn_1_68E4(work->camNo);
        }
        target = (work->side == 0) ? 270.0 : 90.0;
        work->rot.y = fn_1_4AF4(work->rot.y, target, 0.3f);
        work->actTime--;
    }
}

void fn_1_64B4(M649_OBJ *work)
{
    M649_COMPARAM *param = &lbl_1_data_1C4[work->comDif];
    s32 limit = -24;
    s32 timeL;
    s32 timeR;
    s32 side;
    float rate;
    s32 lead;
    s32 score;
    float mul;

    switch (work->comMode) {
        case 0:
            work->comMode++;
            work->comTime = (u32)(param->waitMin + param->waitRange * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
        case 1:
            if (--work->comTime > 0) {
                break;
            }
            timeL = fn_1_8D20(work->camNo, 0, abs(limit));
            timeL -= 18;
            timeR = fn_1_8D20(work->camNo, 1, abs(limit));
            timeR -= 18;
            if (timeL <= limit && timeR <= limit) {
                break;
            }
            side = (timeL < timeR) ? 0 : 1;
            if (timeL <= limit) {
                side = 1;
            }
            if (timeR <= limit) {
                side = 0;
            }
            if (side == 0) {
                work->comTime = timeL;
                work->comAngle = 270.0f;
            } else {
                work->comTime = timeR;
                work->comAngle = 90.0f;
            }
            rate = fn_1_1244() / 1800.0f;
            lead = (s32)((float)param->lead * (1.0 - rate)) + 1;
            score = fn_1_A644(work->camNo);
            mul = param->rate;
            if (score < lead - 1) {
                mul *= 0.5;
            }
            if (score > lead + 1) {
                mul *= 2.5;
            }
            work->comTime += (s32)(20.0 * (mul * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000))));
            work->comMode++;
        case 2:
            if (--work->comTime > 0) {
                break;
            }
            if (work->comAngle < 180.0f) {
                work->btnDown = 0x100;
            } else {
                work->btnDown = 0x200;
            }
            work->comMode--;
            work->comTime = (u32)(param->waitMin2 + param->waitRange * ((1.0 / 65536.0) * (float)(s32)(u16)frand()));
    }
}

void fn_1_6858(M649_OBJ *work)
{
    work->btnDown = 0;
    work->btn = 0;
    work->stkAngle = 0.0f;
    work->stkMag = 0.0f;
}

void fn_1_688C(M649_OBJ *work, s32 modelId)
{
    Hu3DModelPosSetV(modelId, &work->pos);
    Hu3DModelRotSetV(modelId, &work->rot);
    work->motTime++;
}

void fn_1_68E4(s32 playerNo)
{
    if (MgSeqModeGet() == 2) {
        for (playerNo = 0; playerNo < 4; playerNo++) {
            omVibrate(playerNo, 10, 20, 0);
        }
    } else {
        omVibrate(playerNo, 10, 20, 0);
    }
}

s32 fn_1_6958(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_324[playerNo];
    M649_PLAYER *player = obj->data;

    return player->charNo;
}

void fn_1_6990(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M649_OBJMAN *work;
    M649_OBJDEF *def;
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
        *list = NULL;
    }
    obj = omAddObjEx(objman, 12, 0, 0, -1, fn_1_6A88);
    lbl_1_bss_59C = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_OBJMAN), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_OBJMAN));
    work->side = frand() & 1;
    for (def = lbl_1_data_248; def->num != -1; def++) {
        fn_1_6A9C(objman, def);
    }
}

void fn_1_6A84(void)
{
}

void fn_1_6A88(OMOBJ *obj)
{
    obj->objFunc = fn_1_6A98;
}

void fn_1_6A98(OMOBJ *obj)
{
}

void fn_1_6A9C(OMOBJMAN *objman, M649_OBJDEF *def)
{
    s32 i;
    OMOBJ *obj;
    M649_WORK *work;
    M649_OBJ *base;
    s32 j;
    s32 modelId;
    M649_MOTDEF *mot;
    s32 dataNum;

    for (i = 0; i < def->num; i++) {
        obj = omAddObjEx(objman, 12, 1, 2, 0, def->func);
        fn_1_6D5C(obj);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_WORK), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M649_WORK));
        obj->stat |= 0x100;
        base = &work->obj;
        work->def = def;
        work->index = def->index + i;
        base->motNo = -1;
        for (j = 0; j < 1; j++) {
            obj->mdlId[j] = -1;
        }
        for (j = 0; j < 2; j++) {
            obj->mtnId[j] = -1;
        }
        if (def->dataNum >= 0) {
            if (def->loadF) {
                modelId = fn_1_48DC(fn_1_1210(def->dataNum));
            } else {
                modelId = Hu3DModelCreate(HuDataSelHeapReadNum(fn_1_1210(def->dataNum), HU_MEMNUM_OVL, HEAP_MODEL));
            }
        } else {
            modelId = -1;
        }
        obj->mdlId[0] = modelId;
        mot = def->mot;
        if (mot != NULL) {
            for (j = 0; j < 2; j++, mot++) {
                dataNum = mot->dataNum;
                if (dataNum == -2) {
                    break;
                }
                if (dataNum != -1) {
                    obj->mtnId[j] = fn_1_49E4(modelId, fn_1_1210(dataNum));
                }
            }
        }
        if (def->pos != NULL) {
            base->pos = *def->pos;
        }
        work->startPos = base->pos;
        base->rot.y = def->rotY;
        if (modelId >= 0) {
            Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelLayerSet(modelId, def->layer);
            Hu3DModelAttrSet(modelId, def->attr);
            switch (def->shadow) {
                case 1:
                    Hu3DModelShadowSet(modelId);
                    break;
                case 2:
                    Hu3DModelShadowMapSet(modelId);
                    break;
            }
        }
    }
}

void fn_1_6D5C(OMOBJ *obj)
{
    OMOBJ **list;
    s32 i;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
        if (*list == NULL) {
            *list = obj;
            break;
        }
    }
}

OMOBJ *fn_1_6DB0(s32 type, s32 index)
{
    OMOBJ *obj;
    OMOBJ **list;
    s32 i;
    M649_WORK *work;

    for (list = lbl_1_bss_39C, i = 0; i < 128; i++, list++) {
        obj = *list;
        if (obj != NULL) {
            work = obj->data;
            if (work->def->type == type && work->index == index) {
                return obj;
            }
        }
    }
    return NULL;
}

void fn_1_6E38(OMOBJ *obj, s32 motNo)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s16 motId;
    M649_MOTDEF *mot;
    s16 modelId;

    if (base->motNo != motNo && motNo < 2) {
        motId = obj->mtnId[motNo];
        work->motCnt = 0;
        base->motTime = 0;
        if (motId == -1) {
            base->shiftF = 0;
        } else {
            mot = &work->def->mot[motNo];
            modelId = obj->mdlId[0];
            if (base->motNo < 0 || mot->shift == 0.0) {
                Hu3DMotionSet(modelId, motId);
                Hu3DModelAttrSet(modelId, mot->attr);
            } else {
                Hu3DMotionShiftSet(modelId, motId, 0.0f, 60.0f * mot->shift, mot->attr);
            }
            base->motNo = motNo;
        }
    }
}

BOOL fn_1_6F44(OMOBJ *obj)
{
    s32 modelId = obj->mdlId[0];

    if (Hu3DMotionEndCheck(modelId) && Hu3DMotionShiftIDGet(modelId) < 0) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_6FAC(s32 type, s32 index, char *name, HuVecF *pos, HuVecF *rot)
{
    OMOBJ *obj = fn_1_6DB0(type, index);
    M649_WORK *work;
    s32 modelId;
    HSF_OBJECT *hsfObj;

    if (obj == NULL) {
        return FALSE;
    }
    work = obj->data;
    modelId = obj->mdlId[0];
    hsfObj = Hu3DModelObjPtrGet(modelId, name);
    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.curr.pos.x;
        pos->y = hsfObj->mesh.curr.pos.y;
        pos->z = hsfObj->mesh.curr.pos.z;
        rot->x = hsfObj->mesh.curr.rot.x;
        rot->y = 90.0 + hsfObj->mesh.curr.rot.y;
        rot->z = hsfObj->mesh.curr.rot.z;
    }
    return !Hu3DMotionEndCheck(modelId);
}

void fn_1_70E8(OMOBJ *obj)
{
    fn_1_7120(obj);
    fn_1_71DC(obj);
}

void fn_1_7120(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s16 modelId = obj->mdlId[0];

    base->rot.y = fmodf(base->rot.y, 360.0);
    Hu3DModelPosSetV(modelId, &base->pos);
    Hu3DModelRotSetV(modelId, &base->rot);
}

void fn_1_71DC(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;

    if (base->shiftF) {
        if (fn_1_6F44(obj)) {
            base->shiftF = 0;
            base->unk88 = 0;
        }
    } else {
        base->unk88 = 0;
    }
    work->motCnt++;
}

void fn_1_7288(OMOBJ *obj)
{
}

void fn_1_728C(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s16 modelId = obj->mdlId[0];

    lbl_1_bss_398 = 0;
    ((void (*)(s16, char *, s32))fn_1_1664)(modelId, lbl_1_data_458, 1);
    obj->objFunc = fn_1_72FC;
}

void fn_1_72FC(OMOBJ *obj)
{
}

#pragma dont_inline on
void fn_1_7300(OMOBJ *obj)
{
    OMOBJ *manObj = lbl_1_bss_59C;
    M649_OBJMAN *man = manObj->data;
    M649_WORK *work = obj->data;
    s32 index = work->index;
    s32 laneNo = (index >> 2) & 3;
    M649_LANE *lane;
    float x;
    float z;
    float speed;
    float first;
    s32 num;
    float y;
    float step;
    s32 i;
    M649_LANEENTRY *entry;
    s32 type;

    lane = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_LANE), HU_MEMNUM_OVL);
    work->lane = lane;
    memset(lane, 0, sizeof(M649_LANE));
    if ((index & 1) == 0) {
        x = -170.0f;
        if (man->side == 0) {
            speed = 4.1666665f;
            first = 1350.0f;
        } else {
            speed = 2.0f;
            first = 650.0f;
        }
        num = abs((s32)(1800.0f * speed / 400.0f));
    } else {
        x = 170.0f;
        if (man->side != 0) {
            speed = -4.1666665f;
            first = -1350.0f;
        } else {
            speed = -2.0f;
            first = -650.0f;
        }
        num = abs((s32)(1800.0f * speed / 400.0f)) + 1;
    }
    lane->type = index;
    lane->pos = 0.0f;
    lane->speed = 0.0f;
    lane->targetSpeed = speed;
    lane->laneNo = laneNo;
    lane->charNo = fn_1_6958(laneNo);
    lane->count = 0;
    if ((index & 3) >= 2) {
        lane->animNo = 0;
        y = 115.0f;
    } else {
        lane->animNo = -1;
        y = 105.0f;
    }
    z = 0.0f;
    if (speed > 0.0f) {
        step = 400.0f;
    } else {
        step = -400.0f;
    }
    for (i = 0; i < 64; i++) {
        entry = &lane->entry[i];
        entry->x = x;
        entry->y = y;
        entry->z = z;
        if (i < num) {
            if (lane->animNo == -1) {
                lane->count++;
                entry->active = 1;
                type = 0;
                if (i == 0) {
                    z += first;
                }
                if ((index & 1) == 0) {
                    if (i == 0) {
                        type = 1;
                    }
                } else {
                    if (i == 0) {
                        type = -1;
                    }
                    if (i == 1) {
                        type = 1;
                    }
                }
                if (i == num - 1) {
                    type = 1;
                }
                switch (type) {
                    case 0:
                        entry->z = z + 100.0 * ((1.0 / 32768.0) * (float)((u16)frand() - 0x8000));
                        break;
                    case 1:
                        entry->z = z;
                        break;
                }
            }
            if (type != -1) {
                z += step;
            }
        }
    }
    fn_1_A0BC(lane);
    obj->objFunc = fn_1_76DC;
}
#pragma dont_inline reset

void fn_1_76DC(OMOBJ *obj)
{
    OMOBJ *manObj = lbl_1_bss_59C;
    M649_OBJMAN *man = manObj->data;
    M649_WORK *work = obj->data;
    M649_LANE *lane = work->lane;

    switch (work->mode) {
        case 0:
            if (work->index == 0) {
                fn_1_78D0();
            }
            work->mode++;
            work->seNo[0] = work->seNo[1] = -1;
        case 1:
            if (!lbl_1_bss_398) {
                return;
            }
            work->mode++;
            lane->timer = 60;
        case 2:
            if (lane->timer != 0) {
                break;
            }
            if (work->index == 0) {
                if (man->side == 0) {
                    work->seNo[0] = HuAudFXPlayPan(0x7EA, 0x30);
                    work->seNo[1] = HuAudFXPlayPan(0x7EB, 0x50);
                } else {
                    work->seNo[0] = HuAudFXPlayPan(0x7EB, 0x30);
                    work->seNo[1] = HuAudFXPlayPan(0x7EA, 0x50);
                }
            }
            work->mode++;
    }
    if (lane->timer != 0) {
        lane->timer--;
        lane->speed = 0.0f;
    } else {
        lane->speed += 0.05 * (lane->targetSpeed - lane->speed);
        lane->pos += lane->speed;
    }
    if (MgSeqModeGet() == 9 && work->index == 0) {
        if (work->seNo[0] != -1) {
            HuAudFXFadeOut(work->seNo[0], 1000);
            work->seNo[0] = -1;
        }
        if (work->seNo[1] != -1) {
            HuAudFXFadeOut(work->seNo[1], 1000);
            work->seNo[1] = -1;
        }
    }
}

void fn_1_78D0(void)
{
    s32 i;
    OMOBJ *objA;
    M649_WORK *workA;
    M649_LANE *laneA;
    M649_LANEENTRY *entA;
    float speedA;
    float baseA;
    OMOBJ *objB;
    M649_WORK *workB;
    M649_LANE *laneB;
    M649_LANEENTRY *entB;
    float speedB;
    float baseB;
    s32 last;
    s32 timeA;
    s32 timeB;

    for (i = 0; i < 4; i++) {
        objA = fn_1_6DB0(1, i * 4);
        workA = objA->data;
        laneA = workA->lane;
        entA = laneA->entry;
        speedA = laneA->targetSpeed;
        if (0.0 == speedA) {
            speedA = 0.001f;
        }
        baseA = 30.0 * laneA->targetSpeed;
        objB = fn_1_6DB0(1, i * 4 + 1);
        workB = objB->data;
        laneB = workB->lane;
        entB = laneB->entry;
        speedB = laneB->targetSpeed;
        if (0.0 == speedB) {
            speedB = 0.001f;
        }
        baseB = 30.0 * laneB->targetSpeed;
        last = abs(entB->z / speedB);
        entB++;
        while (entA->active && entB->active) {
            timeA = abs(entA->z / speedA);
            timeB = abs(entB->z / speedB);
            if (timeA < timeB) {
                if (timeA < 30.0 + last) {
                    entA->z = baseA + last * speedA;
                }
                last = timeA;
                entA++;
            } else {
                if (timeB < 30.0 + last) {
                    entB->z = baseB + last * speedB;
                }
                last = timeB;
                entB++;
            }
        }
    }
}

void fn_1_7C94(OMOBJ *obj)
{
    obj->objFunc = fn_1_7CA4;
}

void fn_1_7CA4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s32 modelId = obj->mdlId[0];
    s32 index = work->index & 1;
    OMOBJ *laneObj = fn_1_6DB0(1, index);
    M649_WORK *laneWork;
    M649_LANE *lane;
    float speed;

    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        speed = lane->speed / 2.3583333333333334;
        if (speed >= 0.0) {
            Hu3DModelAttrReset(modelId, 0x40000004);
            Hu3DMotionSpeedSet(modelId, speed);
        } else {
            Hu3DModelAttrSet(modelId, 0x40000004);
            Hu3DMotionSpeedSet(modelId, -speed);
        }
    }
}

void fn_1_7DD8(OMOBJ *obj)
{
    obj->objFunc = fn_1_7DE8;
}

void fn_1_7DE8(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    s32 i;
    OMOBJ *laneObj;
    M649_WORK *laneWork;
    M649_LANE *lane;
    s32 num;
    OMOBJ **list;
    s32 j;
    M649_LANEENTRY *entry;
    float z;
    OMOBJ *markObj;
    s32 modelId;

    for (i = 0; i < 4; i++) {
        laneObj = fn_1_6DB0(1, work->index + i * 4);
        if (laneObj != NULL) {
            laneWork = laneObj->data;
            lane = laneWork->lane;
            num = 0;
            if (work->index == 0) {
                list = &lbl_1_bss_368[i * 3];
            } else {
                list = &lbl_1_bss_338[i * 3];
            }
            for (j = 0; j < 64; j++) {
                entry = &lane->entry[j];
                if (entry->active) {
                    z = entry->z - lane->pos;
                    if (z >= -480.0 && z <= 480.0) {
                        markObj = *list++;
                        modelId = markObj->mdlId[0];
                        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
                        Hu3DModelPosSet(modelId, entry->x, entry->y, z);
                        if (++num >= 3) {
                            break;
                        }
                    }
                }
            }
            for (; num < 3; num++) {
                markObj = *list++;
                modelId = markObj->mdlId[0];
                Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_7FD4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->camNo = work->index / 3;
    Hu3DModelCameraSet(modelId, fn_1_1218(base->camNo));
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    if (work->def->type == 4) {
        lbl_1_bss_368[work->index] = obj;
    } else {
        lbl_1_bss_338[work->index] = obj;
    }
    obj->objFunc = fn_1_80B0;
}

void fn_1_80B0(OMOBJ *obj)
{
}

void fn_1_80B4(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    base->camNo = work->index / 2;
    Hu3DModelCameraSet(modelId, fn_1_1218(base->camNo));
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, 0x40000002);
    obj->objFunc = fn_1_8154;
}

void fn_1_8154(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    s32 modelId = obj->mdlId[0];

    switch (work->mode) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId, 0x40000002);
            Hu3DMotionTimeSet(modelId, 0.0f);
            work->mode++;
        case 2:
            base->pos.y -= *work->speed;
            Hu3DModelPosSetV(modelId, &base->pos);
            if (fn_1_6F44(obj)) {
                Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(modelId, 0x40000002);
                work->mode = 0;
            }
    }
}

void fn_1_8278(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    M649_SHADOW *shadow = &work->shadow;
    s32 modelId = obj->mdlId[0];
    u32 camBit;

    base->camNo = work->index & 3;
    camBit = fn_1_1218(base->camNo);
    Hu3DModelCameraSet(modelId, camBit);
    work->itemMdlId = fn_1_48DC(fn_1_1210(14));
    Hu3DModelCameraSet(work->itemMdlId, camBit);
    Hu3DModelLayerSet(work->itemMdlId, 4);
    Hu3DModelHookSet(modelId, lbl_1_data_470, work->itemMdlId);
    Hu3DModelPosSet(work->itemMdlId, 0.0f, 25.0f, 0.0f);
    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(modelId, 0x40000002);
    shadow->dispF = 0;
    shadow->camNo = base->camNo;
    shadow->radius = 50.0f;
    shadow->pos = &base->pos;
    shadow->ofs = &lbl_1_data_464;
    fn_1_A018(shadow);
    obj->objFunc = fn_1_83BC;
}

void fn_1_83BC(OMOBJ *obj)
{
    M649_WORK *work = obj->data;
    M649_OBJ *base = &work->obj;
    float speed = 5.0f;
    s32 modelId = obj->mdlId[0];
    M649_PATH *path;
    s32 *node;
    HuVecF *target;
    float angle;
    float dist;
    float velX;
    float velZ;

    switch (work->mode) {
        case 0:
            work->mode++;
            work->time = lbl_1_data_524[base->camNo];
        case 1:
            for (path = lbl_1_data_4C4; path->time >= 0; path++) {
                if (path->time == work->time) {
                    work->mode++;
                    work->node = path->node;
                    break;
                }
            }
            break;
        case 2:
            work->mode++;
            node = work->node;
            base->pos = lbl_1_data_47C[*node];
            base->vel.x = base->vel.z = 0.0f;
            base->rot.y = 0.0f;
            node++;
            work->node = node;
            Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(modelId, 0x40000002);
            fn_1_6E38(obj, 1);
            work->shadow.dispF = 1;
        case 3:
            node = work->node;
            target = &lbl_1_data_47C[*node];
            angle = fn_1_4CC4(&base->pos, target);
            dist = fn_1_4D60(&base->pos, target);
            base->rot.y = fn_1_4AF4(base->rot.y, angle, 0.1f);
            velX = speed * sin(M_PI * angle / 180.0);
            velZ = speed * cos(M_PI * angle / 180.0);
            base->vel.x += 0.2 * (velX - base->vel.x);
            base->vel.z += 0.2 * (velZ - base->vel.z);
            PSVECAdd(&base->pos, &base->vel, &base->pos);
            if (dist > 20.0) {
                fn_1_70E8(obj);
            } else {
                node++;
                if (*node >= 0) {
                    work->node = node;
                } else {
                    work->mode = 1;
                    Hu3DModelAttrSet(modelId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(modelId, 0x40000002);
                    work->shadow.dispF = 0;
                }
            }
    }
    if (fn_1_1234() == 0) {
        if (++work->time > 900) {
            work->time = 0;
        }
    }
}

static const s32 lbl_1_rodata_2C8[4] = { 0x7E2, 0x7E3, 0x7E4, 0x7E5 };
static const s32 lbl_1_rodata_2D8[4] = { 0x7E6, 0x7E7, 0x7E8, 0x7E9 };

void fn_1_88FC(u32 playerNo, s32 side)
{
    s32 index = playerNo * 4 + side + 2;
    s32 hitF = FALSE;
    s32 hit = FALSE;
    OMOBJ *laneObj;
    M649_WORK *laneWork;
    M649_LANE *lane;
    M649_LANEENTRY *entry;
    float pos;
    HuVecF hitPos;
    float *speed;
    s32 i;
    float z;

    if (lbl_1_bss_398 != 0 || playerNo == 0) {
        HuAudFXPlay(lbl_1_rodata_2C8[playerNo]);
    }
    laneObj = fn_1_6DB0(1, index);
    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        lane->timer = 0;
        if (lane->count >= 64) {
            lane->count = 0;
        }
        entry = &lane->entry[lane->count++];
        entry->active = 1;
        entry->z = pos = lane->pos;
        hitPos.x = entry->x;
        hitPos.y = entry->y;
        hitPos.z = 0.0f;
        speed = &lane->speed;
        laneObj = fn_1_6DB0(1, index - 2);
        if (laneObj != NULL) {
            laneWork = laneObj->data;
            lane = laneWork->lane;
            lane->timer = 0;
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active && !entry->hit) {
                    z = entry->z - pos;
                    if (z > -35.0 && z < 35.0) {
                        hitF = TRUE;
                        hit = TRUE;
                        entry->hit = 1;
                        if (lbl_1_bss_398 != 0 || playerNo == 0) {
                            HuAudFXPlay(lbl_1_rodata_2D8[playerNo]);
                        }
                    }
                    if (hit) {
                        fn_1_A5A4(playerNo, hit);
                        break;
                    }
                }
            }
        }
        fn_1_8C2C(hitF, playerNo, &hitPos, speed);
        if (hitF == TRUE) {
            fn_1_A168(playerNo, &hitPos, speed, 6);
        }
    }
    if (playerNo == 0) {
        lbl_1_bss_398 = 1;
    }
}

void fn_1_8C2C(s32 hitF, s32 playerNo, HuVecF *pos, float *speed)
{
    s32 type = hitF + 6;
    s32 index = playerNo * 2;
    s32 i;
    OMOBJ *effObj;
    M649_WORK *effWork;

    for (i = 0; i < 2; i++, index++) {
        effObj = fn_1_6DB0(type, index);
        if (effObj != NULL) {
            effWork = effObj->data;
            if (effWork->mode == 0) {
                effWork->mode++;
                effWork->obj.pos = *pos;
                effWork->speed = speed;
                return;
            }
        }
    }
}

s32 fn_1_8D20(u32 playerNo, s32 side, s32 time)
{
    s32 index = side + playerNo * 4;
    OMOBJ *laneObj = fn_1_6DB0(1, index);
    M649_WORK *laneWork;
    M649_LANE *lane;
    float target;
    s32 i;
    M649_LANEENTRY *entry;
    float z;
    float ratio;

    if (laneObj != NULL) {
        laneWork = laneObj->data;
        lane = laneWork->lane;
        target = lane->pos + lane->speed * time;
        if (0.0 == lane->speed) {
            return 0;
        }
        if (lane->speed < 0.0) {
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active) {
                    z = entry->z;
                    if (z < target) {
                        break;
                    }
                }
            }
        } else {
            for (i = 0; i < 64; i++) {
                entry = &lane->entry[i];
                if (entry->active) {
                    z = entry->z;
                    if (z > target) {
                        break;
                    }
                }
            }
        }
        if (i >= 64) {
            return -600;
        }
        ratio = fabs((z - lane->pos) / lane->speed);
        return 0.5 + ratio;
    }
    return 0;
}

void fn_1_8F58(OMOBJMAN *objman)
{
    OMOBJ *obj;
    ANIMDATA **anim;

    lbl_1_bss_5A4 = objman;
    obj = omAddObjEx(lbl_1_bss_5A4, 16, 24, 0, -1, fn_1_9014);
    lbl_1_bss_5A0 = obj;
    anim = HuMemDirectMallocNum(HEAP_HEAP, 2 * sizeof(ANIMDATA *), HU_MEMNUM_OVL);
    obj->data = anim;
    memset(anim, 0, 2 * sizeof(ANIMDATA *));
    fn_1_904C(obj);
    fn_1_941C(obj);
    fn_1_9934(obj);
}

void fn_1_9010(void)
{
}

void fn_1_9014(OMOBJ *obj)
{
    obj->objFunc = fn_1_9024;
}

void fn_1_9024(OMOBJ *obj)
{
    fn_1_99FC(obj);
}

void fn_1_904C(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    HU3D_MODEL *model;
    M649_SHADOW **list;

    for (i = 0; i < 4; i++) {
        modelId = Hu3DHookFuncCreate(fn_1_910C);
        obj->mdlId[i] = modelId;
        Hu3DModelCameraSet(modelId, fn_1_1218(i));
        Hu3DModelLayerSet(modelId, 3);
        model = &Hu3DData[modelId];
        list = HuMemDirectMallocNum(HEAP_HEAP, 1 * sizeof(M649_SHADOW *), HU_MEMNUM_OVL);
        model->hookData = list;
        memset(list, 0, 1 * sizeof(M649_SHADOW *));
    }
}

void fn_1_910C(HU3D_MODEL *model, Mtx *mtx)
{
    M649_SHADOW **list = model->hookData;
    s32 i;
    M649_SHADOW *shadow;
    float radius;
    HuVecF pos;
    Mtx mtxTrans;
    s32 j;
    float angle;
    float z;
    float x;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 1; i++) {
        shadow = list[i];
        if (shadow != NULL && shadow->dispF) {
            radius = shadow->radius;
            PSVECAdd(shadow->pos, shadow->ofs, &pos);
            PSMTXTrans(mtxTrans, pos.x, pos.y, pos.z);
            PSMTXConcat(*mtx, mtxTrans, mtxTrans);
            GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0, angle = 0.0f; j < 16; j++, angle += 22.5) {
                x = radius * cos(M_PI * angle / 180.0);
                z = radius * sin(M_PI * angle / 180.0);
                GXPosition3f32(z, 0.0f, x);
                GXColor1u32(0x30);
            }
            GXPosition3f32(0.0f, 0.0f, radius);
            GXColor1u32(0x30);
            GXEnd();
        }
    }
}

void fn_1_941C(OMOBJ *obj)
{
    ANIMDATA **anim = lbl_1_bss_5A0->data;
    s32 i;
    s32 j;
    s16 modelId;
    HU3D_MODEL *model;

    for (i = 0; i < 2; i++) {
        anim[i] = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_1210(lbl_1_data_538[i]), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (j = 0; j < 16; j++) {
        modelId = Hu3DHookFuncCreate(fn_1_9500);
        obj->mdlId[j + 4] = modelId;
        Hu3DModelLayerSet(modelId, 5);
        model = &Hu3DData[modelId];
        model->hookData = NULL;
    }
}

static const GXColor lbl_1_rodata_320[4] = {
    { 0xFF, 0x00, 0x00, 0x80 },
    { 0x00, 0x00, 0xFF, 0x80 },
    { 0x10, 0xD0, 0x10, 0xC0 },
    { 0xE0, 0x90, 0x00, 0xC0 },
};

void fn_1_9500(HU3D_MODEL *model, Mtx *mtx)
{
    M649_LANE *lane = model->hookData;
    ANIMDATA **anim;
    float size;
    GXColor color;
    s32 i;
    M649_LANEENTRY *entry;
    float z;
    Mtx mtxTrans;

    if (lane != NULL && lane->animNo >= 0) {
        anim = lbl_1_bss_5A0->data;
        size = 35.0f;
        HuSprTexLoad(anim[lane->animNo], 0, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_LEQUAL, 255);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        color = lbl_1_rodata_320[lane->laneNo];
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        for (i = 0; i < 64; i++) {
            entry = &lane->entry[i];
            if (entry->active) {
                z = entry->z - lane->pos;
                if (z >= -480.0 && z <= 480.0) {
                    PSMTXTrans(mtxTrans, entry->x, entry->y, z);
                    PSMTXConcat(*mtx, mtxTrans, mtxTrans);
                    GXLoadPosMtxImm(mtxTrans, GX_PNMTX0);
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(-size, 0.0f, -size);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(size, 0.0f, -size);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(size, 0.0f, size);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(-size, 0.0f, size);
                    GXTexCoord2f32(0.0f, 1.0f);
                    GXEnd();
                }
            }
        }
    }
}

void fn_1_9934(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    s32 size;
    M649_EFFECT *effect;
    HU3D_MODEL *model;

    for (i = 0; i < 4; i++) {
        modelId = Hu3DHookFuncCreate(fn_1_9C14);
        obj->mdlId[i + 20] = modelId;
        Hu3DModelCameraSet(modelId, fn_1_1218(i));
        Hu3DModelLayerSet(modelId, 6);
        size = 24 * sizeof(M649_EFFECT);
        effect = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(effect, 0, size);
        model = &Hu3DData[modelId];
        model->hookData = effect;
    }
}

void fn_1_99FC(OMOBJ *obj)
{
    s32 i;
    s16 modelId;
    HU3D_MODEL *model;
    M649_EFFECT *effect;
    s32 j;

    for (i = 0; i < 4; i++) {
        modelId = obj->mdlId[i + 20];
        model = &Hu3DData[modelId];
        effect = model->hookData;
        for (j = 0; j < 24; j++, effect++) {
            switch (effect->mode) {
                case 0:
                    break;
                case 1:
                    effect->mode++;
                    effect->timer = 4;
                    effect->unk10 = 8;
                    effect->dispF = 1;
                    effect->scale = 30.0f;
                    effect->drawPos = effect->pos;
                    effect->color = lbl_1_data_540[effect->score % 7];
                case 2:
                    if (effect->score != 0 && --effect->timer <= 0) {
                        fn_1_A168(i, &effect->pos, effect->speed, effect->score - 1);
                        effect->score = 0;
                    }
                    effect->pos.z -= *effect->speed;
                    effect->drawPos.z -= *effect->speed;
                    effect->drawPos.y += 4.0;
                    effect->scale += 1.0;
                    if ((effect->color.a -= 6) >= 240) {
                        effect->mode = 0;
                        effect->dispF = 0;
                    }
            }
        }
    }
}

static const HuVecF lbl_1_rodata_360[10] = {
    { 0.0f, 0.0f, -1.0f },
    { 0.195928f, 0.0f, -0.396994f },
    { 0.951057f, 0.0f, -0.309017f },
    { 0.391856f, 0.0f, 0.206011f },
    { 0.587785f, 0.0f, 0.809017f },
    { 0.0f, 0.0f, 0.436339f },
    { -0.587785f, 0.0f, 0.809017f },
    { -0.391856f, 0.0f, 0.206011f },
    { -0.951057f, 0.0f, -0.309017f },
    { -0.195928f, 0.0f, -0.396994f },
};

void fn_1_9C14(HU3D_MODEL *model, Mtx *mtx)
{
    ANIMDATA **anim = lbl_1_bss_5A0->data;
    M649_EFFECT *effect = model->hookData;
    s32 starNum = 10;
    s32 ringNum = 16;
    s32 i;
    HuVecF *pos;
    float scale;
    u32 color;
    Mtx mtxScale;
    s32 j;
    const HuVecF *vtx;
    float x;
    float y;
    float z;
    float angle;
    float c;
    float s;

    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 24; i++, effect++) {
        if (effect->mode != 0 && effect->dispF) {
            pos = &effect->drawPos;
            scale = effect->scale;
            color = *(u32 *)&effect->color;
            PSMTXScale(mtxScale, scale, 1.0f, scale);
            PSMTXTransApply(mtxScale, mtxScale, pos->x, pos->y, pos->z);
            PSMTXConcat(*mtx, mtxScale, mtxScale);
            GXLoadPosMtxImm(mtxScale, GX_PNMTX0);
            GXSetLineWidth(48, GX_TO_ZERO);
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, starNum + 1);
            for (j = 0; j < starNum; j++) {
                vtx = &lbl_1_rodata_360[j];
                GXPosition3f32(vtx->x, vtx->y, vtx->z);
                GXColor1u32(color);
            }
            vtx = &lbl_1_rodata_360[0];
            GXPosition3f32(vtx->x, vtx->y, vtx->z);
            GXColor1u32(color);
            GXEnd();
            GXSetLineWidth(36, GX_TO_ZERO);
            GXBegin(GX_LINESTRIP, GX_VTXFMT0, ringNum + 1);
            for (j = 0, angle = 0.0f; j < ringNum + 1; j++, angle += 360.0f / ringNum) {
                c = cos(M_PI * angle / 180.0);
                s = sin(M_PI * angle / 180.0);
                GXPosition3f32(s, 0.0f, c);
                GXColor1u32(color);
            }
            GXEnd();
        }
    }
}

void fn_1_A018(M649_SHADOW *shadow)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;
    M649_SHADOW **list;
    M649_SHADOW **slot;
    s32 i;

    if (shadow != NULL) {
        obj = lbl_1_bss_5A0;
        modelId = obj->mdlId[shadow->camNo];
        model = &Hu3DData[modelId];
        list = model->hookData;
        for (slot = list, i = 0; i < 1; i++, slot++) {
            if (*slot == NULL) {
                *slot = shadow;
                break;
            }
        }
    }
}

void fn_1_A0BC(M649_LANE *lane)
{
    OMOBJ *obj;
    s16 modelId;
    HU3D_MODEL *model;

    if (lane != NULL) {
        obj = lbl_1_bss_5A0;
        modelId = obj->mdlId[lane->type + 4];
        model = &Hu3DData[modelId];
        if (model->hookData == NULL) {
            model->hookData = lane;
            Hu3DModelCameraSet(modelId, fn_1_1218(lane->laneNo));
        }
    }
}

void fn_1_A168(s32 playerNo, HuVecF *pos, float *speed, s32 score)
{
    OMOBJ *obj = lbl_1_bss_5A0;
    s16 modelId = obj->mdlId[playerNo + 20];
    HU3D_MODEL *model = &Hu3DData[modelId];
    M649_EFFECT *effect = model->hookData;
    s32 i;

    for (i = 0; i < 24; i++, effect++) {
        if (effect->mode == 0) {
            effect->mode++;
            effect->score = score;
            effect->speed = speed;
            effect->pos = *pos;
            break;
        }
    }
}

void fn_1_A220(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M649_SCOREWORK *work;

    obj = omAddObjEx(objman, 20, 0, 0, -1, fn_1_A2AC);
    lbl_1_bss_5A8 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M649_SCOREWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M649_SCOREWORK));
}

void fn_1_A2A8(void)
{
}

void fn_1_A2AC(OMOBJ *obj)
{
    fn_1_A310(obj);
    obj->objFunc = fn_1_A2E8;
}

void fn_1_A2E8(OMOBJ *obj)
{
    fn_1_A434(obj);
}

void fn_1_A310(OMOBJ *obj)
{
    M649_SCOREWORK *work = obj->data;
    s32 i;
    M649_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;

    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        boxId = MgScoreBoxCreateChar(96, 48, GwPlayerConf[i].charNo);
        entry->boxId = boxId;
        MgScoreBoxDispSet(boxId, FALSE);
        MgScoreBoxTPLvlSet(boxId, 0.0f);
        score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        entry->score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScoreColorSet(score, 255, 216, 21);
        MgScorePriSet(score, 10);
        entry->x = lbl_1_data_560[i].x;
        entry->y = lbl_1_data_560[i].y;
        fn_1_A528(entry);
    }
}

void fn_1_A434(OMOBJ *obj)
{
    M649_SCOREWORK *work = obj->data;
    s32 i;
    M649_SCOREENTRY *entry;
    s16 boxId;
    MGSCORE *score;

    switch (work->mode) {
        case 0:
            break;
        case 1:
            for (i = 0; i < 4; i++) {
                entry = &work->entry[i];
                boxId = entry->boxId;
                MgScoreBoxDispSet(boxId, TRUE);
                MgScoreBoxTPLvlSet(boxId, 1.0f);
                score = entry->score;
                MgScoreDispOn(score);
            }
            work->mode++;
            break;
        case 2:
            break;
    }
    for (i = 0; i < 4; i++) {
        entry = &work->entry[i];
        if (entry->value > 99) {
            entry->value = 99;
        }
        score = entry->score;
        MgScoreValueSet(score, entry->value);
    }
}

void fn_1_A528(M649_SCOREENTRY *entry)
{
    float x = entry->x;
    float y = entry->y;

    MgScoreBoxPosSet(entry->boxId, x, y);
    MgScorePosSet(entry->score, 7.0f + x, y);
}

void fn_1_A5A4(s32 playerNo, s32 value)
{
    M649_SCOREWORK *work = lbl_1_bss_5A8->data;
    M649_SCOREENTRY *entry;

    if (work->mode != 0) {
        entry = &work->entry[playerNo];
        value += entry->value;
        if (value > 99) {
            value = 99;
        }
        entry->value = value;
    }
}

void fn_1_A600(void)
{
    OMOBJ *obj = lbl_1_bss_5A8;
    M649_SCOREWORK *work = obj->data;

    if (work->mode == 0) {
        work->mode++;
    }
}

s32 fn_1_A644(s32 playerNo)
{
    OMOBJ *obj = lbl_1_bss_5A8;
    M649_SCOREWORK *work = obj->data;

    return work->entry[playerNo].value;
}

s32 fn_1_A67C(void)
{
    return 0;
}

/* @@END@@ */
