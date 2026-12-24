/* The hosts' lines, the camera switch, the particles, the colour fade, the tutorial and the last words */

void fn_1_15AB0(s32 playerNo)
{
    char str[16];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(0, (u32)str, 0);
        mqFn_1BAC(0x1C0018, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0044, 1, 3);
        mqFn_1DF0();
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_15EF8(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0034, 1, 1);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0069, 1, 3);
        mqFn_1DF0();
    }
    mqFn_1C80();
}

void fn_1_1614C(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C001E, 1, 2);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0056, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_16620(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C001F, 1, 1);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0057, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

void fn_1_16A24(void)
{
    s16 score;

    score = fn_1_16E30();
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0020, 1, 0);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    } else {
        mqFn_1CD0(3);
        fn_1_A4CC(1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(0x1C0058, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        fn_1_A4CC(0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    mqFn_1C80();
}

s16 fn_1_16E30(void)
{
    s16 score;
    s16 i;

    score = 0;
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->score[i] > 0) {
            score = quizWork->score[i];
        }
    }
    return score;
}

void fn_1_16ECC(s32 playerNo)
{
    char str[32];

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(1, (u32)str, 0);
        mqFn_1BAC(0x1C0021, 1, 1);
        mqFn_1DF0();
    } else {
        mqFn_1CD0(3);
        sprintf(str, "%d", quizWork->score[playerNo]);
        mqFn_1E64(3, (u32)str, 0);
        mqFn_1BAC(0x1C0059, 1, 3);
        mqFn_1DF0();
    }
    HuPrcSleep(120);
    mqFn_1C80();
}

void fn_1_171CC(s32 playerNo)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C0022, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 0);
        mqFn_1BAC(0x1C005A, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1745C(s32 playerNo1, s32 playerNo2)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo1]], 0);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo2]], 1);
        mqFn_1BAC(0x1C0023, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo1]], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo2]], 1);
        mqFn_1BAC(0x1C005B, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_1778C(s32 playerNo1, s32 playerNo2, s32 playerNo3)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo1]], 0);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo2]], 1);
        mqFn_1E64(2, mqData_A0[quizWork->charNo[playerNo3]], 2);
        mqFn_1BAC(0x1C0024, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo1]], 0);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo2]], 1);
        mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo3]], 2);
        mqFn_1BAC(0x1C005C, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17B6C(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0025, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005D, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17D68(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(0);
        mqFn_1BAC(0x1C0026, 1, 0);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005E, 1, 3);
    }
    mqFn_1DF0();
}

void fn_1_17F64(void)
{
    if (quizWork->unk50 == 0) {
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0027, 1, 2);
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C005F, 1, 3);
    }
    mqFn_1DF0();
    HuPrcSleep(120);
}

void fn_1_18168(void)
{
    s32 i;

    if (quizWork->unk50 == 0) {
        mqFn_1CD0(1);
        mqFn_1BAC(0x1C0035, 1, 1);
        mqFn_1DF0();
        mqFn_1CD0(2);
        mqFn_1BAC(0x1C0036, 1, 2);
        mqFn_1DF0();
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                fn_1_A678(i, 2, 8.0f, 0);
            }
        }
    } else {
        mqFn_1CD0(3);
        mqFn_1BAC(0x1C0071, 1, 3);
        mqFn_1DF0();
        HuPrcSleep(120);
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                Hu3DModelAttrReset(lbl_1_bss_1F0[i], HU3D_ATTR_DISPOFF);
                HuAudFXPlay(1290);
                fn_1_A678(i, 3, 8.0f, 0);
            }
        }
        HuPrcSleep(93);
        for (i = 0; i < 4; i++) {
            if (quizWork->playerF[i] != 0) {
                Hu3DModelAttrSet(lbl_1_bss_1F0[i], HU3D_ATTR_DISPOFF);
                fn_1_A678(i, 6, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
    }
}

void fn_1_186E8(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C006D, 1, 3);
    mqFn_1DF0();
}

