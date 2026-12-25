/* Retail calls these two unprototyped, with an argument too many */
#define fn_1_C2E4 fn_1_C2E4_proto
#define fn_1_C318 fn_1_C318_proto
#include "REL/mikeactdll.h"
#undef fn_1_C2E4
#undef fn_1_C318
void fn_1_C2E4();
void fn_1_C318();

BOOL fn_1_4378(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b);
void fn_1_4528(MGACTOR *actorP, int param);

MIKE_PLAYER *lbl_1_bss_C4[MIKE_PLAYER_MAX];
COL_NARROW_HOOK lbl_1_bss_C0;
MGACTOR_CORRECT_HOOK lbl_1_bss_BC;
MIKE_PLAYER *lbl_1_bss_B8;

MGACTOR_PARAM lbl_1_data_128 = { 150.0f, 50.0f, 0, 0, fn_1_4378, 0, 0, fn_1_4528 };

/* the same functions for each map */
MGPLAYER_MODE_FUNC lbl_1_data_148[MGPLAYER_MODE_MAX] = {
    fn_1_6AAC,
    fn_1_74D8,
    fn_1_9014,
    fn_1_A8F4,
    fn_1_AD6C,
    fn_1_B244,
    fn_1_B754,
    fn_1_9F00,
    fn_1_BCF4,
    NULL,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
};

MGPLAYER_MODE_FUNC lbl_1_data_190[MGPLAYER_MODE_MAX] = {
    fn_1_6AAC,
    fn_1_74D8,
    fn_1_9014,
    fn_1_A8F4,
    fn_1_AD6C,
    fn_1_B244,
    fn_1_B754,
    fn_1_9F00,
    fn_1_BCF4,
    NULL,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
};

MGPLAYER_MODE_FUNC lbl_1_data_1D8[MGPLAYER_MODE_MAX] = {
    fn_1_6AAC,
    fn_1_74D8,
    fn_1_9014,
    fn_1_A8F4,
    fn_1_AD6C,
    fn_1_B244,
    fn_1_B754,
    fn_1_9F00,
    fn_1_BCF4,
    NULL,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
    fn_1_6AA8,
};

unsigned int lbl_1_data_220[] = {
    0x00930000,
    0x00930001,
    0x00930002,
    0x00930003,
    0x00930004,
    0x00930011,
    0x00930016,
    0x008E002B,
    0x008E002C,
    0x00930018,
    0x00930026,
    0x00930036,
    0x00930020,
    0x0093004C,
    0x00000000,
};

unsigned int lbl_1_data_25C[] = {
    0x00930000,
    0x00930001,
    0x00930002,
    0x00930003,
    0x00930004,
    0x00930011,
    0x00930016,
    0x008E002B,
    0x008E002C,
    0x00930018,
    0x00930026,
    0x00930036,
    0x00930020,
    0x0093002D,
    0x008E0073,
    0x008E0074,
    0x00000000,
};

unsigned int lbl_1_data_2A0[] = {
    0x00930000,
    0x00930001,
    0x00930002,
    0x00930003,
    0x00930004,
    0x00930011,
    0x00930016,
    0x008E002B,
    0x008E002C,
    0x00930018,
    0x00930026,
    0x00930036,
    0x00930020,
    0x0093001C,
    0x00930005,
    0x00000000,
};

HuVecF lbl_1_data_2E0[MIKE_PLAYER_MAX] = {
    { -650.0f, 0.0f, 0.0f },
    { -1300.0f, 0.0f, -300.0f },
    { -1100.0f, 0.0f, -300.0f },
    { -900.0f, 0.0f, -300.0f },
};

/* 0 to 4 idle, walk, run, jump, land; 5 to 9 the same with the star */
MIKE_MOTION lbl_1_data_310[] = {
    { 0, -1, 5.0f, 0x40000001 },
    { 1, -1, 5.0f, 0x40000001 },
    { 2, -1, 5.0f, 0x40000001 },
    { 3, -1, 1.0f, 0x00000000 },
    { 4, -1, 5.0f, 0x00000000 },
    { 0, 7, 5.0f, 0x40000001 },
    { 1, 7, 5.0f, 0x40000001 },
    { 2, 8, 5.0f, 0x40000001 },
    { 3, 8, 1.0f, 0x00000000 },
    { 4, 7, 5.0f, 0x00000000 },
    { 5, -1, 5.0f, 0x00000000 },
    { 6, -1, 5.0f, 0x00000000 },
    { 9, -1, 5.0f, 0x00000000 },
    { 10, -1, 5.0f, 0x00000000 },
    { 11, -1, 5.0f, 0x00000000 },
    { 12, -1, 5.0f, 0x00000000 },
    { 13, -1, 0.0f, 0x40000003 },
    { 13, -1, 1.0f, 0x40000001 },
    { 14, -1, 5.0f, 0x40000001 },
    { 15, -1, 5.0f, 0x40000001 },
    { 13, -1, 10.0f, 0x40000002 },
    { 14, -1, 0.0f, 0x00000000 },
};

/* speeds of the levels */
float lbl_1_data_418[] = { 0.0f, 4.99f, 7.5f, 10.0f, 12.5f };

float lbl_1_data_42C[MIKE_LANE_MAX] = { -300.0f, 0.0f, 300.0f };

/* angles while a player changes lanes, by walk */
float lbl_1_data_438[] = { 180.0f, 135.0f, -135.0f };
float lbl_1_data_444[] = { 0.0f, 45.0f, -45.0f, 90.0f, 90.0f, -90.0f };

