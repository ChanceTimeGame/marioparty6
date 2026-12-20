#include "REL/m662dll/m662.h"
#include "math.h"

/* .bss */
s16 lbl_1_bss_C58;

s32 fn_1_57C8(void)
{
    s16 i;
    s16 result;

    result = 0;
    if (lbl_1_bss_C58 == 0) {
        lbl_1_bss_210.unk76 = 1;
        for (i = 36; i <= 39; i++) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
        }
        lbl_1_bss_C58 = 1;
    }
    fn_1_5884();
    fn_1_887C();
    fn_1_2670();
    result = fn_1_58B0();
    return result;
}

void fn_1_5884(void)
{
    fn_1_984();
    fn_1_AD68();
    fn_1_5A5C();
    fn_1_7DE8();
}

s16 fn_1_58B0(void)
{
    s16 result;

    result = 0;
    if (lbl_1_bss_2F4[0].unk20 == 19 && lbl_1_bss_2F4[1].unk20 == 19) {
        lbl_1_bss_210.unk16 = 1;
    }
    if (lbl_1_bss_210.unk16) {
        if (lbl_1_bss_2F4[0].unk6E < lbl_1_bss_2F4[1].unk6E) {
            lbl_1_bss_2F4[1].unk1C = 1;
            lbl_1_bss_210.unk74 = 1;
            GWMgCoinBonusSet(lbl_1_bss_2F4[1].playerNo, 10);
            MgSeqWinnerSet(lbl_1_bss_2F4[1].charNo, -1, -1, -1);
        } else {
            lbl_1_bss_2F4[0].unk1C = 1;
            lbl_1_bss_210.unk74 = 0;
            GWMgCoinBonusSet(lbl_1_bss_2F4[0].playerNo, 10);
            MgSeqWinnerSet(lbl_1_bss_2F4[0].charNo, -1, -1, -1);
        }
        result = 1;
    }
    return result;
}


