#include "game/object.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/window.h"
#include "game/sprite.h"
#include "game/memory.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/process.h"
#include "math.h"
#include "humath.h"

#include "datadir_enum.h"
#include "datanum/saf.h"
#include "datanum/effect.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

void HuLoadProcStart(void (*func)(void));
void HuDataDirCloseAll(void);
double exp(double x);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

typedef struct SafWave_s {
    /* 0x000 */ HU3D_MODELID mdlId;
    /* 0x004 */ void *texBuf;
    /* 0x008 */ ANIMDATA *anim1;
    /* 0x00C */ ANIMDATA *anim2;
    /* 0x010 */ float scroll;
    /* 0x014 */ float waveX[32];
    /* 0x094 */ float amp[32];
    /* 0x114 */ float radius[32];
} SAF_WAVE; /* size 0x194 */

static s32 lbl_1_data_0 = 100;

/* CodeWarrior emits .bss in reverse definition order. */
OMOBJ *lbl_1_bss_4C0;
OMOBJ *lbl_1_bss_4BC;
u32 lbl_1_bss_49C[8];
u32 lbl_1_bss_1BC[184];
OMOBJMAN *lbl_1_bss_1B8;
HU3D_LIGHTID lbl_1_bss_1B4;
void *lbl_1_bss_1B0;
void *lbl_1_bss_1AC;
u32 lbl_1_bss_1A8;
void *lbl_1_bss_1A4;
void *lbl_1_bss_1A0;
void *lbl_1_bss_19C;
u16 *lbl_1_bss_198;
SAF_WAVE lbl_1_bss_4;
float lbl_1_bss_0;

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

void fn_1_B30(OMOBJ *obj);
void fn_1_3AC(void);
void fn_1_6E0(void);
void fn_1_1754(void);
void fn_1_17C4(float a, float b, float c);
void fn_1_22C4(void);
void fn_1_2380(void);
void fn_1_301C(void);
void fn_1_33FC(void);
void fn_1_3A24(void);
void fn_1_3BB0(void);
void fn_1_4114(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material);

void ObjectSetup(void)
{
    float a;
    float b;
    double c;
    OSReport("******* Motion Check ObjectSetup *********\n");
    lbl_1_bss_1B8 = omInitObjMan(50, 8192);
    CRot.x = -20;
    CRot.y = 0;
    CRot.z = 0;
    Center.x = 0;
    Center.y = 100;
    Center.z = 0;
    CZoom = 400;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45, 20, 1500, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    lbl_1_bss_4BC = omAddOutViewObj(lbl_1_bss_1B8);
    lbl_1_bss_4C0 = omAddObj(lbl_1_bss_1B8, 0, 64, 0, fn_1_B30);
    HuPrcChildCreate(fn_1_3AC, 100, 12288, 0, lbl_1_bss_1B8);
    lbl_1_bss_1B4 = Hu3DGLightCreate(200, 1000, 1000, -0.2f, -1, -1, 255, 255, 255);
    Hu3DAmbColorSet(1.5f, 1.5f, 1.5f);
    Hu3DGLightInfinitytSet(lbl_1_bss_1B4);
    HuWinInit(0);
    a = 128.0f;
    b = 1024.0f;
    c = (double)a + b;
    OSReport(">>>>>>%f\n", c);
}