void fn_1_18800(void)
{
    s32 playerNo[4];
    u32 name[4];
    s32 rank;
    s32 i;
    s32 num;
    s32 playerNum;
    u32 mess;

    rank = fn_1_6478();
    for (i = 0, num = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->rank[i] == rank) {
            playerNo[num] = i;
            name[num] = mqData_A0[quizWork->charNo[i]];
            num++;
        }
    }
    playerNum = num;
    if (playerNum == 1) {
        mess = 0x1C006E;
        mqFn_1E64(3, name[0], 0);
    } else if (playerNum == 2) {
        mess = 0x1C006F;
        mqFn_1E64(3, name[0], 0);
        mqFn_1E64(3, name[1], 1);
    } else if (playerNum == 3) {
        mess = 0x1C0070;
        mqFn_1E64(3, name[0], 0);
        mqFn_1E64(3, name[1], 1);
        mqFn_1E64(3, name[2], 2);
    }
    mqFn_1CD0(3);
    mqFn_1BAC(mess, 1, 3);
    mqFn_1DF0();
}

void fn_1_18B50(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0009, 1, 3);
    mqFn_1DF0();
}

void fn_1_18C68(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0066, 1, 3);
    mqFn_1DF0();
}

void fn_1_18D80(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0072, 1, 3);
    mqFn_1DF0();
}

void fn_1_18E98(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D0015, 1, 3);
    mqFn_1DF0();
}

void fn_1_18FEC(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D0016, 1, 3);
    mqFn_1DF0();
}

void fn_1_19140(s32 charNo)
{
    mqFn_1CD0(3);
    mqFn_1E64(3, mqData_A0[charNo], 0);
    mqFn_1BAC(0x1D000A, 1, 3);
    mqFn_1DF0();
}

void fn_1_19294(s32 playerNo)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0017, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001D, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001E, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1BAC(0x1D001F, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
    mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 0);
    mqFn_1BAC(0x1D0019, 1, 3);
    mqFn_1DF0();
}

void fn_1_1959C(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1D0020, 1, 3);
    mqFn_1DF0();
    HuPrcSleep(120);
}

/* Asks the player to name an opponent; returns the choice */
s16 fn_1_196BC(s32 playerNo)
{
    s32 i;
    s32 num;
    s32 playerNum;
    u8 mask;
    s16 choice;

    mask = 0;
    playerNum = quizWork->playerNum;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_9C[i] = -1;
        lbl_1_bss_90[i] = -1;
    }
    for (i = 0, num = 0; i < 4; i++) {
        if (i != playerNo && quizWork->playerF[i] != 0) {
            lbl_1_bss_9C[num] = i;
            lbl_1_bss_90[num] = quizWork->charNo[i];
            mask |= 1 << i;
            num++;
        }
    }
    mqFn_1CD0(3);
    if (playerNum == 2) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1BAC(0x1D001A, 1, 3);
    } else if (playerNum == 3) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[1]], 1);
        mqFn_1BAC(0x1D001B, 1, 3);
    } else if (playerNum == 4) {
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[0]], 0);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[1]], 1);
        mqFn_1E64(3, mqData_A0[lbl_1_bss_90[2]], 2);
        mqFn_1BAC(0x1D001C, 1, 3);
    }
    mqFn_1DF0();
    HuWinDisablePlayerSet(mqBss_8C, mask);
    choice = mqFn_1E30(-1);
    mqFn_12A4();
    return choice;
}

void fn_1_19C84(s32 playerNo)
{
    mqFn_1E64(3, mqData_A0[quizWork->charNo[playerNo]], 0);
    mqFn_1BAC(0x1D000A, 1, 3);
    mqFn_1DF0();
}

void fn_1_19D5C(void)
{
    Hu3DMotionSet(lbl_1_bss_23E, lbl_1_bss_1DC);
    Hu3DModelAttrReset(lbl_1_bss_23E, HU3D_MOTATTR_PAUSE);
    HuPrcSleep(frandmod(10) + 5);
    Hu3DModelAttrSet(lbl_1_bss_23E, HU3D_MOTATTR_PAUSE);
}

