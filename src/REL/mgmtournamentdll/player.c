/* The four players: models, motions, movement and bracket queries (0x6278 to 0xD544) */
/* Retail does not carry math.h's sqrtf statics in this file's .rodata:
 * keep include/math.h out and declare what this file uses. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);
#include "REL/mgmtournamentdll/mgmtournament.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamemes.h"
#include "game/hsfex.h"
#include "humath.h"
#include "string.h"

/* frandmod is called unprototyped: game/frand.h stays out of this file */

/* .bss is laid out in reverse definition order */
OMOBJ *lbl_1_bss_114[4];
HU3D_PARMANID lbl_1_bss_10C[4];
s16 lbl_1_bss_10A;
s16 lbl_1_bss_108;

s32 lbl_1_data_510[13] = {
    0x930000, 0x930001, 0x930002, 0x930003, 0x930004, 0x8E0078, 0x930006,
    0x930028, 0x930024, 0x930025, 0x930022, 0x930016, 0x930077,
};
float lbl_1_data_544 = 6.0f;
HuVecF lbl_1_data_548[4] = {
    { -300.0f, -1550.0f, 1600.0f }, { -100.0f, -1550.0f, 1600.0f }, { 100.0f, -1550.0f, 1600.0f }, { 300.0f, -1550.0f, 1600.0f },
};
MGT_MOTION lbl_1_data_578[14] = {
    { 0, 0.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 0, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 1, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 2, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 3, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 4, 0.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 6, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 7, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 8, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 9, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 10, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 11, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 12, 8.0f, HU3D_MOTATTR_LOOP, TRUE, FALSE },
    { 5, 8.0f, HU3D_MOTATTR_LOOP, TRUE, TRUE },
};

void fn_1_6278(OMOBJ *obj, s16 motNo)
{
    MGT_PLAYER *player = obj->data;
    s16 motId;

    if (player->playerNo < 0 || player->playerNo >= 4 || motNo < 0 || motNo >= 14) {
        return;
    }
    if (player->motNo != motNo) {
        motId = lbl_1_data_578[motNo].motId;
        if (motId != -1) {
            if (lbl_1_data_578[motNo].shiftTime <= 1.0f) {
                CharMotionSet(player->charNo, obj->mtnId[motId]);
                Hu3DModelAttrReset(obj->mdlId[0], Hu3DModelMotionAttrGet(obj->mdlId[0]) | HU3D_MOTATTR);
                CharModelAttrSet(player->charNo, lbl_1_data_578[motNo].attr);
            } else {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
                CharMotionShiftSet(player->charNo, obj->mtnId[motId], 0.0f, lbl_1_data_578[motNo].shiftTime, lbl_1_data_578[motNo].attr);
            }
            if (lbl_1_data_578[motNo].loopF) {
                Hu3DMotionAttrSet(obj->mtnId[motId], 1);
            } else {
                Hu3DMotionAttrSet(obj->mtnId[motId], 1);
            }
            CharModelVoiceFlagSet(player->charNo, lbl_1_data_578[motNo].voiceF);
        }
        player->motNo = motNo;
        if (player->motNo == 0) {
            player->motNo = 1;
        }
    }
}

void fn_1_64A8(void)
{
    s16 round = fn_1_A42C();
    s16 i;

    for (i = 0; i < 4; i++) {
        if (round == 0) {
            if (MgModeWorkInt[i] == 0) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i] == 1) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i] == 3) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                GwPlayerConf[i].grpNo = 0;
            } else if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                GwPlayerConf[i].grpNo = 1;
            } else {
                GwPlayerConf[i].grpNo = 2;
            }
        }
    }
}

void fn_1_68A4(HuVecF *dst, HuVecF *start, HuVecF *end, float maxTime, float time)
{
    float timeTbl[4];
    float value[4];

    timeTbl[0] = -1.0f * maxTime;
    timeTbl[1] = 0.0f;
    timeTbl[2] = maxTime;
    timeTbl[3] = 2.0f * maxTime;
    time = maxTime * HuSin(90.0f * (time / maxTime));
    value[0] = start->x;
    value[1] = start->x;
    value[2] = end->x;
    value[3] = end->x;
    dst->x = InterpolateBMLine(value, timeTbl, time);
    value[0] = start->y;
    value[1] = start->y;
    value[2] = end->y;
    value[3] = end->y;
    dst->y = InterpolateBMLine(value, timeTbl, time);
    value[0] = start->z;
    value[1] = start->z;
    value[2] = end->z;
    value[3] = end->z;
    dst->z = InterpolateBMLine(value, timeTbl, time);
}

BOOL fn_1_6A24(void)
{
    s16 round = fn_1_A42C();
    s16 comNum = 0;
    s16 i;
    MGT_PLAYER *player;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_114[i]->data;
        if (round == 0) {
            if (MgModeWorkInt[i] == 0 && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i] == 1 && player->comF) {
                comNum++;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2 && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i] == 3 && player->comF) {
                comNum++;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) && player->comF) {
                comNum++;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) && player->comF) {
                comNum++;
            }
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) && player->comF) {
                comNum++;
            }
        }
    }
    if (comNum >= 2) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_6D78(void)
{
    s16 round = fn_1_A42C();
    s16 i;
    s16 playerNo1;
    s16 playerNo2;
    MGT_PLAYER *player1;
    MGT_PLAYER *player2;

    for (i = 0; i < 4; i++) {
        if (round == 0) {
            if (MgModeWorkInt[i] == 0) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i] == 1) {
                playerNo2 = i;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i] == 3) {
                playerNo2 = i;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                playerNo2 = i;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                playerNo2 = i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (!CheckFlag(FLAGNUM(FLAG_GROUP_COMMON, 15))) {
            GwPlayer[i].mgCoinBonus = 0;
        }
    }
    player1 = lbl_1_bss_114[playerNo1]->data;
    player2 = lbl_1_bss_114[playerNo2]->data;
    if (player1->comDif > player2->comDif) {
        round = player1->comDif - player2->comDif;
        if (round == 1) {
            round = 65;
        } else if (round == 2) {
            round = 75;
        } else {
            round = 85;
        }
        if (frandmod(100) < round) {
            round = playerNo1;
        } else {
            round = playerNo2;
        }
    } else if (player2->comDif > player1->comDif) {
        round = player2->comDif - player1->comDif;
        if (round == 1) {
            round = 65;
        } else if (round == 2) {
            round = 75;
        } else {
            round = 85;
        }
        if (frandmod(100) < round) {
            round = playerNo2;
        } else {
            round = playerNo1;
        }
    } else {
        round = 50;
        if (frandmod(100) < round) {
            round = playerNo1;
        } else {
            round = playerNo2;
        }
    }
    if (!CheckFlag(FLAGNUM(FLAG_GROUP_COMMON, 15))) {
        GwPlayer[round].mgCoinBonus = 10;
    }
}

