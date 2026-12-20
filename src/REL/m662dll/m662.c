/* @@HEAD@@ */
/* Provisional HEAD (part 2, until part 1 commits its own): only what PART2 needs. */
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgtimer.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/seqman.h"
#include "math.h"
#include "dolphin.h"

typedef struct M662Player_s {
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ s32 btn;
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ s8 stkX;
    /* 0x0B */ u8 unk0B[9];
    /* 0x14 */ s8 padNo;
    /* 0x15 */ s8 playerNo;
    /* 0x16 */ s8 charNo;
    /* 0x17 */ s8 unk17;
    /* 0x18 */ s8 unk18;
    /* 0x19 */ s8 comF;
    /* 0x1A */ s8 unk1A;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ s8 winF;
    /* 0x1D */ u8 unk1D[3];
    /* 0x20 */ s32 mode;
    /* 0x24 */ u8 unk24[4];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 timer;
    /* 0x30 */ HuVecF pos;
    /* 0x3C */ u8 unk3C[0xC];
    /* 0x48 */ HuVecF rot;
    /* 0x54 */ s16 lane;
    /* 0x56 */ s16 laneMove;
    /* 0x58 */ s16 dir;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ float rotYEnd;
    /* 0x60 */ float startX;
    /* 0x64 */ float startY;
    /* 0x68 */ float startZ;
    /* 0x6C */ s16 moveF;
    /* 0x6E */ s16 score;
    /* 0x70 */ float velY;
    /* 0x74 */ float gravity;
    /* 0x78 */ s16 comMode;
    /* 0x7A */ s16 comTimer;
    /* 0x7C */ s16 comNum;
    /* 0x7E */ s16 unk7E;
} M662_PLAYER; /* 0x80 */

typedef struct M662Model_s {
    /* 0x00 */ HU3D_MODELID mdlId;
    /* 0x02 */ s16 mode;
    /* 0x04 */ s16 timer;
    /* 0x06 */ s16 pad06;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF rot;
} M662_MODEL; /* 0x20 */

typedef struct M662Mot_s {
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ s16 reqF;
    /* 0x0E */ s16 unk0E;
    /* 0x10 */ float speed;
    /* 0x14 */ float unk14;
    /* 0x18 */ float time;
    /* 0x1C */ u8 unk1C[8];
    /* 0x24 */ u32 attrSet;
    /* 0x28 */ u32 unk28;
    /* 0x2C */ u32 attrReset;
    /* 0x30 */ s32 endF;
    /* 0x34 */ u8 unk34[0x10];
    /* 0x44 */ s16 motReqF;
    /* 0x46 */ s16 motNo;
    /* 0x48 */ u32 motAttr;
    /* 0x4C */ float motStart;
    /* 0x50 */ float motShift;
    /* 0x54 */ u8 unk54[0xC];
} M662_MOT; /* 0x60 */

typedef struct M662Game_s {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ s16 startMode;
    /* 0x0A */ s16 finishMode;
    /* 0x0C */ s16 startTimer;
    /* 0x0E */ s16 camMode;
    /* 0x10 */ s16 winMode;
    /* 0x12 */ s16 seqNo;
    /* 0x14 */ s16 seqTimer;
    /* 0x16 */ s16 endF;
    /* 0x18 */ u8 unk18[0x50];
    /* 0x68 */ MGTIMER *timer;
    /* 0x6C */ u8 unk6C[4];
    /* 0x70 */ s16 time;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 winner;
    /* 0x76 */ s16 eyeMode;
    /* 0x78 */ s16 routeType[2];
    /* 0x7C */ s16 routeType2;
    /* 0x7E */ s16 routeNo;
    /* 0x80 */ s16 eyeOrder[4];
    /* 0x88 */ s16 eyeScore[4];
    /* 0x90 */ float camY;
    /* 0x94 */ u8 unk94[4];
    /* 0x98 */ s32 bgmNo;
    /* 0x9C */ s32 bgmId;
    /* 0xA0 */ s32 streamNo;
    /* 0xA4 */ u8 unkA4[0x20];
    /* 0xC4 */ s16 panMin;
    /* 0xC6 */ s16 panMax;
    /* 0xC8 */ s16 unkC8;
    /* 0xCA */ s16 unkCA;
    /* 0xCC */ float panXMin;
    /* 0xD0 */ float panXMax;
    /* 0xD4 */ u8 unkD4[8];
    /* 0xDC */ float panZMin;
    /* 0xE0 */ float panZMax;
} M662_GAME; /* 0xE4 */

typedef struct M662Route_s {
    /* 0x00 */ s16 path;
    /* 0x02 */ s16 type;
} M662_ROUTE;

typedef struct M662Eye_s {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 unk02;
    /* 0x04 */ s16 mdlA;
    /* 0x06 */ s16 mdlB;
    /* 0x08 */ s16 timer;
    /* 0x0A */ s16 pad0A;
    /* 0x0C */ char *objName;
    /* 0x10 */ s16 type;
    /* 0x12 */ s16 path;
    /* 0x14 */ u8 unk14[4];
    /* 0x18 */ float angle;
    /* 0x1C */ M662_ROUTE route[12];
    /* 0x4C */ float ofsZ;
} M662_EYE; /* 0x50 */

typedef struct M662Ball_s {
    /* 0x00 */ HuVecF pos;
    /* 0x0C */ float radius;
} M662_BALL; /* 0x10 */

typedef struct M662Arc_s {
    /* 0x00 */ float speed;
    /* 0x04 */ HuVecF center;
    /* 0x10 */ float angleStart;
    /* 0x14 */ float angleEnd;
    /* 0x18 */ float radius;
} M662_ARC; /* 0x1C */

