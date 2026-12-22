/* @@HEAD@@ */
#include "game/actman.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mic.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/seqman.h"
#include "game/sprite.h"
#include "math.h"
#include "humath.h"

#include "datadir_enum.h"

/* @@PART1@@ */
/* @@PART2@@ */
/* Provisional declarations of part 2 (0x6D70 to 0xDC98): types, data and the part 1 helpers retail inlines here. */

/* The three players (lbl_1_bss_8). */
typedef struct M666Player_s {
    MGPLAYER *playerP; /* 0x00 */
    s16 playerNo; /* 0x04 */
    u8 unk06[0xA]; /* 0x06 */
    s16 state; /* 0x10: 0 alive, 1 hit by a ball, 2 carried off */
    s16 unk12; /* 0x12 */
    u8 unk14[0x1C]; /* 0x14 */
} M666_PLAYER; /* size 0x30 */

/* The microphone player (lbl_1_bss_98). */
typedef struct M666Mic_s {
    u8 unk00[0xE]; /* 0x00 */
    s16 playerNo; /* 0x0E */
    u8 unk10[0x34]; /* 0x10 */
} M666_MIC; /* size 0x44 */

/* One of the nine switches around the field (lbl_1_bss_DC). */
typedef struct M666Switch_s {
    s16 mdlId; /* 0x00 */
    s16 state; /* 0x02: 1 turning */
    s16 heihoNo; /* 0x04 */
    int seNo; /* 0x08: HuAudFXPlay handle, -1 none */
} M666_SWITCH; /* size 0xC */

/* One puff of smoke of a killer. */
typedef struct M666Smoke_s {
    s16 mdlId; /* 0x00 */
    s16 dispF; /* 0x02 */
    float scale; /* 0x04 */
    float tpLvl; /* 0x08 */
} M666_SMOKE; /* size 0xC */

/* One killer: three lanes of three (lbl_1_bss_148). */
typedef struct M666Killer_s {
    MGACTOR *actor; /* 0x00: never set */
    s16 mdlId; /* 0x04 */
    M666_SMOKE smoke[8]; /* 0x08 */
    s16 state; /* 0x68 */
    s16 no; /* 0x6A: place in the queue */
    s16 timer; /* 0x6C */
    float speed; /* 0x70 */
    float tpLvl; /* 0x74 */
} M666_KILLER; /* size 0x78 */

/* One of the six launchers and its queue of bombs (lbl_1_bss_580). */
typedef struct M666Launcher_s {
    s16 mdlId; /* 0x00 */
    s16 bomNo[8]; /* 0x02 */
    s16 bomNum; /* 0x12 */
    s16 state; /* 0x14 */
} M666_LAUNCHER; /* size 0x16 */

/* One bomb: eight per launcher (lbl_1_bss_604). */
typedef struct M666Bom_s {
    MGACTOR *actor; /* 0x00 */
    MGACTOR *blastActor; /* 0x04 */
    s16 mdlId; /* 0x08 */
    s16 blinkMdlId; /* 0x0A */
    s16 motId[4]; /* 0x0C */
    s16 blastMdlId; /* 0x14 */
    s16 no; /* 0x16: place in the queue */
    s16 state; /* 0x18 */
    s16 timer; /* 0x1A */
    s16 targetNo; /* 0x1C */
    s16 areaNo; /* 0x1E */
    float velY; /* 0x20 */
    float rotY; /* 0x24 */
} M666_BOM; /* size 0x28 */

/* One of the three guards who run to the switches (lbl_1_bss_D84). */
typedef struct M666Heiho_s {
    s16 mdlId; /* 0x00 */
    s16 motId[7]; /* 0x02 */
    s16 grpId; /* 0x10 */
    s16 state; /* 0x12 */
    s16 posNo; /* 0x14 */
    s16 side; /* 0x16 */
    s16 dir; /* 0x18 */
    s16 timer; /* 0x1A */
    float angle; /* 0x1C */
    float rotY; /* 0x20 */
} M666_HEIHO; /* size 0x24 */

typedef struct M666Work_s {
    u8 unk00[0x1C]; /* 0x00 */
    s16 loseF; /* 0x1C */
    u8 unk1E[6]; /* 0x1E */
} M666_WORK; /* size 0x24 */

/* One of the three falling balls (lbl_1_bss_E3C). */
typedef struct M666Ball_s {
    MGACTOR *actor; /* 0x00 */
    s16 mdlId; /* 0x04 */
    s16 landMdlId; /* 0x06 */
    s16 state; /* 0x08 */
    s16 posNo; /* 0x0A */
    s16 timer; /* 0x0C */
    s16 landF; /* 0x0E */
    s16 unk10; /* 0x10 */
    float tpLvl; /* 0x14 */
    float velY; /* 0x18 */
} M666_BALL; /* size 0x1C */

typedef struct M666PosTbl_s {
    HuVecF pos; /* 0x00 */
    float rotY; /* 0x0C */
    s16 side; /* 0x10 */
} M666_POSTBL; /* size 0x14 */

typedef struct M666MotTbl_s {
    u32 dataNum; /* 0x00 */
    u32 attr; /* 0x04 */
} M666_MOTTBL; /* size 0x8 */

OMOBJMAN *lbl_1_bss_4;
M666_PLAYER lbl_1_bss_8[3];
M666_MIC lbl_1_bss_98;
M666_SWITCH lbl_1_bss_DC[9];
M666_KILLER lbl_1_bss_148[3][3];
M666_LAUNCHER lbl_1_bss_580[6];
M666_BOM lbl_1_bss_604[6][8];
M666_HEIHO lbl_1_bss_D84[3];
M666_WORK lbl_1_bss_DF0;
s16 lbl_1_bss_E38;
M666_BALL lbl_1_bss_E3C[3];
s32 lbl_1_bss_E90;
HuVecF lbl_1_bss_E94;
s16 lbl_1_bss_EA0[9];

HuVecF lbl_1_data_210[9] = {
    { 1500.0f, 200.0f, 0.0f },
    { 2080.0f, 200.0f, 0.0f },
    { 2350.0f, 200.0f, 0.0f },
    { -1500.0f, 200.0f, 300.0f },
    { -2080.0f, 200.0f, 300.0f },
    { -2350.0f, 200.0f, 300.0f },
    { -1500.0f, 200.0f, -300.0f },
    { -2080.0f, 200.0f, -300.0f },
    { -2350.0f, 200.0f, -300.0f },
};

float lbl_1_data_27C[9] = {
    -90.0f, -90.0f, -90.0f,
    90.0f, 90.0f, 90.0f,
    90.0f, 90.0f, 90.0f,
};