void fn_1_5A5C(void)
{
    s16 done = 0;
    HuVecF posA[4] = { { -400.0f, 0.0f, -250.0f }, { -135.0f, 0.0f, -250.0f }, { 135.0f, 0.0f, -250.0f }, { 400.0f, 0.0f, -250.0f } };
    HuVecF posB[4] = { { -400.0f, 0.0f, -450.0f }, { -135.0f, 0.0f, -450.0f }, { 135.0f, 0.0f, -450.0f }, { 400.0f, 0.0f, -450.0f } };
    HuVecF posC[2] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
    HuVecF diff;
    float ofs[2] = { -120.0f, 120.0f };
    float jumpH;
    float speed;
    float target;
    float dist;
    M662_PLAYER *player;
    M662_MODEL *mdl;
    s16 i;
    s16 dir;

    jumpH = 300.0f;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        fn_1_48E8(player, 6);
        switch (player->unk20) {
            case 1:
                player->unk54 = (lbl_1_bss_2F4[i ^ 1].unk54 == 3) ? 2 : 3;
                diff.x = player->pos.x - posA[player->unk54].x;
                diff.z = player->pos.z - posA[player->unk54].z;
                player->rotYEnd = 180.0 + 180.0 * (atan2(diff.x, diff.z) / M_PI);
                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->unk20++;
                break;
            case 2:
                speed = 10.0f;
                fn_1_2DA0(&player->rot.y, speed, 0.0f, player->rotYEnd);
                speed = 80.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posC[i].x, posA[player->unk54].x);
                done += fn_1_2DA0(&player->pos.z, speed, posC[i].z, posA[player->unk54].z);
                if (done == 0) {
                    player->unk20++;
                }
                break;
            case 3:
                speed = 10.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, 180.0f);
                if (done == 0) {
                    lbl_1_bss_210.timer = fn_1_2EC0(0, 10, 0, 288.0f, 64.0f);
                    fn_1_2F34(lbl_1_bss_210.timer);
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    omVibrate(player->playerNo, 24, 7, 3);
                    player->unk20++;
                }
                break;
            case 4:
                if (player->timer++ > 30) {
                    if (fn_1_2F60(lbl_1_bss_210.timer)) {
                        if (player->unk28 != 0) {
                            player->pad.btnDown |= PAD_BUTTON_A;
                            player->pad.stkX = 0;
                        } else {
                            player->unk28++;
                        }
                    }
                    if (player->unk6C == 0 && (player->pad.btnDown & PAD_BUTTON_A)) {
                        fn_1_2F88(lbl_1_bss_210.timer);
                        player->unk20 = 7;
                        M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                        if (i == 0) {
                            lbl_1_bss_2F4[i ^ 1].unk20 = 1;
                        }
                        break;
                    } else {
                        if (player->pad.stkX > 40) {
                            dir = 1;
                        }
                        if (player->pad.stkX < -40) {
                            dir = -1;
                        }
                        if (player->unk6C != 0 && player->dir != dir) {
                            dir = 0;
                        }
                        player->dir = dir;
                        if (player->unk54 + dir == lbl_1_bss_2F4[i ^ 1].unk54) {
                            dir += dir;
                        }
                        if (player->unk54 + dir > 3) {
                            dir = 0;
                        }
                        if (player->unk54 + dir < 0) {
                            dir = 0;
                        }
                        player->unk54 += dir;
                        if (dir != 0) {
                            player->unk60 = player->pos.x;
                            player->laneMove = (dir > 0) ? dir : dir * -1;
                            if (player->laneMove >= 2) {
                                dir -= dir / 2;
                            }
                            player->rotYEnd = 90.0f * dir;
                            if (player->unk6C == 0) {
                                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                                player->rot.y = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                            }
                            player->unk20++;
                        } else {
                            if (player->unk6C != 0) {
                                player->unk6C = 0;
                                player->unk20 = 6;
                            }
                            break;
                        }
                    }
                } else {
                    break;
                }
            case 5:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                fn_1_2DA0(&player->rot.y, speed, target, player->rotYEnd);
                speed = 30.0f;
                if (player->laneMove == 2) {
                    speed = 59.0f;
                }
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, posA[player->unk54].x);
                if (done == 0) {
                    player->pos.x = posA[player->unk54].x;
                    player->unk6C = 1;
                    player->unk20 = 4;
                }
                break;
            case 6:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, target);
                if (done == 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->timer = 15;
                    player->unk20 = 4;
                }
                break;
            case 7:
                diff.x = player->pos.x - posB[player->unk54].x;
                diff.z = player->pos.z - posB[player->unk54].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist < 125.0f) {
                    CharModelStepSet(player->charNo, 1);
                    player->pos.y = 15.0f;
                }
                speed = 40.0f;
                done = fn_1_2DA0(&player->pos.z, speed, posA[player->unk54].z, posB[player->unk54].z);
                if (done == 0) {
                    player->rotYEnd = player->rot.y;
                    player->unk20++;
                }
                break;
            case 8:
                M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->unk28 = 0;
                player->unk20++;
                break;
            case 9:
                if (i == 1) {
                    lbl_1_bss_2F4[0].unk20 = 10;
                    lbl_1_bss_2F4[1].unk20 = 10;
                }
                break;
            case 10:
                if (player->unk28++ > 30) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 0;
                    player->unk20++;
                }
                break;
            case 11:
                diff.x = player->pos.x - posB[player->unk54].x;
                diff.z = player->pos.z - posB[player->unk54].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist > 125.0f) {
                    player->pos.y = 0.0f;
                }
                speed = 15.0f;
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 30.0f;
                done = 0;
                done += fn_1_2DA0(&player->pos.z, speed, posB[player->unk54].z, -600.0f);
                if (done == 0) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk64 = player->pos.y;
                    player->unk68 = player->pos.z;
                    player->rot.y = -180.0f;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    player->unk20++;
                }
                break;
            case 12:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posB[player->unk54].x, mdl->pos.x + ofs[player->unk6E]);
                done += fn_1_2DA0(&player->pos.z, speed, player->unk68, -850.0f);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = 10.0f + (player->unk64 + jumpH);
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk6E++;
                    player->unk20++;
                }
                break;
            case 13:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 12;
                    player->unk20++;
                }
                break;
            case 14:
                speed = 15.0f;
                done = fn_1_2DA0(&player->rot.y, speed, -180.0f, 0.0f);
                if (done == 0) {
                    if (player->unk28++ >= 10) {
                        M662_MOTSET(i, 0, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->unk20++;
                    }
                }
                break;
            case 15:
                if (lbl_1_bss_3F4[i].time > 10.0f) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk60 = player->pos.x;
                    player->unk64 = player->pos.y;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                        lbl_1_bss_210.unk90 = Center.y;
                    }
                    if (player->unk6E >= lbl_1_bss_210.unk88[player->unk54] - 1) {
                        player->unk20 = 17;
                    } else {
                        player->unk20++;
                    }
                }
                break;
            case 16:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, mdl->pos.x + ofs[player->unk6E % 2]);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = player->unk64 + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, player->unk64 + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 0;
                    player->unk6E++;
                    player->unk20 = 14;
                }
                break;
            case 17:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.unk80[player->unk54] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->unk60, mdl->pos.x);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->unk64 + jumpH) {
                    player->pos.y = player->unk64 + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.unk88[player->unk54] > lbl_1_bss_210.unk88[lbl_1_bss_2F4[i ^ 1].unk54]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.unk90, player->unk64 + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk20++;
                }
                break;
            case 18:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk20++;
                }
                break;
            case 19:
                break;
        }
    }
}

