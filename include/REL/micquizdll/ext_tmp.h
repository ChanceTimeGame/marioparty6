HU3D_MODELID lbl_1_bss_2FC[4];
s16 lbl_1_bss_2F4[4];
HU3D_MOTIONID lbl_1_bss_2AC[4][9];
HU3D_MODELID lbl_1_bss_2A6[3];
HU3D_MOTIONID lbl_1_bss_296[2][4];
HU3D_MODELID lbl_1_bss_294;
HU3D_MOTIONID lbl_1_bss_28C[4];
HUPROCESS *lbl_1_bss_288;
HU3D_MODELID lbl_1_bss_248;
HU3D_MODELID lbl_1_bss_246;
HU3D_MODELID lbl_1_bss_244;
HU3D_MODELID lbl_1_bss_222;
HU3D_MODELID lbl_1_bss_20C[4];
HU3D_MODELID lbl_1_bss_1EC[2];
ANIMDATA *lbl_1_bss_1E8;
HU3D_PARMANID lbl_1_bss_1E4[2];
HU3D_MOTIONID lbl_1_bss_1E0;
HU3D_MODELID lbl_1_bss_198[5][5];
HU3D_ANIMID lbl_1_bss_134[5][5];
HU3D_ANIMID lbl_1_bss_102[5][5];
HU3D_MODELID lbl_1_bss_100;
HU3D_MODELID lbl_1_bss_FE;
HU3D_MODELID lbl_1_bss_FC;
HU3D_ANIMID lbl_1_bss_B4[4][3];
HUMC_CONTEXTID lbl_1_bss_B0;
HUMC_CONTEXTID lbl_1_bss_AE;
s32 lbl_1_bss_9C[3];
s32 lbl_1_bss_90[3];
s32 lbl_1_bss_8C;
s32 lbl_1_bss_7C[4];
HU3D_MODELID lbl_1_bss_62;
HU3D_MODELID lbl_1_bss_60;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_1C;
extern s16 lbl_1_data_3CA[11];
extern s16 lbl_1_data_3E0[11];
extern u32 lbl_1_data_3F8[5];
extern u32 lbl_1_data_40C[5];
extern s32 lbl_1_data_420[9];
extern OM_CAMERA_VIEW lbl_1_data_5C0;
extern OM_CAMERA_VIEW lbl_1_data_5F8;
extern HuVecF lbl_1_data_668[4];
extern HuVecF lbl_1_data_83C[4];
extern u32 lbl_1_data_8A0[4];
void fn_1_A3B4(s32 no, s32 motNo, u32 attr, float time)
{
    HU3D_MOTIONID motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_2A6[no]);
    if (motId != lbl_1_bss_296[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_2A6[no], lbl_1_bss_296[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_A4CC(s32 motNo, u32 attr, float time)
{
    HU3D_MOTIONID motId;

    motId = Hu3DMotionIDGet(lbl_1_bss_294);
    if (motId != lbl_1_bss_28C[motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_294, lbl_1_bss_28C[motNo], 0.0f, time, attr);
    }
}

s32 fn_1_632C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->score[i] != 0) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 fn_1_639C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->score[i] == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_9DB8(s32 playerNo, s32 score)
{
    HUPROCESS *proc = NULL;

    proc = HuPrcChildCreate(fn_1_9E28, 100, 0x1800, 0, lbl_1_bss_288);
    proc->property = (void *)((playerNo << 16) | (score & 0xFFFF));
}

void fn_1_9F38(s32 playerNo, s32 score)
{
    HUPROCESS *proc = NULL;

    proc = HuPrcChildCreate(fn_1_9FA8, 100, 0x1800, 0, lbl_1_bss_288);
    proc->property = (void *)((playerNo << 16) | (score & 0xFFFF));
}