typedef struct M662Line_s {
    /* 0x00 */ float speed;
    /* 0x04 */ HuVecF start;
    /* 0x10 */ HuVecF end;
} M662_LINE; /* 0x1C */

extern M662_BALL lbl_1_bss_0[13];
extern M662_EYE lbl_1_bss_D0[4];
extern M662_GAME lbl_1_bss_210;
extern M662_PLAYER lbl_1_bss_2F4[2];
extern M662_MOT lbl_1_bss_3F4[2];
extern M662_MODEL lbl_1_bss_4B4[46];
extern s16 lbl_1_bss_C60;

s16 fn_1_2DA0(float *value, float div, float start, float end);
MGTIMER *fn_1_2EC0(int type, int maxTime, int endTime, float x, float y);
void fn_1_2F34(MGTIMER *timer);
BOOL fn_1_2F60(MGTIMER *timer);
void fn_1_2F88(MGTIMER *timer);
float fn_1_3C74(float range);
void fn_1_48E8(M662_PLAYER *player, s16 type);
void fn_1_4EAC(void);
void fn_1_4EFC(s16 bgmF, s16 speed);
void fn_1_5008(s16 type, s16 seNo, HuVecF *pos);
void fn_1_57A8(void);
void fn_1_3C4(void);
void fn_1_808(void);
void fn_1_984(void);
void fn_1_2670(void);
void fn_1_5884(void);

/* @@PART1@@ */
/* @@PART2@@ */
s16 fn_1_9C1C(void);
s16 fn_1_A7A4(void);

#define M662_MOTSET(no, mot, start, shift, attr, attrReset_) \
    lbl_1_bss_3F4[no].motReqF = 1;                         \
    lbl_1_bss_3F4[no].motNo = mot;                         \
    lbl_1_bss_3F4[no].motStart = start;                    \
    lbl_1_bss_3F4[no].motShift = shift;                    \
    lbl_1_bss_3F4[no].motAttr = attr;                      \
    lbl_1_bss_3F4[no].attrReset = attrReset_