M666_POSTBL lbl_1_data_2A0[48] = {
    { { -300.0f, 60.0f, -1820.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -2040.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -2260.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -2480.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -2700.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -2920.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -3140.0f }, 0.0f, 1 },
    { { -300.0f, 60.0f, -3360.0f }, 0.0f, 1 },
    { { 0.0f, 60.0f, -1820.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -2040.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -2260.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -2480.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -2700.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -2920.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -3140.0f }, 0.0f, 2 },
    { { 0.0f, 60.0f, -3360.0f }, 0.0f, 2 },
    { { 300.0f, 60.0f, -1820.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -2040.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -2260.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -2480.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -2700.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -2920.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -3140.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, -3360.0f }, 0.0f, 3 },
    { { 300.0f, 60.0f, 1820.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 2040.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 2260.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 2480.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 2700.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 2920.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 3140.0f }, 180.0f, 5 },
    { { 300.0f, 60.0f, 3360.0f }, 180.0f, 5 },
    { { 0.0f, 60.0f, 1820.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 2040.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 2260.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 2480.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 2700.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 2920.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 3140.0f }, 180.0f, 6 },
    { { 0.0f, 60.0f, 3360.0f }, 180.0f, 6 },
    { { -300.0f, 60.0f, 1820.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 2040.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 2260.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 2480.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 2700.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 2920.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 3140.0f }, 180.0f, 7 },
    { { -300.0f, 60.0f, 3360.0f }, 180.0f, 7 },
};

M666_MOTTBL lbl_1_data_660[4] = {
    { DATANUM(DATA_m666, 0x23), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x24), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x25), HU3D_MOTATTR_LOOP },
    { DATANUM(DATA_m666, 0x26), HU3D_MOTATTR_LOOP },
};

M666_POSTBL lbl_1_data_728[9] = {
    { { -300.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 0.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 300.0f, -100.0f, -680.0f }, 180.0f, 0 },
    { { 680.0f, -100.0f, 0.0f }, 90.0f, 1 },
    { { 300.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { 0.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { -300.0f, -100.0f, 680.0f }, 0.0f, 2 },
    { { -680.0f, -100.0f, 300.0f }, -90.0f, 3 },
    { { -680.0f, -100.0f, -300.0f }, -90.0f, 3 },
};

int fn_1_4378(COL_NARROW_PARAM *paramA, COL_NARROW_PARAM *paramB);
void fn_1_5A78(void);
void fn_1_6030(int no);
void fn_1_CBE8(s16 no);

void fn_1_1198(s16 type)
{
    if (HuMCProbe(0) && HuMCProbe(1)) {
        switch (type) {
            case 0:
                omVibrate(lbl_1_bss_98.playerNo, 20, 4, 4);
                break;
            case 1:
                omVibrate(lbl_1_bss_98.playerNo, 20, 7, 3);
                break;
            case 2:
                omVibrate(lbl_1_bss_98.playerNo, 20, 20, 0);
                break;
        }
    }
}

void fn_1_1858(s16 type)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_8[i].state == 0) {
            switch (type) {
                case 0:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 4, 4);
                    break;
                case 1:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 7, 3);
                    break;
                case 2:
                    omVibrate(lbl_1_bss_8[i].playerNo, 20, 20, 0);
                    break;
            }
        }
    }
}

void fn_1_51F4(s16 no)
{
    M666_HEIHO *heiho = &lbl_1_bss_D84[no];

    Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    heiho->state = 0;
}

void fn_1_5264(s16 no)
{
    M666_HEIHO *heiho = &lbl_1_bss_D84[no];

    Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[4], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    heiho->state = 3;
    lbl_1_bss_DC[heiho->posNo].state = 2;
}

/* Part 2 proper starts here. */

/* A guard runs to its switch. */
void fn_1_6D70(s16 no)
{
    M666_HEIHO *heiho = &lbl_1_bss_D84[no];
    HuVecF pos;

    Hu3DModelPosGet(heiho->mdlId, &pos);
    switch (heiho->posNo) {
        case 0:
        case 1:
        case 2:
            if (heiho->rotY == 180.0f) {
                pos.z -= 2.5f;
                if (pos.z <= lbl_1_data_728[0].pos.z) {
                    pos.z = lbl_1_data_728[0].pos.z;
                    fn_1_5264(no);
                }
            } else if (heiho->rotY >= 0.0f && heiho->rotY <= 180.0f) {
                heiho->rotY += 5.0f;
            } else {
                heiho->rotY -= 5.0f;
            }
            break;
        case 3:
            if (heiho->rotY == 90.0f) {
                pos.x += 2.5f;
                if (pos.x >= lbl_1_data_728[3].pos.x) {
                    pos.x = lbl_1_data_728[3].pos.x;
                    fn_1_5264(no);
                }
            } else if (heiho->rotY <= 90.0f && heiho->rotY >= -90.0f) {
                heiho->rotY += 5.0f;
            } else {
                heiho->rotY -= 5.0f;
            }
            break;
        case 4:
        case 5:
        case 6:
            if (heiho->rotY == 0.0f) {
                pos.z += 2.5f;
                if (pos.z >= lbl_1_data_728[4].pos.z) {
                    pos.z = lbl_1_data_728[4].pos.z;
                    fn_1_5264(no);
                }
            } else if (heiho->rotY >= 0.0f && heiho->rotY <= 180.0f) {
                heiho->rotY -= 5.0f;
            } else {
                heiho->rotY += 5.0f;
            }
            break;
        case 7:
        case 8:
            if (heiho->rotY == -90.0f) {
                pos.x -= 2.5f;
                if (pos.x <= lbl_1_data_728[7].pos.x) {
                    pos.x = lbl_1_data_728[7].pos.x;
                    fn_1_5264(no);
                }
            } else if (heiho->rotY <= 90.0f && heiho->rotY >= -90.0f) {
                heiho->rotY -= 5.0f;
            } else {
                heiho->rotY += 5.0f;
            }
            break;
    }
    while (heiho->rotY > 180.0f) {
        heiho->rotY -= 360.0f;
    }
    while (heiho->rotY <= -180.0f) {
        heiho->rotY += 360.0f;
    }
    Hu3DModelPosSetV(heiho->mdlId, &pos);
    Hu3DModelRotSet(heiho->mdlId, 0.0f, heiho->rotY, 0.0f);
}

/* A guard turns back to the field after the switch. */
void fn_1_7348(s16 no)
{
    M666_HEIHO *heiho = &lbl_1_bss_D84[no];
    HuVecF pos;

    Hu3DModelPosGet(heiho->mdlId, &pos);
    switch (heiho->posNo) {
        case 0:
        case 1:
        case 2:
            if (heiho->rotY == 0.0f) {
                fn_1_51F4(no);
            } else if (heiho->rotY >= 0.0f && heiho->rotY <= 180.0f) {
                heiho->rotY -= 5.0f;
            } else {
                heiho->rotY += 5.0f;
            }
            break;
        case 3:
            if (heiho->rotY == -90.0f) {
                fn_1_51F4(no);
            } else if (heiho->rotY <= 90.0f && heiho->rotY >= -90.0f) {
                heiho->rotY -= 5.0f;
            } else {
                heiho->rotY += 5.0f;
            }
            break;
        case 4:
        case 5:
        case 6:
            if (heiho->rotY == 180.0f) {
                fn_1_51F4(no);
            } else if (heiho->rotY >= 0.0f && heiho->rotY <= 180.0f) {
                heiho->rotY += 5.0f;
            } else {
                heiho->rotY -= 5.0f;
            }
            break;
        case 7:
        case 8:
            if (heiho->rotY == 90.0f) {
                fn_1_51F4(no);
            } else if (heiho->rotY <= 90.0f && heiho->rotY >= -90.0f) {
                heiho->rotY += 5.0f;
            } else {
                heiho->rotY -= 5.0f;
            }
            break;
    }
    while (heiho->rotY > 180.0f) {
        heiho->rotY -= 360.0f;
    }
    while (heiho->rotY <= -180.0f) {
        heiho->rotY += 360.0f;
    }
    Hu3DModelPosSetV(heiho->mdlId, &pos);
    Hu3DModelRotSet(heiho->mdlId, 0.0f, heiho->rotY, 0.0f);
}