M662_ARC lbl_1_data_150[17] = {
    { 30.0f, { -300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 150.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 450.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 300.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
};

M662_LINE lbl_1_data_32C[10] = {
    { 30.0f, { -450.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { -150.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { 150.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { 450.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { -500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -450.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 450.0f, 0.0f, -900.0f } },
};

s16 fn_1_795C(M662_EYE *eye)
{
    M662_ARC *arc;
    M662_LINE *line;
    M662_MODEL *mdl;
    s16 done;
    s16 result;

    result = 0;
    done = 0;
    mdl = &lbl_1_bss_4B4[eye->mdlB];
    if (eye->path != -1) {
        switch (eye->type) {
            case 0:
                arc = &lbl_1_data_150[eye->path];
                mdl->pos.x = arc->center.x + arc->radius * sin(M_PI * eye->angle / 180.0);
                mdl->pos.z = arc->center.z + 100.0 * cos(M_PI * eye->angle / 180.0);
                done = fn_1_2DA0(&eye->angle, arc->speed, arc->angleStart, arc->angleEnd);
                if (done == 0) {
                    result = 1;
                }
                break;
            case 1:
                line = &lbl_1_data_32C[eye->path];
                done = fn_1_2DA0(&mdl->pos.x, line->speed, line->start.x, line->end.x);
                done += fn_1_2DA0(&mdl->pos.z, line->speed, line->start.z, line->end.z);
                if (done == 0) {
                    result = 1;
                }
                break;
        }
    } else {
        result = 1;
    }
    return result;
}

s16 fn_1_7AF8(void)
{
    s16 result;
    s16 count;
    s16 seF;
    s16 i;
    M662_EYE *eye;

    result = 0;
    count = 0;
    seF = 0;
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        switch (eye->mode) {
            case 0:
                eye->path = eye->route[lbl_1_bss_210.unk7E].path;
                eye->type = eye->route[lbl_1_bss_210.unk7E].type;
                if (eye->type == 0) {
                    eye->angle = lbl_1_data_150[eye->path].angleStart;
                }
                if (eye->path != -1) {
                    seF = 1;
                }
                eye->mode++;
            case 1:
                count += fn_1_795C(eye);
                break;
        }
    }
    if (seF) {
        fn_1_5008(1, 5, NULL);
    }
    if (count >= 4) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_D0[i].mode = 0;
        }
        if (++lbl_1_bss_210.unk7E >= 12) {
            result = 1;
        }
    }
    return result;
}

s16 fn_1_8754(void);

void fn_1_7DE8(void)
{
    s16 order[4];
    float ofsZ;
    M662_EYE *eye;
    s16 i;
    s16 j;
    s16 tmp;
    s16 done;

    done = 0;
    switch (lbl_1_bss_210.unk76) {
        case 0:
            break;
        case 1:
            done = fn_1_7AF8();
            if (done) {
                for (i = 0; i < 4; i++) {
                    eye = &lbl_1_bss_D0[i];
                    Hu3DModelAttrReset(lbl_1_bss_4B4[eye->mdlB].mdlId, HU3D_MOTATTR_LOOP);
                }
                for (i = 32; i <= 35; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_210.unk80[i] = i;
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_4B4[lbl_1_bss_210.unk80[i] + 36].pos.x < lbl_1_bss_4B4[lbl_1_bss_210.unk80[j] + 36].pos.x) {
                            tmp = lbl_1_bss_210.unk80[i];
                            lbl_1_bss_210.unk80[i] = lbl_1_bss_210.unk80[j];
                            lbl_1_bss_210.unk80[j] = tmp;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_210.unk80[i] == 0) {
                        lbl_1_bss_210.unk88[i] = 6;
                    }
                    if (lbl_1_bss_210.unk80[i] == 1) {
                        lbl_1_bss_210.unk88[i] = 5;
                    }
                    if (lbl_1_bss_210.unk80[i] == 2) {
                        lbl_1_bss_210.unk88[i] = 4;
                    }
                    if (lbl_1_bss_210.unk80[i] == 3) {
                        lbl_1_bss_210.unk88[i] = 3;
                    }
                }
                lbl_1_bss_2F4[0].unk20 = 1;
                lbl_1_bss_210.unk76++;
            }
            break;
        case 2:
            fn_1_8754();
            break;
    }
    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_4B4[order[i] + 36].pos.z > lbl_1_bss_4B4[order[j] + 36].pos.z) {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0, ofsZ = 0.0f; i < 4; i++, ofsZ -= 5.0f) {
        eye = &lbl_1_bss_D0[order[i]];
        eye->ofsZ = ofsZ;
    }
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        if (lbl_1_bss_210.unk76 == 2) {
            if (eye->timer-- < 0) {
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 0.0f);
                fn_1_5008(2, 6, &lbl_1_bss_4B4[eye->mdlB].pos);
                eye->timer = frandmod(250) + 50;
            }
        }
        Hu3DModelPosSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].pos.x, lbl_1_bss_4B4[eye->mdlB].pos.y, eye->ofsZ + lbl_1_bss_4B4[eye->mdlB].pos.z);
        Hu3DModelRotSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].rot.x, lbl_1_bss_4B4[eye->mdlB].rot.y, lbl_1_bss_4B4[eye->mdlB].rot.z);
        Hu3DModelObjPosGet(lbl_1_bss_4B4[eye->mdlB].mdlId, eye->objName, &lbl_1_bss_4B4[eye->mdlA].pos);
    }
}

