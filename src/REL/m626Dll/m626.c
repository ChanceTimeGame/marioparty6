#include "REL/m626Dll/m626.h"
#include "math.h"
#include "string.h"

#include "datadir_enum.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

OMOBJMAN *lbl_1_bss_34;
s32 lbl_1_bss_30;
s32 lbl_1_bss_2C;
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
s16 lbl_1_bss_18[4];
s16 lbl_1_bss_10[4];
s16 lbl_1_bss_8[4];
s16 lbl_1_bss_0[4];

OM_CAMERA_VIEW lbl_1_data_0 = { { 0.0f, -300.0f, -1200.0f }, { -30.0f, 0.0f, 0.0f }, 2000.0f };
HuVecF lbl_1_data_1C = { -400.0f, 800.0f, 400.0f };
HuVecF lbl_1_data_28 = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_34 = { 0xFF, 0xFF, 0xFF, 0xFF };
M626_FOG lbl_1_data_38[3] = {
    { 0, 1, 2, 20.0f, 6000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { 1, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M626_FOG lbl_1_data_80[3] = {
    { 0, 1, 2, 20.0f, 6000.0f, { 0x40, 0x40, 0x40, 0x00 } },
    { 1, 1, 0, 20.0f, 10000.0f, { 0xC0, 0xC0, 0xC0, 0x00 } },
    { -1 },
};
M626_SNDPARAM lbl_1_data_C8[2] = {
    { 0xFFFF, 32, 96, 32, 64, 110, 2300.0f, 2000.0f, 1700.0f },
    { 0 },
};
MGSEQ_PARAM lbl_1_data_110 = {
    60,
    0,
    fn_1_2C4,
    fn_1_300,
    fn_1_374,
    fn_1_3E4,
    fn_1_4A8,
    fn_1_52C,
    fn_1_6EC,
    fn_1_7C4,
    fn_1_7FC,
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
    s32 i;

    lbl_1_bss_30 = 0;
    lbl_1_bss_24 = 0;
    lbl_1_bss_20 = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_18[i] = 0;
    }
    lbl_1_bss_34 = omInitObjMan(80, 0x2000);
    omGameSysInit(lbl_1_bss_34);
    MgSeqCreate(&lbl_1_data_110);
    MgSeqModeHookAdd(4, fn_1_3AC);
    fn_1_A08(lbl_1_bss_34);
    fn_1_AD0(lbl_1_bss_34, &lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_34);
    if (GWMgTimeGet() != 1) {
        fn_1_EEC(lbl_1_bss_34, lbl_1_data_38);
    } else {
        fn_1_EEC(lbl_1_bss_34, lbl_1_data_80);
    }
    fn_1_11B8(lbl_1_bss_34, 1, 45.0f, 20.0f, 13000.0f, 1200.0f, &lbl_1_data_0);
    fn_1_1F4C(0, 0, 128);
    fn_1_1F84(1, HuDataSelHeapReadNum(fn_1_830(0), HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_2608(lbl_1_bss_34, lbl_1_data_C8);
    fn_1_E268(lbl_1_bss_34);
    fn_1_42DC(lbl_1_bss_34);
    fn_1_8C50(lbl_1_bss_34);
    fn_1_BA34(lbl_1_bss_34);
}

void fn_1_2C4(s16 mode, s16 frameNo)
{
    if (!fn_1_824(mode, frameNo)) {
        MgSeqModeNext();
    }
}

void fn_1_300(s16 mode, s16 frameNo)
{
    if (!fn_1_824(mode, frameNo) && lbl_1_bss_20 == -1 && frameNo >= 18) {
        lbl_1_bss_20 = HuAudBGMPlay(72);
    }
}

void fn_1_374(s16 mode, s16 frameNo)
{
    if (fn_1_824(mode, frameNo)) {
        return;
    }
}

void fn_1_3AC(s16 mode, s16 frameNo)
{
    if (fn_1_824(mode, frameNo)) {
        return;
    }
}

void fn_1_3E4(s16 mode, s16 frameNo)
{
    s32 i;
    s32 num[2] = { 0, 0 };

    if (fn_1_824(mode, frameNo)) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (!fn_1_8B58(i)) {
            num[lbl_1_bss_8[i]]++;
        }
    }
    if (num[0] == 0 || num[1] == 0) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_4A8(s16 mode, s16 frameNo)
{
    if (!fn_1_824(mode, frameNo) && frameNo == 0) {
        if (lbl_1_bss_20 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_20, 100);
            lbl_1_bss_20 = -1;
        }
    }
}

void fn_1_52C(s16 mode, s16 frameNo)
{
    s32 i;
    u16 winner;

    if (fn_1_824(mode, frameNo)) {
        return;
    }
    if (frameNo == 0) {
        s32 num[2] = { 0, 0 };

        for (i = 0; i < 4; i++) {
            if (fn_1_8B90(i)) {
                num[lbl_1_bss_8[i]]++;
            }
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_10[i] = -1;
            if (num[lbl_1_bss_8[i]] != 0 && num[lbl_1_bss_8[i] ^ 1] == 0) {
                lbl_1_bss_10[i] = lbl_1_bss_0[i];
            }
        }
        winner = MgSeqWinnerSet(lbl_1_bss_10[0], lbl_1_bss_10[1], lbl_1_bss_10[2], lbl_1_bss_10[3]);
    }
    if (lbl_1_bss_24 == 0 && frameNo >= 120) {
        MgSeqModeNext();
        return;
    }
}

void fn_1_6EC(s16 mode, s16 frameNo)
{
    s32 i;

    if (!fn_1_824(mode, frameNo) && frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_10[i] >= 0) {
                s16 total;
                s32 coin;

                coin = GwPlayer[i].mgCoinBonus;
                total = coin + 10;
                if (!_CheckFlag(FLAG_MG_PRACTICE)) {
                    GwPlayer[i].mgCoinBonus = total;
                }
            }
        }
    }
}

void fn_1_7C4(s16 mode, s16 frameNo)
{
    if (fn_1_824(mode, frameNo)) {
        return;
    }
}

void fn_1_7FC(s16 mode, s16 frameNo)
{
    fn_1_8D40();
    fn_1_44D4();
    fn_1_E2F0();
}

s32 fn_1_824(s16 mode, s16 frameNo)
{
    return 0;
}

void fn_1_82C(void)
{
}

s32 fn_1_830(s32 fileNo)
{
    if (fileNo >= 8 && GWMgTimeGet() == 1) {
        fileNo += 16;
    }
    return fileNo + DATA_m626;
}

s32 fn_1_86C(void)
{
    return MgSeqTimerValueGet();
}

s32 fn_1_88C(s32 playerNo)
{
    return lbl_1_bss_10[playerNo];
}

/* Retail bug: no return when no player matches (returns no). */
s32 fn_1_8A4(u32 no)
{
    s32 i;
    s32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_10[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (no == lbl_1_bss_8[i]) {
            if (lbl_1_bss_10[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
}

void fn_1_960(u32 playerNo, s32 no, s32 charNo)
{
    playerNo &= 3;
    lbl_1_bss_8[playerNo] = no;
    lbl_1_bss_0[playerNo] = charNo;
}

void fn_1_998(u32 playerNo)
{
    playerNo &= 3;
    lbl_1_bss_18[playerNo] = 1;
}

s32 fn_1_9B8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i] == 0) {
            return 0;
        }
    }
    return 1;
}
