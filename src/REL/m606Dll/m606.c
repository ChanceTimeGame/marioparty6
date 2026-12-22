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
    float det = dx2 * dz1 - dz2 * dx1;
    float t1;
    float t2;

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
        if (outSide != 0) {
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
    M606_ENEMY *srcP;
    M606_ENEMY *dstP;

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
#define M606_SE_PUSH(no) \
    if (lbl_1_bss_A118[no].num < 3) { \
        lbl_1_bss_A118[no].num++; \
    }

void fn_1_7110(OMOBJ *obj)
{
    s32 i;
    s32 j;
    M606_ENEMY *enemy;
    float angle;
    float t;
    float u;
    float scale;
    M606_WORK *work[4];

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A100[i]->data;
    }
    lbl_1_bss_A0E8 = MgSeqModeGet();
    lbl_1_bss_0 = MgSeqFrameNoGet();
    lbl_1_data_3C++;
    lbl_1_bss_34[0] += 0.03125f;
    lbl_1_bss_34[0] -= (lbl_1_bss_34[0] >= 360.0f) ? 360 : 0;
    Hu3DModelRotSet(obj->mdlId[2], 0.0f, lbl_1_bss_34[0], 0.0f);
    if (lbl_1_bss_18 == 0 || lbl_1_bss_18 == 1) {
        s32 camera;
        float zoom[3] = { 8450.0f, 1250.0f, 2325.0f };
        float centerY[3] = { 60.0f, 75.0f, 75.0f };
        float rotX[3] = { -33.0f, -30.0f, -70.0f };
        float rotY[3] = { 0.0f, -90.0f, 0.0f };

        lbl_1_bss_1C += (lbl_1_data_3C >= 27 && lbl_1_bss_A0E8 >= 2);
        t = (lbl_1_bss_18 == 0) ? fn_1_58F8(lbl_1_bss_1C * 60 / 60.0f, 40.0f, 40.0f, 40.0f)
                                : fn_1_58F8(90.0f - lbl_1_bss_1C * 60 / 60.0f, 5.0f, 80.0f, 5.0f);
        t = (lbl_1_bss_18 == 0) ? t : 1.0f - t;
        u = 1.0f - t;
        for (i = 0; i < 4; i++) {
            CZoomM[i] = u * zoom[lbl_1_bss_18] + t * zoom[lbl_1_bss_18 + 1];
            CenterM[i].x = 0.0f;
            CenterM[i].y = u * centerY[lbl_1_bss_18] + t * centerY[lbl_1_bss_18 + 1];
            CenterM[i].z = -900.0f;
            CRotM[i].x = u * rotX[lbl_1_bss_18] + t * rotX[lbl_1_bss_18 + 1];
            CRotM[i].y = u * rotY[lbl_1_bss_18] + t * rotY[lbl_1_bss_18 + 1];
            CRotM[i].z = 0.0f;
            if (lbl_1_bss_18 == 1) {
                float split = (lbl_1_bss_1C >= 30) ? (lbl_1_bss_1C - 30) / 60.0f : 0.0f;
                float full = 1.0f - split;
                s32 col = i % 2;
                s32 row = i / 2;
                s32 w = 320.0f * split;
                s32 h = 240.0f * split;
                float viewW;
                float viewH;

                scale = 0.5f + 0.5f * full;
                viewW = col ? w + 16.0f * split : 640.0f * scale + 16.0f * split;
                viewH = row ? h + 40.0f * split : 480.0f * scale + 40.0f * split;
                Hu3DCameraPerspectiveSet(lbl_1_rodata_30[i], 20.0f, 20.0f, 25000.0f,
                    1.2f * (640.0f * scale + 16.0f * split) / (480.0f * scale + 40.0f * split) / 1.3333334f);
                Hu3DCameraViewportSet(lbl_1_rodata_30[i], col ? 640 - w - 16.0f * split : 0.0f, row ? 480 - h - 40.0f * split : 0.0f, viewW, viewH, 0.0f, 1.0f);
                Hu3DCameraScissorSet(lbl_1_rodata_30[i], (col ? 640 - w : 0) + 2, (row ? 480 - h : 0) + 2, (col ? w : 0.9999f + 640.0f * scale) - 4.0f,
                    (row ? h : 0.9999f + 480.0f * scale) - 4.0f);
            }
        }
        if (lbl_1_bss_1C >= ((lbl_1_bss_18 == 0) ? 120 : 90)) {
            lbl_1_bss_18++;
            lbl_1_bss_1C = 0;
            if (lbl_1_bss_18 == 1) {
                Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[0], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[2], HU3D_ATTR_DISPOFF);
                for (i = 0; i < 8; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[i + 36], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 28], HU3D_ATTR_DISPOFF);
                }
                fn_1_6BE0(0, 1);
                fn_1_6BE0(0, 2);
                fn_1_6BE0(0, 3);
            }
        }
        if (lbl_1_bss_18 == 0 && lbl_1_bss_1C == 60) {
            for (i = 0; i < 8; i++) {
                Hu3DModelAttrReset(obj->mdlId[i + 20], HU3D_MOTATTR_PAUSE);
            }
        }
        for (i = 0; i < 8; i++) {
            camera = (lbl_1_bss_18 == 0) ? 1 : (i <= 2 || i >= 6) ? 0xFFFF : 0;
            Hu3DModelCameraSet(obj->mdlId[i + 36], camera);
            Hu3DModelCameraSet(obj->mdlId[i + 20], camera);
            Hu3DModelCameraSet(obj->mdlId[i + 12], camera);
        }
        Hu3DModelCameraSet(obj->mdlId[0], camera);
    } else if (lbl_1_bss_18 == 2) {
        s32 mask = 16;
        s32 maskC[8] = { 0 };
        s32 maskA[8] = { 0 };
        s32 maskB[8] = { 0 };
        HuVecF pos;

        for (j = 0; j < 4; j++) {
            MgActorPosGet(lbl_1_bss_A0EC[j]->actor, &pos);
            angle = (360.0
                        + (22.5
                            + 180.0
                                * (atan2(-pos.x - 110.0 * cos(M_PI * (22.5f + lbl_1_data_F4[j] * 45) / 180.0),
                                       -pos.z + 110.0 * sin(M_PI * (22.5f + lbl_1_data_F4[j] * 45) / 180.0))
                                    / M_PI)))
                / 45.0;
            angle += (angle < 0.0f) ? 8 : (angle >= 16.0f) ? -16 : (angle >= 8.0f) ? -8 : 0;
            angle += (angle < lbl_1_data_F4[j]) ? 8 : 0;
            if (lbl_1_data_F4[j] - 1.5f < angle && angle < 0.5f + lbl_1_data_F4[j]) {
                mask |= 1 << j;
            }
            if (1.0f + lbl_1_data_F4[j] < angle) {
                Hu3DModelAttrReset(obj->mdlId[j + (lbl_1_data_F4[j] * 4 + 93)], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(obj->mdlId[j + (lbl_1_data_F4[j] * 4 + 93)], HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(obj->mdlId[j + (lbl_1_data_F4[j] * 4 + 93)], 0.0f);
                M606_SE_PUSH(j + 1);
                Hu3DMotionTimeSet(obj->mdlId[j + ((lbl_1_data_F4[j] + 6) % 8 * 4 + 93)], 0.0f);
                Hu3DModelAttrSet(obj->mdlId[j + ((lbl_1_data_F4[j] + 6) % 8 * 4 + 93)], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(obj->mdlId[j + ((lbl_1_data_F4[j] + 6) % 8 * 4 + 93)], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(obj->mdlId[j + ((lbl_1_data_F4[j] + 2) % 8 * 4 + 93)], HU3D_ATTR_DISPOFF);
                lbl_1_data_F4[j]++;
                lbl_1_data_F4[j] %= 8;
                work[j]->unk44 += ((work[j]->pattern + 1) % 8 == 0 && work[j]->pattern == 7);
                work[j]->pattern++;
                work[j]->pattern %= 8;
                work[j]->comEnemy = -1;
                fn_1_5ABC(j, (work[j]->pattern + 1) % 8);
            }
            angle = (360.0 + (22.5 + 180.0 * (atan2(-pos.x, -pos.z) / M_PI))) / 45.0;
            angle += (angle < 0.0f) ? 8 : (angle >= 16.0f) ? -16 : (angle >= 8.0f) ? -8 : 0;
            angle += (angle < lbl_1_data_104[j]) ? 8 : 0;
            if (7.875f + lbl_1_data_104[j] > angle && lbl_1_data_104[j] + 4 < angle) {
                lbl_1_data_104[j]--;
                lbl_1_data_104[j] += (lbl_1_data_104[j] < 0) ? 8 : 0;
            } else if (1.0f + lbl_1_data_104[j] < angle && lbl_1_data_104[j] + 4 >= angle) {
                lbl_1_data_104[j]++;
                lbl_1_data_104[j] %= 8;
            }
            if (lbl_1_data_D4[j] == 1.0f && lbl_1_data_E4[j] == 1.0f) {
                lbl_1_data_D4[j] = pos.x;
                lbl_1_data_E4[j] = pos.z;
            }
            lbl_1_data_D4[j] = 0.9375f * lbl_1_data_D4[j] - 0.0625 * (900.0 * sin(M_PI * (lbl_1_data_104[j] * 45) / 180.0));
            lbl_1_data_E4[j] = 0.9375f * lbl_1_data_E4[j] - 0.0625 * (900.0 * cos(M_PI * (lbl_1_data_104[j] * 45) / 180.0));
            CenterM[j].x = 0.625f * pos.x + 0.375f * lbl_1_data_D4[j];
            CenterM[j].y = 75.0f;
            CenterM[j].z = 0.625f * pos.z + 0.375f * lbl_1_data_E4[j];
            angle = 180.0 + 180.0 * (atan2(CenterM[j].x, CenterM[j].z) / M_PI);
            angle = (angle >= 360.0f) ? angle - 360.0f : angle;
            maskA[(s32)(angle / 45.0f) % 8] |= lbl_1_rodata_30[j];
            maskA[((s32)(angle / 45.0f) + 1) % 8] |= lbl_1_rodata_30[j];
            maskA[((s32)(angle / 45.0f) + 7) % 8] |= lbl_1_rodata_30[j];
            maskB[((s32)((22.5f + (7.5f + angle)) / 45.0f) + 6) % 8] |= lbl_1_rodata_30[j];
            maskB[((s32)((22.5f + (7.5f + angle)) / 45.0f) + 7) % 8] |= lbl_1_rodata_30[j];
            maskB[(s32)((22.5f + (7.5f + angle)) / 45.0f) % 8] |= lbl_1_rodata_30[j];
            maskB[((s32)((22.5f + (7.5f + angle)) / 45.0f) + 1) % 8] |= lbl_1_rodata_30[j];
            angle += 22.5f;
            angle = ((angle >= 360.0f) ? angle - 360.0f : angle) / 45.0f;
            maskC[(s32)angle % 8] |= lbl_1_rodata_30[j];
            maskC[(s32)(1.0f + angle) % 8] |= lbl_1_rodata_30[j];
            maskC[(s32)(7.0f + angle) % 8] |= lbl_1_rodata_30[j];
        }
        for (i = 0; i < 8; i++) {
            Hu3DModelCameraSet(obj->mdlId[i + 36], maskA[i]);
            Hu3DModelCameraSet(obj->mdlId[i + 20], maskB[i]);
            Hu3DModelCameraSet(obj->mdlId[i + 12], maskC[i]);
        }
        MgActorColMapMaskSet(2, mask);
    } else if (lbl_1_bss_18 == 3) {
    }
    if (lbl_1_bss_20) {
        for (j = 0; j < 4; j++) {
        }
    }
    if (lbl_1_data_34 == -1 || lbl_1_bss_2C == 0) {
        for (j = 0; j < 4; j++) {
            s32 dispNo = -1;

            for (i = 0; i < 19; i++) {
                s32 no;

                enemy = &lbl_1_bss_A168[j][i];
                no = i + (j * 19 + 126);
                if (enemy->type != 0) {
                    if (enemy->unk3C) {
                        float velX = (enemy->type == 2) ? enemy->dirX * enemy->speed : enemy->velX;
                        float velZ = (enemy->type == 2) ? enemy->dirZ * enemy->speed : enemy->velZ;

                        if (velX * enemy->unk40 + velZ * enemy->unk44 >= 0.0f) {
                            if (enemy->type == 2) {
                                enemy->speed = -enemy->speed;
                            } else if (enemy->type == 3) {
                                HuVecF vel;
                                HuVecF normal;
                                HuVecF reflect;

                                vel.x = enemy->velX;
                                vel.y = 0.0f;
                                vel.z = enemy->velZ;
                                normal.x = enemy->unk40;
                                normal.y = 0.0f;
                                normal.z = enemy->unk44;
                                PSVECNormalize(&normal, &normal);
                                C_VECReflect(&vel, &normal, &reflect);
                                PSVECScale(&reflect, &reflect, PSVECMag(&vel));
                                enemy->velX = reflect.x;
                                enemy->velZ = reflect.z;
                            }
                        }
                        if (enemy->unk3C == 1 && work[j]->hitTime <= 1 && (enemy->state == 0 || enemy->state == 3)) {
                            enemy->state = 3;
                            enemy->time = 30;
                            enemy->unk54 = 1;
                        }
                        enemy->unk3C = 0;
                    }
                    enemy->time -= enemy->time > 0;
                    if (lbl_1_data_34 != -1) {
                        enemy->state = 3;
                        enemy->unk54 = 0;
                        enemy->time = 90;
                    }
                    if (enemy->time == 0) {
                        switch (enemy->state) {
                            case 0:
                                if (enemy->type < 3 && enemy->unk50 && enemy->pattern == work[j]->pattern && lbl_1_bss_18 >= 1
                                    && (lbl_1_data_10[j] + 1) % 11 != lbl_1_data_20[j]) {
                                    enemy->state = 1;
                                    enemy->time = 30;
                                    enemy->unk54 = 1;
                                    enemy->effectNo = lbl_1_data_10[j];
                                    Hu3DMotionTimeSet(lbl_1_bss_A0FC->mdlId[enemy->effectNo * 4 + 48 + work[j]->no], 0.0f);
                                    lbl_1_data_10[j]++;
                                    lbl_1_data_10[j] %= 11;
                                } else {
                                    enemy->time = (enemy->type == 1) ? 150.0f + 60.0f * (rand8() / 255.0f)
                                        : (enemy->type == 2)         ? 240.0f + 180.0f * (rand8() / 255.0f)
                                                                     : 60.0f;
                                }
                                break;
                            case 1:
                                enemy->state = 2;
                                enemy->time = 88;
                                break;
                            case 2:
                                enemy->state = 3;
                                enemy->time = (enemy->type == 1) ? 0 : 30;
                                Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[enemy->effectNo * 4 + 48 + work[j]->no], HU3D_ATTR_DISPOFF);
                                enemy->effectNo = -1;
                                lbl_1_data_20[j]++;
                                lbl_1_data_20[j] %= 11;
                                break;
                            case 3:
                                enemy->state = 0;
                                enemy->unk54 = 0;
                                enemy->time = 90;
                                enemy->time = (enemy->type == 1) ? 30.0f + 120.0f * (rand8() / 255.0f)
                                    : (enemy->type == 2)         ? 180.0f + 180.0f * (rand8() / 255.0f)
                                                                 : 60.0f;
                                break;
                        }
                    }
                    if (enemy->unk54 == 1 && enemy->state != 3 && enemy->effectNo != -1) {
                        float effScale = (enemy->state == 1) ? 1.0 : 1.75;
                        s32 effId = lbl_1_bss_A0FC->mdlId[enemy->effectNo * 4 + 48 + work[j]->no];

                        Hu3DModelAttrReset(effId, HU3D_ATTR_DISPOFF);
                        Hu3DModelScaleSet(effId, effScale, effScale, effScale);
                        Hu3DModelPosSet(effId, enemy->x, 75.0f, enemy->z);
                    } else {
                        Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[enemy->effectNo * 4 + 48 + work[j]->no], HU3D_ATTR_DISPOFF);
                    }
                    if (lbl_1_bss_A0E8 <= 5 && enemy->unk54 == 0 && enemy->unk5C >= 1.0f) {
                        if (enemy->type == 2) {
                            enemy->t += enemy->speed;
                            if (enemy->t < 0.0f || enemy->t > 1.0f) {
                                enemy->t = (enemy->t < 0.0f) ? 0 : 1;
                                enemy->speed = -enemy->speed;
                            }
                            enemy->x = enemy->baseX + enemy->dirX * enemy->t;
                            enemy->z = enemy->baseZ + enemy->dirZ * enemy->t;
                        } else if (enemy->velX != 0.0f || enemy->velZ != 0.0f) {
                            float hitX = 0.0f;
                            float hitZ = 0.0f;
                            float cross;
                            s32 hitF = 0;
                            s32 wide = enemy->pattern == 7;
                            s32 edge = -1;
                            s32 next;
                            s32 k;
                            float wallX[2][5] = {
                                { -385.5f, -188.0f, 188.0f, 385.5f, 0.0f },
                                { 1097.7833f, 593.9697f, 328.09753f, 552.60394f, 643.11365f },
                            };
                            float wallZ[2][5] = {
                                { 1167.0f, 652.0f, 652.0f, 1167.0f, 909.5f },
                                { -552.60394f, -328.09753f, -593.9697f, -1097.7833f, -643.11365f },
                            };
                            static const float unused[9] = { 0.0f, 0.17578125f, 0.3515625f, 0.52734375f, 0.703125f, 0.87890625f, 0.99609375f, 0.78125f, 0.390625f };
                            float minCross = 268435456.0f;
                            float dx[4];
                            float dz[4];

                            for (k = 0; k < 4; k++) {
                                dx[k] = wallX[wide][k] - enemy->x;
                                dz[k] = wallZ[wide][k] - enemy->z;
                            }
                            for (k = 0; k < 4; k++) {
                                float side = dx[k] * dz[(k + 1) % 4] - dx[(k + 1) % 4] * dz[k];

                                if (side < minCross) {
                                    edge = k;
                                    minCross = side;
                                }
                            }
                            if (minCross < 0.0f) {
                                next = (edge + 1) % 4;
                                hitX = hitZ = 0.0f;
                                for (k = 0; k < 4; k++) {
                                    if (fn_1_3210(enemy->x, enemy->z, wallX[wide][4], wallZ[wide][4], wallX[wide][edge], wallZ[wide][edge],
                                            wallX[wide][next], wallZ[wide][next], &hitX, &hitZ, &cross)) {
                                        HuVecF vel;
                                        HuVecF normal;
                                        HuVecF reflect;
                                        float mag;

                                        vel.x = enemy->velX;
                                        vel.y = 0.0f;
                                        vel.z = enemy->velZ;
                                        normal.x = wallZ[wide][edge] - wallZ[wide][next];
                                        normal.y = 0.0f;
                                        normal.z = -wallX[wide][edge] + wallX[wide][next];
                                        PSVECNormalize(&normal, &normal);
                                        C_VECReflect(&vel, &normal, &reflect);
                                        mag = PSVECMag(&vel);
                                        PSVECScale(&reflect, &reflect, mag);
                                        enemy->velX = reflect.x;
                                        enemy->velZ = reflect.z;
                                        enemy->x = hitX + enemy->velX;
                                        enemy->z = hitZ + enemy->velZ;
                                        hitF = 1;
                                        break;
                                    }
                                    edge++;
                                    edge %= 4;
                                    next++;
                                    next %= 4;
                                }
                            }
                            if (!hitF) {
                                enemy->x += enemy->velX;
                                enemy->z += enemy->velZ;
                            }
                            enemy->unk14 = enemy->x;
                            enemy->unk18 = enemy->z;
                        }
                    }
                    if (lbl_1_bss_A0E8 <= 5 && enemy->unk5C < 1.0f) {
                        float jumpX;
                        float jumpY;
                        float jumpZ;
                        float jumpT;
                        float jumpU;

                        enemy->unk5C += 0.016666668f;
                        enemy->unk5C = (enemy->unk5C > 1.0f) ? 1.0f : enemy->unk5C;
                        if (enemy->unk5C < 0.0f) {
                            jumpT = (enemy->unk5C < -1.0f) ? 0.0f : 1.0f + enemy->unk5C;
                            jumpU = 1.0f - jumpT;
                            jumpX = 675.0 * (jumpT * sin(M_PI * (enemy->pattern * 45 + 180) / 180.0));
                            jumpY = 200.0f;
                            jumpZ = 675.0 * (jumpT * cos(M_PI * (enemy->pattern * 45 + 180) / 180.0));
                        } else {
                            jumpT = (enemy->unk5C > 1.0f) ? 1.0f : enemy->unk5C;
                            jumpU = 1.0f - jumpT;
                            jumpX = jumpT * enemy->x + jumpU * (675.0 * sin(M_PI * (enemy->pattern * 45 + 180) / 180.0));
                            jumpY = 200.0f * jumpU + 75.0f * jumpT;
                            jumpZ = jumpT * enemy->z + jumpU * (675.0 * cos(M_PI * (enemy->pattern * 45 + 180) / 180.0));
                        }
                        Hu3DModelPosSet(obj->mdlId[no], jumpX, jumpY, jumpZ);
                    } else {
                        Hu3DModelPosSet(obj->mdlId[no], enemy->x, 75.0f, enemy->z);
                    }
                }
            }
            if (lbl_1_bss_20 && dispNo != -1 && lbl_1_data_34 != 4) {
                (void)0; /* retail keeps the last compare as a branch: a body that emits no code */
            }
        }
    }
    if (lbl_1_data_114[0] == -1) {
        for (i = 0; i < 8; i++) {
            lbl_1_data_134[i] = Hu3DMotionTimeGet(obj->mdlId[i + 28]);
            lbl_1_data_114[i] = 70.0f + 210.0f * (rand8() / 255.0f) - lbl_1_data_134[i];
        }
    }
    for (i = 0; i < 8; i++) {
        lbl_1_data_114[i] -= lbl_1_data_114[i] > 0;
        lbl_1_data_134[i] += lbl_1_data_134[i] < 60;
        if (lbl_1_data_114[i] == 0) {
            lbl_1_data_134[i] = 0;
            lbl_1_data_114[i] = 90.0f + 145.0f * (rand8() / 255.0f);
        }
        Hu3DMotionTimeSet(obj->mdlId[i + 36], lbl_1_data_134[i]);
        Hu3DMotionTimeSet(obj->mdlId[i + 28], lbl_1_data_134[i]);
    }
}

void fn_1_B1C4(s16 mode, s16 frameNo)
{
}

void fn_1_B1C8(s16 mode, s16 frameNo)
{
}

void fn_1_B1CC(s16 mode, s16 frameNo)
{
}

void fn_1_B1D0(s16 mode, s16 frameNo)
{
}

void fn_1_B1D4(s16 mode, s16 frameNo)
{
}

void fn_1_B1D8(s16 mode, s16 frameNo)
{
}

void fn_1_B1DC(s16 mode, s16 frameNo)
{
    if (frameNo >= 60) {
        MgSeqModeNext();
    }
}

void fn_1_B20C(OMOBJ *obj)
{
    s32 frame = MgSeqFrameNoGet();
    s32 tblX[4][4] = {
        { -300, -100, 100, 300 },
        { 0, -300, 0, 300 },
        { -150, 150, -150, 150 },
        { -300, 0, 300, 0 },
    };
    s32 tblZ[4][4] = {
        { 0, 0, 0, 0 },
        { 300, 0, 0, 0 },
        { 150, 150, -150, -150 },
        { 150, 150, 150, -150 },
    };
    HuVecF pos[4];
    M606_WORK *work[4];
    HU3D_MODEL *modelP;
    HU3D_MODEL *winMdl;
    M606_ENEMY *enemy;
    M606_ENEMY *enemy2;
    OMOBJ *winObj;
    s32 i;
    s32 j;
    s32 k;

    lbl_1_bss_A0E8 = MgSeqModeGet();
    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A100[i]->data;
    }
    if (lbl_1_data_34 == -1 || (lbl_1_data_34 != 4 && lbl_1_bss_2C == 0) || (lbl_1_data_34 == 4 && lbl_1_bss_A0E8 < 8)) {
        MgActorExec();
        {
            s32 goal[4] = { 0, 0, 0, 0 };

            for (i = 0; i < 4; i++) {
                modelP = &Hu3DData[lbl_1_bss_A100[i]->mdlId[0]];
                MgActorPosGet(lbl_1_bss_A0EC[i]->actor, &pos[i]);
                lbl_1_bss_A100[i]->trans.x = pos[i].x;
                lbl_1_bss_A100[i]->trans.y = pos[i].y;
                lbl_1_bss_A100[i]->trans.z = pos[i].z;
                lbl_1_bss_A100[i]->rot.y = lbl_1_bss_A0EC[i]->actor->rotY;
                lbl_1_bss_A100[i]->scale.x = modelP->scale.x;
                lbl_1_bss_A100[i]->scale.y = modelP->scale.y;
                lbl_1_bss_A100[i]->scale.z = modelP->scale.z;
                work[i]->unk58 = pos[i].x;
                work[i]->unk5C = pos[i].z;
                if (work[i]->pattern == 0 && work[i]->unk44 > 0 && pos[i].x <= 0.0f) {
                    goal[i] = 1;
                    if (lbl_1_bss_14 && work[i]->unk6C == 0) {
                        if (lbl_1_data_44[i]->stopF == 0) {
                            lbl_1_data_44[i]->stopF = 1;
                            lbl_1_data_44[i]->mode = 1;
                        }
                        work[i]->unk6C = 1;
                        if (work[i]->padNo != -1) {
                            lbl_1_bss_30--;
                        }
                        if (work[0]->unk6C == 0 || work[1]->unk6C == 0 || work[2]->unk6C == 0 || work[3]->unk6C == 0) {
                            HuAudFXPlay(13);
                        }
                    }
                }
                if (lbl_1_bss_A0E8 == 5) {
                    for (j = 0; j < 19; j++) {
                        enemy = &lbl_1_bss_A168[i][j];
                        if (enemy->type != 0) {
                            if (fn_1_0(pos[i].x - enemy->x, pos[i].z - enemy->z) < 50.0f + ((enemy->state == 2 && enemy->unk54) ? 100 : 70) / 2) {
                                enemy->unk3C = 1;
                                enemy->unk40 = pos[i].x - enemy->x;
                                enemy->unk44 = pos[i].z - enemy->z;
                                work[i]->hitTime = (work[i]->hitTime >= 150) ? 0 : work[i]->hitTime;
                                if (work[i]->hitTime == 0) {
                                    if (work[i]->dif != 0 || work[i]->pattern != 2 || j != 15) {
                                        work[i]->comEnemy = j;
                                    }
                                    M606_SE_PUSH(i + 5);
                                }
                                if (work[i]->hitTime == 0) {
                                    omVibrate(work[i]->playerNo, 20, 7, 3);
                                }
                            }
                            for (k = 0; k < 19; k++) {
                                enemy2 = &lbl_1_bss_A168[i][k];
                                if (k != j && enemy->pattern == enemy2->pattern
                                    && (enemy2->x - enemy->x) * (enemy2->x - enemy->x) + (enemy2->z - enemy->z) * (enemy2->z - enemy->z) < 4900.0f) {
                                    enemy->unk3C = 2;
                                    enemy->unk40 = enemy2->x - enemy->x;
                                    enemy->unk44 = enemy2->z - enemy->z;
                                    enemy2->unk3C = 1;
                                    enemy2->unk40 = enemy->x - enemy2->x;
                                    enemy2->unk44 = enemy->z - enemy2->z;
                                }
                            }
                        }
                    }
                }
            }
            if (lbl_1_bss_14 && work[0]->unk6C && work[1]->unk6C && work[2]->unk6C && work[3]->unk6C) {
                MgSeqModeNext();
                for (i = 0; i < 4; i++) {
                    GWMgScoreSet(i, (work[i]->unk6C == 1) ? MgTimerValueGet(lbl_1_data_44[i]) : -1);
                }
                lbl_1_data_34 = 4;
            } else if (!lbl_1_bss_14 && lbl_1_bss_A0E8 == 5 && lbl_1_data_34 == -1) {
                for (i = 0, j = rand8() % 4; i < 4; i++) {
                    if (goal[(i + j) % 4]) {
                        lbl_1_data_34 = (i + j) % 4;
                        MgSeqModeNext();
                        MgTimerModeOffSet(lbl_1_bss_4);
                        MgSeqWinnerSet(work[lbl_1_data_34]->charNo, -1, -1, -1);
                        if (MgTimerValueGet(lbl_1_bss_4) < lbl_1_data_5C && work[lbl_1_data_34]->padNo != -1 && !_CheckFlag(FLAG_MG_PRACTICE)) {
                            lbl_1_bss_28 = 1;
                            lbl_1_data_5C = MgTimerValueGet(lbl_1_bss_4);
                            MgSeqRecordSet(lbl_1_data_5C);
                        }
                    }
                }
            }
        }
    } else if (lbl_1_data_34 != -1 && lbl_1_data_34 != 4 && lbl_1_bss_2C) {
        lbl_1_bss_40[0]++;
        for (i = 0, j = 0; i < 4; i++) {
            HuVecF ringPos;

            if (i == lbl_1_data_34) {
                lbl_1_bss_A100[i]->trans.x = 0.0f;
                lbl_1_bss_A100[i]->trans.y = 150.0f;
                lbl_1_bss_A100[i]->trans.z = -900.0f;
                lbl_1_bss_A100[i]->rot.y = 0.0f;
            } else {
                float angle = lbl_1_bss_40[0] * 3 % 360 - j * 43;

                ringPos.x = lbl_1_bss_A100[i]->trans.x = 200.0 * sin(M_PI * angle / 180.0);
                ringPos.y = lbl_1_bss_A100[i]->trans.y = 0.0f;
                ringPos.z = lbl_1_bss_A100[i]->trans.z = 200.0 * cos(M_PI * angle / 180.0) - 900.0;
                lbl_1_bss_A100[i]->rot.y = 90.0f + angle;
            }
            omSetTra(lbl_1_bss_A100[i], lbl_1_bss_A100[i]->trans.x, lbl_1_bss_A100[i]->trans.y, lbl_1_bss_A100[i]->trans.z);
            MgActorPosSetRaw(lbl_1_bss_A0EC[i]->actor, &ringPos);
            omSetRot(lbl_1_bss_A100[i], lbl_1_bss_A100[i]->rot.x, lbl_1_bss_A100[i]->rot.y, lbl_1_bss_A100[i]->rot.z);
            lbl_1_bss_A0EC[i]->actor->rotY = lbl_1_bss_A100[i]->rot.y;
            Hu3DModelAttrReset(lbl_1_bss_A100[i]->mdlId[0], HU3D_ATTR_DISPOFF);
            j += i != lbl_1_data_34;
        }
        Hu3DModelAttrSet(lbl_1_bss_A100[lbl_1_data_34]->mdlId[0], HU3D_ATTR_DISPOFF);
        for (i = 0; i < 2; i++) {
            float angle = lbl_1_bss_40[0] * 3 % 360 - 145 + 3.0 * sin(M_PI * (lbl_1_bss_40[0] * 5 % 360) / 180.0);
            s32 no = i + 126;

            Hu3DModelPosSet(lbl_1_bss_A0FC->mdlId[no], 200.0 * sin(M_PI * angle / 180.0) + 60.0 * sin(M_PI * (angle + (i * 225 + 45)) / 180.0),
                75.0 + 15.0 * cos(M_PI * (lbl_1_bss_40[0] * 4 % 360) / 180.0),
                200.0 * cos(M_PI * angle / 180.0) + 60.0 * cos(M_PI * (angle + (i * 225 + 45)) / 180.0) - 900.0);
            Hu3DModelRotSet(lbl_1_bss_A0FC->mdlId[no], 0.0f, 90.0f + angle, 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[no], HU3D_ATTR_DISPOFF);
        }
    } else if (!lbl_1_bss_14 && lbl_1_data_34 == 4 && lbl_1_bss_A0E8 >= 8) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_A100[i]->rot.y = 0.0f;
            omSetRot(lbl_1_bss_A100[i], lbl_1_bss_A100[i]->rot.x, lbl_1_bss_A100[i]->rot.y, lbl_1_bss_A100[i]->rot.z);
            lbl_1_bss_A0EC[i]->actor->rotY = lbl_1_bss_A100[i]->rot.y;
            Hu3DModelAttrReset(lbl_1_bss_A100[i]->mdlId[0], HU3D_ATTR_DISPOFF);
        }
    }
    for (i = 0; i < 10; i++) {
        s32 seId[10] = { 0x645, 0x646, 0x647, 0x648, 0x649, 0x64A, 0x64B, 0x64C, 0x64D, 0x64E };

        if (lbl_1_bss_A118[i].num > 3) {
            lbl_1_bss_A118[i].num = 3;
        }
        if (lbl_1_bss_A118[i].num > 0) {
            if (seId[i] != -1) {
                s32 seNo = HuAudFXPlay(seId[i]);

                lbl_1_bss_A118[i].seNo = seNo;
            }
            lbl_1_bss_A118[i].num--;
        }
    }
    if (lbl_1_data_3C == 80) {
        HuAudFXFadeOut(lbl_1_bss_A118[0].seNo, 400);
    }
    if (lbl_1_bss_A0E8 == 2 && frame == 210) {
        HuAudFXFadeOut(lbl_1_bss_A118[9].seNo, 500);
    }
    if (lbl_1_bss_14) {
        for (i = 0; i < 4; i++) {
            if (work[i]->unk6C == 0 && lbl_1_data_44[i] && MgTimerDoneCheck(lbl_1_data_44[i])) {
                work[i]->unk6C = 2;
            }
        }
    } else if (!lbl_1_bss_14 && lbl_1_bss_A0E8 == 5 && lbl_1_data_34 == -1 && lbl_1_bss_4 && MgTimerDoneCheck(lbl_1_bss_4)) {
        MgSeqModeNext();
        MgTimerModeOffSet(lbl_1_bss_4);
        lbl_1_data_34 = 4;
        MgSeqWinnerSet(-1, -1, -1, -1);
        if (lbl_1_bss_8[0]) {
            MgTimerDispOff(lbl_1_bss_8[0]);
            lbl_1_bss_8[0] = NULL;
        }
    }
    frame = MgSeqFrameNoGet();
    lbl_1_bss_A0E8 = MgSeqModeGet();
    lbl_1_bss_3C += (lbl_1_bss_A0E8 == 6 || lbl_1_bss_A0E8 == 7 || lbl_1_bss_A0E8 == 8);
    switch (lbl_1_bss_A0E8) {
        case 2:
            if (frame == 1) {
                M606_SE_PUSH(0);
                M606_SE_PUSH(9);
            }
            if (!lbl_1_bss_14 && !lbl_1_bss_4) {
                lbl_1_bss_4 = MgTimerCreate(1);
                MgTimerParamSet(lbl_1_bss_4, 0, lbl_1_data_58 * 60, lbl_1_data_5C);
                MgTimerPosSet(lbl_1_bss_4, 292.0f, 70.0f);
                MgTimerRecordDispOn(lbl_1_bss_4);
            }
            break;
        case 3:
            if (frame == 0 && lbl_1_bss_14) {
                for (i = 0; i < 4; i++) {
                    lbl_1_data_44[i] = MgTimerCreate(2);
                    MgTimerPosSet(lbl_1_data_44[i], (i % 2 == 0) ? 76 : 516, (i / 2 == 0) ? 228 : 430);
                    MgTimerColorSet(lbl_1_data_44[i], 255, 255, 255);
                    MgTimerParamSet(lbl_1_data_44[i], 0, 5400, 0);
                }
            }
            if (lbl_1_data_40 == -1 && frame == 10) {
                lbl_1_data_40 = HuAudBGMPlay(77);
            }
            break;
        case 5:
            if (frame == 0) {
                if (!lbl_1_bss_14) {
                    MgTimerModeOnSet(lbl_1_bss_4, 0);
                } else {
                    for (i = 0; i < 4; i++) {
                        MgTimerModeOnSet(lbl_1_data_44[i], 2);
                    }
                }
                HuAudFXPlay(13);
            }
            if (!lbl_1_bss_14 && lbl_1_bss_4 && !lbl_1_bss_8[0] && MgTimerValueGet(lbl_1_bss_4) == (lbl_1_data_58 - 30) * 60 - 1) {
                lbl_1_bss_8[0] = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_8[0], 1800, 0, 0);
                MgTimerPosSet(lbl_1_bss_8[0], 288.0f, 420.0f);
                MgTimerRecordDispOn(lbl_1_bss_8[0]);
                MgTimerModeOnSet(lbl_1_bss_8[0], 0);
            }
            break;
        case 6:
            if (lbl_1_data_40 != -1 && (GameMesStatGet(MgSeqGameMesIdGet()) & 0x10)) {
                HuAudSStreamFadeOut(lbl_1_data_40, 100);
                lbl_1_data_40 = -1;
            }
            if (!lbl_1_bss_14 && lbl_1_bss_8[0]) {
                MgTimerDispOff(lbl_1_bss_8[0]);
            }
            if (lbl_1_data_34 == 4) {
                break;
            }
        case 7:
            if (lbl_1_data_34 == 4) {
                for (i = 0; i < 44; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 48], HU3D_ATTR_DISPOFF);
                }
                if (frame >= 60) {
                    MgSeqModeNext();
                }
            } else if (lbl_1_data_34 != 4) {
                if (lbl_1_bss_2C == 0) {
                    if (lbl_1_bss_3C == 1) {
                        MgSeqModeChangeOff();
                    }
                    if (lbl_1_bss_3C == 120) {
                        WipeCreate(WIPE_MODE_OUT, 6, 60);
                    }
                    if (lbl_1_bss_3C >= 180) {
                        lbl_1_bss_2C = 1;
                        lbl_1_bss_3C = 0;
                        if (lbl_1_bss_28) {
                            GWRecordSet(0, lbl_1_data_5C);
                            if (!lbl_1_bss_14) {
                                MgTimerRecordSet(lbl_1_bss_4, -1);
                            }
                        }
                    }
                }
                if (lbl_1_bss_2C) {
                    if (lbl_1_bss_3C == 0) {
                        unsigned int charMdl;

                        winObj = lbl_1_bss_A100[lbl_1_data_34];
                        charMdl = CharDataDirTbl[work[lbl_1_data_34]->charNo][0];
                        WipeCreate(WIPE_MODE_IN, 6, 60);
                        winObj->mdlId[1] = Hu3DModelCreateData(charMdl);
                        for (i = 0; i < 2; i++) {
                            u32 motNo = ((i == 0) ? 0x930000 : 0x930026) & 0xFFFF;
                            void *motP = HuAR_ARAMtoMRAMFileRead(motNo | CharDataDirTbl[work[lbl_1_data_34]->charNo][4], HU_MEMNUM_OVL, HEAP_MODEL);

                            if (!motP) {
                                motP = HuDataSelHeapReadNum(motNo | CharDataDirTbl[work[lbl_1_data_34]->charNo][4], HU_MEMNUM_OVL, HEAP_MODEL);
                            }
                            winObj->mtnId[(i == 0) ? 0 : 1] = Hu3DJointMotion(winObj->mdlId[1], motP);
                        }
                        Hu3DMotionSet(winObj->mdlId[1], winObj->mtnId[0]);
                        Hu3DModelAttrSet(winObj->mdlId[1], HU3D_MOTATTR_LOOP);
                        Hu3DModelPosSet(winObj->mdlId[1], 0.0f, 150.0f, -900.0f);
                        work[lbl_1_data_34]->winLightId = fn_1_3144(winObj->mdlId[1]);
                        if (lbl_1_bss_20) {
                            Hu3DModelAttrSet(winObj->mdlId[1], 0x10000000);
                            Hu3DLLightColorSet(winObj->mdlId[1], work[lbl_1_data_34]->winLightId, lbl_1_data_D0.r, lbl_1_data_D0.g, lbl_1_data_D0.b, 255);
                            Hu3DModelAmbSet(winObj->mdlId[1], 0.3f, 0.25f, 0.375f);
                        }
                        Hu3DModelLightBitReset(winObj->mdlId[1], lbl_1_bss_A0DC);
                        lbl_1_bss_18 = 3;
                        Hu3DCameraPerspectiveSet(1, 50.0f, 20.0f, 25000.0f, 1.2f);
                        Hu3DModelCameraSet(lbl_1_bss_A0FC->mdlId[0], 1);
                        Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[125], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[0], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[2], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[3], HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[6], HU3D_ATTR_DISPOFF);
                        for (i = 0; i < 8; i++) {
                            Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[i + 12], HU3D_MOTATTR_PAUSE);
                            Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 12], HU3D_MOTATTR_LOOP);
                        }
                        for (i = 0; i < 4; i++) {
                            Hu3DModelCameraSet(lbl_1_bss_A100[i]->mdlId[0], 1);
                            if (i == 0) {
                                Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
                                Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 640, 480);
                            } else {
                                Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
                                Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 0, 0);
                            }
                            CZoomM[i] = 675.0f;
                            CenterM[i].x = 0.0f;
                            CenterM[i].y = 235.0f;
                            CenterM[i].z = -900.0f;
                            CRotM[i].x = 0.0f;
                            CRotM[i].y = 0.0f;
                            CRotM[i].z = 0.0f;
                            CenterM[i].x = 0.0f;
                            CenterM[i].y = 235.0f;
                            CenterM[i].z = -900.0f;
                            CRotM[i].x = -4.0f;
                            CRotM[i].y = 0.0f;
                            CRotM[i].z = 0.0f;
                            CharMotionShiftSet(lbl_1_bss_A0EC[i]->charNo, lbl_1_bss_A0EC[i]->omObj->mtnId[(i == lbl_1_data_34) ? 0 : 7], 0.0f,
                                (i == lbl_1_data_34) ? 0 : rand8() % 22, HU3D_MOTATTR_LOOP);
                            Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 44], HU3D_ATTR_DISPOFF);
                        }
                        for (i = 0; i < 8; i++) {
                            Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 36], HU3D_ATTR_DISPOFF);
                            Hu3DModelAttrReset(lbl_1_bss_A0FC->mdlId[i + 28], HU3D_ATTR_DISPOFF);
                            Hu3DModelCameraSet(lbl_1_bss_A0FC->mdlId[i + 28], 1);
                            Hu3DModelCameraSet(lbl_1_bss_A0FC->mdlId[i + 20], 1);
                            Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                            Hu3DModelCameraSet(lbl_1_bss_A0FC->mdlId[i + 12], 1);
                        }
                        for (i = 0; i < 4; i++) {
                            for (j = 0; j < 19; j++) {
                                lbl_1_bss_A168[i][j].type = 0;
                                Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[j + (i * 19 + 126)], HU3D_ATTR_DISPOFF);
                            }
                        }
                        for (i = 0; i < 44; i++) {
                            Hu3DModelAttrSet(lbl_1_bss_A0FC->mdlId[i + 48], HU3D_ATTR_DISPOFF);
                        }
                    }
                    if (lbl_1_bss_3C >= 60 && lbl_1_bss_28 == 0) {
                        MgSeqModeNext();
                    }
                }
            }
            break;
        case 8:
            if (frame == 0) {
                if (lbl_1_data_34 != 4) {
                    GWMgCoinBonusSet(work[lbl_1_data_34]->playerNo, 10);
                    Hu3DMotionShiftSet(lbl_1_bss_A100[lbl_1_data_34]->mdlId[1], lbl_1_bss_A100[lbl_1_data_34]->mtnId[1], 0.0f, 0.0f, 0);
                } else if (!lbl_1_bss_14) {
                    for (i = 0; i < 4; i++) {
                        CharMotionShiftSet(lbl_1_bss_A0EC[i]->charNo, lbl_1_bss_A0EC[i]->omObj->mtnId[6], 0.0f, 0.0f, 0);
                    }
                }
            }
            if (lbl_1_data_34 != 4) {
                winMdl = &Hu3DData[lbl_1_bss_A100[lbl_1_data_34]->mdlId[1]];

                if ((lbl_1_bss_A100[lbl_1_data_34]->mtnId[1] && (s32)winMdl->motWork.time == lbl_1_data_88[work[lbl_1_data_34]->charNo]) != 0) {
                    CharFXPlay(work[lbl_1_data_34]->charNo, 577);
                }
            }
            if (lbl_1_bss_14 && lbl_1_data_34 == 4) {
                if (GameMesStatGet(MgSeqGameMesIdGet()) == 0) {
                    MgSeqModeNext();
                }
            }
            break;
        case 0:
        case 1:
        case 4:
        case 9:
        case 10:
        case 11:
            break;
    }
}

