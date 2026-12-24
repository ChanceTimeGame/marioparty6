/* Comparison quiz 2: the balls in the two bowls */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics */
#define _MATH_H
#include "REL/micquizishidll/ishi.h"

#define M_PI 3.141592653589793

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

double sin(double x);
double cos(double x);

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


/* .bss comes out in reverse definition order */
s16 lbl_1_bss_18CA;
HU3D_MODELID lbl_1_bss_18C6[2];
HU3D_MODELID lbl_1_bss_18C2[2];
HU3D_MODELID lbl_1_bss_18C0;
HU3D_MODELID lbl_1_bss_18BC[2];
HU3D_MODELID lbl_1_bss_18B8[2];
HU3D_MODELID lbl_1_bss_18B4[2];
s32 lbl_1_bss_18AC[2]; /* number of balls on each side */
ANIMDATA *lbl_1_bss_18A8;
HU3D_MODELID lbl_1_bss_18A6;
HU3D_MODELID lbl_1_bss_18A4;
OMOBJ *lbl_1_bss_1844[2][12];
s32 lbl_1_bss_1840;
s32 lbl_1_bss_1838[2]; /* unused */
ANIMDATA *lbl_1_bss_1830[2];
HU3D_MODELID lbl_1_bss_182A[2];
s16 lbl_1_bss_1828; /* unused */
s32 lbl_1_bss_1820[2];


