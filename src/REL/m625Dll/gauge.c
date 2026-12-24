#include "REL/m625Dll/m625.h"

GXColor lbl_1_data_410 = { 64, 64, 64, 0 };

HuVecF lbl_1_data_414[3] = {
    { 58.0f, 58.0f, 0.0f },
    { 174.0f, 58.0f, 0.0f },
    { 290.0f, 58.0f, 0.0f },
};

HuVecF lbl_1_data_438 = { 18.0f, 0.0f, 0.0f };

M625GAUGE lbl_1_bss_7C8[3];

void fn_1_1284C(void)
{
    s16 no;
    s16 i;
    HUSPRID sprId;
    ANIMDATA *anim[4];

    for (no = 0, i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo != 0 && no < 3) {
            lbl_1_bss_7C8[no].dispTime = 0;
            lbl_1_bss_7C8[no].dispF = FALSE;
            lbl_1_bss_7C8[no].tpLvl = 0.8f;
            lbl_1_bss_7C8[no].color = lbl_1_data_410;
            lbl_1_bss_7C8[no].air = 600;
            lbl_1_bss_7C8[no].boxId = MgScoreBoxCreateChar(84, 36, GwPlayerConf[i].charNo);
            MgScoreBoxTPLvlSet(lbl_1_bss_7C8[no].boxId, lbl_1_bss_7C8[no].tpLvl);
            MgScoreBoxPosSet(lbl_1_bss_7C8[no].boxId, lbl_1_data_414[no].x, lbl_1_data_414[no].y);
            MgScoreBoxDispSet(lbl_1_bss_7C8[no].boxId, FALSE);
            lbl_1_bss_7C8[no].grpId = HuSprGrpCreate(3);
            anim[1] = HuSprAnimDataRead(M625_FILE(12));
            sprId = HuSprCreate(anim[1], 1, 0);
            HuSprGrpMemberSet(lbl_1_bss_7C8[no].grpId, 1, sprId);
            HuSprPosSet(lbl_1_bss_7C8[no].grpId, 1, lbl_1_data_438.x, lbl_1_data_438.y);
            HuSprBankSet(lbl_1_bss_7C8[no].grpId, 1, 0);
            anim[2] = HuSprAnimDataRead(M625_FILE(13));
            sprId = HuSprCreate(anim[2], 2, 0);
            HuSprGrpMemberSet(lbl_1_bss_7C8[no].grpId, 2, sprId);
            HuSprPosSet(lbl_1_bss_7C8[no].grpId, 2, lbl_1_data_438.x, lbl_1_data_438.y);
            HuSprAttrSet(lbl_1_bss_7C8[no].grpId, 2, HUSPR_ATTR_INVCOL);
            HuSprBankSet(lbl_1_bss_7C8[no].grpId, 2, 0);
            HuSprGrpPosSet(lbl_1_bss_7C8[no].grpId, lbl_1_data_414[no].x, lbl_1_data_414[no].y);
            HuSprGrpScaleSet(lbl_1_bss_7C8[no].grpId, 0.0f, 0.0f);
            no++;
        }
    }
}

void fn_1_12C80(void)
{
    s16 i;

    for (i = 0; i < 3; i++) {
        MgScoreBoxDispSet(lbl_1_bss_7C8[i].grpId, TRUE);
        HuSprGrpScaleSet(lbl_1_bss_7C8[i].grpId, 1.0f, 1.0f);
        lbl_1_bss_7C8[i].dispF = TRUE;
        lbl_1_bss_7C8[i].dispTime = 20;
        MgScoreBoxDispSet(lbl_1_bss_7C8[i].boxId, TRUE);
        fn_1_131BC(i, 0.0f);
    }
}

void fn_1_12D7C(s16 playerNo)
{
    s16 no;
    s16 i;

    for (no = 0, i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo != 0 && no < 3) {
            if (i == playerNo) {
                MgScoreBoxDispSet(lbl_1_bss_7C8[no].grpId, TRUE);
                HuSprGrpScaleSet(lbl_1_bss_7C8[no].grpId, 1.0f, 1.0f);
                lbl_1_bss_7C8[no].dispF = FALSE;
                lbl_1_bss_7C8[no].dispTime = 20;
                fn_1_131BC(no, 1.0f);
            }
            no++;
        }
    }
}

void fn_1_12EA8(void)
{
    s16 i;
    f32 tpLvl;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_7C8[i].dispF) {
            tpLvl = 1.0f;
        } else {
            tpLvl = 0.0f;
        }
        fn_1_131BC(i, tpLvl);
        lbl_1_bss_7C8[i].dispTime--;
        if (lbl_1_bss_7C8[i].dispTime < 0) {
            lbl_1_bss_7C8[i].dispTime = 0;
        }
    }
}

void fn_1_12F98(s16 playerNo, s16 air)
{
    s16 no;
    s16 i;
    s16 bank;
    s32 sec;

    for (no = 0, i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grpNo != 0 && no < 3) {
            if (i == playerNo) {
                lbl_1_bss_7C8[no].air = air;
                if (lbl_1_bss_7C8[no].air < 0) {
                    lbl_1_bss_7C8[no].air = 0;
                }
                if (lbl_1_bss_7C8[no].air > 600) {
                    lbl_1_bss_7C8[no].air = 600;
                }
                if (lbl_1_bss_7C8[no].air != 0) {
                    bank = 60;
                    sec = (s16)((lbl_1_bss_7C8[no].air + (bank - 1)) / bank);
                    bank = 10 - sec;
                    HuSprBankSet(lbl_1_bss_7C8[no].grpId, 1, bank);
                    HuSprAttrReset(lbl_1_bss_7C8[no].grpId, 1, HUSPR_ATTR_DISPOFF);
                } else {
                    HuSprBankSet(lbl_1_bss_7C8[no].grpId, 1, 0);
                    HuSprAttrSet(lbl_1_bss_7C8[no].grpId, 1, HUSPR_ATTR_DISPOFF);
                }
            }
            no++;
        }
    }
}

void fn_1_131BC(s16 no, f32 tpLvl)
{
    if (no < 0 || no >= 3) {
        return;
    }
    if (tpLvl < 0.0f) {
        tpLvl = 0.0f;
    }
    if (tpLvl > 1.0f) {
        tpLvl = 1.0f;
    }
    HuSprTPLvlSet(lbl_1_bss_7C8[no].grpId, 1, tpLvl);
    if (tpLvl >= 1.0f) {
        HuSprAttrReset(lbl_1_bss_7C8[no].grpId, 2, HUSPR_ATTR_DISPOFF);
    } else {
        HuSprAttrSet(lbl_1_bss_7C8[no].grpId, 2, HUSPR_ATTR_DISPOFF);
    }
    tpLvl *= lbl_1_bss_7C8[no].tpLvl;
    MgScoreBoxTPLvlSet(lbl_1_bss_7C8[no].boxId, tpLvl);
}