void fn_1_3AC(void)
{
    float unused = 0;
    HUWINID winId;
    HuLoadProcStart(fn_1_6E0);
    HuPrcVSleep();
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 20);
    WipeWait();
    {
        char insertMes1[] = "100";
        char insertMes2[] = "1";
        winId = HuWinCreate(20, 100, 530, 100, 0);
        HuWinAttrSet(winId, 0x800);
        HuWinInsertMesSet(winId, (u32)insertMes1, 0);
        HuWinInsertMesSet(winId, (u32)insertMes2, 1);
        HuWinMesSet(winId, 0x1C0042);
        HuWinMesWait(winId);
        while (!(HuPadBtnDown[0] & PAD_BUTTON_START)) {
            if (HuPadBtnDown[0] & PAD_BUTTON_LEFT) {
                WipeCreate(WIPE_MODE_OUT, 0x82, 60);
                WipeWait();
                HuPrcSleep(30);
                WipeCreate(WIPE_MODE_IN, 0x82, 60);
                WipeWait();
            } else if (HuPadBtnDown[0] & PAD_BUTTON_RIGHT) {
                WipeCreate(WIPE_MODE_OUT, 0x83, 60);
                WipeWait();
                HuPrcSleep(30);
                WipeCreate(WIPE_MODE_IN, 0x83, 60);
                WipeWait();
            } else if (HuPadBtnDown[0] & PAD_BUTTON_UP) {
                WipeCreate(WIPE_MODE_OUT, 0x84, 60);
                WipeWait();
                HuPrcSleep(30);
                WipeCreate(WIPE_MODE_IN, 0x84, 60);
                WipeWait();
            } else if (HuPadBtnDown[0] & PAD_BUTTON_DOWN) {
                WipeCreate(WIPE_MODE_OUT, 0x88, 60);
                WipeWait();
                HuPrcSleep(30);
                WipeCreate(WIPE_MODE_IN, 0x88, 60);
                WipeWait();
            }
            HuPrcVSleep();
        }
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
        WipeWait();
        omOvlReturnEx(1, 1);
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
}

void fn_1_6E0(void)
{
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    HU3D_MODELID mdlId;
    Hu3DShadowCreate(30, 20, 2000);
    pos.x = 200;
    pos.y = 1000;
    pos.z = 200;
    up.y = 1;
    up.x = up.z = 0;
    target.x = target.y = target.z = 0;
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowTPLvlSet(0.6f);
    mdlId = Hu3DModelCreateData(SAF_HSF_test);
    Hu3DModelPosSet(mdlId, 0, 0, 0);
    Hu3DModelShadowMapSet(mdlId);
    mdlId = Hu3DModelCreateData(SAF_HSF_car);
    Hu3DModelPosSet(mdlId, 0, 0, 0);
    Hu3DModelScaleSet(mdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelShadowSet(mdlId);
    mdlId = Hu3DModelCreateData(SAF_HSF_car);
    Hu3DModelPosSet(mdlId, 0, 0, -150);
    Hu3DModelScaleSet(mdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelShadowSet(mdlId);
    mdlId = Hu3DModelCreateData(SAF_HSF_car);
    Hu3DModelPosSet(mdlId, 0, 0, 150);
    Hu3DModelScaleSet(mdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelShadowSet(mdlId);
    fn_1_3A24();
    HuMemHeapDump(HuMemHeapPtrGet(HEAP_DVD), -1);
    HuDataDirCloseAll();
    HuMemHeapDump(HuMemHeapPtrGet(HEAP_DVD), -1);
    HuDataDirRead(DATA_mario);
    lbl_1_bss_1AC = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_Z24X8, GX_FALSE, 0), HU_MEMNUM_OVL);
    fn_1_1754();
    fn_1_22C4();
    fn_1_33FC();
    Hu3DModelDebug();
}

void fn_1_9EC(HSF_OBJECT *obj, HSF_TRANSFORM *transform, Mtx *prev, Mtx *curr)
{
    Mtx mtx;
    PSMTXScale(mtx, transform->scale.x, transform->scale.y, transform->scale.z);
    mtxRotCat(mtx, 3.0f + transform->rot.x, transform->rot.y, transform->rot.z);
    mtxTransCat(mtx, transform->pos.x, transform->pos.y + 3.0 * HuSin(lbl_1_bss_0), transform->pos.z);
    PSMTXConcat(*prev, mtx, *curr);
    lbl_1_bss_0 += 3.0f;
    if (lbl_1_bss_0 > 360.0f) {
        lbl_1_bss_0 -= 360.0f;
    }
}

void fn_1_B30(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;
    float rotZ;
    s8 stickPos;
    
    if(HuPadBtnDown[0] & PAD_BUTTON_START) {
        if(lbl_1_bss_49C) {
            HuPrcKill((HUPROCESS *)lbl_1_bss_49C);
        }
        omOvlReturn(1);
        return;
    }
    CRot.x += HuPadStkY[0]/20;
    CRot.y += HuPadStkX[0]/20;
    CZoom += HuPadTrigL[0]/2;
    CZoom -= HuPadTrigR[0]/2;
    pos.x = Center.x + (CZoom * (HuSin(CRot.y) * HuCos(CRot.x)));
    pos.y = (Center.y + (CZoom * -HuSin(CRot.x)));
    pos.z = (Center.z + (CZoom * (HuCos(CRot.y) * HuCos(CRot.x))));
    offset.x = Center.x - pos.x;
    offset.y = Center.y - pos.y;
    offset.z = Center.z - pos.z;
    dir.x = (HuSin(CRot.y) * HuSin(CRot.x));
    dir.y = HuCos(CRot.x);
    dir.z = (HuCos(CRot.y) * HuSin(CRot.x));
    rotZ = CRot.z;
    yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
        + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
        + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

    yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
        + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
        + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

    yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
        + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
        + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));
    VECCrossProduct(&dir, &offset, &offset);
    VECNormalize(&offset, &offset);
    stickPos = (HuPadSubStkX[0] & 0xF8);
    if (stickPos != 0) {
        Center.x += 0.05f * (offset.x * stickPos);
        Center.y += 0.05f * (offset.y * stickPos);
        Center.z += 0.05f * (offset.z * stickPos);
    }
    VECNormalize(&yOfs, &offset);
    stickPos = -(HuPadSubStkY[0] & 0xF8);
    if (stickPos != 0) {
        Center.x += 0.05f * (offset.x * stickPos);
        Center.y += 0.05f * (offset.y * stickPos);
        Center.z += 0.05f * (offset.z * stickPos);
    }
}

