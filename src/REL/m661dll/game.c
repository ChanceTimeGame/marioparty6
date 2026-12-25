#define _MATH_H
#include "REL/m661dll/m661.h"

#define M_PI 3.141592653589793

double cos(double x);
double sin(double x);
double atan2(double y, double x);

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
s16 lbl_1_bss_31C8;

s32 fn_1_57A4(void)
{
    s16 i;
    s16 result;

    result = 0;
    if (lbl_1_bss_31C8 == 0) {
        fn_1_3038(lbl_1_bss_196C.timer);
        for (i = 0; i < 2; i++) {
            lbl_1_bss_1C04[i].unk1B = 0;
            MgScoreBoxTPLvlSet(lbl_1_bss_0[i].id, 0.8f);
            MgScoreDispOn(lbl_1_bss_0[i].score);
        }
        lbl_1_bss_2FEC.dist = 25300.0f;
        lbl_1_bss_31C8 = 1;
    }
    if (lbl_1_bss_31C8 != 0) {
        lbl_1_bss_196C.playFrame++;
    }
    fn_1_58DC();
    fn_1_2B58();
    fn_1_695C();
    fn_1_24E8();
    result = fn_1_5954();
    return result;
}

void fn_1_58DC(void)
{
    HuVecF pos[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };

    fn_1_71C();
    fn_1_20D74();
    fn_1_59F0();
    fn_1_5A7C();
    fn_1_67DC();
    fn_1_400C(&pos[0]);
    fn_1_400C(&pos[1]);
}

s16 fn_1_5954(void)
{
    s16 result;

    result = 0;
    if (fn_1_3064(lbl_1_bss_196C.timer)) {
        result = 1;
    }
    if (lbl_1_bss_1C04[0].score + lbl_1_bss_1C04[1].score >= 64) {
        fn_1_308C(lbl_1_bss_196C.timer);
        result = 1;
    }
    if (result != 0) {
        lbl_1_bss_196C.unk7C = 1;
    }
    return result;
}

void fn_1_59F0(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        fn_1_4918(&lbl_1_bss_1C04[i], 6);
        MgScoreValueSet(lbl_1_bss_0[i].score, lbl_1_bss_1C04[i].score);
    }
}

#define M661_ABS(x) (((x) > 0.0f) ? (x) : (-1.0f * (x)))

