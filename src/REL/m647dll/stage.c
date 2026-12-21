#define _MATH_H
#include "REL/m647dll/m647.h"


typedef struct M647Stage_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 mot[3];
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ union {
        struct {
            u16 btn[8];
            s16 idx;
            s16 timer;
            s16 wait;
            s16 hook;
        } p0;
        struct {
            s16 rt;
            s16 ft;
            s16 wait;
            s16 state;
            s16 l1;
            s16 l2;
            s16 timer;
            s16 delay;
            float motTime;
            float speed;
        } p1;
        struct {
            u16 btn;
            s16 timer;
            s16 wait;
            s16 hook;
            s16 hook2;
            s16 blink;
            s16 blinkOn;
        } s;
    } u;
    /* 0x30 */ HuVecF unk30;
    /* 0x3C */ HuVecF unk3C;
    /* 0x48 */ s16 sprGrp;
    /* 0x4A */ s16 mode;
} M647Stage; /* 0x4C */

HuVecF lbl_1_data_348[4] = {
    { -1130.0f, 200.0f, 475.0f },
    { -1220.0f, 220.0f, 825.0f },
    { -1260.0f, 190.0f, 1175.0f },
    { -1110.0f, 210.0f, 1525.0f },
};
HuVecF lbl_1_data_378 = { 1160.0f, 150.0f, 1000.0f };
u32 lbl_1_data_384[4] = {
    DATANUM(DATA_m647, 0x10),
    DATANUM(DATA_m647, 0x16),
    DATANUM(DATA_m647, 0x1F),
    DATANUM(DATA_m647, 0x25),
};
u32 lbl_1_data_394[4][3] = {
    { DATANUM(DATA_m647, 0x11), DATANUM(DATA_m647, 0x12), DATANUM(DATA_m647, 0x13) },
    { DATANUM(DATA_m647, 0x17), DATANUM(DATA_m647, 0x18), 0 },
    { DATANUM(DATA_m647, 0x20), DATANUM(DATA_m647, 0x21), DATANUM(DATA_m647, 0x22) },
    { DATANUM(DATA_m647, 0x26), DATANUM(DATA_m647, 0x27), DATANUM(DATA_m647, 0x28) },
};
u32 lbl_1_data_3C4[2] = { DATANUM(DATA_m647, 0x14), DATANUM(DATA_m647, 0x15) };
u32 lbl_1_data_3CC[2] = { DATANUM(DATA_m647, 0x23), DATANUM(DATA_m647, 0x24) };
u32 lbl_1_data_3D4[2][2] = {
    { DATANUM(DATA_m647, 0x1B), DATANUM(DATA_m647, 0x1D) },
    { DATANUM(DATA_m647, 0x1C), DATANUM(DATA_m647, 0x1E) },
};
u32 lbl_1_data_3E4[2] = { DATANUM(DATA_m647, 0x29), DATANUM(DATA_m647, 0x2A) };
u32 lbl_1_data_3EC[4] = {
    DATANUM(DATA_m647, 0x2E),
    DATANUM(DATA_m647, 0x2F),
    DATANUM(DATA_m647, 0x30),
    DATANUM(DATA_m647, 0x31),
};
u32 lbl_1_data_3FC[6] = {
    DATANUM(DATA_m647, 0x32),
    DATANUM(DATA_m647, 0x36),
    DATANUM(DATA_m647, 0x39),
    DATANUM(DATA_m647, 0x3C),
    DATANUM(DATA_m647, 0x3F),
    DATANUM(DATA_m647, 0x42),
};
u32 lbl_1_data_414[6] = {
    DATANUM(DATA_m647, 0x33),
    DATANUM(DATA_m647, 0x37),
    DATANUM(DATA_m647, 0x3A),
    DATANUM(DATA_m647, 0x3D),
    DATANUM(DATA_m647, 0x40),
    DATANUM(DATA_m647, 0x43),
};
u32 lbl_1_data_42C[6] = {
    DATANUM(DATA_m647, 0x34),
    DATANUM(DATA_m647, 0x38),
    DATANUM(DATA_m647, 0x3B),
    DATANUM(DATA_m647, 0x3E),
    DATANUM(DATA_m647, 0x41),
    DATANUM(DATA_m647, 0x44),
};
u32 lbl_1_data_444[3] = {
    DATANUM(DATA_m647, 0x2B),
    DATANUM(DATA_m647, 0x2D),
    DATANUM(DATA_m647, 0x2C),
};
char lbl_1_data_450[6] = { 'A', 'B', 'X', 'Y', 'L', 'R' };
u16 lbl_1_data_456[6] = {
    PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y, 0x4000, 0x2000,
};
float lbl_1_data_464[4][2] = {
    { 40.0f, 120.0f },
    { 40.0f, 195.0f },
    { 40.0f, 270.0f },
    { 40.0f, 345.0f },
};

M647Stage lbl_1_bss_224[4];
ANIMDATA *lbl_1_bss_214[4];
ANIMDATA *lbl_1_bss_208[3];
ANIMDATA *lbl_1_bss_1F0[6];
ANIMDATA *lbl_1_bss_1D8[6];
ANIMDATA *lbl_1_bss_1C0[6];
ANIMDATA *lbl_1_bss_1BC;
ANIMDATA *lbl_1_bss_1AC[4];
ANIMDATA *lbl_1_bss_1A8;

