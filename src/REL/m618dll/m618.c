/* @@HEAD@@ */
#include "game/actman.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/process.h"

typedef struct M618PlayerWork_s {
    MGPLAYER *playerP; /* 0x00 */
    s32 unk4;          /* 0x04 */
    s32 state;         /* 0x08 */
    u8 unkC[0x2C];     /* 0x0C */
    float unk38;       /* 0x38 */
    u8 unk3C[8];       /* 0x3C */
    s32 jump;          /* 0x44 */
    s32 jumpTime;      /* 0x48 */
    u8 unk4C[4];       /* 0x4C */
    HuVecF liftPos;    /* 0x50 */
    s32 floor;         /* 0x5C */
    u8 unk60[8];       /* 0x60 */
} M618PLAYERWORK;

typedef struct M618ComWork_s {
    s32 level;    /* 0x00 */
    s32 inRange;  /* 0x04 */
    s32 passNum;  /* 0x08 */
    s32 passMax;  /* 0x0C */
    s32 stkX;     /* 0x10 */
    s32 stkY;     /* 0x14 */
    s32 btnDown;  /* 0x18 */
    s32 btn;      /* 0x1C */
    s32 stkSpeed; /* 0x20 */
} M618COMWORK;

typedef struct M618LiftWork_s {
    HU3D_MODELID modelId; /* 0x00 */
    HU3D_MODELID unk2;    /* 0x02 */
    float posY;           /* 0x04 */
    s32 unk8;             /* 0x08 */
} M618LIFTWORK;

#define comWork lbl_1_bss_84
#define playerWork lbl_1_bss_114
#define liftWork lbl_1_bss_30C
#define floorPos lbl_1_data_48

s32 lbl_1_bss_54C;
float lbl_1_bss_4C8;
M618LIFTWORK lbl_1_bss_30C[37];
HU3D_MODELID lbl_1_bss_2F4[4][3];
HU3D_MODELID lbl_1_bss_2CC[4][5];
HU3D_MODELID lbl_1_bss_2BC[4][2];
HU3D_MODELID lbl_1_bss_2B4[2][2];
M618PLAYERWORK lbl_1_bss_114[4];
M618COMWORK lbl_1_bss_84[4];

s32 lbl_1_data_28[4] = { 1, 2, 4, 8 };
HuVec2f lbl_1_data_48[4] = {
    { 0, 0 },
    { 3208.011f, 0 },
    { 4346.368f, 1672.923f },
    { 996.3938f, 3609.709f }
};

/* @@PART1@@ */
/* @@PART2@@ */
/* No player is on floor (0 to 3) */
#define M618_FLOOR_EMPTY(floorNo) \
    (playerWork[0].floor != (floorNo) && playerWork[1].floor != (floorNo) \
        && playerWork[2].floor != (floorNo) && playerWork[3].floor != (floorNo))
/* No player on the floor is falling back to the one below */
#define M618_FLOOR_NOFALL(floorNo) \
    ((playerWork[0].floor != (floorNo) || playerWork[0].state != 3) \
        && (playerWork[1].floor != (floorNo) || playerWork[1].state != 3) \
        && (playerWork[2].floor != (floorNo) || playerWork[2].state != 3) \
        && (playerWork[3].floor != (floorNo) || playerWork[3].state != 3))

/* A value by COM level */
#define M618_COM_SELECT(no, easy, normal, hard, expert) \
    (comWork[no].level == 0 ? (easy) : comWork[no].level == 1 ? (normal) : comWork[no].level == 2 ? (hard) : (expert))
/* TRUE rate times in 100 */
#define M618_RATE(rate) (frandmod(100) < (rate) ? TRUE : FALSE)
/* TRUE when the COM makes a mistake */
#define M618_COM_RATE(no) \
    M618_COM_SELECT(no, M618_RATE(50), M618_RATE(35), M618_RATE(20), M618_RATE(5))