/* The creatures' moves: away from a player who is near, or about by themselves. */
void fn_1_5A7C(void)
{
    M661_OBJ *obj;
    M661_MODEL *model;
    s16 j;
    s16 num;
    s16 no;
    s16 i;
    float angle0;
    float angle1;
    float angle;
    float rate;
    float lvl;
    float start0;
    float start1;

    for (no = 35, i = 0; no < 113; no++, i++) {
        model = &lbl_1_bss_1E3C[no];
        obj = &lbl_1_bss_10[i];
        if (obj->dispF != 0) {
            switch (obj->mode) {
                case 0:
                    if (lbl_1_bss_196C.unk7C == 0) {
                        for (j = 0, num = 0; j < 2; j++) {
                            if (obj->nearF[j] == 1) {
                                num++;
                            }
                        }
                        if (num != 0) {
                            obj->timer = 30;
                            obj->walkSpeed = 0.0f;
                            if (obj->nearFPrev[0] == -1 && obj->nearFPrev[1] == -1) {
                                obj->speed = 10.0f + fn_1_3D04(30.0f) / 10.0f;
                                obj->motNo = 1;
                            }
                            if (obj->wallF != 0 && obj->pushF[0] != 0 && obj->pushF[1] != 0) {
                                obj->speed = 5.0f;
                                obj->stopF = 1;
                            } else {
                                if (obj->stopF != 0) {
                                    obj->speed = 10.0f + fn_1_3D04(30.0f) / 10.0f;
                                }
                                obj->stopF = 0;
                            }
                        }
                        if (num == 2) {
                            start0 = angle0 = 180.0 * (atan2(obj->dir[0].x, obj->dir[0].z) / M_PI);
                            start1 = angle1 = 180.0 * (atan2(obj->dir[1].x, obj->dir[1].z) / M_PI);
                            rate = 1.0f;
                            if ((angle0 > 90.0f && angle1 < -90.0f) || (angle0 < -90.0f && angle1 > 90.0f)) {
                                angle0 = (angle0 < 0.0f) ? 180.0f + angle0 : 180.0f - angle0;
                                angle1 = (angle1 < 0.0f) ? 180.0f + angle1 : 180.0f - angle1;
                                angle = M661_ABS(angle0 + angle1);
                                rate = -1.0f;
                            } else {
                                angle = M661_ABS(angle0 - angle1);
                            }
                            if (angle > 180.0f) {
                                angle = 360.0f - angle;
                                rate = -1.0f;
                            }
                            angle /= 2.0f * rate;
                            angle = (start0 < start1) ? start0 + angle : start1 + angle;
                            model->pos.x += obj->speed * sin((M_PI * angle) / 180.0);
                            model->pos.z += obj->speed * cos((M_PI * angle) / 180.0);
                            model->rot.y = angle;
                        } else if (num == 1) {
                            for (j = 0; j < 2; j++) {
                                if (obj->nearF[j] == 1) {
                                    obj->dist[j] = sqrt(obj->dist[j]);
                                    obj->dist[j] = (0.0f == obj->dist[j]) ? 1.0f : obj->dist[j];
                                    rate = obj->speed / obj->dist[j];
                                    obj->dir[j].x *= rate;
                                    obj->dir[j].z *= rate;
                                    model->pos.x += obj->dir[j].x;
                                    model->pos.z += obj->dir[j].z;
                                    model->rot.y = 180.0 * (atan2(obj->dir[j].x, obj->dir[j].z) / M_PI);
                                }
                            }
                        } else {
                            if (obj->timer-- < 0) {
                                obj->timer = frandmod(50) + 50;
                                obj->walkSpeed = (obj->timer % 2 == 0) ? fn_1_3D04(50.0f) : 0.0f;
                                obj->walkSpeed /= 10.0f;
                                obj->angle = 180.0f + fn_1_3D04(360.0f);
                            }
                            if (obj->walkSpeed > 0.0f) {
                                model->pos.x += obj->walkSpeed * sin((M_PI * obj->angle) / 180.0);
                                model->pos.z += obj->walkSpeed * cos((M_PI * obj->angle) / 180.0);
                                model->rot.y = obj->angle;
                                obj->motNo = 1;
                            } else {
                                obj->motNo = 0;
                            }
                        }
                    }
                    break;
                case 1:
                    if (obj->side == 0) {
                        fn_1_2EA4(&model->rot.y, 30.0f, obj->angleStart, -90.0f);
                        obj->angle = model->rot.y;
                        if (model->pos.x < -1000.0f) {
                            fn_1_5020(2, 5, NULL);
                            obj->mode++;
                        }
                    } else if (obj->side != 0) {
                        fn_1_2EA4(&model->rot.y, 30.0f, obj->angleStart, 90.0f);
                        obj->angle = model->rot.y;
                        if (model->pos.x > 1000.0f) {
                            fn_1_5020(2, 5, NULL);
                            obj->mode++;
                        }
                    }
                    obj->walkSpeed = 12.0f;
                    model->pos.x += obj->walkSpeed * sin((M_PI * obj->angle) / 180.0);
                    model->pos.z += obj->walkSpeed * cos((M_PI * obj->angle) / 180.0);
                    obj->motNo = 1;
                    lvl = M661_ABS(model->pos.x);
                    lvl = 0.0006f * (lvl - 775.0f);
                    lvl = 0.7f - lvl;
                    Hu3DModelAmbSet(model->mdlId, lvl, lvl, lvl);
                    break;
                case 2:
                    if (obj->timer-- < 0) {
                        obj->timer = frandmod(50) + 50;
                        obj->walkSpeed = (obj->timer % 2 == 0) ? fn_1_3D04(50.0f) : 0.0f;
                        obj->walkSpeed /= 10.0f;
                        obj->angle = 180.0f + fn_1_3D04(360.0f);
                    }
                    if (obj->walkSpeed > 0.0f) {
                        model->pos.x += obj->walkSpeed * sin((M_PI * obj->angle) / 180.0);
                        model->pos.z += obj->walkSpeed * cos((M_PI * obj->angle) / 180.0);
                        model->rot.y = obj->angle;
                        obj->motNo = 1;
                    } else {
                        obj->motNo = 0;
                    }
                    break;
            }
        }
        if (obj->motNo != obj->motNoPrev) {
            Hu3DMotionShiftSet(model->mdlId, obj->motId[obj->motNo], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
        }
        obj->motNoPrev = obj->motNo;
    }
}

void fn_1_67DC(void)
{
    M661_POINTLIGHT *light;
    s16 i;

    for (i = 0; i < 3; i++) {
        if (i != 0) {
            break;
        }
        light = &lbl_1_bss_1870[i];
        Hu3DLLightPosSetV(light->mdlId, light->lightId, &light->pos, &light->dir);
        switch (light->type) {
            case 0:
                break;
            case 1:
                Hu3DLLightPointSet(light->mdlId, light->lightId, light->dist, light->unk48, 3);
                break;
            case 2:
                Hu3DLLightSpotSet(light->mdlId, light->lightId, light->unk4C, 2);
                break;
        }
    }
}

int fn_1_68A8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
            lbl_1_bss_1C04[a->paramB].unk5E = b->paramB;
            lbl_1_bss_1C04[b->paramB].unk5E = a->paramB;
            lbl_1_bss_1C04[a->paramB].unk62++;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
    }
    return 0;
}