/* Switches the picture on the screen and the camera that is drawn: 0 the stage, 1 the panels */
void fn_1_19DD4(s32 no, s32 firstF, s32 flashF)
{
    switch (no) {
        case 0:
            if (firstF == 0) {
                Hu3DAnimKill(lbl_1_bss_242);
                Hu3DCameraLayerHookReset(4, 0);
            }
            lbl_1_bss_242 = Hu3DAnimCreate(lbl_1_bss_30, lbl_1_bss_23E, "vq_test");
            Hu3DCameraLayerHookSet(4, 0, fn_1_3FE4);
            fn_1_1A210();
            if (flashF != 0) {
                Hu3DModelAttrReset(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
                HuPrcSleep(10);
                Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
            }
            fn_1_1A270();
            Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
            Hu3DCameraPerspectiveSet(2, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 0, 0);
            break;
        case 1:
            if (firstF == 0) {
                Hu3DAnimKill(lbl_1_bss_240);
                Hu3DCameraLayerHookReset(4, 0);
            }
            lbl_1_bss_240 = Hu3DAnimCreate(lbl_1_bss_34, lbl_1_bss_23E, "vq_test");
            Hu3DCameraLayerHookSet(4, 0, fn_1_4030);
            Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 0, 0);
            Hu3DCameraPerspectiveSet(2, 20.0f, 10.0f, 20000.0f, 1.2f);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 640, 480);
            fn_1_1A210();
            if (flashF != 0) {
                Hu3DModelAttrReset(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
                HuPrcSleep(10);
                Hu3DModelAttrSet(lbl_1_bss_24C, HU3D_ATTR_DISPOFF);
            }
            fn_1_1A270();
            break;
    }
    lbl_1_bss_B2 = no;
}

