BOOL fn_1_96E8(HuVecF *pos, HuVecF *vel, f32 radius)
{
    HuVecF wall;
    HuVecF normal;
    BOOL hitF = FALSE;

    pos->y = vel->y = 0.0f;
    PSVECAdd(pos, vel, pos);
    wall.x = 0.0f;
    wall.y = 0.0f;
    wall.z = -500.0f;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 1.0f;
    if (pos->z < wall.z + radius && vel->z < 0.0f) {
        hitF = TRUE;
    }
    wall.x = 0.0f;
    wall.y = 0.0f;
    wall.z = 500.0f;
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = -1.0f;
    if (pos->z > wall.z - radius && vel->z > 0.0f) {
        hitF = TRUE;
    }
    wall.x = -500.0f;
    wall.y = 0.0f;
    wall.z = 0.0f;
    normal.x = 1.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    if (pos->x < wall.x + radius && vel->x < 0.0f) {
        hitF = TRUE;
    }
    wall.x = 500.0f;
    wall.y = 0.0f;
    wall.z = 0.0f;
    normal.x = -1.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
    if (pos->x > wall.x - radius && vel->x > 0.0f) {
        hitF = TRUE;
    }
    return hitF;
}

f32 fn_1_99A4(HuVecF *pos, HuVecF *vel, f32 radius, u8 wallNo)
{
    HuVecF wall;
    HuVecF normal;
    f32 dist = 0.0f;

    pos->y = vel->y = 0.0f;
    PSVECAdd(pos, vel, pos);
    if (wallNo == 0) {
        wall.x = 0.0f;
        wall.y = 0.0f;
        wall.z = -500.0f;
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        if (pos->z < wall.z + radius) {
            dist = pos->z - (wall.z + radius);
        }
    }
    if (wallNo == 1) {
        wall.x = 0.0f;
        wall.y = 0.0f;
        wall.z = 500.0f;
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = -1.0f;
        if (pos->z > wall.z - radius) {
            dist = pos->z - (wall.z - radius);
        }
    }
    if (wallNo == 2) {
        wall.x = -500.0f;
        wall.y = 0.0f;
        wall.z = 0.0f;
        normal.x = 1.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
        if (pos->x < wall.x + radius) {
            dist = pos->x - (wall.x + radius);
        }
    }
    if (wallNo == 3) {
        wall.x = 500.0f;
        wall.y = 0.0f;
        wall.z = 0.0f;
        normal.x = -1.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
        if (pos->x > wall.x - radius) {
            dist = pos->x - (wall.x - radius);
        }
    }
    return dist;
}

void fn_1_9C7C(s16 no)
{
    f32 dot;
    s16 turnF;
    HuVecF dir;
    HuVecF stk;

    switch (lbl_1_bss_11C[no].state) {
        case 1:
            if (lbl_1_bss_11C[no].unk5C == 0) {
                lbl_1_bss_11C[no].unk30 = FALSE;
                if (lbl_1_bss_11C[no].stkX != 0 || lbl_1_bss_11C[no].stkY != 0) {
                    turnF = FALSE;
                    dir.x = 1.0f;
                    dir.y = dir.z = 0.0f;
                    fn_1_3FFC(dir, &dir, 0.0f, lbl_1_bss_11C[no].rot.y, 0.0f);
                    stk.x = lbl_1_bss_11C[no].stkX;
                    stk.y = 0.0f;
                    stk.z = -lbl_1_bss_11C[no].stkY;
                    fn_1_10C5C(&stk, &stk);
                    dot = dir.x * stk.x + dir.y * stk.y + dir.z * stk.z;
                    if (dot < -0.1) {
                        lbl_1_bss_11C[no].rotVel.y = -2.0f;
                        turnF = TRUE;
                    } else if (dot > 0.1) {
                        lbl_1_bss_11C[no].rotVel.y = 2.0f;
                        turnF = TRUE;
                    } else {
                        dir.x = dir.y = 0.0f;
                        dir.z = 1.0f;
                        fn_1_3FFC(dir, &dir, 0.0f, lbl_1_bss_11C[no].rot.y, 0.0f);
                        dot = dir.x * stk.x + dir.y * stk.y + dir.z * stk.z;
                        if (dot < 0.0f) {
                            lbl_1_bss_11C[no].rotVel.y = -2.0f;
                            turnF = TRUE;
                        }
                    }
                    if (turnF) {
                        if (!(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && (lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                            if (lbl_1_bss_11C[no].motNo != 3) {
                                fn_1_3C80(no, 3);
                                lbl_1_bss_11C[no].unk5C = 10;
                            }
                            Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP);
                            Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, HU3D_MOTATTR_REV);
                        } else {
                            if (lbl_1_bss_11C[no].motNo != 2) {
                                fn_1_3C80(no, 2);
                                lbl_1_bss_11C[no].unk5C = 10;
                            }
                            Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000005);
                            Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000002);
                        }
                    }
                    if (!turnF && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                        if (lbl_1_bss_11C[no].motNo != 1) {
                            fn_1_3C80(no, 1);
                            lbl_1_bss_11C[no].unk5C = 10;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000005);
                        Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000002);
                    }
                } else {
                    if (!(lbl_1_bss_11C[no].btn & PAD_BUTTON_A) && !(lbl_1_bss_11C[no].btn & PAD_BUTTON_B)) {
                        if (lbl_1_bss_11C[no].motNo != 1) {
                            fn_1_3C80(no, 1);
                            lbl_1_bss_11C[no].unk5C = 10;
                        }
                        Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000005);
                        Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000002);
                    }
                }
                if (lbl_1_bss_11C[no].btn & PAD_BUTTON_A) {
                    lbl_1_bss_11C[no].vel.x = lbl_1_bss_11C[no].vel.y = 0.0f;
                    lbl_1_bss_11C[no].vel.z = 2.5f;
                    fn_1_3FFC(lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel, lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z);
                    if (lbl_1_bss_11C[no].motNo != 2) {
                        fn_1_3C80(no, 2);
                        lbl_1_bss_11C[no].unk5C = 10;
                    }
                    Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000006);
                    Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000001);
                    lbl_1_bss_11C[no].unk30 = TRUE;
                    if (lbl_1_bss_FC[no] < 0) {
                        if (no == 0) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AB);
                        }
                        if (no == 1) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AC);
                        }
                        if (no == 2) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AD);
                        }
                        if (no == 3) {
                            lbl_1_bss_FC[no] = HuAudFXPlay(0x6AE);
                        }
                    }
                } else if (lbl_1_bss_11C[no].btn & PAD_BUTTON_B) {
                    lbl_1_bss_11C[no].vel.x = lbl_1_bss_11C[no].vel.y = 0.0f;
                    lbl_1_bss_11C[no].vel.z = -2.5f;
                    fn_1_3FFC(lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel, lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z);
                    if (lbl_1_bss_11C[no].motNo != 3) {
                        fn_1_3C80(no, 3);
                        lbl_1_bss_11C[no].unk5C = 10;
                    }
                    Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000003);
                    Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000004);
                    if (lbl_1_bss_FC[no] > 0) {
                        HuAudFXStop(lbl_1_bss_FC[no]);
                    }
                    lbl_1_bss_FC[no] = -1;
                } else {
                    if (lbl_1_bss_FC[no] > 0) {
                        HuAudFXStop(lbl_1_bss_FC[no]);
                    }
                    lbl_1_bss_FC[no] = -1;
                }
            } else {
                lbl_1_bss_11C[no].unk5C--;
                if (lbl_1_bss_11C[no].unk5C <= 0) {
                    lbl_1_bss_11C[no].unk5C = 0;
                }
                Hu3DModelAttrReset(lbl_1_bss_11C[no].unk5E, 0x40000005);
                Hu3DModelAttrSet(lbl_1_bss_11C[no].unk5E, 0x40000002);
                lbl_1_bss_11C[no].unk30 = FALSE;
            }
            break;
    }
}

