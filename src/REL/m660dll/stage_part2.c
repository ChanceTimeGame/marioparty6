#define _MATH_H
#include "REL/m660dll/m660.h"

/* The end of stage.c (0xC594-0xD29C); joined to it with part 1. */

void fn_1_C594(void)
{
    s16 i;
    M660_POINTLIGHT *light = &lbl_1_bss_38;
    HU3D_MODEL *model;

    light->mdlId = lbl_1_bss_60C[3].mdlId;
    light->unk08 = 0;
    light->pos.x = 0.0f;
    light->pos.y = 573.0f;
    light->pos.z = 0.0f;
    light->rot.x = -60.0f;
    light->rot.y = 0.0f;
    light->rot.z = 0.0f;
    light->dir.x = 0.0f;
    light->dir.y = -0.5f;
    light->dir.z = -0.5f;
    light->color.r = 153;
    light->color.g = 153;
    light->color.b = 112;
    light->color.a = 255;
    light->dist = light->pos.y;
    light->unk44 = 1.0f;
    model = &Hu3DData[light->mdlId];
    light->id = Hu3DLLightCreateV(light->mdlId, &light->pos, &light->dir, &light->color);
    light->lightId = model->LLightId[light->id];
    Hu3DLLightStaticSet(light->mdlId, light->id, TRUE);
    Hu3DLLightPointSet(light->mdlId, light->id, light->dist, light->unk44, GX_DA_STEEP);
    for (i = 0; i < 75; i++) {
        fn_1_3AA4(lbl_1_bss_60C[i].mdlId, light->lightId);
    }
}

s16 fn_1_C754(void)
{
    s16 i;
    s16 result = 0;
    s16 done = 0;
    HuVecF posTbl[2] = { { -788.0f, 60.0f, -788.0f }, { 788.0f, 60.0f, -788.0f } };
    M660_MODEL *model[3];
    float speed;
    float time;

    model[0] = &lbl_1_bss_60C[45];
    model[1] = &lbl_1_bss_60C[54];
    model[2] = &lbl_1_bss_60C[63];
    speed = 15.0f;
    fn_1_4004(&posTbl[0]);
    fn_1_4004(&posTbl[1]);
    switch (lbl_1_bss_1F4.unk08) {
        case 0:
            for (i = 0; i < 2; i++) {
                lbl_1_bss_544[i].curNo = lbl_1_bss_544[i].curAttr = -1;
                lbl_1_bss_544[i].no = 4;
                lbl_1_bss_544[i].speed = 1.0f;
                lbl_1_bss_544[i].time = fn_1_3C54(110.0f);
                lbl_1_bss_544[i].attr = HU3D_MOTATTR_LOOP;
                lbl_1_bss_544[i].attrReset = 0;
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelAttrReset(model[i]->mdlId, HU3D_ATTR_DISPOFF);
                model[i]->pos.x = 0.0f;
                model[i]->pos.y = 0.0f;
                model[i]->pos.z = -850.0f;
                model[i]->rot.x = 0.0f;
                model[i]->rot.y = 0.0f;
                model[i]->rot.z = 0.0f;
            }
            fn_1_6678();
            lbl_1_bss_1F4.unk08++;
        case 1:
            if (lbl_1_bss_1F4.unk0A++ > 140) {
                for (i = 0; i < 2; i++) {
                    M660_MOTSET(i, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
                model[0]->pos.y = 250.0f;
                model[1]->pos.y = 250.0f;
                model[2]->pos.y = -440.0f;
                lbl_1_bss_1F4.unk0A = 0;
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 2:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            if (lbl_1_bss_544[0].endF != 0) {
                lbl_1_bss_2DC[0].comPos.x = -350.0f;
                lbl_1_bss_2DC[1].comPos.x = 350.0f;
                for (i = 0; i < 2; i++) {
                    lbl_1_bss_2DC[i].comPos.z = 0.0f;
                    lbl_1_bss_2DC[i].comSpeed = 10.0f;
                    lbl_1_bss_2DC[i].comRadius = 10.1f;
                }
                fn_1_67D4(0, 5, NULL);
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 3:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            for (i = 0; i < 2; i++) {
                done = fn_1_12030(&lbl_1_bss_2DC[i], 0);
            }
            if (done != 0) {
                for (i = 0; i < 2; i++) {
                    MgPlayerComStkOff(lbl_1_bss_1E8.player[i]);
                    lbl_1_bss_2DC[i].comMoveMode = 0;
                    lbl_1_bss_544[i].no = 1;
                    lbl_1_bss_544[i].curNo = -1;
                    lbl_1_bss_544[i].time = Hu3DMotionTimeGet(lbl_1_bss_60C[i].mdlId);
                    lbl_1_bss_544[i].curTime = -1.0f;
                }
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 4:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            time = 20.0f;
            done = fn_1_2E80(&lbl_1_bss_1E8.player[0]->actor->rotY, time, -90.0f, 0.0f);
            done += fn_1_2E80(&lbl_1_bss_1E8.player[1]->actor->rotY, time, 90.0f, 0.0f);
            if (done == 0) {
                if (lbl_1_bss_1F4.unk0A == 0) {
                    M660_MOTSET(0, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                    M660_MOTSET(1, 0, 0.0f, 5.0f, HU3D_MOTATTR_LOOP, 0);
                }
                lbl_1_bss_1F4.unk0A = 1;
            }
            time = 40.0f;
            done += fn_1_2E80(&Center.x, time, 0.0f, 0.0f);
            done += fn_1_2E80(&Center.y, time, 101.0f, 132.0f);
            done += fn_1_2E80(&Center.z, time, 61.0f, 1.6f);
            done += fn_1_2E80(&CRot.x, time, -78.0f, -89.9f);
            done += fn_1_2E80(&CRot.y, time, 0.0f, 0.0f);
            done += fn_1_2E80(&CRot.z, time, 0.0f, 0.0f);
            done += fn_1_2E80(&CZoom, time, 1039.1f, 2342.1f);
            if (done == 0) {
                lbl_1_bss_1F4.unk0A = 0;
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 5:
            model[0]->pos.z += speed;
            model[1]->pos.z += speed;
            model[2]->pos.z = model[1]->pos.z + model[1]->pos.z / 10.0f;
            fn_1_42E0(model[0], 0);
            if (model[0]->pos.z > 1400.0f) {
                lbl_1_bss_1F4.unk08++;
            }
            break;
        case 6:
            result = 1;
            break;
    }
    return result;
}