void fn_1_5A5C(void)
{
    s16 done = 0;
    HuVecF posA[4] = { { -400.0f, 0.0f, -250.0f }, { -135.0f, 0.0f, -250.0f }, { 135.0f, 0.0f, -250.0f }, { 400.0f, 0.0f, -250.0f } };
    HuVecF posB[4] = { { -400.0f, 0.0f, -450.0f }, { -135.0f, 0.0f, -450.0f }, { 135.0f, 0.0f, -450.0f }, { 400.0f, 0.0f, -450.0f } };
    HuVecF posC[2] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
    HuVecF diff;
    float ofs[2] = { -120.0f, 120.0f };
    float jumpH;
    float speed;
    float target;
    float dist;
    M662_PLAYER *player;
    M662_MODEL *mdl;
    s16 i;
    s16 dir;

    jumpH = 300.0f;
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        fn_1_48E8(player, 6);
        switch (player->mode) {
            case 1:
                player->lane = (lbl_1_bss_2F4[i ^ 1].lane == 3) ? 2 : 3;
                diff.x = player->pos.x - posA[player->lane].x;
                diff.z = player->pos.z - posA[player->lane].z;
                player->rotYEnd = 180.0 + 180.0 * (atan2(diff.x, diff.z) / M_PI);
                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->mode++;
                break;
            case 2:
                speed = 10.0f;
                fn_1_2DA0(&player->rot.y, speed, 0.0f, player->rotYEnd);
                speed = 80.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posC[i].x, posA[player->lane].x);
                done += fn_1_2DA0(&player->pos.z, speed, posC[i].z, posA[player->lane].z);
                if (done == 0) {
                    player->mode++;
                }
                break;
            case 3:
                speed = 10.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, 180.0f);
                if (done == 0) {
                    lbl_1_bss_210.timer = fn_1_2EC0(0, 10, 0, 288.0f, 64.0f);
                    fn_1_2F34(lbl_1_bss_210.timer);
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    omVibrate(player->padNo, 24, 7, 3);
                    player->mode++;
                }
                break;
            case 4:
                if (player->timer++ > 30) {
                    if (fn_1_2F60(lbl_1_bss_210.timer)) {
                        if (player->unk28 != 0) {
                            player->btn |= PAD_BUTTON_A;
                            player->stkX = 0;
                        } else {
                            player->unk28++;
                        }
                    }
                    if (player->moveF == 0 && (player->btn & PAD_BUTTON_A)) {
                        fn_1_2F88(lbl_1_bss_210.timer);
                        player->mode = 7;
                        M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                        if (i == 0) {
                            lbl_1_bss_2F4[i ^ 1].mode = 1;
                        }
                        break;
                    } else {
                        if (player->stkX > 40) {
                            dir = 1;
                        }
                        if (player->stkX < -40) {
                            dir = -1;
                        }
                        if (player->moveF != 0 && player->dir != dir) {
                            dir = 0;
                        }
                        player->dir = dir;
                        if (player->lane + dir == lbl_1_bss_2F4[i ^ 1].lane) {
                            dir += dir;
                        }
                        if (player->lane + dir > 3) {
                            dir = 0;
                        }
                        if (player->lane + dir < 0) {
                            dir = 0;
                        }
                        player->lane += dir;
                        if (dir != 0) {
                            player->startX = player->pos.x;
                            player->laneMove = (dir > 0) ? dir : dir * -1;
                            if (player->laneMove >= 2) {
                                dir -= dir / 2;
                            }
                            player->rotYEnd = 90.0f * dir;
                            if (player->moveF == 0) {
                                M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                                player->rot.y = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                            }
                            player->mode++;
                        } else {
                            if (player->moveF != 0) {
                                player->moveF = 0;
                                player->mode = 6;
                            }
                            break;
                        }
                    }
                } else {
                    break;
                }
            case 5:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                fn_1_2DA0(&player->rot.y, speed, target, player->rotYEnd);
                speed = 30.0f;
                if (player->laneMove == 2) {
                    speed = 59.0f;
                }
                done = fn_1_2DA0(&player->pos.x, speed, player->startX, posA[player->lane].x);
                if (done == 0) {
                    player->pos.x = posA[player->lane].x;
                    player->moveF = 1;
                    player->mode = 4;
                }
                break;
            case 6:
                speed = 15.0f;
                target = (player->rotYEnd < 0.0f) ? -180.0f : 180.0f;
                done = fn_1_2DA0(&player->rot.y, speed, player->rotYEnd, target);
                if (done == 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->timer = 15;
                    player->mode = 4;
                }
                break;
            case 7:
                diff.x = player->pos.x - posB[player->lane].x;
                diff.z = player->pos.z - posB[player->lane].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist < 125.0f) {
                    CharModelStepSet(player->charNo, 1);
                    player->pos.y = 15.0f;
                }
                speed = 40.0f;
                done = fn_1_2DA0(&player->pos.z, speed, posA[player->lane].z, posB[player->lane].z);
                if (done == 0) {
                    player->rotYEnd = player->rot.y;
                    player->mode++;
                }
                break;
            case 8:
                M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                player->unk28 = 0;
                player->mode++;
                break;
            case 9:
                if (i == 1) {
                    lbl_1_bss_2F4[0].mode = 10;
                    lbl_1_bss_2F4[1].mode = 10;
                }
                break;
            case 10:
                if (player->unk28++ > 30) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 0;
                    player->mode++;
                }
                break;
            case 11:
                diff.x = player->pos.x - posB[player->lane].x;
                diff.z = player->pos.z - posB[player->lane].z;
                dist = sqrt(diff.x * diff.x + diff.z * diff.z);
                if (dist > 125.0f) {
                    player->pos.y = 0.0f;
                }
                speed = 15.0f;
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[player->lane] + 36];
                speed = 30.0f;
                done = 0;
                done += fn_1_2DA0(&player->pos.z, speed, posB[player->lane].z, -600.0f);
                if (done == 0) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->startY = player->pos.y;
                    player->startZ = player->pos.z;
                    player->rot.y = -180.0f;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    player->mode++;
                }
                break;
            case 12:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[player->lane] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, posB[player->lane].x, mdl->pos.x + ofs[player->score]);
                done += fn_1_2DA0(&player->pos.z, speed, player->startZ, -850.0f);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->startY + jumpH) {
                    player->pos.y = 10.0f + (player->startY + jumpH);
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->score++;
                    player->mode++;
                }
                break;
            case 13:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 1, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->unk28 = 12;
                    player->mode++;
                }
                break;
            case 14:
                speed = 15.0f;
                done = fn_1_2DA0(&player->rot.y, speed, -180.0f, 0.0f);
                if (done == 0) {
                    if (player->unk28++ >= 10) {
                        M662_MOTSET(i, 0, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                        player->mode++;
                    }
                }
                break;
            case 15:
                if (lbl_1_bss_3F4[i].time > 10.0f) {
                    M662_MOTSET(i, 2, 0.0f, 10.0f, 0, HU3D_MOTATTR_LOOP);
                    player->startX = player->pos.x;
                    player->startY = player->pos.y;
                    player->gravity = -1.0f;
                    player->velY = 24.0f;
                    if (lbl_1_bss_210.eyeScore[player->lane] > lbl_1_bss_210.eyeScore[lbl_1_bss_2F4[i ^ 1].lane]) {
                        lbl_1_bss_210.camY = Center.y;
                    }
                    if (player->score >= lbl_1_bss_210.eyeScore[player->lane] - 1) {
                        player->mode = 17;
                    } else {
                        player->mode++;
                    }
                }
                break;
            case 16:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[player->lane] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->startX, mdl->pos.x + ofs[player->score % 2]);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->startY + jumpH) {
                    player->pos.y = player->startY + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.eyeScore[player->lane] > lbl_1_bss_210.eyeScore[lbl_1_bss_2F4[i ^ 1].lane]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.camY, player->startY + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->unk28 = 0;
                    player->score++;
                    player->mode = 14;
                }
                break;
            case 17:
                mdl = &lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[player->lane] + 36];
                speed = 25.0f;
                done = fn_1_2DA0(&player->pos.x, speed, player->startX, mdl->pos.x);
                player->pos.y += player->velY;
                player->velY += player->gravity;
                if (player->pos.y >= player->startY + jumpH) {
                    player->pos.y = player->startY + jumpH;
                    player->velY = 0.0f;
                    player->gravity = 0.0f;
                } else {
                    done++;
                }
                if (lbl_1_bss_210.eyeScore[player->lane] > lbl_1_bss_210.eyeScore[lbl_1_bss_2F4[i ^ 1].lane]) {
                    done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.camY, player->startY + jumpH);
                }
                if (done == 0) {
                    M662_MOTSET(i, 3, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                    player->mode++;
                }
                break;
            case 18:
                if (lbl_1_bss_3F4[i].time >= 0.0f && lbl_1_bss_3F4[i].endF != 0) {
                    M662_MOTSET(i, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                    player->mode++;
                }
                break;
            case 19:
                break;
        }
    }
}