void fn_1_16C0(void)
{
    if (!(HuPadBtn[0] & PAD_BUTTON_B)) {
        if (HuPadBtn[0] & PAD_BUTTON_A) {
            fn_1_2380();
        }
        fn_1_17C4(200, 300, 400);
        if (HuPadBtn[0] & PAD_BUTTON_A) {
            fn_1_301C();
        }
    }
}

void fn_1_1754(void)
{
    u32 size = GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_TRUE, 1);
    lbl_1_bss_1A4 = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    DCInvalidateRange(lbl_1_bss_1A4, size);
}

void fn_1_17C4(float a, float b, float c)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx44 proj;
    Mtx view;
    GXTexObj texObj;
    HuVecF pos;
    HuVecF target;
    HuVecF up;
    float z;

    C_MTXPerspective(proj, cameraP->fov, cameraP->aspect, cameraP->near, cameraP->far);
    GXSetProjection(proj, GX_PERSPECTIVE);
    GXSetViewport(cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH, cameraP->viewportNear, cameraP->viewportFar);
    GXSetScissor(cameraP->scissorX, cameraP->scissorY, cameraP->scissorW, cameraP->scissorH);
    pos.x = pos.y = pos.z = 0;
    target.x = target.y = 0;
    target.z = -100;
    up.x = up.z = 0;
    up.y = 1;
    C_MTXLookAt(view, &pos, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    if (-1.0f != c) {
        Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 1, lbl_1_bss_1A4);
        GXInitTexObj(&texObj, lbl_1_bss_1A4, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXPixModeSync();
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        z = c;
        pos.x = pos.y = z * HuTan(cameraP->fov / 2.0f);
        pos.x *= 1.2f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-pos.x, pos.y, -z);
        GXTexCoord2f32(0, 0);
        GXPosition3f32(pos.x, pos.y, -z);
        GXTexCoord2f32(1, 0);
        GXPosition3f32(pos.x, -pos.y, -z);
        GXTexCoord2f32(1, 1);
        GXPosition3f32(-pos.x, -pos.y, -z);
        GXTexCoord2f32(0, 1);
        GXEnd();
    }
    if (-1.0f != b) {
        Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 1, lbl_1_bss_1A4);
        GXInitTexObj(&texObj, lbl_1_bss_1A4, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXPixModeSync();
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        z = b;
        pos.x = pos.y = z * HuTan(cameraP->fov / 2.0f);
        pos.x *= 1.2f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-pos.x, pos.y, -z);
        GXTexCoord2f32(0, 0);
        GXPosition3f32(pos.x, pos.y, -z);
        GXTexCoord2f32(1, 0);
        GXPosition3f32(pos.x, -pos.y, -z);
        GXTexCoord2f32(1, 1);
        GXPosition3f32(-pos.x, -pos.y, -z);
        GXTexCoord2f32(0, 1);
        GXEnd();
    }
    if (-1.0f != a) {
        Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 1, lbl_1_bss_1A4);
        GXInitTexObj(&texObj, lbl_1_bss_1A4, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXPixModeSync();
        GXLoadTexObj(&texObj, GX_TEXMAP0);
        z = a;
        pos.x = pos.y = z * HuTan(cameraP->fov / 2.0f);
        pos.x *= 1.2f;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-pos.x, pos.y, -z);
        GXTexCoord2f32(0, 0);
        GXPosition3f32(pos.x, pos.y, -z);
        GXTexCoord2f32(1, 0);
        GXPosition3f32(pos.x, -pos.y, -z);
        GXTexCoord2f32(1, 1);
        GXPosition3f32(-pos.x, -pos.y, -z);
        GXTexCoord2f32(0, 1);
        GXEnd();
    }
}