/* The two players of the current match */
void fn_1_71E8(s16 *playerNo1, s16 *playerNo2)
{
    s16 round = fn_1_A42C();
    s16 i;
    for (i = 0; i < 4; i++) {
        if (round == 0) {
            if (MgModeWorkInt[i] == 0) {
                *playerNo1 = i;
            } else if (MgModeWorkInt[i] == 1) {
                *playerNo2 = i;
            }
        } else if (round == 1) {
            if (MgModeWorkInt[i] == 2) {
                *playerNo1 = i;
            } else if (MgModeWorkInt[i] == 3) {
                *playerNo2 = i;
            }
        } else if (round == 2) {
            if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                *playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 2 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                *playerNo2 = i;
            }
        } else {
            if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1)) {
                *playerNo1 = i;
            } else if (MgModeWorkInt[i + 4] == 1 && (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3)) {
                *playerNo2 = i;
            }
        }
    }
}

void fn_1_74BC(void)
{
    OMOBJ *obj;
    MGT_PLAYER *player;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_12C, 0x1200, 1, 13, -1, fn_1_8238);
        lbl_1_bss_114[i] = obj;
        obj->stat |= 0x100;
        obj->work[0] = obj->work[1] = obj->work[2] = obj->work[3] = 0;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MGT_PLAYER), HU_MEMNUM_OVL);
        memset(obj->data, 0, sizeof(MGT_PLAYER));
        player = obj->data;
        player->playerNo = (s16)i;
        player->charNo = GwPlayerConf[i].charNo;
        player->padNo = GwPlayerConf[i].padNo;
        player->grpNo = GwPlayerConf[i].grpNo;
        player->comF = GwPlayerConf[i].type;
        player->comDif = GwPlayerConf[i].comDif;
        player->mode = MGT_MODE_STAND;
        obj->mdlId[0] = CharModelCreate(player->charNo, 2);
        for (j = 0; j < 13; j++) {
            obj->mtnId[j] = CharMotionCreate(player->charNo, lbl_1_data_510[j]);
        }
        CharMotionDataClose(player->charNo);
        player->motNo = -1;
        fn_1_6278(obj, 0);
        Hu3DModelCameraSet(obj->mdlId[0], HU3D_CAM0);
        Hu3DModelLayerSet(obj->mdlId[0], 1);
        Hu3DModelShadowSet(obj->mdlId[0]);
        player->height = CharModelHeightGet(player->charNo);
        player->pos = lbl_1_data_548[i];
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
        player->rot.x = player->rot.y = player->rot.z = 0.0f;
        Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
        Hu3DLLightCreate(obj->mdlId[0], 0.0f, 1500.0f, 1500.0f, 0.0f, -0.7f, -0.7f, 192, 192, 192);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_510[8], FALSE);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_510[3], FALSE);
    }
    CharEffectLayerSet(4);
    fn_1_A1F4();
}

/* Back from a minigame: restore the saved positions */
void fn_1_7924(void)
{
    OMOBJ *obj;
    MGT_PLAYER *player;
    s16 i;
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_114[i];
        player = obj->data;
        Hu3DModelLayerSet(obj->mdlId[0], 4);
        player->pos.x = MgModeWorkFloat[i];
        player->pos.y = MgModeWorkFloat[i + 4];
        player->pos.z = MgModeWorkFloat[i + 8];
        Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
        if (MgModeWorkInt[i + 4] == 3) {
            player->mode = MGT_MODE_OUT;
            CharMotionVoiceOnSet(player->charNo, lbl_1_data_510[11], FALSE);
            fn_1_6278(obj, 11);
        }
    }
}

s16 fn_1_7BC0(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    s16 charNo = player->charNo;
    return charNo;
}

s16 fn_1_7C00(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    s16 type = player->comF;
    return type;
}

s16 fn_1_7C44(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    return player->padNo;
}

/* The players' mean position */
void fn_1_7C78(HuVecF *pos)
{
    MGT_PLAYER *player;
    s16 i;
    pos->x = pos->y = pos->z = 0.0f;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_114[i]->data;
        pos->x += player->pos.x;
        pos->y += player->pos.y;
        pos->z += player->pos.z;
    }
    pos->x /= 4.0f;
    pos->y /= 4.0f;
    pos->z /= 4.0f;
}

void fn_1_7D58(s16 no, s16 winF)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    if (winF) {
        player->mode = MGT_MODE_WIN_LOOP;
    } else {
        player->mode = MGT_MODE_LOSE_LOOP;
    }
}

void fn_1_7DA8(s16 no, s16 winF)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    if (winF) {
        player->mode = MGT_MODE_MGWIN;
    } else {
        player->mode = MGT_MODE_MGLOSE;
    }
}

void fn_1_7DF8(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    lbl_1_bss_114[no]->work[1] = 0;
    player->mode = MGT_MODE_LOOK;
}

void fn_1_7E50(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    lbl_1_bss_114[no]->work[1] = 1;
    player->mode = MGT_MODE_LOOK;
}

/* End a looping reaction */
void fn_1_7EA8(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    if (player->mode == 10 || player->mode == 11) {
        player->mode = 12;
    }
    if (player->mode == 13 || player->mode == 14) {
        player->mode = 15;
    }
    if (player->mode == 16 || player->mode == 17) {
        player->mode = 18;
    }
    if (player->mode == 19 || player->mode == 20) {
        player->mode = 21;
    }
    if (player->mode == 25 || player->mode == 26) {
        player->mode = 27;
    }
}

void fn_1_7F78(s16 no, HuVecF pos)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    player->mode = MGT_MODE_WALK;
    player->targetPos = pos;
}

void fn_1_7FC8(s16 no, HuVecF pos)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    player->mode = MGT_MODE_JUMP;
    player->targetPos = pos;
}