void fn_1_6928(MGACTOR *actor, int param)
{
    int no = actor->param;

    lbl_1_bss_1C04[no].unk5A = actor->colMesh;
}

/* Keeps the players and the creatures off the walls, the corners and each other, and counts the goals. */
void fn_1_695C(void)
{
    M661_PLAYER *player;
    M661_MODEL *model;
    M661_OBJ *obj;
    s16 j;
    s16 l;
    s16 i;
    s16 k;
    s16 hitF;
    float dist;
    float rate;
    float objDist;
    float len;
    float t;
    float cornerDist2;
    float objDist2;
    float nearDist2;
    float farDist2;
    float edge[6][4];
    HuVecF normal[2] = { { 1.0f, 0.0f, 1.0f }, { -1.0f, 0.0f, 1.0f } };
    HuVecF dir;
    HuVecF hit;
    HuVecF sgn;
    float limit;
    float dot;
    float playerDist;
    float playerDist2;
    float goalDist2;
    s16 nearF[2];

    edge[0][0] = -590.0f;
    edge[0][1] = -790.0f;
    edge[0][2] = -790.0f;
    edge[0][3] = -590.0f;
    edge[1][0] = 590.0f;
    edge[1][1] = 790.0f;
    edge[1][2] = -790.0f;
    edge[1][3] = -590.0f;
    edge[2][0] = -1160.0f;
    edge[2][1] = 860.0f;
    edge[3][0] = 1160.0f;
    edge[3][1] = 860.0f;
    cornerDist2 = 500.0f;
    cornerDist2 *= cornerDist2;
    edge[2][2] = -800.0f;
    edge[2][3] = 0.0f;
    edge[3][2] = 800.0f;
    edge[3][3] = 0.0f;
    goalDist2 = 200.0f;
    goalDist2 *= goalDist2;
    edge[4][0] = -781.0f;
    edge[4][1] = -1000.0f;
    edge[4][2] = 200.0f;
    edge[4][3] = -200.0f;
    edge[5][0] = 1000.0f;
    edge[5][1] = 781.0f;
    edge[5][2] = 200.0f;
    edge[5][3] = -200.0f;
    playerDist = 80.0f;
    playerDist2 = playerDist * playerDist;
    objDist = 60.0f;
    objDist2 = objDist * objDist;
    nearDist2 = 300.0f;
    nearDist2 *= nearDist2;
    farDist2 = 400.0f;
    farDist2 *= farDist2;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_1C04[i];
        for (j = 0, hitF = 0; j < 2; j++) {
            dir.x = edge[j][0] - edge[j][1];
            dir.z = edge[j][2] - edge[j][3];
            len = dir.x * dir.x + dir.z * dir.z;
            dot = -1.0f * (dir.x * (edge[j][0] - player->pos.x) + dir.z * (edge[j][2] - player->pos.z));
            t = (len) ? dot / len : 0.0f;
            hit.x = dir.x * t + edge[j][0];
            hit.z = dir.z * t + edge[j][2];
            dir.x = player->pos.x - hit.x;
            dir.z = player->pos.z - hit.z;
            sgn.x = (0.0f != dir.x) ? ((dir.x > 0.0f) ? 1.0f : -1.0f) : normal[j].x;
            sgn.z = (0.0f != dir.z) ? ((dir.z > 0.0f) ? 1.0f : -1.0f) : normal[j].z;
            if (sgn.x != normal[j].x || sgn.z != normal[j].z) {
                hitF = 1;
                player->pos.x = hit.x;
                player->pos.z = hit.z;
            }
        }
        for (j = 2; j < 4; j++) {
            dir.x = player->pos.x - edge[j][0];
            dir.z = player->pos.z - edge[j][1];
            dist = dir.x * dir.x + dir.z * dir.z;
            if (dist < cornerDist2) {
                hitF = 1;
                dist = sqrt(dist);
                dist = (0.0f == dist) ? 1.0f : dist;
                rate = 500.0f / dist;
                dir.x *= rate;
                dir.z *= rate;
                player->pos.x = dir.x + edge[j][0];
                player->pos.z = dir.z + edge[j][1];
            }
        }
        player->wallTimer = (hitF != 0) ? player->wallTimer + 1 : 0;
        if (player->pos.x > 750.0f) {
            player->pos.x = 750.0f;
        }
        if (player->pos.x < -750.0f) {
            player->pos.x = -750.0f;
        }
        if (player->pos.z > 750.0f) {
            player->pos.z = 750.0f;
        }
        if (player->pos.z < -750.0f) {
            player->pos.z = -750.0f;
        }
    }
    for (i = 35, k = 0; i < 113; i++, k++) {
        model = &lbl_1_bss_1E3C[i];
        obj = &lbl_1_bss_10[k];
        obj->wallF = obj->pushF[0] = obj->pushF[1] = 0;
        if (obj->dispF != 0 && obj->mode == 0) {
            for (l = 35, j = 0; l < 113; l++, j++) {
                if (i != l && lbl_1_bss_10[j].mode == 0 && lbl_1_bss_10[j].dispF != 0) {
                    dir.x = model->pos.x - lbl_1_bss_1E3C[l].pos.x;
                    dir.z = model->pos.z - lbl_1_bss_1E3C[l].pos.z;
                    dist = dir.x * dir.x + dir.z * dir.z;
                    if (dist < objDist2) {
                        hit.x = model->pos.x - dir.x / 2.0f;
                        hit.z = model->pos.z - dir.z / 2.0f;
                        dist = sqrt(dist);
                        dist = (0.0f == dist) ? 1.0f : dist;
                        rate = objDist / dist;
                        dir.x *= rate;
                        dir.z *= rate;
                        dir.x *= 0.5f;
                        dir.z *= 0.5f;
                        model->pos.x = hit.x + dir.x;
                        model->pos.z = hit.z + dir.z;
                        lbl_1_bss_1E3C[l].pos.x = hit.x - dir.x;
                        lbl_1_bss_1E3C[l].pos.z = hit.z - dir.z;
                    }
                }
            }
        }
    }
    for (i = 35, k = 0; i < 113; i++, k++) {
        model = &lbl_1_bss_1E3C[i];
        obj = &lbl_1_bss_10[k];
        obj->wallF = obj->pushF[0] = obj->pushF[1] = 0;
        if (obj->dispF != 0) {
            if (obj->mode == 0) {
                nearF[0] = nearF[1] = 0;
                if (obj->nearF[0] == 1) {
                    nearF[0] = 1;
                }
                if (obj->nearF[1] == 1) {
                    nearF[1] = 1;
                }
                obj->nearFPrev[0] = obj->nearF[0];
                obj->nearFPrev[1] = obj->nearF[1];
                obj->nearF[1] = obj->nearF[0] = -1;
                for (l = 0; l < 2; l++) {
                    player = &lbl_1_bss_1C04[l];
                    dir.x = model->pos.x - player->pos.x;
                    dir.z = model->pos.z - player->pos.z;
                    dist = dir.x * dir.x + dir.z * dir.z;
                    limit = (nearF[l] != 0) ? farDist2 : nearDist2;
                    if (dist < limit) {
                        obj->nearF[l] = 1;
                        obj->dir[l] = dir;
                        obj->dist[l] = dist;
                        obj->pushF[l] = 1;
                        if (dist < playerDist2) {
                            hit.x = model->pos.x - dir.x / 2.0f;
                            hit.z = model->pos.z - dir.z / 2.0f;
                            dist = sqrt(dist);
                            dist = (0.0f == dist) ? 1.0f : dist;
                            rate = playerDist / dist;
                            dir.x *= rate;
                            dir.z *= rate;
                            dir.x *= 0.5f;
                            dir.z *= 0.5f;
                            model->pos.x = hit.x + dir.x;
                            model->pos.z = hit.z + dir.z;
                            player->pos.x = hit.x - dir.x;
                            player->pos.z = hit.z - dir.z;
                        }
                    }
                }
                for (j = 0; j < 2; j++) {
                    dir.x = edge[j][0] - edge[j][1];
                    dir.z = edge[j][2] - edge[j][3];
                    len = dir.x * dir.x + dir.z * dir.z;
                    dot = -1.0f * (dir.x * (edge[j][0] - model->pos.x) + dir.z * (edge[j][2] - model->pos.z));
                    t = (len) ? dot / len : 0.0f;
                    hit.x = dir.x * t + edge[j][0];
                    hit.z = dir.z * t + edge[j][2];
                    dir.x = model->pos.x - hit.x;
                    dir.z = model->pos.z - hit.z;
                    sgn.x = (0.0f != dir.x) ? ((dir.x > 0.0f) ? 1.0f : -1.0f) : normal[j].x;
                    sgn.z = (0.0f != dir.z) ? ((dir.z > 0.0f) ? 1.0f : -1.0f) : normal[j].z;
                    if (sgn.x != normal[j].x || sgn.z != normal[j].z) {
                        model->pos.x = hit.x;
                        model->pos.z = hit.z;
                        obj->wallF = 1;
                    }
                }
                for (j = 2; j < 4; j++) {
                    dir.x = model->pos.x - edge[j][0];
                    dir.z = model->pos.z - edge[j][1];
                    dist = dir.x * dir.x + dir.z * dir.z;
                    if (dist < cornerDist2) {
                        dist = sqrt(dist);
                        dist = (0.0f == dist) ? 1.0f : dist;
                        rate = 500.0f / dist;
                        dir.x *= rate;
                        dir.z *= rate;
                        model->pos.x = dir.x + edge[j][0];
                        model->pos.z = dir.z + edge[j][1];
                        obj->wallF = 1;
                    }
                }
                if (obj->nearF[0] == 1 || obj->nearF[1] == 1) {
                    if (model->pos.x > 775.0f && (model->pos.z > 200.0f || model->pos.z < -200.0f)) {
                        model->pos.x = 775.0f;
                    }
                    if (model->pos.x < -775.0f && (model->pos.z > 200.0f || model->pos.z < -200.0f)) {
                        model->pos.x = -775.0f;
                    }
                } else {
                    if (model->pos.x > 775.0f) {
                        model->pos.x = 775.0f;
                        obj->wallF = 1;
                    }
                    if (model->pos.x < -775.0f) {
                        model->pos.x = -775.0f;
                        obj->wallF = 1;
                    }
                }
                if (model->pos.z > 775.0f) {
                    model->pos.z = 775.0f;
                    obj->wallF = 1;
                }
                if (model->pos.z < -775.0f) {
                    model->pos.z = -775.0f;
                    obj->wallF = 1;
                }
                if (obj->nearF[0] == 1 || obj->nearF[1] == 1) {
                    if (model->pos.x < -790.0f) {
                        lbl_1_bss_1C04[0].score++;
                        obj->mode = 1;
                        obj->angleStart = model->rot.y;
                        obj->side = 0;
                    }
                    if (model->pos.x > 790.0f) {
                        lbl_1_bss_1C04[1].score++;
                        obj->mode = 1;
                        obj->angleStart = model->rot.y;
                        obj->side = 1;
                    }
                }
            } else if (obj->mode != 0) {
                for (l = 35, j = 0; l < 113; l++, j++) {
                    if (i != l && lbl_1_bss_10[j].mode != 0 && lbl_1_bss_10[j].dispF != 0) {
                        dir.x = model->pos.x - lbl_1_bss_1E3C[l].pos.x;
                        dir.z = model->pos.z - lbl_1_bss_1E3C[l].pos.z;
                        dist = dir.x * dir.x + dir.z * dir.z;
                        if (dist < objDist2) {
                            hit.x = model->pos.x - dir.x / 2.0f;
                            hit.z = model->pos.z - dir.z / 2.0f;
                            dist = sqrt(dist);
                            dist = (0.0f == dist) ? 1.0f : dist;
                            rate = objDist / dist;
                            dir.x *= rate;
                            dir.z *= rate;
                            dir.x *= 0.5f;
                            dir.z *= 0.5f;
                            model->pos.x = hit.x + dir.x;
                            model->pos.z = hit.z + dir.z;
                            lbl_1_bss_1E3C[l].pos.x = hit.x - dir.x;
                            lbl_1_bss_1E3C[l].pos.z = hit.z - dir.z;
                        }
                    }
                }
                if (obj->mode == 1) {
                    if (model->pos.z > 200.0f) {
                        model->pos.z = 200.0f;
                    }
                    if (model->pos.z < -200.0f) {
                        model->pos.z = -200.0f;
                    }
                } else if (obj->mode == 2) {
                    if (obj->side == 0) {
                        if (model->pos.x < -1270.0f) {
                            model->pos.x = -1270.0f;
                        }
                        if (model->pos.x > -1000.0f) {
                            model->pos.x = -1000.0f;
                        }
                    } else {
                        if (model->pos.x > 1270.0f) {
                            model->pos.x = 1270.0f;
                        }
                        if (model->pos.x < 1000.0f) {
                            model->pos.x = 1000.0f;
                        }
                    }
                    if (model->pos.z > 210.0f) {
                        model->pos.z = 210.0f;
                    }
                    if (model->pos.z < -220.0f) {
                        model->pos.z = -220.0f;
                    }
                }
            }
        }
    }
    objDist = 80.0f;
    objDist2 = objDist * objDist;
    for (i = 35, k = 0; i < 113; i++, k++) {
        model = &lbl_1_bss_1E3C[i];
        obj = &lbl_1_bss_10[k];
        if (obj->dispF != 0 && obj->mode == 0) {
            for (l = 35, j = 0; l < 113; l++, j++) {
                if (i != l && lbl_1_bss_10[j].mode == 0 && lbl_1_bss_10[j].dispF != 0) {
                    dir.x = model->pos.x - lbl_1_bss_1E3C[l].pos.x;
                    dir.z = model->pos.z - lbl_1_bss_1E3C[l].pos.z;
                    dist = dir.x * dir.x + dir.z * dir.z;
                    if (dist < objDist2) {
                        if (obj->wallF != 0 || lbl_1_bss_10[j].wallF != 0) {
                            obj->wallF = lbl_1_bss_10[j].wallF = 1;
                        }
                        if (obj->pushF[0] != 0 || lbl_1_bss_10[j].pushF[0] != 0) {
                            obj->pushF[0] = lbl_1_bss_10[j].pushF[0] = 1;
                        }
                        if (obj->pushF[1] != 0 || lbl_1_bss_10[j].pushF[1] != 0) {
                            obj->pushF[1] = lbl_1_bss_10[j].pushF[1] = 1;
                        }
                    }
                }
            }
        }
    }
}