M662_ARC lbl_1_data_150[17] = {
    { 30.0f, { -300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, 90.0f, 150.0f },
    { 30.0f, { -300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 150.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { -150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 300.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 300.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, -90.0f, -270.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, -90.0f, 450.0f },
    { 30.0f, { 0.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 450.0f },
    { 30.0f, { 150.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 300.0f },
    { 30.0f, { 300.0f, 0.0f, -900.0f }, 90.0f, 270.0f, 150.0f },
};

M662_LINE lbl_1_data_32C[10] = {
    { 30.0f, { -450.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { -150.0f, 0.0f, 0.0f }, { -500.0f, 0.0f, -900.0f } },
    { 30.0f, { 150.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { 450.0f, 0.0f, 0.0f }, { 500.0f, 0.0f, -900.0f } },
    { 30.0f, { -500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 500.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -450.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { -150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, -900.0f } },
    { 30.0f, { 0.0f, 0.0f, 0.0f }, { 450.0f, 0.0f, -900.0f } },
};

s16 fn_1_795C(M662_EYE *eye)
{
    M662_ARC *arc;
    M662_LINE *line;
    M662_MODEL *mdl;
    s16 done;
    s16 result;

    result = 0;
    done = 0;
    mdl = &lbl_1_bss_4B4[eye->mdlB];
    if (eye->path != -1) {
        switch (eye->type) {
            case 0:
                arc = &lbl_1_data_150[eye->path];
                mdl->pos.x = arc->center.x + arc->radius * sin(M_PI * eye->angle / 180.0);
                mdl->pos.z = arc->center.z + 100.0 * cos(M_PI * eye->angle / 180.0);
                done = fn_1_2DA0(&eye->angle, arc->speed, arc->angleStart, arc->angleEnd);
                if (done == 0) {
                    result = 1;
                }
                break;
            case 1:
                line = &lbl_1_data_32C[eye->path];
                done = fn_1_2DA0(&mdl->pos.x, line->speed, line->start.x, line->end.x);
                done += fn_1_2DA0(&mdl->pos.z, line->speed, line->start.z, line->end.z);
                if (done == 0) {
                    result = 1;
                }
                break;
        }
    } else {
        result = 1;
    }
    return result;
}

s16 fn_1_7AF8(void)
{
    s16 result;
    s16 count;
    s16 seF;
    s16 i;
    M662_EYE *eye;

    result = 0;
    count = 0;
    seF = 0;
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        switch (eye->mode) {
            case 0:
                eye->path = eye->route[lbl_1_bss_210.routeNo].path;
                eye->type = eye->route[lbl_1_bss_210.routeNo].type;
                if (eye->type == 0) {
                    eye->angle = lbl_1_data_150[eye->path].angleStart;
                }
                if (eye->path != -1) {
                    seF = 1;
                }
                eye->mode++;
            case 1:
                count += fn_1_795C(eye);
                break;
        }
    }
    if (seF) {
        fn_1_5008(1, 5, NULL);
    }
    if (count >= 4) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_D0[i].mode = 0;
        }
        if (++lbl_1_bss_210.routeNo >= 12) {
            result = 1;
        }
    }
    return result;
}

s16 fn_1_8754(void);

void fn_1_7DE8(void)
{
    s16 order[4];
    float ofsZ;
    M662_EYE *eye;
    s16 i;
    s16 j;
    s16 tmp;
    s16 done;

    done = 0;
    switch (lbl_1_bss_210.eyeMode) {
        case 0:
            break;
        case 1:
            done = fn_1_7AF8();
            if (done) {
                for (i = 0; i < 4; i++) {
                    eye = &lbl_1_bss_D0[i];
                    Hu3DModelAttrReset(lbl_1_bss_4B4[eye->mdlB].mdlId, HU3D_MOTATTR_LOOP);
                }
                for (i = 32; i <= 35; i++) {
                    Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                for (i = 0; i < 4; i++) {
                    lbl_1_bss_210.eyeOrder[i] = i;
                }
                for (i = 0; i < 4; i++) {
                    for (j = 0; j < 4; j++) {
                        if (lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[i] + 36].pos.x < lbl_1_bss_4B4[lbl_1_bss_210.eyeOrder[j] + 36].pos.x) {
                            tmp = lbl_1_bss_210.eyeOrder[i];
                            lbl_1_bss_210.eyeOrder[i] = lbl_1_bss_210.eyeOrder[j];
                            lbl_1_bss_210.eyeOrder[j] = tmp;
                        }
                    }
                }
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_210.eyeOrder[i] == 0) {
                        lbl_1_bss_210.eyeScore[i] = 6;
                    }
                    if (lbl_1_bss_210.eyeOrder[i] == 1) {
                        lbl_1_bss_210.eyeScore[i] = 5;
                    }
                    if (lbl_1_bss_210.eyeOrder[i] == 2) {
                        lbl_1_bss_210.eyeScore[i] = 4;
                    }
                    if (lbl_1_bss_210.eyeOrder[i] == 3) {
                        lbl_1_bss_210.eyeScore[i] = 3;
                    }
                }
                lbl_1_bss_2F4[0].mode = 1;
                lbl_1_bss_210.eyeMode++;
            }
            break;
        case 2:
            fn_1_8754();
            break;
    }
    for (i = 0; i < 4; i++) {
        order[i] = i;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_1_bss_4B4[order[i] + 36].pos.z > lbl_1_bss_4B4[order[j] + 36].pos.z) {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }
    for (i = 0, ofsZ = 0.0f; i < 4; i++, ofsZ -= 5.0f) {
        eye = &lbl_1_bss_D0[order[i]];
        eye->ofsZ = ofsZ;
    }
    for (i = 0; i < 4; i++) {
        eye = &lbl_1_bss_D0[i];
        if (lbl_1_bss_210.eyeMode == 2) {
            if (eye->timer-- < 0) {
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 1.0f);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[eye->mdlA].mdlId, 0.0f);
                fn_1_5008(2, 6, &lbl_1_bss_4B4[eye->mdlB].pos);
                eye->timer = frandmod(250) + 50;
            }
        }
        Hu3DModelPosSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].pos.x, lbl_1_bss_4B4[eye->mdlB].pos.y, eye->ofsZ + lbl_1_bss_4B4[eye->mdlB].pos.z);
        Hu3DModelRotSet(lbl_1_bss_4B4[eye->mdlB].mdlId, lbl_1_bss_4B4[eye->mdlB].rot.x, lbl_1_bss_4B4[eye->mdlB].rot.y, lbl_1_bss_4B4[eye->mdlB].rot.z);
        Hu3DModelObjPosGet(lbl_1_bss_4B4[eye->mdlB].mdlId, eye->objName, &lbl_1_bss_4B4[eye->mdlA].pos);
    }
}

