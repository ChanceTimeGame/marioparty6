#define _MATH_H
#include "REL/m602Dll/m602.h"

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_49A[4];


s16 lbl_1_bss_492[4];

s16 lbl_1_bss_48A[4];

s16 lbl_1_bss_482[4];

s16 lbl_1_bss_480;

u8 lbl_1_data_4B0[3] = { 0x40, 0x40, 0x40 };

HuVecF lbl_1_data_4B4[4] = { { 66.0f, 58.0f, 0.0f }, { 184.0f, 58.0f, 0.0f }, { 391.0f, 58.0f, 0.0f }, { 509.0f, 58.0f, 0.0f } };

HuVecF lbl_1_data_4E4[2] = { { 6.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f } };

void fn_1_A074(void)
{
    s16 i;
    s16 memberNo;
    HUSPRID sprId;
    ANIMDATA *anim[2];
    HuVecF pos;

    anim[0] = HuSprAnimDataRead(MGCONST_ANM_icon_star_off);
    anim[1] = HuSprAnimDataRead(MGCONST_ANM_icon_star_on);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_492[i] = 0;
        lbl_1_bss_49A[i] = MgScoreBoxCreateChar(100, 36, GwPlayerConf[i].charNo);
        MgScoreBoxColorSet(lbl_1_bss_49A[i], lbl_1_data_4B0[0], lbl_1_data_4B0[1], lbl_1_data_4B0[2]);
        MgScoreBoxPosSet(lbl_1_bss_49A[i], lbl_1_data_4B4[i].x, lbl_1_data_4B4[i].y);
        MgScoreBoxDispSet(lbl_1_bss_49A[i], FALSE);
        lbl_1_bss_48A[i] = HuSprGrpCreate(5);
        memberNo = 1;
        sprId = HuSprCreate(anim[0], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[0].x, lbl_1_data_4E4[0].y);
        memberNo = 2;
        sprId = HuSprCreate(anim[0], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[1].x, lbl_1_data_4E4[1].y);
        memberNo = 3;
        sprId = HuSprCreate(anim[1], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[0].x, lbl_1_data_4E4[0].y);
        HuSprAttrSet(lbl_1_bss_48A[i], memberNo, HUSPR_ATTR_DISPOFF);
        memberNo = 4;
        sprId = HuSprCreate(anim[1], memberNo, 0);
        HuSprGrpMemberSet(lbl_1_bss_48A[i], memberNo, sprId);
        HuSprPosSet(lbl_1_bss_48A[i], memberNo, lbl_1_data_4E4[1].x, lbl_1_data_4E4[1].y);
        HuSprAttrSet(lbl_1_bss_48A[i], memberNo, HUSPR_ATTR_DISPOFF);
        HuSprGrpPosSet(lbl_1_bss_48A[i], lbl_1_data_4B4[i].x, lbl_1_data_4B4[i].y);
        HuSprGrpScaleSet(lbl_1_bss_48A[i], 0.0f, 0.0f);
        lbl_1_bss_482[i] = Hu3DModelCreateData(DATANUM(DATA_m602, 0x0B));
        Hu3DModelCameraSet(lbl_1_bss_482[i], HU3D_CAM3);
        Hu3DModelLayerSet(lbl_1_bss_482[i], 1);
        Hu3DModelAttrSet(lbl_1_bss_482[i], 0x40000001);
        if (i == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai1", &pos);
        }
        if (i == 1) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai2", &pos);
        }
        if (i == 2) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai3", &pos);
        }
        if (i == 3) {
            Hu3DModelObjPosGet(lbl_1_bss_23C[0], "m602_field-dai4", &pos);
        }
        pos.z += 0.25f;
        Hu3DModelPosSetV(lbl_1_bss_482[i], &pos);
        Hu3DMotionSpeedSet(lbl_1_bss_482[i], 0.0001f);
    }
}

const s16 lbl_1_rodata_1AC[5] = { 60, 105, 150, 195, 240 };

void fn_1_A648(s16 time)
{
    s16 i;
    s32 mode;

    for (i = 0; i < 4; i++) {
        if (lbl_1_rodata_1AC[i] <= time && time < lbl_1_rodata_1AC[i + 1]) {
            mode = 1;
            if (time == lbl_1_rodata_1AC[i]) {
                HuAudFXPlay(0x621);
            }
        } else {
            mode = 0;
        }
        switch (mode) {
            case 0:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                break;
            case 1:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                break;
        }
    }
}

void fn_1_A78C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        MgScoreBoxDispSet(lbl_1_bss_49A[i], TRUE);
        HuSprGrpScaleSet(lbl_1_bss_48A[i], 1.0f, 1.0f);
    }
}

void fn_1_A81C(void)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        switch (lbl_1_bss_492[i]) {
            case 0:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                break;
            case 1:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 1.5f);
                break;
            case 2:
                Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                break;
        }
    }
}

void fn_1_A914(s16 no, s16 num)
{
    lbl_1_bss_492[no] = num;
    switch (num) {
        case 0:
            HuSprAttrReset(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            HuSprAttrSet(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
        case 2:
            HuSprAttrSet(lbl_1_bss_48A[no], 1, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(lbl_1_bss_48A[no], 2, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(lbl_1_bss_48A[no], 4, HUSPR_ATTR_DISPOFF);
            break;
    }
}

s16 fn_1_AB40(s16 no)
{
    return lbl_1_bss_492[no];
}

s32 fn_1_AB5C(void)
{
    return 2;
}

void fn_1_AB64(void)
{
}

void fn_1_AB68(s32 reset)
{
    s16 i;
    s32 blink;
    s16 no;

    no = fn_1_51D4();
    if (reset) {
        lbl_1_bss_480 = 0;
    }
    blink = lbl_1_bss_480 / 10;
    if (blink != 0) {
        blink = blink % 2;
    } else {
        blink = 0;
    }
    for (i = 0; i < 4; i++) {
        if (i == no) {
            switch (blink) {
                case 0:
                    Hu3DMotionTimeSet(lbl_1_bss_482[i], 0.5f);
                    break;
                case 1:
                    Hu3DMotionTimeSet(lbl_1_bss_482[i], 2.5f);
                    break;
            }
        }
    }
    lbl_1_bss_480++;
}
