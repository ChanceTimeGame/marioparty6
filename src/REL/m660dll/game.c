#define _MATH_H
#include "REL/m660dll/m660.h"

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

M660_ROUTE lbl_1_data_100[28] = {
    { { { -485.4f, 0.0f, -1400.0f }, { -814.8f, 0.0f, 1400.0f } }, { 353.3f, 173.3f } },
    { { { -383.9f, 0.0f, -1400.0f }, { -216.3f, 0.0f, 1400.0f } }, { 3.4f, -176.6f } },
    { { { -214.6f, 0.0f, -1400.0f }, { 114.4f, 0.0f, 1400.0f } }, { 6.7f, -173.3f } },
    { { { -332.4f, 0.0f, -1400.0f }, { 1700.0f, 0.0f, 921.2f } }, { 41.2f, -138.8f } },
    { { { 187.4f, 0.0f, -1400.0f }, { 1012.0f, 0.0f, 1400.0f } }, { 16.4f, -163.6f } },
    { { { 1700.0f, 0.0f, -1100.6f }, { -1700.0f, 0.0f, -99.6f } }, { 286.4f, 106.4f } },
    { { { 1214.9f, 0.0f, -1400.0f }, { 13.7f, 0.0f, 1400.0f } }, { 336.8f, 156.8f } },
    { { { 1700.0f, 0.0f, -450.3f }, { -1700.0f, 0.0f, -850.0f } }, { 263.3f, 83.3f } },
    { { { 1700.0f, 0.0f, -499.6f }, { -1700.0f, 0.0f, 99.4f } }, { 280.0f, 100.0f } },
    { { { 1700.0f, 0.0f, 501.5f }, { -1700.0f, 0.0f, -901.7f } }, { 247.6f, 67.6f } },
    { { { 1700.0f, 0.0f, 449.7f }, { -1700.0f, 0.0f, 50.0f } }, { 263.3f, 83.3f } },
    { { { 1700.0f, 0.0f, 353.6f }, { -1700.0f, 0.0f, 1138.3f } }, { 283.0f, 103.0f } },
    { { { 1700.0f, 0.0f, 1263.3f }, { -1700.0f, 0.0f, 44.1f } }, { 250.3f, 70.3f } },
    { { { -826.4f, 0.0f, -1500.0f }, { -473.8f, 0.0f, 1500.0f } }, { 6.7f, -173.3f } },
    { { { -743.1f, 0.0f, -1500.0f }, { 1800.0f, 0.0f, 1293.0f } }, { 42.3f, -137.7f } },
    { { { 301.4f, 0.0f, -1500.0f }, { -401.7f, 0.0f, 1500.0f } }, { 346.8f, 166.8f } },
    { { { 410.1f, 0.0f, -1500.0f }, { 589.7f, 0.0f, 1500.0f } }, { 3.4f, -176.6f } },
    { { { 1800.0f, 0.0f, -238.5f }, { -1800.0f, 0.0f, -661.8f } }, { 263.3f, 83.3f } },
    { { { 1800.0f, 0.0f, 161.5f }, { -1800.0f, 0.0f, -261.8f } }, { 263.3f, 83.3f } },
    { { { 1800.0f, 0.0f, 771.7f }, { -1800.0f, 0.0f, -72.2f } }, { 256.8f, 76.8f } },
    { { { 949.8f, 0.0f, 1500.0f }, { -1800.0f, 0.0f, -1480.7f } }, { 222.7f, 42.7f } },
    { { { -338.0f, 0.0f, -1600.0f }, { 37.8f, 0.0f, 1600.0f } }, { 6.7f, -173.3f } },
    { { { 651.0f, 0.0f, -1600.0f }, { -1485.0f, 0.0f, 1600.0f } }, { 326.3f, 146.3f } },
    { { { 350.2f, 0.0f, -1600.0f }, { 349.5f, 0.0f, 1600.0f } }, { 360.0f, 180.0f } },
    { { { 1900.0f, 0.0f, -859.3f }, { -1900.0f, 0.0f, 259.1f } }, { 286.4f, 106.4f } },
    { { { 1900.0f, 0.0f, 383.8f }, { -1900.0f, 0.0f, -1184.0f } }, { 247.6f, 67.6f } },
    { { { 1900.0f, 0.0f, -34.9f }, { -1900.0f, 0.0f, 634.6f } }, { 280.0f, 100.0f } },
    { { { 1900.0f, 0.0f, 1290.3f }, { -1900.0f, 0.0f, -1390.6f } }, { 234.8f, 54.8f } },
};