s16 fn_1_8754(void)
{
    s16 result;
    s16 i;
    M662_MODEL *mdl;

    result = 1;
    for (i = 40; i <= 45; i++) {
        mdl = &lbl_1_bss_4B4[i];
        switch (mdl->mode) {
            case 0:
                if (mdl->timer-- < 0) {
                    Hu3DModelAttrReset(mdl->mdlId, HU3D_ATTR_DISPOFF);
                    Hu3DMotionSpeedSet(mdl->mdlId, 1.0f);
                    mdl->mode++;
                }
                result = 0;
                break;
            case 1:
                if ((mdl->pos.y -= 2.0f) < -300.0f) {
                    Hu3DMotionSpeedSet(mdl->mdlId, 0.0f);
                    mdl->mode++;
                }
                result = 0;
                break;
            case 2:
                break;
        }
    }
    return result;
}

void fn_1_887C(void)
{
    M662_PLAYER *player;
    M662_BALL *ball;
    M662_MODEL *mdl;
    s16 i;
    s16 j;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
    }
    for (i = 0; i < 13; i++) {
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[i + 19].mdlId)) {
            ball = &lbl_1_bss_0[i];
            for (j = 0; j < 4; j++) {
                mdl = &lbl_1_bss_4B4[j + 36];
                if (!Hu3DMotionEndCheck(mdl->mdlId)) {
                    if ((ball->pos.x + ball->radius >= 50.0f + mdl->pos.x && ball->pos.x - ball->radius <= 50.0f + mdl->pos.x)
                        || (ball->pos.x + ball->radius >= mdl->pos.x - 50.0f && ball->pos.x - ball->radius <= mdl->pos.x - 50.0f)
                        || (ball->pos.x + ball->radius <= 50.0f + mdl->pos.x && ball->pos.x + ball->radius >= mdl->pos.x - 50.0f)
                        || (ball->pos.x - ball->radius <= 50.0f + mdl->pos.x && ball->pos.x - ball->radius >= mdl->pos.x - 50.0f)) {
                        Hu3DMotionTimeSet(lbl_1_bss_4B4[i + 19].mdlId, 0.0f);
                        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i + 19].mdlId, 1.0f);
                    }
                }
            }
        }
    }
}

void fn_1_8C08(void);
void fn_1_90AC(void);
void fn_1_9910(void);
void fn_1_AC88(void);

s32 fn_1_8B34(void)
{
    lbl_1_bss_2F4[0].lane = -1;
    lbl_1_bss_2F4[1].lane = -1;
    fn_1_3C4();
    fn_1_808();
    fn_1_8C08();
    fn_1_90AC();
    fn_1_9910();
    fn_1_AC88();
    return 0;
}

s16 fn_1_8B8C(void)
{
    s16 result;

    result = 0;
    result = fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}

s16 fn_1_8BCC(void)
{
    s16 result;

    result = 0;
    fn_1_9C1C();
    fn_1_984();
    fn_1_5884();
    fn_1_2670();
    return result;
}

s32 lbl_1_data_448[40] = {
    0x790000, 0x790001, 0x790002, 0x790003, 0x790004, 0x790005, 0x790006, 0x790007, 0x790008, 0x790009,
    0x79000A, 0x79000B, 0x79000C, 0x79000D, 0x79000E, 0x79000F, 0x790010, 0x790011, 0x790012, 0x790013,
    0x790014, 0x790015, 0x790016, 0x790017, 0x790018, 0x790019, 0x79001A, 0x79001B, 0x79001C, 0x79001D,
    0x79001E, 0x79001E, 0x79001E, 0x79001E, 0x79001F, 0x790020, 0x790021, 0x790022, 0x790023, 0x790024,
};

char lbl_1_data_4E8[4][0x20] = { "eye_A_dodai", "eye_B_dodai", "eye_C_dodai", "eye_D_dodai" };

