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
        case 0:
            break;
        case 1:
            if (lbl_1_bss_11C[no].unk5C == 0) {
                lbl_1_bss_11C[no].unk30 = FALSE;
                if (lbl_1_bss_11C[no].stkX != 0 || lbl_1_bss_11C[no].stkY != 0) {
                    turnF = FALSE;
                    dir.x = 1.0f;
                    dir.y = dir.z = 0.0f;
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
                    stk.x = lbl_1_bss_11C[no].stkX;
                    stk.y = 0.0f;
                    stk.z = lbl_1_bss_11C[no].stkY * -1;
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
                        fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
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
                    fn_1_3FFC(lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z, lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel);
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
                    fn_1_3FFC(lbl_1_bss_11C[no].rot.x, lbl_1_bss_11C[no].rot.y,
                        lbl_1_bss_11C[no].rot.z, lbl_1_bss_11C[no].vel, &lbl_1_bss_11C[no].vel);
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
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].unk80, &corner[0]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[0], &corner[0]);
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].unk8C, &corner[1]);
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
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].unk8C, &corner[2]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[2], &corner[2]);
        fn_1_3FFC(lbl_1_bss_11C[i].rot.x, lbl_1_bss_11C[i].rot.y, lbl_1_bss_11C[i].rot.z, lbl_1_bss_11C[i].unk80, &corner[3]);
        PSVECAdd(&lbl_1_bss_11C[i].pos, &corner[3], &corner[3]);
        lbl_1_bss_11C[i].rotVel.x = lbl_1_bss_11C[i].rotVel.y = lbl_1_bss_11C[i].rotVel.z = 0.0f;
        lbl_1_bss_11C[i].vel.x = lbl_1_bss_11C[i].vel.y = lbl_1_bss_11C[i].vel.z = 0.0f;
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

u8 fn_1_C850(s16 time)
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
        lbl_1_bss_11C[i].stkX = (s32)(lbl_1_bss_11C[i].stkX / 5.6f);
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
        lbl_1_bss_11C[i].stkY = (s32)(lbl_1_bss_11C[i].stkY / 5.6f);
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
            fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, dir, &dir);
            fn_1_10C5C(&dir, &dir);
            side.x = 1.0f;
            side.y = side.z = 0.0f;
            fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, side, &side);
            mag = PSVECDotProduct(&side, &diff);
            if (mag < 0.0f) {
                fn_1_3FFC(0.0f, 90.0f, 0.0f, dir, &dir);
            } else {
                fn_1_3FFC(0.0f, -90.0f, 0.0f, dir, &dir);
            }
        } else {
            PSVECSubtract(&lbl_1_bss_11C[no].unkA4, &lbl_1_bss_11C[no].pos, &dir);
            fn_1_10C5C(&dir, &dir);
        }
        lbl_1_bss_11C[no].stkY = 56.0f * -dir.z;
        lbl_1_bss_11C[no].stkX = 56.0f * dir.x;
        diff.x = diff.y = 0.0f;
        diff.z = 1.0f;
        fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y, 0.0f, diff, &diff);
        fn_1_10C5C(&diff, &diff);
        mag = fn_1_10E3C(dir.x, dir.z);
        temp = fn_1_10E3C(diff.x, diff.z);
        mag -= temp;
        if (mag < 0.0f) {
            mag *= -1.0f;
        }
        if (mag < 10.0f) {
            lbl_1_bss_11C[no].stkY = lbl_1_bss_11C[no].stkX = 0;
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
                    fn_1_3FFC(0.0f, 45.0f + lbl_1_bss_11C[no].rot.y, 0.0f, dir, &diff);
                    fn_1_10C5C(&diff, &diff);
                    lbl_1_bss_11C[no].stkX = 56.0f * diff.x;
                    lbl_1_bss_11C[no].stkY = -1.0f * (56.0f * diff.z);
                    lbl_1_bss_11C[no].unkB6++;
                    if (lbl_1_bss_11C[no].unkB6 > 0) {
                        lbl_1_bss_11C[no].unkB6 = 0;
                    }
                } else {
                    fn_1_3FFC(0.0f, lbl_1_bss_11C[no].rot.y - 45.0f, 0.0f, dir, &side);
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