/* The guards' frame update. */
void fn_1_77B0(void)
{
    int i;
    int j;
    M666_HEIHO *heiho;
    HuVecF pos;
    HuVecF pos2D;

    for (i = 0; i < 3; i++) {
        heiho = &lbl_1_bss_D84[i];
        switch (heiho->state) {
            case 1:
                fn_1_6030(i);
                break;
            case 2:
                fn_1_6D70(i);
                break;
            case 3:
                if (Hu3DMotionTimeGet(heiho->mdlId) >= Hu3DMotionMaxTimeGet(heiho->mdlId)) {
                    fn_1_CBE8(heiho->posNo);
                    heiho->state = 4;
                    Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                    for (j = 0; j < 10; j++) {
                        HuSprAttrSet(heiho->grpId, j, HUSPR_ATTR_DISPOFF);
                    }
                }
                if (Hu3DMotionTimeGet(heiho->mdlId) == 18.0f) {
                    HuAudFXPlay(0x882);
                }
                break;
            case 4:
                fn_1_7348(i);
                break;
            case 6:
                if (heiho->timer-- == 0) {
                    heiho->state = 0;
                    HuSprAttrSet(heiho->grpId, 9, HUSPR_ATTR_DISPOFF);
                    Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                }
                break;
        }
        Hu3DModelPosGet(heiho->mdlId, &pos);
        Hu3D3Dto2D(&pos, HU3D_CAM0, &pos2D);
        HuSprGrpPosSet(heiho->grpId, pos2D.x, pos2D.y - 50.0f);
    }
    fn_1_5A78();
}

void fn_1_79B4(void)
{
    int i;
    int j;
    M666_HEIHO *heiho;

    for (i = 0; i < 3; i++) {
        heiho = &lbl_1_bss_D84[i];
        heiho->state = 5;
        Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (j = 0; j < 10; j++) {
            HuSprAttrSet(heiho->grpId, j, HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_7A64(void)
{
    int i;
    int j;
    M666_HEIHO *heiho;
    HuVecF pos;

    for (i = 0; i < 3; i++) {
        heiho = &lbl_1_bss_D84[i];
        if (heiho->state == 5) {
            Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            heiho->state = 0;
            Hu3DModelPosGet(heiho->mdlId, &pos);
            for (j = 0; j < 9; j++) {
                if (heiho->posNo == j && sqrtf(VECSquareDistance(&pos, &lbl_1_data_728[j].pos)) > 100.0f) {
                    lbl_1_bss_DC[j].state = 0;
                    if (lbl_1_bss_DC[j].seNo != -1) {
                        HuAudFXStop(lbl_1_bss_DC[j].seNo);
                        lbl_1_bss_DC[j].seNo = -1;
                    }
                }
            }
        }
    }
}

void fn_1_7CA0(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_7D24(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_7DA8(void)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_D84[i].state == 1) {
            lbl_1_bss_D84[i].state = 0;
            Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            for (j = 0; j < 10; j++) {
                HuSprAttrSet(lbl_1_bss_D84[i].grpId, j, HUSPR_ATTR_DISPOFF);
            }
        }
    }
}

void fn_1_7E9C(void)
{
    int i;
    M666_HEIHO *heiho;

    for (i = 0; i < 3; i++) {
        heiho = &lbl_1_bss_D84[i];
        if (heiho->state != 7) {
            heiho->state = 7;
            Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        if (heiho->rotY < 45.0f && heiho->rotY > -135.0f) {
            heiho->rotY += 5.0f;
            if (heiho->rotY > 45.0f) {
                heiho->rotY = 45.0f;
                Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
        } else if (heiho->rotY != 45.0f) {
            heiho->rotY -= 5.0f;
            if (heiho->rotY < 45.0f) {
                heiho->rotY = 45.0f;
                Hu3DMotionShiftSet(heiho->mdlId, heiho->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
            }
        }
        while (heiho->rotY > 180.0f) {
            heiho->rotY -= 360.0f;
        }
        while (heiho->rotY <= -180.0f) {
            heiho->rotY += 360.0f;
        }
        Hu3DModelRotSet(heiho->mdlId, 0.0f, heiho->rotY, 0.0f);
    }
}

void fn_1_80E0(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_8164(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        Hu3DMotionShiftSet(lbl_1_bss_D84[i].mdlId, lbl_1_bss_D84[i].motId[6], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
}

/* Create the six queues of bombs. */
void fn_1_81E4(void)
{
    int i;
    int j;
    int k;
    s16 srcMdlId;
    s16 mdlId;
    s16 motId;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            if (i == 0 && j == 0) {
                mdlId = srcMdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x22));
            } else {
                mdlId = Hu3DModelLink(srcMdlId);
            }
            Hu3DModelPosSetV(mdlId, &lbl_1_data_2A0[(i * 8) + j].pos);
            Hu3DModelRotSet(mdlId, 0.0f, lbl_1_data_2A0[(i * 8) + j].rotY, 0.0f);
            lbl_1_bss_604[i][j].mdlId = mdlId;
            Hu3DModelShadowSet(mdlId);
            for (k = 0; k < 4; k++) {
                motId = Hu3DJointMotionData(mdlId, lbl_1_data_660[k].dataNum);
                lbl_1_bss_604[i][j].motId[k] = motId;
            }
            Hu3DMotionSet(mdlId, lbl_1_bss_604[i][j].motId[1]);
            Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
            lbl_1_bss_604[i][j].no = j;
            lbl_1_bss_604[i][j].state = 0;
            lbl_1_bss_580[i].bomNo[j] = j;
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x2D));
            Hu3DMotionSpeedSet(mdlId, 0.0f);
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_604[i][j].blastMdlId = mdlId;
            lbl_1_bss_604[i][j].actor = lbl_1_bss_604[i][j].blastActor = NULL;
            mdlId = Hu3DModelLink(srcMdlId);
            Hu3DModelShadowSet(mdlId);
            Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_604[i][j].blinkMdlId = mdlId;
        }
    }
}

void fn_1_84C4(void)
{
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            if (lbl_1_bss_604[i][j].state == 4) {
                lbl_1_bss_604[i][j].timer = 180;
            }
        }
    }
}

