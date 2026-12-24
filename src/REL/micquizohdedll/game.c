/* math.h stays out of this file: its inline functions would put their constants in front of the ones below */
#define _MATH_H
#include "REL/micquizohdedll/ohde.h"

#define M_PI 3.141592653589793

double sin(double x);
double cos(double x);

/* .bss comes out in reverse definition order */
ANIMDATA *lbl_1_bss_590;
f32 lbl_1_bss_58C;
s32 lbl_1_bss_588;
s32 lbl_1_bss_584; /* OHDE_TYPE_* */
HU3D_MOTIONID lbl_1_bss_580;
HU3D_MOTIONID lbl_1_bss_57E;
HU3D_MOTIONID lbl_1_bss_57C;
HU3D_MOTIONID lbl_1_bss_57A;
HU3D_MOTIONID lbl_1_bss_578;
HU3D_MODELID lbl_1_bss_570[4]; /* copies of the character, one for each layer */
HU3D_MODELID lbl_1_bss_56E;
HU3D_MODELID lbl_1_bss_56C;
void *lbl_1_bss_568; /* copy of the screen */
void *lbl_1_bss_564; /* the texture that distorts it */
void *lbl_1_bss_55C[2];
s32 lbl_1_bss_558;
f32 lbl_1_bss_554; /* strength of the distortion, 0 to 1 */
s32 lbl_1_bss_550; /* time since the answer in frames */
s32 lbl_1_bss_54C;
s32 lbl_1_bss_548;
s32 lbl_1_bss_544; /* difficulty */
s32 lbl_1_bss_540; /* the character that is the answer */
s32 lbl_1_bss_53C; /* 1 to 6: the character stands on something */
s32 lbl_1_bss_538; /* 1 to 3: the character is with an item */
s32 lbl_1_bss_534; /* the way the picture is distorted or hidden */
s32 lbl_1_bss_530; /* the background */
s32 lbl_1_bss_52C;
HU3D_MODELID lbl_1_bss_528;
HU3D_MODELID lbl_1_bss_526;
HU3D_MODELID lbl_1_bss_524;
HU3D_MODELID lbl_1_bss_522;
HU3D_MODELID lbl_1_bss_516[6];
s16 lbl_1_bss_514;
OHDE_EFFECT lbl_1_bss_414[8];
GXTexObj lbl_1_bss_3F4;
GXTexObj lbl_1_bss_3D4;
GXTexObj lbl_1_bss_3B4;
s32 lbl_1_bss_38C[10];
s32 lbl_1_bss_388;
f32 lbl_1_bss_384;
/* The effects of the distorted picture: the strength of the frame before, their angles and their noise */
f32 lbl_1_bss_380;
f32 lbl_1_bss_370[4]; /* only the first is used */
s32 lbl_1_bss_36C;
s32 lbl_1_bss_368;
s32 lbl_1_bss_364; /* whether the noise texture is made */
f32 lbl_1_bss_360;
f32 lbl_1_bss_35C;
s32 lbl_1_bss_358;
f32 lbl_1_bss_354;
f32 lbl_1_bss_350;
s32 lbl_1_bss_33C[5];
s32 lbl_1_bss_338;
s32 lbl_1_bss_334; /* never set: the hardest quiz when it is not 0 */
s32 lbl_1_bss_330;
s32 lbl_1_bss_32C;
s32 lbl_1_bss_328;

u32 lbl_1_data_500[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 };
u32 lbl_1_data_51C[4] = { PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A, PAD_BUTTON_X };
s32 lbl_1_data_52C = 4;
f32 lbl_1_data_530 = 1.0f;
HU3D_MODELID lbl_1_data_534 = HU3D_MODELID_NONE;
HU3D_MODELID lbl_1_data_536 = HU3D_MODELID_NONE;
HU3D_MODELID lbl_1_data_538 = HU3D_MODELID_NONE;
HU3D_MODELID lbl_1_data_53A = HU3D_MODELID_NONE;
OM_CAMERA_VIEW lbl_1_data_53C[2] = {
    { { 0.0f, 57.0f, 0.7f }, { -8.0f, 0.0f, 0.0f }, 800.0f },
    { { 0.0f, 57.0f, 0.7f }, { -6.0f, 0.0f, 0.0f }, 750.0f },
};
s32 lbl_1_data_574[5] = { 10, 20, 30, 40, 50 };
s32 lbl_1_data_588[22] = {
    DATA_mario, DATA_luigi, DATA_peach, DATA_yoshi, DATA_wario, DATA_daisy, DATA_waluigi, DATA_kinopio, DATA_teresa, DATA_minikoopa, DATA_kinopiko,
    DATA_mariomot, DATA_luigimot, DATA_peachmot, DATA_yoshimot, DATA_wariomot, DATA_daisymot, DATA_waluigimot, DATA_kinopiomot, DATA_teresamot, DATA_minikoopamot, DATA_kinopikomot,
};
/* Where each character stands, relative to lbl_1_data_688 */
HuVecF lbl_1_data_5E0[14] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, -19.0f, 0.0f },
    { 0.0f, -40.0f, -14.0f },
    { 0.0f, -11.0f, -25.0f },
    { 0.0f, 5.0f, -17.0f },
    { 0.0f, -36.0f, -14.0f },
    { 0.0f, -53.0f, -31.0f },
    { 0.0f, 36.0f, -2.0f },
    { 0.0f, 35.5f, -30.0f },
    { 0.0f, 48.0f, -36.0f },
    { 0.0f, 36.0f, -2.0f },
    { 0.0f, 48.0f, -36.0f },
    { 0.0f, 48.0f, -36.0f },
    { 0.0f, 48.0f, -36.0f },
};
HuVecF lbl_1_data_688[6] = {
    { 20.0f, 61.0f, -25.0f },
    { -138.0f, 58.0f, -25.0f },
    { 40.0f, 50.0f, -25.0f },
    { 60.0f, 22.0f, -25.0f },
    { -21.0f, 42.5f, -25.0f },
    { 0.0f, 103.0f, -25.0f },
};