void fn_1_B4A8(void)
{
    s16 i;
    s32 value;
    HuVecF to;
    HuVecF corner[4];

    for (i = 0; i < PLAYER_MAX; i++) {
        if (lbl_1_bss_11C[i].motNo == 2 || lbl_1_bss_11C[i].motNo == 3) {
            CharMotionSpeedSet(lbl_1_bss_11C[i].charNo, 1.5f);
        } else {
            CharMotionSpeedSet(lbl_1_bss_11C[i].charNo, 1.0f);
        }
        fn_1_3FFC(lbl_1_bss_11C[i].unk80, &corner[0], lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[0], &corner[0]);
        fn_1_3FFC(lbl_1_bss_11C[i].unk8C, &corner[1], lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[1], &corner[1]);
        lbl_1_bss_11C[i].pos.x += lbl_1_bss_11C[i].vel.x;
        lbl_1_bss_11C[i].pos.y += lbl_1_bss_11C[i].vel.y;
        lbl_1_bss_11C[i].pos.z += lbl_1_bss_11C[i].vel.z;
        lbl_1_bss_11C[i].rot.x += lbl_1_bss_11C[i].rotVel.x;
        lbl_1_bss_11C[i].rot.y += lbl_1_bss_11C[i].rotVel.y;
        lbl_1_bss_11C[i].rot.z += lbl_1_bss_11C[i].rotVel.z;
        Hu3DModelPosSetV(lbl_1_bss_11C[i].unk5E, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].unk5E, &lbl_1_bss_11C[i].rot);
        Hu3DModelPosSetV(lbl_1_bss_11C[i].unk60, &lbl_1_bss_11C[i].pos);
        Hu3DModelRotSetV(lbl_1_bss_11C[i].unk60, &lbl_1_bss_11C[i].rot);
        if (lbl_1_bss_11C[i].unk2C == 0) {
            fn_1_3EB0(i);
        } else {
            Hu3DModelPosSetV(lbl_1_bss_11C[i].mdlId, &lbl_1_bss_11C[i].pos);
        }
        Hu3DModelRotSetV(lbl_1_bss_11C[i].mdlId, &lbl_1_bss_11C[i].rot);
        fn_1_3FFC(lbl_1_bss_11C[i].unk8C, &corner[2], lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[2], &corner[2]);
        fn_1_3FFC(lbl_1_bss_11C[i].unk80, &corner[3], lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[3], &corner[3]);
        lbl_1_bss_11C[i].vel.x = lbl_1_bss_11C[i].vel.y = lbl_1_bss_11C[i].vel.z = lbl_1_bss_11C[i].rotVel.x = lbl_1_bss_11C[i].rotVel.y
            = lbl_1_bss_11C[i].rotVel.z = 0.0f;
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        if (lbl_1_bss_11C[i].unk30 != 0 && (lbl_1_bss_11C[i].state < 5 || lbl_1_bss_11C[i].state > 6)) {
            value = fn_1_20D0(corner[0], corner[1], corner[2], corner[3]);
            lbl_1_bss_11C[i].unk34 += value;
            while (lbl_1_bss_11C[i].unk34 >= 90) {
                fn_1_40BC(corner[0], corner[1], corner[2], corner[3], &corner[0]);
                fn_1_F6E0(i, &to);
                fn_1_1054C(corner[0], to, i, 90);
                lbl_1_bss_11C[i].unk34 -= 90;
            }
        }
    }
}

