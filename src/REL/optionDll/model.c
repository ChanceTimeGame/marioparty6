/* The models and sprite animations, and the characters' face textures */
#include "REL/optionDll/option.h"

typedef struct OptionModel_s {
    u32 dataNum; //0x00
    s16 mdlNo; //0x04 the model this motion belongs to, -1 a model
    HuVecF pos; //0x08
    HuVecF rot; //0x14
    HuVecF scale; //0x20
    u32 attr; //0x2C
    u32 motAttr; //0x30
    s16 cameraBit; //0x34
} OPTION_MODEL; //size 0x38

ANIMDATA *lbl_1_bss_BF8[OPTION_ANIM_MAX];

OPTION_MODEL lbl_1_data_1AB0[26] = {
    { DATANUM(DATA_option, 0), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, HU3D_MOTATTR_LOOP, 2 },
    { DATANUM(DATA_option, 1), -1, { 0.0f, 0.0f, -1000.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 3), -1, { 0.0f, 0.0f, 50.0f }, { 0.0f, 0.0f, 0.0f }, { 1.3f, 1.3f, 1.3f }, 0, 0, 2 },
    { DATANUM(DATA_option, 4), 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 5), 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 6), 2, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 7), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 2), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
    { DATANUM(DATA_option, 8), -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, HU3D_MOTATTR_LOOP, 2 },
    { 0xFFFFFFFF, -1, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 0, 0, 2 },
};

u32 lbl_1_data_2060[OPTION_ANIM_MAX] = {
    DATANUM(DATA_option, 9),
    DATANUM(DATA_option, 10),
    DATANUM(DATA_option, 11),
    DATANUM(DATA_option, 12),
    DATANUM(DATA_option, 13),
    DATANUM(DATA_option, 14),
    DATANUM(DATA_option, 15),
    DATANUM(DATA_option, 16),
    DATANUM(DATA_option, 17),
    DATANUM(DATA_option, 18),
    DATANUM(DATA_option, 19),
    DATANUM(DATA_option, 20),
    DATANUM(DATA_option, 21),
    DATANUM(DATA_option, 22),
    DATANUM(DATA_option, 23),
    DATANUM(DATA_option, 24),
    DATANUM(DATA_option, 25),
    DATANUM(DATA_option, 26),
    DATANUM(DATA_option, 27),
    DATANUM(DATA_option, 28),
    DATANUM(DATA_option, 29),
    DATANUM(DATA_option, 30),
    DATANUM(DATA_option, 31),
    DATANUM(DATA_option, 33),
    DATANUM(DATA_option, 32),
    DATANUM(DATA_option, 36),
    DATANUM(DATA_option, 37),
    DATANUM(DATA_option, 38),
    DATANUM(DATA_option, 39),
    DATANUM(DATA_option, 40),
    DATANUM(DATA_option, 41),
    DATANUM(DATA_option, 42),
    DATANUM(DATA_option, 43),
    DATANUM(DATA_option, 44),
    DATANUM(DATA_option, 45),
    DATANUM(DATA_option, 46),
    DATANUM(DATA_option, 47),
    DATANUM(DATA_option, 48),
    DATANUM(DATA_option, 49),
    DATANUM(DATA_option, 50),
    DATANUM(DATA_option, 51),
    DATANUM(DATA_option, 52),
    DATANUM(DATA_option, 53),
    DATANUM(DATA_option, 54),
    DATANUM(DATA_option, 55),
    DATANUM(DATA_option, 56),
    DATANUM(DATA_option, 57),
    DATANUM(DATA_option, 58),
    DATANUM(DATA_option, 60),
    DATANUM(DATA_option, 61),
    DATANUM(DATA_option, 62),
    DATANUM(DATA_option, 63),
    DATANUM(DATA_option, 64),
    DATANUM(DATA_option, 65),
    DATANUM(DATA_option, 66),
    DATANUM(DATA_option, 67),
    DATANUM(DATA_option, 68),
    DATANUM(DATA_option, 69),
    DATANUM(DATA_option, 70),
    DATANUM(DATA_option, 71),
};

void fn_1_F1D8(void)
{
    OPTION_MODEL *model;
    s16 i;

    for (model = lbl_1_data_1AB0, i = 0; model->dataNum != 0xFFFFFFFF; model++, i++) {
        if (model->mdlNo == -1) {
            lbl_1_bss_66E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(model->dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelPosSetV(lbl_1_bss_66E[i], &model->pos);
            Hu3DModelRotSetV(lbl_1_bss_66E[i], &model->rot);
            Hu3DModelScaleSetV(lbl_1_bss_66E[i], &model->scale);
            Hu3DModelAttrSet(lbl_1_bss_66E[i], model->attr);
            Hu3DModelAttrSet(lbl_1_bss_66E[i], model->motAttr);
            Hu3DModelCameraSet(lbl_1_bss_66E[i], model->cameraBit);
            Hu3DModelLayerSet(lbl_1_bss_66E[i], 1);
        } else {
            lbl_1_bss_63C[i] = Hu3DJointMotion(lbl_1_bss_66E[model->mdlNo], HuDataSelHeapReadNum(model->dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
}

void fn_1_F394(void)
{
    s16 i;

    for (i = 0; i < OPTION_ANIM_MAX; i++) {
        lbl_1_bss_BF8[i] = HuSprAnimDataRead(lbl_1_data_2060[i]);
    }
}

void fn_1_F410(HU3D_MODELID modelId, s16 animNo1, s16 bank1, s16 animNo2, s16 bank2)
{
    s16 i;

    for (i = 0; i < OPTION_TEXANIM_MAX; i++) {
        if (modelId == lbl_1_bss_5D6[i].modelId) {
            break;
        }
    }
    if (i != OPTION_TEXANIM_MAX) {
        Hu3DAnimAnimSet(lbl_1_bss_5D6[i].animId[0], lbl_1_bss_BF8[animNo1]);
        Hu3DAnimBankSet(lbl_1_bss_5D6[i].animId[0], bank1);
        Hu3DAnimAnimSet(lbl_1_bss_5D6[i].animId[1], lbl_1_bss_BF8[animNo2]);
        Hu3DAnimBankSet(lbl_1_bss_5D6[i].animId[1], bank2);
    }
}

BOOL fn_1_F544(HU3D_MODELID modelId, s16 animNo1, s16 bank1, s16 animNo2, s16 bank2)
{
    HU3D_TEXANIM *texAnim;
    s16 i;

    for (i = 0; i < OPTION_TEXANIM_MAX; i++) {
        if (modelId == lbl_1_bss_5D6[i].modelId) {
            break;
        }
    }
    if (i == OPTION_TEXANIM_MAX) {
        return FALSE;
    }
    texAnim = &Hu3DTexAnimData[lbl_1_bss_5D6[i].animId[0]];
    if (texAnim->anim != lbl_1_bss_BF8[animNo1] || texAnim->bank != bank1) {
        return FALSE;
    }
    texAnim = &Hu3DTexAnimData[lbl_1_bss_5D6[i].animId[1]];
    if (texAnim->anim != lbl_1_bss_BF8[animNo2] || texAnim->bank != bank2) {
        return FALSE;
    }
    return TRUE;
}

float fn_1_F684(HUSPR_GROUPID grpId, s16 memberNo)
{
    HUSPRITE *sp;

    sp = &HuSprData[HuSprGrpData[grpId].sprId[memberNo]];
    return sp->scale.x;
}