u32 lbl_1_data_16F8[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_1714 = { { 0.0f, 360.0f, 0.0f }, { -5.05f, 0.0f, 0.0f }, 1442.0f };
HuVecF lbl_1_data_1730 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_173C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1748 = { 0.0f, 0.0f, -400.0f };
HuVecF lbl_1_data_1754[12] = {
    { -130.0f, 150.0f, -200.0f },
    { 130.0f, 150.0f, -200.0f },
    { 130.0f, 150.0f, 200.0f },
    { -130.0f, 150.0f, 200.0f },
    { 0.0f, 300.0f, -220.0f },
    { 220.0f, 300.0f, 0.0f },
    { 0.0f, 300.0f, -220.0f },
    { -220.0f, 300.0f, 0.0f },
    { -130.0f, 450.0f, -200.0f },
    { 130.0f, 450.0f, -200.0f },
    { 130.0f, 450.0f, 200.0f },
    { -130.0f, 450.0f, 200.0f },
}; /* where the balls start, from the middle of the bowl */
u32 lbl_1_data_17E4[2] = { 0xA40068, 0xA40069 };
s32 lbl_1_data_17EC[5] = { 4, 6, 8, 10, 12 }; /* number of balls, by difficulty */
s32 lbl_1_data_1800[5] = { 1, 2, 3, 4, 5 };

void fn_1_229E0(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_1840 = 0;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 13.333333f;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1714);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1730, &lbl_1_data_173C, &lbl_1_data_1748);
    Hu3DShadowTPLvlSet(0.15f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40059, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A4, 1);
    Hu3DModelLayerSet(lbl_1_bss_A4, 0);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA4002D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A0, 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 1);
    Hu3DModelPosSet(lbl_1_bss_A0, 0.0f, 130.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_A0, 3);
    Hu3DModelLayerSet(lbl_1_bss_9C[0], 3);
    Hu3DModelLayerSet(lbl_1_bss_9C[1], 3);
    lbl_1_bss_18C6[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40055, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18C6[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40056, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_18C6[0]);
    Hu3DModelShadowMapSet(lbl_1_bss_18C6[1]);
    lbl_1_bss_18C2[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40057, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18C2[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40058, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_18C6[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C6[1], 350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C2[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C2[1], 350.0f, 0.0f, -450.0f);
    lbl_1_bss_18C0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40064, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18C0, 2);
    lbl_1_bss_18BC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40065, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18BC[0], 2);
    Hu3DModelPosSet(lbl_1_bss_18BC[0], -350.0f, 830.0f, -450.0f);
    lbl_1_bss_18BC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40065, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18BC[1], 2);
    Hu3DModelPosSet(lbl_1_bss_18BC[1], 350.0f, 830.0f, -450.0f);
    lbl_1_bss_18AC[0] = lbl_1_data_17EC[lbl_1_bss_100];
    lbl_1_bss_18AC[1] = lbl_1_bss_18AC[0];
    if (frandmod(2)) {
        lbl_1_bss_18AC[1]--;
        lbl_1_bss_18CA = 0;
    } else {
        lbl_1_bss_18AC[0] -= 1;
        lbl_1_bss_18CA = 1;
    }
    mqFn_122C(lbl_1_bss_18CA);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            lbl_1_bss_1844[i][j] = 0;
        }
    }
    lbl_1_bss_1820[0] = frandmod(2);
    lbl_1_bss_1820[1] = frandmod(2);
    lbl_1_bss_1830[0] = HuSprAnimRead(HuDataReadNum(lbl_1_data_17E4[lbl_1_bss_1820[0]], HU_MEMNUM_OVL));
    lbl_1_bss_1830[1] = HuSprAnimRead(HuDataReadNum(lbl_1_data_17E4[lbl_1_bss_1820[1]], HU_MEMNUM_OVL));
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1820[i] == 0) {
            lbl_1_bss_18B8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40066, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_18B4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40062, HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            lbl_1_bss_18B8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40067, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_18B4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40063, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        if (i == 0) {
            Hu3DModelPosSet(lbl_1_bss_18B8[i], -350.0f, 430.0f, -400.0f);
            Hu3DModelPosSet(lbl_1_bss_18B4[i], -350.0f, 430.0f, -450.0f);
        } else {
            Hu3DModelPosSet(lbl_1_bss_18B8[i], 350.0f, 430.0f, -400.0f);
            Hu3DModelPosSet(lbl_1_bss_18B4[i], 350.0f, 430.0f, -450.0f);
        }
        Hu3DModelLayerSet(lbl_1_bss_18B8[i], 1);
        Hu3DModelScaleSet(lbl_1_bss_18B8[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_18B4[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_18B8[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_18B8[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_18B4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_18B4[i], HU3D_MOTATTR_PAUSE);
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            lbl_1_bss_1844[i][j] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_239D4);
            lbl_1_bss_1844[i][j]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_BALL), HU_MEMNUM_OVL);
            lbl_1_bss_1844[i][j]->work[0] = lbl_1_bss_1820[i];
            lbl_1_bss_1844[i][j]->work[1] = j;
            lbl_1_bss_1844[i][j]->work[2] = i;
        }
    }
    if (lbl_1_bss_18AC[0] > lbl_1_bss_18AC[1]) {
        OSReport("COMP ANSER:LEFT\n");
    } else {
        OSReport("COMP ANSER:RIGHT\n");
    }
    OSReport("COMP LEFT:%d RIGHT:%d\n", lbl_1_bss_18AC[0], lbl_1_bss_18AC[1]);
    lbl_1_bss_18A8 = HuSprAnimRead(HuDataSelHeapReadNum(0xA4005F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18A6 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40060, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40061, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_18A6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_18A4, HU3D_ATTR_DISPOFF);
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(5);
    HuPrcChildCreate(fn_1_255E8, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_23878, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(103);
}

void fn_1_23878(void)
{
    float rotY;
    float speed;

    speed = 0.0f;
    rotY = speed;
    while (1) {
        HuPrcVSleep();
        rotY += 1.0f;
        speed += 0.5f;
        Hu3DModelRotSet(lbl_1_bss_18C6[0], 0.0f, rotY, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C6[1], 0.0f, rotY, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18BC[0], 0.0f, rotY, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18BC[1], 0.0f, rotY, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C2[0], 0.0f, -speed, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C2[1], 0.0f, -speed, 0.0f);
    }
}

void fn_1_239D4(OMOBJ *obj)
{
    ISHI_BALL *ball;
    float angle;
    float dir;
    float dist;

    ball = obj->data;
    if (!obj->work[0]) {
        ball->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40062, HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        ball->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA40063, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelShadowSet(ball->modelId);
    ball->mode = 4;
    ball->type = obj->work[0];
    ball->no = obj->work[1];
    ball->side = obj->work[2];
    ball->pos.x = ball->pos.y = ball->pos.z = 1000000.0f;
    dir = 2.0f * frandf();
    dist = frandf();
    if (ball->side == 0) {
        ball->target.x = 10.0 * (dist * sin(M_PI * dir)) - 350.0;
    } else {
        ball->target.x = 350.0 + 10.0 * (dist * sin(M_PI * dir));
    }
    ball->target.y = 130.0 + (300.0 + 50.0 * (dist * cos(M_PI * dir)));
    ball->target.z = 50.0 * (dist * cos(M_PI * dir)) - 450.0;
    ball->moveF = 1;
    ball->timer = 0;
    angle = 1.4117647f * (float)(u8)frand();
    ball->vel.x = sin(M_PI * angle / 180.0) * cos(M_PI * angle / 180.0);
    ball->vel.z = cos(M_PI * angle / 180.0) * cos(M_PI * angle / 180.0);
    ball->vel.y = cos(M_PI * angle / 180.0) * cos(M_PI * angle / 180.0);
    ball->speed = 5.0f;
    PSVECNormalize(&ball->vel, &ball->vel);
    ball->vel.x *= ball->speed;
    ball->vel.y *= ball->speed;
    ball->vel.z *= ball->speed;
    Hu3DModelAttrSet(ball->modelId, HU3D_MOTATTR_LOOP);
    fn_1_24A68(obj, &ball->pos, ball->side, ball->no);
    ball->scale.x = ball->scale.y = ball->scale.z = 0.5f;
    ball->rot.x = ball->rot.y = ball->rot.z = 0.0f;
    Hu3DModelScaleSet(ball->modelId, ball->scale.x, ball->scale.y, ball->scale.z);
    Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y, ball->pos.z);
    Hu3DModelRotSet(ball->modelId, ball->rot.x, ball->rot.y, ball->rot.z);
    obj->objFunc = fn_1_23E44;
}

void fn_1_23E44(OMOBJ *obj)
{
    ISHI_BALL *ball;

    ball = obj->data;
    if (ball->mode == 1) {
        if (ball->timer >= 60) {
            ball->timer = 0;
            ball->mode = 3;
        } else {
            ball->rot.y += 5.0f;
            ball->scale.x -= 0.01f;
            ball->scale.y -= 0.01f;
            ball->scale.z -= 0.01f;
            ball->timer++;
        }
    } else if (ball->mode == 2) {
        if (ball->timer >= 60) {
            ball->timer = 0;
            ball->mode = 4;
        } else {
            ball->rot.y += 5.0f;
            ball->scale.x += 0.01f;
            ball->scale.y += 0.01f;
            ball->scale.z += 0.01f;
            ball->timer++;
        }
    } else if (ball->mode == 3) {
        ball->rot.y += 5.0f;
    } else if (ball->mode == 5) {
        ball->moveF = 0;
        PSVECSubtract(&ball->target, &ball->pos, &ball->vel);
        ball->timer = 0;
        ball->mode = 6;
        ball->angle = 0.0f;
        ball->posStart = ball->pos;
    } else if (ball->mode == 6) {
        ball->pos.x = ball->posStart.x + ball->vel.x * sin(M_PI * ball->angle / 180.0);
        ball->pos.y = ball->posStart.y + ball->vel.y * sin(M_PI * ball->angle / 180.0);
        ball->pos.z = ball->posStart.z + ball->vel.z * sin(M_PI * ball->angle / 180.0);
        ball->scale.x = ball->scale.y = ball->scale.z = 0.5 * sin(M_PI * (90.0f - ball->angle) / 180.0);
        ball->angle += 1.0f;
        ball->timer++;
        if (ball->timer > 90) {
            ball->mode = 7;
        }
    } else if (ball->mode == 7) {
    }
    if (ball->moveF != 0) {
        PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
        fn_1_24248(&ball->pos, &ball->vel, ball->side, 50.0f, ball->speed);
        fn_1_245FC(obj, &ball->pos, &ball->vel, ball->side, 50.0f, ball->speed);
    }
    Hu3DModelScaleSet(ball->modelId, ball->scale.x, ball->scale.y, ball->scale.z);
    Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y, ball->pos.z);
    Hu3DModelRotSet(ball->modelId, ball->rot.x, ball->rot.y, ball->rot.z);
}