/* Give a bomb its walking actor. */
void fn_1_854C(s16 no, s16 bomNo)
{
    MGACTOR_PARAM param;
    HuVecF pos;

    if (!lbl_1_bss_604[no][bomNo].actor) {
        Hu3DModelPosGet(lbl_1_bss_604[no][bomNo].mdlId, &pos);
        param.height = 100.0f;
        param.radius = 50.0f;
        param.param = 4 + (no * 8) + bomNo;
        param.type = 1;
        param.attr = 0;
        param.narrowHook = fn_1_4378;
        param.correctHook = NULL;
        lbl_1_bss_604[no][bomNo].actor = MgActorCreate(&param, lbl_1_bss_604[no][bomNo].mdlId);
        MgActorPosSet(lbl_1_bss_604[no][bomNo].actor, &pos);
        if (no >= 3) {
            MgActorRotYSet(lbl_1_bss_604[no][bomNo].actor, 180.0f);
            lbl_1_bss_604[no][bomNo].rotY = 180.0f;
        }
    }
}

/* Give a bomb the actor of its blast. */
void fn_1_8720(s16 no, s16 bomNo)
{
    MGACTOR_PARAM param;
    HuVecF pos;

    if (!lbl_1_bss_604[no][bomNo].blastActor) {
        Hu3DModelPosGet(lbl_1_bss_604[no][bomNo].blastMdlId, &pos);
        param.height = 200.0f;
        param.radius = 100.0f;
        param.param = 0x34 + (no * 8) + bomNo;
        param.type = 2;
        param.attr = 2;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        lbl_1_bss_604[no][bomNo].blastActor = MgActorCreate(&param, lbl_1_bss_604[no][bomNo].blastMdlId);
        MgActorPosSet(lbl_1_bss_604[no][bomNo].blastActor, &pos);
        MgActorGravitySet(lbl_1_bss_604[no][bomNo].blastActor, 0.0f);
    }
}

void fn_1_88B4(s16 no, s16 bomNo)
{
    if (lbl_1_bss_604[no][bomNo].actor) {
        MgActorKill(lbl_1_bss_604[no][bomNo].actor);
        lbl_1_bss_604[no][bomNo].actor = NULL;
    }
}

void fn_1_8964(s16 no, s16 bomNo)
{
    if (lbl_1_bss_604[no][bomNo].blastActor) {
        MgActorKill(lbl_1_bss_604[no][bomNo].blastActor);
        lbl_1_bss_604[no][bomNo].blastActor = NULL;
    }
}