void fn_1_C2AC(void)
{
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        fn_1_3C80(i, 1);
        if (lbl_1_bss_FC[i] > 0) {
            HuAudFXStop(lbl_1_bss_FC[i]);
        }
        lbl_1_bss_FC[i] = -1;
    }
}

void fn_1_C4E4(s16 winF)
{
    s16 winner[PLAYER_MAX];
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        winner[i] = -1;
        fn_1_3C80(i, 1);
    }
    if (winF & (1 << 0)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[0].playerNo, 10);
        winner[0] = lbl_1_bss_11C[0].charNo;
    }
    if (winF & (1 << 1)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[1].playerNo, 10);
        winner[1] = lbl_1_bss_11C[1].charNo;
    }
    if (winF & (1 << 2)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[2].playerNo, 10);
        winner[2] = lbl_1_bss_11C[2].charNo;
    }
    if (winF & (1 << 3)) {
        GWMgCoinBonusSet(lbl_1_bss_11C[3].playerNo, 10);
        winner[3] = lbl_1_bss_11C[3].charNo;
    }
    MgSeqWinnerSet(winner[0], winner[1], winner[2], winner[3]);
}

BOOL fn_1_C850(s16 time)
{
    s16 i = 0;

    switch (lbl_1_bss_11C[i].state) {
        case 2:
            for (i = 0; i < PLAYER_MAX; i++) {
                lbl_1_bss_11C[i].state = 3;
            }
            break;
        case 3:
            for (i = 0; i < PLAYER_MAX; i++) {
                HuAudFXStop(lbl_1_bss_10C[i]);
            }
            WipeCreate(WIPE_MODE_OUT, 6, 60);
            for (i = 0; i < PLAYER_MAX; i++) {
                lbl_1_bss_11C[i].state = 4;
            }
            break;
        case 4:
            if (!WipeCheck()) {
                lbl_1_bss_125C = fn_1_FA48();
                fn_1_C4E4(lbl_1_bss_125C);
                fn_1_F2A4();
                fn_1_FC40();
                fn_1_1A7C();
                fn_1_106C0();
                for (i = 0; i < PLAYER_MAX; i++) {
                    lbl_1_bss_11C[i].state = 5;
                    lbl_1_bss_11C[i].unk2C = 1;
                    Hu3DModelAttrSet(lbl_1_bss_11C[i].unk5E, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_11C[i].unk60, HU3D_ATTR_DISPOFF);
                    lbl_1_bss_11C[i].pos = lbl_1_data_BC[i];
                    lbl_1_bss_11C[i].rot.y = 0.0f;
                    fn_1_3C80(i, 0);
                }
                WipeCreate(WIPE_MODE_IN, 6, 60);
                lbl_1_bss_F8 = -1;
            }
            break;
        case 5:
            if (!WipeCheck()) {
                if (lbl_1_bss_F8 > 0) {
                    lbl_1_bss_F8--;
                    if (lbl_1_bss_F8 <= 0) {
                        for (i = 0; i < PLAYER_MAX; i++) {
                            lbl_1_bss_11C[i].state = 6;
                        }
                    }
                } else {
                    lbl_1_bss_F8 = 50;
                }
            }
            break;
        case 6:
            for (i = 0; i < PLAYER_MAX; i++) {
                lbl_1_bss_11C[i].state = 6;
            }
            return TRUE;
        default:
            for (i = 0; i < PLAYER_MAX; i++) {
                lbl_1_bss_11C[i].state = 2;
            }
            break;
    }
    fn_1_B4A8();
    return FALSE;
}

void fn_1_D0C8(void)
{
    s16 i;
    f32 maxTime;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (lbl_1_bss_11C[i].motNo != 4 && lbl_1_bss_11C[i].motNo != 5) {
            if (lbl_1_bss_125C & (1 << i)) {
                fn_1_3C80(i, 4);
                lbl_1_bss_11C[i].rot.y = 0.0f;
            } else {
                fn_1_3C80(i, 5);
                lbl_1_bss_11C[i].rot.y = 0.0f;
            }
        } else if (lbl_1_bss_11C[i].motNo == 4 || lbl_1_bss_11C[i].motNo == 5) {
            if (CharMotionShiftIDGet(lbl_1_bss_11C[i].charNo) < 0) {
                maxTime = CharMotionMaxTimeGet(lbl_1_bss_11C[i].charNo);
                if (CharMotionTimeGet(lbl_1_bss_11C[i].charNo) + Hu3DData[lbl_1_bss_11C[i].mdlId].motWork.speed >= maxTime) {
                    CharModelAttrSet(lbl_1_bss_11C[i].charNo, 0x40000002);
                }
            }
        }
    }
    fn_1_B4A8();
}