s16 fn_1_8754(void)
{
    s16 result;
    s16 i;
    M662_MODEL *mdl;

    result = 1;
    for (i = 40; i <= 45; i++) {
        mdl = &lbl_1_bss_4B4[i];
        switch (mdl->unk02) {
            case 0:
                if (mdl->unk04-- < 0) {
                    Hu3DModelAttrReset(mdl->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(mdl->mdlId, 1.0f);
                    mdl->unk02++;
                }
                result = 0;
                break;
            case 1:
                if ((mdl->pos.y -= 2.0f) < -300.0f) {
                    Hu3DMotionSpeedSet(mdl->mdlId, 0.0f);
                    mdl->unk02++;
                }
                result = 0;
                break;
            case 2:
                break;
        }
    }
    return result;
}

void fn_1_887C(void)
{
    M662_PLAYER *player;
    M662_BALL *ball;
    M662_MODEL *mdl;
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
    }
    for (i = 0; i < 13; i++) {
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[i + 19].mdlId)) {
            ball = &lbl_1_bss_0[i];
            for (j = 0; j < 4; j++) {
                mdl = &lbl_1_bss_4B4[j + 36];
                if (!Hu3DMotionEndCheck(mdl->mdlId)) {
                    if ((ball->pos.x + ball->radius >= 50.0f + mdl->pos.x && ball->pos.x - ball->radius <= 50.0f + mdl->pos.x)
                        || (ball->pos.x + ball->radius >= mdl->pos.x - 50.0f && ball->pos.x - ball->radius <= mdl->pos.x - 50.0f)
                        || (ball->pos.x + ball->radius <= 50.0f + mdl->pos.x && ball->pos.x + ball->radius >= mdl->pos.x - 50.0f)
                        || (ball->pos.x - ball->radius <= 50.0f + mdl->pos.x && ball->pos.x - ball->radius >= mdl->pos.x - 50.0f)) {
                        Hu3DMotionTimeSet(lbl_1_bss_4B4[i + 19].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i + 19].mdlId, 1.0f);
                    }
                }
            }
        }
    }
}

void fn_1_8C08(void);
void fn_1_90AC(void);
void fn_1_9910(void);
void fn_1_AC88(void);

s32 fn_1_8B34(void)
{
    lbl_1_bss_2F4[0].unk54 = -1;
    lbl_1_bss_2F4[1].unk54 = -1;
    fn_1_3C4();
    fn_1_808();
    fn_1_8C08();
    fn_1_90AC();
    fn_1_9910();
    fn_1_AC88();
    return 0;
}

s16 fn_1_8B8C(void)
{
    s16 result;

    result = 0;
    result = fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}

s16 fn_1_8BCC(void)
{
    s16 result;

    result = 0;
    fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}