void fn_1_8C08(void)
{
    M662_BALL balls[13] = {
        { { -491.0f, 0.0f, -783.0f }, 50.0f },
        { { -402.0f, 0.0f, -789.0f }, 15.0f },
        { { -327.0f, 0.0f, -726.0f }, 60.0f },
        { { -240.0f, 0.0f, -783.0f }, 40.0f },
        { { -193.0f, 0.0f, -850.0f }, 10.0f },
        { { -113.0f, 0.0f, -728.0f }, 60.0f },
        { { -20.0f, 0.0f, -789.0f }, 35.0f },
        { { 65.0f, 0.0f, -783.0f }, 35.0f },
        { { 143.0f, 0.0f, -741.0f }, 60.0f },
        { { 239.0f, 0.0f, -789.0f }, 15.0f },
        { { 285.0f, 0.0f, -783.0f }, 45.0f },
        { { 362.0f, 0.0f, -758.0f }, 50.0f },
        { { 478.0f, 0.0f, -771.0f }, 50.0f },
    };
    s16 i;
    s16 j;

    for (i = 2, j = 0; i < 32; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        if (i != 16) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        if (i == 2 || i == 12) {
            Hu3DModelShadowMapSet(lbl_1_bss_4B4[i].mdlId);
        }
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        if (i == 14 || i == 15 || i == 17) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        }
        if (i == 13 || i == 11 || i == 16) {
            Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 2);
        }
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i == 16) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        if (i >= 19 && i <= 31) {
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 24.9f);
        }
        if (i == 11 || i == 18) {
            Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 1.0f);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 13; i++) {
        lbl_1_bss_0[i] = balls[i];
    }
}

void fn_1_90AC(void)
{
    s16 order[4] = { 0, 1, 2, 3 };
    HuVecF pos[4] = { { -450.0f, 0.0f, -900.0f }, { -150.0f, 0.0f, -900.0f }, { 150.0f, 0.0f, -900.0f }, { 450.0f, 0.0f, -900.0f } };
    s16 routeTbl[5][4][4] = {
        { { 12, 10, 7, -1 }, { 14, 15, 16, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 } },
        { { 0, 1, 2, 3 }, { 4, 4, 5, 5 }, { 6, 7, 8, 9 }, { -1, -1, -1, -1 } },
        { { 0, -1, -1, 1 }, { 3, 3, 2, 2 }, { 5, -1, -1, 4 }, { -1, -1, -1, -1 } },
        { { 8, 10, 9, 11 }, { 7, -1, -1, 6 }, { -1, 1, 0, -1 }, { -1, -1, -1, -1 } },
        { { 8, -1, 9, -1 }, { 2, 3, -1, -1 }, { 10, -1, -1, 11 }, { 13, 2, 12, 3 } },
    };
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 swapF;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 32, j = 30; i <= 39; i++, j++) {
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        if (i >= 32 && i <= 35) {
            Hu3DModelAttrReset(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        }
        lbl_1_bss_4B4[i].pos.x = 0.0f;
        lbl_1_bss_4B4[i].pos.y = 0.0f;
        lbl_1_bss_4B4[i].pos.z = 0.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_D0[i].mdlA = i + 32;
        lbl_1_bss_D0[i].mdlB = i + 36;
        lbl_1_bss_D0[i].objName = lbl_1_data_4E8[i];
        lbl_1_bss_D0[i].timer = 0;
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA].pos = pos[i];
        lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB].pos = pos[i];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlA];
        &lbl_1_bss_4B4[lbl_1_bss_D0[i].mdlB];
    }
    i = frandmod(2);
    lbl_1_bss_210.routeType[i] = frandmod(2);
    lbl_1_bss_210.routeType[i ^ 1] = frandmod(3) + 2;
    do {
        i = 0;
        j = frandmod(5);
        if (lbl_1_bss_210.routeType[0] == j) {
            i = 1;
        }
        if (lbl_1_bss_210.routeType[1] == j) {
            i = 1;
        }
    } while (i != 0);
    lbl_1_bss_210.routeType2 = j;
    for (n = 0, k = 0; n < 3; n++) {
        for (j = 0; j < 4; j++, k++) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_D0[order[i]].route[k].path = routeTbl[lbl_1_bss_210.routeType[n]][j][i];
                if (lbl_1_bss_210.routeType[n] == 1) {
                    lbl_1_bss_D0[order[i]].route[k].type = 1;
                } else {
                    lbl_1_bss_D0[order[i]].route[k].type = 0;
                }
            }
            if ((lbl_1_bss_210.routeType[n] == 0 && j == 0) || (lbl_1_bss_210.routeType[n] == 1 && j == 1)) {
                for (swapF = 0; swapF < 1000; swapF++) {
                    tmp = frandmod(4);
                    a = frandmod(4);
                    b = order[tmp];
                    order[tmp] = order[a];
                    order[a] = b;
                }
            } else if ((lbl_1_bss_210.routeType[n] == 2 || lbl_1_bss_210.routeType[n] == 3) && j == 2) {
                tmp = order[0];
                order[0] = order[3];
                order[3] = tmp;
                tmp = order[1];
                order[1] = order[2];
                order[2] = tmp;
            } else if (lbl_1_bss_210.routeType[n] == 4 && j == 3) {
                tmp = order[2];
                order[2] = order[3];
                order[3] = tmp;
            }
        }
    }
}

void fn_1_9910(void)
{
    float pos[6][2] = { { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f }, { 525.0f, 175.0f }, { 175.0f, -175.0f }, { -175.0f, -525.0f } };
    float x;
    s16 i;
    s16 j;
    s16 k;

    for (i = 40, j = 38, k = 0; i <= 45; i++, k++) {
        if (i >= 43) {
            j = 39;
        }
        lbl_1_bss_4B4[i].mdlId = Hu3DModelCreateData(lbl_1_data_448[j]);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelCameraSet(lbl_1_bss_4B4[i].mdlId, 1);
        Hu3DModelLayerSet(lbl_1_bss_4B4[i].mdlId, 0);
        Hu3DModelAttrSet(lbl_1_bss_4B4[i].mdlId, HU3D_MOTATTR_LOOP);
        Hu3DMotionTimeSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[i].mdlId, 0.0f);
        x = pos[k][1] + fn_1_3C74(350.0f);
        lbl_1_bss_4B4[i].pos.x = x;
        lbl_1_bss_4B4[i].pos.y = 750.0f;
        lbl_1_bss_4B4[i].pos.z = -930.0f;
        lbl_1_bss_4B4[i].rot.x = 0.0f;
        lbl_1_bss_4B4[i].rot.y = 0.0f;
        lbl_1_bss_4B4[i].rot.z = 0.0f;
        lbl_1_bss_4B4[i].timer = frandmod(90);
    }
}