void fn_1_D61C(void)
{
    s16 i;
    s16 deadX = 6;
    s16 deadY = 6;

    for (i = 0; i < PLAYER_MAX; i++) {
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
        lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
        lbl_1_bss_11C[i].stkX = HuPadStkX[lbl_1_bss_11C[i].padNo];
        if (-deadX < lbl_1_bss_11C[i].stkX && lbl_1_bss_11C[i].stkX < deadX) {
            lbl_1_bss_11C[i].stkX = 0;
        }
        lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkX / 5.6f;
        lbl_1_bss_11C[i].stkX *= 5;
        if (lbl_1_bss_11C[i].stkX > 56) {
            lbl_1_bss_11C[i].stkX = 56;
        }
        if (lbl_1_bss_11C[i].stkX < -56) {
            lbl_1_bss_11C[i].stkX = -56;
        }
        lbl_1_bss_11C[i].stkY = HuPadStkY[lbl_1_bss_11C[i].padNo];
        if (-deadY < lbl_1_bss_11C[i].stkY && lbl_1_bss_11C[i].stkY < deadY) {
            lbl_1_bss_11C[i].stkY = 0;
        }
        lbl_1_bss_11C[i].stkY = lbl_1_bss_11C[i].stkY / 5.6f;
        lbl_1_bss_11C[i].stkY *= 5;
        if (lbl_1_bss_11C[i].stkY > 56) {
            lbl_1_bss_11C[i].stkY = 56;
        }
        if (lbl_1_bss_11C[i].stkY < -56) {
            lbl_1_bss_11C[i].stkY = -56;
        }
        lbl_1_bss_11C[i].btn = HuPadBtn[lbl_1_bss_11C[i].padNo];
        lbl_1_bss_11C[i].btnDown = HuPadBtnDown[lbl_1_bss_11C[i].padNo];
    }
}

void fn_1_DAE8(void)
{
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        lbl_1_bss_11C[i].unkA0 = 0;
        lbl_1_bss_11C[i].unkB0 = 0;
        lbl_1_bss_11C[i].unkB4 = frandmod(60) * -1;
        if (lbl_1_bss_11C[i].unkB4 == 0) {
            lbl_1_bss_11C[i].unkB4 = -1;
        }
        lbl_1_bss_11C[i].unkB6 = 0;
    }
}

void fn_1_DBDC(s16 no)
{
    s16 time = 0;

    if (no < 0) {
        no = 0;
    }
    if (no >= PLAYER_MAX) {
        no = PLAYER_MAX - 1;
    }
    switch (lbl_1_bss_11C[no].dif) {
        case 0:
            time = frandmod(60) + 60;
            break;
        case 1:
            time = frandmod(45) + 45;
            break;
        case 2:
            time = frandmod(30) + 30;
            break;
        case 3:
            time = frandmod(30) + 30;
            break;
    }
    if (lbl_1_bss_11C[no].unkB0 <= 0) {
        lbl_1_bss_11C[no].unkB0 = time;
    }
}

void fn_1_DCF4(s16 no)
{
    if (no < 0) {
        no = 0;
    }
    if (no >= PLAYER_MAX) {
        no = PLAYER_MAX - 1;
    }
    if (lbl_1_bss_11C[no].unkB2 == 0) {
        lbl_1_bss_11C[no].unkB2 = 1;
    }
}

void fn_1_DD54(void)
{
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (lbl_1_bss_11C[i].comF) {
            lbl_1_bss_11C[i].stkX = lbl_1_bss_11C[i].stkY = 0;
            lbl_1_bss_11C[i].btn = lbl_1_bss_11C[i].btnDown = 0;
            fn_1_DE20(i);
        }
    }
}