void fn_1_6E20(s16 no, s16 motNo);
void fn_1_6E8C(s16 no, u32 attr);
void fn_1_6F88(void);
void fn_1_7A38(void);
void fn_1_86C4(void);
void fn_1_93E8(void);
void fn_1_A6C8(M647Stage *stage, s16 mode);
void fn_1_759C(void);
void fn_1_7618(void);
void fn_1_7660(void);
s16 fn_1_76E0(s16 no);
void fn_1_77B0(s16 no);
u16 fn_1_788C(s16 no);
s16 fn_1_7940(void);
void fn_1_80E4(void);
void fn_1_8174(void);
void fn_1_81BC(void);
void fn_1_823C(void);
s16 fn_1_831C(s16 no);
void fn_1_83EC(s16 no);
u16 fn_1_84E4(s16 no);
s16 fn_1_85CC(void);
void fn_1_8A40(s16 no);
void fn_1_8D5C(void);
void fn_1_8E98(void);
void fn_1_8F2C(void);
s16 fn_1_8FF0(s16 no);
void fn_1_90D4(s16 no);
u16 fn_1_9238(s16 no);
s16 fn_1_9300(void);
void fn_1_A1E4(M647Stage *stage);
s16 fn_1_A200(s16 no);
void fn_1_A2D4(s16 no);
u16 fn_1_A3D8(s16 no);
s16 fn_1_A478(void);