/* .data after jumptable_1_data_154: defined after fn_1_B20C so its jumptable comes first */
unsigned int lbl_1_data_184[16] = {
    0x00930000, 0x00930001, 0x00930002, 0x00930003, 0x00930004, 0x00930026, 0x00930028, 0x00930023,
    0x0093000A, 0x00930009, 0x0093001E, 0x00930017, 0x00930011, 0x00930012, 0x00930016, 0x00000000,
};

void fn_1_DEBC(OMOBJ *obj)
{
    M606_WORK *work[4];
    HU3D_MODELID colMdl[16];
    s32 no;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        work[i] = lbl_1_bss_A100[i]->data;
    }
    no = 0;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x410008 : 0x410001);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    no = 1;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x410007 : 0x410000);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    no = 4;
    obj->mdlId[no] = Hu3DModelCreateData(0x41000F);
    colMdl[0] = obj->mdlId[no];
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    no = 5;
    obj->mdlId[no] = Hu3DModelCreateData(0x41000E);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    colMdl[1] = obj->mdlId[no];
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    no = 92;
    obj->mdlId[no] = Hu3DModelCreateData(0x410010);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    colMdl[2] = obj->mdlId[no];
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    MgActorColMapInit(colMdl, 3, 128);
    Hu3DBGColorSet(0, 0, 0);
    no = 2;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x41000C : 0x410005);
    Hu3DModelLayerSet(obj->mdlId[no], 1);
    no = 3;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x410018 : 0x410018);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DModelPosSet(obj->mdlId[no], 0.0f, 0.0f, 0.0f);
    no = 125;
    obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x410009 : 0x410002);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(obj->mdlId[no], 1);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
    no = 6;
    obj->mdlId[no] = Hu3DModelCreateData(0x410006);
    Hu3DModelLayerSet(obj->mdlId[no], 0);
    Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
    for (i = 0; i < 8; i++) {
        s32 dataNum[2][8] = {
            { 0x410019, 0x41001A, 0x41001B, 0x41001C, 0x41001D, 0x41001E, 0x41001F, 0x410020 },
            { 0x410029, 0x41002A, 0x41002B, 0x41002C, 0x41002D, 0x41002E, 0x41002F, 0x410030 },
        };

        no = i + 12;
        obj->mdlId[no] = Hu3DModelCreateData(dataNum[lbl_1_bss_20][i]);
        Hu3DModelLayerSet(obj->mdlId[no], 0);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < 8; i++) {
        no = i + 28;
        if (i == 0) {
            obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x41000A : 0x410003);
        } else {
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[28]);
        }
        Hu3DModelLayerSet(obj->mdlId[no], 0);
        Hu3DMotionTimeSet(obj->mdlId[no], Hu3DMotionMaxTimeGet(obj->mdlId[no]));
        Hu3DModelRotSet(obj->mdlId[no], 0.0f, i * 45 - 135, 0.0f);
        Hu3DModelCameraSet(obj->mdlId[no], 0xFFFF);
        no = i + 36;
        if (i == 0) {
            obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x41000B : 0x410004);
        } else {
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[36]);
        }
        Hu3DModelLayerSet(obj->mdlId[no], 0);
        Hu3DModelRotSet(obj->mdlId[no], 0.0f, i * 45 - 135, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(obj->mdlId[no], 1);
        no = i + 20;
        if (i == 0) {
            obj->mdlId[no] = Hu3DModelCreateData(lbl_1_bss_20 ? 0x410016 : 0x410015);
        } else {
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[20]);
        }
        Hu3DModelLayerSet(obj->mdlId[no], 0);
        Hu3DModelRotSet(obj->mdlId[no], 0.0f, i * 45, 0.0f);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
    }
    for (i = 0; i < rand8() % 3 + 1; i++) {
        Hu3DMotionTimeSet(obj->mdlId[rand8() % 8 + 28], rand8() / 255.0f * Hu3DMotionMaxTimeGet(obj->mdlId[no]));
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            no = j + (i * 4 + 93);
            if (j == 0) {
                s32 dataNum[2][8] = {
                    { 0x410021, 0x410022, 0x410023, 0x410024, 0x410025, 0x410026, 0x410027, 0x410028 },
                    { 0x410031, 0x410032, 0x410033, 0x410034, 0x410035, 0x410036, 0x410037, 0x410038 },
                };

                obj->mdlId[no] = Hu3DModelCreateData(dataNum[lbl_1_bss_20][i]);
            } else {
                obj->mdlId[no] = Hu3DModelLink(obj->mdlId[i * 4 + 93]);
            }
            Hu3DModelLayerSet(obj->mdlId[no], 0);
            Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[j]);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_PAUSE);
            if (i == 7) {
                Hu3DMotionTimeSet(obj->mdlId[no], Hu3DMotionMaxTimeGet(obj->mdlId[no]));
            }
            if (i != 0 && i != 7) {
                Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            }
        }
    }
    memset(lbl_1_bss_A168, 0, sizeof(lbl_1_bss_A168));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 19; j++) {
            no = j + (i * 19 + 126);
            if (i == 0 && j == 0) {
                obj->mdlId[no] = Hu3DModelCreateData(0x410011);
                obj->mtnId[0] = Hu3DJointMotionData(obj->mdlId[no], 0x410012);
                obj->mtnId[1] = Hu3DJointMotionData(obj->mdlId[no], 0x410013);
            } else {
                obj->mdlId[no] = Hu3DModelLink(obj->mdlId[126]);
            }
            Hu3DModelLayerSet(obj->mdlId[no], 5);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[i]);
            Hu3DModelAmbSet(obj->mdlId[no], 2.0f, 2.0f, 2.0f);
        }
    }
    fn_1_5ABC(0, 7);
    fn_1_5ABC(0, 0);
    fn_1_5ABC(0, 1);
    fn_1_5ABC(1, 2);
    fn_1_5ABC(2, 3);
    fn_1_5ABC(1, 4);
    fn_1_5ABC(3, 5);
    fn_1_5ABC(2, 6);
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 19; j++) {
            Hu3DModelCameraSet(obj->mdlId[j + (i * 19 + 126)], 1);
        }
    }
    for (i = 0; i < 4; i++) {
        no = i + 44;
        if (i == 0) {
            obj->mdlId[no] = Hu3DModelCreateData(0x410014);
        } else {
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[44]);
        }
        Hu3DModelAttrSet(obj->mdlId[no], 0x400001);
        Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
        Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[i]);
        Hu3DModelLayerSet(obj->mdlId[no], 2);
        Hu3DModelAmbSet(obj->mdlId[no], 2.0f, 2.0f, 2.0f);
        for (j = 0; j < 11; j++) {
            no = i + j * 4;
            no += 48;
            obj->mdlId[no] = Hu3DModelLink(obj->mdlId[i + 44]);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(obj->mdlId[no], HU3D_MOTATTR_LOOP);
            Hu3DModelCameraSet(obj->mdlId[no], lbl_1_rodata_30[i]);
            Hu3DModelLayerSet(obj->mdlId[no], 2);
            Hu3DModelAmbSet(obj->mdlId[no], 2.0f, 2.0f, 2.0f);
        }
    }
    no = 7;
    obj->mdlId[no] = Hu3DHookFuncCreate(fn_1_BD0);
    Hu3DModelLayerSet(obj->mdlId[no], 7);
    Hu3DModelCameraSet(obj->mdlId[no], 8);
    lbl_1_bss_A0C8[0] = espEntry(0x41000D, 0, 0);
    espDispOff(lbl_1_bss_A0C8[0]);
    for (i = 0; i < 4; i++) {
        no = i + 8;
        obj->mdlId[no] = Hu3DHookFuncCreate(fn_1_112C);
        Hu3DModelLayerSet(obj->mdlId[no], 1);
        Hu3DModelCameraSet(obj->mdlId[no], 1 << i);
    }
    obj->objFunc = fn_1_7110;
}