void fn_1_DE20(s16 no)
{
    s16 x;
    s16 z;
    s16 xMax;
    s16 zMax;
    s16 i;
    s16 moveTime;
    s16 waitTime;
    s16 valueMin;
    f32 mag;
    f32 temp;
    HuVecF dir;
    HuVecF diff;
    HuVecF side;

    switch (lbl_1_bss_11C[no].dif) {
        case 0:
            moveTime = frandmod(30) + 165;
            waitTime = frandmod(30) + 105;
            valueMin = 0;
            break;
        case 1:
            moveTime = frandmod(30) + 75;
            waitTime = frandmod(30) + 195;
            valueMin = 100;
            break;
        case 2:
            moveTime = frandmod(30) + 16;
            waitTime = frandmod(30) + 255;
            valueMin = 200;
            break;
        case 3:
            moveTime = 0;
            waitTime = 300;
            valueMin = 400;
            break;
    }
    if (!lbl_1_bss_11C[no].unkA0) {
        xMax = fn_1_1D84();
        zMax = fn_1_1D7C();
        x = frandmod(xMax);
        z = frandmod(zMax);
        i = fn_1_1EF4(z, x);
        if (i > valueMin) {
            fn_1_1F54(z, x, &dir);
            PSVECSubtract(&dir, &lbl_1_bss_11C[no].pos, &diff);
            mag = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (mag >= 10000.0f) {
                lbl_1_bss_11C[no].unkA4 = dir;
                lbl_1_bss_11C[no].unkA0 = TRUE;
            }
        }
    }
    if (lbl_1_bss_11C[no].unkA0) {
        mag = 2000000.0f;
        for (i = 0; i < PLAYER_MAX; i++) {
            if (no != i) {
                PSVECSubtract(&lbl_1_bss_11C[i].pos, &lbl_1_bss_11C[no].pos, &side);
                temp = PSVECSquareMag(&side);
                if (mag >= temp) {
                    mag = temp;
                    diff = side;
                }
            }
        }
        mag = PSVECSquareMag(&diff);
        temp = PSVECMag(&lbl_1_bss_11C[no].unk48);
        temp += lbl_1_bss_11C[no].unk54;
        temp *= temp;
        temp *= 2.0f;
        if (mag < temp) {
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_3FFC(dir, &dir, 0.0f, lbl_1_bss_11C[no].rot.y, 0.0f);
            fn_1_10C5C(&dir, &dir);
            side.x = 1.0f;
            side.y = side.z = 0.0f;
            fn_1_3FFC(side, &side, 0.0f, lbl_1_bss_11C[no].rot.y, 0.0f);
            mag = PSVECDotProduct(&side, &diff);
            if (mag < 0.0f) {
                fn_1_3FFC(dir, &dir, 0.0f, 90.0f, 0.0f);
            } else {
                fn_1_3FFC(dir, &dir, 0.0f, -90.0f, 0.0f);
            }
        } else {
            PSVECSubtract(&lbl_1_bss_11C[no].unkA4, &lbl_1_bss_11C[no].pos, &dir);
            fn_1_10C5C(&dir, &dir);
        }
        lbl_1_bss_11C[no].stkY = 56.0f * -dir.z;
        lbl_1_bss_11C[no].stkX = 56.0f * dir.x;
        diff.x = diff.y = 0.0f;
        diff.z = 1.0f;
        fn_1_3FFC(diff, &diff, 0.0f, lbl_1_bss_11C[no].rot.y, 0.0f);
        fn_1_10C5C(&diff, &diff);
        mag = fn_1_10E3C(dir.x, dir.z);
        temp = fn_1_10E3C(diff.x, diff.z);
        mag -= temp;
        if (mag < 0.0f) {
            mag *= -1.0f;
        }
        if (mag < 10.0f) {
            lbl_1_bss_11C[no].stkX = 0;
            lbl_1_bss_11C[no].stkY = 0;
        }
        lbl_1_bss_11C[no].btn = PAD_BUTTON_A;
        PSVECSubtract(&lbl_1_bss_11C[no].unkA4, &lbl_1_bss_11C[no].pos, &dir);
        mag = PSVECSquareMag(&dir);
        temp = lbl_1_bss_11C[no].unk7C * lbl_1_bss_11C[no].unk7C;
        if (mag < temp) {
            lbl_1_bss_11C[no].unkA0 = FALSE;
        }
    }
    if (lbl_1_bss_11C[no].unkB4 < 0) {
        lbl_1_bss_11C[no].unkB4++;
        if (lbl_1_bss_11C[no].unkB4 >= 0) {
            lbl_1_bss_11C[no].unkB4 = moveTime;
            lbl_1_bss_11C[no].unkB6 = 0;
        }
    } else if (lbl_1_bss_11C[no].unkB4 > 0) {
        lbl_1_bss_11C[no].unkB4--;
        if (lbl_1_bss_11C[no].unkB4 > 0) {
            if (lbl_1_bss_11C[no].unkB6 == 0) {
                lbl_1_bss_11C[no].unkB6 = frandmod(10) - 5;
                if (lbl_1_bss_11C[no].unkB6 < 0) {
                    lbl_1_bss_11C[no].unkB6 -= 45;
                } else {
                    lbl_1_bss_11C[no].unkB6 += 45;
                }
            } else {
                dir.x = dir.y = 0.0f;
                dir.z = 1.0f;
                if (lbl_1_bss_11C[no].unkB6 < 0) {
                    fn_1_3FFC(dir, &diff, 0.0f, 45.0f + lbl_1_bss_11C[no].rot.y, 0.0f);
                    fn_1_10C5C(&diff, &diff);
                    lbl_1_bss_11C[no].stkX = 56.0f * diff.x;
                    lbl_1_bss_11C[no].stkY = -1.0f * (56.0f * diff.z);
                    lbl_1_bss_11C[no].unkB6++;
                    if (lbl_1_bss_11C[no].unkB6 > 0) {
                        lbl_1_bss_11C[no].unkB6 = 0;
                    }
                } else {
                    fn_1_3FFC(dir, &side, 0.0f, lbl_1_bss_11C[no].rot.y - 45.0f, 0.0f);
                    fn_1_10C5C(&side, &side);
                    lbl_1_bss_11C[no].stkX = 56.0f * side.x;
                    lbl_1_bss_11C[no].stkY = -1.0f * (56.0f * side.z);
                    lbl_1_bss_11C[no].unkB6--;
                    if (lbl_1_bss_11C[no].unkB6 < 0) {
                        lbl_1_bss_11C[no].unkB6 = 0;
                    }
                }
            }
            lbl_1_bss_11C[no].unkB0 = 0;
            lbl_1_bss_11C[no].unkA0 = FALSE;
            lbl_1_bss_11C[no].btn = 0;
            lbl_1_bss_11C[no].btnDown = 0;
        } else {
            lbl_1_bss_11C[no].unkB4 = -waitTime;
        }
    }
    if (lbl_1_bss_11C[no].unkB2 != 0) {
        if (lbl_1_bss_11C[no].unkB2 == 1) {
            lbl_1_bss_11C[no].unkA4.x *= -0.8f;
            lbl_1_bss_11C[no].unkA4.y *= -0.8f;
            lbl_1_bss_11C[no].unkA4.z *= -0.8f;
        }
        lbl_1_bss_11C[no].unkB2++;
        if (lbl_1_bss_11C[no].unkB2 >= 60) {
            lbl_1_bss_11C[no].unkB2 = 0;
        }
    }
}