void fn_1_64C8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_214[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3EC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1AC[i] = HuSprAnimRead(HuDataSelHeapReadNum(fn_1_2B68(i) + DATA_mgconst, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_1F0[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_3FC[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1D8[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_414[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1C0[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_42C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_208[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_444[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    lbl_1_bss_1A8 = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x45), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BC = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x35), HU_MEMNUM_OVL, HEAP_MODEL));
}

void fn_1_66BC(void)
{
    M647_GAME *work = &lbl_1_bss_174;
    float posY[4] = { 100.0f, 120.0f, 70.0f, 110.0f };
    float posX[4] = { 30.0f, 70.0f, 70.0f, 20.0f };
    s32 i;
    HU3D_MODELID model;

    for (i = 0; i < 4; i++) {
        work->unk10[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_384[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(work->unk10[i], 7000.0f - posX[i], posY[i], 0.0f);
        Hu3DModelCameraSet(work->unk10[i], 1);
        Hu3DModelAttrSet(work->unk10[i], HU3D_ATTR_DISPOFF);
        switch (i) {
            case 0:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
            case 1:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_rt", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_ft", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[0][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_L1", model);
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[1][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook_L2", model);
                break;
            case 2:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3CC[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
            case 3:
                model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3E4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
                Hu3DModelHookSet(work->unk10[i], "itemhook2", model);
                break;
        }
    }
}

void fn_1_6A2C(void)
{
    s32 i;
    s32 j;
    HU3D_MODELID model;
    HU3D_MOTIONID motId;

    memset(lbl_1_bss_224, 0, sizeof(lbl_1_bss_224));
    fn_1_64C8();
    for (i = 0; i < 4; i++) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_384[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(model, 1);
        Hu3DModelPosSet(model, lbl_1_data_348[i].x, lbl_1_data_348[i].y, lbl_1_data_348[i].z);
        lbl_1_bss_224[i].pos.x = lbl_1_data_348[i].x;
        lbl_1_bss_224[i].pos.y = lbl_1_data_348[i].y;
        lbl_1_bss_224[i].pos.z = lbl_1_data_348[i].z;
        lbl_1_bss_224[i].model = model;
        Hu3DModelShadowSet(model);
        for (j = 0; j < 3; j++) {
            if (lbl_1_data_394[i][j] != 0) {
                motId = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_394[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
                lbl_1_bss_224[i].mot[j] = motId;
            }
        }
        fn_1_6E20(i, 0);
        fn_1_6ED0(i, 0.0f);
        fn_1_6E8C(i, HU3D_MOTATTR_LOOP);
    }
    fn_1_86C4();
    fn_1_93E8();
    fn_1_6F88();
    fn_1_7A38();
}

void fn_1_6E20(s16 no, s16 motNo)
{
    Hu3DMotionSet(lbl_1_bss_224[no].model, lbl_1_bss_224[no].mot[motNo]);
}

void fn_1_6E8C(s16 no, u32 attr)
{
    Hu3DModelAttrSet(lbl_1_bss_224[no].model, attr);
}

void fn_1_6ED0(s16 no, float speed)
{
    Hu3DMotionSpeedSet(lbl_1_bss_224[no].model, speed);
}

s32 fn_1_6F14(void)
{
    return 0;
}

void fn_1_6F1C(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[2].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(2)], 10, 0));
}

void fn_1_6F88(void)
{
    s32 i;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[2];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3CC[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.s.hook = model;
    grpId = stage->sprGrp = HuSprGrpCreate(10);
    HuSprGrpPosSet(grpId, lbl_1_data_464[2][0], lbl_1_data_464[2][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[2], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[0], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprPosSet(grpId, 3, 56.0f, 0.0f);
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        HuSprGrpMemberSet(grpId, i + 4, HuSprCreate(lbl_1_bss_1F0[i], 10, 0));
        HuSprPosSet(grpId, i + 4, 56.0f, 0.0f);
        HuSprAttrSet(grpId, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

s16 lbl_1_data_4BE[4] = { 30, 20, 5, 0 };
s16 lbl_1_data_4C6[4] = { 50, 40, 30, 23 };
s16 lbl_1_data_4CE[4] = { 50, 40, 30, 25 };

void fn_1_7230(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[2];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_759C();
            fn_1_77B0(no);
            fn_1_A6C8(stage, 1);
            HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            result = fn_1_76E0(no);
            if (result > 0) {
                fn_1_7660();
                HuAudFXPlay(0x7D6);
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[1]);
                fn_1_A6C8(stage, 2);
                HuAudFXPlay(0x7D7);
                stage->u.s.timer = 0;
            } else if (result < 0) {
                fn_1_7618();
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[2]);
                fn_1_A6C8(stage, 3);
                fn_1_77B0(no);
                omVibrate(no, 20, 7, 3);
                stage->u.s.timer = 0;
            }
            break;
        case 2:
            move.x = 3.3333333f;
            stage->pos.x += move.x;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.s.timer >= 30.0f) {
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_759C();
                fn_1_A6C8(stage, 1);
                stage->u.s.timer = 0;
                fn_1_77B0(no);
            }
            break;
        case 3:
            if (++stage->u.s.timer >= 120) {
                fn_1_759C();
                stage->u.s.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.s.timer == 60) {
                fn_1_7660();
            }
            break;
        case 5:
            if (stage->pos.x >= 530.0f + (2000.0f + lbl_1_data_348[2].x)) {
                Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[0]);
                fn_1_A6C8(stage, 6);
            } else {
                stage->pos.x += 6.0f;
            }
            Hu3DModelPosSetV(stage->model, &stage->pos);
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_7940() == 1 && stage->mode < 5) {
        fn_1_7660();
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DMotionSet(lbl_1_bss_224[2].model, lbl_1_bss_224[2].mot[1]);
    }
}

void fn_1_759C(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];

    stage->u.s.btn = frandmod(6);
    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, stage->u.s.btn + 4, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_7618(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];

    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_7660(void)
{
    M647Stage *stage = &lbl_1_bss_224[2];
    s32 i;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 6; i++) {
        HuSprAttrSet(stage->sprGrp, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

s16 fn_1_76E0(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[2];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_788C(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.s.btn]) {
            return 1;
        }
        return -1;
    }
    return 0;
}


void fn_1_77B0(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[2];

    if (dif == -1) {
        stage->u.s.wait = 0;
    } else {
        stage->u.s.wait = lbl_1_data_4C6[dif] + ((lbl_1_data_4C6[dif] * lbl_1_data_4CE[dif]) * (s32)frandmod(100)) / 10000;
    }
}

u16 fn_1_788C(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[2];

    if (stage->u.s.wait > 0) {
        stage->u.s.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_4BE[dif]) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.s.btn];
}

s16 fn_1_7940(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[2].pos.x >= (2000.0f + lbl_1_data_348[2].x) - 30.0f) {
        return 1;
    }
    return 0;
}

void fn_1_79CC(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[3].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(3)], 10, 0));
}

void fn_1_7A38(void)
{
    s32 i;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[3];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3E4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.s.hook2 = model;
    grpId = stage->sprGrp = HuSprGrpCreate(12);
    HuSprGrpPosSet(grpId, lbl_1_data_464[3][0], lbl_1_data_464[3][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[3], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[2], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprPosSet(grpId, 3, 53.0f, 0.0f);
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        HuSprGrpMemberSet(grpId, (i * 2) + 4, HuSprCreate(lbl_1_bss_1F0[i], 10, 0));
        HuSprGrpMemberSet(grpId, (i * 2) + 5, HuSprCreate(lbl_1_bss_1D8[i], 10, 0));
        HuSprPosSet(grpId, (i * 2) + 4, 53.0f, 0.0f);
        HuSprPosSet(grpId, (i * 2) + 5, 53.0f, 0.0f);
        HuSprAttrSet(grpId, (i * 2) + 4, HUSPR_ATTR_DISPOFF);
        HuSprAttrSet(grpId, (i * 2) + 5, HUSPR_ATTR_DISPOFF);
    }
}

s16 lbl_1_data_4F4[4] = { 30, 20, 5, 0 };
s16 lbl_1_data_4FC[4] = { 50, 45, 40, 38 };
s16 lbl_1_data_504[4] = { 3, 2, 0, 0 };
s16 lbl_1_data_50C[4] = { 20, 10, 8, 5 };
s16 lbl_1_data_514[4] = { 50, 45, 42, 42 };

void fn_1_7D68(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_80E4();
            fn_1_A6C8(stage, 1);
            HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
            break;
        case 1:
            fn_1_823C();
            result = fn_1_831C(no);
            if (result > 0) {
                stage->u.s.timer++;
                if (stage->u.s.timer >= 10) {
                    fn_1_81BC();
                    fn_1_A6C8(stage, 2);
                    HuAudFXPlay(0x7D8);
                    stage->u.s.timer = 0;
                    Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[1]);
                    HuAudFXPlay(0x7D9);
                }
                fn_1_83EC(no);
            } else if (result < 0) {
                fn_1_8174();
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[2]);
                fn_1_A6C8(stage, 3);
                stage->u.s.wait = 0;
                stage->u.s.timer = 0;
                fn_1_83EC(no);
                omVibrate(no, 20, 7, 3);
            }
            break;
        case 2:
            move.x = 6.25f;
            stage->pos.x += move.x;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.s.wait >= 40) {
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_80E4();
                fn_1_A6C8(stage, 1);
                stage->u.s.wait = 0;
                fn_1_83EC(no);
            }
            break;
        case 3:
            if (++stage->u.s.wait >= 120) {
                fn_1_80E4();
                stage->u.s.wait = 0;
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.s.wait == 60) {
                fn_1_81BC();
            }
            break;
        case 5:
            stage->pos.x += 6.0f;
            if (stage->pos.x >= 470.0f + (2000.0f + lbl_1_data_348[2].x)) {
                Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[0]);
                fn_1_A6C8(stage, 6);
            }
            move.x = 6.0f;
            move.y = move.z = 0.0f;
            Hu3DModelPosSetV(stage->model, &stage->pos);
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_85CC() == 1 && stage->mode < 5) {
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DMotionSet(lbl_1_bss_224[3].model, lbl_1_bss_224[3].mot[1]);
        fn_1_81BC();
    }
}

