#define _MATH_H
#include "REL/m609dll/m609.h"

extern int __float_nan[];
extern int __float_huge[];

#define INFINITY (*(float *)__float_huge)
#define NAN (*(float *)__float_nan)

#pragma cplusplus on
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}
#pragma cplusplus reset

/* .bss */
s16 lbl_1_bss_6E50[10];
HuVecF *lbl_1_bss_6E28[10];

/* The order of the blocks: each block's place is its unk08 */
s16 lbl_1_data_3F8[34] = {
    46, 47, 51, 52, 56, 60, 64, 61, 65, 48, 76, 78, 49, 68, 72, 69, 73,
    53, 54, 77, 79, 70, 74, 71, 75, 62, 66, 63, 67, 57, 58, 59, 55, 50
};

/* The points of each block type to jump to */
HuVecF lbl_1_data_43C[8] = {
    { 300.0f, 0.0f, 100.0f },
    { 300.0f, 0.0f, -100.0f },
    { 100.0f, 0.0f, 100.0f },
    { 100.0f, 0.0f, -100.0f },
    { -100.0f, 0.0f, 100.0f },
    { -100.0f, 0.0f, -100.0f },
    { -300.0f, 0.0f, 100.0f },
    { -300.0f, 0.0f, -100.0f },
};

HuVecF lbl_1_data_49C[4] = {
    { 100.0f, 0.0f, 100.0f },
    { 100.0f, 0.0f, -100.0f },
    { -100.0f, 0.0f, 100.0f },
    { -100.0f, 0.0f, -100.0f },
};