/* .bss */
s16 lbl_1_bss_2680;

s32 fn_1_6F58(void)
{
    s16 result;

    result = 0;
    if (lbl_1_bss_2680 == 0) {
        lbl_1_bss_2DC[1].unk1B = lbl_1_bss_2DC[0].unk1B = 0;
        lbl_1_bss_2DC[1].unk31 = lbl_1_bss_2DC[1].unk31 = 1;
        fn_1_3014(lbl_1_bss_1F4.timer);
        lbl_1_bss_2680 = 1;
    }
    fn_1_7008();
    fn_1_2B34();
    fn_1_915C();
    fn_1_24C4();
    result = fn_1_7080();
    return result;
}

void fn_1_7008(void)
{
    HuVecF pos[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };

    fn_1_71C();
    fn_1_11F50();
    fn_1_71F0();
    fn_1_818C();
    fn_1_9050();
    fn_1_4004(&pos[0]);
    fn_1_4004(&pos[1]);
}

s16 fn_1_7080(void)
{
    s16 result;
    s16 i;

    result = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2DC[i].unk20 >= 2 && lbl_1_bss_2DC[i ^ 1].unk1C == -1) {
            lbl_1_bss_2DC[i ^ 1].unk1C = 1;
            lbl_1_bss_1F4.unk14 = 0;
            result = 2;
        }
    }
    if (fn_1_3040(lbl_1_bss_1F4.timer) && result == 0) {
        lbl_1_bss_1F4.unk14 = 1;
        result = 1;
    }
    if (result != 0) {
        if (result == 2) {
            fn_1_3068(lbl_1_bss_1F4.timer);
        }
        lbl_1_bss_2DC[0].unk1B = lbl_1_bss_2DC[1].unk1B = 1;
        lbl_1_bss_2DC[0].unk31 = lbl_1_bss_2DC[1].unk31 = 0;
        lbl_1_bss_1F4.unk12 = 1;
    }
    return result;
}

void fn_1_71F0(void)
{
    HuVecF dir;
    HuVecF pos;
    float endDist[3] = { 20.0f, 150.0f, 300.0f };
    float hitDist[3] = { 100.0f, 270.0f, 480.0f };
    float moveTime[3] = { 60.0f, 120.0f, 200.0f };
    float y[3] = { 230.0f, 230.0f, 330.0f };
    M660_PLAYER *player;
    s16 i;
    M660_BOMB *bomb;
    M660_MODEL *model;
    s16 count;
    float dist;
    float rate;
    float time;

    if (lbl_1_bss_2DC[0].unk20 == 1 && lbl_1_bss_2DC[1].unk20 == 1) {
        i = frandmod(2);
        lbl_1_bss_2DC[i].unk20 = 1;
        lbl_1_bss_2DC[i ^ 1].unk20 = 0;
    }
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2DC[i];
        fn_1_601C(player, 6);
        if (lbl_1_bss_2DC[player->no ^ 1].unk20 >= 2) {
            player->unk20 = 0;
        }
        switch (player->unk20) {
            case 0:
                break;
            case 1:
                fn_1_67D4(3, 5, NULL);
                player->unk30 = 1;
                lbl_1_bss_1F4.unk9C = player->unk70;
                MgPlayerDespawn(lbl_1_bss_1E8.player[i]);
                player->unk58 = 0;
                player->unk31 = 0;
                M660_MOTSET(i, 6, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                model = &lbl_1_bss_60C[lbl_1_bss_1F4.unk9C + 45];
                bomb = &lbl_1_bss_80[lbl_1_bss_1F4.unk9C];
                pos.x = dir.x = model->pos.x - player->pos.x;
                pos.z = dir.z = model->pos.z - player->pos.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                dist = (dist == 0.0f) ? 1.0f : dist;
                rate = endDist[bomb->type] / dist;
                dir.x = model->pos.x - (dir.x * rate);
                dir.y = y[bomb->type];
                dir.z = model->pos.z - (dir.z * rate);
                lbl_1_bss_60C[i].unk14 = dir;
                player->unk64 = player->pos;
                rate = hitDist[bomb->type] / dist;
                pos.x = model->pos.x - (pos.x * rate);
                pos.y = y[bomb->type];
                pos.z = model->pos.z - (pos.z * rate);
                fn_1_4F64(pos, bomb->type);
                fn_1_55DC(lbl_1_bss_1F4.unk9C + 45, bomb->type);
                omVibrate(player->playerNo, 24, 20, 0);
                player->unk20++;
                break;
            case 2:
                if (lbl_1_bss_1F4.unk0C >= 2) {
                    player->unk20++;
                } else {
                    model = &lbl_1_bss_60C[lbl_1_bss_1F4.unk9C + 45];
                    bomb = &lbl_1_bss_80[lbl_1_bss_1F4.unk9C];
                    time = moveTime[bomb->type];
                    time = 30.0f;
                    count = fn_1_2E80(&player->pos.x, time, player->unk64.x, lbl_1_bss_60C[i].unk14.x);
                    count += fn_1_2E80(&player->pos.y, time, player->unk64.y, lbl_1_bss_60C[i].unk14.y);
                    count += fn_1_2E80(&player->pos.z, time, player->unk64.z, lbl_1_bss_60C[i].unk14.z);
                }
                break;
            case 3:
                break;
        }
    }
}