void fn_1_1A210(void)
{
    if (quizWork->unk50 != 0) {
        Hu3DModelAttrSet(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrSet(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_1A270(void)
{
    if (quizWork->unk50 != 0) {
        Hu3DModelAttrReset(lbl_1_bss_252, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_254, HU3D_ATTR_DISPOFF);
    }
}

/* Creates the two spark particles; has no return value in retail either */
s32 fn_1_1A2D0(s16 cameraBit, s32 backF)
{
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particleP;
    s32 i;

    lbl_1_bss_AC = Hu3DParticleCreate(lbl_1_bss_58, 100);
    mdlId = lbl_1_bss_AC;
    particleP = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(mdlId, 100);
    if (backF == 0) {
        Hu3DParticleHookSet(mdlId, fn_1_1A968);
    } else {
        Hu3DParticleHookSet(mdlId, fn_1_1AC20);
    }
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = cameraBit;
    }
    lbl_1_bss_AA = Hu3DParticleCreate(lbl_1_bss_54, 100);
    mdlId = lbl_1_bss_AA;
    particleP = Hu3DData[mdlId].hookData;
    Hu3DParticleBlendModeSet(mdlId, HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(mdlId, 100);
    Hu3DParticleHookSet(mdlId, fn_1_1A968);
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = 4;
    }
}

/* Has no return value in retail either */
s32 fn_1_1A524(s16 cameraBit, s32 backF, s32 no)
{
    HU3D_PARTICLE *particleP;
    s32 i;

    if (no == 0) {
        lbl_1_bss_A8 = Hu3DParticleCreate(lbl_1_bss_58, 100);
        Hu3DParticleBlendModeSet(lbl_1_bss_A8, HU3D_PARTICLE_BLEND_ADDCOL);
    } else {
        lbl_1_bss_A8 = Hu3DParticleCreate(lbl_1_bss_54, 100);
        Hu3DParticleBlendModeSet(lbl_1_bss_A8, HU3D_PARTICLE_BLEND_ADDCOL);
    }
    particleP = Hu3DData[lbl_1_bss_A8].hookData;
    Hu3DModelLayerSet(lbl_1_bss_A8, 6);
    Hu3DModelPosSet(lbl_1_bss_A8, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(lbl_1_bss_A8, 100);
    if (backF == 0) {
        Hu3DParticleHookSet(lbl_1_bss_A8, fn_1_1A968);
    } else {
        Hu3DParticleHookSet(lbl_1_bss_A8, fn_1_1AC20);
    }
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i], 0, sizeof(HU3D_PARTICLE_DATA));
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = cameraBit;
    }
}

void fn_1_1A6E8(void)
{
    Hu3DModelKill(lbl_1_bss_AC);
    Hu3DModelKill(lbl_1_bss_AA);
}

void fn_1_1A724(float x, float y, float z, s32 no, float rotY)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_MODELID mdlId;
    HU3D_PARTICLE *particleP;
    s32 i;
    HuVecF pos;

    if (no == 0) {
        mdlId = lbl_1_bss_AC;
    } else {
        mdlId = lbl_1_bss_AA;
    }
    Hu3DModelRotSet(mdlId, 0.0f, rotY, 0.0f);
    Hu3DModelPosSet(mdlId, x, y, z);
    particleP = Hu3DData[mdlId].hookData;
    data = particleP->data;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

void fn_1_1A854(float x, float y, float z, float rotY)
{
    HU3D_PARTICLE *particleP;
    HU3D_PARTICLE_DATA *data;
    s32 i;
    HuVecF pos;

    Hu3DModelRotSet(lbl_1_bss_A8, 0.0f, rotY, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_A8, x, y, z);
    particleP = Hu3DData[lbl_1_bss_A8].hookData;
    data = particleP->data;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

/* The sparks fly outwards */
void fn_1_1A968(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float angle;
    float speed;
    s32 colorNo;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            angle = 2.0f * frandf();
            speed = frandf();
            colorNo = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 3.0 * (speed * sin(M_PI * angle));
            data->vel.y = 3.0 * (speed * cos(M_PI * angle));
            data->vel.z = 0.0f;
            data->pos.x += 20.0 * (speed * sin(M_PI * angle));
            data->pos.y += 20.0 * (speed * cos(M_PI * angle));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 20;
        }
        if (data->time == 1) {
            alpha = data->color.a - 10;
            data->pos.y += data->vel.y;
            data->parManId++;
            data->pos.x += data->vel.x;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

/* The sparks fly inwards */
void fn_1_1AC20(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 i;
    s32 alpha;
    float angle;
    float speed;
    s32 colorNo;

    data = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->time == 0) {
            angle = 2.0f * frandf();
            speed = frandf();
            colorNo = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 3.0 * (speed * sin(M_PI * angle));
            data->vel.y = 3.0 * (speed * cos(M_PI * angle));
            data->vel.z = 0.0f;
            data->pos.x += 80.0 * (speed * sin(M_PI * angle));
            data->pos.y += 80.0 * (speed * cos(M_PI * angle));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 20;
        }
        if (data->time == 1) {
            alpha = data->color.a - 8;
            data->pos.y -= data->vel.y;
            data->parManId++;
            data->pos.x -= data->vel.x;
            if (alpha <= 0) {
                alpha = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = alpha;
        }
    }
}

GXColor lbl_1_data_DF7 = { 255, 255, 255, 255 };

/* Fades the colour out */
void fn_1_1AED8(s16 time)
{
    QUIZ_FADE *fade;
    float timeF;

    if (lbl_1_bss_28) {
        if (time <= 0) {
            time = 1;
        }
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        fade->timeMax = time;
        OSs16tof32(&time, &timeF);
        fade->speed = (float)-fade->color.a / timeF;
        fade->stopF = 0;
        fade->time = fade->timeMax;
    }
}

/* Fades the display to black up to an alpha */
void fn_1_1AFC4(s16 time, u8 alpha)
{
    QUIZ_FADE *fade;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        fade->killF = 1;
        while (lbl_1_bss_28) {
            HuPrcVSleep();
        }
    }
    lbl_1_bss_28 = omAddObjEx(lbl_1_bss_288, 101, 0, 0, OM_GRP_NONE, fn_1_1B28C);
    omSetStatBit(lbl_1_bss_28, OM_STAT_SPRPAUSE | OM_STAT_NOPAUSE);
    if (time <= 0) {
        time = 1;
    }
    fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
    fade->killF = 0;
    fade->stopF = 0;
    fade->color.r = 0;
    fade->color.g = 0;
    fade->color.b = 0;
    fade->color.a = 0;
    fade->alphaMax = alpha;
    fade->speed = (float)(alpha - fade->color.a) / (float)time;
    fade->time = time;
    fade->timeMax = time;
    fade->mdlId = Hu3DHookFuncCreate(fn_1_1B3EC);
    Hu3DModelCameraSet(fade->mdlId, HU3D_CAM2);
    Hu3DModelLayerSet(fade->mdlId, 1);
}

/* Whether the fade has reached its end */
s32 fn_1_1B18C(void)
{
    QUIZ_FADE *fade;

    if (!lbl_1_bss_28) {
        return TRUE;
    } else {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        return (fade->stopF != 0) ? TRUE : FALSE;
    }
}

void fn_1_1B1F8(u16 cameraBit)
{
    QUIZ_FADE *fade;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        Hu3DModelCameraSet(fade->mdlId, cameraBit);
    }
}

