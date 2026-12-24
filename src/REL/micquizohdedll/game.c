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
HUMC_CONTEXTID lbl_1_bss_580;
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
f32 lbl_1_bss_388;
s32 lbl_1_bss_384;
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

void fn_1_195DC(s16 layerNo)
{
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    s32 temp5;
    void *buf;
    f32 value;
    Mtx sp3C;
    Mtx spC;
    s32 sp8;

    value = lbl_1_bss_554;
    value = value * (f32)(lbl_1_bss_544 + 2) / 6.0f;
    C_MTXOrtho(spC, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(spC, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp3C);
    GXLoadPosMtxImm(sp3C, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    temp4 = 134;
    temp3 = 34;
    temp2 = 372;
    temp = 296;
    temp4 &= 0xfffe;
    temp3 &= 0xfffe;
    temp2 &= 0xfffe;
    temp &= 0xfffe;
    temp5 = 1;
    if (lbl_1_bss_534 == 0) {
        temp4 = 0;
        temp2 = 640;
    }
    GXSetScissor(0, 0, 640, temp3 + temp);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetTexCopySrc(temp4, temp3, temp2, temp);
    GXSetTexCopyDst(temp2, temp, temp5, GX_FALSE);
    sp8 = GXGetTexBufferSize(temp2, temp, temp5, GX_FALSE, 0);
    buf = lbl_1_bss_568;
    GXCopyTex(buf, GX_FALSE);
    GXPixModeSync();
    temp4 = 134;
    temp3 = 34;
    temp2 = 372;
    temp = 296;
    temp4 &= 0xfffe;
    temp3 &= 0xfffe;
    temp2 &= 0xfffe;
    temp &= 0xfffe;
    temp5 = 6;
    GXSetScissor(0, 0, 640, temp3 + temp);
    switch (lbl_1_bss_534) {
        case 0:
            fn_1_14F00(temp4, temp3, temp2, temp, temp5, value);
            break;
        case 1:
            fn_1_15F60(temp4, temp3, temp2, temp, temp5, value);
            break;
        case 2:
            fn_1_16804(temp4, temp3, temp2, temp, temp5, value);
            break;
        case 3:
            fn_1_17478(temp4, temp3, temp2, temp, temp5, value);
            break;
        case 4:
            fn_1_187F0(temp4, temp3, temp2, temp, temp5, value);
            break;
    }
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
    GXSetZCompLoc(GX_TRUE);
}

void fn_1_19AE4(s16 layerNo)
{
    GXPixModeSync();
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
    GXSetDstAlpha(GX_TRUE, 255);
    GXSetAlphaUpdate(GX_TRUE);
}

void fn_1_19B24(s16 layerNo)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    s32 temp5;
    s32 temp7;
    f32 value;
    f32 value2;
    Mtx sp80;
    Mtx sp50;
    GXTexObj sp30;
    GXColor color = { 0, 0, 0, 0 };

    value = lbl_1_bss_554;
    C_MTXOrtho(sp50, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(sp50, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp80);
    GXLoadPosMtxImm(sp80, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetCopyClear(color, 0xffffff);
    GXSetDstAlpha(GX_FALSE, 0);
    GXSetAlphaUpdate(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    temp3 = 80;
    temp4 = 60;
    temp = 480;
    temp2 = 360;
    GXInitTexObj(&sp30, lbl_1_bss_568, temp, temp2, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp30, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp30, GX_TEXMAP0);
    if (lbl_1_bss_384 != 0) {
        s32 sp20[4] = { 0, 1, 1, 0 };
        s32 sp10[4] = { 0, 0, 1, 1 };
        if (lbl_1_bss_328 > 2) {
            value2 = (f32)((layerNo == 8) ? 255 : 0);
        } else {
            value2 = 255.0f / ((f32)(layerNo - 7) + ((lbl_1_bss_328 == 2) ? 1.0f - (f32)lbl_1_bss_32C / 50.0f : 1.0f) * ((f32)lbl_1_data_52C * ((value < 0.25f) ? 0.0f : ((value < 0.75f) ? (value - 0.25f) / 0.5f : 1.0f))));
        }
        temp5 = value2;
        temp7 = 255 - temp5;
        if (temp5 == 0) {
            return;
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_SRCALPHA, GX_LO_NOOP);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (i = 0; i < 4; i++) {
            GXPosition3f32((f32)(temp3 + temp * sp20[i]) / 640.0f, (f32)(temp4 + temp2 * sp10[i]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, temp5);
            GXTexCoord2f32(0.0f, 0.0f);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASA, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (i = 0; i < 4; i++) {
            GXPosition3f32((f32)(temp3 + temp * sp20[i]) / 640.0f, (f32)(temp4 + temp2 * sp10[i]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, temp7);
            GXTexCoord2f32((f32)sp20[i], (f32)sp10[i]);
        }
    }
    lbl_1_bss_384 = 1;
    GXPixModeSync();
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    if (lbl_1_bss_328 < 3) {
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    } else {
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    }
    GXSetTexCopySrc(temp3, temp4, temp, temp2);
    GXSetTexCopyDst(temp, temp2, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(lbl_1_bss_568, GX_TRUE);
    GXPixModeSync();
    GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
}

void fn_1_1A550(s16 layerNo)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    Mtx sp78;
    Mtx sp48;
    GXTexObj sp28;

    C_MTXOrtho(sp48, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(sp48, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp78);
    GXLoadPosMtxImm(sp78, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    temp3 = 80;
    temp4 = 60;
    temp = 480;
    temp2 = 360;
    GXInitTexObj(&sp28, lbl_1_bss_568, temp, temp2, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp28, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp28, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        s32 sp18[4] = { 0, 1, 1, 0 };
        s32 sp8[4] = { 0, 0, 1, 1 };
        GXPosition3f32((f32)(temp3 + temp * sp18[i]) / 640.0f, (f32)(temp4 + temp2 * sp8[i]) / 480.0f, 0.0f);
        GXColor4u8(255, 255, 255, 255);
        GXTexCoord2f32((f32)sp18[i], (f32)sp8[i]);
    }
}

void fn_1_1AA0C(s16 layerNo)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    Mtx sp58;
    Mtx sp28;

    temp = 80;
    temp2 = 60;
    temp3 = 480;
    temp4 = 360;
    C_MTXOrtho(sp28, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(sp28, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp58);
    GXLoadPosMtxImm(sp58, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    temp = 80;
    temp2 = 60;
    temp3 = 480;
    temp4 = 360;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        s32 sp18[4] = { 0, 1, 1, 0 };
        s32 sp8[4] = { 0, 0, 1, 1 };
        GXPosition3f32((f32)(temp + temp3 * sp18[i]) / 640.0f, (f32)(temp2 + temp4 * sp8[i]) / 480.0f, 0.0f);
        GXColor4u8(128, 128, 128, 255);
    }
}

void fn_1_1ADAC(s16 layerNo)
{
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;

    temp3 = 80;
    temp4 = 60;
    temp = 480;
    temp2 = 360;
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    if (lbl_1_bss_328 < 3) {
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    } else {
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    }
    GXSetTexCopySrc(temp3, temp4, temp, temp2);
    GXSetTexCopyDst(temp, temp2, GX_CTF_GB8, GX_FALSE);
    GXCopyTex(lbl_1_bss_564, GX_TRUE);
    GXPixModeSync();
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
}

void fn_1_1AED4(s16 layerNo)
{
}

void fn_1_1AED8(s16 layerNo)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    f32 value;
    Mtx spE8;
    Mtx spB8;
    GXTexObj sp98;
    GXTexObj sp78;

    temp3 = 80;
    temp4 = 60;
    temp = 480;
    temp2 = 360;
    value = ((lbl_1_bss_328 <= 1) ? lbl_1_bss_554 : 0.0f);
    C_MTXOrtho(spB8, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(spB8, GX_ORTHOGRAPHIC);
    PSMTXIdentity(spE8);
    GXLoadPosMtxImm(spE8, GX_PNMTX0);
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetTexCopySrc(temp3, temp4, temp, temp2);
    GXSetTexCopyDst(temp, temp2, GX_TF_RGBA8, GX_FALSE);
    GXCopyTex(lbl_1_bss_568, GX_FALSE);
    GXPixModeSync();
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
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
    GXInitTexObj(&sp78, lbl_1_bss_568, temp, temp2, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp78, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp78, GX_TEXMAP0);
    GXInitTexObj(&sp98, lbl_1_bss_564, temp, temp2, GX_TF_IA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp98, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp98, GX_TEXMAP1);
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
        f32 indMtx[2][3] = { { 0.0f, 0.5f, 0.0f }, { 0.5f, 0.0f, 0.0f } };
        indMtx[0][1] *= (0.375f - 0.2f * value) * lbl_1_data_530;
        indMtx[1][0] *= (0.375f - 0.2f * value) * lbl_1_data_530;
        indMtx[1][0] *= -1.0f;
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
        GXSetNumIndStages(1);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
        GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
        GXSetIndTexMtx(GX_ITM_0, indMtx, 1);
        GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
        GXPixModeSync();
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (i = 0; i < 4; i++) {
            f32 sp38[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
            f32 sp28[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
            GXPosition3f32(((f32)temp3 + (f32)temp * sp38[i]) / 640.0f, ((f32)temp4 + (f32)temp2 * sp28[i]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, (s32)(255.0f - 128.0f * value));
            GXTexCoord2f32(sp38[i], sp28[i]);
            GXTexCoord2f32(sp38[i], sp28[i]);
        }
    }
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
    GXInitTexObj(&sp78, lbl_1_bss_568, temp, temp2, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp78, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp78, GX_TEXMAP0);
    HuSprTexLoad(lbl_1_bss_590, 0, 0, 0, 0, 1);
    GXInitTexObj(&sp98, lbl_1_bss_564, temp, temp2, GX_TF_IA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp98, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp98, GX_TEXMAP1);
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
    GXPixModeSync();
    {
        f32 indMtx[2][3] = { { 0.0f, 0.5f, 0.0f }, { 0.5f, 0.0f, 0.0f } };
        indMtx[0][1] *= 0.5f;
        indMtx[1][0] *= 0.5f;
        indMtx[0][1] *= -1.0f;
        GXSetNumTexGens(2);
        GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
        GXSetNumIndStages(1);
        GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
        GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
        GXSetIndTexMtx(GX_ITM_0, indMtx, 1);
        GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (i = 0; i < 4; i++) {
            f32 sp18[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
            f32 sp8[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
            GXPosition3f32(((f32)temp3 + (f32)temp * sp18[i]) / 640.0f, ((f32)temp4 + (f32)temp2 * sp8[i]) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, (s32)(255.0f - 192.0f * value));
            GXTexCoord2f32(0.5f, 0.5f);
            GXTexCoord2f32(sp18[i], sp8[i]);
        }
    }
    GXPixModeSync();
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
}

void fn_1_1BD68(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 i;

    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ONE);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXSetColorUpdate(GX_FALSE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 8);
    for (i = 0; i < 8; i++) {
        f32 sp4C[8] = { -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f };
        f32 sp2C[8] = { 2.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f };
        f32 spC[8] = { -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
        GXPosition3f32(1000.0f * sp4C[i], 1000.0f * sp2C[i], 1000.0f * spC[i]);
    }
    GXSetCullMode(GX_CULL_BACK);
    GXSetColorUpdate(GX_TRUE);
}

void fn_1_1C088(HU3D_MODEL *modelP, Mtx *mtx)
{
    s32 i;
    s32 j;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    s32 temp5;
    s32 temp6;
    s32 temp7;
    s32 temp9;
    Mtx sp124;
    Mtx spF4;
    GXTexObj sp8C;

    temp5 = 80;
    temp9 = 60;
    temp = 480;
    temp2 = 360;
    temp6 = temp5 + temp / 4;
    temp7 = temp2 / 4;
    temp3 = temp / 2;
    temp4 = temp2 / 2;
    GXSetScissor(temp5, temp9, temp, temp2);
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetCopyFilter(GX_FALSE, RenderMode->sample_pattern, GX_FALSE, RenderMode->vfilter);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetColorUpdate(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    for (i = 0; i < 2; i++) {
        s32 temp8 = ((i == 0) ? 255 : 0);
        f32 sp6C[8] = { -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f };
        f32 sp4C[8] = { 2.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f };
        f32 sp2C[8] = { -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 8);
        for (j = 0; j < 8; j++) {
            GXPosition3f32(1000.0f * sp6C[j], 1000.0f * sp4C[j] + (f32)(((i == 0) ? 1 : -1) * 4), 1000.0f * sp2C[j] + (f32)(((i == 0) ? 1 : -1) * 4));
            GXColor4u8(temp8, temp8, temp8, 255);
        }
    }
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetTexCopySrc(temp5, temp9, temp, temp2);
    GXSetTexCopyDst(temp, temp2, GX_CTF_R8, GX_FALSE);
    GXCopyTex(lbl_1_bss_55C[0], GX_FALSE);
    GXSetTexCopyDst(temp / 2, temp2 / 2, GX_CTF_R8, GX_TRUE);
    GXCopyTex(lbl_1_bss_55C[1], GX_TRUE);
    GXPixModeSync();
    C_MTXOrtho(spF4, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(spF4, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp124);
    GXLoadPosMtxImm(sp124, GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetScissor(temp6, temp7, temp3, temp4);
    for (j = 0; j < 9; j++) {
        s32 spD0[9] = { 0, 1, 2, 4, -8, 0, 0, 0, 0 };
        s32 spAC[9] = { 0, 0, 0, 0, 0, 1, 2, 4, -8 };
        s32 sp1C[4] = { 0, 1, 1, 0 };
        s32 spC[4] = { 0, 0, 1, 1 };
        GXInvalidateTexAll();
        GXInitTexObj(&sp8C, lbl_1_bss_55C[1], temp3, temp4, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&sp8C, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&sp8C, GX_TEXMAP0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (i = 0; i < 4; i++) {
            GXPosition3f32(((f32)spD0[j] + (f32)(temp6 + temp3 * sp1C[i])) / 640.0f, ((f32)spAC[j] + (f32)(temp7 + temp4 * spC[i])) / 480.0f, 0.0f);
            GXColor4u8(255, 255, 255, ((j == 0) ? 255 : 128));
            GXTexCoord2f32((f32)sp1C[i], (f32)spC[i]);
        }
        GXSetTexCopySrc(temp6, temp7, temp3, temp4);
        GXSetTexCopyDst(temp3, temp4, GX_CTF_R8, GX_FALSE);
        GXCopyTex(lbl_1_bss_55C[1], GX_FALSE);
    }
    GXSetCopyFilter(RenderMode->aa, RenderMode->sample_pattern, GX_TRUE, RenderMode->vfilter);
}

void fn_1_1CB64(s16 layerNo)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    s32 temp4;
    s32 temp5;
    s32 temp6;
    Mtx sp9C;
    Mtx sp6C;
    GXTexObj sp4C;

    C_MTXOrtho(sp6C, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    GXSetProjection(sp6C, GX_ORTHOGRAPHIC);
    PSMTXIdentity(sp9C);
    GXLoadPosMtxImm(sp9C, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    temp5 = 80;
    temp6 = 60;
    temp = 480;
    temp2 = 360;
    GXInitTexObj(&sp4C, lbl_1_bss_55C[0], temp, temp2, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp4C, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp4C, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        s32 sp3C[4] = { 0, 1, 1, 0 };
        s32 sp2C[4] = { 0, 0, 1, 1 };
        s32 sp150[11][3] = { { 255, 0, 0 }, { 64, 255, 64 }, { 255, 192, 224 }, { 0, 255, 0 }, { 192, 0, 192 }, { 255, 255, 0 }, { 0, 0, 0 }, { 255, 255, 255 }, { 255, 255, 255 }, { 255, 255, 0 }, { 255, 80, 160 } };
        temp3 = ((lbl_1_bss_540 >= 11) ? 9 : lbl_1_bss_540);
        GXPosition3f32((f32)(temp5 + temp * sp3C[i]) / 640.0f, (f32)(temp6 + temp2 * sp2C[i]) / 480.0f, 0.0f);
        GXColor4u8(sp150[temp3][0], sp150[temp3][1], sp150[temp3][2], 255);
        GXTexCoord2f32((f32)sp3C[i], (f32)sp2C[i]);
    }
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ONE, GX_CC_RASC, GX_CC_TEXC);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetBlendMode(((lbl_1_bss_540 == 6) ? 3 : 1), GX_BL_ONE, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXInitTexObj(&sp4C, lbl_1_bss_55C[1], temp / 2, temp2 / 2, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&sp4C, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&sp4C, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        s32 sp1C[4] = { 0, 1, 1, 0 };
        s32 spC[4] = { 0, 0, 1, 1 };
        s32 spCC[11][3] = { { 0, 128, 128 }, { 48, 0, 24 }, { 0, 48, 8 }, { 255, 0, 255 }, { 8, 56, 0 }, { 0, 16, 64 }, { 16, 0, 32 }, { 0, 18, 18 }, { 22, 22, 22 }, { 16, 0, 64 }, { 0, 48, 20 } };
        temp4 = ((lbl_1_bss_540 >= 11) ? 9 : lbl_1_bss_540);
        GXPosition3f32((f32)(temp5 + temp * sp1C[i]) / 640.0f, (f32)(temp6 + temp2 * spC[i]) / 480.0f, 0.0f);
        GXColor4u8(spCC[temp4][0], spCC[temp4][1], spCC[temp4][2], 0);
        GXTexCoord2f32((f32)sp1C[i], (f32)spC[i]);
    }
    Hu3DZClear();
}

void fn_1_1D488(void)
{
    mqFn_B664(3);
}

HuVecF lbl_1_data_744 = { 0.0f, 0.0f, 0.0f }; /* rotation of the spinning character */
f32 lbl_1_data_750 = -128.0f; /* its height, -128 until it is chosen */
s32 lbl_1_data_754 = 127; /* volume of the effect's sound */

void fn_1_1D4AC(OMOBJ *obj)
{
    HU3D_MODEL *modelP3;
    s32 j;
    HU3D_MODEL *modelP4;
    s32 k;
    s32 i;
    f32 value;
    f32 value5;
    f32 value9;
    f32 value13;
    Mtx sp228;
    Mtx sp188;
    Mtx sp158;
    s32 spCC;
    f32 spD0;
    s32 spD4;

    if (lbl_1_bss_584 == 0 && lbl_1_bss_538 != 0 && lbl_1_data_53A != -1) {
        HU3D_MODEL *modelP = &Hu3DData[lbl_1_data_53A];
        if (lbl_1_bss_328 <= 1) {
            lbl_1_bss_388 += 0.75f;
            lbl_1_bss_388 -= (f32)((lbl_1_bss_388 >= 360.0f) ? 360 : 0);
        } else if (lbl_1_bss_328 >= 2) {
            lbl_1_bss_388 += (0.0f == lbl_1_bss_388) ? 0.0f : 2.25f * (f32)((lbl_1_bss_388 >= 180.0f) ? 1 : -1);
            lbl_1_bss_388 = ((lbl_1_bss_388 >= 360.0f || lbl_1_bss_388 < 0.0f) ? 0.0f : lbl_1_bss_388);
        }
        modelP->rot.y = lbl_1_bss_388;
        if (lbl_1_bss_538 == 2) {
            HuVecF ofs = { 0.0f, 75.0f, 22.0f };
            if (lbl_1_bss_540 == 4 || lbl_1_bss_540 == 6) {
                ofs.z = 12.0f;
            }
            PSMTXRotRad(sp228, 121, 0.017453292f * lbl_1_bss_388);
            PSMTXMultVec(sp228, &ofs, &ofs);
            for (i = 0; i < 6; i++) {
                HuVecF starPos[6] = { { 84.0f, 40.0f, 98.0f }, { 84.0f, 40.0f, 6.0f }, { 84.0f, 40.0f, -82.0f }, { -84.0f, 40.0f, 98.0f }, { -84.0f, 40.0f, 6.0f }, { -84.0f, 40.0f, -82.0f } };
                PSMTXMultVec(sp228, &starPos[i], &starPos[i]);
                Hu3DModelPosSet(lbl_1_bss_516[i], modelP->pos.x + modelP->scale.x * starPos[i].x, modelP->pos.y + modelP->scale.y * starPos[i].y, modelP->pos.z + modelP->scale.z * starPos[i].z);
                Hu3DModelRotSet(lbl_1_bss_516[i], 0.0f, lbl_1_bss_388 + (f32)((i >= 3) ? 180 : 0), 0.0f);
            }
            Hu3DModelPosSet(lbl_1_bss_24, modelP->pos.x + ofs.x * modelP->scale.x, modelP->pos.y + ofs.y * modelP->scale.y, modelP->pos.z + ofs.z * modelP->scale.z);
            Hu3DModelRotSet(lbl_1_bss_24, 0.0f, lbl_1_bss_388, 0.0f);
        }
    }
    if (lbl_1_bss_584 == 0) {
        switch (lbl_1_bss_328) {
            case 0:
                lbl_1_bss_32C++;
                break;
            case 1:
            case 2:
                lbl_1_bss_32C++;
                if (lbl_1_bss_328 == 2) {
                    if (lbl_1_bss_32C == ((lbl_1_bss_53C != 0) ? 30 : 1)) {
                        lbl_1_bss_328 = 3;
                        lbl_1_bss_32C = 0;
                        Hu3DZClearLayerSet(0);
                        if (lbl_1_bss_53C != 0) {
                            Hu3DMotionShiftSet(lbl_1_bss_24, lbl_1_bss_57E, 0.0f, 15.0f, 0x40000001);
                        }
                        Hu3DModelAttrReset(lbl_1_data_536, 0x40000002);
                        if (lbl_1_bss_53C != 0 && lbl_1_bss_414[6].unk0 < 3) {
                            lbl_1_bss_414[6].unk0++;
                        }
                    }
                }
                break;
            case 3:
                lbl_1_bss_32C++;
                if (lbl_1_bss_32C == 1) {
                    (void)obj;
                }
                if ((lbl_1_bss_53C == 0 && lbl_1_bss_538 == 0) || lbl_1_bss_53C != 0 && lbl_1_bss_32C >= 20 || lbl_1_bss_538 != 0 && 0.0f == lbl_1_bss_388) {
                    lbl_1_bss_328 = 4;
                    lbl_1_bss_32C = 0;
                }
                break;
            case 4:
                lbl_1_bss_32C++;
                if (lbl_1_bss_33C[0] == 0 || lbl_1_bss_538 != 0 && lbl_1_bss_32C >= 60) {
                    lbl_1_bss_328 = 5;
                    lbl_1_bss_32C = 0;
                } else if (lbl_1_bss_538 == 0) {
                    if (lbl_1_bss_32C == 10) {
                        if (lbl_1_bss_328 == 3) {
                            lbl_1_bss_328 = 4;
                        }
                        Hu3DMotionShiftSet(lbl_1_bss_24, lbl_1_bss_578, 0.0f, 7.0f, 0);
                        CharFXPlay(lbl_1_bss_540, 579);
                    }
                    if (lbl_1_bss_32C == 70) {
                        Hu3DMotionShiftSet(lbl_1_bss_24, lbl_1_bss_57E, 0.0f, 20.0f, 0x40000001);
                    }
                    if (lbl_1_bss_32C == 80) {
                        lbl_1_bss_328 = 5;
                        lbl_1_bss_32C = 0;
                    }
                }
                break;
            case 5:
                lbl_1_bss_32C++;
                break;
        }
    }
    if (lbl_1_bss_584 == 1) {
        f32 sp1F0[14] = { 150.0f, 170.0f, 172.0f, 150.0f, 154.0f, 164.0f, 210.0f, 120.0f, 150.0f, 115.0f, 120.0f, 115.0f, 115.0f, 115.0f };
        f32 sp1B8[14] = { 150.0f, 170.0f, 188.0f, 155.0f, 160.0f, 180.0f, 190.0f, 145.0f, 170.0f, 160.0f, 145.0f, 160.0f, 160.0f, 160.0f };
        value9 = lbl_1_bss_554;
        value9 = value9 * (f32)(lbl_1_bss_544 + 2) / 6.0f;
        lbl_1_data_750 = ((lbl_1_bss_328 == 0 && -128.0f == lbl_1_data_750) ? (f32)(((lbl_1_bss_540 == 9) ? 10 : 0) + rand8() % 16) : lbl_1_data_750);
        switch (lbl_1_bss_328) {
            case 0:
            case 1:
            case 2:
                lbl_1_bss_32C++;
                if (lbl_1_bss_328 == 2 && lbl_1_bss_32C == 1) {
                    spD4 = ((lbl_1_bss_33C[0] != 0) ? lbl_1_bss_57E : lbl_1_bss_57A);
                    Hu3DMotionShiftSet(lbl_1_bss_24, spD4, 0.0f, 50.0f, 0x40000001);
                    for (j = 0; j < lbl_1_data_52C; j++) {
                        Hu3DMotionShiftSet(lbl_1_bss_570[j], spD4, 0.0f, 50.0f, 0x40000001);
                    }
                }
                for (j = 0; j < lbl_1_data_52C + 1; j++) {
                    HU3D_MODEL *modelP2 = &Hu3DData[((j == lbl_1_data_52C) ? lbl_1_bss_24 : lbl_1_bss_570[j])];
                    HuVecF pos = { 0.0f, -60.0f, 0.0f };
                    HuVecF base = { 0.0f, -60.0f, 0.0f };
                    value13 = 1.125f * (150.0f / sp1B8[lbl_1_bss_540]);
                    value5 = ((lbl_1_bss_328 == 2) ? (f32)lbl_1_bss_32C / 50.0f : 1.0f);
                    spD0 = lbl_1_data_744.z;
                    value5 = 1.0f - 0.5f * value5;
                    modelP2->scale.x = modelP2->scale.y = modelP2->scale.z = value13;
                    pos.y = base.y = value13 * (-sp1F0[lbl_1_bss_540] / 2.0f);
                    pos.z = base.z = (lbl_1_bss_540 == 9) ? 10 : 0;
                    if (lbl_1_bss_328 <= 1) {
                        lbl_1_data_744.x += 0.0f / (f32)(lbl_1_data_52C + 1);
                        lbl_1_data_744.y += 111.0f * value9 / (f32)(lbl_1_data_52C + 1);
                        lbl_1_data_744.z += 83.0f * value9 / (f32)(lbl_1_data_52C + 1);
                        if (lbl_1_bss_554 > 0.04f && (s32)(10.0f + spD0) / 360 != (s32)(10.0f + lbl_1_data_744.z) / 360 && (lbl_1_bss_38C[0] != 1 || lbl_1_bss_588 == 5 || lbl_1_bss_588 == 2)) {
                            lbl_1_bss_414[5].unk1C = HuAudFXPlay(1309);
                        }
                        if (lbl_1_bss_414[5].unk1C != -1 && HuAudFXStatusGet(lbl_1_bss_414[5].unk1C) == 2) {
                            HuAudFXPitchSet(lbl_1_bss_414[5].unk1C, (s32)(-1250.0f * (1.0f - value9)));
                        }
                    } else if (lbl_1_bss_328 == 2 && j == 0) {
                        while (lbl_1_data_744.x < -180.0f || lbl_1_data_744.x >= 180.0f) {
                            lbl_1_data_744.x += (f32)((lbl_1_data_744.x < -180.0f) ? 360 : ((lbl_1_data_744.x > 180.0f) ? -360 : 0));
                        }
                        while (lbl_1_data_744.y < -180.0f || lbl_1_data_744.y >= 180.0f) {
                            lbl_1_data_744.y += (f32)((lbl_1_data_744.y < -180.0f) ? 360 : ((lbl_1_data_744.y > 180.0f) ? -360 : 0));
                        }
                        while (lbl_1_data_744.z < -180.0f || lbl_1_data_744.z >= 180.0f) {
                            lbl_1_data_744.z += (f32)((lbl_1_data_744.z < -180.0f) ? 360 : ((lbl_1_data_744.z > 180.0f) ? -360 : 0));
                        }
                        lbl_1_data_744.x *= value5;
                        lbl_1_data_744.y *= value5;
                        lbl_1_data_744.z *= value5;
                        lbl_1_data_750 *= value5;
                    }
                    PSMTXIdentity(sp188);
                    PSMTXRotRad(sp158, 120, 0.017453292f * lbl_1_data_744.x);
                    PSMTXConcat(sp158, sp188, sp188);
                    PSMTXRotRad(sp158, 121, 0.017453292f * lbl_1_data_744.y);
                    PSMTXConcat(sp158, sp188, sp188);
                    PSMTXRotRad(sp158, 122, 0.017453292f * lbl_1_data_744.z);
                    PSMTXConcat(sp158, sp188, sp188);
                    PSMTXMultVec(sp188, &pos, &pos);
                    modelP2->rot.x = lbl_1_data_744.x;
                    modelP2->rot.y = lbl_1_data_744.y;
                    modelP2->rot.z = lbl_1_data_744.z;
                    modelP2->pos.x = pos.x;
                    modelP2->pos.y = lbl_1_data_750 + (pos.y - base.y);
                    modelP2->pos.z = 90.0f + (pos.z - base.z);
                }
                if (lbl_1_bss_328 == 2 && (f32)lbl_1_bss_32C >= 50.0f) {
                    lbl_1_bss_328 = 3;
                    lbl_1_bss_32C = 0;
                    for (j = 0; j < lbl_1_data_52C; j++) {
                        Hu3DModelAttrSet(lbl_1_bss_570[j], 1);
                    }
                    Hu3DModelAttrReset(lbl_1_bss_570[0], 1);
                    fn_1_129A8(lbl_1_bss_24, 0);
                    if (lbl_1_bss_534 == 0) {
                        for (j = 0; j < lbl_1_data_52C + 1; j++) {
                            Hu3DCameraLayerHookReset(1, j);
                            Hu3DCameraLayerHookReset(1, j + 8);
                        }
                        Hu3DCameraLayerHookSet(1, 0, fn_1_19AE4);
                        Hu3DCameraLayerHookSet(1, 8, fn_1_19B24);
                        Hu3DCameraLayerHookReset(1, 14);
                        Hu3DCameraLayerHookSet(1, 13, fn_1_1A550);
                    }
                    Hu3DModelLayerSet(lbl_1_bss_570[0], 0);
                    Hu3DModelLayerSet(lbl_1_data_534, 4);
                    Hu3DZClearLayerSet(5);
                    Hu3DModelLayerSet(lbl_1_bss_24, 6);
                    Hu3DModelLayerSet(lbl_1_bss_56E, 5);
                    Hu3DModelRotSet(lbl_1_bss_56E, (f32)((lbl_1_bss_33C[0] != 0) ? -8 : 20), 8.0f, 0.0f);
                    Hu3DModelRotSet(lbl_1_bss_56C, (f32)((lbl_1_bss_33C[0] != 0) ? -8 : 20), 8.0f, 0.0f);
                    Hu3DCameraLayerHookSet(1, 14, fn_1_1CB64);
                    Hu3DModelAttrReset(lbl_1_bss_56E, 1);
                    Hu3DModelAttrReset(lbl_1_bss_56C, 1);
                    modelP4 = &Hu3DData[lbl_1_bss_24];
                    Hu3DModelPosSet(lbl_1_bss_570[0], modelP4->pos.x, modelP4->pos.y, modelP4->pos.z);
                    Hu3DModelPosSet(lbl_1_bss_56E, modelP4->pos.x, modelP4->pos.y, 200.0f + modelP4->pos.z);
                    Hu3DModelPosSet(lbl_1_bss_56C, modelP4->pos.x, modelP4->pos.y, 200.0f + modelP4->pos.z);
                }
                break;
            case 3:
            case 4:
                lbl_1_bss_32C++;
                modelP3 = &Hu3DData[lbl_1_bss_24];
                if (lbl_1_bss_33C[0] != 0) {
                    Hu3DModelPosSet(lbl_1_bss_56E, modelP3->pos.x, modelP3->pos.y, modelP3->pos.z - 1.25f * (f32)(lbl_1_bss_32C - 75));
                    Hu3DModelPosSet(lbl_1_bss_56C, modelP3->pos.x, modelP3->pos.y, modelP3->pos.z - 1.25f * (f32)(lbl_1_bss_32C - 75));
                } else {
                    Hu3DModelPosSet(lbl_1_bss_56E, modelP3->pos.x, 30.0f + (modelP3->pos.y - 1000.0f) - 2.5f * (f32)(lbl_1_bss_32C - 75), modelP3->pos.z - 200.0f);
                    Hu3DModelPosSet(lbl_1_bss_56C, modelP3->pos.x, 30.0f + (modelP3->pos.y - 1000.0f) - 2.5f * (f32)(lbl_1_bss_32C - 75), modelP3->pos.z - 200.0f);
                }
                if (lbl_1_bss_32C == 10 && lbl_1_bss_414[7].unk0 < 3) {
                    lbl_1_bss_414[7].unk0++;
                }
                if (lbl_1_bss_32C >= 25 && lbl_1_bss_32C <= 125) {
                    Hu3DModelShadowSet(lbl_1_bss_24);
                    Hu3DShadowTPLvlSet(0.3f * (f32)(lbl_1_bss_32C - 25) / 100.0f);
                }
                if (lbl_1_bss_32C == 100 && lbl_1_bss_328 == 3) {
                    lbl_1_bss_328 = 4;
                    if (lbl_1_bss_33C[0] == 0) {
                        lbl_1_bss_32C = 200;
                    } else {
                        Hu3DMotionShiftSet(lbl_1_bss_24, lbl_1_bss_578, 0.0f, 7.0f, 0);
                        Hu3DMotionShiftSet(lbl_1_bss_570[0], lbl_1_bss_578, 0.0f, 7.0f, 0);
                        CharFXPlay(lbl_1_bss_540, 579);
                    }
                }
                if (lbl_1_bss_32C == 160) {
                    Hu3DMotionShiftSet(lbl_1_bss_24, lbl_1_bss_57E, 0.0f, 20.0f, 0x40000001);
                    Hu3DMotionShiftSet(lbl_1_bss_570[0], lbl_1_bss_57E, 0.0f, 20.0f, 0x40000001);
                }
                if (lbl_1_bss_32C >= 160) {
                    lbl_1_bss_328 = 5;
                    fn_1_129A8(lbl_1_bss_570[0], 0);
                    Hu3DModelAttrSet(lbl_1_bss_570[0], 1);
                    Hu3DModelAttrSet(lbl_1_bss_56E, 1);
                    Hu3DModelAttrSet(lbl_1_bss_56C, 1);
                    Hu3DCameraLayerHookReset(1, 14);
                    if (lbl_1_bss_534 == 1) {
                        Hu3DCameraLayerHookReset(1, 0);
                        Hu3DCameraLayerHookReset(1, 8);
                        Hu3DCameraLayerHookReset(1, 4);
                        Hu3DCameraLayerHookReset(1, 12);
                    }
                }
                break;
            case 5:
                lbl_1_bss_32C++;
                break;
        }
    }
    lbl_1_bss_38C[0] = mqFn_11198();
    if (lbl_1_bss_584 == 0 && lbl_1_bss_414[lbl_1_bss_534].unk1C != -1) {
        lbl_1_data_754 += (lbl_1_bss_38C[0] == 1 && lbl_1_bss_588 != 5 && lbl_1_bss_588 != 4 && lbl_1_bss_588 != 2) ? -48 : 12;
        lbl_1_data_754 = ((lbl_1_data_754 < 0) ? 0 : ((lbl_1_data_754 > 127) ? 127 : lbl_1_data_754));
        HuAudFXVolSet(lbl_1_bss_414[lbl_1_bss_534].unk1C, lbl_1_data_754);
    }
    if (lbl_1_bss_588 < 5) {
        fn_1_12A84(mqFn_9160());
        if (0.0f == mqFn_9160() && lbl_1_bss_414[lbl_1_bss_534].unk1C != -1) {
            HuAudFXStop(lbl_1_bss_414[lbl_1_bss_534].unk1C);
        }
    }
    switch (lbl_1_bss_588) {
        case 0:
            if (mqFn_931C() == 0) {
                mqFn_1CD0(0);
                mqFn_1BAC(0x1e0000, 1, 0);
            } else {
                mqFn_1CD0(3);
                mqFn_1BAC(0x1e0028, 1, 3);
            }
            mqFn_1DF0();
            lbl_1_bss_514 = GameMesCreate(2, 0);
            lbl_1_bss_588 = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_514)) {
                lbl_1_bss_588 = 2;
                mqFn_123C();
                lbl_1_bss_58C = 0.0f;
                if (lbl_1_bss_584 == 0 && lbl_1_bss_414[lbl_1_bss_534].unk0 < 3) {
                    lbl_1_bss_414[lbl_1_bss_534].unk0++;
                }
            }
            break;
        case 2:
            lbl_1_bss_58C += 1.0f;
            k = (s32)(4.0f * lbl_1_bss_58C);
            Hu3DModelPosSet(lbl_1_bss_524, (f32)-k, 0.0f, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_522, (f32)k, 0.0f, 0.0f);
            if (lbl_1_bss_330 != 0) {
                k = 145;
            }
            if (k >= 145) {
                Hu3DModelPosSet(lbl_1_bss_524, -145.0f, 0.0f, 0.0f);
                Hu3DModelPosSet(lbl_1_bss_522, 145.0f, 0.0f, 0.0f);
                lbl_1_bss_588 = 3;
                if (lbl_1_bss_584 == 0) {
                    lbl_1_bss_328 = 1;
                    lbl_1_bss_32C = 0;
                    lbl_1_bss_58C = 0.0f;
                }
            }
            break;
        case 3:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_588 = 5;
                lbl_1_bss_33C[0] = ((mqFn_1294() == 3) ? 1 : 0);
                lbl_1_bss_58C = 0.0f;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_550 = ((lbl_1_bss_584 == 0) ? 300 : 120);
                lbl_1_bss_588 = 4;
                lbl_1_bss_58C = 0.0f;
            }
            break;
        case 4:
            lbl_1_bss_58C += 1.0f;
            lbl_1_bss_550 -= lbl_1_bss_550 > 0;
            if (lbl_1_bss_550 <= 0) {
                lbl_1_bss_588 = 3;
                lbl_1_bss_58C = 0.0f;
                lbl_1_bss_550 = 0;
                mqFn_1250();
            }
            break;
        case 5:
            value = mqFn_9160();
            value -= lbl_1_bss_58C / 120.0f;
            value = ((value < 0.0f) ? 0.0f : value);
            fn_1_12A84(value);
            if (value <= 0.0f && lbl_1_bss_414[lbl_1_bss_534].unk1C != -1) {
                HuAudFXStop(lbl_1_bss_414[lbl_1_bss_534].unk1C);
            }
            if (lbl_1_bss_328 < 2 && value <= 0.0f) {
                lbl_1_bss_328 = 2;
                lbl_1_bss_32C = 0;
            }
            if (lbl_1_bss_58C >= (f32)(((lbl_1_bss_584 == 1) ? 0 : ((lbl_1_bss_33C[0] != 0) ? -2 : 1)) * 30 + 60) && lbl_1_bss_328 > 3 && value <= 0.0f) {
                lbl_1_bss_588 = 6;
                lbl_1_bss_58C = 0.0f;
            } else {
                lbl_1_bss_58C += 1.0f;
            }
            break;
        case 6:
            fn_1_12A84(0.0f);
            if (lbl_1_bss_414[lbl_1_bss_534].unk1C != -1) {
                HuAudFXStop(lbl_1_bss_414[lbl_1_bss_534].unk1C);
            }
            if (lbl_1_bss_58C >= 60.0f && lbl_1_bss_328 > 4) {
                lbl_1_bss_588 = 7;
                if (lbl_1_data_4BC != -1) {
                    HuAudSStreamFadeOut(lbl_1_data_4BC, 500);
                    lbl_1_data_4BC = -1;
                }
                WipeCreate(2, 0, 20);
                lbl_1_bss_58C = 0.0f;
            } else {
                lbl_1_bss_58C += (f32)(lbl_1_bss_328 == 5);
            }
            break;
        case 7:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                omOvlReturnEx(1, 1);
            }
            break;
    }
    for (k = 0; k < 8; k++) {
        s32 sp138[8] = { 1303, 1304, 1305, 1306, 1307, 1309, 1310, 1312 };
        if (lbl_1_bss_414[k].unk0 > 1) {
            lbl_1_bss_414[k].unk0 = 1;
        }
        if (lbl_1_bss_414[k].unk0 > 0) {
            if (sp138[k] != -1) {
                spCC = HuAudFXPlay(sp138[k]);
                lbl_1_bss_414[k].unk1C = spCC;
            }
            lbl_1_bss_414[k].unk0--;
        }
    }
}

s32 fn_1_2086C(s32 padNo)
{
    s32 temp;
    s32 temp2;

    HuMCSelWinItemRandSet(0x210001, 11, lbl_1_bss_540, 11, padNo);
    HuMCListenerMQCreate(lbl_1_bss_580, 0, padNo);
    HuMCListenerMQMaxTimeSet(30.0f);
    HuMCListenerMQWait();
    lbl_1_bss_1C = HuMCCurResponseGet();
    HuMCListenerMQKill();
    if (lbl_1_bss_1C->result == 0) {
        temp = lbl_1_bss_1C->val;
    } else if (lbl_1_bss_1C->result == -1) {
        OSReport("HUMC_RESULT_EMPTY\n");
    } else if (lbl_1_bss_1C->result == -2) {
        OSReport("HUMC_RESULT_ERROR\n");
    } else if (lbl_1_bss_1C->result == -3) {
        mqFn_E8A4(0);
        return -1;
    }
    temp2 = fn_1_760(temp - 1, lbl_1_bss_540);
    return temp2;
}