/* Moves the camera with the pad (left from the development of the quiz) */
void fn_1_12578(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        CenterM[i].y += 5.0 * (((HuPadBtn[0] & PAD_BUTTON_UP) != 0) - ((HuPadBtn[0] & PAD_BUTTON_DOWN) != 0));
        CZoomM[i] -= 5.0 * (((HuPadBtn[0] & PAD_BUTTON_RIGHT) != 0) - ((HuPadBtn[0] & PAD_BUTTON_LEFT) != 0));
        CZoomM[i] = (CZoomM[i] <= 5.0f) ? 5.0f : CZoomM[i];
        CRotM[i].y += HuPadSubStkX[0] / 32.0;
        CRotM[i].x += HuPadSubStkY[0] / -32.0;
    }
    for (i = 0; i < -2; i++) {
        fontcolor = (i == 0) ? FONT_COLOR_CYAN : FONT_COLOR_BLACK;
        print8(i * 2 + 64, i * 2 + 392, 2.0f, "%f,%f,%f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
        print8(i * 2 + 64, i * 2 + 408, 2.0f, "%f,%f,%f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
        print8(i * 2 + 64, i * 2 + 424, 2.0f, "%f", CZoomM[0]);
    }
}

s32 fn_1_12960(void)
{
    if (HuPadBtnDown[0] & PAD_BUTTON_A) {
        return 1;
    } else if (HuPadBtnDown[0] & PAD_BUTTON_B) {
        return 2;
    } else {
        return 0;
    }
}

/* Sets how much a model reflects its surroundings and shines */
void fn_1_129A8(HU3D_MODELID modelId, s32 scale)
{
    HU3D_MODEL *model = &Hu3DData[modelId];
    HSF_DATA *hsf = Hu3DData[modelId].hsf;
    HSF_MATERIAL *material = hsf->material;
    HSF_BUFFER *color = hsf->color;
    HSF_OBJECT *object = hsf->object;
    s32 i;

    for (i = 0; i < hsf->materialNum; i++, material++) {
        material->refAlpha = scale;
        material->hiliteScale = scale;
    }
}

/* The strength of the distortion: it falls while the time runs and depends on the difficulty */
void fn_1_12A84(f32 level)
{
    f32 fade = 0.125f;
    f32 time;

    lbl_1_bss_554 = level;
    time = lbl_1_bss_550 / 300.0f;
    time = (time < fade) ? 1.0f - time / fade : (time > 1.0f - fade) ? (time - (1.0f - fade)) / fade : 0.0f;
    if (lbl_1_bss_584 == 0 && lbl_1_bss_550 > 0) {
        time = 0.5 + 0.5 * time;
        lbl_1_bss_554 = lbl_1_bss_554 * time;
    }
    if (lbl_1_bss_584 == 1) {
        f32 base = lbl_1_bss_554;
        f32 scale[5] = { 0.35f, 0.4f, 0.45f, 0.7f, 1.0f };
        lbl_1_bss_554 = (lbl_1_bss_550 > 0) ? 0.0f : 0.0078125f + scale[lbl_1_bss_544] * (0.4f * base + (0.4f * (base * (base * base)) + 0.2f * (base * base)));
    }
}

/* Chooses the quiz and creates everything it shows */
void fn_1_12D08(void)
{
    s32 i;
    HuVecF shadowPos = { -100.0f, 8000.0f, 100.0f };
    HuVecF shadowUp = { 0.0f, 1.0f, 0.0f };
    HuVecF shadowTarget = { 0.0f, 0.0f, 0.0f };
    OSTick tick = OSGetTick();

    lbl_1_bss_588 = 0;
    lbl_1_bss_58C = 0.0f;
    mqFn_10FD0();
    lbl_1_bss_584 = lbl_1_data_388 ? rand8() % 2 : !lbl_1_bss_28[0];
    lbl_1_bss_558 = 1800;
    lbl_1_bss_544 = mqFn_90D4();
    if (lbl_1_bss_334 != 0) {
        lbl_1_bss_544 = 4;
    }
    fn_1_12A84(1.0f);
    lbl_1_bss_548 = lbl_1_bss_54C = lbl_1_data_574[lbl_1_bss_544];
    lbl_1_bss_52C = mqFn_9134();
    do {
        lbl_1_bss_540 = 11.0f * (rand8() / 256.0f);
    } while (lbl_1_bss_540 == 8);
    if (lbl_1_bss_584 == 0) {
        s32 patternNum[5] = { 1, 2, 2, 2, 3 };
        lbl_1_bss_534 = rand8() % 5;
        switch (rand8() % patternNum[lbl_1_bss_544]) {
            case 0:
                lbl_1_bss_53C = 0;
                lbl_1_bss_538 = 0;
                break;
            case 1:
                lbl_1_bss_53C = rand8() % 6 + 1;
                lbl_1_bss_538 = 0;
                break;
            case 2:
                lbl_1_bss_53C = 0;
                lbl_1_bss_538 = rand8() % 3 + 1;
                break;
        }
    } else if (lbl_1_bss_584 == 1) {
        lbl_1_bss_534 = rand8() % 2;
    }
    if (lbl_1_bss_540 == 8) {
        lbl_1_data_530 = 0.625f;
    }
    omCameraViewSetMulti(HU3D_CAM0, &lbl_1_data_53C[lbl_1_bss_584 == 0 ? 0 : 1]);
    omCameraViewSetMulti(HU3D_CAM1, &lbl_1_data_53C[lbl_1_bss_584 == 0 ? 0 : 1]);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, lbl_1_bss_584 == 0 ? 45.0f : 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraPerspectiveSet(HU3D_CAM1, lbl_1_bss_584 == 0 ? 45.0f : 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DShadowCreate(5.0f, 7000.0f, 9000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &shadowTarget);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_526 = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 0));
    Hu3DModelCameraSet(lbl_1_bss_526, HU3D_CAM1);
    Hu3DModelLayerSet(lbl_1_bss_526, 1);
    Hu3DModelAttrSet(lbl_1_bss_526, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_526, 0.0f, (f32)(lbl_1_bss_584 == 0 ? 0 : -20), 5.0f);
    lbl_1_bss_524 = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 1));
    Hu3DModelCameraSet(lbl_1_bss_524, HU3D_CAM1);
    Hu3DModelLayerSet(lbl_1_bss_524, 1);
    Hu3DModelAttrSet(lbl_1_bss_524, HU3D_MOTATTR_LOOP);
    lbl_1_bss_522 = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 2));
    Hu3DModelCameraSet(lbl_1_bss_522, HU3D_CAM1);
    Hu3DModelLayerSet(lbl_1_bss_522, 1);
    Hu3DModelAttrSet(lbl_1_bss_522, HU3D_MOTATTR_LOOP);
    lbl_1_bss_528 = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 3));
    Hu3DModelCameraSet(lbl_1_bss_528, HU3D_CAM1);
    Hu3DModelLayerSet(lbl_1_bss_528, 1);
    Hu3DModelAttrSet(lbl_1_bss_528, HU3D_MOTATTR_LOOP);
    fn_1_138E0();
    HuDataDirClose(DATANUM(DATA_micquizohde, 0));
    fn_1_144B0();
    lbl_1_bss_568 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0), HU_MEMNUM_OVL);
    lbl_1_bss_564 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGBA8, GX_FALSE, 0), HU_MEMNUM_OVL);
    if (lbl_1_bss_584 == 1) {
        lbl_1_bss_55C[0] = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(480, 360, GX_TF_I8, GX_FALSE, 0), HU_MEMNUM_OVL);
        lbl_1_bss_55C[1] = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(480, 360, GX_TF_I8, GX_FALSE, 0), HU_MEMNUM_OVL);
    }
    if (lbl_1_bss_584 == 0) {
        Hu3DCameraLayerHookSet(HU3D_CAM0, 14, fn_1_195DC);
    }
    for (i = 0; i < 8; i++) {
        lbl_1_bss_414[i].unk0 = 0;
        lbl_1_bss_414[i].unk1C = -1;
    }
    mqFn_122C(lbl_1_bss_540);
    mqFn_12B68(mqFn_9134());
    mqFn_B434("/mic/ctx/micquiz_chara", 3);
    HuPrcChildCreate(fn_1_1D488, 100, 0x1800, 0, lbl_1_bss_60);
    lbl_1_data_4BC = HuAudSStreamPlay(100);
}

