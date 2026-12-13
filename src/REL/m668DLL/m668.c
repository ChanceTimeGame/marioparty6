/* @@HEAD@@ */
#include "REL/m668DLL/m668.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

/* .bss comes out in reverse definition order */
void *lbl_1_bss_644;
void *lbl_1_bss_640;
HuVecF lbl_1_bss_340[64];
HuVecF lbl_1_bss_40[64];
ANIMDATA *lbl_1_bss_3C;
M668_PLAYER *lbl_1_bss_2C[4];
M668_OBJ72CC *lbl_1_bss_28[1];
s32 lbl_1_bss_24;
M668_WORK *lbl_1_bss_20;
s32 lbl_1_bss_18[2];
s32 lbl_1_bss_14;
s32 lbl_1_bss_10;
s32 lbl_1_bss_C;
s32 lbl_1_bss_8;

s32 lbl_1_data_3C[10] = {
    DATANUM(DATA_mariomot, 0x00),
    DATANUM(DATA_mariomot, 0x01),
    DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03),
    DATANUM(DATA_mariomot, 0x04),
    DATANUM(DATA_mario, 0x17),
    DATANUM(DATA_mariomot, 0x06),
    DATANUM(DATA_mariomot, 0x07),
    DATANUM(DATA_mariomot, 0x14),
    0,
};

HuVecF lbl_1_data_64[4] = {
    { -650.0f, 0.0f, 0.0f },
    { -450.0f, 0.0f, 0.0f },
    { 450.0f, 0.0f, 0.0f },
    { 650.0f, 0.0f, 0.0f },
};

HuVecF lbl_1_data_94[2] = {
    { -550.0f, 0.0f, 0.0f },
    { 550.0f, 0.0f, 0.0f },
};

s32 lbl_1_data_AC = 1;

/* @@PART1@@ */
M668_PLAYER *fn_1_18B4(s32 no)
{
    return lbl_1_bss_2C[no];
}

M668_OBJ72CC *fn_1_18CC(s32 no)
{
    return lbl_1_bss_28[no];
}

void fn_1_18E4(s32 *team)
{
    s32 grpPlayer[4] = { -1, -1, -1, -1 };
    s32 grpNum[4] = { 0, 0, 0, 0 };
    s32 i;

    for (i = 0; i < 4; i++) {
        grpPlayer[GwPlayerConf[i].grpNo] = i;
        grpNum[GwPlayerConf[i].grpNo]++;
    }
    if (grpPlayer[0] == -1 || grpPlayer[1] == -1 || grpPlayer[2] != -1 || grpPlayer[3] != -1 || grpNum[0] != 2 || grpNum[1] != 2) {
        for (i = 0; i < 4; i++) {
            team[i] = i / 2;
        }
    } else {
        for (i = 0; i < 4; i++) {
            team[i] = GwPlayerConf[i].grpNo;
        }
    }
}

void fn_1_1A48(OMOBJ *obj)
{
    M668_WORK *work;
    s32 i;
    s32 j;
    s32 team[4];
    s16 order[2];

    work = obj->data;
    lbl_1_bss_20 = work;
    work->streamNo = -1;
    lbl_1_bss_644 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    memset(lbl_1_bss_644, 0, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0));
    lbl_1_bss_640 = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(40, 32, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    memset(lbl_1_bss_640, 0, GXGetTexBufferSize(40, 32, GX_TF_RGB565, GX_FALSE, 0));
    lbl_1_bss_3C = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_m668, 0x0F), HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_24 = -1;
    lbl_1_bss_18[0] = lbl_1_bss_18[1] = 0;
    fn_1_18E4(team);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.5f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };
        Hu3DShadowCreate(20.0f, 10.0f, 10000.0f);
        Hu3DShadowColSet(64, 0, 0);
        Hu3DShadowPosSet(&pos, &up, &target);
        Hu3DShadowTPLvlSet(0.5f);
    }
    fn_1_178(10, 8, fn_1_6EC8);
    fn_1_178(5, sizeof(M668_STAGE), fn_1_3858);
    fn_1_178(10, 2, fn_1_4508);
    order[0] = rand8() % 2;
    order[1] = rand8() % 2;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_2C[i] = fn_1_178(30, sizeof(M668_PLAYER), fn_1_494C);
        lbl_1_bss_2C[i]->no = i;
        lbl_1_bss_2C[i]->team = team[i];
        lbl_1_bss_2C[i]->unk8 = order[team[i]] + team[i] * 2;
        order[team[i]] = (order[team[i]] + 1) % 2;
    }
    for (i = 0; i < 1; i++) {
        lbl_1_bss_28[i] = fn_1_178(20, sizeof(M668_OBJ72CC), fn_1_72CC);
        lbl_1_bss_28[i]->no = i;
    }
    CharEffectLayerSet(7);
    HuAudFXPlay(2189);
    fn_1_218(obj, fn_1_1FC4);
}

/* @@PART2@@ */
/* @@END@@ */
