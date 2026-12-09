/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#define M_PI 3.141592653589793
#include "REL/m633dll/m633.h"
#include "humath.h"

double sin(double x);
double cos(double x);
double atan2(double y, double x);

void fn_1_38C0(s32 playerNo)
{
    M633_COM *com;
    s32 target;
    MGPLAYER *player;
    s32 mode;
    float angle;
    float rotY;
    float rotY2;
    float angle2;
    float t;
    float radius;
    float diff;
    float diff2;
    HuVecF nozzle;
    HuVecF targetPos;
    HuVecF rot;
    HuVecF rot2;

    com = &lbl_1_bss_0.comWork[playerNo];
    lbl_1_bss_0.unkAD0 = 0;
    lbl_1_bss_0.unkAD2 = 0;
    if (lbl_1_bss_0.unkE0 == 0) {
        return;
    }
    if (com->timer < 0.0f) {
        if (frandmod(100) < lbl_1_data_260[GwPlayerConf[playerNo].comDif]) {
            mode = 1;
        }
        else {
            mode = 0;
        }
        com->mode = mode;
        switch (com->mode) {
            case 0:
                do {
                    target = frandmod(4);
                } while (target == playerNo || lbl_1_bss_0.unk80[target]);
                com->target = target;
                com->timer = frandmod(60) + 60;
                break;
            case 1:
                radius = 250.0f;
                t = frandmod(360);
                com->angle = t;
                com->targetPos.x = radius * cos(M_PI * t / 180.0) - radius * sin(M_PI * t / 180.0);
                com->targetPos.y = 0.0f;
                com->targetPos.z = radius * sin(M_PI * t / 180.0) + radius * cos(M_PI * t / 180.0);
                com->timer = frandmod(180) + 180;
                break;
        }
    }
    switch (com->mode) {
        case 0:
            target = com->target;
            player = lbl_1_bss_0.player[target];
            Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &nozzle);
            targetPos = player->actor->pos;
            break;
        case 1:
            targetPos = com->targetPos;
            Hu3DModelObjPosGet(lbl_1_bss_0.cannonModel, "633biribiri-nozzleNull", &nozzle);
            break;
    }
    com->timer--;
    Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot);
    angle = 180.0 * (atan2(targetPos.x, targetPos.z) / M_PI);
    rotY = rot.y;
    while (angle < 0.0f) {
        angle += 360.0f;
    }
    while (angle > 360.0f) {
        angle -= 360.0f;
    }
    while (rotY < 0.0f) {
        rotY += 360.0f;
    }
    while (rotY > 360.0f) {
        rotY -= 360.0f;
    }
    diff = angle - rotY;
    if (abs(diff) >= 15.0f) {
        lbl_1_bss_0.unkAD8 = 1;
    }
    else if (abs(diff) < 7) {
        lbl_1_bss_0.unkAD8 = 0;
    }
    if (lbl_1_bss_0.unkAD8) {
        PSVECSubtract(&targetPos, &nozzle, &targetPos);
        t = nozzle.x * targetPos.z - nozzle.z * targetPos.x;
        if (t >= 0.0f) {
            lbl_1_bss_0.unkAD0 = 0x2000;
        }
        else {
            lbl_1_bss_0.unkAD0 = 0x4000;
        }
    }
    Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot2);
    rotY2 = rot2.y;
    angle2 = 180.0 * (atan2(targetPos.z, targetPos.x) / M_PI);
    while (rotY2 < 0.0f) {
        rotY2 += 360.0f;
    }
    while (rotY2 > 360.0f) {
        rotY2 -= 360.0f;
    }
    while (angle2 < 0.0f) {
        angle2 += 360.0f;
    }
    while (angle2 > 360.0f) {
        angle2 -= 360.0f;
    }
    diff2 = angle2 - rotY2;
    if (lbl_1_bss_0.unk10C == 2) {
        if (abs(diff2) < 20.0f || com->timer < 0.0f) {
            lbl_1_bss_0.unkAD2 = PAD_BUTTON_A;
            com->timer = -1;
        }
    }
}