s32 fn_1_1B250(void)
{
    return (lbl_1_bss_28 != NULL) ? FALSE : TRUE;
}

void fn_1_1B28C(OMOBJ *obj)
{
    QUIZ_FADE *fade;
    float alpha;

    fade = omObjGetWork(obj, QUIZ_FADE);
    if (fade->killF != 0) {
        if (fade->mdlId != HU3D_MODELID_NONE) {
            Hu3DModelKill(fade->mdlId);
        }
        lbl_1_bss_28 = NULL;
        omDelObjEx(HuPrcCurrentGet(), obj);
    } else if (fade->stopF == 0) {
        OSu8tof32(&fade->color.a, &alpha);
        alpha += fade->speed;
        OSf32tou8(&alpha, &fade->color.a);
        if (fade->time > 0) {
            fade->time--;
        } else if (fade->speed > 0.0f) {
            fade->stopF = 1;
            fade->color.a = fade->alphaMax;
        } else {
            fade->killF = 1;
        }
    }
}

void fn_1_1B3EC(HU3D_MODEL *modelP, Mtx *mtx)
{
    QUIZ_FADE *fade;
    float left;
    float right;
    float top;
    float bottom;
    Mtx44 proj;
    Mtx modelView;

    if (lbl_1_bss_28) {
        fade = omObjGetWork(lbl_1_bss_28, QUIZ_FADE);
        left = 0.0f;
        right = 640.0f;
        top = 0.0f;
        bottom = 480.0f;
        C_MTXOrtho(proj, top, bottom, left, right, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(modelView);
        GXLoadPosMtxImm(modelView, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXSetViewport(0.0f, 0.0f, right, 1.0f + bottom, 0.0f, 1.0f);
        GXSetScissor(0, 0, right, 1.0f + bottom);
        GXClearVtxDesc();
        GXSetChanMatColor(GX_COLOR0A0, fade->color);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(left, top);
        GXPosition2u16(right, top);
        GXPosition2u16(right, bottom);
        GXPosition2u16(left, bottom);
        GXSetChanMatColor(GX_COLOR0A0, lbl_1_data_DF7);
    }
}

/* The tutorial: the places the pointer points at */
HuVec2f lbl_1_data_DFC[5] = { { 252.0f, 99.0f }, { 252.0f, 144.0f }, { 252.0f, 189.0f }, { 252.0f, 234.0f }, { 252.0f, 279.0f } };
HuVec2f lbl_1_data_E24[5] = { { 279.0f, 108.0f }, { 330.0f, 108.0f }, { 379.0f, 108.0f }, { 428.0f, 108.0f }, { 477.0f, 108.0f } };
HuVec2f lbl_1_data_E4C[3] = { { 327.0f, 97.0f }, { 372.0f, 97.0f }, { 327.0f, 142.0f } };

/* The pointer: swings up, down or to the upper right */
void fn_1_1B7B4(void)
{
    float angle;
    float ofs;

    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        ofs = 5.0 * sin(M_PI * angle / 180.0);
        if (lbl_1_bss_30C == 0) {
            HuSprBankSet(lbl_1_bss_310, 0, 0);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x, lbl_1_bss_304.y - ofs);
        } else if (lbl_1_bss_30C == 1) {
            HuSprBankSet(lbl_1_bss_310, 0, 1);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x, lbl_1_bss_304.y + ofs);
        } else if (lbl_1_bss_30C == 2) {
            HuSprBankSet(lbl_1_bss_310, 0, 2);
            HuSprPosSet(lbl_1_bss_310, 0, lbl_1_bss_304.x + ofs, lbl_1_bss_304.y - ofs);
        }
        angle += 18.0f;
    }
}