/* Put a used bomb back at the end of its queue. */
void fn_1_8A14(s16 no, s16 bomNo)
{
    M666_LAUNCHER *launcher = &lbl_1_bss_580[no];
    M666_BOM *bom = &lbl_1_bss_604[no][bomNo];

    launcher->bomNo[launcher->bomNum] = bomNo;
    lbl_1_bss_604[no][bomNo].no = launcher->bomNum;
    launcher->bomNum++;
    Hu3DModelPosSetV(bom->mdlId, &lbl_1_data_2A0[(no * 8) + 7].pos);
    Hu3DModelRotSet(bom->mdlId, 0.0f, lbl_1_data_2A0[(no * 8) + 7].rotY, 0.0f);
    Hu3DModelAttrReset(bom->mdlId, HU3D_ATTR_DISPOFF);
    bom->state = 1;
    Hu3DMotionShiftSet(bom->mdlId, bom->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionSpeedSet(bom->mdlId, 1.0f);
}

/* A walking bomb chases the player it saw nearest on frame 5. */
void fn_1_8B88(int no, int bomNo)
{
    M666_BOM *bom = &lbl_1_bss_604[no][bomNo];
    MGACTOR *actor = bom->actor;
    MGPLAYER *playerP;
    MGACTOR *playerActor;
    HuVecF vel;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF areaPos;
    int i;
    s16 nearNo;
    int areaX;
    int areaZ;
    float nearDist;
    float dist;
    float angle;
    float diff;

    if (bom->timer == 5) {
        nearDist = 10000.0f;
        nearNo = -1;
        MgActorPosGet(bom->actor, &pos);
        for (i = 0; i < 3; i++) {
            if (lbl_1_bss_8[i].state == 0) {
                playerP = lbl_1_bss_8[i].playerP;
                playerActor = playerP->actor;
                MgActorPosGet(playerActor, &playerPos);
                dist = sqrtf(VECSquareDistance(&pos, &playerPos));
                if (nearDist >= dist) {
                    nearDist = dist;
                    nearNo = i;
                }
            }
        }
        bom->targetNo = nearNo;
    }
    if (bom->targetNo != -1) {
        playerP = lbl_1_bss_8[bom->targetNo].playerP;
        playerActor = playerP->actor;
        MgActorPosGet(playerActor, &playerPos);
        MgActorPosGet(bom->actor, &pos);
        vel.x = playerPos.x - pos.x;
        vel.y = 0.0f;
        vel.z = playerPos.z - pos.z;
        angle = HuAtan(vel.x, vel.z);
        diff = angle - bom->rotY;
        while (diff > 180.0f) {
            diff -= 360.0f;
        }
        while (diff <= -180.0f) {
            diff += 360.0f;
        }
        if (fabs(diff) < 5.0) {
            bom->rotY = angle;
        } else if (diff > 0.0f) {
            bom->rotY += 5.0f;
        } else {
            bom->rotY -= 5.0f;
        }
    }
    MgActorRotYSet(bom->actor, bom->rotY);
    vel.x = 0.0f;
    vel.y = 0.0f;
    vel.z = 5.0f;
    MgActorPushSet(actor, &vel);
    MgActorPosGet(bom->actor, &areaPos);
    if (areaPos.x <= -150.0f) {
        areaX = 0;
    } else if (areaPos.x >= 150.0f) {
        areaX = 2;
    } else {
        areaX = 1;
    }
    if (areaPos.z <= -150.0f) {
        areaZ = 0;
    } else if (areaPos.z >= 150.0f) {
        areaZ = 2;
    } else {
        areaZ = 1;
    }
    bom->areaNo = areaX + (areaZ * 3);
}

/* Explode a bomb. */
void fn_1_901C(int no, int bomNo)
{
    M666_BOM *bom = &lbl_1_bss_604[no][bomNo];
    HuVecF pos;

    Hu3DModelAttrSet(bom->blinkMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(bom->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosGet(bom->mdlId, &pos);
    bom->state = 6;
    bom->timer = 0;
    Hu3DModelPosSetV(bom->blastMdlId, &pos);
    Hu3DModelAttrReset(bom->blastMdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(bom->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DMotionSpeedSet(bom->blastMdlId, 1.0f);
    Hu3DMotionTimeSet(bom->blastMdlId, 0.0f);
    fn_1_88B4(no, bomNo);
    fn_1_1858(0);
    fn_1_1198(0);
    HuAudFXPlayPan(0x883, 64.0 - (32.0 * HuSin(pos.x)));
}

float lbl_1_data_810[8] = {
    820.0f, 1040.0f, 1260.0f, 1480.0f, 1700.0f, 1700.0f, 1700.0f, 1700.0f,
};

/* The bombs' frame update. */
void fn_1_9260(void)
{
    int i;
    int j;
    M666_BOM *bom;
    HuVecF pos;
    float rotY;

    lbl_1_bss_E90 = 0;
    lbl_1_bss_E94.x = lbl_1_bss_E94.y = lbl_1_bss_E94.z = 0.0f;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            bom = &lbl_1_bss_604[i][j];
            Hu3DModelPosGet(bom->mdlId, &pos);
            switch (bom->state) {
                case 1:
                    if (fabs(pos.z) > lbl_1_data_810[bom->no]) {
                        pos.z += (i < 3) ? 5.0f : -5.0f;
                    } else {
                        Hu3DMotionShiftSet(bom->mdlId, bom->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        bom->state = 0;
                    }
                    break;
                case 2:
                    break;
                case 3:
                    Hu3DModelPosGet(bom->mdlId, &pos);
                    pos.y += bom->velY;
                    pos.z += (i < 3) ? 5.0f : -5.0f;
                    bom->velY -= 1.0f;
                    if (pos.y <= 0.0f) {
                        Hu3DMotionShiftSet(bom->mdlId, bom->motId[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        fn_1_854C(i, j);
                        pos.y = 0.0f;
                        bom->state = 4;
                        if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                            bom->timer = 0;
                        } else {
                            bom->timer = 180;
                        }
                        bom->targetNo = -1;
                    }
                    Hu3DModelPosSetV(bom->mdlId, &pos);
                    break;
                case 4:
                    fn_1_8B88(i, j);
                    if (bom->timer++ >= 180) {
                        bom->state = 5;
                        MgActorPosGet(bom->actor, &pos);
                        Hu3DModelPosSetV(bom->blinkMdlId, &pos);
                        Hu3DModelAttrSet(bom->mdlId, HU3D_ATTR_DISPOFF);
                        Hu3DModelAttrReset(bom->blinkMdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionSet(bom->blinkMdlId, bom->motId[3]);
                        MgActorRotYGet(bom->actor, &rotY);
                        Hu3DModelRotSet(bom->blinkMdlId, 0.0f, rotY, 0.0f);
                        HuAudFXPlayPan(0x3A1, 64.0 - (32.0 * HuSin(pos.x)));
                        bom->timer = 0;
                    }
                    break;
                case 5:
                    if (bom->timer++ >= 60) {
                        fn_1_901C(i, j);
                    }
                    break;
                case 6:
                    if (Hu3DMotionTimeGet(bom->blastMdlId) >= Hu3DMotionMaxTimeGet(bom->blastMdlId)) {
                        fn_1_8A14(i, j);
                        return;
                    }
                    break;
            }
            Hu3DModelPosSetV(bom->mdlId, &pos);
            if (Hu3DMotionTimeGet(bom->blastMdlId) >= Hu3DMotionMaxTimeGet(bom->blastMdlId)) {
                Hu3DModelAttrSet(bom->blastMdlId, HU3D_ATTR_DISPOFF);
                fn_1_8964(i, j);
            }
            if (bom->state >= 3) {
                if (bom->state <= 5) {
                    Hu3DModelPosGet(bom->mdlId, &pos);
                } else {
                    Hu3DModelPosGet(bom->blastMdlId, &pos);
                }
                lbl_1_bss_E94.x += pos.x;
                lbl_1_bss_E94.z += pos.z;
                lbl_1_bss_E90++;
            }
        }
    }
    if (lbl_1_bss_E90 != 0) {
        lbl_1_bss_E94.x /= lbl_1_bss_E90;
        lbl_1_bss_E94.z /= lbl_1_bss_E90;
    }
}

/* Fire the first bomb of a launcher. */
void fn_1_9D3C(s16 no)
{
    M666_BOM *bom;

    if (lbl_1_bss_580[no].state == 0) {
        lbl_1_bss_580[no].state = 1;
        bom = &lbl_1_bss_604[no][lbl_1_bss_580[no].bomNo[0]];
        Hu3DModelHookSet(lbl_1_bss_580[no].mdlId, "itemhook_bom", bom->mdlId);
        Hu3DModelPosSet(bom->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(bom->mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_580[no].mdlId, 1.0f);
        Hu3DMotionTimeSet(lbl_1_bss_580[no].mdlId, 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_580[no].mdlId, HU3D_MOTATTR_REV);
        HuAudFXPlay(0x87E);
    }
}

void fn_1_9ED8(void)
{
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            lbl_1_bss_604[i][j].state = 1;
        }
    }
}

/* The launchers' frame update. */
void fn_1_9F3C(void)
{
    int i;
    int j;
    M666_LAUNCHER *launcher;
    M666_BOM *bom;
    HuVecF pos;

    for (i = 0; i < 6; i++) {
        launcher = &lbl_1_bss_580[i];
        switch (launcher->state) {
            case 1:
                if (Hu3DMotionTimeGet(launcher->mdlId) >= Hu3DMotionMaxTimeGet(launcher->mdlId)) {
                    bom = &lbl_1_bss_604[i][launcher->bomNo[0]];
                    Hu3DModelObjPosGet(launcher->mdlId, "itemhook_bom", &pos);
                    Hu3DModelHookReset(launcher->mdlId);
                    Hu3DModelPosSetV(bom->mdlId, &pos);
                    if (i >= 3) {
                        Hu3DModelRotSet(bom->mdlId, 0.0f, 180.0f, 0.0f);
                    }
                    Hu3DModelAttrSet(launcher->mdlId, HU3D_MOTATTR_REV);
                    bom->state = 3;
                    bom->velY = 8.0f;
                    launcher->state = 2;
                }
                break;
            case 2:
                if (Hu3DMotionTimeGet(launcher->mdlId) < 10.0f) {
                    launcher->state = 3;
                    if (launcher->bomNum > 1) {
                        for (j = 0; j < launcher->bomNum - 1; j++) {
                            launcher->bomNo[j] = launcher->bomNo[j + 1];
                            bom = &lbl_1_bss_604[i][launcher->bomNo[j]];
                            bom->state = 1;
                            bom->no--;
                            Hu3DMotionShiftSet(bom->mdlId, bom->motId[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        }
                        launcher->bomNum--;
                    } else {
                        launcher->bomNo[0] = -1;
                        launcher->bomNum = 0;
                    }
                }
                break;
            case 3:
                if (launcher->bomNum != 0 && lbl_1_bss_604[i][launcher->bomNo[0]].state == 0) {
                    launcher->state = 0;
                }
                break;
        }
    }
}

/* Create the three lanes of killers and their smoke. */
void fn_1_A1CC(void)
{
    int i;
    int j;
    int k;
    s16 srcMdlId;
    s16 mdlId;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 0 && j == 0) {
                mdlId = srcMdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x2B));
            } else {
                mdlId = Hu3DModelLink(srcMdlId);
            }
            Hu3DModelPosSetV(mdlId, &lbl_1_data_210[(i * 3) + j]);
            Hu3DModelRotSet(mdlId, 0.0f, lbl_1_data_27C[(i * 3) + j], 0.0f);
            Hu3DModelScaleSet(mdlId, 0.5f, 0.5f, 0.5f);
            Hu3DModelShadowSet(mdlId);
            lbl_1_bss_148[i][j].mdlId = mdlId;
            lbl_1_bss_148[i][j].no = j;
            lbl_1_bss_148[i][j].tpLvl = 1.0f;
            for (k = 0; k < 8; k++) {
                mdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x2C));
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                lbl_1_bss_148[i][j].smoke[k].mdlId = mdlId;
                lbl_1_bss_148[i][j].smoke[k].dispF = FALSE;
                lbl_1_bss_148[i][j].smoke[k].scale = lbl_1_bss_148[i][j].smoke[k].tpLvl = 0.0f;
            }
        }
    }
}

