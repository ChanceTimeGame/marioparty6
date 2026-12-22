#include "REL/m666dll/m666.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_4;
s16 lbl_1_bss_2;
s16 lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    60,
    MGSEQ_TIMER_BOTTOM,
    fn_1_D8,
    fn_1_144,
    fn_1_190,
    fn_1_1D0,
    fn_1_244,
    fn_1_2B4,
    fn_1_2DC,
    fn_1_2FC,
    fn_1_300,
};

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
    HuMCInit(0);
    HuMCThresholdSet(100);
    HuMCSelWinCreate(HUMC_SEL_POS_RIGHT, HUMC_SEL_POS_TOP);
    lbl_1_bss_0 = HuMCContextCreate("/mic/ctx/m666_words");
    fn_1_8BC();
    MgSeqModeNext();
    MgActorExec();
}

void fn_1_144(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuMCSelWinItemSet(MESSNUM(0x45, 0x04), 9, lbl_1_bss_98.padNo);
    }
    fn_1_4AC();
}

void fn_1_190(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_DF0.bgmNo = HuAudBGMPlay(0x49);
    }
}

void fn_1_1D0(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuMCListenerCreate(lbl_1_bss_0, fn_1_324, lbl_1_bss_98.padNo);
    }
    fn_1_4D20();
    fn_1_3C9C();
    MgActorExec();
    if (fn_1_D7DC()) {
        MgSeqModeNext();
    }
}

void fn_1_244(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_DF0.bgmNo, 100);
        HuMCListenerKill();
        lbl_1_bss_DF0.unk18 = 0;
        lbl_1_bss_DF0.unk1A = 0;
        fn_1_92C();
    }
    fn_1_3C9C();
    MgActorExec();
}

void fn_1_2B4(s16 mode, s16 frameNo)
{
    fn_1_78C();
    fn_1_3C9C();
    MgActorExec();
}

void fn_1_2DC(s16 mode, s16 frameNo)
{
    fn_1_3C9C();
}

void fn_1_2FC(s16 mode, s16 frameNo)
{
}

void fn_1_300(s16 mode, s16 frameNo)
{
    HuMCResponseResultGet();
    HuMCClose();
}

void fn_1_324(HUMC_RESPONSE *resp)
{
    if (resp->result != HUMC_RESPONSE_READY || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_bss_2 = 100;
        return;
    }
    lbl_1_bss_2 = 0;
    switch (*resp->itemP) {
        case 0:
            lbl_1_bss_2 = 1;
            break;
        case 1:
            lbl_1_bss_2 = 2;
            break;
        case 2:
            lbl_1_bss_2 = 3;
            break;
        case 3:
            lbl_1_bss_2 = 4;
            break;
        case 4:
            lbl_1_bss_2 = 5;
            break;
        case 5:
            lbl_1_bss_2 = 6;
            break;
        case 6:
            lbl_1_bss_2 = 7;
            break;
        case 7:
            lbl_1_bss_2 = 8;
            break;
        case 8:
            lbl_1_bss_2 = 9;
            break;
        case 9:
            lbl_1_bss_2 = 10;
            break;
        default:
            lbl_1_bss_2 = 0;
            break;
    }
    OSReport("Result %d\n", resp->val);
}

void fn_1_4AC(void)
{
    s16 seId[14] = {
        0x243, 0x22B, 0x2BB, 0x31B, 0x2EB, 0x1E3, 0x303,
        0x1FB, 0x2D3, 0x28B, 0x213, 0x2A3, 0x273, 0x25B,
    };

    switch (lbl_1_bss_DF0.unk18) {
        case 0:
            MgSeqModeChangeOff();
            lbl_1_bss_DF0.unk18++;
            break;
        case 1:
            fn_1_17C8(11, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_DF0.unk18++;
            break;
        case 2:
            if (lbl_1_bss_DF0.unk1A++ >= 80) {
                HuAudFXPlay(seId[lbl_1_bss_98.charNo]);
                fn_1_1004(2, 8.0f);
                fn_1_9ED8();
                fn_1_B30C();
                lbl_1_bss_DF0.unk18++;
                lbl_1_bss_DF0.unk1A = 0;
            }
            break;
        case 3:
            if (lbl_1_bss_DF0.unk1A++ >= 60) {
                fn_1_17C8(10, 8.0f, HU3D_MOTATTR_NONE);
                lbl_1_bss_DF0.unk18++;
                lbl_1_bss_DF0.unk1A = 0;
            }
            if (lbl_1_bss_DF0.unk1A == 40) {
                fn_1_7CA0();
            }
            if (lbl_1_bss_DF0.unk1A == 30) {
                HuAudFXPlay(0x87F);
                HuAudFXPlay(0x87E);
            }
            break;
        case 4:
            if (lbl_1_bss_DF0.unk1A++ > 60) {
                lbl_1_bss_DF0.unk18++;
                lbl_1_bss_DF0.unk1A = 0;
            }
            if (lbl_1_bss_DF0.unk1A == 45) {
                fn_1_17C8(0, 8.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 5:
            fn_1_7D24();
            lbl_1_bss_DF0.unk18 = 0;
            lbl_1_bss_DF0.unk1A = 0;
            MgSeqModeNext();
            break;
    }
}

void fn_1_78C(void)
{
    switch (lbl_1_bss_DF0.unk18) {
        case 0:
            MgSeqModeChangeOff();
            if (lbl_1_bss_DF0.unk1C == 0) {
                fn_1_17C8(1, 8.0f, HU3D_MOTATTR_LOOP);
            }
            lbl_1_bss_DF0.unk18++;
            break;
        case 1:
            fn_1_7E9C();
            if (lbl_1_bss_DF0.unk1C == 0) {
                fn_1_143C();
            }
            if (fn_1_1080()) {
                lbl_1_bss_DF0.unk18++;
            }
            break;
        case 2:
            if (lbl_1_bss_DF0.unk1C == 0) {
                fn_1_1004(5, 8.0f);
                fn_1_1680();
                fn_1_8164();
            } else {
                fn_1_1004(4, 8.0f);
                fn_1_F8C();
                fn_1_80E0();
            }
            MgSeqModeNext();
            break;
    }
}