void fn_1_EF90(OMOBJ *obj)
{
    MGACTOR_PARAM param;
    MGACTOR_COLMAP_POLY poly;
    s32 order[4] = { 0, 1, 2, 3 };
    M606_WORK *work;
    s32 num;
    s32 i;
    s32 j;

    num = 0;
    work = obj->data;
    memset(work, 0, sizeof(M606_WORK));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                order[num] = j;
                num++;
            }
        }
    }
    work->no = obj->work[0];
    work->playerNo = order[work->no];
    if (work->playerNo == 4) {
        work->playerNo = work->no;
    }
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->unk08 = (work->charNo >= 11) ? 9 : work->charNo;
    work->padNo = (GwPlayerConf[work->playerNo].type != 0) ? -1 : GwPlayerConf[work->playerNo].padNo;
    lbl_1_bss_30 += !GwPlayerConf[work->playerNo].type;
    work->dif = (work->padNo != -1) ? 0 : GwPlayerConf[work->playerNo].comDif;
    work->unk24 = 2;
    work->hitTime = 0x7FFF;
    work->pattern = 0;
    work->comOfs = 80.0f * (rand8() / 255.0f) - 40.0f;
    work->comEnemy = -1;
    param.height = 150.0f;
    param.radius = 50.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    lbl_1_bss_A0EC[work->no] = MgPlayerCreate(work->playerNo, &param, 8, lbl_1_rodata_30[work->no], 33, lbl_1_data_184);
    obj->mdlId[0] = lbl_1_bss_A0EC[work->no]->actor->mdlId;
    CharEffectLayerSet(4);
    MgActorColMaskSet(lbl_1_bss_A0EC[work->no]->actor, 1 << work->no);
    lbl_1_bss_A0EC[work->no]->actor->pos.x = 0.0f;
    lbl_1_bss_A0EC[work->no]->actor->pos.y = 100.0f;
    lbl_1_bss_A0EC[work->no]->actor->pos.z = -900.0f;
    lbl_1_bss_A0EC[work->no]->actor->rotY = -90.0f;
    MgPlayerVibrateCreate(lbl_1_bss_A0EC[work->no]);
    {
        HuVecF pos;

        pos = lbl_1_bss_A0EC[work->no]->actor->pos;
        pos.y = -500.0f;
        if (MgActorColMapPolyGet(&lbl_1_bss_A0EC[work->no]->actor->pos, &pos, 0xFFFF, &poly)) {
            poly.pos.y += 75.0f;
            MgActorPosSet(lbl_1_bss_A0EC[work->no]->actor, &poly.pos);
            lbl_1_bss_A0EC[work->no]->actor->pos.y = poly.pos.y;
        }
    }
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    CharEffectLayerSet(4);
    Hu3DModelCameraSet(obj->mdlId[0], lbl_1_rodata_30[work->no]);
    work->lightId = fn_1_3144(obj->mdlId[0]);
    if (lbl_1_bss_20) {
        Hu3DModelAttrSet(obj->mdlId[0], 0x10000000);
        Hu3DLLightColorSet(obj->mdlId[0], work->lightId, lbl_1_data_D0.r, lbl_1_data_D0.g, lbl_1_data_D0.b, 255);
        Hu3DModelAmbSet(obj->mdlId[0], 0.3f, 0.25f, 0.375f);
    }
    Hu3DModelLightBitReset(obj->mdlId[0], lbl_1_bss_A0DC);
    obj->objFunc = fn_1_35B8;
}