/* Creates the background, the items and the drawing hooks */
void fn_1_138E0(void)
{
    static char hookName[2][16] = { "chara_hook", "wario_hook" };
    s32 i;
    HU3D_MODELID modelId;
    HU3D_MODELID itemId;
    f32 scale;
    f32 ofsZ;
    HuVecF pos;

    if (lbl_1_bss_584 == 0) {
        if (lbl_1_bss_53C != 0) {
            s32 standData[6] = { DATANUM(DATA_micquizohde, 15), DATANUM(DATA_micquizohde, 16), DATANUM(DATA_micquizohde, 17), DATANUM(DATA_micquizohde, 18), DATANUM(DATA_micquizohde, 19), DATANUM(DATA_micquizohde, 20) };
            s32 floorData[6] = { DATANUM(DATA_micquizohde, 21), DATANUM(DATA_micquizohde, 24), DATANUM(DATA_micquizohde, 23), DATANUM(DATA_micquizohde, 23), DATANUM(DATA_micquizohde, 22), DATANUM(DATA_micquizohde, 25) };
            PSVECAdd(&lbl_1_data_5E0[lbl_1_bss_540], &lbl_1_data_688[lbl_1_bss_53C - 1], &pos);
            lbl_1_data_536 = Hu3DModelCreateData(standData[lbl_1_bss_53C - 1]);
            Hu3DModelCameraSet(lbl_1_data_536, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_536, 0);
            Hu3DModelAttrSet(lbl_1_data_536, HU3D_MOTATTR_PAUSE);
            Hu3DModelShadowSet(lbl_1_data_536);
            lbl_1_data_534 = Hu3DModelCreateData(floorData[lbl_1_bss_53C - 1]);
            Hu3DModelCameraSet(lbl_1_data_534, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_534, 0);
            Hu3DModelShadowMapSet(lbl_1_data_534);
            Hu3DModelAttrSet(lbl_1_data_534, HU3D_MOTATTR_LOOP);
            lbl_1_data_538 = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 26));
            Hu3DModelCameraSet(lbl_1_data_538, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_538, 0);
            Hu3DModelShadowMapSet(lbl_1_data_538);
            Hu3DModelAttrSet(lbl_1_data_538, HU3D_MOTATTR_LOOP);
            Hu3DModelPosSet(lbl_1_data_538, pos.x, pos.y, -28.0f);
        } else if (lbl_1_bss_538 != 0) {
            s32 itemData[3] = { DATANUM(DATA_micquizohde, 27), DATANUM(DATA_micquizohde, 29), DATANUM(DATA_micquizohde, 31) };
            lbl_1_data_53A = Hu3DModelCreateData(itemData[lbl_1_bss_538 - 1]);
            switch (lbl_1_bss_538) {
                case 1:
                    itemId = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 28));
                    Hu3DModelAttrSet(itemId, HU3D_MOTATTR_LOOP);
                    Hu3DModelCameraSet(itemId, HU3D_CAM0);
                    Hu3DModelPosSet(lbl_1_data_53A, 0.0f, 130.0f, 50.0f);
                    Hu3DModelScaleSet(lbl_1_data_53A, 0.75f, 0.75f, 0.75f);
                    Hu3DModelHookSet(lbl_1_data_53A, "itemhook", itemId);
                    break;
                case 2:
                    scale = 0.8f;
                    ofsZ = 65.0f;
                    Hu3DModelPosSet(lbl_1_data_53A, 0.0f, 0.0f, ofsZ);
                    Hu3DModelScaleSet(lbl_1_data_53A, scale, scale, scale);
                    for (i = 0; i < 6; i++) {
                        HuVecF ofs[6] = { { 84.0f, 40.0f, 98.0f }, { 84.0f, 40.0f, 6.0f }, { 84.0f, 40.0f, -82.0f }, { -84.0f, 40.0f, 98.0f }, { -84.0f, 40.0f, 6.0f }, { -84.0f, 40.0f, -82.0f } };
                        lbl_1_bss_516[i] = modelId = Hu3DModelCreateData(DATANUM(DATA_micquizohde, 30));
                        Hu3DModelAttrSet(modelId, HU3D_MOTATTR_PAUSE);
                        Hu3DModelCameraSet(modelId, HU3D_CAM0);
                        Hu3DModelPosSet(modelId, scale * ofs[i].x, scale * ofs[i].y, ofsZ + scale * ofs[i].z);
                        Hu3DModelRotSet(modelId, 0.0f, (f32)(i >= 3 ? 180 : 0), 0.0f);
                        Hu3DModelScaleSet(modelId, scale, scale, scale);
                        Hu3DModelShadowSet(modelId);
                    }
                    break;
                case 3:
                    Hu3DModelScaleSet(lbl_1_data_53A, 0.75f, 0.75f, 0.75f);
                    if (lbl_1_bss_540 == 3 || lbl_1_bss_540 >= 7) {
                        Hu3DModelPosSet(lbl_1_data_53A, 0.0f, 50.0f, 30.0f);
                        Hu3DModelRotSet(lbl_1_data_53A, 10.0f, 0.0f, 0.0f);
                    } else {
                        Hu3DModelPosSet(lbl_1_data_53A, 0.0f, 35.0f, 30.0f);
                    }
                    break;
            }
            Hu3DModelAttrSet(lbl_1_data_53A, HU3D_MOTATTR_LOOP);
            Hu3DModelShadowSet(lbl_1_data_53A);
            Hu3DModelCameraSet(lbl_1_data_53A, HU3D_CAM0);
        }
        if (lbl_1_bss_53C == 0) {
            lbl_1_bss_530 = rand8() % 10;
            lbl_1_data_534 = Hu3DModelCreateData(lbl_1_bss_530 + DATANUM(DATA_micquizohde, 4));
            Hu3DModelCameraSet(lbl_1_data_534, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_534, 0);
            Hu3DModelShadowMapSet(lbl_1_data_534);
            Hu3DModelAttrSet(lbl_1_data_534, HU3D_MOTATTR_LOOP);
        }
    } else if (lbl_1_bss_584 == 1) {
        if (lbl_1_bss_534 == 0) {
            s32 reflectData[9] = { 0, 0, 0, 0, 0, 2, 1, 1, 1 };
            lbl_1_bss_530 = rand8() % 9;
            for (i = 0; i < lbl_1_data_52C + 1; i++) {
                Hu3DCameraLayerHookSet(HU3D_CAM0, i, fn_1_19AE4);
                Hu3DCameraLayerHookSet(HU3D_CAM0, i + 8, fn_1_19B24);
            }
            Hu3DCameraLayerHookSet(HU3D_CAM0, 14, fn_1_1A550);
            Hu3DReflectMapSet(HuDataSelHeapReadNum(reflectData[lbl_1_bss_530] + DATANUM(DATA_micquizohde, 34), HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_data_534 = Hu3DModelCreateData(lbl_1_bss_530 + DATANUM(DATA_micquizohde, 4));
            Hu3DModelCameraSet(lbl_1_data_534, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_534, 6);
            Hu3DModelShadowMapSet(lbl_1_data_534);
            Hu3DModelAttrSet(lbl_1_data_534, HU3D_MOTATTR_LOOP);
        } else if (lbl_1_bss_534 == 1) {
            lbl_1_data_52C = 1;
            lbl_1_bss_590 = HuSprAnimDataRead(DATANUM(DATA_micquizohde, 32));
            Hu3DReflectMapSet(HuDataSelHeapReadNum(DATANUM(DATA_micquizohde, 33), HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DCameraLayerHookSet(HU3D_CAM0, 0, fn_1_1AA0C);
            Hu3DCameraLayerHookSet(HU3D_CAM0, 8, fn_1_1ADAC);
            Hu3DCameraLayerHookSet(HU3D_CAM0, 4, fn_1_1AED4);
            Hu3DCameraLayerHookSet(HU3D_CAM0, 12, fn_1_1AED8);
            lbl_1_bss_530 = rand8() % 9;
            lbl_1_data_534 = Hu3DModelCreateData(lbl_1_bss_530 + DATANUM(DATA_micquizohde, 4));
            Hu3DModelCameraSet(lbl_1_data_534, HU3D_CAM0);
            Hu3DModelLayerSet(lbl_1_data_534, 4);
            Hu3DModelShadowMapSet(lbl_1_data_534);
            Hu3DModelAttrSet(lbl_1_data_534, HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_56E = Hu3DHookFuncCreate(fn_1_1BD68);
        Hu3DModelLayerSet(lbl_1_bss_56E, 6);
        Hu3DModelCameraSet(lbl_1_bss_56E, HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_56E, HU3D_ATTR_DISPOFF);
        lbl_1_bss_56C = Hu3DHookFuncCreate(fn_1_1C088);
        Hu3DModelLayerSet(lbl_1_bss_56C, 1);
        Hu3DModelCameraSet(lbl_1_bss_56C, HU3D_CAM0);
        Hu3DModelAttrSet(lbl_1_bss_56C, HU3D_ATTR_DISPOFF);
    }
}

/* Creates the character of the picture */
void fn_1_144B0(void)
{
    static char hookName[2][16] = { "chara_hook", "wario_hook" };
    HuVecF pos;
    HU3D_MODELID modelId;
    s32 i;
    f32 scale;
    f32 ofsZ;

    lbl_1_bss_24 = Hu3DModelCreateData(lbl_1_data_588[lbl_1_bss_540] | 2);
    lbl_1_bss_57E = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 4);
    Hu3DMotionSet(lbl_1_bss_24, lbl_1_bss_57E);
    Hu3DMotionTimeSet(lbl_1_bss_24, 0.0f);
    Hu3DModelCameraSet(lbl_1_bss_24, HU3D_CAM0);
    Hu3DModelLayerSet(lbl_1_bss_24, 0);
    Hu3DModelAttrSet(lbl_1_bss_24, HU3D_MOTATTR_LOOP);
    if (lbl_1_bss_584 == 0) {
        if (lbl_1_bss_53C != 0) {
            Hu3DModelShadowSet(lbl_1_bss_24);
            lbl_1_bss_57C = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 6);
            lbl_1_bss_578 = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 49);
            PSVECAdd(&lbl_1_data_5E0[lbl_1_bss_540], &lbl_1_data_688[lbl_1_bss_53C - 1], &pos);
            Hu3DModelPosSet(lbl_1_bss_24, pos.x, pos.y, pos.z);
            if (lbl_1_bss_540 == 2 || lbl_1_bss_540 == 5) {
                Hu3DMotionSet(lbl_1_bss_24, lbl_1_bss_57C);
            }
            Hu3DModelAttrSet(lbl_1_bss_24, HU3D_MOTATTR_PAUSE);
        } else if (lbl_1_bss_538 != 0) {
            s32 motData[3] = { 0x8e0020, 0x8e0020, 0x8e004a };
            lbl_1_bss_57C = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | (u16)motData[lbl_1_bss_538 - 1]);
            switch (lbl_1_bss_538) {
                case 1:
                    Hu3DModelHookSet(lbl_1_data_53A, hookName[lbl_1_bss_540 == 4 || lbl_1_bss_540 == 6], lbl_1_bss_24);
                    break;
                case 2:
                    scale = 0.8f;
                    ofsZ = 65.0f;
                    Hu3DModelScaleSet(lbl_1_bss_24, scale, scale, scale);
                    Hu3DModelAttrSet(lbl_1_bss_24, HU3D_MOTATTR_PAUSE);
                    Hu3DModelPosSet(lbl_1_bss_24, 0.0f, 75.0f * scale + (f32)((lbl_1_bss_540 == 7 || lbl_1_bss_540 == 10) ? 20 : 0), 22.0f * scale + ofsZ);
                    scale *= (lbl_1_bss_540 == 9 ? 0.92f : 1.0f);
                    if (lbl_1_bss_540 == 4 || lbl_1_bss_540 == 6 || lbl_1_bss_540 == 9) {
                        Hu3DModelScaleSet(lbl_1_bss_24, 0.95f * scale, 0.95f * scale, 0.95f * scale);
                        Hu3DModelPosSet(lbl_1_bss_24, 0.0f, 75.0f * scale, 12.0f * scale + ofsZ);
                    }
                    break;
                case 3:
                    Hu3DModelHookSet(lbl_1_data_53A, "db_ch", lbl_1_bss_24);
                    if (lbl_1_bss_540 == 7 || lbl_1_bss_540 == 10) {
                        Hu3DModelPosSet(lbl_1_bss_24, 0.0f, 30.0f, 5.0f);
                    }
                    break;
            }
            Hu3DMotionSet(lbl_1_bss_24, lbl_1_bss_57C);
            Hu3DModelAttrSet(lbl_1_bss_24, HU3D_MOTATTR_LOOP);
            Hu3DModelCameraSet(lbl_1_bss_24, HU3D_CAM0);
        } else {
            lbl_1_bss_578 = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 49);
            Hu3DModelShadowSet(lbl_1_bss_24);
        }
    } else if (lbl_1_bss_584 == 1) {
        fn_1_129A8(lbl_1_bss_24, 1);
        Hu3DModelAttrSet(lbl_1_bss_24, HU3D_MOTATTR_PAUSE);
        lbl_1_bss_57E = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 4);
        lbl_1_bss_578 = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 49);
        lbl_1_bss_57A = Hu3DJointMotionData(lbl_1_bss_24, lbl_1_data_588[lbl_1_bss_540] | 26);
        if (lbl_1_bss_534 == 0) {
            for (i = 0; i < lbl_1_data_52C + 1; i++) {
                if (i < lbl_1_data_52C) {
                    lbl_1_bss_570[i] = modelId = Hu3DModelLink(lbl_1_bss_24);
                } else {
                    modelId = lbl_1_bss_24;
                }
                Hu3DModelLayerSet(modelId, i);
                Hu3DModelCameraSet(modelId, HU3D_CAM0);
            }
        } else if (lbl_1_bss_534 == 1) {
            lbl_1_data_52C = 1;
            lbl_1_bss_570[0] = Hu3DModelLink(lbl_1_bss_24);
            Hu3DModelLayerSet(lbl_1_bss_570[0], 6);
            Hu3DModelCameraSet(lbl_1_bss_570[0], HU3D_CAM0);
            Hu3DModelAttrSet(lbl_1_bss_570[0], HU3D_ATTR_DISPOFF);
            Hu3DModelLayerSet(lbl_1_bss_24, 0);
            Hu3DModelCameraSet(lbl_1_bss_24, HU3D_CAM0);
        }
    }
}

