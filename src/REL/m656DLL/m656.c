/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m656DLL/m656.h"
#include "string.h"

#include "datadir_enum.h"

double cos(double x);
double sin(double x);

/* .bss comes out in reverse definition order */
M656_PLAYER *lbl_1_bss_AC[2];
M656_COURSE *lbl_1_bss_A4[2];
void *lbl_1_bss_24[2][16];
void *lbl_1_bss_1C[2];
s16 lbl_1_bss_18;
s32 lbl_1_bss_10[2];
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;

/* @@PART1@@ */
M656_PLAYER *fn_1_4F4C(s32 no)
{
    return lbl_1_bss_AC[no];
}

void *fn_1_4F64(s16 courseNo, s32 itemNo)
{
    return lbl_1_bss_24[courseNo][itemNo];
}

void *fn_1_4F88(s16 no)
{
    return lbl_1_bss_1C[no];
}

void fn_1_4FA4(s16 *teamPlayer)
{
    s16 i;
    s16 j;
    s32 notFound;

    for (i = 0; i < 2; i++) {
        notFound = TRUE;
        for (j = 0; j < 4; j++) {
            if (i == GwPlayerConf[j].grpNo) {
                teamPlayer[i] = j;
                notFound = FALSE;
                break;
            }
        }
        if (notFound) {
            teamPlayer[0] = 0;
            teamPlayer[1] = 1;
            break;
        }
    }
}

void fn_1_5050(OMOBJ *obj)
{
    M656_WORK *work = obj->data;
    s16 courseNo = rand8() % 4;
    s16 teamPlayer[2];
    HU3D_LIGHTID lightId;
    s32 i;

    lbl_1_bss_18 = -1;
    lbl_1_bss_10[0] = lbl_1_bss_10[1] = 0;
    lbl_1_bss_C = 1;
    lbl_1_bss_8 = 0;
    work->streamNo = -1;
    work->seNo = -1;
    fn_1_4FA4(teamPlayer);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
    fn_1_16C(10, 2, fn_1_5780);
    fn_1_16C(10, 0x210, fn_1_5FF8);
    for (i = 0; i < 2; i++) {
        lbl_1_bss_A4[i] = fn_1_16C(10, sizeof(M656_COURSE), fn_1_8B4C);
        lbl_1_bss_A4[i]->no = i;
        lbl_1_bss_A4[i]->courseNo = courseNo;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_AC[i] = fn_1_16C(20, sizeof(M656_PLAYER), fn_1_6990);
        lbl_1_bss_AC[i]->unk4 = i;
        lbl_1_bss_AC[i]->playerNo = teamPlayer[i];
        lbl_1_bss_AC[i]->unk8 = i;
    }
    fn_1_20C(obj, fn_1_5338);
}

void fn_1_5338(OMOBJ *obj)
{
    M656_WORK *work = obj->data;

    if (work->streamNo == -1 && MgSeqModeGet() == 2) {
        work->streamNo = HuAudSStreamPlay(0x57);
        work->seNo = HuAudFXPlayPan(0x824, 0x40);
    }
    if (MgSeqModeGet() == 5) {
        fn_1_20C(obj, fn_1_53C4);
        return;
    }
}

/* @@PART2@@ */
/* @@END@@ */