void fn_1_80E4(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    stage->u.s.btn = frandmod(4);
    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
        stage->u.s.blinkOn = 0;
        stage->u.s.blink = 0;
    }
}

void fn_1_8174(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_81BC(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];
    s32 i;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        HuSprAttrSet(stage->sprGrp, i + 4, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_823C(void)
{
    M647Stage *stage = &lbl_1_bss_224[3];

    if (stage->u.s.blink++ > 8) {
        if (stage->u.s.blinkOn != 0) {
            HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, (stage->u.s.btn * 2) + 5, HUSPR_ATTR_DISPOFF);
            stage->u.s.blinkOn = 0;
        } else {
            HuSprAttrSet(stage->sprGrp, (stage->u.s.btn * 2) + 4, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, (stage->u.s.btn * 2) + 5, HUSPR_ATTR_DISPOFF);
            stage->u.s.blinkOn = 1;
        }
        stage->u.s.blink = 0;
    }
}

s16 fn_1_831C(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_84E4(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.s.btn]) {
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_83EC(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 base;

    if (dif == -1) {
        stage->u.s.hook = 0;
    } else {
        if (stage->u.s.timer == 0) {
            base = lbl_1_data_4FC[dif];
        } else {
            base = lbl_1_data_50C[dif];
        }
        stage->u.s.hook = base + (s16)(((base * lbl_1_data_514[dif]) * (s32)frandmod(100)) / 10000);
    }
}

u16 fn_1_84E4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[3];
    s16 rate;

    if (stage->u.s.hook > 0) {
        stage->u.s.hook--;
        return 0;
    }
    if (stage->u.s.timer == 0) {
        rate = lbl_1_data_4F4[dif];
    } else {
        rate = lbl_1_data_504[dif];
    }
    if ((s32)frandmod(100) < rate) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.s.btn];
}

s16 fn_1_85CC(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[3].pos.x >= 2000.0f + lbl_1_data_348[3].x) {
        return 1;
    }
    return 0;
}

HU3D_MODELID fn_1_8648(void)
{
    return lbl_1_bss_224[0].model;
}

void fn_1_8658(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[0].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(0)], 10, 0));
}