void fn_1_24248(HuVecF *pos, HuVecF *vel, s32 side, float radius, float bounce)
{
    float dirX;
    float dirZ;
    float dist;
    HuVecF base;
    HuVecF dir;
    HuVecF posXZ;
    HuVecF center;

    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    center = base;
    center.y = 0.0f;
    dirX = pos->x - base.x;
    dirZ = pos->z - base.z;
    dist = sqrtf(dirX * dirX + dirZ * dirZ);
    if (dist > 250.0f) {
        dirX /= dist;
        dirZ /= dist;
        pos->x = base.x + dirX * (300.0f - radius);
        pos->z = base.z + dirZ * (300.0f - radius);
        posXZ.x = pos->x;
        posXZ.y = 0.0f;
        posXZ.z = pos->z;
        PSVECSubtract(&center, &posXZ, &dir);
        PSVECNormalize(&dir, &dir);
        C_VECReflect(vel, &dir, vel);
        vel->x *= bounce;
        vel->y *= bounce;
        vel->z *= bounce;
    }
    if (pos->y < 180.0f) {
        pos->y = 180.0f;
        vel->y *= -1.0f;
    }
    if (pos->y > 680.0f) {
        pos->y = 680.0f;
        vel->y *= -1.0f;
    }
}

void fn_1_245FC(OMOBJ *obj, HuVecF *pos, HuVecF *vel, s32 side, float radius, float speed)
{
    ISHI_BALL *ball;
    ISHI_BALL *ball2;
    s32 i;
    s32 j;
    float time;
    float dx;
    float dy;
    float dz;
    HuVecF base;
    HuVecF posNew;
    HuVecF dir;

    ball = obj->data;
    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            if (lbl_1_bss_1844[i][j] != obj && lbl_1_bss_1844[i][j] != NULL) {
                ball2 = lbl_1_bss_1844[i][j]->data;
                if (fn_1_259E8(&ball->pos, 50.0f, &ball2->pos, 50.0f) != 0) {
                    time = (100.0 - sqrt((ball->pos.z - ball2->pos.z) * (ball->pos.z - ball2->pos.z) + ((ball->pos.x - ball2->pos.x) * (ball->pos.x - ball2->pos.x) + (ball->pos.y - ball2->pos.y) * (ball->pos.y - ball2->pos.y)))) / speed;
                    ball->pos.x -= time * ball->vel.x;
                    ball->pos.y -= time * ball->vel.y;
                    ball->pos.z -= time * ball->vel.z;
                    dx = ball->pos.x - ball2->pos.x;
                    dy = ball->pos.y - ball2->pos.y;
                    dz = ball->pos.z - ball2->pos.z;
                    posNew.x = ball->pos.x - dx;
                    posNew.y = ball->pos.y - dy;
                    posNew.z = ball->pos.z - dz;
                    PSVECSubtract(&ball2->pos, &ball->pos, &dir);
                    PSVECNormalize(&dir, &dir);
                    C_VECReflect(&ball->vel, &dir, &ball->vel);
                    ball->vel.x *= ball->speed;
                    ball->vel.y *= ball->speed;
                    ball->vel.z *= ball->speed;
                }
            }
        }
    }
}