void fn_1_8018(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    if (player->mode != 7 && player->mode != 8 && player->mode != 9) {
        player->mode = MGT_MODE_FALL;
        lbl_1_bss_114[no]->work[0] = 0;
    }
}

void fn_1_8094(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    player->mode = MGT_MODE_CHAMPION;
}

/* Has the player finished moving? */
s16 fn_1_80CC(s16 no)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    if (player->mode == MGT_MODE_STAND || player->mode == MGT_MODE_OUT || player->mode == MGT_MODE_CHAMPION_LOOP) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void fn_1_812C(s16 no, HuVecF pos)
{
    MGT_PLAYER *player = lbl_1_bss_114[no]->data;
    player->pos = pos;
    player->targetPos = pos;
}

/* Save the positions over a minigame */
void fn_1_818C(void)
{
    MGT_PLAYER *player;
    s16 i;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_114[i]->data;
        MgModeWorkFloat[i] = player->pos.x;
        MgModeWorkFloat[i + 4] = player->pos.y;
        MgModeWorkFloat[i + 8] = player->pos.z;
    }
}

/* Turn towards dir by 10 degrees a frame; dot holds the facing, then the angle left */
#define PLAYER_TURN(hit) \
    if (dot >= 0.0f) { \
        vec.x = 1.0f; \
        vec.y = vec.z = 0.0f; \
        fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec); \
        dot = VECDotProduct(&vec, &dir); \
        if (dot >= 0.0f) { \
            player->rot.y += 10.0f; \
        } else { \
            player->rot.y -= 10.0f; \
        } \
        vec.x = vec.y = 0.0f; \
        vec.z = 1.0f; \
        fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec); \
        dot = HuAtan(dir.x, dir.z); \
        dot -= HuAtan(vec.x, vec.z); \
        if ((int)dot >= 360) { \
            dot -= 360.0f; \
        } \
        if ((int)dot <= -360) { \
            dot += 360.0f; \
        } \
        if ((int)dot > -10 && (int)dot < 10) { \
            player->rot.y = HuAtan(dir.x, dir.z); \
            hit \
        } \
    } else { \
        vec.x = 1.0f; \
        vec.y = vec.z = 0.0f; \
        fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec); \
        dot = VECDotProduct(&vec, &dir); \
        if (dot >= 0.0f) { \
            player->rot.y += 10.0f; \
        } else { \
            player->rot.y -= 10.0f; \
        } \
    }