void fn_1_22C4(void)
{
    u32 size = GXGetTexBufferSize(640, 480, GX_TF_I8, GX_TRUE, 1);
    lbl_1_bss_1A0 = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    DCInvalidateRange(lbl_1_bss_1A4, size);
    size = GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0);
    lbl_1_bss_1B0 = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    DCInvalidateRange(lbl_1_bss_1A4, size);
}


void fn_1_2380(void)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx44 proj;
    Mtx mtx;
    GXTexObj texObj;
    GXColor color;
    s16 i;
    float ofs;

    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_I8, 1, lbl_1_bss_1A0);
    Hu3DFbCopyExec(0, 0, 200, 150, GX_TF_RGB565, 0, lbl_1_bss_1B0);
    C_MTXOrtho(proj, 0, 480, 0, 640, 0, 8000);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetScissor(0, 0, 200, 150);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP_NULL, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0, 0, 0);
    GXTexCoord2f32(0, 0);
    GXPosition3f32(200, 0, 0);
    GXTexCoord2f32(1, 0);
    GXPosition3f32(200, 150, 0);
    GXTexCoord2f32(1, 1);
    GXPosition3f32(0, 150, 0);
    GXTexCoord2f32(0, 1);
    GXEnd();
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    color.r = color.g = color.b = 0x18;
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetAlphaCompare(GX_GEQUAL, 0xE0, GX_AOP_OR, GX_GEQUAL, 0xE0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXInitTexObj(&texObj, lbl_1_bss_1A0, 320, 240, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXPixModeSync();
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    for (i = -7; i < 7; i++) {
        color.r = color.g = color.b = 16.0 + 192.0 * (1.0 - ((i < 0) ? -i : i) / 7.0f);
        GXSetTevColor(GX_TEVREG0, color);
        ofs = i;
        GXBegin(GX_QUADS, GX_VTXFMT0, 8);
        GXPosition3f32(ofs, ofs, 0);
        GXTexCoord2f32(0, 0);
        GXPosition3f32(200 + ofs, ofs, 0);
        GXTexCoord2f32(1, 0);
        GXPosition3f32(200 + ofs, 150 + ofs, 0);
        GXTexCoord2f32(1, 1);
        GXPosition3f32(ofs, 150 + ofs, 0);
        GXTexCoord2f32(0, 1);
        GXPosition3f32(ofs, -ofs, 0);
        GXTexCoord2f32(0, 0);
        GXPosition3f32(200 + ofs, -ofs, 0);
        GXTexCoord2f32(1, 0);
        GXPosition3f32(200 + ofs, 150 - ofs, 0);
        GXTexCoord2f32(1, 1);
        GXPosition3f32(ofs, 150 - ofs, 0);
        GXTexCoord2f32(0, 1);
        GXEnd();
    }
    Hu3DFbCopyExec(0, 0, 200, 150, GX_TF_I8, 0, lbl_1_bss_1A0);
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXInitTexObj(&texObj, lbl_1_bss_1B0, 200, 150, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0, 0, 0);
    GXTexCoord2f32(0, 0);
    GXPosition3f32(200, 0, 0);
    GXTexCoord2f32(1, 0);
    GXPosition3f32(200, 150, 0);
    GXTexCoord2f32(1, 1);
    GXPosition3f32(0, 150, 0);
    GXTexCoord2f32(0, 1);
    GXEnd();
    GXSetScissor(cameraP->scissorX, cameraP->scissorY, cameraP->scissorW, cameraP->scissorH);
}

void fn_1_301C(void)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    Mtx44 proj;
    Mtx mtx;
    GXTexObj texObj;

    C_MTXOrtho(proj, 0, 480, 0, 640, 0, 8000);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXInitTexObj(&texObj, lbl_1_bss_1A0, 200, 150, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXPixModeSync();
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0, 0, 0);
    GXTexCoord2f32(0, 0);
    GXPosition3f32(640, 0, 0);
    GXTexCoord2f32(1, 0);
    GXPosition3f32(640, 480, 0);
    GXTexCoord2f32(1, 1);
    GXPosition3f32(0, 480, 0);
    GXTexCoord2f32(0, 1);
    GXEnd();
}