/* Start one puff of smoke behind a killer. */
void fn_1_A430(s16 no, s16 killerNo)
{
    int i;
    HuVecF pos;

    for (i = 0; i < 8; i++) {
        if (lbl_1_bss_148[no][killerNo].smoke[i].dispF == FALSE) {
            Hu3DModelPosGet(lbl_1_bss_148[no][killerNo].mdlId, &pos);
            pos.x += (no == 0) ? 200.0f : -200.0f;
            pos.x += -30.0f + (s32)frandmod(60);
            pos.y += -30.0f + (s32)frandmod(60);
            pos.z += -30.0f + (s32)frandmod(60);
            Hu3DModelPosSetV(lbl_1_bss_148[no][killerNo].smoke[i].mdlId, &pos);
            Hu3DModelAttrReset(lbl_1_bss_148[no][killerNo].smoke[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelTPLvlSet(lbl_1_bss_148[no][killerNo].smoke[i].mdlId, 1.0f);
            Hu3DModelScaleSet(lbl_1_bss_148[no][killerNo].smoke[i].mdlId, 1.0f, 1.0f, 1.0f);
            lbl_1_bss_148[no][killerNo].smoke[i].dispF = TRUE;
            lbl_1_bss_148[no][killerNo].smoke[i].tpLvl = 1.0f;
            lbl_1_bss_148[no][killerNo].smoke[i].scale = 1.0f;
            break;
        }
    }
}

float lbl_1_data_830[3] = {
    720.0f, 1100.0f, 1380.0f,
};

/* The killers' frame update. */
void fn_1_A798(void)
{
    int i;
    int j;
    int k;
    M666_KILLER *killer;
    M666_SMOKE *smoke;
    HuVecF pos;

    for (i = 0; i < 9; i++) {
        lbl_1_bss_EA0[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            killer = &lbl_1_bss_148[i][j];
            Hu3DModelPosGet(killer->mdlId, &pos);
            switch (killer->state) {
                case 1:
                    if (fabs(pos.x) != lbl_1_data_830[killer->no]) {
                        killer->state = 2;
                    }
                    break;
                case 2:
                    Hu3DModelTPLvlSet(killer->mdlId, 1.0f);
                    if (fabs(pos.x) > lbl_1_data_830[killer->no]) {
                        pos.x += (i == 0) ? -5.0f : 5.0f;
                    } else {
                        pos.x = (i == 0) ? lbl_1_data_830[killer->no] : -lbl_1_data_830[killer->no];
                        killer->state = 1;
                    }
                    break;
                case 3:
                    if (killer->speed < 800.0f / 60.0f) {
                        killer->speed += 40.0f / 60.0f;
                    }
                    if (i == 0) {
                        pos.x -= killer->speed;
                    } else {
                        pos.x += killer->speed;
                    }
                    if (fabs(pos.x) < 300.0) {
                        for (k = 0; k < 3; k++) {
                            if (k != j) {
                                lbl_1_bss_148[i][k].no--;
                            }
                        }
                        HuAudFXPlay(0x87F);
                        killer->state = 4;
                    }
                    break;
                case 4:
                    if (killer->speed < 800.0f / 60.0f) {
                        killer->speed += 40.0f / 60.0f;
                    }
                    if (i == 0) {
                        pos.x -= killer->speed;
                    } else {
                        pos.x += killer->speed;
                    }
                    if (fabs(pos.x) > 2000.0) {
                        killer->speed = 0.0f;
                        killer->state = 2;
                        pos.x = (i == 0) ? lbl_1_data_830[2] : -lbl_1_data_830[2];
                    }
                    break;
            }
            Hu3DModelPosSetV(lbl_1_bss_148[i][j].mdlId, &pos);
            if (killer->state == 3 || killer->state == 4) {
                if (MgSeqModeGet() >= MGSEQ_MODE_FINISH) {
                    killer->tpLvl -= 0.02f;
                    if (killer->tpLvl < 0.0f) {
                        killer->tpLvl = 0.0f;
                    }
                    Hu3DModelTPLvlSet(killer->mdlId, killer->tpLvl);
                } else if (killer->timer++ > 12) {
                    killer->timer = 0;
                    fn_1_A430(i, j);
                }
                switch (i) {
                    case 0:
                        if (pos.x <= -500.0f) {
                            break;
                        }
                        if (pos.x <= -300.0f) {
                            lbl_1_bss_EA0[3] = 1;
                        } else if (pos.x <= -150.0f) {
                            lbl_1_bss_EA0[3] = lbl_1_bss_EA0[4] = 1;
                        } else {
                            lbl_1_bss_EA0[3] = lbl_1_bss_EA0[4] = lbl_1_bss_EA0[5] = 1;
                        }
                        break;
                    case 1:
                        if (pos.x >= 500.0f) {
                            break;
                        }
                        if (pos.x >= 300.0f) {
                            lbl_1_bss_EA0[8] = 1;
                        } else if (pos.x >= 150.0f) {
                            lbl_1_bss_EA0[8] = lbl_1_bss_EA0[7] = 1;
                        } else {
                            lbl_1_bss_EA0[8] = lbl_1_bss_EA0[7] = lbl_1_bss_EA0[6] = 1;
                        }
                        break;
                    case 2:
                        if (pos.x >= 500.0f) {
                            break;
                        }
                        if (pos.x >= 300.0f) {
                            lbl_1_bss_EA0[2] = 1;
                        } else if (pos.x >= 150.0f) {
                            lbl_1_bss_EA0[2] = lbl_1_bss_EA0[1] = 1;
                        } else {
                            lbl_1_bss_EA0[2] = lbl_1_bss_EA0[1] = lbl_1_bss_EA0[0] = 1;
                        }
                        break;
                }
            }
            for (k = 0; k < 8; k++) {
                smoke = &lbl_1_bss_148[i][j].smoke[k];
                if (smoke->dispF) {
                    smoke->scale += 0.01 + ((s32)frandmod(100) / 10000.0f);
                    smoke->tpLvl -= 0.01;
                    if (smoke->tpLvl <= 0.0f) {
                        smoke->tpLvl = 0.0f;
                        smoke->dispF = FALSE;
                        Hu3DModelAttrSet(smoke->mdlId, HU3D_ATTR_DISPOFF);
                    }
                    Hu3DModelTPLvlSet(smoke->mdlId, smoke->tpLvl);
                    Hu3DModelScaleSet(smoke->mdlId, smoke->scale, smoke->scale, smoke->scale);
                }
            }
        }
    }
}

void fn_1_B30C(void)
{
    int i;
    int j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            lbl_1_bss_148[i][j].state = 2;
        }
    }
}

/* Launch the first killer of a lane. */
void fn_1_B370(s16 no)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_148[no][i].no == 0) {
            break;
        }
    }
    if (i != 3 && lbl_1_bss_148[no][i].state == 1) {
        lbl_1_bss_148[no][i].no = 2;
        lbl_1_bss_148[no][i].state = 3;
        fn_1_1858(1);
        fn_1_1198(1);
        HuAudFXPlay(0x880);
    }
}