/* The player object */
void fn_1_8238(OMOBJ *obj)
{
    MGT_PLAYER *player = obj->data;
    HuVecF vec;
    HuVecF dir;
    float dot;
    float maxTime;
    s16 value; /* cup model, voice pan or match */
    switch (player->mode) {
        case 0:
            fn_1_6278(obj, 1);
            break;
        case 1:
            fn_1_6278(obj, 2);
            VECSubtract(&player->targetPos, &player->pos, &vec);
            vec.y = 0.0f;
            fn_1_E378(&vec, &dir);
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec);
            dot = VECDotProduct(&vec, &dir);
            PLAYER_TURN(
                player->mode = 2;
            )
            break;
        case 2:
            fn_1_6278(obj, 3);
            VECSubtract(&player->targetPos, &player->pos, &vec);
            if (VECSquareMag(&vec) <= lbl_1_data_544 * lbl_1_data_544) {
                player->pos = player->targetPos;
                player->mode = 3;
            } else {
                fn_1_E378(&vec, &dir);
                VECScale(&dir, &vec, lbl_1_data_544);
                dir = player->pos;
                VECAdd(&vec, &dir, &player->pos);
            }
            break;
        case 3:
            fn_1_6278(obj, 2);
            dir.x = dir.y = 0.0f;
            dir.z = 1.0f;
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec);
            dot = VECDotProduct(&vec, &dir);
            PLAYER_TURN(
                player->mode = MGT_MODE_STAND;
            )
            break;
        case 4:
            fn_1_6278(obj, 2);
            VECSubtract(&player->targetPos, &player->pos, &vec);
            vec.y = 0.0f;
            fn_1_E378(&vec, &dir);
            vec.x = vec.y = 0.0f;
            vec.z = 1.0f;
            fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec);
            dot = VECDotProduct(&vec, &dir);
            PLAYER_TURN(
                fn_1_6278(obj, 4);
                _CharFXPlay(player->charNo, 593, FALSE);
                player->mode = 5;
                player->vel.x = player->vel.y = player->vel.z = 0.0f;
                player->vel.y = 14.0f;
            )
            player->startPos = player->pos;
            obj->work[2] = 0;
            break;
        case 5:
            if (player->motNo == 4 && CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], MGT_MOTATTR_PAUSE_ALL);
            }
            VECSubtract(&player->targetPos, &player->pos, &vec);
            if (VECSquareMag(&vec) > lbl_1_data_544 * lbl_1_data_544) {
                fn_1_E378(&vec, &dir);
                VECScale(&dir, &vec, 1.0f + lbl_1_data_544);
                dir = player->pos;
                VECAdd(&vec, &dir, &player->pos);
            } else {
                player->pos.x = player->targetPos.x;
                player->pos.z = player->targetPos.z;
            }
            player->vel.y -= 0.4f;
            if (player->pos.y < player->targetPos.y - 14.0f) {
                player->vel.y = 14.0f;
            }
            player->pos.y += player->vel.y;
            VECSubtract(&player->targetPos, &player->pos, &vec);
            vec.y = 0.0f;
            if (VECMag(&vec) <= 150.0f && player->vel.y < 0.0f && player->pos.y <= 10.0f + player->targetPos.y) {
                obj->work[0] = 0;
                player->pos.y = player->targetPos.y;
                VECSubtract(&player->targetPos, &player->pos, &player->vel);
                VECScale(&player->vel, &player->vel, 0.1f);
                Hu3DModelAttrReset(obj->mdlId[0], MGT_MOTATTR_PAUSE_ALL);
                fn_1_6278(obj, 5);
                player->mode = 6;
            }
            break;
        case 6:
            if (player->motNo != 2) {
                if (CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                    fn_1_6278(obj, 2);
                }
            } else {
                dir.x = dir.y = 0.0f;
                dir.z = 1.0f;
                vec.x = vec.y = 0.0f;
                vec.z = 1.0f;
                fn_1_E4D0(0.0f, player->rot.y, 0.0f, vec, &vec);
                dot = VECDotProduct(&vec, &dir);
                PLAYER_TURN(
                    player->mode = MGT_MODE_STAND;
                )
            }
            if (obj->work[0] < 10) {
                player->pos.x += player->vel.x;
                player->pos.z += player->vel.z;
                obj->work[0]++;
                if (obj->work[0] >= 10) {
                    player->pos = player->targetPos;
                }
            }
            break;
        case 7:
            fn_1_6278(obj, 10);
            if (CharMotionShiftIDGet(player->charNo) < 0) {
                player->mode = 8;
                player->vel.x = player->vel.z = 0.0f;
                player->vel.y = 10.0f;
            } else if (obj->work[0] < 8) {
                player->rot.x = 5.0f * obj->work[0];
                obj->work[0]++;
            }
            break;
        case 8:
            player->vel.y -= 0.4f;
            player->pos.y += player->vel.y;
            if ((int)player->pos.y <= -500) {
                fn_1_6278(obj, 11);
                player->pos.y = -500.0f;
                player->mode = MGT_MODE_OUT;
                player->vel.x = player->vel.y = player->vel.z = 0.0f;
                player->rot.x = 0.0f;
            }
            break;
        case 9:
            break;
        case 10:
            fn_1_6278(obj, 6);
            player->mode = 11;
            break;
        case 11:
            if (CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 12:
            fn_1_6278(obj, 1);
            player->mode = MGT_MODE_STAND;
            break;
        case 13:
            fn_1_6278(obj, 7);
            player->mode = 14;
            break;
        case 14:
            if (CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 15:
            fn_1_6278(obj, 1);
            player->mode = MGT_MODE_STAND;
            break;
        case 16:
            fn_1_6278(obj, 8);
            _CharFXPlay(player->charNo, 579, FALSE);
            player->mode = 17;
            break;
        case 17:
            if (CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 18:
            fn_1_6278(obj, 1);
            player->mode = MGT_MODE_STAND;
            break;
        case 19:
            fn_1_6278(obj, 9);
            player->mode = 20;
            break;
        case 20:
            if (CharMotionShiftIDGet(player->charNo) < 0 && Hu3DData[obj->mdlId[0]].motWork.speed + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], HU3D_MOTATTR_PAUSE);
            }
            break;
        case 21:
            fn_1_6278(obj, 1);
            player->mode = MGT_MODE_STAND;
            break;
        case 22:
            if (player->motNo != 2) {
                fn_1_6278(obj, 2);
                player->rot.x = player->rot.y = player->rot.z = 0.0f;
            } else {
                player->rot.y += 10.0f;
                if (180.0f <= player->rot.y) {
                    fn_1_6278(obj, 12);
                    player->mode = 23;
                    CharFXPlay(player->charNo, 577);
                }
            }
            break;
        case 23:
            if (CharMotionShiftIDGet(player->charNo) < 0 && 0.1f + CharMotionTimeGet(player->charNo) >= 15.0f) {
                value = fn_1_3F00();
                Hu3DModelPosSet(value, 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(value, 0.0f, 180.0f, 0.0f);
                Hu3DModelHookSet(obj->mdlId[0], "f-itemhook-r", value);
                player->mode = MGT_MODE_CHAMPION_LOOP;
            }
            break;
        case 24:
            if (CharMotionShiftIDGet(player->charNo) < 0 && 1.0f + CharMotionTimeGet(player->charNo) >= CharMotionMaxTimeGet(player->charNo)) {
                Hu3DModelAttrSet(obj->mdlId[0], MGT_MOTATTR_PAUSE_ALL);
            }
            value = fn_1_3F00();
            Hu3DModelPosGet(value, &vec);
            Hu3DModelRotGet(value, &dir);
            if (vec.y < 50.0f) {
                vec.y += 5.0f;
            }
            if (vec.y >= 50.0f) {
                vec.y = 50.0f;
            }
            if (dir.y < 360.0f) {
                dir.y += 6.0f;
            }
            if (dir.y >= 360.0f) {
                dir.y = 360.0f;
            }
            Hu3DModelPosSetV(value, &vec);
            Hu3DModelRotSetV(value, &dir);
            break;
        case 25:
            fn_1_6278(obj, 13);
            player->rot.y = 0.0f;
            player->mode = 26;
            Hu3D3Dto2D(&player->pos, HU3D_CAM0, &vec);
            value = (int)(64.0f * (vec.x / 576.0f)) + 32;
            if (value < 32) {
                value = 32;
            }
            if (value > 96) {
                value = 96;
            }
            CharFXPlayPan(player->charNo, 579, value);
            break;
        case 26:
            if (obj->work[1]) {
                value = fn_1_A42C();
                if ((value == 0 || value == 1) && (MgModeWorkInt[player->playerNo] == 0 || MgModeWorkInt[player->playerNo] == 2) && MgModeWorkInt[player->playerNo + 4] == 2) {
                    player->rot.y += 3.0f;
                    if (player->rot.y > 45.0f) {
                        player->rot.y = 45.0f;
                    }
                } else if ((value == 0 || value == 1) && (MgModeWorkInt[player->playerNo] == 1 || MgModeWorkInt[player->playerNo] == 3) && MgModeWorkInt[player->playerNo + 4] == 2) {
                    player->rot.y -= 3.0f;
                    if (player->rot.y < -45.0f) {
                        player->rot.y = -45.0f;
                    }
                } else if (value == 2 && (MgModeWorkInt[player->playerNo] == 0 || MgModeWorkInt[player->playerNo] == 1) && MgModeWorkInt[player->playerNo + 4] == 2) {
                    player->rot.y += 3.0f;
                    if (player->rot.y > 45.0f) {
                        player->rot.y = 45.0f;
                    }
                } else if (value == 2 && (MgModeWorkInt[player->playerNo] == 2 || MgModeWorkInt[player->playerNo] == 3) && MgModeWorkInt[player->playerNo + 4] == 2) {
                    player->rot.y -= 3.0f;
                    if (player->rot.y < -45.0f) {
                        player->rot.y = -45.0f;
                    }
                } else if (value == 3 && (MgModeWorkInt[player->playerNo] == 0 || MgModeWorkInt[player->playerNo] == 1) && MgModeWorkInt[player->playerNo + 4] == 1) {
                    player->rot.y += 3.0f;
                    if (player->rot.y > 45.0f) {
                        player->rot.y = 45.0f;
                    }
                } else if (value == 3 && (MgModeWorkInt[player->playerNo] == 2 || MgModeWorkInt[player->playerNo] == 3) && MgModeWorkInt[player->playerNo + 4] == 1) {
                    player->rot.y -= 3.0f;
                    if (player->rot.y < -45.0f) {
                        player->rot.y = -45.0f;
                    }
                }
            }
            break;
        case 27:
            fn_1_6278(obj, 1);
            player->mode = MGT_MODE_STAND;
            break;
    }
    Hu3DModelRotSetV(obj->mdlId[0], &player->rot);
    Hu3DModelPosSetV(obj->mdlId[0], &player->pos);
    fn_1_A35C(player->playerNo, &player->pos);
}