M613_CAMERA lbl_1_data_178 = { HU3D_CAM0, 15.0f, 10.0f, 10000.0f, 1.2f, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f,
    { 0.0f, 0.0f, 1000.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

M613_CAMERA_POS lbl_1_data_1C8 = { { 0.0f, 3300.0f, 3712.5f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

M613_CAMERA_POS lbl_1_data_1EC = { { 0.0f, 430.0f, 900.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 180.0f, -110.0f } };

HuVecF fn_1_EE98(HuVecF *start, HuVecF *end, s16 maxTime, s16 time)
{
    HuVecF pos;
    f32 t = HuCos((180.0f / maxTime) * time);

    t = 1.0f - (0.5f * (1.0f + t));
    pos.x = end->x - start->x;
    pos.y = end->y - start->y;
    pos.z = end->z - start->z;
    pos.x *= t;
    pos.y *= t;
    pos.z *= t;
    pos.x += start->x;
    pos.y += start->y;
    pos.z += start->z;
    return pos;
}

void fn_1_F048(void)
{
    Hu3DCameraCreate(lbl_1_data_178.bit);
    Hu3DCameraViewportSet(lbl_1_data_178.bit, lbl_1_data_178.vpX, lbl_1_data_178.vpY, lbl_1_data_178.vpW, lbl_1_data_178.vpH,
        lbl_1_data_178.vpNearZ, lbl_1_data_178.vpFarZ);
    Hu3DCameraPerspectiveSet(lbl_1_data_178.bit, lbl_1_data_178.fov, lbl_1_data_178.near, lbl_1_data_178.far, lbl_1_data_178.aspect);
    Hu3DCameraScissorSet(lbl_1_data_178.bit, lbl_1_data_178.vpX, lbl_1_data_178.vpY, lbl_1_data_178.vpW, lbl_1_data_178.vpH);
    lbl_1_data_178.pos = lbl_1_data_1C8.pos;
    lbl_1_data_178.up = lbl_1_data_1C8.up;
    lbl_1_data_178.target = lbl_1_data_1C8.target;
    Hu3DCameraPosSetV(lbl_1_data_178.bit, &lbl_1_data_178.pos, &lbl_1_data_178.up, &lbl_1_data_178.target);
}

BOOL fn_1_F23C(s16 time)
{
    s16 stepTime;

    if (time < 60) {
        stepTime = time;
    } else if (time < 180) {
        stepTime = time - 60;
    } else if (time < 230) {
        stepTime = time - 180;
    } else {
        return TRUE;
    }
    return FALSE;
}

void fn_1_F2A0(void)
{
}

void fn_1_F2A4(void)
{
    lbl_1_data_178.pos = lbl_1_data_1EC.pos;
    lbl_1_data_178.up = lbl_1_data_1EC.up;
    lbl_1_data_178.target = lbl_1_data_1EC.target;
    lbl_1_data_178.fov = 40.0f;
    Hu3DCameraPerspectiveSet(lbl_1_data_178.bit, lbl_1_data_178.fov, lbl_1_data_178.near, lbl_1_data_178.far, lbl_1_data_178.aspect);
    Hu3DCameraPosSetV(lbl_1_data_178.bit, &lbl_1_data_178.pos, &lbl_1_data_178.up, &lbl_1_data_178.target);
}

HuVecF lbl_1_data_210[PLAYER_MAX] = {
    { -675.0f, 0.0f, -300.0f },
    { 675.0f, 0.0f, -300.0f },
    { -675.0f, 0.0f, 300.0f },
    { 675.0f, 0.0f, 300.0f },
};

HuVecF lbl_1_data_240[PLAYER_MAX] = {
    { -300.0f, 0.0f, -300.0f },
    { -100.0f, 0.0f, -300.0f },
    { 100.0f, 0.0f, -300.0f },
    { 300.0f, 0.0f, -300.0f },
};

/* CodeWarrior emits .bss in reverse definition order. */
M613_GAUGE lbl_1_bss_1218[PLAYER_MAX];

s16 lbl_1_bss_1210[3];

s16 lbl_1_bss_D60[3][200];

s32 lbl_1_bss_400[3][200];

void fn_1_F3C4(void)
{
    s16 nightF = GWMgTimeGet();
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (nightF == 0) {
            lbl_1_bss_1218[i].mdlId = Hu3DModelCreateData(0x48000D);
        } else {
            lbl_1_bss_1218[i].mdlId = Hu3DModelCreateData(0x48000E);
        }
        Hu3DModelCameraSet(lbl_1_bss_1218[i].mdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1218[i].mdlId, 5);
        Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000001);
        Hu3DModelPosSetV(lbl_1_bss_1218[i].mdlId, &lbl_1_data_210[i]);
        lbl_1_bss_1218[i].height = 500.0f;
        lbl_1_bss_1218[i].value = 0;
    }
    fn_1_FE58();
}

void fn_1_F568(void)
{
    s32 max = -1;
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (max < lbl_1_bss_1218[i].value) {
            max = lbl_1_bss_1218[i].value;
        }
    }
    for (i = 0; i < PLAYER_MAX; i++) {
        lbl_1_bss_1218[i].value = max;
        lbl_1_bss_1218[i].startValue = max;
    }
}

void fn_1_F620(s16 no, s32 value)
{
    if (no >= 0 && no < PLAYER_MAX) {
        lbl_1_bss_1218[no].value += value;
        if (lbl_1_bss_1218[no].value > 0x8000) {
            lbl_1_bss_1218[no].value = 0x8000;
        }
        if (lbl_1_bss_1218[no].value < 0) {
            lbl_1_bss_1218[no].value = 0;
        }
    }
}

void fn_1_F6E0(s16 no, HuVecF *pos)
{
    if (no < 0) {
        no = 0;
    }
    if (no >= PLAYER_MAX) {
        no = PLAYER_MAX - 1;
    }
    *pos = lbl_1_data_210[no];
    pos->x += frandmod(50) - 25;
    pos->z += frandmod(50) - 25;
    pos->y = lbl_1_bss_1218[no].value / 32768.0f;
    pos->y *= lbl_1_bss_1218[no].height;
}

void fn_1_F84C(void)
{
}

void fn_1_F850(void)
{
    s16 i;
    s32 step;
    s32 time;
    f32 rate;

    for (i = 0; i < PLAYER_MAX; i++) {
        rate = lbl_1_bss_1218[i].value / 32768.0f;
        step = 20.0f * rate;
        if (step >= 20) {
            step = 20;
        }
        step *= 60;
        time = Hu3DMotionTimeGet(lbl_1_bss_1218[i].mdlId);
        if (time < step + 59) {
            Hu3DModelAttrReset(lbl_1_bss_1218[i].mdlId, 0x40000002);
            Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000001);
            if (time + 1 == step && lbl_1_bss_125E == 3) {
                if (i == 0 || i == 2) {
                    HuAudFXPanning(HuAudFXPlay(0x6AF), 32);
                } else {
                    HuAudFXPanning(HuAudFXPlay(0x6AF), 96);
                }
            }
        } else {
            Hu3DModelAttrReset(lbl_1_bss_1218[i].mdlId, 0x40000001);
            Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, 0x40000002);
        }
    }
}

