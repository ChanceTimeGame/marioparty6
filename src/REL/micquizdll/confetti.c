/* The confetti */

#define _MATH_H
#include "REL/micquizdll/quiz.h"

double sin(double x);
double cos(double x);
#define M_PI 3.141592653589793

/* .bss comes out in reverse definition order */
QUIZ_CONFETTI lbl_1_bss_5E4[240];
QUIZ_CONFETTI_SYS lbl_1_bss_5D8;

GXColor lbl_1_data_E68[4] = { { 255, 64, 64, 255 }, { 255, 255, 0, 255 }, { 0, 128, 255, 255 }, { 64, 255, 64, 255 } };

void fn_1_31E74(HU3D_MODEL *modelP, Mtx *mtx)
{
    HU3D_MODEL *mdlP;
    s32 i;
    HSF_OBJECT *objP;
    HSF_DATA *hsf;
    QUIZ_CONFETTI *piece;
    s32 j;
    HSF_MATERIAL *material;
    Mtx m;

    Hu3DModelObjDrawInit();
    mdlP = &Hu3DData[lbl_1_bss_5D8.mdlId];
    hsf = mdlP->hsf;
    objP = Hu3DModelObjPtrGet(lbl_1_bss_5D8.mdlId, "m569_ef2");
    for (i = 0; i < 240; i++) {
        piece = &lbl_1_bss_5E4[i];
        if (piece->dispF) {
            mtxRot(m, piece->rot.x, piece->rot.y, piece->rot.z);
            mtxTransCat(m, piece->pos.x, piece->pos.y, piece->pos.z);
            mtxScaleCat(m, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(*mtx, m, m);
            Hu3DModelObjPtrDraw(lbl_1_bss_5D8.mdlId, objP, m);
            for (j = 0, material = hsf->material; j < hsf->materialNum; j++, material++) {
                material->color[0] = piece->color.r;
                material->color[1] = piece->color.g;
                material->color[2] = piece->color.b;
            }
        }
    }
}

void fn_1_31FCC(void)
{
    s32 i;
    QUIZ_CONFETTI *piece;

    if (lbl_1_bss_5D8.num != 0) {
        for (i = 0; i < 240; i++) {
            piece = &lbl_1_bss_5E4[i];
            if (!piece->dispF) {
                continue;
            }
            if (piece->landF) {
                piece->time++;
                if (piece->time > 3) {
                    piece->landF = piece->dispF = FALSE;
                    lbl_1_bss_5D8.num--;
                }
            } else {
                PSVECAdd(&piece->pos, &piece->vel, &piece->pos);
                PSVECAdd(&piece->rot, &piece->rotVel, &piece->rot);
                if (piece->pos.y <= lbl_1_bss_5D8.floorY) {
                    piece->pos.y = lbl_1_bss_5D8.floorY;
                    piece->rot.x = -90.0f;
                    piece->rot.z = 0.0f;
                    piece->landF = TRUE;
                }
            }
        }
    }
}

void fn_1_320F8(void)
{
    s32 i;

    lbl_1_bss_5D8.mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0xA20063, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_5D8.mdlId, HU3D_CAM2);
    Hu3DModelAttrSet(lbl_1_bss_5D8.mdlId, HU3D_ATTR_DISPOFF);
    lbl_1_bss_5D8.hookMdlId = Hu3DHookFuncCreate(fn_1_31E74);
    Hu3DModelCameraSet(lbl_1_bss_5D8.hookMdlId, HU3D_CAM2);
    Hu3DModelLayerSet(lbl_1_bss_5D8.hookMdlId, 1);
    lbl_1_bss_5D8.floorY = 0.0f;
    lbl_1_bss_5D8.num = 0;
    for (i = 0; i < 240; i++) {
        lbl_1_bss_5E4[i].dispF = FALSE;
        lbl_1_bss_5E4[i].landF = FALSE;
    }
}

void fn_1_32214(void)
{
    Hu3DModelKill(lbl_1_bss_5D8.mdlId);
    Hu3DModelKill(lbl_1_bss_5D8.hookMdlId);
}

void fn_1_32250(HuVecF *pos, s32 count)
{
    s32 num;
    s32 i;
    QUIZ_CONFETTI *piece;
    float angleX;
    float speed;
    float angleY;

    for (num = 0, i = 0; i < 240; i++) {
        if (num == count) {
            break;
        }
        piece = &lbl_1_bss_5E4[i];
        if (piece->dispF) {
            continue;
        }
        piece->dispF = TRUE;
        num++;
        lbl_1_bss_5D8.num++;
        speed = (s32)frandmod(10000) / 100.0f;
        angleX = (s32)frandmod(360);
        angleY = (s32)frandmod(360);
        piece->pos.x = pos->x + speed * (sin(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->pos.y = pos->y + speed * -sin(M_PI * angleX / 180.0);
        piece->pos.z = pos->z + speed * (cos(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->vel.x = 0.9f * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->vel.y = -6.5f * ((s32)frandmod(100) / 100.0f);
        if (piece->vel.y > -2.6000001f) {
            piece->vel.y = -2.6000001f;
        }
        piece->vel.z = 0.5 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rot.x = piece->rot.y = piece->rot.z = 0.0f;
        piece->rotVel.x = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.y = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.z = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->color = lbl_1_data_E68[frandmod(4)];
        piece->time = 0;
    }
}