void fn_1_86C4(void)
{
    s32 i;
    s32 j;
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[0];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3C4[lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook2", model);
    stage->u.p0.hook = model;
    grpId = stage->sprGrp = HuSprGrpCreate(100);
    HuSprGrpPosSet(grpId, lbl_1_data_464[0][0], lbl_1_data_464[0][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[0], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[1], 15, 0));
    HuSprPosSet(grpId, 2, 164.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1A8, 8, 0));
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            HuSprGrpMemberSet(grpId, 4 + (j * 2) + (i * 12), HuSprCreate(lbl_1_bss_1F0[j], 10, 0));
            HuSprPosSet(grpId, 4 + (j * 2) + (i * 12), (i * 32) + 56, 0.0f);
            HuSprAttrSet(grpId, 4 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
            HuSprGrpMemberSet(grpId, 5 + (j * 2) + (i * 12), HuSprCreate(lbl_1_bss_1C0[j], 10, 0));
            HuSprPosSet(grpId, 5 + (j * 2) + (i * 12), (i * 32) + 56, 0.0f);
            HuSprAttrSet(grpId, 5 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 lbl_1_data_538[4] = { 10, 8, 5, 0 };
s16 lbl_1_data_540[4] = { 40, 30, 23, 17 };
s16 lbl_1_data_548[4] = { 40, 35, 32, 29 };
s16 lbl_1_data_550[4] = { 30, 25, 25, 20 };

void fn_1_8A40(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 result;
    HuVecF move;

    switch (stage->mode) {
        case 0:
            fn_1_8D5C();
            fn_1_90D4(no);
            fn_1_A6C8(stage, 1);
            break;
        case 1:
            result = fn_1_8FF0(no);
            if (result > 0) {
                fn_1_8E98();
                stage->u.p0.idx++;
                if (stage->u.p0.idx == 8) {
                    fn_1_8F2C();
                    Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[1]);
                    HuAudFXPlay(0x7D0);
                    stage->u.p0.idx = 0;
                    fn_1_A6C8(stage, 2);
                    stage->u.p0.idx = 0;
                }
                fn_1_90D4(no);
            } else if (result < 0) {
            }
            break;
        case 2:
            if (stage->u.p0.timer >= 10 && stage->u.p0.timer < 45) {
                move.x = 11.428572f;
                stage->pos.x += move.x;
                move.y = move.z = 0.0f;
                Hu3DModelPosSetV(stage->model, &stage->pos);
            }
            if (45.0f == stage->u.p0.timer) {
                HuAudFXPlay(0x7D1);
            }
            if (++stage->u.p0.timer >= 60) {
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_8D5C();
                fn_1_A6C8(stage, 1);
                stage->u.p0.timer = 0;
                fn_1_90D4(no);
            }
            break;
        case 3:
            if (++stage->u.p0.timer >= 120) {
                fn_1_8D5C();
                stage->u.p0.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_A6C8(stage, 1);
            }
            if (stage->u.p0.timer == 60) {
                fn_1_8F2C();
            }
            break;
        case 5:
            if (stage->u.p0.timer >= 30 && stage->u.p0.timer < 60) {
                stage->pos.x += 12.0f;
            }
            Hu3DModelPosSetV(stage->model, &stage->pos);
            if (++stage->u.p0.timer >= 60) {
                Hu3DMotionSet(lbl_1_bss_224[0].model, lbl_1_bss_224[0].mot[0]);
                fn_1_A6C8(stage, 6);
            }
            break;
        case 4:
        case 6:
            break;
    }
    if (fn_1_9300() == 1 && stage->mode < 5) {
        fn_1_8F2C();
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        stage->u.p0.timer = 0;
    }
}

void fn_1_8D5C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s32 i;

    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        for (i = 0; i < 8; i++) {
            stage->u.p0.btn[i] = frandmod(6);
            HuSprAttrReset(stage->sprGrp, 4 + (i * 12) + (stage->u.p0.btn[i] * 2), HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_8E0C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];

    HuSprPosSet(stage->sprGrp, 3, (stage->u.p0.idx * 32) + 56, 0.0f);
    HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuAudFXPlay(0x7DA);
}

void fn_1_8E98(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 idx = stage->u.p0.idx;
    s16 btn = stage->u.p0.btn[idx];

    HuSprAttrSet(stage->sprGrp, 4 + (idx * 12) + (btn * 2), HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(stage->sprGrp, 5 + (idx * 12) + (btn * 2), HUSPR_ATTR_DISPOFF);
}

void fn_1_8F2C(void)
{
    M647Stage *stage = &lbl_1_bss_224[0];
    s32 i;
    s32 j;

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 6; j++) {
            HuSprAttrSet(stage->sprGrp, 4 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, 5 + (j * 2) + (i * 12), HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 fn_1_8FF0(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 dif = fn_1_2B30(no);
    s16 idx = stage->u.p0.idx;
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_9238(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == lbl_1_data_456[stage->u.p0.btn[idx]]) {
            HuAudFXPlay(0x7CF);
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_90D4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[0];

    if (dif == -1) {
        stage->u.p0.wait = 0;
    } else if (stage->u.p0.idx == 0) {
        stage->u.p0.wait = lbl_1_data_548[dif] + ((lbl_1_data_548[dif] * lbl_1_data_550[dif]) * (s32)frandmod(100)) / 10000;
    } else {
        stage->u.p0.wait = lbl_1_data_540[dif] + ((lbl_1_data_540[dif] * lbl_1_data_550[dif]) * (s32)frandmod(100)) / 10000;
    }
}

u16 fn_1_9238(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[0];
    s16 idx = stage->u.p0.idx;

    if (stage->u.p0.wait > 0) {
        stage->u.p0.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_538[dif]) {
        return 0xFFFF;
    }
    return lbl_1_data_456[stage->u.p0.btn[idx]];
}

s16 fn_1_9300(void)
{
    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (lbl_1_bss_224[0].pos.x >= 2000.0f + lbl_1_data_348[0].x) {
        return 1;
    }
    return 0;
}

void fn_1_937C(void)
{
    HUSPR_GROUPID grpId = lbl_1_bss_224[1].sprGrp;
    HuSprGrpMemberSet(grpId, 1, HuSprCreate(lbl_1_bss_1AC[fn_1_34A0(1)], 10, 0));
}

void fn_1_93E8(void)
{
    HUSPR_GROUPID grpId;
    M647Stage *stage = &lbl_1_bss_224[1];
    HU3D_MODELID model;

    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x19), HU_MEMNUM_OVL, HEAP_MODEL));
    stage->u.p1.rt = model;
    Hu3DModelHookSet(stage->model, "itemhook_rt", model);
    Hu3DMotionSpeedSet(model, 0.0f);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x1A), HU_MEMNUM_OVL, HEAP_MODEL));
    stage->u.p1.ft = model;
    Hu3DModelHookSet(stage->model, "itemhook_ft", model);
    Hu3DMotionSpeedSet(model, 0.0f);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[0][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook_L1", model);
    stage->u.p1.l1 = model;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_3D4[1][lbl_1_bss_174.unk22], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelHookSet(stage->model, "itemhook_L2", model);
    stage->u.p1.l2 = model;
    grpId = stage->sprGrp = HuSprGrpCreate(5);
    HuSprGrpPosSet(grpId, lbl_1_data_464[1][0], lbl_1_data_464[1][1]);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(lbl_1_bss_214[1], 15, 0));
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 1, 0.0f, 0.0f);
    HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 2, HuSprCreate(lbl_1_bss_208[0], 15, 0));
    HuSprPosSet(grpId, 2, 50.0f, 0.0f);
    HuSprTPLvlSet(grpId, 2, 0.7f);
    HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
    HuSprGrpMemberSet(grpId, 3, HuSprCreate(lbl_1_bss_1F0[0], 10, 0));
    HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 3, 56.0f, 0.0f);
    HuSprGrpMemberSet(grpId, 4, HuSprCreate(lbl_1_bss_1BC, 10, 0));
    HuSprAttrSet(grpId, 4, HUSPR_ATTR_DISPOFF);
    HuSprPosSet(grpId, 4, 56.0f, 0.0f);
}