s16 fn_1_7940(s16 type)
{
    s16 result = -1;
    HuVecF dir;
    s16 used[5];
    s16 range[3][2] = { { 0, 4 }, { 5, 7 }, { 8, 8 } };
    s16 route[3][2] = { { 13, 0 }, { 8, 13 }, { 7, 21 } };
    s32 layer[3] = { 1, 1, 1 };
    M660_BOMB *bomb;
    s16 i;
    M660_MODEL *model;
    s16 no;
    s16 j;
    s16 n;
    s16 side;
    s16 count;
    float angle;
    float y;
    float speed;

    for (i = 0; i < 5; i++) {
        used[i] = -1;
    }
    for (i = 14; i <= 17; i++) {
        Hu3DModelLayerSet(lbl_1_bss_60C[i].mdlId, layer[type]);
    }
    for (i = range[type][0], y = 0.0f, n = 0; i <= range[type][1]; i++, y += 1.0f, n++) {
        bomb = &lbl_1_bss_80[i];
        if (bomb->mode == 0) {
            count = 0;
            do {
                no = route[type][1] + frandmod(route[type][0]);
                for (j = 0; j < 5; j++) {
                    if (used[j] != -1 && (no == used[j] || no == used[j] + 1 || no == used[j] - 1)) {
                        j = 99;
                        break;
                    }
                }
                if (j != 99) {
                    used[n] = no;
                    break;
                }
            } while (count++ <= 100);
            side = frandmod(2);
            angle = lbl_1_data_100[no].angle[side];
            dir.x = lbl_1_data_100[no].pos[0].x - lbl_1_data_100[no].pos[1].x;
            dir.z = lbl_1_data_100[no].pos[0].z - lbl_1_data_100[no].pos[1].z;
            speed = sqrt((dir.x * dir.x) + (dir.z * dir.z));
            speed /= lbl_1_bss_1F4.unk7C;
            bomb->mode = 1;
            bomb->unk02 = 0;
            bomb->timer = (n == 0) ? 0 : frandmod(30);
            bomb->route = no;
            bomb->type = type;
            bomb->speed = speed + fn_1_3C54(lbl_1_bss_1F4.unk80);
            bomb->vel.x = bomb->speed * sin((M_PI * angle) / 180.0);
            bomb->vel.z = bomb->speed * cos((M_PI * angle) / 180.0);
            bomb->time = fn_1_3C54(50.0f);
            model = &lbl_1_bss_60C[i + 45];
            model->pos = lbl_1_data_100[no].pos[side];
            model->pos.y = y;
            model->rot.y = angle;
            Hu3DModelAttrReset(lbl_1_bss_60C[i + 45].mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_60C[bomb->mdlB].pos = model->pos;
            lbl_1_bss_60C[bomb->mdlB].rot = model->rot;
            Hu3DModelAttrReset(lbl_1_bss_60C[bomb->mdlB].mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_60C[bomb->mdlC].pos = model->pos;
            lbl_1_bss_60C[bomb->mdlC].rot = model->rot;
            Hu3DModelAttrReset(lbl_1_bss_60C[bomb->mdlC].mdlId, HU3D_ATTR_DISPOFF);
        }
    }
    return result;
}

s16 fn_1_8084(void)
{
    M660_MODEL *model;
    s16 i;
    M660_BOMB *bomb;
    s16 result;

    result = 0;
    for (i = 0; i < 9; i++) {
        bomb = &lbl_1_bss_80[i];
        model = &lbl_1_bss_60C[i + 45];
        if (bomb->mode != 0 && model->pos.x < 1000.0f + model->size.x && model->pos.x > -1000.0f - model->size.x
            && model->pos.z < 1000.0f + model->size.x && model->pos.z > -1000.0f - model->size.x) {
            result = 1;
        }
    }
    return result;
}

void fn_1_818C(void)
{
    HuVecF limit[3] = { { 1700.0f, 0.0f, 1400.0f }, { 1800.0f, 0.0f, 1500.0f }, { 1900.0f, 0.0f, 1600.0f } };
    /* the height and the tilt of a hazard, every ten frames */
    HuVec2f swing[6] = { { 0.0f, 1.5f }, { 13.0f, -1.7f }, { 37.0f, -3.4f }, { 50.0f, -1.7f }, { 37.0f, 1.5f }, { 13.0f, 3.2f } };
    s32 layer[5] = { 2, 3, 4, 5, 6 };
    HuVecF step;
    s16 order[5] = { 0, 1, 2, 3, 4 };
    M660_BOMB *bomb;
    s16 i;
    M660_MODEL *model;
    s16 j;
    s16 type;
    s16 no;
    s16 runF;
    s16 next;
    float rate;
    float div;

    if (lbl_1_bss_1F4.unkA0 == 0) {
        if (fn_1_8084()) {
            lbl_1_bss_1F4.unkA0 = 1;
            fn_1_67D4((s32)lbl_1_bss_1F4.unk9E, 5, NULL);
        }
    }
    for (i = 0, runF = 0; i < 9; i++) {
        bomb = &lbl_1_bss_80[i];
        model = &lbl_1_bss_60C[i + 45];
        if (bomb->mode != 0) {
            if (bomb->timer-- < 0) {
                if (lbl_1_bss_1F4.unk12 != 0 && lbl_1_bss_1F4.unk9C != i) {
                    if (Hu3DMotionTimeGet(model->mdlId) <= 0.0f) {
                        Hu3DModelAttrReset(model->mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(model->mdlId, 1.0f);
                        Hu3DMotionSpeedSet(model->mdlId, 2.0f);
                        Hu3DModelAttrReset(lbl_1_bss_60C[bomb->mdlB].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(lbl_1_bss_60C[bomb->mdlB].mdlId, 1.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_60C[bomb->mdlB].mdlId, 2.0f);
                        Hu3DModelAttrReset(lbl_1_bss_60C[bomb->mdlC].mdlId, HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(lbl_1_bss_60C[bomb->mdlC].mdlId, 1.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_60C[bomb->mdlC].mdlId, 2.0f);
                    }
                }
                if (lbl_1_bss_1F4.unk9C != i) {
                    model->pos.x += bomb->vel.x;
                    model->pos.z += bomb->vel.z;
                    lbl_1_bss_60C[bomb->mdlB].pos = model->pos;
                    lbl_1_bss_60C[bomb->mdlB].rot = model->rot;
                    lbl_1_bss_60C[bomb->mdlC].pos = model->pos;
                    div = 12.5f;
                    if (bomb->type == 1) {
                        div = 14.0f;
                    }
                    lbl_1_bss_60C[bomb->mdlC].pos.x += lbl_1_bss_60C[bomb->mdlC].pos.x / div;
                    lbl_1_bss_60C[bomb->mdlC].pos.z += lbl_1_bss_60C[bomb->mdlC].pos.z / div;
                    lbl_1_bss_60C[bomb->mdlC].rot = model->rot;
                }
                if ((lbl_1_bss_1F4.unk12 == 0 || lbl_1_bss_1F4.unk9C == i) && lbl_1_bss_1F4.unk0C <= 1) {
                    fn_1_42E0(model, bomb->type);
                }
                no = bomb->time;
                rate = no % 10;
                no = no / 10;
                next = (no + 1 >= 6) ? 0 : no + 1;
                step.y = (swing[next].x - swing[no].x) / 10.0f;
                model->pos.y = swing[no].x;
                model->pos.y += step.y * rate;
                if (bomb->type == 1) {
                    model->pos.y += 50.0f;
                } else if (bomb->type == 0) {
                    model->pos.y += 250.0f;
                }
                lbl_1_bss_60C[bomb->mdlB].pos.y = model->pos.y;
                step.y = (swing[next].y - swing[no].y) / 10.0f;
                lbl_1_bss_60C[bomb->mdlB].rot.x = swing[no].y;
                lbl_1_bss_60C[bomb->mdlB].rot.x += step.y * rate;
                if ((bomb->time += 1.0f) >= 59.0f) {
                    bomb->time = 0.0f;
                }
                if (model->pos.x > limit[bomb->type].x || model->pos.x < -limit[bomb->type].x || model->pos.z > limit[bomb->type].z
                    || model->pos.z < -limit[bomb->type].z) {
                    bomb->mode = 0;
                    Hu3DModelAttrSet(model->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_60C[bomb->mdlB].mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(lbl_1_bss_60C[bomb->mdlC].mdlId, HU3D_ATTR_DISPOFF);
                }
            }
            if (bomb->mode != 0) {
                runF = 1;
            }
        }
    }
    if (lbl_1_bss_1F4.unk12 == 0) {
        if (--lbl_1_bss_1F4.unk84 < 0 && runF == 0) {
            no = 0;
            do {
                type = frandmod(3);
                if (lbl_1_bss_1F4.unk86 >= 2) {
                    if (lbl_1_bss_1F4.unk88[lbl_1_bss_1F4.unk86 - 1] != type || lbl_1_bss_1F4.unk88[lbl_1_bss_1F4.unk86 - 2] != type) {
                        break;
                    }
                } else if (type != 2) {
                    break;
                }
            } while (no++ <= 100);
            if ((lbl_1_bss_1F4.unk7C -= 12.0f) <= 240.0f) {
                lbl_1_bss_1F4.unk7C = 240.0f;
            }
            if ((lbl_1_bss_1F4.unk80 += 1.0f) >= 5.0f) {
                lbl_1_bss_1F4.unk80 = 5.0f;
            }
            fn_1_7940(type);
            fn_1_15484(type);
            fn_1_15484(4);
            fn_1_142F8(type);
            lbl_1_bss_1F4.unk9E = type;
            lbl_1_bss_1F4.unk84 = 240;
            lbl_1_bss_1F4.unk88[lbl_1_bss_1F4.unk86] = type;
            if (++lbl_1_bss_1F4.unk86 >= 10) {
                lbl_1_bss_1F4.unk86 = 0;
            }
            lbl_1_bss_1F4.unkA0 = 0;
        }
        if (lbl_1_bss_1F4.unk84 == 220) {
            lbl_1_bss_2DC[0].unkE4 = 1;
            lbl_1_bss_2DC[1].unkE4 = 1;
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            if (lbl_1_bss_60C[order[i] + 45].pos.y < lbl_1_bss_60C[order[j] + 45].pos.y) {
                type = order[i];
                order[i] = order[j];
                order[j] = type;
            }
        }
    }
    for (i = 0, rate = 0.0f; i < 5; i++, rate += 0.1f) {
        Hu3DModelLayerSet(lbl_1_bss_60C[order[i] + 45].mdlId, layer[i]);
        lbl_1_bss_60C[order[i] + 45].pos.y += rate;
    }
    for (i = 0; i < 5; i++) {
        order[i] = i;
    }
    layer[0] = 3;
    layer[1] = 4;
    layer[2] = 5;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (lbl_1_bss_60C[order[i] + 50].pos.y < lbl_1_bss_60C[order[j] + 50].pos.y) {
                type = order[i];
                order[i] = order[j];
                order[j] = type;
            }
        }
    }
    for (i = 0, rate = 0.0f; i < 3; i++, rate += 0.1f) {
        Hu3DModelLayerSet(lbl_1_bss_60C[order[i] + 50].mdlId, layer[i]);
        lbl_1_bss_60C[order[i] + 50].pos.y += rate;
    }
}

void fn_1_9050(void)
{
    M660_POINTLIGHT *light = &lbl_1_bss_38;

    Hu3DLLightPosSetV(light->mdlId, light->id, &light->pos, &light->dir);
    Hu3DLLightPointSet(light->mdlId, light->id, light->dist, light->unk44, 3);
}

int fn_1_90A8(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    switch (b->type) {
        case 0:
            lbl_1_bss_2DC[a->paramB].unk5E = b->paramB;
            lbl_1_bss_2DC[b->paramB].unk5E = a->paramB;
            lbl_1_bss_2DC[a->paramB].unk62++;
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

void fn_1_9128(MGACTOR *actor, int param)
{
    int no = actor->param;

    lbl_1_bss_2DC[no].unk5A = actor->colMesh;
}

/* Keep the players out of the walls and on the stage. */
void fn_1_915C(void)
{
    float edge[4][4]; /* x0, x1, z0, z1 */
    HuVecF dir;
    HuVecF move;
    HuVecF hit;
    HuVecF norm;
    M660_PLAYER *player;
    M660_MODEL *model;
    s16 j;
    s16 k;
    s16 count;
    s16 i;
    s16 hitF;
    float angleWall;
    float dist;
    float angle;
    float angleMove;
    float rate;
    float len;
    float t;
    float bombDist;
    float dot;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2DC[i];
        if (player->unk31 != 0) {
            player->hitNoPrev[0] = player->hitNo[0];
            player->hitNoPrev[1] = player->hitNo[1];
            player->hitSidePrev[0] = player->hitSide[0];
            player->hitSidePrev[1] = player->hitSide[1];
            player->hitNo[1] = player->hitNo[0] = -1;
            player->hitSide[1] = player->hitSide[0] = -1;
            count = 0;
            for (k = 31; k < 45; k++) {
                model = &lbl_1_bss_60C[k];
                if (model->pos.x != 0.0f) {
                    edge[0][0] = model->pos.x + model->size.x;
                    edge[0][1] = model->pos.x - model->size.x;
                    edge[0][2] = model->pos.z + model->size.z;
                    edge[0][3] = model->pos.z + model->size.z;
                    edge[1][0] = model->pos.x + model->size.x;
                    edge[1][1] = model->pos.x - model->size.x;
                    edge[1][2] = model->pos.z - model->size.z;
                    edge[1][3] = model->pos.z - model->size.z;
                    edge[2][0] = model->pos.x + model->size.x;
                    edge[2][1] = model->pos.x + model->size.x;
                    edge[2][2] = model->pos.z + model->size.z;
                    edge[2][3] = model->pos.z - model->size.z;
                    edge[3][0] = model->pos.x - model->size.x;
                    edge[3][1] = model->pos.x - model->size.x;
                    edge[3][2] = model->pos.z + model->size.z;
                    edge[3][3] = model->pos.z - model->size.z;
                    if (49.0f + edge[0][0] > player->pos.x && edge[0][1] - 49.0f < player->pos.x && 49.0f + edge[2][2] > player->pos.z
                        && edge[2][3] - 49.0f < player->pos.z) {
                        for (j = 0, hitF = 0; j < 4; j++) {
                            if (lbl_1_bss_0[k - 31].side[j] != -1) {
                                dir.x = edge[j][0] - edge[j][1];
                                dir.z = edge[j][2] - edge[j][3];
                                len = (dir.x * dir.x) + (dir.z * dir.z);
                                dot = -1.0f * ((dir.x * (edge[j][0] - player->pos.x)) + (dir.z * (edge[j][2] - player->pos.z)));
                                t = (len) ? dot / len : 0.0f;
                                hit.x = (dir.x * t) + edge[j][0];
                                hit.z = (dir.z * t) + edge[j][2];
                                dir.x = player->pos.x - hit.x;
                                dir.y = 0.0f;
                                dir.z = player->pos.z - hit.z;
                                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                                if (dir.x == 0.0f && dir.z == 0.0f) {
                                    angle = 999.0f;
                                } else {
                                    PSVECNormalize(&dir, &norm);
                                    angle = 180.0 * (atan2(norm.x, norm.z) / M_PI);
                                    angleWall = 180.0 * (atan2(model->normal[j].x, model->normal[j].z) / M_PI);
                                    if (angleWall == 180.0f && angle < 0.0f) {
                                        angleWall = -180.0f;
                                    }
                                    angle = (angle - angleWall > 0.0f) ? angle - angleWall : -1.0f * (angle - angleWall);
                                }
                                move.x = player->unk40.x - player->pos.x;
                                move.y = 0.0f;
                                move.z = player->unk40.z - player->pos.z;
                                if (move.x == 0.0f && move.z == 0.0f) {
                                    angleMove = 999.0f;
                                } else {
                                    PSVECNormalize(&move, &norm);
                                    angleMove = 180.0 * (atan2(norm.x, norm.z) / M_PI);
                                    angleWall = 180.0 * (atan2(model->normal[j].x, model->normal[j].z) / M_PI);
                                    if (angleWall == 180.0f && angleMove < 0.0f) {
                                        angleWall = -180.0f;
                                    }
                                    angleMove = (angleMove - angleWall > 0.0f) ? angleMove - angleWall : -1.0f * (angleMove - angleWall);
                                }
                                if (dist < 50.0f && angle < 10.0f && angleMove < 90.0f) {
                                    if (count < 2) {
                                        player->hitNo[count] = k;
                                        player->hitSide[count] = j;
                                        player->hitNormal[count] = model->normal[count];
                                        count++;
                                    }
                                    rate = (dist) ? 50.0f / dist : 0.0f;
                                    if (j == 0) {
                                        dir.z = (dir.z < 0.0f) ? -1.0f * dir.z : dir.z;
                                    } else if (j == 1) {
                                        dir.z = (dir.z > 0.0f) ? -1.0f * dir.z : dir.z;
                                    } else if (j == 2) {
                                        dir.x = (dir.x < 0.0f) ? -1.0f * dir.x : dir.x;
                                    } else if (j == 3) {
                                        dir.x = (dir.x > 0.0f) ? -1.0f * dir.x : dir.x;
                                    }
                                    dir.x *= rate;
                                    dir.z *= rate;
                                    player->pos.x = hit.x + dir.x;
                                    player->pos.z = hit.z + dir.z;
                                    hitF = 1;
                                }
                                if (hitF != 0) {
                                    break;
                                }
                            }
                        }
                    }
                }
            }
            edge[0][0] = -631.0f;
            edge[0][1] = -831.0f;
            edge[0][2] = -831.0f;
            edge[0][3] = -631.0f;
            edge[1][0] = 631.0f;
            edge[1][1] = 831.0f;
            edge[1][2] = -831.0f;
            edge[1][3] = -631.0f;
            edge[2][0] = -831.0f;
            edge[2][1] = -631.0f;
            edge[2][2] = 631.0f;
            edge[2][3] = 831.0f;
            edge[3][0] = 831.0f;
            edge[3][1] = 631.0f;
            edge[3][2] = 631.0f;
            edge[3][3] = 831.0f;
            for (j = 0; j < 4; j++) {
                dir.x = edge[j][0] - edge[j][1];
                dir.z = edge[j][2] - edge[j][3];
                len = (dir.x * dir.x) + (dir.z * dir.z);
                dot = -1.0f * ((dir.x * (edge[j][0] - player->pos.x)) + (dir.z * (edge[j][2] - player->pos.z)));
                t = (len) ? dot / len : 0.0f;
                hit.x = (dir.x * t) + edge[j][0];
                hit.z = (dir.z * t) + edge[j][2];
                dir.x = player->pos.x - hit.x;
                dir.y = 0.0f;
                dir.z = player->pos.z - hit.z;
                dist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                if (dist < 50.0f) {
                    rate = (dist) ? 50.0f / dist : 0.0f;
                    dir.x *= rate;
                    dir.z *= rate;
                    player->pos.x = hit.x + dir.x;
                    player->pos.z = hit.z + dir.z;
                }
            }
            if (player->pos.x > 780.0f) {
                player->pos.x = 780.0f;
            }
            if (player->pos.x < -780.0f) {
                player->pos.x = -780.0f;
            }
            if (player->pos.z > 780.0f) {
                player->pos.z = 780.0f;
            }
            if (player->pos.z < -780.0f) {
                player->pos.z = -780.0f;
            }
            for (k = 63; k <= 71; k++) {
                if (lbl_1_bss_80[k - 63].mode != 0) {
                    model = &lbl_1_bss_60C[k];
                    dir.x = player->pos.x - model->pos.x;
                    dir.z = player->pos.z - model->pos.z;
                    bombDist = sqrt((dir.x * dir.x) + (dir.z * dir.z));
                    if (bombDist < model->size.x && player->unk20 == 0) {
                        player->unk20 = 1;
                        player->unk70 = k - 63;
                    }
                }
            }
        }
    }
}
