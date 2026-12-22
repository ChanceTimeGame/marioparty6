/* @@HEAD@@ */
#include "REL/m606Dll/m606.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
M606_ENEMY lbl_1_bss_A168[4][19];
M606_SE lbl_1_bss_A118[10];
OMOBJ *lbl_1_bss_A114;
OMOBJ *lbl_1_bss_A110;
OMOBJ *lbl_1_bss_A100[4];
OMOBJ *lbl_1_bss_A0FC;
MGPLAYER *lbl_1_bss_A0EC[4];
s32 lbl_1_bss_A0E8;
OMOBJMAN *lbl_1_bss_A0E4;
s16 lbl_1_bss_A0E0;
s32 lbl_1_bss_A0DC;
s32 lbl_1_bss_A0C8[5];
MGPLAYER_MODE_FUNC lbl_1_bss_A060[26];
s32 lbl_1_bss_40[0x2808];
s32 lbl_1_bss_3C;
float lbl_1_bss_34[2];
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
s32 lbl_1_bss_1C;
s32 lbl_1_bss_18;
s32 lbl_1_bss_14;
MGTIMER *lbl_1_bss_8[3];
MGTIMER *lbl_1_bss_4;
s32 lbl_1_bss_0;

s32 lbl_1_data_0[4] = { 0 };
s32 lbl_1_data_10[4] = { 0 };
s32 lbl_1_data_20[4] = { 0 };
s16 lbl_1_data_30 = -1;
s32 lbl_1_data_34 = -1;
s32 lbl_1_data_38 = -1;
s32 lbl_1_data_3C = -1;
s32 lbl_1_data_40 = -1;
MGTIMER *lbl_1_data_44[4] = { NULL };
s32 lbl_1_data_54 = 1;
s32 lbl_1_data_58 = 300;
s32 lbl_1_data_5C = 3600;
MGSEQ_PARAM lbl_1_data_60 = {
    0,
    0,
    fn_1_FF2C,
    fn_1_B1C4,
    fn_1_B1C8,
    fn_1_B1CC,
    fn_1_B1D0,
    fn_1_B1D4,
    fn_1_B1D8,
    fn_1_B1DC,
    fn_1_10078,
};
u8 lbl_1_data_88[14] = { 0x00, 0x00, 0x18, 0x5A, 0x1E, 0x00, 0x12, 0x2A, 0x60, 0x1E, 0x2A, 0x1E, 0x1E, 0x1E };
char lbl_1_data_96[] = "%f,%f,%f";
char lbl_1_data_9F[] = "%f";
HuVecF lbl_1_data_A4 = { 0.0f, 5000.0f, 0.0f };
HuVecF lbl_1_data_B0 = { 0.2f, -1.0f, -0.5f };
HuVecF lbl_1_data_BC = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_C8 = { 255, 255, 255, 255 };
GXColor lbl_1_data_CC = { 192, 192, 255, 255 };
GXColor lbl_1_data_D0 = { 118, 128, 118, 255 };
float lbl_1_data_D4[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
float lbl_1_data_E4[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
s32 lbl_1_data_F4[4] = { 0 };
s32 lbl_1_data_104[4] = { 0 };
s32 lbl_1_data_114[8] = { -1 };
s32 lbl_1_data_134[8] = { 0 };

/* @@PART1@@ */
float fn_1_0(float x, float y)
{
    return sqrtf(x * x + y * y);
}

void fn_1_134(float *x, float *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

void fn_1_2DC(s32 *x, s32 *y, float max)
{
    float len = fn_1_0(*x, *y);
    if (len > max) {
        *x = max * (*x / len);
        *y = max * (*y / len);
    }
}

const s32 lbl_1_rodata_30[4] = { 1, 2, 4, 8 };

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


const M606_PLACE lbl_1_rodata_40[8][12] = {
    {
        { 2.0f, 0.0f, -200.0f, -1225.0f, -200.0f, -580.0f },
        { 2.0f, 0.0f, 200.0f, -1225.0f, 200.0f, -580.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 1.0f, 0.0f, -978.0f, -542.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -705.0f, -650.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -670.0f, -410.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -640.0f, -900.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -425.0f, -665.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 2.0f, 0.0f, -1240.0f, -142.0f, -590.0f, -142.0f },
        { 2.0f, 0.0f, -1240.0f, 47.0f, -590.0f, 47.0f },
        { 2.0f, 0.0f, -1240.0f, 220.0f, -580.0f, 220.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 2.0f, 0.0f, -970.0f, 770.0f, -510.0f, 335.0f },
        { 2.0f, 0.0f, -850.0f, 902.0f, -400.0f, 450.0f },
        { 2.0f, 0.0f, -705.0f, 1032.0f, -270.0f, 595.0f },
        { 1.0f, 0.0f, -945.0f, 525.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -560.0f, 373.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, -340.0f, 640.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 3.0f, 0.0f, 215.0f, 1085.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, -100.0f, 725.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, 50.0f, 940.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, 260.0f, 1060.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 2.0f, 0.0f, 380.0f, 460.0f, 660.0f, 1070.0f },
        { 2.0f, 0.0f, 380.0f, 460.0f, 660.0f, 1070.0f },
        { 2.0f, 0.0f, 455.0f, 415.0f, 865.0f, 855.0f },
        { 2.0f, 0.0f, 455.0f, 415.0f, 865.0f, 855.0f },
        { 2.0f, 0.0f, 520.0f, 370.0f, 1115.0f, 615.0f },
        { 2.0f, 0.0f, 520.0f, 370.0f, 1115.0f, 615.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 2.0f, 0.0f, 600.0f, -210.0f, 1210.0f, -210.0f },
        { 2.0f, 0.0f, 665.0f, -90.0f, 1105.0f, -90.0f },
        { 2.0f, 0.0f, 600.0f, 40.0f, 1210.0f, 40.0f },
        { 2.0f, 0.0f, 603.0f, 68.0f, 1210.0f, 253.0f },
        { 1.0f, 0.0f, 657.0f, -90.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 1110.0f, -90.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 750.0f, 227.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 1050.0f, 325.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
    {
        { 3.0f, 0.0f, 425.0f, -785.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, 678.0f, -520.0f, 0.0f, 0.0f },
        { 3.0f, 0.0f, 845.0f, -450.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 545.0f, -890.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 525.0f, -510.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 865.0f, -592.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
    },
};

void fn_1_5CC(void)
{
    HuVecF pos;
    HuVecF center;
    HuVecF up;
    float rx;
    float ry;
    float rz;
    s16 i;

    for (i = 0; i < 4; i++) {
        CZoomM[i] += 25.0 * (((HuPadBtn[0] & PAD_BUTTON_X) != 0) - ((HuPadBtn[0] & PAD_BUTTON_Y) != 0));
        CRotM[i].y += HuPadSubStkX[0] / 32.0;
        CRotM[i].x += HuPadSubStkY[0] / -32.0;
        if (i == -1) {
            fontcolor = 15;
            print8(64, 392, 2.0f, lbl_1_data_96, CenterM[i].x, CenterM[i].y, CenterM[i].z);
            print8(64, 408, 2.0f, lbl_1_data_96, CRotM[i].x, CRotM[i].y, CRotM[i].z);
            print8(64, 424, 2.0f, lbl_1_data_9F, CZoomM[i]);
        }
        rx = CRotM[i].x;
        ry = CRotM[i].y;
        rz = CRotM[i].z;
        pos.x = CenterM[i].x + CZoomM[i] * (sin(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
        pos.y = CenterM[i].y + CZoomM[i] * -sin(M_PI * rx / 180.0);
        pos.z = CenterM[i].z + CZoomM[i] * (cos(M_PI * ry / 180.0) * cos(M_PI * rx / 180.0));
        center.x = CenterM[i].x;
        center.y = CenterM[i].y;
        center.z = CenterM[i].z;
        up.x = sin(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
        up.y = cos(M_PI * rx / 180.0);
        up.z = cos(M_PI * ry / 180.0) * sin(M_PI * rx / 180.0);
    }
}

void fn_1_BD0(HU3D_MODEL *modelP, Mtx *mtx)
{
    Mtx modelview;
    Mtx proj;
    s32 color = 0;

    if (lbl_1_bss_24) {
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        GXSetZCompLoc(GX_FALSE);
        GXSetScissor(0, 0, 640, 480);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        C_MTXOrtho(proj, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(modelview);
        GXLoadPosMtxImm(modelview, GX_PNMTX0);
        color = 255;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, 0.0f);
        GXColor4u8(color, color, color, lbl_1_bss_24);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(1.0f, 0.0f, 0.0f);
        GXColor4u8(color, color, color, lbl_1_bss_24);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(1.0f, 1.0f, 0.0f);
        GXColor4u8(color, color, color, lbl_1_bss_24);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(0.0f, 1.0f, 0.0f);
        GXColor4u8(color, color, color, lbl_1_bss_24);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

/* Shadows under the players and the enemies, and the glow of those hit (Hu3DHookFuncCreate) */
void fn_1_112C(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 alpha;
    s32 j;
    s32 k;
    float size;
    HU3D_MODEL *effP;
    s32 mode;

    alpha = 208;
    mode = MgSeqModeGet();
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    HuSprTexLoad(espanim[esprite[lbl_1_bss_A0C8[0]].animNo].anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    if (lbl_1_bss_18 == 0) {
        if (modelP->cameraBit & 1) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 19; j++) {
                    HU3D_MODEL *modelP2 = &Hu3DData[lbl_1_bss_A0FC->mdlId[j + (i * 19 + 126)]];

                    if (lbl_1_bss_A168[i][j].type) {
                        x = modelP2->pos.x;
                        y = 2;
                        z = modelP2->pos.z;
                        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                        GXPosition3f32(x - 50, y, z - 50);
                        GXColor4u8(0, 0, 0, alpha);
                        GXTexCoord2f32(0.0f, 0.0f);
                        GXPosition3f32(x + 50, y, z - 50);
                        GXColor4u8(0, 0, 0, alpha);
                        GXTexCoord2f32(1.0f, 0.0f);
                        GXPosition3f32(x + 50, y, z + 50);
                        GXColor4u8(0, 0, 0, alpha);
                        GXTexCoord2f32(1.0f, 1.0f);
                        GXPosition3f32(x - 50, y, z + 50);
                        GXColor4u8(0, 0, 0, alpha);
                        GXTexCoord2f32(0.0f, 1.0f);
                    }
                }
            }
            i = 0;
            x = lbl_1_bss_A100[i]->trans.x;
            y = 2.5f + lbl_1_bss_A100[i]->trans.y;
            z = lbl_1_bss_A100[i]->trans.z;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x - 70, y, z - 70);
            GXColor4u8(0, 0, 0, alpha);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(x + 70, y, z - 70);
            GXColor4u8(0, 0, 0, alpha);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(x + 70, y, z + 70);
            GXColor4u8(0, 0, 0, alpha);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(x - 70, y, z + 70);
            GXColor4u8(0, 0, 0, alpha);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    } else if (lbl_1_bss_2C && lbl_1_data_34 != 4) {
        if (modelP->cameraBit & 1) {
            for (i = 0; i < 4; i++) {
                x = lbl_1_bss_A100[i]->trans.x;
                y = 2.5f + lbl_1_bss_A100[i]->trans.y;
                z = lbl_1_bss_A100[i]->trans.z;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(x - 70, y, z - 70);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(x + 70, y, z - 70);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(x + 70, y, z + 70);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(x - 70, y, z + 70);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(0.0f, 1.0f);
            }
            for (i = 0; i < 2; i++) {
                HU3D_MODEL *modelP3 = &Hu3DData[lbl_1_bss_A0FC->mdlId[i + 126]];

                x = modelP3->pos.x;
                y = 2;
                z = modelP3->pos.z;
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition3f32(x - 50, y, z - 50);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(x + 50, y, z - 50);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(x + 50, y, z + 50);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(x - 50, y, z + 50);
                GXColor4u8(0, 0, 0, alpha);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            HU3D_MODEL *playerP = &Hu3DData[lbl_1_bss_A100[i]->mdlId[0]];

            if ((1 << i) & modelP->cameraBit) {
                for (k = 0; k <= lbl_1_bss_20; k++) {
                    M606_WORK *work = lbl_1_bss_A100[i]->data;
                    s32 glow[9] = { 0, 45, 90, 135, 180, 225, 255, 200, 100 };

                    size = (k == 0) ? 70 : 230;
                    if (k == 1) {
                        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
                        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO);
                        GXSetBlendMode(GX_BM_BLEND, GX_BL_DSTCLR, GX_BL_SRCALPHA, GX_LO_NOOP);
                    }
                    if (!lbl_1_bss_20 || k == (work->hitTime >= 0 && work->hitTime < 90)) {
                        if ((playerP->attr & HU3D_ATTR_DISPOFF) == 0) {
                            if (k == 1) {
                                effP = &Hu3DData[lbl_1_bss_A0FC->mdlId[i + 44]];
                            }
                            x = lbl_1_bss_A100[i]->trans.x;
                            y = 2.5f + lbl_1_bss_A100[i]->trans.y;
                            z = lbl_1_bss_A100[i]->trans.z;
                            alpha = (k == 0) ? 208 : glow[(s32)effP->motWork.time % 9];
                            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                            GXPosition3f32(x - size, y, z - size);
                            GXColor4u8(0, 0, 0, alpha);
                            GXTexCoord2f32(0.0f, 0.0f);
                            GXPosition3f32(x + size, y, z - size);
                            GXColor4u8(0, 0, 0, alpha);
                            GXTexCoord2f32(1.0f, 0.0f);
                            GXPosition3f32(x + size, y, z + size);
                            GXColor4u8(0, 0, 0, alpha);
                            GXTexCoord2f32(1.0f, 1.0f);
                            GXPosition3f32(x - size, y, z + size);
                            GXColor4u8(0, 0, 0, alpha);
                            GXTexCoord2f32(0.0f, 1.0f);
                        }
                    }
                    size = (k == 0) ? 50 : 210;
                    for (j = 0; j < 19; j++) {
                        if (lbl_1_bss_A168[i][j].type) {
                            if (!lbl_1_bss_20 || k == (lbl_1_bss_A168[i][j].state == 2 && lbl_1_bss_A168[i][j].unk54 && lbl_1_bss_A168[i][j].effectNo != -1)) {
                                if (k == 1) {
                                    effP = &Hu3DData[lbl_1_bss_A0FC->mdlId[i + (lbl_1_bss_A168[i][j].effectNo * 4 + 48)]];
                                }
                                x = lbl_1_bss_A168[i][j].x;
                                y = 2;
                                z = lbl_1_bss_A168[i][j].z;
                                alpha = (k == 0) ? 208 : glow[(s32)effP->motWork.time % 9];
                                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                                GXPosition3f32(x - size, y, z - size);
                                GXColor4u8(0, 0, 0, alpha);
                                GXTexCoord2f32(0.0f, 0.0f);
                                GXPosition3f32(x + size, y, z - size);
                                GXColor4u8(0, 0, 0, alpha);
                                GXTexCoord2f32(1.0f, 0.0f);
                                GXPosition3f32(x + size, y, z + size);
                                GXColor4u8(0, 0, 0, alpha);
                                GXTexCoord2f32(1.0f, 1.0f);
                                GXPosition3f32(x - size, y, z + size);
                                GXColor4u8(0, 0, 0, alpha);
                                GXTexCoord2f32(0.0f, 1.0f);
                            }
                        }
                    }
                }
            }
        }
    }
}

s32 fn_1_3144(s32 mdlId)
{
    s32 lightId = Hu3DLLightCreateV(mdlId, &lbl_1_data_A4, lbl_1_bss_20 ? &lbl_1_data_BC : &lbl_1_data_B0, lbl_1_bss_20 ? &lbl_1_data_CC : &lbl_1_data_C8);

    Hu3DLLightInfinitytSet(mdlId, lightId);
    Hu3DLLightStaticSet(mdlId, lightId, TRUE);
    return lightId;
}

/* Do the segments 1-2 and 3-4 cross? Also gives the crossing point and the side */
s32 fn_1_3210(float x1, float z1, float x2, float z2, float x3, float z3, float x4, float z4, float *outX, float *outZ, float *outSide)
{
    float dx1 = x2 - x1;
    float dz1 = z2 - z1;
    float dx2 = x4 - x3;
    float dz2 = z4 - z3;
    float t1;
    float t2;
    float det = dx2 * dz1 - dz2 * dx1;

    if (0.0f == det) {
        return FALSE;
    }
    t1 = (dx2 * (z1 - z3) - dz2 * (x1 - x3)) / -det;
    t2 = (dx1 * (z3 - z1) - dz1 * (x3 - x1)) / det;
    if (outX && outZ) {
        if (dx1 * dx1 + dz1 * dz1 >= dx2 * dx2 + dz2 * dz2) {
            *outX = x1 + dx1 * t1;
            *outZ = z1 + dz1 * t1;
        } else {
            *outX = x3 + dx2 * t2;
            *outZ = z3 + dz2 * t2;
        }
    }
    if (t1 >= 0.0f && t1 <= 1.0f && t2 >= 0.0f && t2 <= 1.0f) {
        if (outSide) {
            *outSide = dx1 * -dz2 + dz1 * dx2;
        }
        return TRUE;
    }
    return FALSE;
}

void fn_1_33E8(MGPLAYER *player)
{
    s32 subMode = player->subMode;

    lbl_1_bss_A060[0](player);
    if (subMode == 2 && player->subMode == 3) {
        player->work[2] = 1;
    }
}

void fn_1_3450(MGPLAYER *player)
{
    if (player->motNo != 10) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 0.0f, 5.0f, 0);
        player->motNo = 10;
    }
    player->actor->rotY *= 0.7;
}

void fn_1_34DC(MGPLAYER *player)
{
    if (player->motNo != 11) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[11], 0.0f, 1.0f, 0x40000001);
        player->motNo = 11;
    }
}

void fn_1_354C(MGPLAYER *player)
{
    if (player->motNo != 12) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[12], 0.0f, 1.0f, 0);
        player->motNo = 12;
    }
}

/* Player: pushed out of the enemies, computer control, and the blink after a hit */
void fn_1_35B8(OMOBJ *obj)
{
    HuVecF playerPos[4];
    s32 radius[8];
    M606_WORK *works[4];
    HuVecF pos;
    float unkD0;
    s32 unkCC;
    s32 unkC8;
    s32 no;
    float dx;
    float dz;
    s32 hit;
    float moveX;
    float moveZ;
    float absAngle;
    float tmp;
    float turnX;
    float turnZ;
    float pushX;
    float pushZ;
    float enemyX;
    float enemyZ;
    float level;
    M606_WORK *work;
    float x;
    float angle;
    float z;
    MGPLAYER *player;
    s32 stkX;
    s32 stkY;
    s32 i;

    work = obj->data;
    player = lbl_1_bss_A0EC[work->no];
    unkD0 = 0.0f;
    stkX = 0;
    stkY = 0;
    unkCC = 0;
    unkC8 = 0;
    no = work->no;
    lbl_1_bss_A0E8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    for (i = 0; i < 4; i++) {
        works[i] = lbl_1_bss_A100[i]->data;
        MgActorPosGet(lbl_1_bss_A0EC[i]->actor, &playerPos[i]);
    }
    if (lbl_1_data_34 != -1 && ((lbl_1_data_34 != 4 && lbl_1_bss_2C) || (lbl_1_data_34 == 4 && lbl_1_bss_A0E8 >= 8))) {
        if (lbl_1_bss_20) {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_D0.r, lbl_1_data_D0.g, lbl_1_data_D0.b, 0xFF);
        } else {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_C8.r, lbl_1_data_C8.g, lbl_1_data_C8.b, 0xFF);
        }
        Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
        return;
    }
    MgActorPosGet(player->actor, &pos);
    if (work->no <= 0 || work->unk24 != 3) {
        HU3D_MODEL *modelP = &Hu3DData[obj->mdlId[0]];

        obj->trans.x = pos.x;
        obj->trans.y = pos.y;
        obj->trans.z = pos.z;
        obj->rot.y = player->actor->rotY;
        obj->scale.x = modelP->scale.x;
        obj->scale.y = modelP->scale.y;
        obj->scale.z = modelP->scale.z;
    }
    for (i = 0; i < 19; i++) {
        M606_ENEMY *enemyP = &lbl_1_bss_A168[work->no][i];

        if (enemyP->x - 100.0f < pos.x && pos.x < 100.0f + enemyP->x && enemyP->z - 100.0f < pos.z && pos.z < 100.0f + enemyP->z) {
            float dist;

            dx = pos.x - enemyP->x;
            dz = pos.z - enemyP->z;
            dist = dx * dx + dz * dz;
            if (0.0f == dist) {
                dist = 0.0001f;
                dz = 0.0001f;
            }
            if (dist < 5625.0f) {
                dist = sqrtf(dist);
                pos.x = enemyP->x + 75.0f * (dx / dist);
                pos.z = enemyP->z + 75.0f * (dz / dist);
            }
        }
    }
    MgActorPosSetRaw(player->actor, &pos);
    if (lbl_1_bss_14 && work->unk6C) {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo], HuPadBtn[player->padNo]);
    } else if (lbl_1_bss_A0E8 != 5) {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo], HuPadBtn[player->padNo]);
    } else {
        if (work->padNo != -1) {
            stkX = HuPadStkX[player->padNo];
            stkY = HuPadStkY[player->padNo];
        } else {
            s32 hitWait[4] = { 140, 132, 105, 98 };
            s32 lead[4] = { 35, 31, 28, 10 };
            s32 sight[4] = { 0, 0, 1, 2 };
            s32 dif;
            s32 dir;
            s32 ofs;
            s32 sign;

            dif = (work->dif < 2 && lbl_1_bss_14 && lbl_1_bss_30 == 0) ? 2 : work->dif;
            hit = 0;
            x = pos.x;
            z = pos.z;
            {
                s32 radiusTbl[8] = { 1175, 975, 777, 1175, 777, 975, 1175, 975 };

                angle = 180.0 * (atan2(-pos.x, -pos.z) / M_PI);
                dir = (s32)((360.0f + (22.5f + angle) - ((work->pattern == 7) ? 0 : lead[(work->pattern == 3 && work->dif == 0) ? work->dif + 1 : work->dif])) / 45.0f) % 8;
                if (angle >= 22.5f && angle <= 57.5f) {
                    dir = 1;
                }
                if (work->hitTime == 1) {
                    work->comOfs = 80.0f * (rand8() / 255.0f) - 40.0f;
                }
                if (work->hitTime > hitWait[dif]) {
                    absAngle = fabs(angle + (s32)((angle < 0.0f) ? 1.0f + -1.0f * (angle / 45.0f) : -1.0f * (angle / 45.0f)) * 45);
                    ofs = (absAngle >= 22.49 && absAngle <= 22.51 && work->comSame > 75) ? 1 : 0;
                    moveX = 5.599999904632568 * ((work->comOfs + radiusTbl[dir]) * sin(M_PI * (180.0f + (22.5f + (s32)((360.0f + (22.5f + angle)) / 45.0f + ofs) % 8 * 45)) / 180.0) - x);
                    moveZ = 5.599999904632568 * ((work->comOfs + radiusTbl[dir]) * cos(M_PI * (180.0f + (22.5f + (s32)((360.0f + (22.5f + angle)) / 45.0f + ofs) % 8 * 45)) / 180.0) - z);
                    fn_1_134(&moveX, &moveZ, 56.0f);
                    x += moveX;
                    z += moveZ;
                    if (work->comSame > 240) {
                        turnX = x - pos.x;
                        turnZ = z - pos.z;
                        if (lbl_1_data_3C % 120 > 60) {
                            tmp = turnX;
                            turnX = -turnZ;
                            turnZ = turnX;
                        } else {
                            tmp = turnX;
                            turnX = turnZ;
                            turnZ = -turnX;
                        }
                        x = pos.x + 2.0f * turnX;
                        z = pos.z + 2.0f * turnZ;
                    }
                    stkX = 5.6f * (x - pos.x) / 4.0f;
                    stkY = -(s32)(5.6f * (z - pos.z) / 4.0f);
                    fn_1_2DC(&stkX, &stkY, 56.0f);
                    if (angle > -76.0f && angle < -20.0f && stkX == 0 && stkY == 0) {
                        pushX = 30.0 * -cos(M_PI * angle / 180.0);
                        pushZ = 30.0 * sin(M_PI * angle / 180.0);
                        x += pushX;
                        moveX += pushX;
                        z += pushZ;
                        moveZ += pushZ;
                    }
                    for (i = 0; i < 19; i++) {
                        M606_ENEMY *enemyP = &lbl_1_bss_A168[work->no][i];

                        if (sight[dif] == 0 || (sight[dif] == 1 && i % 2)) {
                            if (work->comEnemy != i) {
                                continue;
                            }
                        }
                        if (enemyP->type && enemyP->x - 200.0f < x && x < 200.0f + enemyP->x && enemyP->z - 200.0f < z && z < 200.0f + enemyP->z) {
                            s32 rad;
                            float dist;

                            enemyX = x - enemyP->x + 2.0f * ((enemyP->type == 2) ? enemyP->dirX * enemyP->speed : enemyP->velX);
                            enemyZ = z - enemyP->z + 2.0f * ((enemyP->type == 2) ? enemyP->dirZ * enemyP->speed : enemyP->velZ);
                            rad = (enemyP->unk54 && (enemyP->state == 1 || enemyP->state == 2)) ? 135 : 100;
                            dist = enemyX * enemyX + enemyZ * enemyZ;
                            if (0.0f == dist) {
                                dist = 1.0f;
                                enemyZ = 1.0f;
                            }
                            if (dist < rad * rad) {
                                dist = sqrtf(dist);
                                x = enemyP->x + rad * (enemyX / dist);
                                z = enemyP->z + rad * (enemyZ / dist);
                                if (work->pattern == 3 && work->comEnemy == 2 && i == 2 && pos.x <= x) {
                                    x = pos.x - 56.0f;
                                    z = pos.z;
                                }
                                hit = 1;
                                work->comTime = 0;
                            }
                        }
                    }
                }
                work->comTime++;
                stkX = 5.6f * (x - pos.x) / 4.0f;
                stkY = -(s32)(5.6f * (z - pos.z) / 4.0f);
                fn_1_2DC(&stkX, &stkY, 56.0f);
                if (angle > -76.0f && angle < -20.0f) {
                    if (work->comTurn > 0) {
                        work->comTurn--;
                        if (work->comTurn > 2) {
                            stkX = work->stkX;
                            stkY = work->stkY;
                        }
                        if (work->comTurn == 0) {
                            work->comEnemy = -1;
                        }
                    } else if ((stkX > 5 || stkX < -5 || stkY > 5 || stkY < -5) && (work->oldStkX > 5 || work->oldStkX < -5 || work->oldStkY > 5 || work->oldStkY < -5)
                        && fabs(stkX - work->oldStkX) < 3.0 && fabs(stkY - work->oldStkY) < 3.0 && (stkX * work->stkX < 0 || stkY * work->stkY < 0)
                        && stkX * work->stkX <= 0 && stkY * work->stkY <= 0) {
                        stkX = -stkX + rand8() % 4 * (rand8() % 2 * 2 - 1);
                        stkY = -stkY + rand8() % 4 * (rand8() % 2 * 2 - 1);
                        work->comTurn = rand8() % 5 + 17;
                    }
                }
                work->comSame = (stkX == work->stkX && stkY == work->stkY) ? work->comSame + 1 : 0;
                work->oldStkX = work->stkX;
                work->oldStkY = work->stkY;
                work->stkX = stkX;
                work->stkY = stkY;
            }
        }
        MgPlayerPadSet(player, stkX, stkY, HuPadBtnDown[player->padNo], HuPadBtn[player->padNo]);
    }
    if (work->hitTime >= 0 && work->hitTime < 90) {
        char *hook;
        HuVecF hookPos;

        level = (work->hitTime <= 7) ? 1.0f - work->hitTime / 7.0f : 0.0f;
        Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[work->no + 44], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(lbl_1_bss_A0FC->mdlId[work->no + 44], 2.5f, 2.5f, 2.5f);
        Hu3DModelPosSet(lbl_1_bss_A0FC->mdlId[work->no + 44], pos.x, 15.0f + pos.y, pos.z);
        if (lbl_1_bss_20) {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_D0.r * level, lbl_1_data_D0.g * level, lbl_1_data_D0.b * level, 0xFF);
        } else {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_C8.r * level, lbl_1_data_C8.g * level, lbl_1_data_C8.b * level, 0xFF);
        }
        hook = CharModelItemHookGet(work->charNo, 8, 4);
        if (hook) {
            Hu3DModelObjPosGet(obj->mdlId[0], hook, &hookPos);
            Hu3DModelPosSet(lbl_1_bss_A0FC->mdlId[work->no + 44], hookPos.x, hookPos.y, hookPos.z);
        }
    } else {
        Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[work->no + 44], HU3D_ATTR_DISPOFF);
        if (lbl_1_bss_20) {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_D0.r, lbl_1_data_D0.g, lbl_1_data_D0.b, 0xFF);
        } else {
            Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_C8.r, lbl_1_data_C8.g, lbl_1_data_C8.b, 0xFF);
        }
    }
    if (work->hitTime == 0) {
        Hu3DMotionTimeSet(lbl_1_bss_A0FC->mdlId[work->no + 44], 0.0f);
        MgPlayerModeSet(player, 11);
    }
    if (work->hitTime == 1) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[10], 6.0f, 0.0f, 0);
    }
    if (work->hitTime < 90) {
        MgPlayerPadSet(player, 0, 0, HuPadBtnDown[player->padNo], HuPadBtn[player->padNo]);
    }
    if (work->hitTime == 90) {
        CharMotionShiftSet(player->charNo, player->omObj->mtnId[0], 0.0f, 0.0f, 0x40000001);
    }
    if (work->hitTime >= 90 && work->hitTime <= 150 && work->hitTime % 2 == 0) {
        Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    }
    work->hitTime += (work->hitTime < 0x8000);
}