void fn_1_1B94C(void)
{
    s32 i;

    lbl_1_bss_30C = 0;
    for (i = 0; i < 5; i++) {
        lbl_1_bss_304.x = lbl_1_data_E24[i].x;
        lbl_1_bss_304.y = lbl_1_data_E24[i].y;
        HuPrcSleep(120);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* The tutorial */
void fn_1_1B9D4(void)
{
    HuPrcChildCreate(fn_1_1BBD8, 100, 0x1000, 0, lbl_1_bss_288);
    mqFn_1FC0(7);
    fn_1_1DFDC();
    HuPrcChildCreate(fn_1_1BB18, 100, 0x1000, 0, lbl_1_bss_288);
    fn_1_A838(lbl_1_data_534, 90, HU3D_CAM2);
    fn_1_19DD4(0, 1, 1);
    fn_1_1D994();
    fn_1_1D580();
    fn_1_1CD58();
    fn_1_1CAE4();
    fn_1_1BE00();
}

/* The hosts step aside */
void fn_1_1BB18(void)
{
    HuVecF pos2;
    HuVecF pos1;
    float ofs;
    s32 i;

    Hu3DModelPosGet(lbl_1_bss_2A6[0], &pos1);
    Hu3DModelPosGet(lbl_1_bss_2A6[1], &pos2);
    ofs = 0.0f;
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
        ofs += 5.0f;
        Hu3DModelPosSet(lbl_1_bss_2A6[0], pos1.x - ofs, pos1.y, pos1.z);
        Hu3DModelPosSet(lbl_1_bss_2A6[1], pos2.x + ofs, pos2.y, pos2.z);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* Start leaves the tutorial */
void fn_1_1BBD8(void)
{
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    do {
        HuPrcVSleep();
    } while (!(HuPadBtnDown[0] & PAD_BUTTON_START));
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    fn_1_A790(0, 20);
    omOvlHisChg(0, 102, 2, his->stat);
    omOvlReturnEx(0, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

/* Turns a panel over and shows another picture on it */
void fn_1_1BC74(s32 row, s32 col, s32 bank)
{
    float angle;
    s32 changeF;
    HU3D_MODELID mdlId;
    float ofs;

    changeF = FALSE;
    mdlId = lbl_1_bss_198[row][col];
    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        ofs = 360.0 * sin(M_PI * angle / 180.0);
        angle += 1.5f;
        Hu3DModelRotSet(lbl_1_bss_198[row][col], 0.0f, 180.0f + ofs, 0.0f);
        if (angle >= 45.0f && !changeF) {
            changeF = TRUE;
            fn_1_DD68(row, col, bank);
        }
        if (angle >= 90.0f) {
            break;
        }
    }
}

void fn_1_1BE00(void)
{
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001B, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001C, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F001D, 1, 1);
    mqFn_1DF0();
}

void fn_1_1C300(s32 row, s32 col)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F0017, 1, 1);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 1);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F0018, 1, 0);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 2);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1F0019, 1, 1);
    mqFn_1DF0();
    fn_1_1BC74(row, col, 3);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1F001A, 1, 0);
    mqFn_1DF0();
}