void fn_1_F63C(OMOBJ *obj)
{
    obj->objFunc = fn_1_B20C;
}

void ObjectSetup(void)
{
    s32 i;
    s32 col;
    s32 row;

    OSReport("******* M606 ObjectSetup *********\n");
    if (GWMgTimeGet() == 1) {
        lbl_1_bss_20 = 1;
    }
    lbl_1_bss_14 = _CheckFlag(FLAG_INST_DECA);
    for (i = 0; i < 10; i++) {
        lbl_1_bss_A118[i].num = 0;
        lbl_1_bss_A118[i].seNo = -1;
    }
    lbl_1_bss_A0E4 = MgActorObjectSetup();
    Hu3DCameraCreate(15);
    for (i = 0; i < 4; i++) {
        col = i % 2;
        row = i / 2;
        Hu3DCameraPerspectiveSet(lbl_1_rodata_30[i], 20.0f, 20.0f, 25000.0f, 1.2f);
        Hu3DCameraViewportSet(lbl_1_rodata_30[i], col * 320, row * 240, 320.0f, 240.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(lbl_1_rodata_30[i], col * 320, row * 240, 320, 240);
        Hu3DCameraViewportSet(lbl_1_rodata_30[i], col * 280 + 40, row * 210 + 20, 280.0f, 210.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(lbl_1_rodata_30[i], col * 280 + 40, row * 210 + 20, 280, 210);
        if (i == 0) {
            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 640, 480);
        } else {
            Hu3DCameraViewportSet(lbl_1_rodata_30[i], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(lbl_1_rodata_30[i], 0, 0, 0, 0);
        }
        CZoomM[i] = 2325.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 75.0f;
        CenterM[i].z = -900.0f;
        CRotM[i].x = -90.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 1250.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 75.0f;
        CenterM[i].z = -900.0f;
        CRotM[i].x = -30.0f;
        CRotM[i].y = -90.0f;
        CRotM[i].z = 0.0f;
        CZoomM[i] = 8450.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 60.0f;
        CenterM[i].z = -900.0f;
        CRotM[i].x = -33.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
    }
    Hu3DLighInit();
    {
        HuVecF lightPos = { 0.0f, 5000.0f, 0.0f };
        HuVecF lightDir = { 0.2f, -1.0f, -0.5f };
        HuVecF lightDirN = { 0.0f, -1.0f, -1.0f };
        GXColor lightCol = { 0xFF, 0xFF, 0xFF, 0xFF };
        GXColor lightColN = { 0xC0, 0xC0, 0xFF, 0xFF };
        GXColor lightCol2 = { 0xC0, 0xFF, 0xC0, 0xFF };

        lbl_1_bss_A0DC = Hu3DGLightCreateV(&lightPos, lbl_1_bss_20 ? &lightDirN : &lightDir, lbl_1_bss_20 ? &lightColN : &lightCol);
        Hu3DGLightStaticSet(lbl_1_bss_A0DC, TRUE);
        Hu3DGLightInfinitytSet(lbl_1_bss_A0DC);
    }
    {
        HuVecF pos;
        HuVecF up;
        HuVecF target;

        pos.x = 0.0f;
        pos.y = 10000.0f;
        pos.z = 0.0f;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        target.x = 0.0f;
        target.y = 0.0f;
        target.z = -0.1f;
    }
    lbl_1_bss_A0E0 = -1;
    lbl_1_data_34 = -1;
    MgSeqCreate(&lbl_1_data_60);
    lbl_1_data_5C = GWRecordGet(0);
}

void fn_1_FF2C(s16 mode, s16 frameNo)
{
    s32 i;
    OMOBJ *obj;

    lbl_1_bss_A0FC = omAddObjEx(lbl_1_bss_A0E4, 100, 202, 2, 1, fn_1_DEBC);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_A100[i] = omAddObjEx(lbl_1_bss_A0E4, 102, 2, 2, 0, fn_1_EF90);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M606_WORK), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    lbl_1_bss_A110 = omAddOutViewMultiObj(lbl_1_bss_A0E4);
    omOutViewMultiCntSet(lbl_1_bss_A110, 4);
    lbl_1_bss_A114 = omAddObjEx(lbl_1_bss_A0E4, 103, 0, 0, -1, fn_1_F63C);
    MgSeqModeNext();
}

void fn_1_10078(s16 mode, s16 frameNo)
{
    s32 i;
    M606_WORK *work;

    MgSeqModeNext();
    for (i = 0; i < 4; i++) {
        work = lbl_1_bss_A100[i]->data;
    }
    if (lbl_1_bss_A0E0 >= 0) {
        GameMesKill(lbl_1_bss_A0E0);
    }
    GameMesClose();
    HuAudAllStop();
    omOvlReturnEx(lbl_1_data_54, 1);
}
/* @@END@@ */