void fn_1_3FFC(s32 playerNo)
{
    MGPLAYER *player;
    M633_COM *com;
    HuVecF pos;

    player = lbl_1_bss_0.player[playerNo];
    com = &lbl_1_bss_0.comWork[playerNo];
    if (lbl_1_bss_0.unk108 == 0) {
        fn_1_55D0(player, com);
        if (com->mode == 2) {
            pos = player->actor->pos;
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
            com->timer = 0;
        }
        com->mode = 0;
    } else if (com->mode == 0) {
        if (frandmod(100) < lbl_1_data_270[GwPlayerConf[playerNo].comDif]) {
            com->mode = 2;
        } else {
            com->mode = 1;
        }
    }
    if (com->mode == 1 && lbl_1_bss_0.unkAD4 != 0) {
        if (frandmod(100) < lbl_1_data_280[GwPlayerConf[playerNo].comDif]) {
            com->mode = 2;
        }
    }
    switch (com->mode) {
        case 0:
        case 1:
            fn_1_55D0(player, com);
            break;
        case 2:
            switch (lbl_1_bss_0.unk108) {
                case 0:
                    fn_1_55D0(player, com);
                    break;
                case 1:
                    fn_1_45EC(player, com, NULL);
                    break;
                case 2:
                    fn_1_4A00(player, com, NULL, NULL);
                    break;
                default:
                    fn_1_51D4(player, com);
                    break;
            }
            break;
    }
}