#define M618_COM_RATE_LAND(no) \
    M618_COM_SELECT(no, M618_RATE(50), M618_RATE(35), M618_RATE(20), !M618_RATE(5))

void fn_1_C450(M618COMWORK *comP, s32 stkX, s32 stkY, s32 btnDown, s32 btn);

void fn_1_6298(void)
{
    s32 i;

    Hu3DMotionSpeedSet(liftWork[3].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[4].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[8].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[9].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[10].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[11].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[12].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[15].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[16].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[17].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[18].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[19].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[20].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[21].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[22].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[23].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[24].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[25].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[26].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[27].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[31].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[32].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[33].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[34].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[35].modelId, 0);
    Hu3DMotionSpeedSet(liftWork[36].modelId, 0);
    for (i = 0; i < 4; i++) {
        if (i == 1 || i == 3) {
            Hu3DMotionSpeedSet(lbl_1_bss_2B4[i == 1 ? 0 : 1][0], 0);
            Hu3DMotionSpeedSet(lbl_1_bss_2B4[i == 1 ? 0 : 1][1], 0);
        }
        Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][0], 0);
        if (i > 0) {
            Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][1], 0);
            if (i != 3) {
                Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][2], 0);
                Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][3], 0);
            }
        }
        if (i == 2) {
            Hu3DMotionSpeedSet(lbl_1_bss_2CC[i][4], 0);
        }
    }
}

void fn_1_6704(s32 no)
{
    HuVecF pos;
    HuVecF rot;

    Hu3DMotionCalc(liftWork[no].modelId);
    switch (no) {
        case 0:
        case 1:
        case 2:
            Hu3DModelPosGet(liftWork[no].modelId, &pos);
            break;
        case 3:
            Hu3DModelObjPosGet(liftWork[no].modelId, "1st_lift01", &pos);
            break;
        case 4:
            Hu3DModelObjPosGet(liftWork[no].modelId, "1st_lift02", &pos);
            break;
        case 5:
        case 6:
        case 7:
        case 8:
            Hu3DModelPosGet(liftWork[no].modelId, &pos);
            break;
        case 9:
            Hu3DModelObjPosGet(liftWork[no].modelId, "2st_lift01", &pos);
            break;
        case 10:
            Hu3DModelObjPosGet(liftWork[no].modelId, "2st_lift02", &pos);
            break;
        case 11:
            Hu3DModelObjPosGet(liftWork[no].modelId, "2st_lift03", &pos);
            break;
        case 12:
            Hu3DModelObjPosGet(liftWork[no].modelId, "2st_lift04", &pos);
            break;
        case 13:
        case 14:
            Hu3DModelPosGet(liftWork[no].modelId, &pos);
            break;
        case 15:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_a00", &pos);
            break;
        case 16:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_a01", &pos);
            break;
        case 17:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_a02", &pos);
            break;
        case 18:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_b00", &pos);
            break;
        case 19:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_b01", &pos);
            break;
        case 20:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_b02", &pos);
            break;
        case 21:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_b03", &pos);
            break;
        case 22:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_c00", &pos);
            break;
        case 23:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_c01", &pos);
            break;
        case 24:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_c02", &pos);
            break;
        case 25:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_c03", &pos);
            break;
        case 26:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_d00", &pos);
            break;
        case 27:
            Hu3DModelObjPosGet(liftWork[no].modelId, "3st_lift_d01", &pos);
            break;
        case 28:
        case 29:
        case 30:
        case 31:
            Hu3DModelPosGet(liftWork[no].modelId, &pos);
            break;
        case 32:
            Hu3DModelObjPosGet(liftWork[no].modelId, "4st_lift00", &pos);
            break;
        case 33:
            Hu3DModelObjPosGet(liftWork[no].modelId, "4st_lift01", &pos);
            break;
        case 34:
            Hu3DModelObjPosGet(liftWork[no].modelId, "4st_lift02", &pos);
            break;
        case 35:
            Hu3DModelObjPosGet(liftWork[no].modelId, "4st_lift03", &pos);
            break;
        case 36:
            Hu3DModelObjPosGet(liftWork[no].modelId, "4st_lift04", &pos);
            break;
    }
    Hu3DModelPosSetV(liftWork[no].unk2, &pos);
    liftWork[no].posY = pos.y;
    Hu3DModelRotGet(liftWork[no].modelId, &rot);
    Hu3DModelRotSetV(liftWork[no].unk2, &rot);
}