void fn_1_33FC(void)
{
    s16 i;
    u32 size;
    float t;
    u8 val;

    size = GXGetTexBufferSize(640, 480, GX_TF_Z8, GX_FALSE, 0);
    lbl_1_bss_19C = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    DCInvalidateRange(lbl_1_bss_19C, size);
    size = 0x200;
    lbl_1_bss_198 = HuMemDirectMallocNum(HEAP_MODEL, size, HU_MEMNUM_OVL);
    for (i = 0; i < 240; i++) {
        lbl_1_bss_198[i] = 0;
    }
    for (i = 240; i < 256; i++) {
        t = 1.0 - (i - 240) / 15.0f;
        val = 255.0 * exp(-8.0f * t * log(2.0));
        lbl_1_bss_198[i] = (val << 8) | val;
    }
    DCFlushRange(lbl_1_bss_198, size);
}

void fn_1_35CC(void)
{
    Mtx44 proj;
    Mtx mtx;
    GXTexObj texObj;
    GXTlutObj tlutObj;

    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_Z8, 0, lbl_1_bss_19C);
    C_MTXOrtho(proj, 0, 480, 0, 640, 0, 8000);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXInitTlutObj(&tlutObj, lbl_1_bss_198, GX_TL_IA8, 256);
    GXLoadTlut(&tlutObj, GX_TLUT0);
    GXInitTexObjCI(&texObj, lbl_1_bss_19C, 640, 480, GX_TF_C8, GX_CLAMP, GX_CLAMP, GX_FALSE, GX_TLUT0);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0, 0, 0, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXPixModeSync();
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCCLR, GX_LO_NOOP);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0, 0, 0);
    GXTexCoord2f32(0, 0);
    GXPosition3f32(640, 0, 0);
    GXTexCoord2f32(1, 0);
    GXPosition3f32(640, 480, 0);
    GXTexCoord2f32(1, 1);
    GXPosition3f32(0, 480, 0);
    GXTexCoord2f32(0, 1);
    GXEnd();
}

void fn_1_3A24(void)
{
    lbl_1_bss_4.mdlId = Hu3DModelCreateData(SAF_HSF_m602bow);
    Hu3DModelLayerSet(lbl_1_bss_4.mdlId, 1);
    Hu3DModelPosSet(lbl_1_bss_4.mdlId, 0, 130, 0);
    Hu3DModelScaleSet(lbl_1_bss_4.mdlId, 0.2f, 0.2f, 0.2f);
    Hu3DModelMatHookSet(lbl_1_bss_4.mdlId, fn_1_4114);
    lbl_1_bss_4.texBuf = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_4.anim1 = HuSprAnimDataRead(EFFECT_ANM_water_bump);
    lbl_1_bss_4.anim2 = HuSprAnimDataRead(SAF_ANM_car_reflect);
    lbl_1_bss_4.scroll = 0;
    HuPrcChildCreate(fn_1_3BB0, 100, 0x3000, 0, lbl_1_bss_1B8);
}

float lbl_1_data_3C[2][3] = {
    { 0.05f, 0, 0 },
    { 0, 0.05f, 0 }
};