/* Shifts copies of the picture to the sides */
void fn_1_14F00(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    s32 size;
    void *buf;
    s32 total;

    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    x = 0;
    y = 34;
    w = 640;
    h = 296;
    x &= 0xfffe;
    y &= 0xfffe;
    w &= 0xfffe;
    h &= 0xfffe;
    format = 6;
    for (i = 0; i < 5; i++) {
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        size = GXGetTexBufferSize(w, h, format, GX_FALSE, 0);
        buf = lbl_1_bss_568;
        GXCopyTex(buf, GX_FALSE);
        GXPixModeSync();
        GXInitTexObj(&lbl_1_bss_3F4, buf, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&lbl_1_bss_3F4, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&lbl_1_bss_3F4, GX_TEXMAP0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            f32 ofs[5] = { 1.0f, 2.0f, 4.0f, 8.0f, -16.0f };
            s32 vtxX[4] = { 0, 1, 1, 0 };
            s32 vtxY[4] = { 0, 0, 1, 1 };
            GXPosition3f32((f32)(x + w * vtxX[j]) / 640.0f, (f32)(y + h * vtxY[j]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, 128);
            GXTexCoord2f32((f32)vtxX[j] + level * (6.0f * ofs[i] / (f32)w), (f32)vtxY[j]);
        }
    }
    total = 255;
    GXSetScissor(x, 0, w, 385);
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, GX_FALSE);
    size = GXGetTexBufferSize(w, h, format, GX_FALSE, 0);
    buf = lbl_1_bss_568;
    GXCopyTex(buf, GX_FALSE);
    GXPixModeSync();
    GXInitTexObj(&lbl_1_bss_3F4, buf, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&lbl_1_bss_3F4, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&lbl_1_bss_3F4, GX_TEXMAP0);
    for (i = 1; i < 8; i++) {
        f32 ofs[10] = { -5.0f, -4.0f, -3.0f, -2.0f, -1.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f };
        s32 alpha[10] = { 37, 70, 127, 170, 212, 212, 170, 127, 70, 37 };
        s32 vtxX[4] = { 0, 1, 1, 0 };
        s32 vtxY[4] = { 0, 0, 1, 1 };
        total += alpha[i];
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            GXPosition3f32((f32)(x + w * vtxX[j]) / 640.0f, (f32)(y + h * vtxY[j]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, (255.0f * (f32)alpha[i] / (f32)total));
            GXTexCoord2f32((f32)vtxX[j] + level * (16.0f * ofs[i] / (f32)w), (f32)vtxY[j]);
        }
    }
}

