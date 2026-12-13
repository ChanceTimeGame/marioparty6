/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m644dll/m644.h"
#include "game/wipe.h"
#include "game/esprite.h"
#include "game/charman.h"

int rand8(void);

/* com walk speed by difficulty */
float lbl_1_data_178[4] = { 10.0f, 10.0f, 11.0f, 14.0f };

unsigned int lbl_1_data_188[17] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mariomot, 0x05),
    DATANUM(DATA_mariomot, 0x38),
    DATANUM(DATA_mario, 0xCB),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mario, 0xCA),
    DATANUM(DATA_mariomot, 0x0F),
    DATANUM(DATA_mariomot, 0x10),
    DATANUM(DATA_mariomot, 0x11),
    DATANUM(DATA_mariomot, 0x12),
    DATANUM(DATA_mariomot, 0x16),
    DATANUM(DATA_mariomot, 0x16),
    0,
};

s32 lbl_1_data_1CC = -1;


void fn_1_20E4(MGPLAYER *player)
{
    MgPlayerAttrSet(player, MGPLAYER_ATTR_COMSTK);
}

void fn_1_2110(MGPLAYER *player)
{
    MgPlayerAttrReset(player, MGPLAYER_ATTR_COMSTK);
}

int fn_1_213C(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    if (b->paramB & 0x100) {
        return 0;
    }
    else {
        return 1;
    }
}

void fn_1_215C(M644_PLAYER *work)
{
    if (work->type) {
        work->comMode = 0;
        work->comTimer = 0;
        work->comTarget = -1;
        fn_1_21B8(work);
        fn_1_24D4(work);
    }
}

void fn_1_21B8(M644_PLAYER *work)
{
    s32 rockNo = fn_1_9124(work->grpNo);
    s32 unused = fn_1_6588(rockNo);
    HuVecF pos;
    s32 i;

    fn_1_1EA8(rockNo >> 1, &pos, work->comMtx);
    for (i = 0; i < 3; i++) {
        work->comDist[i] = fn_1_65A4(work->grpNo, rockNo, i);
        fn_1_6684(rockNo, i, &work->comPosB[i]);
        fn_1_671C(rockNo, i, &work->comPosA[i]);
    }
    work->comLen = fn_1_6768(rockNo, 0);
}

void fn_1_2288(M644_PLAYER *work)
{
    HuVecF pos;
    s32 target = work->comTarget;
    HuVecF a = work->comPosA[target];
    HuVecF b = work->comPosB[target];
    s32 rockNo = fn_1_9124(work->grpNo);
    s32 type = fn_1_67CC(rockNo, 0);
    float scaleZ[3] = { 1.8f, 1.2f, 1.1f };
    float scaleX[3] = { 1.45f, 1.0f, 1.0f };
    s32 side;

    MgActorPosGet(work->partner->player->actor, &pos);
    a.z += work->comLen * scaleZ[type];
    PSMTXMultVec(work->comMtx, &a, &a);
    side = a.x * (pos.z - b.z) + (pos.x * (b.z - a.z) + b.x * (a.z - pos.z));
    if (side != 0) {
        a = work->comPosA[target];
        a.z += work->comLen * scaleZ[type];
        if (side > 0) {
            a.x += (work->comLen / 2.0f) * scaleX[type];
        }
        else {
            a.x -= (work->comLen / 2.0f) * scaleX[type];
        }
        PSMTXMultVec(work->comMtx, &a, &a);
    }
    work->comGoal = a;
}