void fn_1_1CAE4(void)
{
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_304.x = lbl_1_data_E4C[2].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[2].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0016, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    fn_1_CE28(0, 1, 0, 1);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1CD58(void)
{
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_30C = 2;
    lbl_1_bss_304.x = lbl_1_data_E4C[0].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[0].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0012, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_304.x = lbl_1_data_E4C[1].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[1].y;
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0013, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    lbl_1_bss_304.x = lbl_1_data_E4C[0].x;
    lbl_1_bss_304.y = lbl_1_data_E4C[0].y;
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0014, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    fn_1_CE28(0, 0, 8, 0);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0015, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1D580(void)
{
    lbl_1_bss_70 = HuPrcChildCreate(fn_1_1B94C, 100, 0x1000, 0, lbl_1_bss_288);
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0010, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1CD0(1);
    fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F0011, 1, 1);
    mqFn_1DF0();
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcKill(lbl_1_bss_70);
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1D994(void)
{
    s32 i;

    mqFn_1CD0(0);
    fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
    mqFn_1BAC(0x1F000A, 1, 0);
    mqFn_1DF0();
    fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
    HuSprAttrReset(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
    for (i = 0; i < 5;) {
        lbl_1_bss_304.x = lbl_1_data_DFC[i].x;
        lbl_1_bss_304.y = lbl_1_data_DFC[i].y;
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F000B, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        if (i >= 5) {
            break;
        }
        lbl_1_bss_304.x = lbl_1_data_DFC[i].x;
        lbl_1_bss_304.y = lbl_1_data_DFC[i].y;
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F000B, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        if (i >= 5) {
            break;
        }
    }
    HuSprAttrSet(lbl_1_bss_310, 0, HUSPR_ATTR_DISPOFF);
}

void fn_1_1DFDC(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        mqFn_1CD0(0);
        fn_1_A3B4(0, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F0000, 1, 0);
        mqFn_1DF0();
        fn_1_A3B4(0, 0, 8.0f, HU3D_MOTATTR_LOOP);
        i++;
        mqFn_1CD0(1);
        fn_1_A3B4(1, 1, 8.0f, HU3D_MOTATTR_LOOP);
        mqFn_1BAC(i + 0x1F0000, 1, 1);
        mqFn_1DF0();
        fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
    }
    fn_1_A3B4(1, 0, 8.0f, HU3D_MOTATTR_LOOP);
}

/* Shakes the camera */
void fn_1_1E3F8(u16 time, float power, float decay, float speed)
{
    lbl_1_bss_4C = time;
    lbl_1_bss_44 = power;
    lbl_1_bss_40 = decay;
    lbl_1_bss_38 = speed;
    lbl_1_bss_3C = 90.0f;
}

void fn_1_1E448(void)
{
    while (1) {
        HuPrcVSleep();
        lbl_1_bss_50 = 0.0f;
        if (lbl_1_bss_4C > 0) {
            lbl_1_bss_50 = lbl_1_bss_44 * sin(M_PI * lbl_1_bss_3C / 180.0);
            lbl_1_bss_3C += lbl_1_bss_38;
            lbl_1_bss_44 *= lbl_1_bss_40;
            lbl_1_bss_4C--;
            CenterM[2].y = lbl_1_data_5F8.center.y + lbl_1_bss_50;
        }
    }
}

/* The hosts' last words, by the result; has no return value in retail either */
s32 fn_1_1E56C(void)
{
    s32 i;
    s32 lowF;
    s32 diff;
    s32 num;
    s32 sorted[4];
    s32 charNo[4];
    s32 score[4];
    s32 order[4];

    for (i = 0; i < 4; i++) {
        sorted[i] = quizWork->score[i];
        order[i] = quizWork->score[i];
    }
    fn_1_A97C(sorted, 4);
    for (i = 0; i < 4; i++) {
        charNo[i] = quizWork->charNo[i];
        score[i] = quizWork->score[i];
    }
    fn_1_AA1C(order, charNo, score, 4);
    if (score[0] <= 19) {
        lowF = TRUE;
    } else {
        lowF = FALSE;
    }
    if (lowF) {
        if (fn_1_632C()) {
            fn_1_1EC38();
        } else {
            fn_1_1EE70();
        }
    } else if (fn_1_1EA90()) {
        fn_1_1FE98();
    } else {
        num = fn_1_1EAFC();
        switch (num) {
            case 1:
                diff = fn_1_1EB70();
                if (diff >= 150) {
                    fn_1_1F0A8(charNo[0]);
                } else if (diff >= 100) {
                    fn_1_1F318(charNo[0]);
                } else if (diff >= 50) {
                    fn_1_1F4A0(charNo[0]);
                } else if (diff >= 20) {
                    fn_1_1F628(charNo[0]);
                } else {
                    fn_1_1F7B0(diff);
                }
                break;
            case 2:
                fn_1_1F938(charNo[0], charNo[1]);
                break;
            case 3:
                if (quizWork->playerNum == 4) {
                    fn_1_1FC10(charNo[3]);
                }
                break;
        }
    }
}

/* Has no return value in retail either */
s32 fn_1_1E944(void)
{
    mqFn_1CD0(3);
    mqFn_1BAC(0x1C0045, 1, 3);
    mqFn_1DF0();
    mqFn_1C80();
}

s32 fn_1_1EA90(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->rank[i] != 1) {
            return FALSE;
        }
    }
    return TRUE;
}