void fn_1_975C(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 == 0) {
        HuSprAttrReset(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
        HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_97C0(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    HuSprAttrSet(stage->sprGrp, 2, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
}

void fn_1_9820(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 == 0) {
        if (stage->u.p1.timer++ > 140) {
            HuSprAttrReset(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
        } else if (stage->u.p1.timer > 100) {
            HuSprAttrSet(stage->sprGrp, 3, HUSPR_ATTR_DISPOFF);
            HuSprAttrReset(stage->sprGrp, 4, HUSPR_ATTR_DISPOFF);
        }
    }
}

s16 lbl_1_data_574[4] = { 40, 30, 18, 5 };
s16 lbl_1_data_57C[4] = { 50, 30, 0, 0 };
s16 lbl_1_data_584[4] = { 50, 40, 38, 35 };

void fn_1_98CC(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[1];
    HuVecF move;
    HuVecF prevPos;
    s16 time;
    s16 result;
    float speed;

    prevPos.x = stage->pos.x;
    prevPos.y = stage->pos.y;
    prevPos.z = stage->pos.z;
    move.y = move.z = 0.0f;
    Hu3DModelObjPosGet(stage->model, "itemhook_ft", &stage->unk30);
    time = Hu3DMotionTimeGet(stage->model);
    stage->u.p1.motTime = Hu3DMotionTimeGet(stage->u.p1.ft);
    switch (stage->mode) {
        case 0:
            fn_1_A2D4(no);
            Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[1]);
            fn_1_A6C8(stage, 1);
            HuAudFXPlay(0x7D2);
            Hu3DMotionSpeedSet(stage->u.p1.ft, 1.0f);
            stage->u.p1.speed = 1.0f;
            fn_1_975C();
            break;
        case 1:
            fn_1_9820();
            if (stage->u.p1.state == 0) {
                if (time >= 118.0f - stage->u.p1.speed) {
                    stage->u.p1.state = 1;
                    Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                    Hu3DModelAttrSet(stage->u.p1.ft, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                    HuAudFXPlay(0x7D3);
                }
            } else if (time <= stage->u.p1.speed) {
                stage->u.p1.timer = 0;
                stage->u.p1.state = 0;
                Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                Hu3DModelAttrReset(stage->u.p1.ft, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                fn_1_A6C8(stage, 1);
                HuAudFXPlay(0x7D2);
            }
            result = fn_1_A200(no);
            if (result == 1) {
                stage->u.p1.timer = 0;
                Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[1]);
                HuAudFXPlay(0x7D4);
                fn_1_A6C8(stage, 2);
                if (stage->u.p1.state == 0) {
                    HuAudFXPlay(0x7D3);
                }
                fn_1_A2D4(no);
                Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(stage->u.p1.ft, 0.0f);
                Hu3DMotionTimeSet(stage->model, time);
                stage->u.p1.speed = (time + 80) / 150.0f;
                Hu3DMotionSpeedSet(stage->model, stage->u.p1.speed);
                fn_1_97C0();
            } else if (result == -1) {
                fn_1_A2D4(no);
            }
            break;
        case 2:
            move.x = stage->unk3C.x - stage->unk30.x;
            if (move.x > 0.0f) {
                stage->pos.x += move.x;
                stage->unk30.x += move.x;
                stage->unk3C.x += move.x;
                Hu3DModelPosSetV(stage->model, &stage->pos);
            }
            if (time < stage->u.p1.speed) {
                Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                stage->u.p1.state = 0;
                Hu3DModelAttrReset(stage->u.p1.ft, HU3D_MOTATTR_REV);
                Hu3DMotionTimeSet(stage->u.p1.ft, stage->u.p1.motTime);
                Hu3DMotionSpeedSet(stage->u.p1.ft, 0.0f);
                fn_1_A6C8(stage, 4);
                Hu3DMotionSpeedSet(stage->model, 0.0f);
                fn_1_975C();
                stage->u.p1.speed = 0.0f;
            }
            break;
        case 4:
            if (stage->u.p1.delay++ > 25) {
                Hu3DMotionSpeedSet(stage->u.p1.ft, 1.0f);
                Hu3DMotionSpeedSet(stage->model, 1.0f);
                stage->u.p1.speed = 1.0f;
                stage->mode = 1;
                HuAudFXPlay(0x7D2);
                stage->u.p1.delay = 0;
            }
            break;
        case 5:
            if (stage->u.p1.state == 0) {
                move.x = stage->unk3C.x - stage->unk30.x;
                if (move.x > 0.0f) {
                    stage->pos.x += move.x;
                    stage->unk30.x += move.x;
                    stage->unk3C.x += move.x;
                    Hu3DModelPosSetV(stage->model, &stage->pos);
                }
                if (time < 3) {
                    HuAudFXPlay(0x7D2);
                    Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                    stage->u.p1.state = 1;
                }
            } else if (stage->u.p1.state == 1) {
                if (time >= 114) {
                    HuAudFXPlay(0x7D3);
                    Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->model, time);
                    stage->u.p1.state = 2;
                }
            } else {
                move.x = stage->unk3C.x - stage->unk30.x;
                if (move.x > 0.0f) {
                    stage->pos.x += move.x;
                    stage->unk30.x += move.x;
                    stage->unk3C.x += move.x;
                    Hu3DModelPosSetV(stage->model, &stage->pos);
                }
                if (time < 3) {
                    Hu3DModelAttrReset(stage->model, HU3D_MOTATTR_REV);
                    Hu3DMotionTimeSet(stage->model, time);
                    fn_1_A6C8(stage, 6);
                    Hu3DMotionSet(lbl_1_bss_224[1].model, lbl_1_bss_224[1].mot[0]);
                }
            }
            break;
        case 3:
        case 6:
            break;
    }
    speed = 0.18 * (stage->pos.x - prevPos.x);
    Hu3DMotionSpeedSet(stage->u.p1.rt, speed);
    fn_1_A1E4(stage);
    if (fn_1_A478() == 1 && stage->mode < 5) {
        fn_1_A6C8(stage, 5);
        fn_1_32F4(no);
        Hu3DModelAttrSet(stage->model, HU3D_MOTATTR_REV);
        Hu3DMotionTimeSet(stage->model, time);
        Hu3DMotionSpeedSet(stage->model, 3.0f);
        fn_1_97C0();
        stage->u.p1.state = 0;
    }
}

void fn_1_A1E4(M647Stage *stage)
{
    stage->unk3C.x = stage->unk30.x;
    stage->unk3C.y = stage->unk30.y;
    stage->unk3C.z = stage->unk30.z;
}

s16 fn_1_A200(s16 no)
{
    s16 padNo = fn_1_2B4C(no);
    M647Stage *stage = &lbl_1_bss_224[1];
    s16 dif = fn_1_2B30(no);
    u16 btn;

    if (dif == -1) {
        btn = HuPadBtnDown[padNo];
    } else {
        btn = fn_1_A3D8(no);
    }
    btn &= 0x6F00;
    if (btn) {
        if (btn == PAD_BUTTON_A) {
            HuAudFXPlay(0x7D5);
            return 1;
        }
        return -1;
    }
    return 0;
}

void fn_1_A2D4(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[1];
    s16 ofs;

    if (dif == -1) {
        stage->u.p1.wait = 0;
    } else {
        ofs = lbl_1_data_574[dif] + ((lbl_1_data_574[dif] * lbl_1_data_584[dif]) * (s32)frandmod(100)) / 10000;
        if ((s32)frandmod(2) == 0) {
            ofs *= -1;
        }
        stage->u.p1.wait = 118 - ofs;
    }
}

u16 fn_1_A3D8(s16 no)
{
    s16 dif = fn_1_2B30(no);
    M647Stage *stage = &lbl_1_bss_224[1];

    if (stage->u.p1.wait > 0) {
        stage->u.p1.wait--;
        return 0;
    }
    if ((s32)frandmod(100) < lbl_1_data_57C[dif]) {
        return 0xFFFF;
    }
    return PAD_BUTTON_A;
}

s16 fn_1_A478(void)
{
    M647Stage *stage = &lbl_1_bss_224[1];

    if (lbl_1_bss_174.unk24 != 0) {
        return 0;
    }
    if (lbl_1_bss_18 >= 3) {
        return 0;
    }
    if (stage->unk30.x >= 130.0f + (2000.0f + lbl_1_data_348[0].x)) {
        return 1;
    }
    return 0;
}

HU3D_MODELID fn_1_A518(s16 no)
{
    return lbl_1_bss_224[no].model;
}

void fn_1_A534(void)
{
    s32 i;
    s16 no;
    M647Stage *stage;

    for (i = 0; i < 4; i++) {
        no = fn_1_3484(i);
        stage = &lbl_1_bss_224[no];
        if (lbl_1_bss_18 == 0) {
            fn_1_6E20(no, 0);
        } else if (fn_1_3468(i) == 0) {
            Hu3DModelPosSet(stage->model, lbl_1_data_378.x, lbl_1_data_348[no].y, lbl_1_data_378.z);
            Hu3DModelRotSet(stage->model, 0.0f, -45.0f, 0.0f);
            fn_1_6E20(no, 0);
        } else {
            Hu3DModelAttrSet(stage->model, HU3D_ATTR_DISPOFF);
            if (no == 1) {
                Hu3DModelAttrSet(stage->u.p1.rt, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(stage->u.p1.ft, HU3D_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_A6C8(M647Stage *stage, s16 mode)
{
    if (lbl_1_bss_174.unk24 == 0) {
        stage->mode = mode;
    } else if (mode < 5) {
        stage->mode = 6;
        Hu3DMotionSet(stage->model, stage->mot[0]);
    } else {
        stage->mode = mode;
    }
}

s16 fn_1_A740(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_224[i].mode < 6) {
            return 0;
        }
    }
    return 1;
}

float fn_1_A790(void)
{
    float max = -10000.0f;
    s32 i;
    s32 num;
    M647Stage *stage;

    for (i = 0, num = 0; i < 4; i++) {
        stage = &lbl_1_bss_224[i];
        if (stage->mode == 6) {
            num++;
        } else if (max < stage->pos.x) {
            max = stage->pos.x;
        }
    }
    if (num >= 3) {
        max = 1100.0f;
    }
    if (max > 1100.0f) {
        max = 1100.0f;
    }
    return max;
}

float fn_1_A854(void)
{
    float min = 10000.0f;
    s32 i;
    M647Stage *stage;

    for (i = 0; i < 4; i++) {
        stage = &lbl_1_bss_224[i];
        if (min > stage->pos.x) {
            min = stage->pos.x;
        }
    }
    return min;
}

void fn_1_A8C4(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i == 1) {
            if (lbl_1_bss_224[i].mode < 5) {
                Hu3DMotionSpeedSet(lbl_1_bss_224[i].model, 0.0f);
                lbl_1_bss_224[i].mode = 6;
            }
        } else if (i == 0) {
            if (lbl_1_bss_224[i].mode < 5 && lbl_1_bss_224[i].mode != 2) {
                lbl_1_bss_224[i].mode = 6;
            } else if (lbl_1_bss_224[i].mode == 2) {
                Hu3DModelAttrReset(lbl_1_bss_224[i].model, HU3D_MOTATTR_LOOP);
            }
        } else if (lbl_1_bss_224[i].mode < 5) {
            lbl_1_bss_224[i].mode = 6;
            fn_1_6E20(i, 0);
        }
    }
}

void fn_1_ADFC(s16 no);

void fn_1_AA64(void)
{
    s32 i;

    fn_1_97C0();
    fn_1_8F2C();
    fn_1_7660();
    fn_1_81BC();
    for (i = 0; i < 4; i++) {
        fn_1_ADFC(i);
        HuSprAttrSet(lbl_1_bss_224[i].sprGrp, 2, HUSPR_ATTR_DISPOFF);
    }
}

void fn_1_AC40(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[no];

    switch (no) {
        case 0:
            fn_1_8658();
            break;
        case 1:
            fn_1_937C();
            break;
        case 2:
            fn_1_6F1C();
            break;
        case 3:
            fn_1_79CC();
            break;
    }
    HuSprAttrReset(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrReset(stage->sprGrp, 1, HUSPR_ATTR_DISPOFF);
}

void fn_1_ADFC(s16 no)
{
    M647Stage *stage = &lbl_1_bss_224[no];

    HuSprAttrSet(stage->sprGrp, 0, HUSPR_ATTR_DISPOFF);
    HuSprAttrSet(stage->sprGrp, 1, HUSPR_ATTR_DISPOFF);
}

/* Retail returns nothing here, but fn_1_4204 uses the result: s32 with no return. */
s32 fn_1_AE58(s16 on)
{
    s32 i;

    if (on == 1) {
        Hu3DModelCameraSet(lbl_1_bss_174.unkE, 1);
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_174.unk10[i], 1);
        }
    } else {
        Hu3DModelCameraSet(lbl_1_bss_174.unkE, 0);
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_174.unk10[i], 0);
        }
    }
}

s32 fn_1_AF18(s16 on)
{
    s32 i;

    if (on == 1) {
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_224[i].model, 3);
        }
    } else {
        for (i = 0; i < 4; i++) {
            Hu3DModelCameraSet(lbl_1_bss_224[i].model, 0);
        }
    }
}