void fn_1_3BB0(void)
{
    s32 unused = 0;
    HuVecF pos;
    HSF_OBJECT *obj;
    HuVecF *vtx;
    HuVecF **list;
    s32 i;
    s32 j;
    s32 count;
    s32 n;
    float maxY;
    float time;
    float dist;

    obj = Hu3DModelObjPtrGet(lbl_1_bss_4.mdlId, "m625_field-grid7");
    Hu3DModelObjPosGet(lbl_1_bss_4.mdlId, "m625_field-grid7", &pos);
    for (i = 0; i < 32; i++) {
        lbl_1_bss_4.waveX[i] = -100000;
    }
    DCInvalidateRange(obj->mesh.vertex->data, obj->mesh.vertex->count * sizeof(HuVecF));
    maxY = -100000;
    vtx = obj->mesh.vertex->data;
    for (i = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (maxY < vtx->y) {
            maxY = vtx->y;
        }
    }
    vtx = obj->mesh.vertex->data;
    for (i = count = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (maxY == vtx->y) {
            count++;
        }
    }
    list = HuMemDirectMallocNum(HEAP_HEAP, count * sizeof(HuVecF *), HU_MEMNUM_OVL);
    vtx = obj->mesh.vertex->data;
    for (i = n = 0; i < obj->mesh.vertex->count; i++, vtx++) {
        if (maxY == vtx->y) {
            list[n] = vtx;
            n++;
        }
    }
    time = 0;
    while (1) {
        HuPrcVSleep();
        if (HuPadBtnDown[0] & PAD_BUTTON_A) {
            for (j = 0; j < 32; j++) {
                if (-100000 == lbl_1_bss_4.waveX[j]) {
                    lbl_1_bss_4.waveX[j] = (float)frandmod(300) - 150.0;
                    lbl_1_bss_4.amp[j] = 30;
                    lbl_1_bss_4.radius[j] = 0;
                    break;
                }
            }
        }
        for (i = 0; i < count; i++) {
            vtx = list[i];
            vtx->y = maxY + 5.0 * HuSin(2.0f * vtx->x + time);
        }
        for (i = 0; i < 32; i++) {
            if (-100000 != lbl_1_bss_4.waveX[i]) {
                for (j = 0; j < count; j++) {
                    vtx = list[j];
                    dist = lbl_1_bss_4.waveX[i] - vtx->x;
                    dist = (dist < 0) ? -dist : dist;
                    if (dist < lbl_1_bss_4.radius[i] - 50 || dist > 50 + lbl_1_bss_4.radius[i]) {
                        continue;
                    }
                    dist -= lbl_1_bss_4.radius[i];
                    vtx->y += lbl_1_bss_4.amp[i] * HuCos(90.0f * (dist / 50.0f));
                }
                lbl_1_bss_4.radius[i] += 2.0f;
                lbl_1_bss_4.amp[i] *= 0.99;
                if (lbl_1_bss_4.radius[i] > 500) {
                    lbl_1_bss_4.waveX[i] = -100000;
                }
            }
        }
        DCFlushRangeNoSync(obj->mesh.vertex->data, obj->mesh.vertex->count * sizeof(HuVecF));
        time += 2.0f;
        lbl_1_bss_4.scroll += 0.0002;
    }
}

void fn_1_4114(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    HU3D_CAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    GXColor color = { 0xA0, 0xA0, 0xFF, 0x00 };
    Mtx modelMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx invCamera;

    Hu3DFbCopyExec(0, 0, 640, 480, GX_TF_RGB565, 0, lbl_1_bss_4.texBuf);
    GXPixModeSync();
    Hu3DTexLoad(lbl_1_bss_4.texBuf, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, TRUE, GX_TEXMAP0);
    HuSprTexLoad(lbl_1_bss_4.anim1, 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(lbl_1_bss_4.anim2, 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    C_MTXLightPerspective(lightMtx, cameraP->fov, cameraP->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXInverse(Hu3DCameraMtx, invCamera);
    PSMTXConcat(invCamera, drawObj->matrix, modelMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, modelMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_C0, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXIdentity(texMtx);
    mtxTransCat(texMtx, lbl_1_bss_4.scroll, 0, 0);
    mtxScaleCat(texMtx, 0.2f, 0.2f, 0.2f);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, lbl_1_data_3C, -1);
    GXSetNumIndStages(1);
    GXSetNumTexGens(3);
    GXSetNumTevStages(2);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
}