void fn_1_3FC4(void)
{
    s32 i;

    for (i = 0; i < MIKE_PLAYER_MAX; i++) {
        fn_1_40A0(i);
        fn_1_45B0(lbl_1_bss_C4[i], MIKE_PLAYER_STOP);
        MgPlayerAttrSet(lbl_1_bss_C4[i]->mgPlayer, MGPLAYER_ATTR_COMSTK);
        if (i > 0) {
            fn_1_45B0(lbl_1_bss_C4[i], MIKE_PLAYER_STOP);
            MgPlayerAttrSet(lbl_1_bss_C4[i]->mgPlayer, MGPLAYER_ATTR_COMSTK);
        }
    }
    CharEffectLayerSet(7);
    lbl_1_bss_B8 = NULL;
    fn_1_C2C0();
}

void fn_1_40A0(s16 playerNo)
{
    MIKE_PLAYER *playerP;
    OMOBJ *obj;
    HU3D_MODELID mdlId;
    MGACTOR_PARAM param;

    obj = omAddObjEx(lbl_1_bss_6C, 0x1000, 0, 0, OM_GRP_NONE, fn_1_4FB0);
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MIKE_PLAYER), HU_MEMNUM_OVL);
    playerP = obj->data;
    memset(playerP, 0, sizeof(MIKE_PLAYER));
    lbl_1_bss_C4[playerNo] = playerP;
    playerP->no = playerNo;
    playerP->charNo = GwPlayerConf[playerNo].charNo;
    playerP->mode = 0;
    playerP->laneNext = -1;
    playerP->func = fn_1_5E98;
    param = lbl_1_data_128;
    param.param = playerNo;
    switch (lbl_1_bss_34) {
        case 0:
            playerP->mgPlayer = MgPlayerCreate(playerNo, &param, CHAR_MODEL2, HU3D_CAM0, ~0x1C, lbl_1_data_220);
            MgPlayerModeFuncSet(playerP->mgPlayer, lbl_1_data_148);
            break;
        case 1:
            playerP->mgPlayer = MgPlayerCreate(playerNo, &param, CHAR_MODEL2, HU3D_CAM0, ~0x1C, lbl_1_data_25C);
            MgPlayerModeFuncSet(playerP->mgPlayer, lbl_1_data_190);
            break;
        case 2:
            playerP->mgPlayer = MgPlayerCreate(playerNo, &param, CHAR_MODEL2, HU3D_CAM0, ~0x1C, lbl_1_data_2A0);
            MgPlayerModeFuncSet(playerP->mgPlayer, lbl_1_data_1D8);
            break;
    }
    MgPlayerPosSet(playerP->mgPlayer, &lbl_1_data_2E0[playerNo]);
    mdlId = playerP->mgPlayer->actor->mdlId;
    Hu3DModelPosSetV(mdlId, &lbl_1_data_2E0[playerNo]);
    Hu3DModelShadowSet(mdlId);
    Hu3DModelLayerSet(mdlId, 5);
    MgActorColMaskSet(playerP->mgPlayer->actor, 7);
    MgPlayerPadSet(playerP->mgPlayer, 0, 0, 0, 0);
    if (playerNo == 0) {
        MgActorRotYSet(playerP->mgPlayer->actor, 90.0f);
    } else {
        MgActorRotYSet(playerP->mgPlayer->actor, 0.0f);
    }
    fn_1_45E4(playerP);
}