void fn_1_24D4(M644_PLAYER *work)
{
    s32 i;
    s32 target = 0;
    float min = -1.0f;

    if (work->comDif == 2 || work->comDif == 3) {
        for (i = 0; i < 3; i++) {
            if (work->comDist[i] < 0.0f) {
                continue;
            }
            if (min < 0.0f) {
                min = work->comDist[i];
                target = i;
            }
            else {
                if (work->comDist[i] < min) {
                    target = i;
                }
                if (work->comDist[i] == min && rand8() % 100 < 50) {
                    target = i;
                }
            }
        }
        if ((work->partner->comDif == 2 || work->partner->comDif == 3) && work->partner->comTarget != -1) {
            target = work->partner->comTarget;
        }
    }
    else {
        s32 tries = 10;
        do {
            i = rand8() % 3;
            if (--tries == 0) {
                break;
            }
        } while (work->comDist[i] < 0.0f);
        target = i;
    }
    work->comTarget = target;
    fn_1_2288(work);
    MgPlayerComStkOn(work->player);
    MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 0.0f);
}

void fn_1_28CC(M644_PLAYER *work)
{
    s32 rockNo = fn_1_9124(work->grpNo);
    Mtx mtx;
    HuVecF rockPos;
    HuVecF mid;
    HuVecF a;
    HuVecF b;

    work->comTarget = 0;
    fn_1_1EA8(rockNo >> 1, &rockPos, mtx);
    fn_1_7FF4(work->grpNo, 0, &a);
    fn_1_7FF4(work->grpNo, 1, &b);
    mid.x = (a.x + b.x) / 2.0f;
    mid.y = (a.y + b.y) / 2.0f;
    mid.z = (a.z + b.z) / 2.0f;
    work->comGoal.x = (rockPos.x + mid.x) / 2.0f;
    work->comGoal.y = (rockPos.y + mid.y) / 2.0f;
    work->comGoal.z = (rockPos.z + mid.z) / 2.0f;
    OSReport("%d,  %d : %f, %f, %f\n", rockNo >> 1, work->no, work->comGoal.x, work->comGoal.y, work->comGoal.z);
    work->comGoal.x += frandmod(400) - 200.0f;
    if ((rockNo >> 1) == 4) {
        work->comGoal.z += frandmod(140) - 40.0f;
    }
    else {
        work->comGoal.z += frandmod(200) - 100.0f;
    }
    MgPlayerComStkOn(work->player);
    MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 0.0f);
    OSReport("target %d : %f, %f, %f\n", work->no, work->comGoal.x, work->comGoal.y, work->comGoal.z);
}

BOOL fn_1_2B44(M644_PLAYER *work)
{
    work->comMode = 2;
    if (work->comTarget == -1) {
        fn_1_21B8(work);
        fn_1_24D4(work);
    }
    if (MgPlayerVecChase(work->player, &work->comGoal, work->comSpeed, 40.0f)) {
        s32 target = work->comTarget;
        HuVecF pos = work->comPosA[target];
        PSMTXMultVec(work->comMtx, &pos, &pos);
        MgPlayerComStkOff(work->player);
        work->comMode = 3;
        MgActorVecChase(work->player->actor, &pos, 0.0f, 0.0f);
        return TRUE;
    }
    if (work->comMode != 7 && (work->comDif == 0 || work->comDif == 1)) {
        float range = 112.0f;
        HuVecF pos;
        HuVecF partnerPos;
        HuVecF dir;
        range *= range;
        MgActorPosGet(work->player->actor, &pos);
        MgActorPosGet(work->partner->player->actor, &partnerPos);
        PSVECSubtract(&pos, &partnerPos, &dir);
        dir.y = 0.0f;
        if (PSVECSquareMag(&dir) < range && work->partner->comMode != 7
            && (work->partner->player->mode != MGPLAYER_MODE_JUMP || work->partner->player->mode != MGPLAYER_MODE_KICK)) {
            MgPlayerModeLandSet(work->player, MGPLAYER_MODE_JUMP);
            work->comMode = 7;
        }
    }
    if (work->comDif != 0 && work->comDif != 1) {
        fn_1_2288(work);
    }
    return FALSE;
}

