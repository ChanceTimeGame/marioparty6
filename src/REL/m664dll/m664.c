/* @@HEAD@@ */
#include "REL/m664dll/m664.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
s16 lbl_1_bss_94C;
HuVecF lbl_1_bss_940;
HuVecF lbl_1_bss_934;
GXColor lbl_1_bss_930;
HuVecF lbl_1_bss_924;
s16 lbl_1_bss_920;
HuVecF lbl_1_bss_914;
HuVecF lbl_1_bss_908;
GXColor lbl_1_bss_904;
HuVecF lbl_1_bss_8F8;
float lbl_1_bss_8F4;
HuVecF lbl_1_bss_8E8;
s32 lbl_1_bss_8E4;
OM_CAMERA_VIEW lbl_1_bss_8C8;
s32 lbl_1_bss_8C4;
s32 lbl_1_bss_8C0;
s32 lbl_1_bss_8BC;
s32 lbl_1_bss_8AC[4];
s32 lbl_1_bss_8A8;
s16 lbl_1_bss_8A0[4];
s16 lbl_1_bss_89E;
s16 lbl_1_bss_89C;
s16 lbl_1_bss_894[4];
s16 lbl_1_bss_874[16];
s16 lbl_1_bss_870[2];
s16 lbl_1_bss_86E;
s16 lbl_1_bss_86C;
s16 lbl_1_bss_85C[4][2];
s16 lbl_1_bss_85A;
s16 lbl_1_bss_858;
float lbl_1_bss_850[2];
s16 lbl_1_bss_84E;
s16 lbl_1_bss_844[5];
s16 lbl_1_bss_81C[5][4];
s16 lbl_1_bss_7CC[5][8];
s16 lbl_1_bss_7CA;
s16 lbl_1_bss_798[5][5];
float lbl_1_bss_794;
s32 lbl_1_bss_744[5][4];
s32 lbl_1_bss_6F4[5][4];
float lbl_1_bss_6A4[5][4];
s16 lbl_1_bss_69E[3];
s16 lbl_1_bss_674[3][7];
HuVecF lbl_1_bss_578[3][7];
HuVecF lbl_1_bss_47C[3][7];
s16 lbl_1_bss_46C[8];
s16 lbl_1_bss_468[2];
s32 lbl_1_bss_464;
float lbl_1_bss_460;
s16 lbl_1_bss_458[4];
s16 lbl_1_bss_454[2];
M664_OBJ41C lbl_1_bss_41C[1];
s16 lbl_1_bss_418;
HuVecF lbl_1_bss_40C;
float lbl_1_bss_404[2];
s32 lbl_1_bss_3FC[2];
s32 lbl_1_bss_3F8;
M664_OBJ248 lbl_1_bss_248[2];
M664_PLAYER lbl_1_bss_C8[4];
M664_COM lbl_1_bss_18[4];
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;
OMOBJMAN *lbl_1_bss_4;
s32 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_D8,
    fn_1_27C,
    fn_1_29C,
    fn_1_2BC,
    fn_1_2F8,
    fn_1_318,
    fn_1_34C,
    fn_1_36C,
    fn_1_38C,
};

s32 lbl_1_data_28[7] = {
    0x930000,
    0x930015,
    0x8E00B8,
    0x930022,
    0x8E0078,
    0x930026,
    0x930028,
};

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
    lbl_1_bss_4 = MgActorObjectSetup();
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_D8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 0.0f, 5000.0f, 1.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };

    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 50.0f, 20.0f, 30000.0f, 1.2f);
    omAddObjEx(lbl_1_bss_4, 32730, 0, 0, -1, omOutView);
    Hu3DShadowCreate(30.0f, 20.0f, 10000.0f);
    Hu3DShadowColSet(0, 0, 0);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&pos, &up, &target);
    fn_1_3C0();
    lbl_1_bss_0 = 0;
    MgSeqModeNext();
}

void fn_1_27C(s16 mode, s16 frameNo)
{
    fn_1_560();
}

void fn_1_29C(s16 mode, s16 frameNo)
{
    fn_1_8DC();
}

void fn_1_2BC(s16 mode, s16 frameNo)
{
    if (fn_1_4C0()) {
        lbl_1_bss_0 = 0;
        MgSeqModeNext();
    }
}

void fn_1_2F8(s16 mode, s16 frameNo)
{
    fn_1_A08();
}

void fn_1_318(s16 mode, s16 frameNo)
{
    if (fn_1_B74()) {
        MgSeqModeNext();
    } else {
        MgSeqModeChangeOff();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    fn_1_13DC();
}

void fn_1_36C(s16 mode, s16 frameNo)
{
    fn_1_14C4();
}

void fn_1_38C(s16 mode, s16 frameNo)
{
    HuAudAllStop();
    Hu3DModelAllKill();
    Hu3DLightAllKill();
    omOvlReturnEx(1, 1);
}

/* @@PART2@@ */
/* @@END@@ */