void fn_1_6C0C(void)
{
    s32 i;

    for (i = 0; i < 37; i++) {
        if (i >= 0 && i <= 4) {
            if (M618_FLOOR_EMPTY(0)) {
                if (M618_FLOOR_NOFALL(1)) {
                    Hu3DModelAttrSet(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
                }
            } else {
                Hu3DModelAttrReset(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
            }
        } else if (i >= 5 && i <= 12) {
            if (M618_FLOOR_EMPTY(1)) {
                if (M618_FLOOR_NOFALL(2)) {
                    Hu3DModelAttrSet(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
                }
            } else {
                Hu3DModelAttrReset(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
            }
        } else if (i >= 13 && i <= 27) {
            if (M618_FLOOR_EMPTY(2)) {
                if (M618_FLOOR_NOFALL(3)) {
                    Hu3DModelAttrSet(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
                }
            } else {
                Hu3DModelAttrReset(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
            }
        } else if (i >= 28 && i <= 36) {
            if (M618_FLOOR_EMPTY(3)) {
                Hu3DModelAttrSet(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrReset(liftWork[i].modelId, HU3D_ATTR_DISPOFF);
            }
        }
    }
    if (M618_FLOOR_EMPTY(0)) {
        if (M618_FLOOR_NOFALL(1)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[0][1], HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[0][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(3);
        fn_1_6704(4);
    }
    if (M618_FLOOR_EMPTY(1)) {
        if (M618_FLOOR_NOFALL(2)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[1][3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[1][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[1][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2B4[0][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2B4[0][1], HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[1][3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[1][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[0][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[0][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(9);
        fn_1_6704(10);
        fn_1_6704(11);
        fn_1_6704(12);
    }
    if (M618_FLOOR_EMPTY(2)) {
        if (M618_FLOOR_NOFALL(3)) {
            Hu3DModelAttrSet(lbl_1_bss_2F4[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2F4[2][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][1], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][2], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][3], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2CC[2][4], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[2][0], HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(lbl_1_bss_2BC[2][1], HU3D_ATTR_DISPOFF);
        }
    } else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[2][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][3], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[2][4], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[2][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[2][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(15);
        fn_1_6704(16);
        fn_1_6704(17);
        fn_1_6704(18);
        fn_1_6704(19);
        fn_1_6704(20);
        fn_1_6704(21);
        fn_1_6704(22);
        fn_1_6704(23);
        fn_1_6704(24);
        fn_1_6704(25);
        fn_1_6704(26);
        fn_1_6704(27);
    }
    if (M618_FLOOR_EMPTY(3)) {
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2F4[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2CC[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2BC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2B4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_2B4[1][1], HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2F4[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2CC[3][2], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2BC[3][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[1][0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_2B4[1][1], HU3D_ATTR_DISPOFF);
        fn_1_6704(32);
        fn_1_6704(33);
        fn_1_6704(34);
        fn_1_6704(35);
        fn_1_6704(36);
    }
    HuPrcVSleep();
}

void fn_1_796C(s32 no)
{
    float x;
    float y;
    s32 marginX = 2;
    s32 marginY = 2;
    s32 marginW = marginX * 2;
    s32 marginH = marginY * 2;
    s32 i;
    float vpX[2];
    float vpY[2];

    for (i = 0; i < 4; i++) {
        if (no == 0) {
            x = 320 + 5.3333335f * lbl_1_bss_4C8;
            y = 240 + 4 * lbl_1_bss_4C8;
        } else if (no == 1) {
            x = 320 - 5.3333335f * lbl_1_bss_4C8;
            y = 240 + 4 * lbl_1_bss_4C8;
        } else if (no == 2) {
            x = 320 + 5.3333335f * lbl_1_bss_4C8;
            y = 240 - 4 * lbl_1_bss_4C8;
        } else if (no == 3) {
            x = 320 - 5.3333335f * lbl_1_bss_4C8;
            y = 240 - 4 * lbl_1_bss_4C8;
        } else {
            x = 640 - 5.3333335f * lbl_1_bss_4C8;
            y = 480 - 4 * lbl_1_bss_4C8;
        }
        if (lbl_1_data_28[i] == 1) {
            vpX[0] = 0;
            vpY[0] = 0;
            vpX[1] = 16 + x;
            vpY[1] = 40 + y;
            Hu3DCameraScissorSet(lbl_1_data_28[0], marginX, marginY, x - marginW, y - marginH);
        } else if (lbl_1_data_28[i] == 2) {
            vpX[0] = x - 16;
            vpY[0] = 0;
            vpX[1] = 16 + (640 - x);
            vpY[1] = 40 + y;
            Hu3DCameraScissorSet(lbl_1_data_28[1], x + marginX, marginY, 640 - x - marginW, y - marginH);
        } else if (lbl_1_data_28[i] == 4) {
            vpX[0] = 0;
            vpY[0] = y - 40;
            vpX[1] = 16 + x;
            vpY[1] = 40 + (480 - y);
            Hu3DCameraScissorSet(lbl_1_data_28[2], marginX, y + marginY, x - marginW, 480 - y - marginH);
        } else if (lbl_1_data_28[i] == 8) {
            vpX[0] = x - 16;
            vpY[0] = y - 40;
            vpX[1] = 16 + (640 - x);
            vpY[1] = 40 + (480 - y);
            Hu3DCameraScissorSet(lbl_1_data_28[3], x + marginX, y + marginY, 640 - x - marginW, 480 - y - marginH);
        }
        Hu3DCameraPerspectiveSet(lbl_1_data_28[i], 10, 20, 30000, 1.2f);
        Hu3DCameraViewportSet(lbl_1_data_28[i], vpX[0], vpY[0], vpX[1], vpY[1], 0, 1);
    }
    if (++lbl_1_bss_4C8 > 60) {
        lbl_1_bss_4C8 = 60;
    }
}

void fn_1_8180(s32 no)
{
    HuVecF diff;
    HuVecF pos;
    HuVecF objPos;
    HuVecF objPos2;
    HuVecF jumpPos;
    s32 unused = 0;
    float limit;
    float dist;

    pos = playerWork[no].playerP->actor->pos;
    if (playerWork[no].playerP->actor->colGroundAttr & 0x407F) {
        fn_1_C450(&comWork[no], 0, 0, 0, 0);
        playerWork[no].jump = 0;
        switch (playerWork[no].playerP->actor->colMesh) {
            case 0:
                limit = 350 + floorPos[playerWork[no].floor].x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                    Hu3DModelObjPosGet(liftWork[3].modelId, "1st_lift01", &playerWork[no].liftPos);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    Hu3DModelObjPosGet(liftWork[3].modelId, "1st_lift01", &objPos);
                    objPos.y = objPos.z = 0;
                    pos.y = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 500 && objPos.x < playerWork[no].liftPos.x) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            playerWork[no].jump = 1;
                            playerWork[no].jumpTime = 18;
                            playerWork[no].jumpTime = M618_COM_SELECT(no,
                                frandmod(100) < 50 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 35 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 20 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 5 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime);
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                    playerWork[no].liftPos = objPos;
                }
                break;

            case 3:
                if (--playerWork[no].jumpTime > 0) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[1].modelId, "1st_middle", &objPos);
                    objPos.y = objPos.z = 0;
                    pos.y = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 450) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], 14, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], 56, 0, 256, 0);
                        }
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 1:
                Hu3DModelObjPosGet(liftWork[1].modelId, "1st_middle", &objPos);
                limit = 100 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    Hu3DModelObjPosGet(liftWork[4].modelId, "1st_lift02", &objPos);
                    if (pos.y < 100 + objPos.y && pos.y > objPos.y - 100) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            playerWork[no].jump = 1;
                            playerWork[no].jumpTime = 10;
                            playerWork[no].jumpTime = M618_COM_SELECT(no,
                                frandmod(100) < 50 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 35 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 20 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime,
                                frandmod(100) < 5 ? playerWork[no].jumpTime + 5 : playerWork[no].jumpTime);
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 4:
                if (--playerWork[no].jumpTime > 0) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&comWork[no], 14, 0, 256, 0);
                    } else {
                        fn_1_C450(&comWork[no], 56, 0, 256, 0);
                    }
                    playerWork[no].jump = 1;
                }
                break;

            case 2:
                fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                break;

            case 5:
                limit = 350 + floorPos[playerWork[no].floor].x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    Hu3DModelObjPosGet(liftWork[9].modelId, "2st_lift01", &objPos);
                    if (pos.y < 100 + objPos.y && pos.y > objPos.y - 100) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            playerWork[no].jump = 1;
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 9:
                Hu3DModelObjPosGet(liftWork[9].modelId, "2st_lift01", &objPos);
                limit = 80 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    if (pos.y > 270) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&comWork[no], 28, 0, 256, 0);
                            } else {
                                fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            }
                            playerWork[no].jump = 1;
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 10:
                Hu3DModelObjPosGet(liftWork[10].modelId, "2st_lift02", &objPos);
                limit = 80 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    if (pos.y > -50) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&comWork[no], 28, 0, 256, 0);
                            } else {
                                fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            }
                            playerWork[no].jump = 1;
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 6:
                Hu3DModelObjPosGet(liftWork[6].modelId, "2st_middle", &objPos);
                limit = 80 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[11].modelId, "2st_lift03", &objPos);
                    objPos2 = objPos;
                    objPos.y = objPos.z = 0;
                    pos.y = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    Hu3DModelObjPosGet(liftWork[12].modelId, "2st_lift04", &objPos);
                    if (dist < 380 && objPos2.y < objPos.y) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], 28, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], 56, 0, 256, 0);
                        }
                        playerWork[no].jump = 1;
                        objPos = objPos2;
                    } else {
                        Hu3DModelObjPosGet(liftWork[12].modelId, "2st_lift04", &objPos);
                        objPos2 = objPos;
                        objPos.y = objPos.z = 0;
                        pos.y = pos.z = 0;
                        PSVECSubtract(&objPos, &pos, &diff);
                        dist = PSVECMag(&diff);
                        Hu3DModelObjPosGet(liftWork[11].modelId, "2st_lift03", &objPos);
                        if (dist < 380 && objPos2.y < objPos.y) {
                            if (M618_COM_RATE(no)) {
                                fn_1_C450(&comWork[no], 28, 0, 256, 0);
                            } else {
                                fn_1_C450(&comWork[no], 56, 0, 256, 0);
                            }
                            playerWork[no].jump = 1;
                            objPos = objPos2;
                        }
                    }
                }
                break;

            case 11:
            case 12:
                if (M618_COM_RATE(no)) {
                    fn_1_C450(&comWork[no], 28, 0, 256, 0);
                } else {
                    fn_1_C450(&comWork[no], 56, 0, 256, 0);
                }
                playerWork[no].jump = 1;
                break;

            case 7:
                fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                break;

            case 37:
                limit = playerWork[no].unk38 - 120;
                if (pos.x > limit) {
                    if (pos.x <= limit) {
                        pos.x = limit;
                    }
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    Hu3DModelObjPosGet(liftWork[22].modelId, "3st_lift_c00", &objPos);
                    if (objPos.y < 1850) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                            playerWork[no].jump = 1;
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 22:
                Hu3DModelObjPosGet(liftWork[22].modelId, "3st_lift_c00", &objPos);
                limit = objPos.x - 100;
                if (pos.x > limit) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[19].modelId, "3st_lift_b01", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150) {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 19:
                Hu3DModelObjPosGet(liftWork[19].modelId, "3st_lift_b01", &objPos);
                limit = 100 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[23].modelId, "3st_lift_c01", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150) {
                        fn_1_C450(&comWork[no], 56, 0, 256, 0);
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 23:
                Hu3DModelObjPosGet(liftWork[23].modelId, "3st_lift_c01", &objPos);
                limit = objPos.x - 100;
                if (pos.x > limit) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[20].modelId, "3st_lift_b02", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150) {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 20:
                Hu3DModelObjPosGet(liftWork[20].modelId, "3st_lift_b02", &objPos);
                limit = 100 + objPos.x;
                if (pos.x < limit) {
                    fn_1_C450(&comWork[no], comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[24].modelId, "3st_lift_c02", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150) {
                        fn_1_C450(&comWork[no], 56, 0, 256, 0);
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 24:
                Hu3DModelObjPosGet(liftWork[24].modelId, "3st_lift_c02", &objPos);
                limit = objPos.x - 100;
                if (pos.x > limit) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    Hu3DModelObjPosGet(liftWork[21].modelId, "3st_lift_b03", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 150) {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 21:
                Hu3DModelObjPosGet(liftWork[21].modelId, "3st_lift_b03", &objPos);
                limit = objPos.x - 100;
                if (pos.x > limit) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                    comWork[no].inRange = FALSE;
                    comWork[no].passNum = 0;
                    comWork[no].passMax = M618_COM_SELECT(no, frandmod(4), frandmod(3), frandmod(2), frandmod(2));
                } else {
                    Hu3DModelObjPosGet(liftWork[14].modelId, "3st_goal", &objPos);
                    objPos.x = objPos.z = 0;
                    pos.x = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 120) {
                        if (comWork[no].passMax != 0) {
                            comWork[no].inRange = TRUE;
                        }
                        if (comWork[no].passNum == comWork[no].passMax) {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                            playerWork[no].jump = 1;
                        }
                    } else if (comWork[no].inRange != 0) {
                        comWork[no].inRange = FALSE;
                        comWork[no].passNum++;
                    }
                }
                break;

            case 14:
                fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                break;

            case 28:
                Hu3DModelObjPosGet(liftWork[35].modelId, "4st_lift03", &objPos);
                objPos2 = objPos;
                objPos.y = objPos.z = 0;
                pos.y = pos.z = 0;
                PSVECSubtract(&objPos, &pos, &diff);
                dist = PSVECMag(&diff);
                if (dist < 348) {
                    fn_1_C450(&comWork[no], -56, 0, 256, 0);
                    playerWork[no].jump = 1;
                    objPos = objPos2;
                    playerWork[no].jumpTime = 12;
                } else {
                    Hu3DModelObjPosGet(liftWork[36].modelId, "4st_lift04", &objPos);
                    objPos2 = objPos;
                    objPos.y = objPos.z = 0;
                    pos.y = pos.z = 0;
                    PSVECSubtract(&objPos, &pos, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 348) {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        playerWork[no].jump = 1;
                        objPos = objPos2;
                        playerWork[no].jumpTime = 12;
                    }
                }
                break;

            case 35:
            case 36:
                if (--playerWork[no].jumpTime > 0) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    if (pos.x < 3100 && pos.y < 3700) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], -28, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        }
                        playerWork[no].jump = 1;
                    }
                }
                break;

            case 29:
                Hu3DModelObjPosGet(liftWork[29].modelId, "4st_middle", &objPos);
                limit = objPos.x - 80;
                if (pos.x > limit) {
                    fn_1_C450(&comWork[no], -comWork[no].stkSpeed, 0, 0, 0);
                } else {
                    fn_1_C450(&comWork[no], -56, 0, 256, 0);
                    playerWork[no].jump = 2;
                }
                break;

            case 32:
                Hu3DModelObjPosGet(liftWork[32].modelId, "4st_lift00", &objPos2);
                Hu3DModelObjPosGet(liftWork[33].modelId, "4st_lift01", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&comWork[no], -14, 0, 256, 0);
                    } else {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                    }
                    playerWork[no].jump = 3;
                } else {
                    objPos.x = objPos.z = 0;
                    objPos2.x = objPos2.z = 0;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], -14, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        }
                        playerWork[no].jump = 3;
                    }
                }
                break;

            case 33:
                Hu3DModelObjPosGet(liftWork[33].modelId, "4st_lift01", &objPos2);
                Hu3DModelObjPosGet(liftWork[34].modelId, "4st_lift02", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&comWork[no], -14, 0, 256, 0);
                    } else {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                    }
                    playerWork[no].jump = 4;
                } else {
                    objPos.x = objPos.z = 0;
                    objPos2.x = objPos2.z = 0;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], -14, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        }
                        playerWork[no].jump = 4;
                    }
                }
                break;

            case 34:
                Hu3DModelObjPosGet(liftWork[34].modelId, "4st_lift02", &objPos2);
                Hu3DModelObjPosGet(liftWork[30].modelId, "4st_goal", &objPos);
                if (objPos2.y >= objPos.y) {
                    if (M618_COM_RATE(no)) {
                        fn_1_C450(&comWork[no], -14, 0, 256, 0);
                    } else {
                        fn_1_C450(&comWork[no], -56, 0, 256, 0);
                    }
                    playerWork[no].jump = 1;
                } else {
                    objPos.x = objPos.z = 0;
                    objPos2.x = objPos2.z = 0;
                    PSVECSubtract(&objPos, &objPos2, &diff);
                    dist = PSVECMag(&diff);
                    if (dist < 160) {
                        if (M618_COM_RATE(no)) {
                            fn_1_C450(&comWork[no], -14, 0, 256, 0);
                        } else {
                            fn_1_C450(&comWork[no], -56, 0, 256, 0);
                        }
                        playerWork[no].jump = 1;
                    }
                }
                break;

        }
    }
    if (playerWork[no].jump != 0) {
        comWork[no].btn = 256;
        if (playerWork[no].jump == 2) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(liftWork[32].modelId, "4st_lift00", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    comWork[no].stkX = 0;
                    playerWork[no].jump = 1;
                }
            }
        } else if (playerWork[no].jump == 3) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(liftWork[33].modelId, "4st_lift01", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    comWork[no].stkX = 0;
                    playerWork[no].jump = 1;
                }
            }
        } else if (playerWork[no].jump == 4) {
            if (M618_COM_RATE_LAND(no)) {
                Hu3DModelObjPosGet(liftWork[34].modelId, "4st_lift02", &jumpPos);
                if (pos.x <= jumpPos.x) {
                    comWork[no].stkX = 0;
                    playerWork[no].jump = 1;
                }
            }
        }
    }
    MgPlayerPadSet(playerWork[no].playerP, comWork[no].stkX, comWork[no].stkY, comWork[no].btnDown, comWork[no].btn);
}

void fn_1_C450(M618COMWORK *comP, s32 stkX, s32 stkY, s32 btnDown, s32 btn)
{
    comP->stkX = stkX;
    comP->stkY = stkY;
    comP->btnDown = btnDown;
    comP->btn = btn;
}
/* @@END@@ */