s32 fn_1_2FE0(M644_PLAYER *work)
{
    s32 chance;

    if (work->player->mode != MGPLAYER_MODE_PUNCH && work->player->mode != MGPLAYER_MODE_KICK) {
    if (work->player->mode == MGPLAYER_MODE_JUMP) {
        work->comTimer--;
        if (work->comTimer == 0) {
            MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_B, 0);
            work->comMode = 6;
        }
        else if (work->comTimer != 1) {
            MgPlayerPadSet(work->player, 0, 0, 0, PAD_BUTTON_A);
        }
    }
    else {
        chance = 0;
        switch (work->comDif) {
            case 0:
                chance = 5;
                break;
            case 1:
                chance = 40;
                break;
            case 2:
                chance = 50;
                break;
            case 3:
                chance = 65;
                if (lbl_1_data_1CC != work->grpNo || lbl_1_data_1CC == -1) {
                    chance = 80;
                }
                break;
        }
        if (rand8() % 100 > chance) {
            MgPlayerModeLandSet(work->player, MGPLAYER_MODE_PUNCH);
            work->comMode = 6;
            work->comTimer = 0;
        }
        else {
            MgPlayerPadSet(work->player, 0, 0, PAD_BUTTON_A, 0);
            switch (work->comDif) {
                case 0:
                    work->comTimer = rand8() % 4 + 12;
                    break;
                case 1:
                    work->comTimer = rand8() % 4 + 10;
                    break;
                case 2:
                    work->comTimer = rand8() % 4 + 6;
                    break;
                case 3:
                    work->comTimer = rand8() % 4 + 4;
                    if (lbl_1_data_1CC != work->grpNo || lbl_1_data_1CC == -1) {
                        work->comTimer = rand8() % 2 + 4;
                    }
                    break;
            }
        }
    }
    if (work->comTimer == 0 && work->comMode != 6) {
        work->comMode != 6;
    }
    }
}

s32 fn_1_32D0(M644_PLAYER *work)
{
    if (work->player->mode != MGPLAYER_MODE_PUNCH && work->player->mode != MGPLAYER_MODE_KICK
        && !MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR)) {
        work->comMode = 0;
    }
}

void fn_1_3338(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            if (rand8() % 100 < 50) {
                fn_1_24D4(work);
            }
            else {
                fn_1_28CC(work);
            }
            work->comTimer = 0;
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            if (rand8() % 100 < 50) {
                work->comMode = 4;
                work->comTimer = 10;
            }
            else {
                work->comMode = 1;
                work->comTimer = 40;
            }
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
        case 1:
            work->comTimer--;
            if (work->comTimer == 0) {
                fn_1_21B8(work);
                if (rand8() % 100 < 50) {
                    fn_1_24D4(work);
                }
                else {
                    fn_1_28CC(work);
                }
                work->comTimer = 0;
                fn_1_2B44(work);
            }
            break;
    }
}

void fn_1_3BBC(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            if (rand8() % 100 < 75) {
                fn_1_24D4(work);
            }
            else {
                fn_1_28CC(work);
            }
            work->comTimer = 0;
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            if (rand8() % 100 < 70) {
                work->comMode = 4;
                work->comTimer = 8;
            }
            else {
                work->comMode = 1;
                work->comTimer = 40;
            }
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
        case 1:
            work->comTimer--;
            if (work->comTimer == 0) {
                fn_1_21B8(work);
                if (rand8() % 100 < 75) {
                    fn_1_24D4(work);
                }
                else {
                    fn_1_28CC(work);
                }
                work->comTimer = 0;
                fn_1_2B44(work);
            }
            break;
    }
}

void fn_1_4440(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            fn_1_24D4(work);
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            work->comMode = 4;
            work->comTimer = 8;
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
    }
}