u8 fn_1_FA48(void)
{
    s32 score[PLAYER_MAX];
    s16 i;
    u8 winF = 0;
    s32 max = -1;

    for (i = 0; i < PLAYER_MAX; i++) {
        score[i] = lbl_1_bss_1218[i].value / 655.36f;
        lbl_1_bss_1218[i].startValue = lbl_1_bss_1218[i].startValue / 655.36f;
        if (max < score[i]) {
            max = score[i];
        }
    }
    for (i = 0; i < PLAYER_MAX; i++) {
        if (max <= score[i] && score[i] > lbl_1_bss_1218[i].startValue) {
            if (i == 0) {
                winF |= 1 << 0;
            }
            if (i == 1) {
                winF |= 1 << 1;
            }
            if (i == 2) {
                winF |= 1 << 2;
            }
            if (i == 3) {
                winF |= 1 << 3;
            }
        }
    }
    return winF;
}

void fn_1_FC40(void)
{
    s16 nightF = GWMgTimeGet();
    s16 i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (nightF == 0) {
            lbl_1_bss_1218[i].resultMdlId = Hu3DModelCreateData(0x48000F);
        } else {
            lbl_1_bss_1218[i].resultMdlId = Hu3DModelCreateData(0x480010);
        }
        Hu3DModelCameraSet(lbl_1_bss_1218[i].resultMdlId, HU3D_CAM0);
        Hu3DModelLayerSet(lbl_1_bss_1218[i].resultMdlId, 5);
        lbl_1_data_240[i].y = lbl_1_bss_1218[i].value / 32768.0f;
        lbl_1_data_240[i].y *= 500.0f;
        lbl_1_data_240[i].y -= 500.0f;
        Hu3DModelPosSetV(lbl_1_bss_1218[i].resultMdlId, &lbl_1_data_240[i]);
        Hu3DModelAttrSet(lbl_1_bss_1218[i].mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_FE58(void)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    ANIMDATA *anim;
    s16 i;
    s16 j;
    s16 nightF = GWMgTimeGet();

    anim = HuSprAnimDataRead(0x480011);
    lbl_1_bss_1210[0] = Hu3DParticleCreate(anim, 200);
    anim = HuSprAnimDataRead(0x480012);
    lbl_1_bss_1210[1] = Hu3DParticleCreate(anim, 200);
    anim = HuSprAnimDataRead(0x480013);
    lbl_1_bss_1210[2] = Hu3DParticleCreate(anim, 200);
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(lbl_1_bss_1210[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1210[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_1210[i], 6);
        if (nightF == 0) {
            Hu3DParticleColSet(lbl_1_bss_1210[i], 255, 255, 255);
        } else {
            Hu3DParticleColSet(lbl_1_bss_1210[i], 128, 128, 128);
        }
        Hu3DParticleScaleSet(lbl_1_bss_1210[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_1210[i], fn_1_10104);
        particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
            data->parManId = i;
        }
    }
}

void fn_1_10104(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data = particleP->data;
    HuVecF vel;
    f32 rot;
    s16 i;
    s16 no;
    s32 value;

    for (i = 0; i < particleP->maxCnt; i++, data++) {
        if (data->scale == 0.0f) {
            continue;
        }
        vel.x = data->accel.x - data->vel.x;
        vel.y = data->accel.y - data->vel.y;
        vel.z = data->accel.z - data->vel.z;
        rot = PSVECMag(&vel) / 180.0f;
        if (!fn_1_10C5C(&vel, &vel)) {
            data->scale = 0.0f;
            continue;
        }
        vel.x = 6.0f * vel.x * data->time;
        vel.y = 6.0f * vel.y * data->time;
        vel.z = 6.0f * vel.z * data->time;
        if (!fn_1_10DB4(&rot, PSVECMag(&vel), rot)) {
            rot = 0.0f;
        }
        vel.y += 500.0 * HuSin(rot);
        if (data->accel.x - data->vel.x > 0.0f) {
            data->zRot = M_PI * (-1.0f * rot) / 180.0;
        } else {
            data->zRot = M_PI * rot / 180.0;
        }
        PSVECAdd(&data->vel, &vel, &data->pos);
        if (fn_1_0(data->pos, data->accel, 1.0f, 50.0f)) {
            data->scale = 0.0f;
            data->time = 0;
            value = lbl_1_bss_400[data->parManId][i];
            no = lbl_1_bss_D60[data->parManId][i];
            fn_1_F620(no, value);
        }
        data->time++;
    }
}

void fn_1_1054C(HuVecF from, HuVecF to, s16 no, s32 value)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particle;
    s16 i;

    i = frandmod(3);
    particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (data->scale == 0.0f) {
            break;
        }
    }
    if (i < particle->maxCnt) {
        data->pos = from;
        data->vel = from;
        data->accel = to;
        data->scale = 40.0f;
        data->time = 0;
        lbl_1_bss_D60[data->parManId][i] = no;
        lbl_1_bss_400[data->parManId][i] = value;
    }
}

