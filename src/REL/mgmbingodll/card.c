/* @@HEAD@@ */
/* The four bingo cards on the stage */
/* frandmod is called unprototyped: game/frand.h stays out of this file */
#include "REL/mgmbingodll/mgmbingo.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hsfformat.h"
#include "game/memory.h"
#include "game/pad.h"
#include "humath.h"
#include "string.h"

#include "datadir_enum.h"

/* lbl_1_bss_A30's models */
#define CARD_MODEL_MAX 71
#define CARD_MDL_STAGE 0
#define CARD_MDL_HOOK(playerNo) ((playerNo) + 3)
#define CARD_MDL_BACK(playerNo) ((playerNo) + 7)
#define CARD_MDL_FRONT(playerNo) ((playerNo) + 11)
#define CARD_MDL_OPEN(playerNo, no) ((playerNo) * 2 + (no) + 15)
#define CARD_MDL_REACH(playerNo, no) ((playerNo) * 12 + (no) + 23)

/* .bss comes out in reverse definition order */
HuVecF lbl_1_bss_A3C[4]; /* each card's center */
s16 lbl_1_bss_A34[4]; /* open effects started this frame */
OMOBJ *lbl_1_bss_A30;
HSF_OBJECT *lbl_1_bss_850[4][BINGO_SYMBOL_MAX];
HSF_OBJECT *lbl_1_bss_670[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_57E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_48E[4][BINGO_SYMBOL_MAX];
s16 lbl_1_bss_39E[4][BINGO_SYMBOL_MAX];
HU3D_MODELID lbl_1_bss_39C;
OMOBJ *lbl_1_bss_398;
ANIMDATA *lbl_1_bss_388[4];
HU3D_ANIMID lbl_1_bss_37E[4];
s16 lbl_1_bss_2B6[4][BINGO_SQUARE_MAX];
s16 lbl_1_bss_2B4;
ANIMDATA *lbl_1_bss_28C[10];
HUSPR_GROUPID lbl_1_bss_288;
HUSPRID lbl_1_bss_274[10];
HU3D_MODELID lbl_1_bss_24C[20];
OMOBJ *lbl_1_bss_248;
HuVecF lbl_1_bss_1AC[13];
HuVecF lbl_1_bss_110[13];
s16 lbl_1_bss_F4[13];
s16 lbl_1_bss_F2;
s16 lbl_1_bss_F0;

s32 lbl_1_data_2A8[CARD_MODEL_MAX] = {
    DATANUM(DATA_mgmbingo, 2), DATANUM(DATA_mgmbingo, 0), DATANUM(DATA_mgmbingo, 1), DATANUM(DATA_mgmbingo, 5), DATANUM(DATA_mgmbingo, 6), DATANUM(DATA_mgmbingo, 7),
    DATANUM(DATA_mgmbingo, 8), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 4), DATANUM(DATA_mgmbingo, 3),
    DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 3), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10),
    DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 10), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 11),
    DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 11), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12),
    DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 12), DATANUM(DATA_mgmbingo, 13), DATANUM(DATA_mgmbingo, 13),
};

s32 lbl_1_data_3C4[3] = { DATANUM(DATA_mgmbingo, 16), DATANUM(DATA_mgmbingo, 18), DATANUM(DATA_mgmbingo, 17) };

char *lbl_1_data_400[4] = { "f-itemfook1", "f-itemfook2", "f-itemfook3", "f-itemfook4" };

char *lbl_1_data_440[4] = { "f-itemfook5", "f-itemfook6", "f-itemfook7", "f-itemfook8" };

char *lbl_1_data_51C[BINGO_SYMBOL_MAX] = {
    "f-ha1", "f-ha2", "f-ha3", "f-ha4", "f-ha5", "f-ha6",
    "f-ha7", "f-ha8", "f-ha9", "f-ha10", "f-ha11", "f-ha12",
    "f-ha13", "f-ha14", "f-ha15", "f-ha16", "f-ha17", "f-ha18",
    "f-ha19", "f-ha20", "f-ha21", "f-ha22", "f-ha23", "f-ha24",
    "f-ha25", "f-ha26", "f-ha27", "f-ha28", "f-ha29", "f-ha30",
};

char *lbl_1_data_5A0 = "f-ha_top";