void fn_1_46C0(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *player = work->player;

    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_HIT | MGPLAYER_VIBATTR_KNOCKBACK)) {
        fn_1_215C(work);
    }
    switch (work->comMode) {
        case 0:
            fn_1_21B8(work);
            fn_1_24D4(work);
            fn_1_2B44(work);
            break;
        case 2:
        case 7:
            fn_1_2B44(work);
            break;
        case 3:
            work->comMode = 4;
            work->comTimer = 5;
            break;
        case 4:
            work->comTimer--;
            if (work->comTimer == 0) {
                work->comMode = 5;
                fn_1_2FE0(work);
            }
            break;
        case 5:
            fn_1_2FE0(work);
            break;
        case 6:
            fn_1_32D0(work);
            break;
    }
}

void fn_1_4940(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    switch (work->comDif) {
        case 0:
            fn_1_3338(obj);
            break;
        case 1:
            fn_1_3BBC(obj);
            break;
        case 2:
            fn_1_4440(obj);
            break;
        case 3:
            fn_1_46C0(obj);
            break;
    }
}

void fn_1_58A8(OMOBJ *obj);
void fn_1_5AE4(OMOBJ *obj);
void fn_1_5C04(OMOBJ *obj);
void fn_1_5F50(OMOBJ *obj);
void fn_1_60E0(OMOBJ *obj);
void fn_1_6250(OMOBJ *obj);
void fn_1_6394(OMOBJ *obj);
void fn_1_7E5C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx);
void fn_1_7F8C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx);
void fn_1_7FF4(s32 grpNo, s32 grpIdx, HuVecF *pos);
void fn_1_8064(s32 grpNo, s32 grpIdx, Mtx mtx);

M644_PLAYER lbl_1_bss_78[4];

static inline void PlayerMotionShift(MGPLAYER *playerP, s32 motNo, u32 attr)
{
    CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[motNo], 0.0f, 15.0f, attr);
}

static inline void PlayerModeSet(MGPLAYER *playerP, s32 mode)
{
    MgPlayerModeSet(playerP, mode);
}

s32 fn_1_4E84(void)
{
    s32 i = 0;
    s32 grpIdx[2] = { 0, 0 };
    OMOBJ *obj;
    M644_PLAYER *work;
    s32 j;

    grpIdx[0] = rand8() % 2;
    grpIdx[1] = rand8() % 2;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(fn_1_A0(), 0x200, 0, 0, 0, fn_1_58A8);
        obj->data = &lbl_1_bss_78[i];
        memset(obj->data, 0, sizeof(M644_PLAYER));
        work = obj->data;
        work->no = i;
        work->grpNo = GwPlayerConf[i].grpNo;
        work->grpIdx = grpIdx[work->grpNo];
        grpIdx[work->grpNo] = 1 - grpIdx[work->grpNo];
        work->type = GwPlayerConf[i].type;
        work->comDif = GwPlayerConf[i].comDif;
        work->unk18 = 0;
        work->unk1C = 1;
        work->padNo = GwPlayerConf[i].padNo;
        work->comMode = 0;
        work->comTimer = 0;
        work->comTarget = -1;
        work->comSpeed = lbl_1_data_178[work->comDif];
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && lbl_1_bss_78[i].grpNo == lbl_1_bss_78[j].grpNo) {
                lbl_1_bss_78[i].partner = &lbl_1_bss_78[j];
                break;
            }
        }
    }
}

void fn_1_50E0(s32 no)
{
    if (lbl_1_bss_78[no].comTarget == lbl_1_bss_78[no].partner->comTarget) {
        lbl_1_bss_78[no].partner->comTarget = -1;
    }
    lbl_1_bss_78[no].comTarget = -1;
}

MGPLAYER *fn_1_5150(s32 no)
{
    return lbl_1_bss_78[no].player;
}

s32 fn_1_5168(s32 no)
{
    return lbl_1_bss_78[no].unk18;
}

void fn_1_5180(s32 no)
{
    lbl_1_bss_78[no].unk18 = 0;
}

s32 fn_1_519C(s32 no)
{
    return lbl_1_bss_78[no].grpNo;
}

void fn_1_51B4(s32 grpNo, s32 mode)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            lbl_1_bss_78[i].unk1C = mode;
        }
    }
}