s16 fn_1_A170(void);

s16 fn_1_9C1C(void)
{
    s16 result;
    s16 done;
    float speed;

    result = 0;
    done = 0;
    switch (lbl_1_bss_210.startMode) {
        case 0:
            fn_1_4EAC();
            if (lbl_1_bss_210.startTimer == 60) {
                fn_1_5008(0, 5, NULL);
            }
            if (lbl_1_bss_210.startTimer++ > 120) {
                lbl_1_bss_210.startTimer = 0;
                lbl_1_bss_210.startMode++;
            }
            break;
        case 1:
            speed = 120.0f;
            done = fn_1_2DA0(&Center.y, speed, 1573.0f, 214.0f);
            if (done == 0) {
                lbl_1_bss_3F4[0].reqF = 1;
                lbl_1_bss_3F4[0].speed = 1.0f;
                lbl_1_bss_3F4[0].time = 0.0f;
                lbl_1_bss_3F4[0].attrSet = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[0].attrReset = 0;
                lbl_1_bss_3F4[1].reqF = 1;
                lbl_1_bss_3F4[1].speed = 1.0f;
                lbl_1_bss_3F4[1].time = 0.0f;
                lbl_1_bss_3F4[1].attrSet = HU3D_MOTATTR_LOOP;
                lbl_1_bss_3F4[1].attrReset = 0;
                lbl_1_bss_2F4[0].startX = lbl_1_bss_2F4[0].pos.x;
                lbl_1_bss_2F4[1].startX = lbl_1_bss_2F4[1].pos.x;
                lbl_1_bss_2F4[0].startZ = lbl_1_bss_2F4[0].pos.z;
                lbl_1_bss_2F4[1].startZ = lbl_1_bss_2F4[1].pos.z;
                lbl_1_bss_210.startMode++;
            }
            break;
        case 2:
            speed = 90.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].pos.x, speed, lbl_1_bss_2F4[0].startX, -150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.x, speed, lbl_1_bss_2F4[1].startX, 150.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[0].pos.z, speed, lbl_1_bss_2F4[0].startZ, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].pos.z, speed, lbl_1_bss_2F4[1].startZ, 0.0f);
            if (done == 0) {
                lbl_1_bss_210.startMode++;
            }
            break;
        case 3:
            speed = 20.0f;
            done = fn_1_2DA0(&lbl_1_bss_2F4[0].rot.y, speed, 135.0f, 0.0f);
            done += fn_1_2DA0(&lbl_1_bss_2F4[1].rot.y, speed, -135.0f, 0.0f);
            if (done == 0) {
                M662_MOTSET(0, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                M662_MOTSET(1, 0, 0.0f, 10.0f, HU3D_MOTATTR_LOOP, 0);
                lbl_1_bss_210.startMode++;
            }
            break;
        case 4:
            if (lbl_1_bss_210.startTimer++ > 1) {
                lbl_1_bss_210.startTimer = 0;
                lbl_1_bss_210.startMode++;
            }
            break;
        case 5:
            result = 1;
            break;
    }
    if (lbl_1_bss_210.startMode >= 2) {
        result *= fn_1_A170();
    }
    return result;
}

s16 fn_1_A170(void)
{
    s16 result;
    s16 mdlNo;

    result = 0;
    if (lbl_1_bss_210.finishMode <= 3) {
        mdlNo = lbl_1_bss_210.finishMode + 32;
        Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
        if (lbl_1_bss_C60 == 0) {
            fn_1_5008(2, 6, &lbl_1_bss_4B4[lbl_1_bss_D0[lbl_1_bss_210.finishMode].mdlB].pos);
            lbl_1_bss_C60 = 1;
        }
        if (Hu3DMotionEndCheck(lbl_1_bss_4B4[mdlNo].mdlId)) {
            lbl_1_bss_C60 = 0;
            lbl_1_bss_210.finishMode++;
        }
    } else if (lbl_1_bss_210.finishMode <= 30) {
        if (lbl_1_bss_210.finishMode++ >= 30) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 1.0f);
            }
            lbl_1_bss_210.finishMode = 31;
        }
    } else if (lbl_1_bss_210.finishMode == 31) {
        if (Hu3DMotionTimeGet(lbl_1_bss_4B4[32].mdlId) >= 5.0f) {
            for (mdlNo = 32; mdlNo <= 35; mdlNo++) {
                Hu3DModelAttrSet(lbl_1_bss_4B4[mdlNo].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(lbl_1_bss_4B4[mdlNo].mdlId, 5.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[mdlNo].mdlId, 0.0f);
            }
            lbl_1_bss_210.finishMode++;
        }
    } else {
        result = 1;
    }
    return result;
}

s32 fn_1_A430(void)
{
    s32 result;

    result = 0;
    fn_1_4EFC(1, 100);
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return (s16)result;
}

s16 fn_1_A474(void)
{
    s16 result;

    result = 0;
    fn_1_984();
    result = fn_1_A7A4();
    fn_1_2670();
    return result;
}