/* Turns copies of the picture around its middle */
void fn_1_157F8(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 j;
    s32 i;
    s32 size;
    void *buf;
    f32 rotPrev = lbl_1_bss_350;
    f32 rotSpeed;
    f32 angle;
    f32 dy;
    f32 dx;
    f32 texX;
    f32 texY;

    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    lbl_1_bss_350 = lbl_1_bss_350 + (2.0f + 62.0f * level);
    lbl_1_bss_350 = lbl_1_bss_350 - (f32)(lbl_1_bss_350 >= 360.0f ? 360 : 0);
    if (0.0f == level && (lbl_1_bss_350 < rotPrev || 0.0f == rotPrev)) {
        lbl_1_bss_350 = 0.0f;
    }
    rotSpeed = lbl_1_bss_350 - rotPrev;
    rotSpeed += (f32)(rotSpeed < 0.0f ? 360 : 0);
    if (omPauseChk()) {
        lbl_1_bss_350 = rotPrev;
    }
    w = h * 2;
    x = 320 - w / 2;
    for (i = 0; i < 9; i++) {
        GXPixModeSync();
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        size = GXGetTexBufferSize(w, h, format, GX_FALSE, 0);
        buf = lbl_1_bss_568;
        GXCopyTex(buf, GX_FALSE);
        GXPixModeSync();
        GXInvalidateTexAll();
        GXInitTexObj(&lbl_1_bss_3D4, buf, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&lbl_1_bss_3D4, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&lbl_1_bss_3D4, GX_TEXMAP0);
        GXPixModeSync();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            f32 speed[9] = { 0.0f, 1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 64.0f, 128.0f };
            s32 vtxX[4] = { 0, 1, 1, 0 };
            s32 vtxY[4] = { 0, 0, 1, 1 };
            angle = 135.0f + ((i == 0 ? rotPrev : 0.0f) + rotSpeed * speed[i] / 128.0f * (level > 0.25f ? 2.0f : 2.0f * (level / 0.25f))) - (f32)(j * 90);
            dy = sin(M_PI * angle / 180.0);
            dx = cos(M_PI * angle / 180.0);
            texX = 0.5 + 0.5 * (dx / cos(0.7853981633974483));
            texY = 0.5 + 0.5 * (-dy / sin(0.7853981633974483));
            GXPosition3f32((f32)(x + w * vtxX[j]) / 640.0f, (f32)(y + h * vtxY[j]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, i == 0 ? 255 : 128);
            GXTexCoord2f32(texX, texY);
        }
        GXPixModeSync();
    }
}