s32 fn_1_5210(s32 grpNo)
{
    s32 result = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo && lbl_1_bss_78[i].unk20 != 0) {
            result = 1;
        }
    }
    return result;
}

void fn_1_5284(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 9, HU3D_MOTATTR_LOOP);
            PlayerModeSet(lbl_1_bss_78[grpNo * 2].player, 0);
        }
    }
}

void fn_1_5364(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 0, HU3D_MOTATTR_LOOP);
            PlayerModeSet(lbl_1_bss_78[grpNo * 2].player, 0);
        }
    }
}

void fn_1_5444(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 3, 0);
        }
    }
}

void fn_1_54F0(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 4, 0);
        }
    }
}

void fn_1_559C(s32 grpNo)
{
    s32 i = 0;
    MGPLAYER *playerP;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            playerP = lbl_1_bss_78[i].player;
            CharMotionShiftSet(playerP->charNo, playerP->omObj->mtnId[7], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionAttrSet(playerP->omObj->mtnId[7], 1);
        }
    }
}

void fn_1_5660(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            omVibrate(i, 20, 20, 0);
        }
    }
}

void fn_1_56D4(s32 grpNo)
{
    s32 i = 0;

    for (i = 0; i < 4; i++) {
        if (grpNo == lbl_1_bss_78[i].grpNo) {
            PlayerMotionShift(lbl_1_bss_78[i].player, 8, 0);
        }
    }
}


void fn_1_5780(OMOBJ *obj, HuVecF *posOut)
{
    M644_PLAYER *work = obj->data;
    HuVecF rot;
    HuVecF pos;
    Mtx mtx;

    pos.x = 150.0f * work->grpIdx;
    pos.y = 0.0f;
    pos.z = -200.0f;
    fn_1_8064(work->grpNo, work->grpIdx, mtx);
    Hu3DMtxTransGet(mtx, &pos);
    MgActorPosSetRaw(work->player->actor, &pos);
    Hu3DModelPosSetV(work->player->actor->mdlId, &pos);
    Hu3DMtxRotGet(mtx, &rot);
    Hu3DModelRotSetV(work->player->actor->mdlId, &rot);
    if (posOut != NULL) {
        *posOut = pos;
    }
}

void fn_1_58A8(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    s32 camBit[2] = { 1, 2 };
    MGACTOR_PARAM param;

    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->no;
    param.type = 0;
    param.attr = 0;
    param.correctHookParam = 0;
    param.narrowHook = fn_1_213C;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->no, &param, 4, camBit[work->grpNo], ~MGPLAYER_ACTFLAG_HIPDROP, lbl_1_data_188);
    {
        HuVecF pos = { 0.0f, 0.0f, 89000.0f };
        fn_1_7FF4(work->grpNo, work->grpIdx, &pos);
        MgActorPosSet(work->player->actor, &pos);
    }
    Hu3DModelLayerSet(work->player->actor->mdlId, 4);
    CharEffectLayerSet(5);
    CharModelVoiceFlagSet(work->player->charNo, TRUE);
    MgPlayerVibrateCreate(work->player);
    MgActorColMaskSet(work->player->actor, work->grpNo * 0x21 + 0x21);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit[work->grpNo]);
    Hu3DModelAttrReset(work->player->actor->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    MgPlayerComStkOn(work->player);
    MgActorColAttrSet(work->player->actor, 6);
    MgActorGravitySet(work->player->actor, 0.0f);
    fn_1_7E5C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
    Hu3DMotionSet(work->player->actor->mdlId, work->player->omObj->mtnId[9]);
    MgPlayerDespawn(work->player);
    obj->objFunc = fn_1_5AE4;
}

void fn_1_5AE4(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 5) {
        fn_1_215C(work);
        obj->objFunc = fn_1_5C04;
    }
}