/* the squares, from the card's center */
HuVecF lbl_1_data_5A4[BINGO_LINE_MAX][BINGO_LINE_MAX] = {
    { { -100.0f, 100.0f, 2.0f }, { -50.0f, 100.0f, 2.0f }, { 0.0f, 100.0f, 2.0f }, { 50.0f, 100.0f, 2.0f }, { 100.0f, 100.0f, 2.0f } },
    { { -100.0f, 50.0f, 2.0f }, { -50.0f, 50.0f, 2.0f }, { 0.0f, 50.0f, 2.0f }, { 50.0f, 50.0f, 2.0f }, { 100.0f, 50.0f, 2.0f } },
    { { -100.0f, 0.0f, 2.0f }, { -50.0f, 0.0f, 2.0f }, { 0.0f, 0.0f, 2.0f }, { 50.0f, 0.0f, 2.0f }, { 100.0f, 0.0f, 2.0f } },
    { { -100.0f, -50.0f, 2.0f }, { -50.0f, -50.0f, 2.0f }, { 0.0f, -50.0f, 2.0f }, { 50.0f, -50.0f, 2.0f }, { 100.0f, -50.0f, 2.0f } },
    { { -100.0f, -100.0f, 2.0f }, { -50.0f, -100.0f, 2.0f }, { 0.0f, -100.0f, 2.0f }, { 50.0f, -100.0f, 2.0f }, { 100.0f, -100.0f, 2.0f } },
};

/* @@PART1@@ */
/* @@PART2@@ */
/* the wheel that picks the winner among the players who drew: spin it to a random angle */
#define WHEEL_SCORE_SET() \
    for (i = 0; i < 4; i++) { \
        if (lbl_1_data_83C[i] >= 0) { \
            no--; \
            if (no == 0) { \
                MgModeScore[i] = 10; \
            } else { \
                MgModeScore[i] = 0; \
            } \
        } \
    }

#define WHEEL_BLINK() \
    for (i = 0; i < 100; i++) { \
        if (i / 5 % 2) { \
            HuSprAttrSet(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF); \
        } else { \
            HuSprAttrReset(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF); \
        } \
        HuPrcVSleep(); \
    } \
    HuSprAttrReset(lbl_1_bss_288, no, HUSPR_ATTR_DISPOFF);