BOOL fn_1_4260(HuVecF *start, HuVecF *end, HuVecF *pos, HuVecF *out, float *dist)
{
    HuVecF line;
    HuVecF ofs;
    HuVecF diff;
    float dot;
    float len;

    if (start->x == end->x && start->y == end->y) {
        return FALSE;
    }
    PSVECSubtract(end, start, &line);
    PSVECSubtract(pos, start, &ofs);
    dot = PSVECDotProduct(&line, &ofs);
    len = PSVECMag(&line);
    if (dot >= 0.0f && dot <= len * len) {
        PSVECNormalize(&line, &line);
        dot = PSVECDotProduct(&ofs, &line);
        out->x = start->x + dot * line.x;
        out->y = start->y + dot * line.y;
        out->z = start->z + dot * line.z;
        if (dist) {
            PSVECSubtract(out, pos, &diff);
            *dist = PSVECMag(&diff);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_43D4(M633_SHOT *shot, HuVecF *pos, HuVecF *out, float *dist)
{
    BOOL result = FALSE;
    HuVecF start;
    HuVecF end;

    start = shot->start;
    end = shot->pos;
    start.y = end.y = pos->y = 0.0f;
    return fn_1_4260(&start, &end, pos, out, dist);
}

void fn_1_4598(M633_SHOT *shot, HuVecF *out)
{
    out->x = (shot->start.x + shot->pos.x) / 2.0f;
    out->y = 0.0f;
    out->z = (shot->start.z + shot->pos.z) / 2.0f;
}

#pragma auto_inline off
void fn_1_45EC(MGPLAYER *player, M633_COM *com, M633_SHOT *shot)
{
    M633_SHOT *b;
    HuVecF pos;
    HuVecF near;
    HuVecF dir;
    float dist;

    b = (shot == NULL) ? &lbl_1_bss_0.shot[0] : shot;
    pos = player->actor->pos;
    if (b->start.x == b->pos.x && b->start.z == b->pos.z) {
        fn_1_55D0(player, com);
        return;
    }
    pos.y = 0.0f;
    if (fn_1_43D4(b, &pos, &near, &dist)) {
        if (dist < 100.0f) {
            PSVECSubtract(&pos, &near, &dir);
            PSVECNormalize(&dir, &dir);
            MgPlayerPadSet(player, 56.0f * dir.x, -56.0f * dir.z, 0, 0);
        } else {
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
        }
    } else {
        PSVECSubtract(&pos, &b->pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 300.0f) {
            PSVECNormalize(&dir, &dir);
            com->timer = 0;
            com->targetPos.x = pos.x + 100.0f * dir.x;
            com->targetPos.y = 0.0f;
            com->targetPos.z = pos.z + 100.0f * dir.z;
            fn_1_55D0(player, com);
        } else {
            com->angle = HuAtan(pos.z, pos.x);
            com->targetPos = pos;
            fn_1_55D0(player, com);
        }
    }
}

#pragma auto_inline reset

void fn_1_4A00(MGPLAYER *player, M633_COM *com, M633_SHOT *shot0, M633_SHOT *shot1)
{
    M633_SHOT *b0;
    M633_SHOT *b1;
    BOOL hit0;
    BOOL hit1;
    HuVecF mid0;
    HuVecF mid1;
    HuVecF mid;
    HuVecF near0;
    HuVecF near1;
    HuVecF dir;
    HuVecF pos;
    float dist;
    float dist0;
    float dist1;

    b0 = (shot0 == NULL) ? &lbl_1_bss_0.shot[0] : shot0;
    b1 = (shot1 == NULL) ? &lbl_1_bss_0.shot[1] : shot1;
    pos = player->actor->pos;
    pos.y = 0.0f;
    hit0 = fn_1_43D4(b0, &pos, &near0, &dist0);
    hit1 = fn_1_43D4(b1, &pos, &near1, &dist1);
    fn_1_4598(b0, &mid0);
    fn_1_4598(b1, &mid1);
    if (!hit0 && !hit1) {
        PSVECSubtract(&pos, &b0->pos, &dir);
        dist = PSVECMag(&dir);
        if (dist < 300.0f) {
            fn_1_45EC(player, com, b0);
        } else {
            PSVECSubtract(&pos, &b1->pos, &dir);
            dist = PSVECMag(&dir);
            if (dist < 300.0f) {
                fn_1_45EC(player, com, b1);
            } else {
                fn_1_55D0(player, com);
            }
        }
    } else if (hit0 != hit1) {
        if (hit0) {
            PSVECSubtract(&pos, &b1->pos, &dir);
            dist = PSVECMag(&dir);
            (dist < 300.0f) ? fn_1_45EC(player, com, b1) : fn_1_45EC(player, com, b0);
        } else {
            PSVECSubtract(&pos, &b0->pos, &dir);
            dist = PSVECMag(&dir);
            (dist < 300.0f) ? fn_1_45EC(player, com, b0) : fn_1_45EC(player, com, b1);
        }
    } else {
        if (!fn_1_4260(&near0, &near1, &pos, &mid, &dist)) {
            if (dist0 < dist1) {
                fn_1_45EC(player, com, b0);
            } else {
                fn_1_45EC(player, com, b1);
            }
        }
        mid.x = (near0.x + near1.x) / 2.0f;
        mid.y = 0.0f;
        mid.z = (near0.z + near1.z) / 2.0f;
        PSVECSubtract(&mid, &pos, &dir);
        if (PSVECMag(&dir) > 70.0f) {
            com->timer = 0;
            com->targetPos = mid;
        }
    }
}

void fn_1_51D4(MGPLAYER *player, M633_COM *com)
{
    M633_SHOT *near[2] = { NULL, NULL };
    float nearDist[2] = { 99999.0f, 99999.0f };
    HuVecF pos;
    HuVecF dir;
    HuVecF nearPos;
    M633_SHOT *shot;
    s32 i;
    BOOL hit;
    float lineDist;
    float dist;
    float d;
    s32 j;

    pos = player->actor->pos;
    pos.y = 0.0f;
    for (shot = &lbl_1_bss_0.shot[0], i = 0; i < lbl_1_bss_0.unk108; shot++, i++) {
        hit = fn_1_43D4(shot, &pos, &nearPos, &lineDist);
        PSVECSubtract(&pos, &shot->pos, &dir);
        dist = PSVECMag(&dir);
        for (j = 0; j < 2; j++) {
            if (near[j] == NULL) {
                if (hit || dist < 300.0f) {
                    near[j] = shot;
                    nearDist[j] = hit ? lineDist : dist;
                }
                break;
            }
            d = hit ? lineDist : dist;
            if (d < nearDist[j]) {
                near[j] = shot;
                nearDist[j] = d;
                break;
            }
        }
    }
    if (near[0] == NULL && near[1] == NULL) {
        fn_1_55D0(player, com);
    } else if (near[0] != NULL && near[1] != NULL) {
        fn_1_4A00(player, com, near[0], near[1]);
    } else if (near[0] != NULL) {
        fn_1_45EC(player, com, near[0]);
    } else {
        fn_1_45EC(player, com, near[1]);
    }
}

void fn_1_55D0(MGPLAYER *player, M633_COM *com)
{
    BOOL nextF;
    s32 rnd;
    HuVecF pos;
    HuVecF target;
    HuVecF stick;
    HuVecF playerPos;
    HuVecF rot;
    float angle;
    float rotY;
    float speed;
    float comAngle;
    float dist;
    float diff;
    float x;
    float z;

    nextF = FALSE;
    if (com->timer < 0) {
        com->timer++;
        if (com->timer >= 0) {
            nextF = TRUE;
        }
    } else {
        pos = player->actor->pos;
        target = com->targetPos;
        com->timer++;
        if (com->timer >= 90) {
            nextF = TRUE;
            com->angle = HuAtan(pos.z, pos.x);
            com->unk10 = -com->unk10;
        }
        pos.y = 0.0f;
        PSVECSubtract(&target, &pos, &stick);
        dist = PSVECMag(&stick);
        if (dist < 20.0f) {
            nextF = TRUE;
        }
        fn_1_5B20(player, &pos, &target, &stick);
        MgPlayerPadSet(player, 56.0f * stick.x, -56.0f * stick.z, 0, 0);
    }
    rnd = frandmod(100);
    if (GwPlayerConf[player->playerNo == 3].comDif != 0 || GwPlayerConf[player->playerNo == 2].comDif != 0) {
        playerPos = player->actor->pos;
        Hu3DModelRotGet(lbl_1_bss_0.cannonModel, &rot);
        angle = HuAtan(playerPos.x, playerPos.z);
        rotY = rot.y;
        while (angle < 0.0f) {
            angle += 360.0f;
        }
        while (angle > 360.0f) {
            angle -= 360.0f;
        }
        while (rotY < 0.0f) {
            rotY += 360.0f;
        }
        while (rotY > 360.0f) {
            rotY -= 360.0f;
        }
        diff = angle - rotY;
        if (abs((int)diff) < 30 && com->timer < 0) {
            rnd = 100;
            nextF = TRUE;
        }
    }
    if (nextF) {
        if (rnd < 10) {
            com->timer = -(frandmod(120) + 60);
        } else {
            if (frandmod(100) < 4) {
                com->unk10 = -com->unk10;
            }
            speed = frandmod(30) + 35;
            com->angle += speed * com->unk10;
            comAngle = com->angle;
            speed = 310.0f;
            x = speed * HuCos(comAngle) - speed * HuSin(comAngle);
            z = speed * HuSin(comAngle) + speed * HuCos(comAngle);
            com->targetPos.x = x;
            com->targetPos.y = 0.0f;
            com->targetPos.z = z;
            com->timer = 0;
        }
    }
}

void fn_1_5B20(MGPLAYER *player, HuVecF *pos, HuVecF *target, HuVecF *out)
{
    float startDist;
    float angle;
    float side;
    float adjust;
    float otherDist;
    float dist;
    BOOL hitF;
    MGPLAYER *self;
    MGPLAYER *other;
    s32 i;
    HuVecF otherPos;
    HuVecF diff;
    HuVecF start;

    adjust = 0.0f;
    hitF = FALSE;
    start = *pos;
    PSVECSubtract(target, pos, out);
    dist = PSVECMag(out);
    self = player;
    angle = HuAtan(out->z, out->x);
    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_0.player[i];
        if (self == other) {
            continue;
        }
        if (!lbl_1_bss_0.runner[i]) {
            continue;
        }
        if (lbl_1_bss_0.unk80[i]) {
            continue;
        }
        otherPos = other->actor->pos;
        otherPos.y = 0.0f;
        PSVECSubtract(target, &otherPos, &diff);
        otherDist = PSVECMag(&diff);
        if (dist < otherDist) {
            continue;
        }
        if (otherDist < 40.0f) {
            continue;
        }
        hitF = TRUE;
        PSVECSubtract(&start, &otherPos, &diff);
        startDist = PSVECMag(&diff);
        if (startDist < 140.0f) {
            side = (otherPos.x - target->x) * HuSin(angle) + (target->z - otherPos.z) * HuCos(angle);
            side /= 90.0f;
            if (side >= 0.0f) {
                adjust += 80.0f / (1.0f + side);
            } else {
                adjust -= 80.0f / (1.0f - side);
            }
        }
    }
    if (hitF) {
        angle += adjust;
        out->x = HuCos(angle);
        out->z = HuSin(angle);
    }
    startDist = PSVECMag(out);
    if (0.0f != startDist) {
        out->x /= startDist;
        out->y /= startDist;
        out->z /= startDist;
    }
}