void fn_1_24A68(OMOBJ *obj, HuVecF *pos, s32 side, s32 no)
{
    HuVecF base;

    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    pos->x = base.x + lbl_1_data_1754[no].x;
    pos->y = base.y + lbl_1_data_1754[no].y;
    pos->z = base.z + lbl_1_data_1754[no].z;
}

void fn_1_24B40(OMOBJ *obj)
{
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 3;
                lbl_1_bss_104 = 0.0f;
                fn_1_235C();
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_25524();
            }
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 8;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 5;
            } else if (mqFn_1294() == 0) {
            }
            break;
        case 5:
            lbl_1_bss_FC = 6;
            fn_1_252CC();
            break;
        case 6:
            if (lbl_1_bss_104 >= 300.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 7;
                fn_1_25368();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 7:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_1250();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 8:
            lbl_1_bss_FC = 9;
            break;
        case 9:
            lbl_1_bss_FC = 10;
            HuPrcChildCreate(fn_1_25A90, 100, 0x1800, 0, HuPrcCurrentGet());
            break;
        case 10:
            if (lbl_1_bss_1840 != 0) {
                lbl_1_bss_FC = 11;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" COMP END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_24F40(u8 left, u8 right)
{
    HUPROCESS *child;

    child = 0;
    child = HuPrcCreate(fn_1_24FA4, 100, 0x1800, 0);
    child->property = (void *)((left << 16) | (u16)right);
}

void fn_1_24FA4(void)
{
    s16 modelId;
    u8 num;
    s16 digit1Anim;
    s32 time;
    HUPROCESS *proc;
    u32 param;
    s32 digit10;
    u16 side;
    s16 digit10Anim;
    s32 digit1;
    float angle;
    float scaleX;
    float scaleY;
    float tpLvl;
    float speed;
    HuVecF pos;

    proc = HuPrcCurrentGet();
    param = (u32)proc->property;
    num = param >> 16;
    side = param;
    scaleX = scaleY = 0.0f;
    tpLvl = 1.0f;
    speed = 2.2222223f;
    time = 0;
    angle = 0.0f;
    if (num >= 10) {
        modelId = Hu3DModelLink(lbl_1_bss_18A4);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        digit10Anim = Hu3DAnimCreate(lbl_1_bss_18A8, modelId, "10fig");
        digit1Anim = Hu3DAnimCreate(lbl_1_bss_18A8, modelId, "1fig");
        digit10 = num / 10;
        digit1 = num - digit10 * 10;
        Hu3DAnimBankSet(digit10Anim, digit10);
        Hu3DAnimBankSet(digit1Anim, digit1);
    } else {
        modelId = Hu3DModelLink(lbl_1_bss_18A6);
        Hu3DModelAttrReset(modelId, HU3D_ATTR_DISPOFF);
        digit1Anim = Hu3DAnimCreate(lbl_1_bss_18A8, modelId, "1fig");
        Hu3DAnimBankSet(digit1Anim, num);
    }
    if (!side) {
        pos.x = -350.0f;
        pos.y = 280.0f;
        pos.z = -390.0f;
    } else {
        pos.x = 350.0f;
        pos.y = 280.0f;
        pos.z = -390.0f;
    }
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelScaleSet(modelId, scaleX, scaleY, 1.0f);
    Hu3DModelTPLvlSet(modelId, tpLvl);
    do {
        HuPrcVSleep();
        pos.y += speed;
        scaleX = scaleY = sin(M_PI * angle / 180.0);
        tpLvl = sin(M_PI * angle / 180.0);
        angle += 2.0f;
        Hu3DModelPosSetV(modelId, &pos);
        Hu3DModelScaleSet(modelId, scaleX, scaleY, 1.0f);
        Hu3DModelTPLvlSet(modelId, tpLvl);
        time++;
    } while (!((float)time >= 90.0f));
    Hu3DModelKill(modelId);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_252CC(void)
{
    s32 j;
    s32 i;
    ISHI_BALL *ball;
    s32 max;

    max = lbl_1_data_1800[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < max; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 1;
        }
    }
}

void fn_1_25368(void)
{
    s32 j;
    s32 i;
    ISHI_BALL *ball;
    s32 max;

    max = lbl_1_data_1800[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < max; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 2;
        }
    }
}

void fn_1_25404(void)
{
    s32 i;
    s32 j;
    ISHI_BALL *ball;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 5;
        }
    }
}