/* Leftover: fills the parameters of a killer's actor and never creates it. */
void fn_1_B4F4(s16 no, s16 killerNo)
{
    MGACTOR_PARAM param;

    param.height = 100.0f;
    param.radius = 50.0f;
    param.param = 0x64 + (no * 3) + killerNo;
    param.type = 3;
    param.attr = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
}

void fn_1_B558(void)
{
}

/* Create the three falling balls. */
void fn_1_B55C(void)
{
    int i;
    s16 srcMdlId;
    s16 mdlId;

    for (i = 0; i < 3; i++) {
        if (i == 0) {
            mdlId = srcMdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x29));
        } else {
            mdlId = Hu3DModelLink(srcMdlId);
        }
        Hu3DModelShadowSet(mdlId);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        lbl_1_bss_E3C[i].mdlId = mdlId;
        mdlId = Hu3DModelCreateData(DATANUM(DATA_m666, 0x2A));
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        lbl_1_bss_E3C[i].landMdlId = mdlId;
    }
}

void fn_1_B654(s16 no)
{
    MGACTOR_PARAM param;
    HuVecF pos;

    if (!lbl_1_bss_E3C[no].actor && MgSeqModeGet() == MGSEQ_MODE_MAIN) {
        Hu3DModelPosGet(lbl_1_bss_E3C[no].mdlId, &pos);
        param.height = 100.0f;
        param.radius = 120.0f;
        param.param = no + 0x6D;
        param.type = 4;
        param.attr = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        lbl_1_bss_E3C[no].actor = MgActorCreate(&param, lbl_1_bss_E3C[no].mdlId);
        MgActorPosSet(lbl_1_bss_E3C[no].actor, &pos);
        MgActorGravitySet(lbl_1_bss_E3C[no].actor, 0.0f);
    }
}

void fn_1_B794(s16 no)
{
    HuVecF pos;

    if (lbl_1_bss_E3C[no].actor) {
        MgActorPosGet(lbl_1_bss_E3C[no].actor, &pos);
        MgActorKill(lbl_1_bss_E3C[no].actor);
        lbl_1_bss_E3C[no].actor = NULL;
        Hu3DModelPosSetV(lbl_1_bss_E3C[no].mdlId, &pos);
    }
}