BOOL fn_1_4378(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    MIKE_PLAYER *playerP = lbl_1_bss_C4[a->paramB];
    HuVecF dir;
    HuVecF pos;
    s16 lane;

    if (lbl_1_bss_C0 && lbl_1_bss_C0(a, b)) {
        return TRUE;
    }
    if (fn_1_45D8(playerP, MIKE_PLAYER_STOP)) {
        return FALSE;
    }
    if (b->paramB >= 11 && b->paramB < 100) {
        if (a->colResult == 0 || a->colResult == 2) {
            PSVECSubtract(&b->point, &a->point, &dir);
            dir.y = 0.0f;
            PSVECScale(&dir, &dir, 1.01f);
            PSVECSubtract(&b->point, &dir, &pos);
            a->point.x = pos.x;
            a->point.z = pos.z;
            lane = fn_1_477C(playerP);
            if (lane != -1 && playerP->laneNext == -1) {
                a->point.z = lbl_1_data_42C[lane];
            }
        }
        return TRUE;
    }
    if (b->paramB == 10) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_4518(COL_NARROW_HOOK hook)
{
    lbl_1_bss_C0 = hook;
}

void fn_1_4528(MGACTOR *actorP, int param)
{
    MIKE_PLAYER *playerP = lbl_1_bss_C4[actorP->param];

    if (lbl_1_bss_BC) {
        lbl_1_bss_BC(actorP, param);
    }
}

void fn_1_45A0(MGACTOR_CORRECT_HOOK hook)
{
    lbl_1_bss_BC = hook;
}

void fn_1_45B0(MIKE_PLAYER *playerP, s32 flag)
{
    playerP->flag |= flag;
}

void fn_1_45C4(MIKE_PLAYER *playerP, s32 flag)
{
    playerP->flag &= ~flag;
}

s32 fn_1_45D8(MIKE_PLAYER *playerP, s32 flag)
{
    return playerP->flag & flag;
}

void fn_1_45E4(MIKE_PLAYER *playerP)
{
    HuVecF pos;

    MgActorPosGet(playerP->mgPlayer->actor, &pos);
    if (pos.z < (lbl_1_data_42C[0] + lbl_1_data_42C[1]) / 2) {
        playerP->lane = 0;
    } else if (pos.z < (lbl_1_data_42C[1] + lbl_1_data_42C[2]) / 2) {
        playerP->lane = 1;
    } else {
        playerP->lane = 2;
    }
    playerP->laneNext = -1;
}

void fn_1_46B4(MIKE_PLAYER *playerP)
{
    HuVecF pos;

    MgActorPosGet(playerP->mgPlayer->actor, &pos);
    if (pos.z < (lbl_1_data_42C[0] + lbl_1_data_42C[1]) / 2) {
        playerP->lane = 0;
    } else if (pos.z < (lbl_1_data_42C[1] + lbl_1_data_42C[2]) / 2) {
        playerP->lane = 1;
    } else {
        playerP->lane = 2;
    }
}

s16 fn_1_477C(MIKE_PLAYER *playerP)
{
    HuVecF pos;
    s32 i;

    MgActorPosGet(playerP->mgPlayer->actor, &pos);
    for (i = 0; i < MIKE_LANE_MAX; i++) {
        if (pos.z > lbl_1_data_42C[i] - 15.0f && pos.z < 15.0f + lbl_1_data_42C[i]) {
            return i;
        }
    }
    return -1;
}

float fn_1_483C(MIKE_PLAYER *playerP, HuVecF *pos)
{
    HuVecF playerPos;
    HuVecF dir;

    MgActorPosGet(playerP->mgPlayer->actor, &playerPos);
    PSVECSubtract(pos, &playerPos, &dir);
    return HuAtan(dir.x, dir.z);
}

void fn_1_48B8(MIKE_PLAYER *playerP, HuVecF *pos)
{
    playerP->angle = fn_1_483C(playerP, pos);
}

MIKE_PLAYER *fn_1_495C(s16 charNo)
{
    MIKE_PLAYER *playerP;
    s32 i;

    for (i = 0; i < MIKE_PLAYER_MAX; i++) {
        playerP = lbl_1_bss_C4[i];
        if (!(playerP->flag & MIKE_PLAYER_DEAD) && playerP->charNo == charNo) {
            return playerP;
        }
    }
    return NULL;
}

void fn_1_49D0(MIKE_PLAYER *playerP)
{
    playerP->flag &= ~(MIKE_PLAYER_ACT | MIKE_PLAYER_DASH | MIKE_PLAYER_INV);
    fn_1_5AD8(lbl_1_bss_B8, 0);
}

BOOL fn_1_4A20(void)
{
    MIKE_PLAYER *playerP;

    if (lbl_1_bss_B8) {
        playerP = lbl_1_bss_B8;
        if (playerP->flag & (MIKE_PLAYER_DASH | MIKE_PLAYER_INV)) {
            return TRUE;
        }
    }
    return FALSE;
}

void fn_1_4A70(MIKE_PLAYER *playerP)
{
    HuVecF pos;

    if (!(playerP->flag & MIKE_PLAYER_INV) && MgPlayerStunSet(playerP->mgPlayer, MGPLAYER_STUN_KNOCKBACK, -90.0f, -1)) {
        fn_1_45E4(playerP);
        fn_1_5AD8(playerP, 0);
        fn_1_5C0C(playerP, 0);
        fn_1_1BF4();
        MgActorPosGet(playerP->mgPlayer->actor, &pos);
        fn_1_30A0(&pos, 1338);
        if (playerP == lbl_1_bss_B8) {
            fn_1_DDFC();
        }
        if (HuMCMicGet() == 2) {
            omVibrate(playerP->no, 20, 7, 3);
        }
    }
}

void fn_1_4BE4(MIKE_PLAYER *playerP, HuVecF *pos)
{
    fn_1_49D0(playerP);
    MgPlayerSpawn(playerP->mgPlayer, pos);
    MgPlayerAttrSet(playerP->mgPlayer, MGPLAYER_ATTR_COMSTK);
    MgPlayerModeSet(playerP->mgPlayer, 3);
    fn_1_45B0(playerP, MIKE_PLAYER_STOP);
    Hu3DModelAttrReset(playerP->mgPlayer->actor->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_4C84(HuVecF *pos)
{
    s32 i;

    fn_1_30A0(&pos[1], 1344);
    for (i = 1; i < MIKE_PLAYER_MAX; i++) {
        fn_1_4BE4(lbl_1_bss_C4[i], &pos[i - 1]);
    }
}

void fn_1_4D6C(MIKE_PLAYER *playerP, s32 onF)
{
    HU3D_MODELID mdlId = playerP->mgPlayer->actor->mdlId;
    HU3D_MODEL *modelP = &Hu3DData[mdlId];
    HSF_DATA *hsf = Hu3DData[mdlId].hsf;
    HSF_MATERIAL *material = hsf->material;
    s32 i;

    for (i = 0; i < hsf->materialNum; i++, material++) {
        material->refAlpha = onF ? 1 : 0;
        material->hiliteScale = onF ? 1 : 0;
    }
}

void fn_1_4E78(OMOBJ *obj)
{
    HuVecF pos;

    if (lbl_1_bss_B8) {
        MgActorPosGet(lbl_1_bss_B8->mgPlayer->actor, &pos);
        pos.x -= 20.0f;
        pos.y += 60.0f + CharModelHeightGet(lbl_1_bss_B8->charNo);
        pos.z -= 10.0f;
        omSetTra(obj, pos.x, pos.y, pos.z);
    }
}

void fn_1_4F3C(MIKE_PLAYER *playerP)
{
    if (playerP) {
        fn_1_4FAC(TRUE);
        if (HuMCMicGet() == 2) {
            omVibrate(playerP->no, 20, 4, 4);
        }
    } else {
        fn_1_4FAC(FALSE);
    }
    lbl_1_bss_B8 = playerP;
}

void fn_1_4FAC(s32 onF)
{
}

void fn_1_4FB0(OMOBJ *obj)
{
    MIKE_PLAYER *playerP = obj->data;
    HuVecF pos;

    playerP->btnDown = playerP->btn = 0;
    if (!(playerP->flag & MIKE_PLAYER_STOP)) {
        if (playerP->func) {
            playerP->func(playerP);
        }
        fn_1_50C8(playerP);
        fn_1_5468(playerP);
        if (playerP->mgPlayer->actor->colGroundAttr & 0xBF80) {
            MgActorPosGet(playerP->mgPlayer->actor, &pos);
            if (PSVECDistance(&pos, &playerP->pos) < 2.0f) {
                playerP->stopTime++;
                if (playerP->stopTime >= 90) {
                    fn_1_5AD8(playerP, 0);
                    fn_1_5C0C(playerP, 0);
                }
            }
        } else {
            playerP->stopTime = 0;
        }
        MgActorPosGet(playerP->mgPlayer->actor, &playerP->pos);
        fn_1_52D8(playerP);
    }
}

void fn_1_50C8(MIKE_PLAYER *playerP)
{
    s16 lane;
    HuVecF pos;

    if (playerP != lbl_1_bss_B8) {
        return;
    }
    lane = fn_1_477C(playerP);
    if (playerP->laneNext != -1) {
        if (lane != playerP->laneNext) {
            MgActorPosGet(playerP->mgPlayer->actor, &pos);
            if (pos.z < lbl_1_data_42C[playerP->laneNext]) {
                playerP->angle = lbl_1_data_444[playerP->walk];
            } else {
                playerP->angle = lbl_1_data_438[playerP->walk];
            }
        } else {
            playerP->lane = lane;
            playerP->laneNext = -1;
            if (playerP->walk == 0) {
                fn_1_5AD8(playerP, 0);
                MgActorRotYSet(playerP->mgPlayer->actor, playerP->angle);
            } else if (playerP->walk == 2) {
                playerP->angle = -90.0f;
                MgActorRotYSet(playerP->mgPlayer->actor, playerP->angle);
            } else {
                playerP->angle = 90.0f;
                MgActorRotYSet(playerP->mgPlayer->actor, playerP->angle);
            }
        }
    } else if (playerP->mode == 3) {
        return;
    }
}

void fn_1_52D8(MIKE_PLAYER *playerP)
{
    HuVecF dir;
    Mtx mtx;
    float speed;
    s32 stkX;
    s32 stkY;

    speed = playerP->speed;
    if (speed > 0.0f) {
        if (playerP->flag & (MIKE_PLAYER_DASH | MIKE_PLAYER_INV)) {
            speed = 20.0f;
            CharMotionSpeedSet(playerP->charNo, 2.0f);
        } else {
            CharMotionSpeedSet(playerP->charNo, 1.0f);
        }
    }
    dir.x = speed * HuSin(playerP->angle);
    dir.y = 0.0f;
    dir.z = speed * HuCos(playerP->angle);
    fn_1_3D50(mtx);
    PSMTXMultVec(mtx, &dir, &dir);
    stkX = 5.6f * dir.x;
    stkY = 5.6f * dir.z;
    MgPlayerPadSet(playerP->mgPlayer, (s8)stkX, (s8)stkY, playerP->btnDown, playerP->btn);
}

void fn_1_5468(MIKE_PLAYER *playerP)
{
    MGACTOR *actorP;
    HuVecF pos;

    if (playerP->dashTime != 0) {
        playerP->dashTime--;
        if (playerP->dashTime == 0) {
            fn_1_45C4(playerP, MIKE_PLAYER_DASH);
            fn_1_5B4C(playerP, playerP->walk);
        }
    }
    if (playerP->invTime != 0) {
        playerP->invTime--;
        if (playerP->invTime == 0) {
            fn_1_31C8();
            fn_1_45C4(playerP, MIKE_PLAYER_INV);
            fn_1_4D6C(playerP, FALSE);
        }
    }
    actorP = playerP->mgPlayer->actor;
    if (actorP->colGroundAttr == 8) {
        fn_1_5AD8(playerP, 1);
        MgActorPosGet(actorP, &pos);
        fn_1_30A0(&pos, 1356);
        fn_1_114A8(actorP->colMesh);
        fn_1_5BC8(playerP, FALSE);
    }
}

void fn_1_55E8(MIKE_PLAYER *playerP, s16 command)
{
    HuVecF pos;

    if (fn_1_1C5C() == 2) {
        playerP = fn_1_E1F8();
        lbl_1_bss_B8 = playerP;
        fn_1_5C0C(playerP, 3);
        return;
    }
    if (playerP != NULL && !(playerP->flag & MIKE_PLAYER_STOP)) {
        switch (command) {
            case 0:
                playerP->stopTime = 0;
                MgActorPosGet(playerP->mgPlayer->actor, &pos);
                if (playerP->walk != 1) {
                    if (playerP->walk != 2) {
                        fn_1_30A0(&pos, 1337);
                    }
                    fn_1_45E4(playerP);
                    playerP->angle = 90.0f;
                    fn_1_5AD8(playerP, 1);
                    fn_1_5C0C(playerP, 0);
                    if (fn_1_477C(playerP) == -1) {
                        playerP->laneNext = playerP->lane;
                    }
                } else if (playerP->level != 4) {
                    playerP->levelCnt++;
                    if (playerP->levelCnt == 1) {
                        fn_1_30A0(&pos, 1337);
                        playerP->level++;
                        playerP->levelCnt = 0;
                        if (playerP->dashTime == 0) {
                            fn_1_5B4C(playerP, 1);
                        }
                    }
                }
                break;
            case 1:
                if (playerP->lane != 0) {
                    playerP->stopTime = 0;
                    if (playerP->walk == 0) {
                        fn_1_5B4C(playerP, 1);
                    }
                    playerP->laneNext = playerP->lane - 1;
                }
                break;
            case 2:
                if (playerP->lane != 2) {
                    playerP->stopTime = 0;
                    if (playerP->walk == 0) {
                        fn_1_5B4C(playerP, 1);
                    }
                    playerP->laneNext = playerP->lane + 1;
                }
                break;
            case 3:
                playerP->stopTime = 0;
                fn_1_45E4(playerP);
                playerP->angle = -90.0f;
                fn_1_5AD8(playerP, 2);
                fn_1_5C0C(playerP, 0);
                if (fn_1_477C(playerP) == -1) {
                    playerP->laneNext = playerP->lane;
                }
                break;
            case 4:
                fn_1_5C0C(playerP, 1);
                break;
            case 5:
                if (playerP->mode != 1) {
                    fn_1_5AD8(playerP, 0);
                    fn_1_5C0C(playerP, 0);
                }
                break;
            case 6:
                break;
        }
    }
}

void fn_1_5AD8(MIKE_PLAYER *playerP, s16 walk)
{
    playerP->walk = walk;
    if (walk == 0) {
        playerP->dashTime = 0;
        playerP->level = 0;
        playerP->levelCnt = 0;
    } else {
        playerP->idleTime = 0;
    }
    fn_1_5B4C(playerP, walk);
}

void fn_1_5B4C(MIKE_PLAYER *playerP, s16 walk)
{
    switch (walk) {
        case 0:
            playerP->speed = 0.0f;
            playerP->level = 0;
            playerP->flag &= ~MIKE_PLAYER_DASH;
            break;
        case 1:
        case 2:
            if (playerP->level == 0) {
                playerP->level = 1;
            }
            playerP->speed = lbl_1_data_418[playerP->level];
            break;
    }
}

void fn_1_5BC8(MIKE_PLAYER *playerP, s32 invF)
{
    if (invF) {
        playerP->invTime = 480;
        playerP->flag |= MIKE_PLAYER_INV;
    } else {
        playerP->dashTime += 60;
        playerP->flag |= MIKE_PLAYER_DASH;
    }
}

BOOL fn_1_5C0C(MIKE_PLAYER *playerP, s16 mode)
{
    if (playerP->mode == mode) {
        return FALSE;
    }
    if (playerP->mode == 0) {
        switch (mode) {
            case 1:
                if ((playerP->mgPlayer->actor->colGroundAttr & 2) && playerP->walk == 0) {
                    playerP->angle = 90.0f;
                    fn_1_5AD8(playerP, 1);
                    playerP->flag |= MIKE_PLAYER_ACT;
                }
                playerP->func = fn_1_5F48;
                break;
            case 3:
                if (lbl_1_bss_F0->player) {
                    return;
                }
                if (playerP->mgPlayer->stunType == MGPLAYER_STUN_KNOCKBACK || playerP->mgPlayer->stunType == MGPLAYER_STUN_FREEZE) {
                    return;
                }
                fn_1_1BF4();
                playerP->func = fn_1_6000;
                fn_1_5AD8(playerP, 1);
                playerP->flag |= MIKE_PLAYER_ACT;
                break;
            case 2:
                if (fn_1_E11C(playerP)) {
                    playerP->stopTime = 0;
                    playerP->func = fn_1_60E4;
                    playerP->flag |= MIKE_PLAYER_ACT;
                }
                break;
        }
    } else {
        if (mode != 0) {
            return;
        }
        if (playerP->flag & MIKE_PLAYER_ACT) {
            playerP->flag &= ~MIKE_PLAYER_ACT;
            fn_1_5AD8(playerP, 0);
        }
        playerP->func = fn_1_5E98;
    }
    playerP->mode = mode;
    playerP->modeTime = 0;
    playerP->modeStep = 0;
}

void fn_1_5E98(MIKE_PLAYER *playerP)
{
    if (playerP->mgPlayer->motNo == 0 || playerP->mgPlayer->motNo == 5) {
        if (playerP->idleTime < 30) {
            playerP->idleTime++;
        }
    } else {
        playerP->idleTime = 0;
    }
    if (90.0f != playerP->angle && playerP->idleTime >= 30) {
        playerP->angle = 90.0f;
        MgActorRotYSet(playerP->mgPlayer->actor, playerP->angle);
    }
}

void fn_1_5F48(MIKE_PLAYER *playerP)
{
    switch (playerP->modeStep) {
        case 0:
            playerP->btnDown = PAD_BUTTON_A;
            playerP->modeStep = 1;
            break;
        case 1:
            playerP->btn = PAD_BUTTON_A;
            if (playerP->modeTime++ == 5) {
                playerP->modeStep = 2;
            }
            break;
        case 2:
            playerP->btn = PAD_BUTTON_A;
            if (playerP->mgPlayer->actor->colGroundAttr & 0x407F) {
                fn_1_5C0C(playerP, 0);
            }
            break;
    }
}

void fn_1_6000(MIKE_PLAYER *playerP)
{
    HuVecF pos;

    if (fn_1_E11C(playerP)) {
        fn_1_5C0C(playerP, 0);
        fn_1_5C0C(playerP, 2);
    } else {
        MgActorPosGet(lbl_1_bss_F0->actor, &pos);
        fn_1_48B8(playerP, &pos);
    }
}

void fn_1_60E4(MIKE_PLAYER *playerP)
{
    MgPlayerModeSet(playerP->mgPlayer, 8);
    fn_1_5C0C(playerP, 0);
}

void fn_1_6124(MGPLAYER *playerP, s16 motNo)
{
    u32 attr;
    float shiftTime;
    s16 overlayNo;
    HU3D_MODELID mdlId;
    MIKE_PLAYER *mikeP;

    if (playerP->motNo != motNo) {
        mikeP = lbl_1_bss_C4[playerP->actor->param];
        playerP->motNo = motNo;
        mdlId = playerP->actor->mdlId;
        attr = lbl_1_data_310[motNo].attr;
        overlayNo = lbl_1_data_310[motNo].overlayNo;
        shiftTime = lbl_1_data_310[motNo].shiftTime;
        Hu3DModelAttrReset(mdlId, 0x40000201);
        if (overlayNo != -1) {
            CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[lbl_1_data_310[motNo].motNo], 0.0f, shiftTime, attr);
            Hu3DMotionOverlaySet(mdlId, playerP->omObj->mtnId[overlayNo]);
            CharModelAttrSet(playerP->charNo, 0x40000200);
        } else {
            Hu3DMotionOverlayReset(mdlId);
            CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[lbl_1_data_310[motNo].motNo], 0.0f, shiftTime, attr);
        }
    }
}

void fn_1_62D4(MGPLAYER *playerP, s16 motNo)
{
    MIKE_PLAYER *mikeP = lbl_1_bss_C4[playerP->actor->param];

    if (motNo <= 4 && fn_1_45D8(mikeP, MIKE_PLAYER_STAR)) {
        fn_1_6124(playerP, motNo + 5);
    } else {
        fn_1_6124(playerP, motNo);
    }
}

void fn_1_665C(MIKE_PLAYER *playerP, s16 motNo)
{
    fn_1_62D4(playerP->mgPlayer, motNo);
}

void fn_1_69EC(MIKE_PLAYER *playerP, s16 motNo)
{
    CharMotionSet(playerP->mgPlayer->charNo, playerP->mgPlayer->omObj->mtnId[lbl_1_data_310[motNo].motNo]);
}

BOOL fn_1_6A50(MIKE_PLAYER *playerP)
{
    if (CharMotionEndCheck(playerP->charNo) && CharMotionShiftIDGet(playerP->charNo) < 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void fn_1_6AA8(MGPLAYER *playerP)
{
}

void fn_1_6AAC(MGPLAYER *playerP)
{
    float speed;

    if (playerP->actor->colGroundAttr & 0x407F) {
        if (!MgPlayerAttrCheck(playerP, MGPLAYER_ATTR_COMSTK) && (HuPadBtnDown[playerP->padNo] & PAD_BUTTON_A)) {
            if (playerP->actionFlag & MGPLAYER_ACTFLAG_JUMP) {
                MgPlayerModeSet(playerP, MGPLAYER_MODE_JUMP);
            }
        } else if (playerP->actionFlag & MGPLAYER_ACTFLAG_WALK) {
            speed = HuMag2Point2D(playerP->actor->vel.x, playerP->actor->vel.z);
            if (speed > 25.0f) {
                fn_1_62D4(playerP, 2);
            } else if (speed > 0.001) {
                fn_1_62D4(playerP, 1);
            } else {
                fn_1_62D4(playerP, 0);
            }
        } else if (fabsf(playerP->actor->velY) > 2000.0f) {
            MgPlayerModeSet(playerP, MGPLAYER_MODE_FALL);
        }
    }
}

void fn_1_747C(MGPLAYER *playerP)
{
    HuVecF pos;

    MgActorPosGet(playerP->actor, &pos);
    Hu3DModelPosSet(playerP->actor->mdlId, pos.x, pos.y, pos.z);
    CharModelLandDustCreateStep(playerP->charNo, &pos);
}

#define GET_ACTOR_VELY(actorP, speed) \
    ((actorP->gravity) ? (actorP->gravity+(actorP->gravity*((-1+sqrtf(1+(8*(speed/actorP->gravity))))/2))) : 0)

#define GET_STICK_SPEED(playerP, out) do { \
    HuVecF dir; \
    dir.x = HuPadStkX[playerP->padNo]/5.6f; \
    dir.y = 0; \
    dir.z = HuPadStkY[playerP->padNo]/5.6f; \
    out = HuMag2Point3D(dir.x, dir.y, dir.z); \
} while (0)

void fn_1_74D8(MGPLAYER *playerP)
{
    MGACTOR *actorP = playerP->actor;
    MIKE_PLAYER *mikeP = lbl_1_bss_C4[playerP->playerNo];

    switch (playerP->subMode) {
        case 0:
            CharFXPlay(mikeP->charNo, 593);
            fn_1_62D4(playerP, 3);
            actorP->velY = GET_ACTOR_VELY(playerP->actor, 25000);
            MgPlayerModeAttrSet(playerP, MGPLAYER_MODEATTR_AIR);
            playerP->timer = 1.0f;
            playerP->subMode = 1;
            break;
        case 1:
            actorP->velY = GET_ACTOR_VELY(playerP->actor, 25000) - (playerP->timer * actorP->gravity);
            if (playerP->timer >= 10.0f) {
                playerP->timer = 0.0f;
                playerP->subMode = 2;
            } else if ((((actorP->colGroundAttr & 0x7F) && actorP->colNorm.y > 0.0f) || (actorP->colGroundAttr & 0x4000)) && actorP->velY < 0.001) {
                float speed;
                GET_STICK_SPEED(playerP, speed);
                if (speed < 25.0f) {
                    fn_1_62D4(playerP, 4);
                    MgPlayerAttrSet(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                    playerP->timer = 10.0f;
                    playerP->subMode = 3;
                } else {
                    MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                    fn_1_62D4(playerP, 0);
                }
            }
            playerP->timer++;
            break;
        case 2:
            fn_1_62D4(playerP, 3);
            if ((((actorP->colGroundAttr & 0x7F) && actorP->colNorm.y > 0.0f) || (actorP->colGroundAttr & 0x4000)) && actorP->velY < 0.001) {
                float speed;
                GET_STICK_SPEED(playerP, speed);
                if (speed < 25.0f) {
                    fn_1_62D4(playerP, 4);
                    MgPlayerAttrSet(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                    playerP->timer = 10.0f;
                    playerP->subMode = 3;
                } else {
                    MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                    fn_1_62D4(playerP, 0);
                    if (!(CharAttrGet(playerP->charNo) & CHAR_ATTR_VOICEFLAG)) {
                        fn_1_747C(playerP);
                    }
                }
            }
            break;
        case 3:
            if (playerP->timer <= 9.0f && !MgPlayerModeAttrCheck(playerP, MGPLAYER_MODEATTR_SQUISH_HARD)) {
                MgPlayerAttrReset(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            }
            if (playerP->timer > 0.0f) {
                playerP->timer--;
            } else {
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                fn_1_62D4(playerP, 0);
            }
            break;
    }
}

void fn_1_9014(MGPLAYER *playerP)
{
    MGACTOR *actorP = playerP->actor;

    switch (playerP->subMode) {
        case 0:
            fn_1_62D4(playerP, 3);
            MgPlayerModeAttrSet(playerP, MGPLAYER_MODEATTR_AIR);
            if (actorP->colGroundAttr & 0x407F) {
                float speed;
                GET_STICK_SPEED(playerP, speed);
                if (speed < 25.0f) {
                    fn_1_62D4(playerP, 4);
                    MgPlayerAttrSet(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                    playerP->timer = 10.0f;
                    playerP->subMode = 1;
                } else {
                    MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                    fn_1_62D4(playerP, 0);
                    if (!(CharAttrGet(playerP->charNo) & CHAR_ATTR_VOICEFLAG)) {
                        fn_1_747C(playerP);
                    }
                }
            }
            break;
        case 1:
            if (playerP->timer <= 9.0f && !MgPlayerModeAttrCheck(playerP, MGPLAYER_MODEATTR_SQUISH_HARD)) {
                MgPlayerAttrReset(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            }
            if (playerP->timer > 0.0f) {
                if (!MgPlayerAttrCheck(playerP, MGPLAYER_ATTR_COMSTK) && (HuPadBtnDown[playerP->padNo] & PAD_BUTTON_A)) {
                    if (!MgPlayerModeAttrCheck(playerP, MGPLAYER_MODEATTR_SQUISH_HARD)) {
                        MgPlayerAttrReset(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                    }
                    if (playerP->timer >= 6.0f && !(CharAttrGet(playerP->charNo) & CHAR_ATTR_VOICEFLAG)) {
                        fn_1_747C(playerP);
                    }
                    MgPlayerModeSet(playerP, MGPLAYER_MODE_JUMP);
                }
                playerP->timer--;
            } else {
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                fn_1_62D4(playerP, 0);
            }
            break;
    }
}

float fn_1_9E68(float angle)
{
    angle = fmod(angle, 360.0);
    if (angle < -180.0f) {
        angle += 360.0f;
    } else if (angle > 180.0f) {
        angle -= 360.0f;
    }
    return angle;
}

void fn_1_9F00(MGPLAYER *playerP)
{
    MGACTOR *actorP = playerP->actor;
    MIKE_PLAYER *mikeP;
    Mtx rotMtx;
    HuVecF up;
    HuVecF rotDir;
    HuVecF stunDir;

    switch (playerP->subMode) {
        case 0:
            playerP->stunAngle = fn_1_9E68(playerP->stunAngle);
            actorP->rotY = fn_1_9E68(actorP->rotY);
            up.x = 0.0f;
            up.y = 0.0f;
            up.z = 1.0f;
            MTXRotDeg(rotMtx, 'Y', playerP->actor->rotY);
            PSMTXMultVec(rotMtx, &up, &rotDir);
            MTXRotDeg(rotMtx, 'Y', playerP->stunAngle);
            PSMTXMultVec(rotMtx, &up, &stunDir);
            fn_1_62D4(playerP, 10);
            actorP->rotY = fn_1_9E68(180.0f + playerP->stunAngle);
            playerP->timer = 45.0f;
            MgPlayerAttrSet(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
            playerP->stunType = MGPLAYER_STUN_FREEZE;
            playerP->subMode = 1;
            break;
        case 1:
            if (playerP->timer > 0.0f) {
                actorP->vel.x = 0.0f;
                actorP->vel.y = 0.0f;
                if (playerP->timer > 25.0f) {
                    actorP->vel.z = -(playerP->timer / 1.4f) * ((playerP->timer - 25.0f) / 20.0f);
                }
                playerP->timer--;
            } else {
                fn_1_62D4(playerP, 11);
                playerP->timer = 30.0f;
                playerP->subMode = 2;
            }
            break;
        case 2:
            if (playerP->timer > 0.0f) {
                playerP->timer--;
            } else {
                fn_1_1B40(2, NULL);
                fn_1_1E1C(0x250000, 1);
                playerP->stunType = MGPLAYER_STUN_BLINK;
                MgPlayerAttrReset(playerP, MGPLAYER_ATTR_ANGLELOCK | MGPLAYER_ATTR_MOVEOFF);
                mikeP = lbl_1_bss_C4[playerP->playerNo];
                fn_1_45C4(mikeP, MIKE_PLAYER_STOP);
                MgPlayerAttrReset(playerP, MGPLAYER_ATTR_COMSTK);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                fn_1_62D4(playerP, 0);
            }
            break;
    }
}

void fn_1_A8F4(MGPLAYER *playerP)
{
    s16 seTbl[] = { 0x56B, 0x56A, 0x56C, 0x31B, 0x56D, 0x56F, 0x56E, 0x568, 0x2D3, 0x28B, 0x569 };
    HuVecF pos;
    float t;

    pos = playerP->actor->pos;
    pos.y += 40.0f;
    switch (playerP->subMode) {
        case 0:
            playerP->timer = 0.0f;
            playerP->subMode = 1;
            break;
        case 1:
            playerP->timer++;
            if (60.0f == playerP->timer) {
                CharMotionVoiceOnSet(playerP->charNo, 38, FALSE);
                HuAudFXPlay(seTbl[playerP->charNo]);
                fn_1_62D4(playerP, 13);
                playerP->subMode = 2;
            }
            break;
        case 2:
            playerP->timer++;
            if (fn_1_6A50(lbl_1_bss_C4[playerP->playerNo])) {
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                fn_1_C318(playerP->playerNo - 1, NULL, FALSE);
                CharMotionVoiceOnSet(playerP->charNo, 38, TRUE);
                return;
            }
            break;
    }
    t = playerP->timer / 60.0f;
    pos.y += 400.0f * (t * t);
    fn_1_C2E4(playerP->playerNo - 1, &pos, TRUE);
    t = (t < 0.25f) ? 0.0f : ((t > 0.875f) ? 1.0f : (t - 0.25f) / 0.625f);
    Hu3DModelScaleSet(playerP->actor->mdlId, t * t, 1.0f, t * t);
}

void fn_1_AD6C(MGPLAYER *playerP)
{
    switch (playerP->subMode) {
        case 0:
            fn_1_62D4(playerP, 12);
            playerP->subMode = 1;
            break;
        case 1:
            if (fn_1_6A50(lbl_1_bss_C4[playerP->playerNo])) {
                fn_1_62D4(playerP, 0);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
            }
            break;
    }
}

void fn_1_B244(MGPLAYER *playerP)
{
    switch (playerP->subMode) {
        case 0:
            fn_1_62D4(playerP, 13);
            playerP->subMode = 1;
            break;
        case 1:
            if (fn_1_6A50(lbl_1_bss_C4[playerP->playerNo])) {
                playerP->work[0] = 0;
                playerP->subMode = 2;
            }
            break;
        case 2:
            if (playerP->work[0]++ >= 0) {
                fn_1_62D4(playerP, 0);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
            }
            break;
    }
}

void fn_1_B754(MGPLAYER *playerP)
{
    HuVecF pos;

    switch (playerP->subMode) {
        case 0:
            fn_1_62D4(playerP, 14);
            fn_1_DDFC();
            fn_1_E0B8(0);
            MgActorVelYSet(lbl_1_bss_F0->actor, 0.0f);
            MgActorGravitySet(lbl_1_bss_F0->actor, 0.0f);
            MgActorColAttrSet(lbl_1_bss_F0->actor, 6);
            playerP->work[0] = 0;
            playerP->subMode = 1;
            break;
        case 1:
            if (playerP->work[0]++ >= 40) {
                playerP->subMode = 2;
            } else {
                MgActorPosGet(lbl_1_bss_F0->actor, &pos);
                pos.y += 5.0f;
                MgActorPosSet(lbl_1_bss_F0->actor, &pos);
            }
            break;
        case 2:
            if (playerP->work[0]++ >= 180) {
                fn_1_62D4(playerP, 0);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
            }
            break;
    }
    Hu3DModelPosGet(lbl_1_bss_F0->actor->mdlId, &pos);
}

void fn_1_BCF4(MGPLAYER *playerP)
{
    MIKE_PLAYER *mikeP = lbl_1_bss_C4[playerP->playerNo];

    switch (playerP->subMode) {
        case 0:
            fn_1_45B0(mikeP, MIKE_PLAYER_STOP);
            MgPlayerAttrSet(playerP, MGPLAYER_ATTR_COMSTK);
            fn_1_62D4(playerP, 15);
            playerP->work[0] = 0;
            playerP->subMode = 1;
            break;
        case 1:
            if (playerP->work[0]++ == 15) {
                fn_1_30A0(&lbl_1_bss_F0->pos, 1335);
                fn_1_DCEC(mikeP);
                playerP->subMode = 2;
            }
            if (fn_1_6A50(mikeP)) {
                fn_1_62D4(playerP, 0);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
            }
            break;
        case 2:
            if (fn_1_6A50(mikeP)) {
                fn_1_1B40(0, NULL);
                fn_1_1E1C(0x250001, 6);
                MgPlayerModeSet(playerP, MGPLAYER_MODE_WALK);
                MgPlayerAttrReset(playerP, MGPLAYER_ATTR_COMSTK);
                fn_1_45C4(mikeP, MIKE_PLAYER_STOP);
            }
            break;
    }
}