s32 fn_1_2548C(void)
{
    s32 i;
    s32 j;
    ISHI_BALL *ball;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            if (ball->mode != 7) {
                return 0;
            }
        }
    }
    return 1;
}

void fn_1_25524(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_255E8(void)
{
    mqFn_B664(5);
}

void fn_1_2560C(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[0] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[0].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[0].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[0].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[0].x += 5.0f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1714);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

s32 fn_1_259E8(HuVecF *posA, float radiusA, HuVecF *posB, float radiusB)
{
    float distSq;
    float radiusSq;

    distSq = (posB->z - posA->z) * (posB->z - posA->z) + ((posB->x - posA->x) * (posB->x - posA->x) + (posB->y - posA->y) * (posB->y - posA->y));
    radiusSq = (radiusA + radiusB) * (radiusA + radiusB);
    if (distSq < radiusSq) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_25A90(void)
{
    s32 i;
    s32 shownF;
    float angle;
    float scale;
    float tpLvl;

    shownF = 0;
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_18B8[i], HU3D_ATTR_DISPOFF);
    }
    angle = 0.0f;
    scale = 0.0f;
    fn_1_25404();
    while (1) {
        HuPrcVSleep();
        scale = sin(M_PI * angle / 180.0);
        angle += 1.5f;
        if (angle >= 90.0f) {
            break;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelScaleSet(lbl_1_bss_18B8[i], scale, scale, scale);
        }
    }
    angle = 0.0f;
    scale = 1.0f;
    tpLvl = 1.0f;
    while (1) {
        HuPrcVSleep();
        scale = 1.0 + sin(M_PI * angle / 180.0);
        tpLvl = 1.0 - sin(M_PI * angle / 180.0);
        angle += 9.0f;
        if (angle >= 90.0f) {
            break;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelScaleSet(lbl_1_bss_18B8[i], scale, scale, scale);
            Hu3DModelTPLvlSet(lbl_1_bss_18B8[i], tpLvl);
        }
        if (angle >= 45.0f && shownF == 0) {
            shownF = 1;
            fn_1_262D4(0, lbl_1_bss_1820[0]);
            fn_1_262D4(1, lbl_1_bss_1820[1]);
            fn_1_26438(-350.0f, 430.0f, -450.0f, 0, 0.0f);
            fn_1_26438(350.0f, 430.0f, -450.0f, 1, 0.0f);
            HuPrcCreate(fn_1_25DF4, 100, 0x1800, 0);
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_25DF4(void)
{
    s32 i;
    ANIMDATA *anim;
    float angle;
    float scale;
    float scale2;
    s16 parManId[2];

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x210001, HU_MEMNUM_OVL, HEAP_MODEL));
    HuDataDirClose(0x210000);
    parManId[0] = fn_1_26168(anim, lbl_1_bss_1820[0], 0);
    parManId[1] = fn_1_26168(anim, lbl_1_bss_1820[1], 1);
    Hu3DParManAttrSet(parManId[0], 1);
    Hu3DParManAttrSet(parManId[1], 1);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_18B4[i], HU3D_ATTR_DISPOFF);
    }
    angle = 0.0f;
    scale = 0.0f;
    scale2 = 0.0f;
    if (lbl_1_bss_1820[0] == 0) {
        HuAudFXPlay(1098);
    } else {
        HuAudFXPlay(1118);
    }
    if (lbl_1_bss_1820[1] == 0) {
        HuAudFXPlay(1098);
    } else {
        HuAudFXPlay(1118);
    }
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_18AC[0] > lbl_1_bss_18AC[1]) {
            scale = 2.0 * sin(M_PI * angle / 180.0);
            scale2 = 1.5 * sin(M_PI * angle / 180.0);
        } else {
            scale = 1.5 * sin(M_PI * angle / 180.0);
            scale2 = 2.0 * sin(M_PI * angle / 180.0);
        }
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_18B4[0], scale, scale, scale);
        Hu3DModelScaleSet(lbl_1_bss_18B4[1], scale2, scale2, scale2);
    }
    Hu3DParManAttrReset(parManId[0], 1);
    Hu3DParManAttrReset(parManId[1], 1);
    fn_1_24F40(lbl_1_bss_18AC[0], 0);
    fn_1_24F40(lbl_1_bss_18AC[1], 1);
    HuAudFXPlay(1325);
    HuPrcSleep(120);
    lbl_1_bss_1840 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

