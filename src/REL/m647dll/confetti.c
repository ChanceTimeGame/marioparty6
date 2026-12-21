#define _MATH_H
#include "REL/m647dll/m647.h"


typedef struct M647Confetti_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 landed;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF vel;
    /* 0x20 */ HuVecF rot;
    /* 0x2C */ HuVecF rotVel;
    /* 0x38 */ GXColor color;
    /* 0x3C */ s32 time;
} M647Confetti; /* 0x40 */

typedef struct M647ConfettiSys_s {
    /* 0x0 */ HU3D_MODELID mdl;
    /* 0x2 */ HU3D_MODELID hook;
    /* 0x4 */ float floorY;
    /* 0x8 */ s32 num;
} M647ConfettiSys; /* 0xC */

double sin(double);
double cos(double);
#define M_PI 3.141592653589793

M647Confetti lbl_1_bss_364[50];
M647ConfettiSys lbl_1_bss_358;

GXColor lbl_1_data_5A8[4] = { { 255, 64, 64, 255 }, { 255, 255, 0, 255 }, { 0, 128, 255, 255 }, { 64, 255, 64, 255 } };

void fn_1_AFB0(HU3D_MODEL *modelP, Mtx *mtx)
{
    HU3D_MODEL *mdl;
    s32 i;
    HSF_OBJECT *obj;
    HSF_DATA *hsf;
    M647Confetti *piece;
    s32 j;
    HSF_MATERIAL *material;
    Mtx m;

    Hu3DModelObjDrawInit();
    mdl = &Hu3DData[lbl_1_bss_358.mdl];
    hsf = mdl->hsf;
    obj = Hu3DModelObjPtrGet(lbl_1_bss_358.mdl, "m569_ef2");
    for (i = 0; i < 50; i++) {
        piece = &lbl_1_bss_364[i];
        if (piece->active) {
            mtxRot(m, piece->rot.x, piece->rot.y, piece->rot.z);
            mtxTransCat(m, piece->pos.x, piece->pos.y, piece->pos.z);
            mtxScaleCat(m, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(*mtx, m, m);
            Hu3DModelObjPtrDraw(lbl_1_bss_358.mdl, obj, m);
            for (j = 0, material = hsf->material; j < hsf->materialNum; j++, material++) {
                material->color[0] = piece->color.r;
                material->color[1] = piece->color.g;
                material->color[2] = piece->color.b;
            }
        }
    }
}

void fn_1_B108(void)
{
    s32 i;
    M647Confetti *piece;

    if (lbl_1_bss_358.num != 0) {
        for (i = 0; i < 50; i++) {
            piece = &lbl_1_bss_364[i];
            if (!piece->active) {
                continue;
            }
            if (piece->landed) {
                piece->time++;
                if (piece->time > 3) {
                    piece->landed = piece->active = 0;
                    lbl_1_bss_358.num--;
                }
            } else {
                PSVECAdd(&piece->pos, &piece->vel, &piece->pos);
                PSVECAdd(&piece->rot, &piece->rotVel, &piece->rot);
                if (piece->pos.y <= lbl_1_bss_358.floorY) {
                    piece->pos.y = lbl_1_bss_358.floorY;
                    piece->rot.x = -90.0f;
                    piece->rot.z = 0.0f;
                    piece->landed = 1;
                }
            }
        }
    }
}

void fn_1_B234(void)
{
    s32 i;

    lbl_1_bss_358.mdl = Hu3DModelCreate(HuDataSelHeapReadNum(DATANUM(DATA_m647, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_358.mdl, 2);
    Hu3DModelAttrSet(lbl_1_bss_358.mdl, HU3D_ATTR_DISPOFF);
    lbl_1_bss_358.hook = Hu3DHookFuncCreate(fn_1_AFB0);
    Hu3DModelCameraSet(lbl_1_bss_358.hook, 2);
    Hu3DModelLayerSet(lbl_1_bss_358.hook, 1);
    lbl_1_bss_358.floorY = 200.0f;
    lbl_1_bss_358.num = 0;
    for (i = 0; i < 50; i++) {
        lbl_1_bss_364[i].active = 0;
        lbl_1_bss_364[i].landed = 0;
    }
}

void fn_1_B350(void)
{
    Hu3DModelKill(lbl_1_bss_358.mdl);
    Hu3DModelKill(lbl_1_bss_358.hook);
}

void fn_1_B38C(HuVecF *pos, s32 count)
{
    s32 num;
    s32 i;
    M647Confetti *piece;
    float angleX;
    float speed;
    float angleY;

    for (num = 0, i = 0; i < 50; i++) {
        if (num == count) {
            break;
        }
        piece = &lbl_1_bss_364[i];
        if (piece->active) {
            continue;
        }
        piece->active = 1;
        num++;
        lbl_1_bss_358.num++;
        speed = (s32)frandmod(15000) / 100.0f;
        angleX = (s32)frandmod(360);
        angleY = (s32)frandmod(360);
        piece->pos.x = pos->x + speed * (sin(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->pos.y = pos->y + speed * -sin(M_PI * angleX / 180.0);
        piece->pos.z = pos->z + speed * (cos(M_PI * angleY / 180.0) * cos(M_PI * angleX / 180.0));
        piece->vel.x = 0.8f * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->vel.y = -6.5f * ((s32)frandmod(100) / 100.0f);
        if (piece->vel.y > -2.6000001f) {
            piece->vel.y = -2.6000001f;
        }
        piece->vel.z = 0.5 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rot.x = piece->rot.y = piece->rot.z = 0.0f;
        piece->rotVel.x = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.y = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->rotVel.z = 14.0 * (((float)(s32)frandmod(201) - 100.0) / 100.0);
        piece->color = lbl_1_data_5A8[frandmod(4)];
        piece->time = 0;
    }
}