HU3D_PARMAN_PARAM lbl_1_data_710 = {
    50, 0, 2.0f, 40.0f, 45.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.01f, 40.0f, 0.99f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 16 }, { 255, 64, 32, 16 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

/* One star effect a player */
void fn_1_A1F4(void)
{
    s16 i;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_10C[i] = Hu3DParManCreate(HuSprAnimDataRead(0x210001), 100, &lbl_1_data_710);
        Hu3DParManAttrSet(lbl_1_bss_10C[i], 100);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(lbl_1_bss_10C[i]), 1);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(lbl_1_bss_10C[i]), HU3D_CAM0);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(lbl_1_bss_10C[i]), 4);
        Hu3DParManRotSet(lbl_1_bss_10C[i], 90.0f, 0.0f, 0.0f);
        Hu3DParManAttrSet(lbl_1_bss_10C[i], HU3D_PARMAN_ATTR_TIMEUP);
    }
}

void fn_1_A35C(s16 no, HuVecF *pos)
{
    Hu3DParManPosSet(lbl_1_bss_10C[no], pos->x, pos->y, pos->z);
}

void fn_1_A3B0(s16 no, BOOL dispF)
{
    if (dispF) {
        Hu3DParManAttrReset(lbl_1_bss_10C[no], HU3D_PARMAN_ATTR_TIMEUP);
    } else {
        Hu3DParManAttrSet(lbl_1_bss_10C[no], HU3D_PARMAN_ATTR_TIMEUP);
    }
}

/* The next match: 0, 1 the semi-finals, 2 the final, 3 the match for third place */
s16 fn_1_A42C(void)
{
    s16 i;
    s16 no1;
    s16 no2;
    for (i = 0; i < 4; i++) {
        if (MgModeWorkInt[i] == 0) {
            no1 = i;
        }
        if (MgModeWorkInt[i] == 1) {
            no2 = i;
        }
    }
    if (MgModeWorkInt[no1 + 4] == MgModeWorkInt[no2 + 4]) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (MgModeWorkInt[i] == 2) {
            no1 = i;
        }
        if (MgModeWorkInt[i] == 3) {
            no2 = i;
        }
    }
    if (MgModeWorkInt[no1 + 4] == MgModeWorkInt[no2 + 4]) {
        return 1;
    }
    no1 = no2 = -1;
    for (i = 0; i < 4; i++) {
        if ((MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) && MgModeWorkInt[i + 4] == 2) {
            no1 = i;
        }
        if ((MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) && MgModeWorkInt[i + 4] == 2) {
            no2 = i;
        }
    }
    if (no1 >= 0 && no2 >= 0) {
        return 2;
    }
    return 3;
}

HuVecF lbl_1_data_760[4] = {
    { -120.0f, -1550.0f, 250.0f }, { -60.0f, -1550.0f, 250.0f }, { 60.0f, -1550.0f, 250.0f }, { 120.0f, -1550.0f, 250.0f }
};
HuVecF lbl_1_data_790[4] = {
    { -600.0f, -500.0f, -150.0f }, { -200.0f, -500.0f, -150.0f }, { 200.0f, -500.0f, -150.0f }, { 600.0f, -500.0f, -150.0f }
};

/* The players walk in, then the draw */
void fn_1_A6B4(void)
{
    s16 busy;
    s16 i;
    float speed = lbl_1_data_544;
    lbl_1_data_544 = 12.0f;
    fn_1_7F78(1, lbl_1_data_760[1]);
    fn_1_7F78(2, lbl_1_data_760[2]);
    HuPrcSleep(30);
    fn_1_7F78(0, lbl_1_data_760[0]);
    fn_1_7F78(3, lbl_1_data_760[3]);
    busy = TRUE;
    while (busy) {
        busy = FALSE;
        for (i = 0; i < 4; i++) {
            if (!fn_1_80CC(i)) {
                busy = TRUE;
            }
        }
        HuPrcVSleep();
    }
    lbl_1_data_544 = speed;
    fn_1_AA04();
    for (i = 0; i < 4; i++) {
        fn_1_812C(i, lbl_1_data_790[MgModeWorkInt[i]]);
    }
    lbl_1_bss_D8 = 1;
    fn_1_3394(0, 1);
    fn_1_3394(1, 1);
    fn_1_3394(2, 1);
    fn_1_3394(3, 1);
    fn_1_3394(4, 0);
    fn_1_3394(5, 0);
    fn_1_3394(6, 0);
}

/* Draw the bracket */
void fn_1_AA04(void)
{
    s16 i;
    s16 j;
    int temp;
    for (i = 0; i < 4; i++) {
        MgModeWorkInt[i + 4] = 2;
    }
    for (i = 0; i < 4; i++) {
        MgModeWorkInt[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = i + 1; j < 4; j++) {
            if (frandmod(100) < 50) {
                temp = MgModeWorkInt[i];
                MgModeWorkInt[i] = MgModeWorkInt[j];
                MgModeWorkInt[j] = temp;
            }
        }
    }
}

HuVecF lbl_1_data_7C0[4] = {
    { -600.0f, -500.0f, 300.0f }, { -200.0f, -500.0f, 300.0f }, { 200.0f, -500.0f, 300.0f }, { 600.0f, -500.0f, 300.0f }
};
HuVecF lbl_1_data_7F0[4] = {
    { -600.0f, 0.0f, 0.0f }, { -200.0f, 0.0f, 0.0f }, { 200.0f, 0.0f, 0.0f }, { 600.0f, 0.0f, 0.0f }
};