HuVecF lbl_1_data_4CC[4] = {
    { 300.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_4FC[4] = {
    { 300.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_52C[4] = {
    { 300.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_55C[4] = {
    { 300.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_58C[2] = {
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_5A4[2] = {
    { 100.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_5BC[6] = {
    { 188.0f, 0.0f, 70.5f },
    { 188.0f, 0.0f, -70.5f },
    { 0.0f, 0.0f, 70.5f },
    { 0.0f, 0.0f, -70.5f },
    { -188.0f, 0.0f, 70.5f },
    { -188.0f, 0.0f, -70.5f },
};

HuVecF lbl_1_data_604[6] = {
    { 188.0f, 0.0f, 70.5f },
    { 188.0f, 0.0f, -120.5f },
    { 0.0f, 0.0f, 70.5f },
    { 0.0f, 0.0f, -70.5f },
    { -188.0f, 0.0f, 70.5f },
    { -188.0f, 0.0f, -120.5f },
};

void fn_1_11E2C(void)
{
    s16 waitTbl[4][2] = { { 15, 5 }, { 8, 3 }, { 1, 2 }, { 0, 1 } };
    s16 order[4];
    s16 rateTbl[4] = { 25, 5, 0, 0 };
    s16 i;
    s16 j;
    s16 num;
    s16 wait;

    lbl_1_bss_6E28[0] = lbl_1_data_43C;
    lbl_1_bss_6E50[0] = 8;
    lbl_1_bss_6E28[1] = lbl_1_data_49C;
    lbl_1_bss_6E50[1] = 4;
    lbl_1_bss_6E28[2] = lbl_1_data_4CC;
    lbl_1_bss_6E50[2] = 4;
    lbl_1_bss_6E28[3] = lbl_1_data_4FC;
    lbl_1_bss_6E50[3] = 4;
    lbl_1_bss_6E28[4] = lbl_1_data_52C;
    lbl_1_bss_6E50[4] = 4;
    lbl_1_bss_6E28[5] = lbl_1_data_55C;
    lbl_1_bss_6E50[5] = 4;
    lbl_1_bss_6E28[6] = lbl_1_data_58C;
    lbl_1_bss_6E50[6] = 2;
    lbl_1_bss_6E28[7] = lbl_1_data_5A4;
    lbl_1_bss_6E50[7] = 2;
    lbl_1_bss_6E28[8] = lbl_1_data_5BC;
    lbl_1_bss_6E50[8] = 6;
    lbl_1_bss_6E28[9] = lbl_1_data_604;
    lbl_1_bss_6E50[9] = 6;
    order[0] = order[1] = order[2] = order[3] = -1;
    for (i = 0, num = 0; i < 4; i++) {
        lbl_1_bss_24C[i].comSpeed = 10.0f;
        lbl_1_bss_24C[i].comRadius = 10.1f;
        lbl_1_bss_24C[i].comJumpSpeed = 10.0f;
        lbl_1_bss_24C[i].comJumpRadius = 10.1f;
        lbl_1_bss_24C[i].comMoveTimer = 0;
        lbl_1_bss_24C[i].comWait = 0;
        lbl_1_bss_24C[i].comWaitMax = 0;
        lbl_1_bss_24C[i].comOrder = 0;
        wait = waitTbl[lbl_1_bss_24C[i].comDif][0] + frandmod(waitTbl[lbl_1_bss_24C[i].comDif][1]);
        lbl_1_bss_24C[i].comWaitAdd = wait;
        lbl_1_bss_24C[i].comRate = rateTbl[lbl_1_bss_24C[i].comDif];
        if (lbl_1_bss_24C[i].comF != 0) {
            order[num] = num;
            num++;
        }
    }
    if (num != 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_24C[i].comF != 0) {
                do {
                    j = frandmod(num);
                } while (order[j] == -1);
                lbl_1_bss_24C[i].comOrder = order[j];
                order[j] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].comF != 0) {
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_24C[j].comF != 0 && lbl_1_bss_24C[i].comDif > lbl_1_bss_24C[j].comDif && lbl_1_bss_24C[i].comOrder > lbl_1_bss_24C[j].comOrder) {
                    order[0] = lbl_1_bss_24C[i].comOrder;
                    lbl_1_bss_24C[i].comOrder = lbl_1_bss_24C[j].comOrder;
                    lbl_1_bss_24C[j].comOrder = order[0];
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].comF != 0) {
            for (j = 0; j < 4; j++) {
                if (lbl_1_bss_24C[j].comF != 0 && lbl_1_bss_24C[i].comDif > lbl_1_bss_24C[j].comDif && lbl_1_bss_24C[i].comOrder > lbl_1_bss_24C[j].comOrder) {
                    order[0] = lbl_1_bss_24C[i].comOrder;
                    lbl_1_bss_24C[i].comOrder = lbl_1_bss_24C[j].comOrder;
                    lbl_1_bss_24C[j].comOrder = order[0];
                }
            }
        }
    }
}

void fn_1_125C4(void)
{
    M609_PLAYER *player;
    s16 i;

    if (lbl_1_bss_30.unk68 == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_24C[i].comF != 0 && lbl_1_bss_24C[i].unk6D == 0 && lbl_1_bss_24C[i].unk1B != 1) {
                player = &lbl_1_bss_24C[i];
                player->comBtn = 0;
                player->comBtnDown = 0;
                player->comStkX = 0;
                player->comStkY = 0;
                switch (player->comStat) {
                    case 0:
                        if (player->blockNo >= 46) {
                            fn_1_14B64(player);
                        }
                        break;
                    case 1:
                        break;
                }
            }
        }
    }
}

s16 fn_1_126F0(M609_PLAYER *player, s16 stopF)
{
    s16 result = 0;
    s16 done = 0;
    HuVecF pos;

    switch (player->comMoveMode) {
        case 0:
            MgPlayerComStkOn(lbl_1_bss_4.player[player->playerNo]);
            player->comMoveMode++;
            break;
        case 1:
            pos = player->comPos;
            done = MgPlayerVecChase(lbl_1_bss_4.player[player->playerNo], &pos, player->comSpeed, player->comRadius);
            if (done != 0) {
                if (stopF != 0) {
                    player->comMoveMode++;
                } else {
                    result = 1;
                }
            }
            break;
        case 2:
            MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
            player->comMoveMode = 0;
            result = 1;
            break;
    }
    return result;
}

s16 fn_1_12830(M609_PLAYER *player)
{
    s16 result = 0;

    switch (player->comJumpMode) {
        case 0:
            if (lbl_1_bss_4.player[player->playerNo]->mode != MGPLAYER_MODE_JUMP) {
                player->comBtnDown |= PAD_BUTTON_A;
            } else {
                MgPlayerComStkOn(lbl_1_bss_4.player[player->playerNo]);
                player->comBtn |= PAD_BUTTON_A;
                player->comJumpTime++;
                player->comJumpMode++;
            }
            break;
        case 1:
            if (player->unk72 >= 0) {
                MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                player->comJumpTime = 0;
                player->comJumpMode = 0;
                result = 1;
            } else {
                MgPlayerVecChase(lbl_1_bss_4.player[player->playerNo], &player->comJumpPos, player->comJumpSpeed, player->comJumpRadius);
                player->comBtn |= PAD_BUTTON_A;
                player->comJumpTime++;
            }
            break;
    }
    return result;
}

s16 fn_1_12990(M609_PLAYER *player)
{
    s16 result = 0;

    switch (player->comJumpMode) {
        case 0:
            if (lbl_1_bss_4.player[player->playerNo]->mode != MGPLAYER_MODE_JUMP) {
                player->comBtnDown |= PAD_BUTTON_A;
            } else {
                MgPlayerComStkOn(lbl_1_bss_4.player[player->playerNo]);
                player->comBtn |= PAD_BUTTON_A;
                player->comJumpTime++;
                player->comJumpMode++;
            }
            break;
        case 1:
            if (player->unk72 >= 0 && lbl_1_bss_4.player[player->playerNo]->mode != MGPLAYER_MODE_JUMP) {
                MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                player->comJumpTime = 0;
                player->comJumpMode = 0;
                result = 1;
            } else if (player->unk72 == -1) {
                MgPlayerVecChase(lbl_1_bss_4.player[player->playerNo], &player->comJumpPos, player->comJumpSpeed, player->comJumpRadius);
                player->comBtn |= PAD_BUTTON_A;
                player->comJumpTime++;
            }
            break;
    }
    return result;
}

s16 fn_1_12B28(M609_PLAYER *player)
{
    s16 i;
    s16 result = 0;
    s16 count = 0;
    s16 order;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].comF != 0 && i != player->playerNo && lbl_1_bss_24C[i].unk6D == 0 && player->blockNo == lbl_1_bss_24C[i].blockNo && player->comOrder > lbl_1_bss_24C[i].comOrder) {
            if (lbl_1_bss_24C[i].unk70 != 0 && player->comDif == lbl_1_bss_24C[i].comDif) {
                order = player->comOrder;
                player->comOrder = lbl_1_bss_24C[i].comOrder;
                lbl_1_bss_24C[i].comOrder = order;
            } else {
                count++;
            }
        }
    }
    if (count <= 0) {
        result = 1;
    } else if ((int)frandmod(100) == 0) {
        result = 1;
    }
    return result;
}

void fn_1_12CDC(M609_PLAYER *player)
{
    s16 i;
    s16 no;
    s16 next[8];

    no = lbl_1_bss_8BC[player->blockNo].unk08;
    player->comNext[0] = lbl_1_data_3F8[no + 1];
    player->comNext[1] = -1;
    player->comNext[2] = -1;
    player->comNext[3] = -1;
    switch (lbl_1_data_3F8[no]) {
        case 46:
            player->comNext[0] = 47;
            break;
        case 47:
            if (player->pos.x < 0.0f) {
                player->comNext[0] = 52;
                player->comNext[1] = 51;
            } else {
                player->comNext[0] = 51;
                player->comNext[1] = 52;
            }
            break;
        case 51:
        case 52:
            player->comNext[0] = 56;
            break;
        case 56:
            player->comNext[0] = 64;
            player->comNext[1] = 61;
            player->comNext[2] = 65;
            player->comNext[3] = 60;
            break;
        case 49:
            player->comNext[0] = 72;
            player->comNext[1] = 69;
            player->comNext[2] = 73;
            player->comNext[3] = 68;
            break;
        case 60:
        case 61:
        case 64:
        case 65:
            player->comNext[0] = 48;
            break;
        case 68:
        case 69:
        case 72:
        case 73:
            player->comNext[0] = 53;
            break;
        case 79:
            if (player->pos.x < 0.0f) {
                player->comNext[0] = 63;
                player->comNext[1] = 66;
                player->comNext[2] = 67;
                player->comNext[3] = 62;
            } else {
                player->comNext[0] = 74;
                player->comNext[1] = 71;
                player->comNext[2] = 75;
                player->comNext[3] = 70;
            }
            next[0] = 66;
            next[1] = 63;
            next[2] = 67;
            next[3] = 62;
            next[4] = 71;
            next[5] = 74;
            next[6] = 75;
            next[7] = 70;
            break;
        case 62:
        case 63:
        case 66:
        case 67:
        case 70:
        case 71:
        case 74:
        case 75:
            player->comNext[0] = 57;
            break;
        case 50:
            player->comNext[0] = -1;
            player->comNext[1] = -1;
            break;
    }
    if (lbl_1_bss_30.unk18E != 0) {
        if (lbl_1_data_3F8[no] != 79) {
            for (i = 0; i < 4; i++) {
                if (player->comNext[i] == lbl_1_bss_30.unk190) {
                    player->comNext[0] = 50;
                    player->comNext[1] = -1;
                    player->comNext[2] = -1;
                    player->comNext[3] = -1;
                    return;
                }
            }
        } else {
            for (i = 0; i < 8; i++) {
                if (lbl_1_bss_30.unk190 == next[i]) {
                    player->comNext[0] = 50;
                    player->comNext[1] = -1;
                    player->comNext[2] = -1;
                    player->comNext[3] = -1;
                    break;
                }
            }
        }
    }
}

void fn_1_12FFC(M609_PLAYER *player)
{
    HuVecF pos;
    HuVecF ofs;
    HuVecF range;
    HuVecF vel;
    s16 i;
    s16 mode;
    s16 dir;
    s16 time;

    time = 36;
    pos = lbl_1_bss_8BC[player->comNextNo].pos;
    ofs = lbl_1_bss_8BC[player->comNextNo].unk60;
    range = lbl_1_bss_8BC[player->comNextNo].unk54;
    vel = lbl_1_bss_8BC[player->comNextNo].unk48;
    mode = lbl_1_bss_8BC[player->comNextNo].unk02;
    dir = lbl_1_bss_8BC[player->comNextNo].unk04;
    for (i = 0; i < time; i++) {
        pos.z += lbl_1_bss_30.unk170;
        if (pos.z >= 100.0f) {
            mode = 2;
        }
        if (range.x) {
            if (mode >= 2 && vel.x < 0.5f && vel.x > -0.5f) {
                vel.y = 0.0f;
                vel.x = 0.0f;
            }
            vel.x += vel.y;
            pos.x += vel.x;
            switch (dir) {
                case 0:
                    if (pos.x < ofs.x) {
                        vel.y *= -1.0f;
                        dir++;
                    }
                    break;
                case 1:
                    if (pos.x > ofs.x) {
                        vel.y *= -1.0f;
                        dir = 0;
                    }
                    break;
            }
        } else if (range.z) {
            if (mode >= 2) {
                vel.y = 0.0f;
                vel.z = 0.0f;
            }
            vel.z += vel.y;
            ofs.y += vel.z;
            pos.z += vel.z;
            switch (dir) {
                case 0:
                    if (ofs.y < 0.0f) {
                        vel.y *= -1.0f;
                        dir++;
                    }
                    break;
                case 1:
                    if (ofs.y > 0.0f) {
                        vel.y *= -1.0f;
                        dir = 0;
                    }
                    break;
            }
        }
    }
    player->comNextPos = pos;
    ofs.x = pos.x - player->pos.x;
    ofs.z = pos.z - player->pos.z;
    player->comNextDist = sqrt(ofs.x * ofs.x + ofs.z * ofs.z);
}

s16 fn_1_1351C(M609_PLAYER *player)
{
    s16 i;
    s16 result = 0;
    HuVecF dir;
    float dist;
    float radius = lbl_1_bss_30.unk17C + lbl_1_bss_30.unk17C;

    for (i = 0; i < 4; i++) {
        if (player->playerNo != lbl_1_bss_24C[i].playerNo && lbl_1_bss_24C[i].unk6D == 0) {
            dir.x = player->comGoal.x - lbl_1_bss_24C[i].pos.x;
            dir.z = player->comGoal.z - lbl_1_bss_24C[i].pos.z;
            dist = sqrt(dir.x * dir.x + dir.z * dir.z);
            if (dist < radius) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

s16 fn_1_137B0(M609_PLAYER *player)
{
    s16 i;
    s16 no;
    s16 result = 0;
    HuVecF dir;
    float dist;
    float radius = lbl_1_bss_30.unk17C + lbl_1_bss_30.unk180;

    for (i = 0; i < 6; i++) {
        if (lbl_1_bss_8BC[player->comNextNo].unk18[i] != -1) {
            no = lbl_1_bss_8BC[player->comNextNo].unk18[i];
            dir.x = player->comGoal.x - (player->comNextPos.x + lbl_1_bss_8BC[no].unk48.x);
            dir.y = player->comGoal.y - (lbl_1_bss_30.unk168 + (player->comNextPos.y + lbl_1_bss_8BC[no].unk48.y));
            dir.z = player->comGoal.z - (player->comNextPos.z + lbl_1_bss_8BC[no].unk48.z);
            dist = sqrt((dir.x * dir.x) + (dir.y * dir.y) + (dir.z * dir.z));
            if (dist < radius) {
                result = 1;
                break;
            }
        }
    }
    return result;
}

s16 fn_1_13AA8(M609_PLAYER *player, s16 no)
{
    s16 i;
    s16 result = 0;

    for (i = 0; i < 4; i++) {
        if (player->playerNo != lbl_1_bss_24C[i].playerNo && lbl_1_bss_24C[i].unk6D == 0 && player->comNextNo == lbl_1_bss_24C[i].blockNo && no == lbl_1_bss_24C[i].comPointNo) {
            result = 1;
            break;
        }
    }
    return result;
}

s16 fn_1_13B88(M609_PLAYER *player, s16 no, s16 type)
{
    s16 result = 0;
    HuVecF dir;

    switch (player->blockNo) {
        case 51:
            if (player->comGoal.x < 0.0f) {
                result = 1;
            }
            break;
        case 52:
            if (player->comGoal.x > 0.0f) {
                result = 1;
            }
            break;
        case 79:
            if (player->pos.x < 0.0f) {
                if (player->comNextNo == 70 || player->comNextNo == 74 || player->comNextNo == 71 || player->comNextNo == 75) {
                    result = 1;
                }
            } else if (player->comNextNo == 62 || player->comNextNo == 66 || player->comNextNo == 63 || player->comNextNo == 67) {
                result = 1;
            }
            break;
        case 57:
            if (no == 1 || no == 2) {
                result = 1;
            }
            break;
        case 58:
            dir.x = lbl_1_bss_8BC[player->blockNo].pos.x - player->pos.x;
            if (dir.x < 0.0f && (no == 2 || no == 3)) {
                result = 1;
            }
            if (dir.x > 0.0f && (no == 0 || no == 1)) {
                result = 1;
            }
            break;
    }
    return result;
}

s16 fn_1_13D58(M609_PLAYER *player, s16 moveF)
{
    HuVecF dir;
    float ofs = 0.0f;
    s32 smartF;
    s16 result = 0;
    s16 okF = 1;
    float dist;
    s32 no;
    s16 i;
    s16 j;
    s16 type;

    if (fn_1_12B28(player)) {
        if (player->comWait-- <= 0) {
            fn_1_12CDC(player);
            for (i = 0; i < 4; i++) {
                if (player->comNext[i] != -1) {
                    player->comNextNo = player->comNext[i];
                    fn_1_12FFC(player);
                    for (j = 0; j < 30; j++) {
                        type = lbl_1_bss_8BC[player->comNextNo].unk0C;
                        no = frandmod(lbl_1_bss_6E50[type]);
                        player->comGoal.x = player->comNextPos.x + lbl_1_bss_6E28[type][no].x;
                        player->comGoal.y = 50.0f;
                        player->comGoal.z = player->comNextPos.z + lbl_1_bss_6E28[type][no].z;
                        dir.x = player->comGoal.x - player->pos.x;
                        dir.z = player->comGoal.z - player->pos.z;
                        dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                        if (lbl_1_bss_8BC[player->blockNo].pos.z >= 95.0f) {
                            ofs = 100.0f;
                        }
                        if (player->unk70 == 0) {
                            player->comReach = 430.0f;
                        } else {
                            player->comReach = 120.0f;
                        }
                        switch (player->comNextNo) {
                            case 46:
                            case 47:
                            case 48:
                            case 49:
                            case 50:
                            case 51:
                            case 52:
                            case 53:
                            case 54:
                            case 55:
                            case 76:
                            case 77:
                            case 78:
                            case 79:
                                if (no % 2 != 0) {
                                    okF = 0;
                                }
                                break;
                            case 59:
                                if (lbl_1_bss_8BC[player->blockNo].pos.x > player->pos.x && (no == 0 || no == 1)) {
                                    okF = 0;
                                } else if (lbl_1_bss_8BC[player->blockNo].pos.x < player->pos.x && (no == 2 || no == 3)) {
                                    okF = 0;
                                }
                                break;
                        }
                        if (player->comGoal.z > -800.0f && dist < player->comReach + ofs && okF != 0) {
                            if (!fn_1_137B0(player)) {
                                if (!fn_1_13AA8(player, no) && !fn_1_13B88(player, no, type)) {
                                    player->comJumpPos = player->comGoal;
                                    player->comPointNo = no;
                                    player->comPointType = type;
                                    player->comWaitMax += player->comWaitAdd;
                                    player->comWait = player->comWaitMax;
                                    j = i = 99;
                                    result = 3;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (player->comMoveTimer-- <= 0 && result == 0 && moveF != 0) {
        type = lbl_1_bss_8BC[player->blockNo].unk0C;
        player->comMoveNo = 0;
        smartF = frandmod(100);
        if (player->comRate <= smartF) {
            smartF = 1;
        } else {
            smartF = 0;
        }
        i = 0;
        j = 1;
        while (i < 30) {
            no = frandmod(lbl_1_bss_6E50[type]);
            player->comMoveNo = player->blockNo;
            if (smartF != 0) {
                switch (player->comNextNo) {
                    case 46:
                    case 47:
                    case 48:
                    case 49:
                    case 50:
                    case 51:
                    case 52:
                    case 53:
                    case 54:
                    case 55:
                    case 76:
                    case 77:
                    case 78:
                    case 79:
                        if (no % 2 == 0) {
                            j = 0;
                        }
                        break;
                }
                switch (player->blockNo) {
                    case 47:
                        if ((player->pos.x > 0.0f && no >= 4) || player->pos.x < 0.0f && no <= 3) {
                            j = 0;
                        }
                        break;
                    case 60:
                    case 64:
                    case 65:
                        player->comMoveNo = 61;
                        break;
                    case 68:
                    case 69:
                    case 73:
                        player->comMoveNo = 72;
                        break;
                    case 70:
                    case 74:
                    case 75:
                        player->comMoveNo = 71;
                        break;
                    case 62:
                    case 63:
                    case 67:
                        player->comMoveNo = 66;
                        break;
                    case 48:
                        if (no == 0 || no == 1 || no == 6 || no == 7) {
                            j = 0;
                        }
                        break;
                    case 49:
                        if (1.25f * player->pos.x + player->pos.z > lbl_1_bss_8BC[player->blockNo].pos.z && no != 0 && no != 1) {
                            j = 0;
                        } else if (1.25f * player->pos.x + player->pos.z < lbl_1_bss_8BC[player->blockNo].pos.z && no != 6 && no != 7) {
                            j = 0;
                        }
                        break;
                    case 77:
                        if (no != 2 && no != 3) {
                            j = 0;
                        }
                        break;
                    case 79:
                        if (player->comPointNo == 0 || player->comPointNo == 2 || player->comPointNo == 4) {
                            if (player->comPointNo == 0 && no == 5) {
                                j = 0;
                            }
                            if (player->comPointNo == 4 && no == 1) {
                                j = 0;
                            }
                            if (no == 3) {
                                j = 0;
                            }
                            if (player->comPointNo == 0) {
                                no = 1;
                            }
                            if (player->comPointNo == 4) {
                                no = 5;
                            }
                        } else {
                            j = 0;
                        }
                        break;
                    case 57:
                    case 59:
                        j = 0;
                        break;
                    case 58:
                        if (lbl_1_bss_8BC[player->blockNo].pos.x > player->pos.x && (no == 0 || no == 1)) {
                            j = 0;
                        } else if (lbl_1_bss_8BC[player->blockNo].pos.x < player->pos.x && (no == 2 || no == 3)) {
                            j = 0;
                        }
                        break;
                }
            }
            if (j != 0) {
                player->comPointType = type;
                player->comPointNo = no;
                player->comMoveTimer = frandmod(1);
                result = 2;
                break;
            }
            i++;
        }
    }
    return result;
}

void fn_1_14B64(M609_PLAYER *player)
{
    s16 count = 0;
    s16 done = 0;

    if (lbl_1_bss_30.unk18E != 0) {
        player->comWaitAdd = 0;
        if ((int)frandmod(3) == 0) {
            if (--player->comWaitMax < 0) {
                player->comWaitMax = 0;
            }
        }
    }
    switch (player->comMode) {
        case 0:
            done = fn_1_13D58(player, 1);
            if (done != 0) {
                player->comTimer = 0;
                player->comMode = done;
            }
            break;
        case 1:
            if (player->comTimer++ >= 5) {
                player->comMode = 0;
            }
            break;
        case 2:
            player->comPos.x = lbl_1_bss_8BC[player->comMoveNo].pos.x + lbl_1_bss_6E28[player->comPointType][player->comPointNo].x;
            player->comPos.z = lbl_1_bss_8BC[player->comMoveNo].pos.z + lbl_1_bss_6E28[player->comPointType][player->comPointNo].z;
            done = fn_1_126F0(player, 1);
            if (done != 0) {
                player->comMode = 0;
            } else {
                done = fn_1_13D58(player, 0);
                if (done == 3) {
                    MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                    player->comMoveMode = 0;
                    player->comTimer = 0;
                    player->comMode = done;
                } else if (player->unk76 > 60) {
                    MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                    player->comMoveMode = 0;
                    player->comTimer = 0;
                    player->comMode = 0;
                }
            }
            break;
        case 3:
            switch (player->comJumpStat) {
                case 0:
                    done = fn_1_12830(player);
                    if (done != 0) {
                        player->comJumpStat++;
                    }
                    break;
                case 1:
                    if (player->comTimer++ >= 10) {
                        player->comJumpStat++;
                    }
                    break;
                case 2:
                    switch (player->blockNo) {
                        case 60:
                        case 61:
                        case 62:
                        case 63:
                        case 64:
                        case 65:
                        case 66:
                        case 67:
                        case 68:
                        case 69:
                        case 70:
                        case 71:
                        case 72:
                        case 73:
                        case 74:
                        case 75:
                            player->comMode = 1;
                            player->comJumpStat = 0;
                            break;
                        default:
                            player->comMode = 1;
                            player->comJumpStat = 0;
                            break;
                    }
                    break;
            }
            break;
    }
}

s16 fn_1_1507C(M609_PLAYER *player)
{
    s16 result = 0;
    s16 done = 0;

    switch (player->comWaitMode) {
        case 0:
            player->comWaitOfs.x = 0.0f;
            player->comWaitOfs.z = 50.0f - lbl_1_bss_8BC[player->blockNo].unk84.z;
            player->comWaitTimer = 0;
            player->comMoveNo = player->blockNo;
            switch (player->blockNo) {
                case 47:
                    if (player->pos.x < 0.0f) {
                        player->comWaitOfs.x = -150.0f;
                    } else {
                        player->comWaitOfs.x = 150.0f;
                    }
                    break;
                case 56:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 61:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 72:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 60:
                case 64:
                case 65:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    player->comMoveNo = 61;
                    break;
                case 68:
                case 69:
                case 73:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    player->comMoveNo = 72;
                    break;
                case 71:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 63:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 70:
                case 74:
                case 75:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    player->comMoveNo = 71;
                    break;
                case 62:
                case 66:
                case 67:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    player->comMoveNo = 63;
                    break;
                case 76:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 78:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = -150.0f;
                    break;
                case 49:
                    player->comWaitOfs.z = 50.0f - lbl_1_bss_8BC[player->blockNo].unk84.z;
                    if (-1.25f * player->pos.x + player->pos.z > lbl_1_bss_8BC[player->blockNo].pos.z) {
                        player->comWaitOfs.x = 50.0f - lbl_1_bss_8BC[player->blockNo].unk84.x;
                    } else {
                        player->comWaitOfs.x = lbl_1_bss_8BC[player->blockNo].unk84.x - 50.0f;
                    }
                    player->comWaitTimer = 1;
                    break;
                case 77:
                    player->comWaitOfs.x = player->pos.x - lbl_1_bss_8BC[player->blockNo].pos.x;
                    player->comWaitOfs.z = player->pos.z - lbl_1_bss_8BC[player->blockNo].pos.z;
                    break;
                case 79:
                    if (player->pos.z <= lbl_1_bss_8BC[player->blockNo].pos.z - 50.0f) {
                        player->comWaitOfs.x = player->pos.x - lbl_1_bss_8BC[player->blockNo].pos.x;
                        player->comWaitOfs.z = player->pos.z - lbl_1_bss_8BC[player->blockNo].pos.z;
                    } else {
                        if (player->pos.x < 0.0f) {
                            player->comWaitOfs.x = -200.0f;
                        } else {
                            player->comWaitOfs.x = 200.0f;
                        }
                        player->comWaitOfs.z = player->pos.z - lbl_1_bss_8BC[player->blockNo].pos.z;
                        player->comWaitTimer = 1;
                    }
                    break;
                case 57:
                    player->comWaitOfs.x = 100.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 58:
                    if (player->pos.x < lbl_1_bss_8BC[player->blockNo].pos.x) {
                        player->comWaitOfs.x = -200.0f;
                    } else {
                        player->comWaitOfs.x = 200.0f;
                    }
                    player->comWaitOfs.z = 0.0f;
                    break;
                case 59:
                    player->comWaitOfs.x = 0.0f;
                    player->comWaitOfs.z = 0.0f;
                    break;
            }
            player->comWaitMode++;
        case 1:
            player->comPos.x = player->comWaitOfs.x + lbl_1_bss_8BC[player->comMoveNo].pos.x;
            player->comPos.z = player->comWaitOfs.z + lbl_1_bss_8BC[player->comMoveNo].pos.z;
            switch (player->blockNo) {
                case 60:
                case 61:
                case 62:
                case 63:
                case 64:
                case 65:
                case 66:
                case 67:
                case 68:
                case 69:
                case 70:
                case 71:
                case 72:
                case 73:
                case 74:
                case 75:
                    break;
                default:
                    if (player->comPos.z > player->pos.z) {
                        player->comPos.z = player->pos.z;
                    }
                    break;
            }
            done = fn_1_126F0(player, 1);
            if (done != 0) {
                if (player->comWaitTimer == 0) {
                    player->comWaitMode = 0;
                    result = 1;
                } else {
                    player->comWaitMode++;
                }
            }
            break;
        case 2:
            switch (player->blockNo) {
                case 49:
                    player->comWaitOfs.x = player->pos.x - lbl_1_bss_8BC[player->blockNo].pos.x;
                    player->comWaitOfs.z = 50.0f - lbl_1_bss_8BC[player->blockNo].unk84.z;
                    break;
                case 79:
                    player->comWaitOfs.x = player->pos.x - lbl_1_bss_8BC[player->blockNo].pos.x;
                    player->comWaitOfs.z = -100.0f;
                    break;
            }
            player->comWaitMode++;
        case 3:
            player->comPos.x = player->comWaitOfs.x + lbl_1_bss_8BC[player->blockNo].pos.x;
            player->comPos.z = player->comWaitOfs.z + lbl_1_bss_8BC[player->blockNo].pos.z;
            switch (player->blockNo) {
                case 60:
                case 61:
                case 62:
                case 63:
                case 64:
                case 65:
                case 66:
                case 67:
                case 68:
                case 69:
                case 70:
                case 71:
                case 72:
                case 73:
                case 74:
                case 75:
                    break;
                default:
                    if (player->comPos.z > player->pos.z) {
                        player->comPos.z = player->pos.z;
                    }
                    break;
            }
            done = fn_1_126F0(player, 1);
            if (done != 0) {
                player->comWaitMode = 0;
                result = 1;
            }
            break;
    }
    return result;
}

void fn_1_159D4(M609_PLAYER *player)
{
    player->comWaitPos.x = 0.0f;
    player->comWaitPos.z = 0.0f;
    if (player->comNextNo != 50) {
        switch (player->blockNo) {
            case 51:
                player->comWaitPos.x = 200.0f;
                break;
            case 52:
                player->comWaitPos.x = -200.0f;
                break;
            case 60:
            case 61:
            case 64:
            case 65:
                player->comWaitPos.x = player->pos.x;
                if (player->comWaitPos.x > 200.0f) {
                    player->comWaitPos.x = 200.0f;
                } else if (player->comWaitPos.x < -200.0f) {
                    player->comWaitPos.x = -200.0f;
                }
                player->comWaitPos.z = 150.0f;
                break;
            case 78:
                if (player->pos.x < 125.0f) {
                    player->comWaitPos.x = -200.0f;
                    player->comWaitPos.z = 50.0f;
                } else {
                    player->comWaitPos.x = 200.0f;
                    player->comWaitPos.z = 0.0f;
                }
                break;
            case 49:
                if (player->pos.x < 0.0f) {
                    player->comWaitPos.x = -200.0f;
                } else {
                    player->comWaitPos.x = 200.0f;
                }
                break;
            case 77:
                player->comWaitPos.z = 100.0f;
                break;
            case 57:
                if (player->pos.x < 0.0f) {
                    player->comWaitPos.x = -200.0f;
                } else {
                    player->comWaitPos.x = 200.0f;
                }
                break;
        }
    } else {
        player->comWaitPos.x = player->pos.x;
        if (player->comWaitPos.x > 380.0f) {
            player->comWaitPos.x = 380.0f;
        } else if (player->comWaitPos.x < -380.0f) {
            player->comWaitPos.x = -380.0f;
        }
        player->comWaitPos.z = 150.0f;
    }
}

void fn_1_15C24(M609_PLAYER *player)
{
    s16 done = 0;
    HuVecF dir;
    float dist;

    switch (player->unk7A) {
        case 0:
            done = fn_1_1507C(player);
            if (done != 0) {
                player->unk7A++;
            } else {
                fn_1_12CDC(player);
                player->comNextNo = player->comNext[0];
                fn_1_12FFC(player);
                fn_1_159D4(player);
                player->comGoal.x = player->comNextPos.x + player->comWaitPos.x;
                player->comGoal.y = 50.0f;
                player->comGoal.z = player->comNextPos.z + player->comWaitPos.z;
                dir.x = player->comGoal.x - player->pos.x;
                dir.z = player->comGoal.z - player->pos.z;
                dist = sqrt(dir.x * dir.x + dir.z * dir.z);
                player->comReach = 380.0f;
                if (player->comGoal.z > -1000.0f && dist < player->comReach) {
                    player->comWaitMode = 0;
                    player->comWaitTimer = 0;
                    MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                    player->comMoveMode = 0;
                    player->comJumpStat = 0;
                    player->comJumpPos = player->comGoal;
                    player->unk7A = 2;
                }
            }
            break;
        case 1:
            fn_1_12CDC(player);
            player->comNextNo = player->comNext[0];
            fn_1_12FFC(player);
            fn_1_159D4(player);
            player->comGoal.x = player->comNextPos.x + player->comWaitPos.x;
            player->comGoal.y = 50.0f;
            player->comGoal.z = player->comNextPos.z + player->comWaitPos.z;
            dir.x = player->comGoal.x - player->pos.x;
            dir.z = player->comGoal.z - player->pos.z;
            dist = sqrt(dir.x * dir.x + dir.z * dir.z);
            player->comReach = 400.0f;
            if (player->comGoal.z > -800.0f && dist < player->comReach) {
                player->comWaitMode = 0;
                player->comWaitTimer = 0;
                MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                player->comMoveMode = 0;
                player->comJumpStat = 0;
                player->comJumpPos = player->comGoal;
                player->unk7A++;
            } else {
                switch (player->blockNo) {
                    case 60:
                    case 61:
                    case 62:
                    case 63:
                    case 64:
                    case 65:
                    case 66:
                    case 67:
                    case 68:
                    case 69:
                    case 70:
                    case 71:
                    case 72:
                    case 73:
                    case 74:
                    case 75:
                        fn_1_1507C(player);
                        break;
                }
            }
            break;
        case 2:
            switch (player->comJumpStat) {
                case 0:
                    done = fn_1_12990(player);
                    if (done != 0) {
                        if (player->comNextNo != player->blockNo) {
                            player->comJumpStat++;
                        } else {
                            player->unk7A = 0;
                            player->comJumpStat = 0;
                        }
                    }
                    break;
                case 1:
                    player->comPos.x = player->comWaitPos.x + lbl_1_bss_8BC[player->blockNo].pos.x;
                    player->comPos.z = player->comWaitPos.z + lbl_1_bss_8BC[player->blockNo].pos.z;
                    done = fn_1_126F0(player, 1);
                    if (done != 0) {
                        player->unk7A = 0;
                        player->comJumpStat = 0;
                    }
                    break;
            }
            break;
    }
}

void fn_1_164FC(void)
{
    M609_PLAYER *player;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_24C[i].unk1B == 0) {
            player = &lbl_1_bss_24C[i];
            player->comBtn = 0;
            player->comBtnDown = 0;
            player->comStkX = 0;
            player->comStkY = 0;
            switch (player->unk7C) {
                case 0:
                    MgPlayerComStkOff(lbl_1_bss_4.player[player->playerNo]);
                    player->comMoveMode = 0;
                    player->comJumpMode = 0;
                    player->comJumpStat = 0;
                    player->unk1A = 0;
                    player->comF = 1;
                    player->unk7C++;
                case 1:
                    if (player->blockNo >= 46) {
                        fn_1_15C24(player);
                    }
                    break;
            }
        }
    }
}