/* The number of winners */
s32 fn_1_1EAFC(void)
{
    s32 i;
    s32 num;

    num = 0;
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0 && quizWork->rank[i] == 1) {
            num++;
        }
    }
    return num;
}

/* How far the winner is ahead of the second */
s32 fn_1_1EB70(void)
{
    s32 i;
    s32 first;
    s32 second;

    first = 0;
    second = 0;
    for (i = 0; i < 4; i++) {
        if (quizWork->playerF[i] != 0) {
            if (quizWork->rank[i] == 1) {
                first = quizWork->score[i];
            }
            if (quizWork->rank[i] == 2) {
                second = quizWork->score[i];
            }
        }
    }
    return first - second;
}

void fn_1_1EC38(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000E, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000F, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1EE70(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000C, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000D, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F0A8(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200000, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x200001, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F318(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200002, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F4A0(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200003, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F628(s32 charNo)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[charNo], 0);
    mqFn_1BAC(0x200004, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F7B0(s32 num)
{
    char str[16];

    mqFn_1CD0(1);
    sprintf(str, "%d", num);
    mqFn_1E64(1, (u32)str, 0);
    mqFn_1BAC(0x200005, 1, 1);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1F938(s32 playerNo1, s32 playerNo2)
{
    mqFn_1CD0(1);
    mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo1]], 0);
    mqFn_1E64(1, mqData_A0[quizWork->charNo[playerNo2]], 1);
    mqFn_1BAC(0x200006, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x200007, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1FC10(s32 playerNo)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x200008, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1E64(0, mqData_A0[quizWork->charNo[playerNo]], 0);
    mqFn_1BAC(0x200009, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}

void fn_1_1FE98(void)
{
    mqFn_1CD0(1);
    mqFn_1BAC(0x20000A, 1, 1);
    mqFn_1DF0();
    mqFn_1CD0(0);
    mqFn_1BAC(0x20000B, 1, 0);
    mqFn_1DF0();
    mqFn_1C80();
}