void fn_1_AB48(void)
{
    s16 i;
    s16 j;
    s16 no;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == MgModeWorkInt[j]) {
                no = j;
                break;
            }
        }
        fn_1_7F78(no, lbl_1_data_7C0[MgModeWorkInt[no]]);
        if (!fn_1_7C00(no)) {
            omVibrate(no, 20, 4, 4);
        }
        j = TRUE;
        while (j) {
            j = FALSE;
            if (!fn_1_80CC(no)) {
                j = TRUE;
            }
            HuPrcVSleep();
        }
        fn_1_7DF8(no);
    }
    HuPrcSleep(76);
}

void fn_1_AD50(void)
{
    s16 i;
    s16 j;
    s16 k;
    for (i = 0; i < 4; i++) {
        fn_1_7EA8(i);
    }
    HuPrcSleep(10);
    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (k == MgModeWorkInt[j]) {
                i = j;
                break;
            }
        }
        fn_1_7FC8(i, lbl_1_data_7F0[MgModeWorkInt[i]]);
    }
    j = TRUE;
    while (j) {
        j = FALSE;
        for (i = 0; i < 4; i++) {
            if (!fn_1_80CC(i)) {
                j = TRUE;
            }
        }
        HuPrcVSleep();
    }
    fn_1_3394(0, 0);
    fn_1_3394(1, 0);
    fn_1_3394(2, 0);
    fn_1_3394(3, 0);
    fn_1_3394(4, 0);
    fn_1_3394(5, 0);
    fn_1_3394(6, 0);
}

void fn_1_B014(void)
{
    s16 i;
    s16 busy;
    i = fn_1_A42C();
    if (i == 2) {
        fn_1_3394(0, 0);
        fn_1_3394(1, 1);
        fn_1_3394(2, 1);
        fn_1_3394(3, 0);
        fn_1_3394(4, 0);
        fn_1_3394(5, 0);
        fn_1_3394(6, 0);
    }
    i = fn_1_A42C();
    if (i == 2 && MgModeWorkInt[12] == 0) {
        fn_1_143C(2, 60);
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            if (MgModeWorkInt[i] == 0 && MgModeWorkInt[i + 4] == 2) {
                fn_1_7FC8(i, lbl_1_data_7F0[1]);
            }
            if (MgModeWorkInt[i] == 3 && MgModeWorkInt[i + 4] == 2) {
                fn_1_7FC8(i, lbl_1_data_7F0[2]);
            }
        }
        HuPrcVSleep();
        busy = TRUE;
        while (busy) {
            busy = FALSE;
            for (i = 0; i < 4; i++) {
                if (!fn_1_80CC(i)) {
                    busy = TRUE;
                }
            }
            HuPrcVSleep();
        }
        MgModeWorkInt[12] = 1;
    }
}