HU3D_PARMAN_PARAM lbl_1_data_18FC = {
    30, 0, 3.3f, 120.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
HU3D_PARMAN_PARAM lbl_1_data_194C = {
    30, 0, 3.3f, 120.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 0, 0, 0, 255 }, { 0, 0, 0, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 64, 0, 64, 64 }, { 64, 0, 64, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

HU3D_MODELID fn_1_26168(ANIMDATA *anim, s32 type, s32 no)
{
    s16 parManId;
    s16 modelId;
    HuVecF pos;

    if (no == 0) {
        pos.x = -350.0f;
    } else {
        pos.x = 350.0f;
    }
    pos.y = 430.0f;
    pos.z = -400.0f;
    if (type == 0) {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_18FC);
    } else {
        parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_194C);
    }
    Hu3DParManAttrSet(parManId, 100);
    Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
    modelId = Hu3DParManModelIDGet(parManId);
    if (type == 0) {
        Hu3DParticleBlendModeSet(modelId, 1);
    } else {
        Hu3DParticleBlendModeSet(modelId, 2);
    }
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelCameraSet(modelId, 1);
    Hu3DParManPosSet(parManId, pos.x, pos.y, pos.z);
    return parManId;
}

/* declared with a result, but returns none */
s32 fn_1_262D4(s32 no, s32 type)
{
    HU3D_PARTICLE *particleP;
    s16 modelId;
    s32 i;

    modelId = lbl_1_bss_182A[no] = Hu3DParticleCreate(lbl_1_bss_1830[no], 200);
    particleP = Hu3DData[modelId].hookData;
    if (type == 0) {
        Hu3DParticleBlendModeSet(modelId, 1);
    } else {
        Hu3DParticleBlendModeSet(modelId, 2);
    }
    Hu3DModelLayerSet(modelId, 2);
    Hu3DModelPosSet(modelId, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(modelId, 100);
    Hu3DParticleHookSet(modelId, fn_1_26558);
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i].time, 0, 72);
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = 1;
    }
}

void fn_1_26438(float x, float y, float z, s32 no, float rotZ)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particleP;
    s32 i;
    s16 modelId;
    HuVecF ofs;

    modelId = lbl_1_bss_182A[no];
    Hu3DModelRotSet(modelId, 0.0f, rotZ, 0.0f);
    Hu3DModelPosSet(modelId, x, y, z);
    particleP = Hu3DData[modelId].hookData;
    data = particleP->data;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

void fn_1_26558(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float dir;
    float dist;
    s32 sp8;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            dir = 2.0f * frandf();
            dist = frandf();
            sp8 = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 8.0 * (dist * sin(M_PI * dir));
            data->vel.y = 8.0 * (dist * cos(M_PI * dir));
            data->vel.z = 0.0f;
            data->pos.x += 20.0 * (dist * sin(M_PI * dir));
            data->pos.y += 20.0 * (dist * cos(M_PI * dir));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 40;
        }
        if (data->time == 1) {
            alpha = data->color.a - 6;
            data->pos.y += data->vel.y;
            data->parManId++;
            data->pos.x += data->vel.x;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}