void fn_1_106C0(void)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    HU3D_PARTICLE *particle;
    s16 j;

    for (i = 0; i < 3; i++) {
        particle = Hu3DData[lbl_1_bss_1210[i]].hookData;
        data = particle->data;
        for (j = 0; j < particle->maxCnt; j++, data++) {
            data->scale = 0.0f;
            data->time = 0;
            data->parManId = i;
        }
    }
}

typedef void (*VoidFunc)(void);

extern const VoidFunc _ctors[];

extern const VoidFunc _dtors[];

MGSEQ_PARAM lbl_1_data_270 = {
    30,
    MGSEQ_TIMER_TOP,
    fn_1_10890,
    fn_1_109BC,
    fn_1_10A40,
    fn_1_10AF0,
    fn_1_10B2C,
    fn_1_10B88,
    fn_1_10BE0,
    fn_1_10C14,
    fn_1_10C48,
};

/* CodeWarrior emits .bss in reverse definition order. */
s32 lbl_1_bss_1260;

s16 lbl_1_bss_125E;

s16 lbl_1_bss_125C;

OMOBJMAN *lbl_1_bss_1258;

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    fn_1_10814();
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

void fn_1_10814(void)
{
    lbl_1_bss_1258 = omInitObjMan(300, 0x1000);
    omGameSysInit(lbl_1_bss_1258);
    MgSeqCreatePrio(&lbl_1_data_270, 2000);
    MgSeqModeHookAdd(4, fn_1_10AB0);
    MgSeqModeDelaySet(2, -1);
    MgSeqModeDelaySet(7, -1);
}

void fn_1_10890(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 0;
    fn_1_F048();
    {
        HuVecF pos = { 0.0f, 5000.0f, 1.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowCreate(30.0f, 20.0f, 5000.0f);
        Hu3DShadowTPLvlSet(0.5f);
        Hu3DShadowPosSet(&pos, &up, &target);
    }
    fn_1_11F8();
    fn_1_4208();
    fn_1_F3C4();
    if (GWMgTimeGet() == 0) {
        Hu3DBGColorSet(0, 0, 0);
    } else {
        Hu3DBGColorSet(0, 0, 0);
    }
    MgSeqModeNext();
}

void fn_1_109BC(s16 mode, s16 frameNo)
{
    u8 cameraF;
    u8 playerF;

    lbl_1_bss_125E = 1;
    cameraF = fn_1_F23C(frameNo);
    playerF = fn_1_4D38(frameNo);
    fn_1_18FC();
    fn_1_F850();
    if (cameraF && playerF) {
        MgSeqModeNext();
    }
}

void fn_1_10A40(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 2;
    lbl_1_bss_125C = 0;
    if (frameNo == 0) {
        lbl_1_bss_1260 = HuAudBGMPlay(76);
    }
    fn_1_F2A0();
    fn_1_5038();
    fn_1_18FC();
    fn_1_F850();
}

void fn_1_10AB0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 3;
    lbl_1_bss_125C = 0;
    fn_1_F568();
}

void fn_1_10AF0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 3;
    fn_1_F2A0();
    fn_1_5058();
    fn_1_18FC();
    fn_1_F850();
}

void fn_1_10B2C(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 4;
    fn_1_F2A0();
    fn_1_C2AC();
    if (frameNo == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_1260, 100);
    }
    fn_1_F850();
}

void fn_1_10B88(s16 mode, s16 frameNo)
{
    u8 endF;

    lbl_1_bss_125E = 5;
    endF = fn_1_C850(frameNo);
    if (endF) {
        MgSeqModeNext();
    }
    fn_1_F850();
}

void fn_1_10BE0(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 6;
    fn_1_D0C8();
    fn_1_F850();
}

void fn_1_10C14(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 7;
    fn_1_D0C8();
    fn_1_F850();
}

void fn_1_10C48(s16 mode, s16 frameNo)
{
    lbl_1_bss_125E = 8;
}

BOOL fn_1_10C5C(HuVecF *src, HuVecF *dst)
{
    if (PSVECSquareMag(src) <= 0.001) {
        dst->x = 0.01f * (frandmod(20) - 10.0f);
        dst->z = 0.01f * (frandmod(20) - 10.0f);
        dst->y = frandmod(1) ? 0.01f : -0.01f;
        PSVECNormalize(dst, dst);
    } else {
        PSVECNormalize(src, dst);
    }
    return TRUE;
}

BOOL fn_1_10DB4(f32 *dst, f32 a, f32 b)
{
    if ((-0.000001 <= a && a <= 0.000001) || (-0.000001 <= b && b <= 0.000001)) {
        *dst = 0.0f;
        return FALSE;
    }
    *dst = a / b;
    return TRUE;
}

f64 fn_1_10E3C(f64 x, f64 y)
{
    f64 len = sqrtf(x * x + y * y);
    f64 angle = acos(x / len);

    angle = 180.0 * (angle / M_PI);
    if (y < 0.0) {
        angle = 360.0 - angle;
    }
    return angle;
}