/* The players of the next match face each other */
void fn_1_B2E0(void)
{
    s16 i = fn_1_A42C();
    if (i == 0) {
        for (i = 0; i < 4; i++) {
            if (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) {
                fn_1_7E50(i);
            }
        }
    } else if (i == 1) {
        for (i = 0; i < 4; i++) {
            if (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) {
                fn_1_7E50(i);
            }
        }
    } else if (i == 2) {
        for (i = 0; i < 4; i++) {
            if (MgModeWorkInt[i + 4] == 2) {
                fn_1_7E50(i);
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (MgModeWorkInt[i + 4] == 1) {
                fn_1_7E50(i);
            }
        }
    }
}

/* The minigame roulette's model */
void fn_1_B57C(void)
{
    s16 no;
    HuVecF pos;
    pos.x = 0.0f;
    pos.y = 10.0f;
    pos.z = -2000.0f;
    no = 0;
    lbl_1_bss_10A = fn_1_0((u8)no, 0, &pos);
    Hu3DModelScaleSet(lbl_1_bss_10A, 0.0f, 0.0f, 0.0f);
    fn_1_B628();
}

void fn_1_B628(void)
{
    u8 mgList[96];
    s16 i;
    s16 j;
    s16 num;
    u8 temp;
    lbl_1_bss_108 = 1;
    memset(mgList, 255, sizeof(mgList));
    num = 0;
    for (i = 0; i < 256 && MgModeWork[i] != 0xFF; i++) {
        num++;
    }
    if (i >= 256) {
        num = 1;
    }
    for (i = 255, j = 0; i >= 0; i--) {
        if (MgModeWork[i] != 0xFF) {
            mgList[j] = MgModeWork[i];
            j++;
        } else {
            mgList[j] = 0xFF;
        }
    }
    for (i = 0; i < 96 && mgList[i] != 0xFF; i++) {
        for (j = i + 1; j < 96 && mgList[j] != 0xFF; j++) {
            if (frandmod(100) < 50) {
                temp = mgList[i];
                mgList[i] = mgList[j];
                mgList[j] = temp;
            }
        }
    }
    HuPrcVSleep();
    if (j >= 5) {
        fn_1_2A4(5, mgList);
    } else {
        fn_1_2A4(j, mgList);
    }
    HuPrcVSleep();
}

void fn_1_B80C(void)
{
    if (lbl_1_bss_108) {
        fn_1_4F8();
    }
    lbl_1_bss_108 = 0;
}

/* Spin the roulette and pick day or night */
void fn_1_B850(void)
{
    HuVecF pos;
    float scale;
    s16 i;
    pos.x = 0.0f;
    pos.y = 10.0f;
    pos.z = -2000.0f;
    VECAdd(&Hu3DCamera[0].pos, &pos, &pos);
    Hu3DModelPosSetV(lbl_1_bss_10A, &pos);
    scale = 0.0f;
    Hu3DModelScaleSet(lbl_1_bss_10A, scale, scale, scale);
    HuPrcVSleep();
    fn_1_43C();
    HuPrcVSleep();
    HuAudFXPlay(1212);
    while (scale < 1.0f) {
        Hu3DModelScaleSet(lbl_1_bss_10A, scale, scale, scale);
        scale += 0.1f;
        if (scale >= 1.0f) {
            scale = 1.0f;
        }
        HuPrcVSleep();
    }
    Hu3DModelScaleSet(lbl_1_bss_10A, 1.0f, 1.0f, 1.0f);
    HuPrcVSleep();
    lbl_1_data_850 = HuAudFXPlay(1213);
    i = 1;
    while (i) {
        fn_1_43C();
        HuPrcSleep(4);
        i++;
        if (i > 25) {
            i = 0;
        }
    }
    fn_1_B80C();
    if (lbl_1_data_850 >= 0) {
        HuAudFXStop(lbl_1_data_850);
    }
    lbl_1_data_850 = -1;
    HuAudFXPlay(1214);
    if (frandmod(2)) {
        lbl_1_bss_128 = 1;
    } else {
        lbl_1_bss_128 = 0;
    }
    fn_1_5E0(MgModeWork[MgModePlayNum], lbl_1_bss_128);
    fn_1_6F4();
    HuPrcVSleep();
}

HuVecF lbl_1_data_820[2] = { { -300.0f, 500.0f, -450.0f }, { 300.0f, 500.0f, -450.0f } };
HuVecF lbl_1_data_838 = { 0.0f, 1000.0f, -975.0f };

/* A match's result: -1 a draw (play again), 0 on to the next match, 1 the tournament is over */
s16 fn_1_BAD4(void)
{
    s16 i;
    s16 num;
    s16 result;
    s16 winNo;
    s16 loseNo;
    result = 0;
    i = fn_1_A42C();
    if (i == 0) {
        for (i = 0, num = 0; i < 4; i++) {
            if (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) {
                if (MgModeWorkInt[i + 8] >= 10) {
                    MgModeWorkInt[i + 8] = 10;
                    winNo = i;
                    num++;
                } else {
                    MgModeWorkInt[i + 8] = 0;
                    loseNo = i;
                }
            } else {
                MgModeWorkInt[i + 8] = 0;
            }
        }
        if (num != 1) {
            fn_1_2728(-1);
            MgModeWorkInt[8] = MgModeWorkInt[9] = MgModeWorkInt[10] = MgModeWorkInt[11] = 0;
            for (i = 0, num = 0; i < 4; i++) {
                if (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) {
                    fn_1_7DA8(i, FALSE);
                }
            }
            result = -1;
        } else {
            fn_1_3394(0, 0);
            fn_1_3394(1, 0);
            fn_1_3394(2, 0);
            fn_1_3394(3, 0);
            fn_1_3394(4, 1);
            fn_1_3394(5, 0);
            fn_1_3394(6, 0);
            fn_1_2728(winNo);
            fn_1_143C(4, 30);
            HuPrcSleep(30);
            HuAudFXPlay(1249);
            fn_1_7FC8(winNo, lbl_1_data_820[0]);
            fn_1_A3B0(winNo, TRUE);
            HuPrcVSleep();
            num = TRUE;
            while (num) {
                num = FALSE;
                for (i = 0; i < 4; i++) {
                    if (!fn_1_80CC(i)) {
                        num = TRUE;
                    }
                }
                HuPrcVSleep();
            }
            fn_1_A3B0(winNo, FALSE);
            fn_1_56B4(1);
            fn_1_7DA8(winNo, TRUE);
            fn_1_7DA8(loseNo, FALSE);
            MgModeWorkInt[winNo + 4] = 1;
        }
        HuPrcSleep(150);
        fn_1_56B4(0);
        for (i = 0; i < 4; i++) {
            fn_1_7EA8(i);
        }
        HuPrcSleep(16);
        for (i = 0; i < 7; i++) {
            fn_1_3394(i, 0);
        }
    } else if (i == 1) {
        for (i = 0, num = 0; i < 4; i++) {
            if (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) {
                if (MgModeWorkInt[i + 8] >= 10) {
                    MgModeWorkInt[i + 8] = 10;
                    winNo = i;
                    num++;
                } else {
                    MgModeWorkInt[i + 8] = 0;
                    loseNo = i;
                }
            } else {
                MgModeWorkInt[i + 8] = 0;
            }
        }
        if (num != 1) {
            fn_1_2728(-1);
            MgModeWorkInt[8] = MgModeWorkInt[9] = MgModeWorkInt[10] = MgModeWorkInt[11] = 0;
            for (i = 0, num = 0; i < 4; i++) {
                if (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) {
                    fn_1_7DA8(i, FALSE);
                }
            }
            result = -1;
        } else {
            fn_1_3394(0, 0);
            fn_1_3394(1, 0);
            fn_1_3394(2, 0);
            fn_1_3394(3, 0);
            fn_1_3394(4, 0);
            fn_1_3394(5, 1);
            fn_1_3394(6, 0);
            fn_1_2728(winNo);
            fn_1_143C(6, 30);
            HuPrcSleep(30);
            HuAudFXPlay(1249);
            fn_1_7FC8(winNo, lbl_1_data_820[1]);
            fn_1_A3B0(winNo, TRUE);
            HuPrcVSleep();
            num = TRUE;
            while (num) {
                num = FALSE;
                for (i = 0; i < 4; i++) {
                    if (!fn_1_80CC(i)) {
                        num = TRUE;
                    }
                }
                HuPrcVSleep();
            }
            fn_1_A3B0(winNo, FALSE);
            fn_1_56B4(1);
            fn_1_7DA8(winNo, TRUE);
            fn_1_7DA8(loseNo, FALSE);
            MgModeWorkInt[winNo + 4] = 1;
        }
        HuPrcSleep(150);
        fn_1_56B4(0);
        for (i = 0; i < 4; i++) {
            fn_1_7EA8(i);
        }
        HuPrcSleep(16);
        for (i = 0; i < 7; i++) {
            fn_1_3394(i, 0);
        }
    } else if (i == 2) {
        for (i = 0, num = 0; i < 4; i++) {
            if (MgModeWorkInt[i + 4] == 2) {
                if (MgModeWorkInt[i + 8] >= 10) {
                    MgModeWorkInt[i + 8] = 10;
                    winNo = i;
                    num++;
                } else {
                    MgModeWorkInt[i + 8] = 0;
                    loseNo = i;
                }
            } else {
                MgModeWorkInt[i + 8] = 0;
            }
        }
        if (num != 1) {
            fn_1_2728(-1);
            MgModeWorkInt[8] = MgModeWorkInt[9] = MgModeWorkInt[10] = MgModeWorkInt[11] = 0;
            for (i = 0, num = 0; i < 4; i++) {
                if (MgModeWorkInt[i + 4] == 2) {
                    fn_1_7DA8(i, FALSE);
                }
            }
            result = -1;
        } else {
            fn_1_3394(0, 0);
            fn_1_3394(1, 0);
            fn_1_3394(2, 0);
            fn_1_3394(3, 0);
            fn_1_3394(4, 0);
            fn_1_3394(5, 0);
            fn_1_3394(6, 0);
            if (MgModeWorkInt[loseNo] < 2) {
                fn_1_3394(2, 1);
                fn_1_34B0(1);
            } else {
                fn_1_3394(1, 1);
                fn_1_34B0(2);
            }
            fn_1_2728(winNo);
            HuAudFXPlay(1250);
            if (!fn_1_7C00(loseNo)) {
                omVibrate(loseNo, 20, 20, 0);
            }
            fn_1_8018(loseNo);
            if (MgModeWorkInt[loseNo] < 2) {
                fn_1_3F18(0);
            } else {
                fn_1_3F18(1);
            }
            HuPrcVSleep();
            num = TRUE;
            while (num) {
                num = FALSE;
                for (i = 0; i < 4; i++) {
                    if (!fn_1_80CC(i)) {
                        num = TRUE;
                    }
                }
                HuPrcVSleep();
            }
            fn_1_143C(8, 30);
            HuPrcSleep(30);
            fn_1_56B4(1);
            fn_1_7DA8(winNo, TRUE);
            MgModeWorkInt[loseNo + 4] = 3;
        }
        HuPrcSleep(150);
        fn_1_56B4(0);
        for (i = 0; i < 4; i++) {
            fn_1_7EA8(i);
        }
        HuPrcSleep(16);
        for (i = 0; i < 7; i++) {
            fn_1_3394(i, 0);
        }
    } else {
        for (i = 0, num = 0; i < 4; i++) {
            if (MgModeWorkInt[i + 4] == 1) {
                if (MgModeWorkInt[i + 8] >= 10) {
                    MgModeWorkInt[i + 8] = 10;
                    winNo = i;
                    num++;
                } else {
                    MgModeWorkInt[i + 8] = 0;
                    loseNo = i;
                }
            } else {
                MgModeWorkInt[i + 8] = 0;
            }
        }
        if (num != 1) {
            fn_1_2728(-1);
            MgModeWorkInt[8] = MgModeWorkInt[9] = MgModeWorkInt[10] = MgModeWorkInt[11] = 0;
            for (i = 0, num = 0; i < 4; i++) {
                if (MgModeWorkInt[i + 4] == 1) {
                    fn_1_7DA8(i, FALSE);
                }
            }
            result = -1;
        } else {
            fn_1_3394(0, 0);
            fn_1_3394(1, 0);
            fn_1_3394(2, 0);
            fn_1_3394(3, 0);
            fn_1_3394(4, 0);
            fn_1_3394(5, 0);
            fn_1_3394(6, 1);
            fn_1_2728(winNo);
            fn_1_143C(10, 30);
            HuPrcSleep(30);
            HuAudFXPlay(1249);
            fn_1_7FC8(winNo, lbl_1_data_838);
            fn_1_A3B0(winNo, TRUE);
            HuPrcVSleep();
            num = TRUE;
            while (num) {
                num = FALSE;
                for (i = 0; i < 4; i++) {
                    if (!fn_1_80CC(i)) {
                        num = TRUE;
                    }
                }
                HuPrcVSleep();
            }
            fn_1_A3B0(winNo, FALSE);
            fn_1_56B4(1);
            fn_1_7DA8(winNo, TRUE);
            fn_1_7DA8(loseNo, FALSE);
            MgModeWorkInt[winNo + 4] = 0;
            result = 1;
        }
        HuPrcSleep(150);
        fn_1_56B4(0);
        for (i = 0; i < 4; i++) {
            fn_1_7EA8(i);
        }
        HuPrcSleep(16);
    }
    return result;
}

/* The champion's ceremony */
void fn_1_CF6C(void)
{
    s16 i;
    s16 winNo;
    s16 lastNo;
    s16 busy;
    s16 charNo[4];
    HuVecF pos;
    MGT_PLAYER *player;
    for (i = 0; i < 4; i++) {
        if (MgModeWorkInt[i + 4] == 0) {
            winNo = i;
        }
        if (MgModeWorkInt[i + 4] == 3) {
            lastNo = i;
        }
    }
    for (i = 0; i < 4; i++) {
        charNo[i] = -1;
    }
    charNo[winNo] = fn_1_7BC0(winNo);
    GameMesCreate(4, 3, charNo[0], charNo[1], charNo[2], charNo[3]);
    lbl_1_data_858 = HuAudJinglePlay(62);
    fn_1_43BC();
    fn_1_56B4(1);
    fn_1_8094(winNo);
    for (i = 0; i < 4; i++) {
        if (winNo != i && lastNo != i) {
            fn_1_7D58(i, FALSE);
        }
    }
    busy = TRUE;
    while (busy) {
        busy = FALSE;
        if (!fn_1_80CC(winNo)) {
            busy = TRUE;
        } else if (!fn_1_7C00(winNo)) {
            omVibrate(winNo, 20, 20, 0);
        }
        HuPrcVSleep();
    }
    lbl_1_data_854 = HuAudFXPlay(1252);
    HuPrcSleep(60);
    fn_1_56B4(0);
    if (lbl_1_data_858 >= 0) {
        i = 1;
        while (i) {
            if (HuAudSStreamStatGet(lbl_1_data_858) == 0) {
                i = 0;
            }
            HuPrcVSleep();
        }
    }
    lbl_1_data_84C = HuAudSStreamPlay(63);
    fn_1_143C(12, 60);
    fn_1_5740(15, 60);
    HuPrcSleep(60);
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_114[i]->data;
        pos = player->pos;
        if (MgModeWorkInt[i + 4] == 0) {
            pos.y -= 100.0f;
            if (MgModeWorkInt[i] == 0 || MgModeWorkInt[i] == 1) {
                pos.x -= 330.0f;
            } else {
                pos.x += 330.0f;
            }
        } else if (MgModeWorkInt[i + 4] == 1) {
            pos.y += 160.0f;
            if (MgModeWorkInt[i] == 2 || MgModeWorkInt[i] == 3) {
                pos.x += 320.0f;
            } else {
                pos.x -= 320.0f;
            }
        } else if (MgModeWorkInt[i + 4] == 2) {
            pos.y += 150.0f;
            pos.x += 300.0f;
        } else {
            pos.y += 240.0f;
            pos.x += 300.0f;
        }
        fn_1_4A94(i, fn_1_7BC0(i), MgModeWorkInt[i + 4], pos);
    }
    HuPrcVSleep();
}