void fn_1_9554(void)
{
    s16 no; /* also the "still turning" flag */
    s16 i;
    float speed; /* also the scale and the final angle */
    float dist;
    float rot;
    float brakeDist;

    if (lbl_1_bss_2B4 == 2 || lbl_1_bss_2B4 == 3 || lbl_1_bss_2B4 == 4) {
        HuAudFXPlay(1212);
        for (speed = 0.0f; speed < 1.0f; speed += 0.1f) {
            HuSprGrpScaleSet(lbl_1_bss_288, speed, speed);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_288, 1.0f, 1.0f);
        brakeDist = 0.0f;
        speed = 18.0f;
        while (speed > 0.0f) {
            speed -= 0.4f;
            if (speed <= 0.0f) {
                speed = 0.0f;
            }
            brakeDist += speed;
        }
        dist = 720.0f + frandmod(36) * 10;
        speed = dist + brakeDist;
        speed = (s32)speed % 360;
        if (lbl_1_bss_2B4 == 2) {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (160.0 <= speed && speed < 180.0f) {
                dist -= 20.0f;
            } else if (180.0f <= speed && speed <= 200.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        } else if (lbl_1_bss_2B4 == 3) {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (100.0f <= speed && speed < 120.0f) {
                dist -= 20.0f;
            } else if (120.0f <= speed && speed <= 140.0f) {
                dist += 20.0f;
            } else if (220.0f <= speed && speed < 240.0f) {
                dist -= 20.0f;
            } else if (240.0f <= speed && speed <= 260.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        } else {
            if (0.0f <= speed && speed <= 20.0f) {
                dist += 20.0f;
            } else if (70.0f <= speed && speed < 90.0f) {
                dist -= 20.0f;
            } else if (90.0f <= speed && speed <= 110.0f) {
                dist += 20.0f;
            } else if (160.0f <= speed && speed < 180.0f) {
                dist -= 20.0f;
            } else if (180.0f <= speed && speed <= 200.0f) {
                dist += 20.0f;
            } else if (250.0f <= speed && speed < 270.0f) {
                dist -= 20.0f;
            } else if (270.0f <= speed && speed <= 290.0f) {
                dist += 20.0f;
            } else if (340.0f <= speed && speed <= 360.0f) {
                dist -= 20.0f;
            }
        }
        lbl_1_data_AD8 = HuAudFXPlay(1215);
        no = TRUE;
        rot = speed = 0.0f;
        while (no) {
            rot += speed;
            if (rot >= 360.0f) {
                rot -= 360.0f;
            }
            HuSprZRotSet(lbl_1_bss_288, 1, rot);
            HuPrcVSleep();
            dist -= speed;
            if (dist > 0.0f) {
                speed += 0.4f;
                if (speed > 18.0f) {
                    speed = 18.0f;
                }
            } else {
                speed -= 0.4f;
                if (speed <= 0.0f) {
                    speed = 0.0f;
                    no = FALSE;
                }
            }
        }
        if (lbl_1_data_AD8 >= 0) {
            HuAudFXStop(lbl_1_data_AD8);
        }
        lbl_1_data_AD8 = -1;
        HuPrcVSleep();
        HuAudFXPlay(1214);
    }
    if (lbl_1_bss_2B4 == 2) {
        if (rot < 180.0f) {
            no = 2;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 180.0f) {
            no = 3;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    } else if (lbl_1_bss_2B4 == 3) {
        if (rot < 120.0f) {
            no = 2;
        } else if (rot < 240.0f) {
            no = 3;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 120.0f) {
            no = 3;
        } else if (rot < 240.0f) {
            no = 4;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    } else if (lbl_1_bss_2B4 == 4) {
        if (rot < 90.0f) {
            no = 2;
        } else if (rot < 180.0f) {
            no = 4;
        } else if (rot < 270.0f) {
            no = 3;
        } else {
            no = 1;
        }
        WHEEL_SCORE_SET();
        if (rot < 90.0f) {
            no = 3;
        } else if (rot < 180.0f) {
            no = 5;
        } else if (rot < 270.0f) {
            no = 4;
        } else {
            no = 2;
        }
        WHEEL_BLINK();
    }
    HuPrcVSleep();
}

void fn_1_A2A4(void)
{
    float scale;

    if (lbl_1_bss_2B4 == 2 || lbl_1_bss_2B4 == 3 || lbl_1_bss_2B4 == 4) {
        HuAudFXPlay(1212);
        for (scale = 1.0f; scale > 0.0f; scale -= 0.1f) {
            HuSprGrpScaleSet(lbl_1_bss_288, scale, scale);
            HuPrcVSleep();
        }
        HuSprGrpScaleSet(lbl_1_bss_288, 0.0f, 0.0f);
        HuSprGrpAttrSet(lbl_1_bss_288, HUSPR_ATTR_DISPOFF);
    }
}

/* the 20 puffs of confetti */
void fn_1_A3A0(void)
{
    ANIMDATA *anim;
    s16 i;
    s16 j;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;

    anim = HuSprAnimDataRead(DATANUM(DATA_mgmbingo, 14));
    for (i = 0; i < 20; i++) {
        lbl_1_bss_24C[i] = Hu3DParticleCreate(anim, 10);
        Hu3DModelPosSet(lbl_1_bss_24C[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_24C[i], 1.0f, 1.0f, 1.0f);
        Hu3DModelLayerSet(lbl_1_bss_24C[i], 2);
        Hu3DParticleTPLvlSet(lbl_1_bss_24C[i], 1.0f);
        Hu3DParticleBlendModeSet(lbl_1_bss_24C[i], HU3D_PARTICLE_BLEND_NORMAL);
        Hu3DParticleColSet(lbl_1_bss_24C[i], 255, 255, 255);
        Hu3DParticleScaleSet(lbl_1_bss_24C[i], 1.0f);
        Hu3DParticleHookSet(lbl_1_bss_24C[i], fn_1_A704);
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        data = particle->data;
        particle->work = NULL;
        particle->dataCnt = particle->emitCnt = 0;
        particle->pos.x = particle->pos.y = particle->pos.z = 0.0f;
        particle->unk_10.x = particle->unk_10.y = particle->unk_10.z = 0.0f;
        for (j = 0; j < particle->maxCnt; j++) {
            data[j].scale = 0.0f;
            data[j].time = data[j].parManId = 0;
            data[j].vel.x = data[j].vel.y = data[j].vel.z = 0.0f;
            data[j].accel.x = data[j].accel.y = data[j].accel.z = 0.0f;
            data[j].speedDecay = data[j].colorIdx = data[j].scaleBase = 0.0f;
        }
    }
}

/* time and parManId are the phases, speedDecay and colorIdx the widths of the sway across and down */
void fn_1_A704(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 activeF;
    float fall;

    data = particle->data;
    for (i = 0, activeF = FALSE; i < particle->maxCnt; i++) {
        if (data[i].scale) {
            activeF = TRUE;
            data[i].pos.x += data[i].vel.x;
            data[i].pos.z += data[i].vel.z;
            data[i].vel.x *= 0.9f;
            data[i].vel.z *= 0.9f;
            data[i].pos.y += data[i].accel.y;
            data[i].accel.y -= 0.4f;
            if (data[i].accel.y <= 0.0f) {
                data[i].accel.y = 0.0f;
                fall = data[i].colorIdx * HuSin(data[i].time);
                if (fall > 0.0f) {
                    fall *= -1.0f;
                }
                data[i].pos.y += fall;
                fall = data[i].speedDecay * HuSin(data[i].parManId);
                data[i].pos.x += fall;
                data[i].time = (data[i].time + 1) % 360;
                data[i].parManId = (data[i].parManId + 1) % 360;
            }
            if (particle->pos.y >= data[i].pos.y) {
                data[i].scale = 0.0f;
            }
        }
    }
    particle->dataCnt = activeF;
}

/* a puff at pos, falling 1000 units */
void fn_1_AAC8(HuVecF pos)
{
    HuVecF dir;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float rotY;

    data = NULL;
    for (i = 0; i < 20; i++) {
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        if (particle->dataCnt == 0) {
            data = particle->data;
            break;
        }
    }
    if (data != NULL) {
        particle->dataCnt = 1;
        particle->pos.y = pos.y - 1000.0f;
        for (i = 0; i < particle->maxCnt; i++) {
            data[i].scale = 10.0f;
            data[i].pos = pos;
            data[i].time = frandmod(4) * 90;
            data[i].parManId = data[i].time;
            rotY = 30.0f * frandmod(12);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_12BE0(0.0f, rotY, 0.0f, dir, &dir);
            data[i].vel.x = 10.0f * dir.x;
            data[i].vel.y = 0.0f;
            data[i].vel.z = 10.0f * dir.z;
            data[i].accel.x = 0.0f;
            data[i].accel.y = 11.1f + 0.1f * frandmod(20);
            data[i].accel.z = 0.0f;
            data[i].speedDecay = 1.0f + 0.1f * frandmod(10);
            data[i].colorIdx = 1.0f + 0.1f * frandmod(10);
            data[i].scaleBase = 0.0f;
            data[i].zRot = 45.0f * frandmod(8);
        }
    }
}

/* a larger puff at pos that ends at its height */
void fn_1_AEE8(HuVecF pos)
{
    HuVecF dir;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float rotY;

    data = NULL;
    for (i = 0; i < 20; i++) {
        particle = Hu3DData[lbl_1_bss_24C[i]].hookData;
        if (particle->dataCnt == 0) {
            data = particle->data;
            break;
        }
    }
    if (data != NULL) {
        particle->dataCnt = 1;
        particle->pos.y = pos.y;
        for (i = 0; i < particle->maxCnt; i++) {
            data[i].scale = 15.0f;
            data[i].pos = pos;
            data[i].time = frandmod(4) * 90;
            data[i].parManId = data[i].time;
            rotY = 30.0f * frandmod(12);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            fn_1_12BE0(0.0f, rotY, 0.0f, dir, &dir);
            data[i].vel.x = 10.0f * dir.x;
            data[i].vel.y = 0.0f;
            data[i].vel.z = 10.0f * dir.z;
            data[i].accel.x = 0.0f;
            data[i].accel.y = 11.1f + 0.1f * frandmod(20);
            data[i].accel.z = 0.0f;
            data[i].speedDecay = 1.0f + 0.1f * frandmod(10);
            data[i].colorIdx = 1.0f + 0.1f * frandmod(10);
            data[i].scaleBase = 0.0f;
            data[i].zRot = 45.0f * frandmod(8);
        }
    }
}

/* the 13 rockets of the final scene */
void fn_1_B2F8(void)
{
    s16 i;
    OMOBJ *obj;

    lbl_1_bss_248 = obj = omAddObjEx(lbl_1_bss_B00, 0x1000, 13, 0, OM_GRP_NONE, fn_1_B524);
    obj->stat |= OM_STAT_MODELPAUSE;
    obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
    obj->mdlId[0] = Hu3DModelCreateData(DATANUM(DATA_mgmbingo, 9));
    Hu3DModelCameraSet(obj->mdlId[0], 1);
    Hu3DModelLayerSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(obj->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(obj->mdlId[0], 3.0f, 3.0f, 3.0f);
    Hu3DMotionSpeedSet(obj->mdlId[0], 2.0f);
    for (i = 1; i < 13; i++) {
        obj->mdlId[i] = Hu3DModelLink(obj->mdlId[0]);
        Hu3DModelScaleSet(obj->mdlId[i], 3.0f, 3.0f, 3.0f);
    }
}

void fn_1_B498(void)
{
    s16 i;

    lbl_1_bss_248->work[0] = 1;
    for (i = 0; i < 13; i++) {
        lbl_1_bss_F4[i] = frandmod(5) * 8;
    }
    lbl_1_bss_A30->work[1] = 0;
}

void fn_1_B524(OMOBJ *obj)
{
    HuVecF pos;
    s16 i;
    float rotX;
    float rotY;

    if (obj->work[0] == 0) {
        for (i = 0; i < 13; i++) {
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        }
        return;
    }
    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_F4[i] > 0) {
            if (lbl_1_bss_F4[i] != 0x7FFF) {
                lbl_1_bss_F4[i]--;
            }
            Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        } else if (lbl_1_bss_F4[i] == 0) {
            lbl_1_bss_F4[i] = -1;
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            pos.x = -300.0f + frandmod(601);
            pos.y = 2150.0f;
            pos.z = frandmod(300) - 150.0f;
            if (pos.z < 0.0f) {
                pos.z -= 150.0f;
            } else {
                pos.z += 150.0f;
            }
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            lbl_1_bss_1AC[i].x = lbl_1_bss_1AC[i].y = 0.0f;
            lbl_1_bss_1AC[i].z = 1.0f;
            rotX = frandmod(21) + 310;
            if (pos.z > 0.0f) {
                rotY = 20 + frandmod(71) + frandmod(2) * 250;
            } else {
                rotY = 90 + frandmod(31) + frandmod(2) * 150;
            }
            fn_1_12BE0(rotX, rotY, 0.0f, lbl_1_bss_1AC[i], &lbl_1_bss_1AC[i]);
            Hu3DModelRotSet(obj->mdlId[i], rotX, rotY, 0.0f);
            lbl_1_bss_110[i].x = 0.1 * lbl_1_bss_1AC[i].x;
            lbl_1_bss_110[i].y = 0.1 * lbl_1_bss_1AC[i].y;
            lbl_1_bss_110[i].z = 0.1 * lbl_1_bss_1AC[i].z;
            fn_1_AEE8(pos);
        } else {
            Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            Hu3DModelPosGet(obj->mdlId[i], &pos);
            lbl_1_bss_110[i].x += 0.1 * lbl_1_bss_1AC[i].x;
            if (lbl_1_bss_110[i].x > 5.0f * lbl_1_bss_1AC[i].x) {
                lbl_1_bss_110[i].x = 5.0f * lbl_1_bss_1AC[i].x;
            }
            lbl_1_bss_110[i].y += 0.1 * lbl_1_bss_1AC[i].y;
            if (lbl_1_bss_110[i].y > 5.0f * lbl_1_bss_1AC[i].y) {
                lbl_1_bss_110[i].y = 5.0f * lbl_1_bss_1AC[i].y;
            }
            lbl_1_bss_110[i].z += 0.1 * lbl_1_bss_1AC[i].z;
            if (lbl_1_bss_110[i].z > 5.0f * lbl_1_bss_1AC[i].z) {
                lbl_1_bss_110[i].z = 5.0f * lbl_1_bss_1AC[i].z;
            }
            pos.x += lbl_1_bss_110[i].x;
            pos.y += lbl_1_bss_110[i].y;
            pos.z += lbl_1_bss_110[i].z;
            Hu3DModelPosSetV(obj->mdlId[i], &pos);
            if (pos.x < -600.0f || 600.0f < pos.x) {
                lbl_1_bss_F4[i] = 0x7FFF;
            }
        }
    }
}

/* hide the cards for the final scene */
void fn_1_BDB4(void)
{
    s16 i;
    s16 j;

    lbl_1_bss_F0 = 1;
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 7], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 11], HU3D_ATTR_DISPOFF);
        for (j = 0; j < 12; j++) {
            Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[23 + i * 12 + j], HU3D_ATTR_DISPOFF);
        }
        for (j = 0; j < 2; j++) {
            Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[15 + i * 2 + j], HU3D_ATTR_DISPOFF);
        }
        Hu3DModelAttrSet(lbl_1_bss_A30->mdlId[i + 3], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelShadowMapObjSet(lbl_1_bss_A30->mdlId[0], lbl_1_data_5A0);
}

/* @@END@@ */