float fn_1_58F8(float t, float accel, float flat, float decel)
{
    float total = decel / 2.0f + (accel / 2.0f + flat);
    return (t < accel) ? ((1.0f + t) / 2.0f * t / accel / total)
        : (t < accel + flat) ? ((1.0f + accel) / 2.0f * accel / accel / total + (t - accel) / total)
        : (t < decel + (accel + flat) - 1.0f) ? (1.0f - (1.0f + (decel + (accel + flat) - t - 1.0f)) / 2.0f * (decel + (accel + flat) - 1.0f - t - 1.0f) / (decel - 1.0f) / total)
        : 1.0f;
}

/* Deal the enemies of a pattern into a player's field */
void fn_1_5ABC(s32 no, s32 pattern)
{
    M606_ENEMY *enemyP;
    s32 i;
    s32 playerNo;
    OMOBJ *obj;
    s32 first;
    s32 mdlNo;
    s32 ofs;
    s32 mode;
    float len;
    float ofsX;
    float ofsZ;
    float angle;

    obj = lbl_1_bss_A0FC;
    mode = MgSeqModeGet();
    first = lbl_1_data_0[no];
    for (i = 0; i < 12; i++) {
        enemyP = &lbl_1_bss_A168[no][lbl_1_data_0[no]];
        if (0.0f == lbl_1_rodata_40[pattern][i].type) {
            break;
        }
        enemyP->type = lbl_1_rodata_40[pattern][i].type;
        enemyP->unk50 = lbl_1_rodata_40[pattern][i].unk04;
        enemyP->unk04 = 0;
        enemyP->unk3C = 0;
        enemyP->velX = enemyP->velZ = enemyP->baseX = enemyP->baseZ = enemyP->dirX = enemyP->dirZ = enemyP->speed = 0.0f;
        enemyP->pattern = pattern;
        enemyP->state = 0;
        enemyP->time = (enemyP->type == 1) ? (rand8() - 30) + 220.0f * (rand8() / 255.0f)
            : (enemyP->type == 2)          ? rand8() + 280.0f * (rand8() / 255.0f)
                                           : 60.0f;
        enemyP->unk54 = 0;
        enemyP->effectNo = -1;
        enemyP->unk5C = (mode < 5) ? (i - 7) / 5.0f + ((pattern == 0) ? 0.75f : 0.0f) : 1.0f;
        enemyP->unk5C = (enemyP->unk5C > 1.0f) ? 1.0f : enemyP->unk5C;
        switch (enemyP->type) {
            case 1:
                enemyP->x = lbl_1_rodata_40[pattern][i].x;
                enemyP->z = lbl_1_rodata_40[pattern][i].z;
                break;
            case 2:
                enemyP->baseX = lbl_1_rodata_40[pattern][i].x;
                enemyP->baseZ = lbl_1_rodata_40[pattern][i].z;
                enemyP->dirX = lbl_1_rodata_40[pattern][i].x2 - lbl_1_rodata_40[pattern][i].x;
                enemyP->dirZ = lbl_1_rodata_40[pattern][i].z2 - lbl_1_rodata_40[pattern][i].z;
                len = fn_1_0(enemyP->dirX, enemyP->dirZ);
                ofsX = 70.0f * (enemyP->dirX / len);
                ofsZ = 70.0f * (enemyP->dirZ / len);
                enemyP->baseX += ofsX;
                enemyP->baseZ += ofsZ;
                enemyP->dirX -= 2.0f * ofsX;
                enemyP->dirZ -= 2.0f * ofsZ;
                enemyP->t = rand8() / 255.0f;
                enemyP->speed = 150.0f / fn_1_0(enemyP->dirX, enemyP->dirZ) / 60.0f * ((rand8() % 2) * 2 - 1);
                enemyP->x = enemyP->baseX + enemyP->dirX * enemyP->t;
                enemyP->z = enemyP->baseZ + enemyP->dirZ * enemyP->t;
                break;
            case 3:
                enemyP->x = lbl_1_rodata_40[pattern][i].x;
                enemyP->z = lbl_1_rodata_40[pattern][i].z;
                angle = 360.0f * (rand8() / 256.0f);
                enemyP->velX = 150.0 * sin(M_PI * angle / 180.0) / 60.0;
                enemyP->velZ = 150.0 * cos(M_PI * angle / 180.0) / 60.0;
                break;
        }
        mdlNo = no * 19 + lbl_1_data_0[no];
        mdlNo += 126;
        Hu3DMotionSet(obj->mdlId[mdlNo], obj->mtnId[0]);
        Hu3DModelAttrSet(obj->mdlId[mdlNo], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(obj->mdlId[mdlNo], lbl_1_rodata_30[no]);
        Hu3DModelPosSet(obj->mdlId[mdlNo], enemyP->x, 75.0f, enemyP->z);
        Hu3DModelScaleSet(obj->mdlId[mdlNo], 0.7f, 0.7f, 0.7f);
        Hu3DMotionTimeSet(obj->mdlId[mdlNo], Hu3DMotionMaxTimeGet(obj->mdlId[mdlNo]) * rand8() / 256.0f);
        Hu3DModelAttrReset(obj->mdlId[mdlNo], HU3D_ATTR_DISPOFF);
        lbl_1_data_0[no]++;
        lbl_1_data_0[no] %= 19;
    }
    switch (pattern) {
        case 2:
            lbl_1_bss_A168[no][(first + 1) % 19].speed *= 2.0f;
            break;
        case 3:
            lbl_1_bss_A168[no][(first + rand8() % 3) % 19].speed *= 2.0f;
            break;
        case 6:
            lbl_1_bss_A168[no][first % 19].speed *= 2.0f;
            lbl_1_bss_A168[no][(first + 1) % 19].speed *= 2.0f;
            lbl_1_bss_A168[no][(first + 2) % 19].speed *= 2.0f;
            break;
        case 7:
            lbl_1_bss_A168[no][first % 19].velX *= 2.0f;
            lbl_1_bss_A168[no][first % 19].velZ *= 2.0f;
            lbl_1_bss_A168[no][(first + 1) % 19].velX *= 2.0f;
            lbl_1_bss_A168[no][(first + 1) % 19].velZ *= 2.0f;
            lbl_1_bss_A168[no][(first + 2) % 19].velX *= 2.0f;
            lbl_1_bss_A168[no][(first + 2) % 19].velZ *= 2.0f;
            break;
        case 5: {
            s32 used[6] = { 0 };

            for (i = 0; i < 3;) {
                ofs = i * 2 + rand8() % 2;
                if (used[ofs]) {
                    continue;
                }
                lbl_1_bss_A168[no][(first + ofs) % 19].speed *= 2.0f;
                i++;
            }
            for (i = 0; i < 6; i++) {
                lbl_1_bss_A168[no][(first + i) % 19].t = (i % 2 == 0) ? 0.25f : 0.75f;
            }
            break;
        }
    }
}

void fn_1_6BE0(s32 src, s32 dst)
{
    OMOBJ *obj = lbl_1_bss_A0FC;
    s32 no;
    s32 i;
    M606_ENEMY *dstP;
    M606_ENEMY *srcP;

    lbl_1_data_0[dst] = lbl_1_data_0[src];
    for (i = 0; i < 19; i++) {
        srcP = &lbl_1_bss_A168[src][i];
        dstP = &lbl_1_bss_A168[dst][i];
        memcpy(dstP, srcP, sizeof(M606_ENEMY));
        no = i + (dst * 19 + 126);
        if (dstP->type == 0) {
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            continue;
        }
        Hu3DMotionSet(obj->mdlId[no], obj->mtnId[0]);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[dst]);
        Hu3DModelPosSet(obj->mdlId[no], dstP->x, 75.0f, dstP->z);
        Hu3DModelScaleSet(obj->mdlId[no], 0.7f, 0.7f, 0.7f);
        Hu3DMotionTimeSet(obj->mdlId[no], Hu3DMotionTimeGet(obj->mdlId[i + (src * 19 + 126)]));
        Hu3DModelAttrReset(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_6DBC(s32 no, s32 step, float *x, float *z)
{
    float ofs[2][2] = {
        { -385.5f, -1167.0f },
        { -188.0f, -652.0f },
    };
    s32 side = (step / 2 + 7) % 8;
    s32 row = (step + 1) % 4 / 2;
    float px;
    float pz;

    if (!x || !z) {
        return;
    }
    px = ((side >= 4) ? -1 : 1) * ofs[row][(side + 1) / 2 % 2];
    pz = ofs[row][1 - (side + 1) / 2 % 2] * ((side >= 2 && side < 6) ? -1 : 1);
    *x = px * cos(M_PI * (-no * 45) / 180.0) - pz * sin(M_PI * (-no * 45) / 180.0);
    *z = pz * cos(M_PI * (-no * 45) / 180.0) + px * sin(M_PI * (-no * 45) / 180.0);
}

/* @@PART2@@ */
/* @@END@@ */