s32 fn_1_A4B0(void)
{
    s16 i;

    switch (lbl_1_bss_210.winMode) {
        case 0:
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_2F4[i].winF >= 0) {
                    M662_MOTSET(i, 4, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                } else {
                    M662_MOTSET(i, 5, 0.0f, 5.0f, 0, HU3D_MOTATTR_LOOP);
                }
                fn_1_48E8(&lbl_1_bss_2F4[i], 5);
            }
            lbl_1_bss_210.winMode++;
            break;
        case 1:
            if (Hu3DMotionEndCheck(lbl_1_bss_4B4[16].mdlId)) {
                Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
                Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
                lbl_1_bss_210.winMode++;
            }
            break;
    }
    fn_1_984();
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A758(void)
{
    fn_1_A7A4();
    fn_1_2670();
    return 0;
}

s32 fn_1_A780(void)
{
    fn_1_57A8();
    return 0;
}

s16 fn_1_A7A4(void)
{
    float speed = 0.0f;
    s16 result = 0;
    s16 done = 0;
    s16 seqTbl[6][2] = { { 0, 64 }, { 10, 64 }, { 40, 80 }, { 50, 48 }, { 60, 64 }, { -1, -1 } };
    float time;

    switch (lbl_1_bss_210.camMode) {
        case 0:
            if (lbl_1_bss_210.seqTimer++ > 120) {
                lbl_1_bss_210.seqTimer = 0;
                lbl_1_bss_210.camY = Center.y;
                lbl_1_bss_210.camMode++;
            }
            break;
        case 1:
            speed = 60.0f;
            done = fn_1_2DA0(&Center.x, speed, 0.0f, lbl_1_bss_2F4[lbl_1_bss_210.winner].pos.x);
            done += fn_1_2DA0(&Center.y, speed, lbl_1_bss_210.camY, 200.0f + lbl_1_bss_2F4[lbl_1_bss_210.winner].pos.y);
            done += fn_1_2DA0(&Center.z, speed, -446.0f, -326.0f);
            done += fn_1_2DA0(&CRot.x, speed, -15.2f, -15.2f);
            done += fn_1_2DA0(&CRot.y, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CRot.z, speed, 0.0f, 0.0f);
            done += fn_1_2DA0(&CZoom, speed, 3317.7f, 2200.0f);
            if (done == 0) {
                lbl_1_bss_210.camMode++;
            }
            break;
        case 2:
            Hu3DModelAttrReset(lbl_1_bss_4B4[16].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DMotionTimeSet(lbl_1_bss_4B4[16].mdlId, 0.0f);
            Hu3DMotionSpeedSet(lbl_1_bss_4B4[16].mdlId, 1.0f);
            lbl_1_bss_4B4[16].pos.x = lbl_1_bss_2F4[lbl_1_bss_210.winner].pos.x;
            lbl_1_bss_4B4[16].pos.y = lbl_1_bss_2F4[lbl_1_bss_210.winner].pos.y;
            lbl_1_bss_4B4[16].pos.z = -1650.0f;
            lbl_1_bss_210.seqTimer = 0;
            lbl_1_bss_210.seqNo = 0;
            lbl_1_bss_210.camMode++;
            break;
        case 3:
            time = Hu3DMotionTimeGet(lbl_1_bss_4B4[16].mdlId);
            if (lbl_1_bss_210.seqTimer == seqTbl[lbl_1_bss_210.seqNo][0]) {
                lbl_1_bss_210.unkC8 = seqTbl[lbl_1_bss_210.seqNo][1];
                fn_1_5008(3, 7, NULL);
                lbl_1_bss_210.seqNo++;
                if (seqTbl[lbl_1_bss_210.seqNo][0] < 0) {
                    lbl_1_bss_210.seqNo = 0;
                }
            }
            if (lbl_1_bss_210.seqTimer++ > 104) {
                lbl_1_bss_210.seqTimer = 0;
            }
            result = 1;
            break;
    }
    return result;
}

void fn_1_ADD8(M662_PLAYER *player);

void fn_1_AC88(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_2F4[i].comF != 0) {
            lbl_1_bss_2F4[i].comNum = frandmod(5);
        }
    }
    if (lbl_1_bss_2F4[0].comNum == 0 && lbl_1_bss_2F4[1].comNum == 0) {
        i = frandmod(2);
        lbl_1_bss_2F4[i].comNum = frandmod(3) + 2;
    }
}

void fn_1_AD68(void)
{
    s16 i;
    M662_PLAYER *player;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_2F4[i];
        if (player->comF != 0) {
            fn_1_ADD8(player);
        }
    }
}

void fn_1_ADD8(M662_PLAYER *player)
{
    s16 stk;

    switch (player->comMode) {
        case 0:
            if (player->mode == 4 && player->timer > 35) {
                if (player->comNum > 0) {
                    if (player->lane == 3 || (player->playerNo == 1 && lbl_1_bss_2F4[0].lane == 3)) {
                        stk = -60;
                    } else if (player->lane == 0 || (player->playerNo == 1 && lbl_1_bss_2F4[0].lane == 0)) {
                        stk = 60;
                    } else {
                        stk = frandmod(100);
                        stk = (stk < 50) ? 60 : -60;
                    }
                    player->stkX = stk;
                    player->comTimer = frandmod(30) + 30;
                    player->comMode++;
                    player->comNum--;
                } else {
                    player->comTimer = frandmod(30) + 30;
                    player->comMode = 2;
                }
            }
            break;
        case 1:
            if (player->mode == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                }
            }
            break;
        case 2:
            if (player->mode == 4) {
                if (player->comTimer-- < 0) {
                    player->comMode = 0;
                    player->btn = PAD_BUTTON_A;
                }
            }
            break;
    }
}
/* @@END@@ */