/* Shrinks the picture and draws it large again, as a mosaic */
void fn_1_15F60(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    s32 k;
    s32 size;
    void *buf;
    s32 alpha;
    f32 rotPrev = lbl_1_bss_354;
    f32 rotSpeed;
    f32 smallW;
    f32 smallH;
    f32 scale;
    f32 sizeW;
    f32 sizeH;
    f32 ofsY;


    lbl_1_bss_358++;
    lbl_1_bss_358 %= 0x1000000;
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    lbl_1_bss_354 = lbl_1_bss_354 + (2.0f + 62.0f * level);
    lbl_1_bss_354 = lbl_1_bss_354 - (f32)(lbl_1_bss_354 >= 360.0f ? 360 : 0);
    if (0.0f == level && (lbl_1_bss_354 < rotPrev || 0.0f == rotPrev)) {
        lbl_1_bss_354 = 0.0f;
    }
    rotSpeed = lbl_1_bss_354 - rotPrev;
    rotSpeed += (f32)(rotSpeed < 0.0f ? 360 : 0);
    if (omPauseChk()) {
        lbl_1_bss_354 = rotPrev;
    }
    scale = 1.0f + 47.0f * level;
    smallW = (f32)w / scale;
    smallH = (f32)h / scale;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            sizeW = (f32)w;
            sizeH = (f32)h;
        } else {
            sizeW = smallW;
            sizeH = smallH;
        }
        GXPixModeSync();
        GXSetTexCopySrc(x, y, sizeW, sizeH);
        GXSetTexCopyDst(sizeW, sizeH, format, GX_FALSE);
        size = GXGetTexBufferSize(sizeW, sizeH, format, GX_FALSE, 0);
        buf = lbl_1_bss_568;
        GXCopyTex(buf, GX_FALSE);
        GXPixModeSync();
        GXInvalidateTexAll();
        GXInitTexObj(&lbl_1_bss_3B4, buf, sizeW, sizeH, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        if (i == 0) {
            GXInitTexObjLOD(&lbl_1_bss_3B4, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        } else {
            GXInitTexObjLOD(&lbl_1_bss_3B4, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        }
        GXLoadTexObj(&lbl_1_bss_3B4, GX_TEXMAP0);
        GXPixModeSync();
        if (i != 0) {
            sizeW = (f32)w;
            sizeH = (f32)h;
        } else {
            sizeW = smallW;
            sizeH = smallH;
        }
        for (k = 0; k < (i == 0 ? 2 : 1); k++) {
            ofsY = 0.0f;
            alpha = 255;
            if (lbl_1_bss_358 % 2 != 0 && i == 0 && k == 1) {
                ofsY = 0.01f / sizeH;
                alpha = 128;
            }
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (j = 0; j < 4; j++) {
                s32 vtxX[4] = { 0, 1, 1, 0 };
                s32 vtxY[4] = { 0, 0, 1, 1 };
                GXPosition3f32(((f32)x + sizeW * (f32)vtxX[j]) / 640.0f, ((f32)y + sizeH * (f32)vtxY[j]) / 480.0f, 0.0f);
                GXColor4u8(255, 255, 255, alpha);
                GXTexCoord2f32((f32)vtxX[j], ofsY + (f32)vtxY[j]);
            }
        }
        GXPixModeSync();
    }
}

/* Bends the picture through an indirect texture of stripes */
void fn_1_16804(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    s32 k;
    s32 texW;
    s32 texH;
    f32 lineNum;
    f32 pos;
    GXTexObj texObj[2];
    f32 levelPrev = lbl_1_bss_35C;

    if (0.0f != level) {
        texW = w;
        texH = h;
        GXSetScissor(x, y, w, h);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        GXCopyTex(lbl_1_bss_568, GX_TRUE);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        for (i = 0; i < 2; i++) {
            lineNum = 1.0f + 15.0f * level;
            for (j = 0; (f32)j <= lineNum; j++) {
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                for (k = 0; k < 4; k++) {
                    s32 vtxX[4] = { 0, 1, 1, 0 };
                    s32 vtxY[4] = { 0, 0, 1, 1 };
                    if (i == 0) {
                        pos = (f32)(j + vtxX[k]) / lineNum;
                        GXPosition3f32(((f32)x + (f32)texW * pos) / 640.0f, (f32)(y + texH * vtxY[k]) / 480.0f, 0.0f);
                        GXColor4u8(0, vtxX[k] * 255, 0, 255);
                    } else {
                        pos = (f32)(j + vtxY[k]) / lineNum;
                        GXPosition3f32((f32)(x + texW * vtxX[k]) / 640.0f, ((f32)y + (f32)texH * pos) / 480.0f, 0.0f);
                        GXColor4u8(0, 0, vtxY[k] * 255, 255);
                    }
                }
            }
            GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        }
        GXSetTexCopySrc(x, y, texW, texH);
        GXSetTexCopyDst(texW, texH, GX_CTF_GB8, GX_FALSE);
        GXCopyTex(lbl_1_bss_564, GX_TRUE);
        GXPixModeSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
        GXInitTexObj(&texObj[0], lbl_1_bss_568, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj[0], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[0], GX_TEXMAP0);
        GXInitTexObj(&texObj[1], lbl_1_bss_564, texW, texH, GX_TF_IA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj[1], GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[1], GX_TEXMAP1);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        {
            f32 indMtx[2][3] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
            indMtx[0][1] *= (f32)w / 254.0f / 2.0f;
            indMtx[1][0] *= (f32)h / 254.0f / 2.0f;
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
            GXSetNumIndStages(1);
            GXSetIndTexOrder(0, 1, 1);
            GXSetIndTexCoordScale(0, 0, 0);
            GXSetIndTexMtx(1, indMtx, 1);
            GXSetTevIndWarp(0, 0, 0, 1, 1);
        }
        GXPixModeSync();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (k = 0; k < 4; k++) {
            f32 vtxX[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
            f32 vtxY[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
            GXPosition3f32(((f32)x + (f32)w * vtxX[k]) / 640.0f, ((f32)y + (f32)h * vtxY[k]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, 255);
            GXColor4u8(255, 0, 0, 128);
            GXTexCoord2f32(vtxX[k], vtxY[k]);
            GXTexCoord2f32(vtxX[k], vtxY[k]);
        }
        GXPixModeSync();
        GXSetNumIndStages(0);
        GXSetTevDirect(0);
    }
}

/* Scatters the picture through an indirect texture of noise */
void fn_1_17478(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    GXTexObj texObj[2];
    f32 levelPrev = lbl_1_bss_360;

    if (0.0f != level) {
        GXSetScissor(x, y, w, h);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        if (lbl_1_bss_364 == 0) {
            for (i = 0; i < 512; i++) {
                for (j = 0; j < 512; j++) {
                    u16 *dst = &((u16 *)lbl_1_bss_564)[j + i * 512];
                    *dst = rand8() * 256 + rand8();
                }
            }
            DCFlushRange(lbl_1_bss_564, 0x80000);
            lbl_1_bss_364 = 1;
        }
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        GXCopyTex(lbl_1_bss_568, GX_TRUE);
        GXPixModeSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
        GXInvalidateTexAll();
        GXInitTexObj(&texObj[0], lbl_1_bss_568, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj[0], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[0], GX_TEXMAP0);
        GXInitTexObj(&texObj[1], lbl_1_bss_564, 512, 512, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
        GXInitTexObjLOD(&texObj[1], GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[1], GX_TEXMAP1);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        {
            f32 indMtx[2][3] = { { 0.0f, 1.0f, 0.0f }, { 1.0f, 0.0f, 0.0f } };
            indMtx[0][1] *= (f32)w / 254.0f / 2.0f * level / 3.0f;
            indMtx[1][0] *= (f32)h / 254.0f / 2.0f * level / 3.0f;
            GXSetNumTexGens(2);
            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
            GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
            GXSetNumIndStages(1);
            GXSetIndTexOrder(0, 1, 1);
            GXSetIndTexCoordScale(0, 0, 0);
            GXSetIndTexMtx(1, indMtx, 1);
            GXSetTevIndWarp(0, 0, 1, 0, 1);
        }
        GXPixModeSync();
        if (!omPauseChk()) {
            lbl_1_bss_368 = rand8() * 2 + rand8() % 2;
            lbl_1_bss_36C = rand8() * 2 + rand8() % 2;
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (j = 0; j < 4; j++) {
            f32 vtxX[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
            f32 vtxY[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
            GXPosition3f32(((f32)x + (f32)w * vtxX[j]) / 640.0f, ((f32)y + (f32)h * vtxY[j]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, 255);
            GXColor4u8(255, 0, 0, 128);
            GXTexCoord2f32(vtxX[j], vtxY[j]);
            GXTexCoord2f32((f32)w * (((f32)lbl_1_bss_368 + vtxX[j]) / 512.0f), (f32)h * (((f32)lbl_1_bss_36C + vtxY[j]) / 512.0f));
        }
        GXPixModeSync();
        GXSetNumIndStages(0);
        GXSetTevDirect(0);
    }
}

/* Twists the picture into a whirl; not used */
void fn_1_17E20(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    s32 k;
    s32 idx;
    s32 no;
    f32 divNum;
    f32 ringNum;
    f32 px;
    f32 py;
    f32 posX[48][25];
    f32 posY[48][25];
    f32 texX[48][25];
    f32 texY[48][25];
    f32 sinTbl[48];
    f32 cosTbl[48];
    GXTexObj texObj[2];
    f32 levelPrev = lbl_1_bss_370[0];

    if (0.0f != level) {
        GXSetScissor(x, y, w, h);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        GXCopyTex(lbl_1_bss_568, GX_FALSE);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXInitTexObj(&texObj[0], lbl_1_bss_568, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj[0], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[0], GX_TEXMAP0);
        divNum = 48.0f;
        ringNum = 24.0f;
        for (i = 0; (f32)i < divNum; i++) {
            sinTbl[i] = sin(M_PI * (360.0f * ((f32)i / divNum)) / 180.0);
            cosTbl[i] = (f32)cos(M_PI * (360.0f * ((f32)i / divNum)) / 180.0);
        }
        for (j = 0; (f32)j < 1.0f + ringNum; j++) {
            for (i = 0; (f32)i < divNum; i++) {
                px = 0.5f + 0.5f * ((f32)j * sinTbl[i] / ringNum);
                py = 0.5f + 0.5f * ((f32)j * cosTbl[i] / ringNum);
                posX[i][j] = ((f32)x + (f32)w * px) / 640.0f;
                posY[i][j] = ((f32)y + (f32)h * py) / 480.0f;
                texX[i][j] = 0.5 + 0.5 * ((double)j * sin(M_PI * (360.0f * ((f32)i / divNum) + level * (90.0f * (ringNum - (f32)j))) / 180.0) / ringNum);
                texY[i][j] = 0.5 + 0.5 * ((double)j * cos(M_PI * (360.0f * ((f32)i / divNum) + level * (90.0f * (ringNum - (f32)j))) / 180.0) / ringNum);
            }
        }
        for (j = 0; (f32)j < ringNum; j++) {
            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (2.0f + 2.0f * divNum));
            for (i = 0; (f32)i < 1.0f + divNum; i++) {
                for (k = 1; k >= 0; k--) {
                    idx = k + j;
                    no = (f32)i == divNum ? 0 : i;
                    GXPosition3f32(posX[no][idx], posY[no][idx], 0.0f);
                    GXColor4u8(255, 255, 255, 255);
                    GXTexCoord2f32(texX[no][idx], texY[no][idx]);
                }
            }
        }
    }
}

/* Bends the picture through an indirect texture of waves */
void fn_1_187F0(s32 x, s32 y, s32 w, s32 h, s32 format, f32 level)
{
    s32 i;
    s32 j;
    GXTexObj texObj[2];
    f32 levelPrev = lbl_1_bss_380;
    s32 size = 128;

    if (0.0f != level) {
        GXSetScissor(x, y, w, h);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetTexCopySrc(x, y, w, h);
        GXSetTexCopyDst(w, h, format, GX_FALSE);
        GXCopyTex(lbl_1_bss_568, GX_TRUE);
        GXPixModeSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 34);
        for (i = 0; i < 17; i++) {
            for (j = 0; j < 2; j++) {
                GXPosition3f32((f32)(x + size * j) / 640.0f, ((f32)y + (f32)(size * i) / 16.0f) / 480.0f, 0.0f);
                GXColor4u8(0, (128.0 + 127.0 * sin(M_PI * (360.0f * ((f32)i / 16.0f)) / 180.0)), 0, 255);
            }
        }
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 34);
        for (i = 0; i < 17; i++) {
            for (j = 0; j < 2; j++) {
                GXPosition3f32(((f32)x + (f32)(size * i) / 16.0f) / 640.0f, (f32)(y + size * (1 - j)) / 480.0f, 0.0f);
                GXColor4u8(0, 0, (128.0 + 127.0 * sin(M_PI * (125.0f + 360.0f * ((f32)i / 16.0f)) / 180.0)), 255);
            }
        }
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetTexCopySrc(x, y, size, size);
        GXSetTexCopyDst(size, size, GX_CTF_GB8, GX_FALSE);
        GXCopyTex(lbl_1_bss_564, GX_TRUE);
        GXPixModeSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
        GXInvalidateTexAll();
        GXInitTexObj(&texObj[0], lbl_1_bss_568, w, h, format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&texObj[0], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[0], GX_TEXMAP0);
        GXInitTexObj(&texObj[1], lbl_1_bss_564, size, size, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
        GXInitTexObjLOD(&texObj[1], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&texObj[1], GX_TEXMAP1);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
        GXSetNumIndStages(1);
        GXSetIndTexOrder(0, 1, 1);
        GXSetIndTexCoordScale(0, 0, 0);
        GXSetTevIndWarp(0, 0, 1, 0, 1);
        GXPixModeSync();
        for (j = 0; j < 1; j++) {
            f32 indMtx[2][3] = { { 0.0f, 0.5f, 0.0f }, { 0.5f, 0.0f, 0.0f } };
            indMtx[0][1] *= 0.5f * level + (f32)j * (level > 0.5f ? (level - 0.5f) / 0.5f : 0.0f) / 8.0f;
            indMtx[1][0] *= 0.5f * level + (f32)j * (level > 0.5f ? (level - 0.5f) / 0.5f : 0.0f) / 8.0f;
            GXSetIndTexMtx(1, indMtx, 2);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (i = 0; i < 4; i++) {
                f32 vtxX[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
                f32 vtxY[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
                GXPosition3f32(((f32)x + (f32)w * vtxX[i]) / 640.0f, ((f32)y + (f32)h * vtxY[i]) / 480.0f, 0.0f);
                GXColor4u8(255, 255, 255, (255.0f / (f32)(j + 1)));
                GXTexCoord2f32(vtxX[i], vtxY[i]);
                GXTexCoord2f32((f32)w * (vtxX[i] - 0.5f) / (96.0f - 48.0f * level), (f32)h * (vtxY[i] - 0.5f) / (96.0f - 48.0f * level));
            }
        }
        GXPixModeSync();
        GXSetNumIndStages(0);
        GXSetTevDirect(0);
    }
}