void fn_1_5C04(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    HuVecF pos;
    HuVecF target;
    s32 no;

    if (work->unk1C == 2) {
        work->unk20 = 1;
        if (lbl_1_data_1CC == -1) {
            lbl_1_data_1CC = work->grpNo;
        }
        fn_1_5780(obj, &pos);
        fn_1_2110(work->player);
        MgPlayerSpawn(work->player, &pos);
        fn_1_7F8C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
        MgPlayerComStkOff(work->player);
        MgActorColAttrReset(work->player->actor, 6);
        MgActorGravitySet(work->player->actor, 150.0f);
        MgPlayerModeSet(work->player, 0);
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        CharModelLandDustCreate(work->player->charNo, &pos);
        no = fn_1_9124(work->grpNo);
        fn_1_1EA8(no >> 1, &target, work->comMtx);
        MgActorVecChase(work->player->actor, &target, 0.0f, 0.0f);
        if (work->type == 1) {
            fn_1_215C(work);
        }
        obj->objFunc = fn_1_5F50;
    }
}

void fn_1_5F50(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;
    MGPLAYER *playerP = work->player;
    s32 mode;
    s32 time;
    HuVecF pos;

    if (playerP->mode == MGPLAYER_MODE_PUNCH || playerP->mode == MGPLAYER_MODE_KICK) {
        switch (playerP->mode) {
            case MGPLAYER_MODE_PUNCH:
                mode = 0;
                time = 10;
                break;
            case MGPLAYER_MODE_KICK:
                mode = 1;
                time = 10;
                break;
        }
        work->unk14 = mode;
        if (work->unk16 == time) {
            work->unk18 = 1;
        }
        else {
            work->unk18 = 0;
        }
        work->unk16++;
    }
    else {
        work->unk14 = 4;
        work->unk16 = 0;
    }
    if (MgPlayerVibAttrCheck(work->player, MGPLAYER_VIBATTR_SQUISH)) {
        CharFXPlay(work->player->charNo, 0x24C);
    }
    if (work->type == 1) {
        fn_1_4940(obj);
    }
    if (work->unk1C == 3) {
        MgPlayerComStkOn(work->player);
        fn_1_7FF4(work->grpNo, work->grpIdx, &pos);
        work->unk24 = pos;
        MgActorColAttrSet(work->player->actor, 4);
        obj->objFunc = fn_1_60E0;
    }
    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
    }
}

void fn_1_60E0(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
        return;
    }
    if (work->unk20 != 0) {
        fn_1_20E4(work->player);
        if (work->player->stunType != 0 || MgPlayerModeAttrCheck(work->player, MGPLAYER_MODEATTR_AIR) || work->player->mode != 0) {
            return;
        }
        if (MgPlayerVecChase(work->player, &work->unk24, 12.0f, 60.0f)) {
            work->player->actor->gravity = 0.0f;
            work->unk20 = 0;
        }
    }
    if (work->unk1C == 4) {
        work->unk14 = 4;
        CharModelVoiceFlagSet(work->player->charNo, FALSE);
        MgPlayerDespawn(work->player);
        fn_1_7E5C(work->player->actor->mdlId, work->grpNo, work->grpIdx);
        obj->objFunc = fn_1_6250;
    }
}

void fn_1_6250(OMOBJ *obj)
{
    M644_PLAYER *work = obj->data;

    if (MgSeqModeGet() == 6 || MgSeqModeGet() == 7 || MgSeqModeGet() == 8) {
        MgPlayerComStkOn(work->player);
        obj->objFunc = NULL;
        return;
    }
    if (work->unk1C == 1) {
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[9], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        lbl_1_data_1CC = -1;
        obj->objFunc = fn_1_5C04;
    }
    if (work->unk1C == 5) {
        CharMotionShiftSet(work->player->charNo, work->player->omObj->mtnId[9], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
        CharModelVoiceFlagSet(work->player->charNo, TRUE);
        obj->objFunc = fn_1_6394;
    }
}

void fn_1_6394(OMOBJ *obj)
{
}