/* The balls' frame update. */
void fn_1_B854(void)
{
    s16 mode = MgSeqModeGet();
    int i;
    int j;
    int k;
    M666_BALL *ball;
    HuVecF pos;
    HuVecF bomPos;

    for (i = 0; i < 3; i++) {
        ball = &lbl_1_bss_E3C[i];
        if (ball->state == 0) {
            continue;
        }
        Hu3DModelPosGet(ball->mdlId, &pos);
        switch (ball->state) {
            case 1:
                if (ball->timer > 0) {
                    if (mode != MGSEQ_MODE_MAIN) {
                        ball->state = 0;
                    }
                    ball->timer--;
                    continue;
                }
                if (mode != MGSEQ_MODE_MAIN && ball->unk10 == 0) {
                    ball->tpLvl -= 0.1;
                    if (ball->tpLvl < 0.0f) {
                        ball->tpLvl = 0.0f;
                    }
                    Hu3DModelTPLvlSet(ball->landMdlId, ball->tpLvl);
                }
                Hu3DModelAttrReset(ball->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelTPLvlSet(ball->mdlId, ball->tpLvl);
                ball->velY += 2.5f;
                pos.y -= ball->velY;
                if (pos.y <= 0.0f) {
                    if (ball->landF == FALSE) {
                        HuAudFXPlayPan(0x3AB, 64.0 - (32.0 * HuSin(pos.x)));
                        HuAudFXPlayPan(0x3AA, 64.0 - (32.0 * HuSin(pos.x)));
                        Hu3DModelAttrReset(ball->landMdlId, HU3D_ATTR_DISPOFF);
                        Hu3DMotionTimeSet(ball->landMdlId, 0.0f);
                        Hu3DMotionSpeedSet(ball->landMdlId, 1.0f);
                        fn_1_1858(1);
                        fn_1_1198(1);
                        ball->landF = TRUE;
                    }
                    pos.y = 0.0f;
                    ball->velY *= -0.2;
                    if (fabs(ball->velY) < 1.0) {
                        fn_1_B654(i);
                        ball->state = 2;
                        if (i < 2) {
                            lbl_1_bss_E3C[i + 1].state = 1;
                            lbl_1_bss_E3C[i + 1].timer = frandmod(15) + 5;
                        } else {
                            for (j = 0; j < 3; j++) {
                                lbl_1_bss_E3C[j].state = 3;
                                if (MgSeqModeGet() == MGSEQ_MODE_MAIN) {
                                    lbl_1_bss_E3C[j].timer = 60;
                                }
                            }
                        }
                    }
                }
                if (pos.y <= 100.0f) {
                    for (j = 0; j < 6; j++) {
                        for (k = 0; k < 8; k++) {
                            if (lbl_1_bss_604[j][k].state == 4 || lbl_1_bss_604[j][k].state == 5) {
                                if (lbl_1_bss_604[j][k].actor) {
                                    MgActorPosGet(lbl_1_bss_604[j][k].actor, &bomPos);
                                    if (50.0f + bomPos.x > pos.x - 100.0f && bomPos.x - 50.0f < 100.0f + pos.x
                                        && 50.0f + bomPos.z > pos.z - 100.0f && bomPos.z - 50.0f < 100.0f + pos.z) {
                                        fn_1_901C(j, k);
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            case 2:
                if (mode != MGSEQ_MODE_MAIN) {
                    ball->state = 3;
                }
                break;
            case 3:
                if (ball->timer > 0) {
                    ball->timer--;
                    continue;
                }
                if (lbl_1_bss_E3C[i].actor) {
                    MgActorPosGet(lbl_1_bss_E3C[i].actor, &pos);
                }
                pos.y += 2000.0f / 60.0f;
                if (ball->tpLvl >= 1.0f - (pos.y / 1000.0f)) {
                    ball->tpLvl = 1.0f - (pos.y / 1000.0f);
                } else {
                    ball->tpLvl -= 0.1;
                }
                if (ball->tpLvl < 0.0f) {
                    ball->tpLvl = 0.0f;
                }
                Hu3DModelTPLvlSet(ball->mdlId, ball->tpLvl);
                if (pos.y > 1000.0f) {
                    fn_1_B794(i);
                    Hu3DModelAttrSet(ball->landMdlId, HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(ball->mdlId, HU3D_ATTR_DISPOFF);
                    ball->state = 0;
                    fn_1_7A64();
                    lbl_1_bss_E38 = 0;
                    ball->landF = FALSE;
                }
                if (pos.y > 100.0f) {
                    for (j = 0; j < 3; j++) {
                        if (lbl_1_bss_8[j].state == 1) {
                            lbl_1_bss_8[j].state = 2;
                            lbl_1_bss_8[j].unk12 = 0;
                            HuAudFXPlay(0x884);
                        }
                    }
                }
                if (lbl_1_bss_E3C[i].actor) {
                    MgActorPosSetRaw(lbl_1_bss_E3C[i].actor, &pos);
                }
                break;
        }
        Hu3DModelPosSetV(ball->mdlId, &pos);
    }
}

/* Start the three balls over random places. */
void fn_1_C630(void)
{
    HuVecF posTbl[9] = {
        { -300.0f, 1000.0f, -300.0f }, { 0.0f, 1000.0f, -300.0f }, { 300.0f, 1000.0f, -300.0f },
        { -300.0f, 1000.0f, 0.0f }, { 0.0f, 1000.0f, 0.0f }, { 300.0f, 1000.0f, 0.0f },
        { -300.0f, 1000.0f, 300.0f }, { 0.0f, 1000.0f, 300.0f }, { 300.0f, 1000.0f, 300.0f },
    };
    HuVecF pos;
    int i;
    int j;
    s16 posNo;

    if (lbl_1_bss_E3C[0].state == 0) {
        fn_1_79B4();
        lbl_1_bss_E3C[0].state = 1;
        lbl_1_bss_E3C[0].timer = 60;
        for (i = 0; i < 3; i++) {
            do {
                posNo = frandmod(9);
                if (i == 0) {
                    break;
                }
                for (j = 0; j < i; j++) {
                    if (posNo == lbl_1_bss_E3C[j].posNo) {
                        break;
                    }
                }
            } while (j != i);
            lbl_1_bss_E3C[i].posNo = posNo;
            pos.x = posTbl[posNo].x;
            pos.y = 1000.0f;
            pos.z = posTbl[posNo].z;
            pos.x += -50.0f + (s32)frandmod(100);
            pos.z += -50.0f + (s32)frandmod(100);
            if (pos.x < -300.0f) {
                pos.x = -300.0f;
            }
            if (pos.x > 300.0f) {
                pos.x = 300.0f;
            }
            if (pos.z < -300.0f) {
                pos.z = -300.0f;
            }
            if (pos.z > 300.0f) {
                pos.z = 300.0f;
            }
            Hu3DModelPosSetV(lbl_1_bss_E3C[i].mdlId, &pos);
            Hu3DModelPosSet(lbl_1_bss_E3C[i].landMdlId, pos.x, 0.0f, pos.z);
            lbl_1_bss_E3C[i].tpLvl = 1.0f;
            lbl_1_bss_E3C[i].unk10 = 0;
        }
        lbl_1_bss_E38 = 1;
        for (i = 0; i < 9; i++) {
            lbl_1_bss_DC[i].state = 0;
            if (lbl_1_bss_DC[i].seNo != -1) {
                HuAudFXStop(lbl_1_bss_DC[i].seNo);
                lbl_1_bss_DC[i].seNo = -1;
            }
        }
    }
}

/* The switches' frame update. */
void fn_1_CA2C(void)
{
    int i;
    HuVecF rot;

    for (i = 0; i < 9; i++) {
        Hu3DModelRotGet(lbl_1_bss_DC[i].mdlId, &rot);
        if (lbl_1_bss_DC[i].state == 1) {
            rot.y += 5.0f;
        } else if (rot.y != 0.0f) {
            rot.y += 5.0f;
        } else if (lbl_1_bss_DC[i].seNo != -1) {
            HuAudFXStop(lbl_1_bss_DC[i].seNo);
            lbl_1_bss_DC[i].seNo = -1;
        }
        while (rot.y >= 360.0f) {
            rot.y -= 360.0f;
        }
        Hu3DModelRotSetV(lbl_1_bss_DC[i].mdlId, &rot);
    }
}

s16 fn_1_CB8C(s16 no, s16 heihoNo)
{
    if (lbl_1_bss_DC[no].state == 0) {
        return FALSE;
    }
    if (lbl_1_bss_DC[no].heihoNo == heihoNo) {
        return FALSE;
    }
    return TRUE;
}

/* A switch goes off: launch the bomb or the killer behind it. */
void fn_1_CBE8(s16 no)
{
    switch (no) {
        case 0:
            fn_1_9D3C(0);
            break;
        case 1:
            fn_1_9D3C(1);
            break;
        case 2:
            fn_1_9D3C(2);
            break;
        case 3:
            fn_1_B370(0);
            break;
        case 4:
            fn_1_9D3C(3);
            break;
        case 5:
            fn_1_9D3C(4);
            break;
        case 6:
            fn_1_9D3C(5);
            break;
        case 7:
            fn_1_B370(1);
            break;
        case 8:
            fn_1_B370(2);
            break;
    }
}

void fn_1_D620(OMOBJ *obj)
{
    fn_1_A798();
    fn_1_9260();
    fn_1_9F3C();
    fn_1_77B0();
    fn_1_B854();
    fn_1_CA2C();
}

void fn_1_D794(void)
{
    OMOBJ *obj;

    obj = omAddObjEx(lbl_1_bss_4, 80, 0, 0, OM_GRP_NONE, fn_1_D620);
}

/* TRUE once no player is left. */
s16 fn_1_D7DC(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_8[i].state == 0) {
            return FALSE;
        }
    }
    lbl_1_bss_DF0.loseF = TRUE;
    return TRUE;
}

/* Leftover: a debug camera on pad 1, never called. */
void fn_1_D83C(void)
{
    if (HuPadBtn[0] & 0x4000) {
        if (HuPadBtn[0] & PAD_BUTTON_X) {
            CZoom += 5.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_Y) {
            CZoom -= 5.0f;
        }
        if (HuPadSubStkY[0] > 32) {
            CRot.x += 1.0f;
        }
        if (HuPadSubStkY[0] < -32) {
            CRot.x -= 1.0f;
        }
        if (HuPadSubStkX[0] > 32) {
            CRot.y += 1.0f;
        }
        if (HuPadSubStkX[0] < -32) {
            CRot.y -= 1.0f;
        }
        if (HuPadStkX[0] > 5 || HuPadStkX[0] < -5) {
            Center.x += HuPadStkX[0];
        }
        if (HuPadStkY[0] > 5 || HuPadStkY[0] < -5) {
            Center.z -= HuPadStkY[0];
        }
        if (HuPadBtn[0] & PAD_BUTTON_UP) {
            Center.y += 5.0f;
        }
        if (HuPadBtn[0] & PAD_BUTTON_DOWN) {
            Center.y -= 5.0f;
        }
        print8(100, 300, 1.8f, "CnrX:%f", Center.x);
        print8(100, 316, 1.8f, "CnrY:%f", Center.y);
        print8(100, 332, 1.8f, "CnrZ:%f", Center.z);
        print8(100, 348, 1.8f, "RotZ:%f", CRot.x);
        print8(100, 364, 1.8f, "RotY:%f", CRot.y);
        print8(100, 380, 1.8f, "RotZ:%f", CRot.z);
        print8(100, 396, 1.8f, "Zoom:%f", CZoom);
    }
}
/* @@END@@ */

int fn_1_4378(COL_NARROW_PARAM *paramA, COL_NARROW_PARAM *paramB)
{
    return 0;
}

void fn_1_6030(int no)
{
}

void fn_1_5A78(void)
{
}
