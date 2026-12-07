#include "REL/m657Dll/m657.h"

typedef struct M657EspWork_s {
    /* 0x00 */ s16 espId[9];
    /* 0x12 */ s16 faceId[2];
} M657_ESPWORK;

OMOBJ *lbl_1_bss_48;
extern float lbl_1_data_338[2][2];

void fn_1_4E58(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M657_ESPWORK *work;
    obj = omAddObjEx(objman, 70, 0, 0, -1, fn_1_5248);
    lbl_1_bss_48 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M657_ESPWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M657_ESPWORK));
}

void fn_1_4EE0(void)
{
}

void fn_1_4EE4(s16 no)
{
    OMOBJ *obj = lbl_1_bss_30[no];
    M657PLAYERWORK *player2 = obj->data;
    M657PLAYERWORK *player = player2;
    M657_ESPWORK *work = lbl_1_bss_48->data;
    float y = player->pos.y;
    float rate;
    float h = 366.0f;
    float ofs;

    if (y > 1547.0f) {
        y = 1547.0f;
    }
    rate = (1547.0f - y) / 1547.0f;
    ofs = h * rate;
    espPosSet(work->faceId[no], lbl_1_data_338[no][0], ofs + lbl_1_data_338[no][1]);
}

u32 lbl_1_data_280[9] = { DATANUM(DATA_m657, 0x11), DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10),
    DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10), DATANUM(DATA_m657, 0x10) };
s16 lbl_1_data_2A4[9] = { 60, 70, 70, 70, 70, 70, 70, 70, 70 };
u32 lbl_1_data_2B8[14] = { DATANUM(DATA_mgconst, 0x20), DATANUM(DATA_mgconst, 0x21), DATANUM(DATA_mgconst, 0x22), DATANUM(DATA_mgconst, 0x23), DATANUM(DATA_mgconst, 0x24),
    DATANUM(DATA_mgconst, 0x25), DATANUM(DATA_mgconst, 0x26), DATANUM(DATA_mgconst, 0x27), DATANUM(DATA_mgconst, 0x28), DATANUM(DATA_mgconst, 0x29), DATANUM(DATA_mgconst, 0x2A),
    DATANUM(DATA_mgconst, 0x2B), DATANUM(DATA_mgconst, 0x2C), DATANUM(DATA_mgconst, 0x2D) };
float lbl_1_data_2F0[9][2] = { { 288.0f, 430.0f }, { 288.0f, 0.0f }, { 288.0f, 64.0f }, { 288.0f, 128.0f }, { 288.0f, 192.0f },
    { 288.0f, 256.0f }, { 288.0f, 320.0f }, { 288.0f, 384.0f }, { 288.0f, 448.0f } };
float lbl_1_data_338[2][2] = { { 272.0f, 52.0f }, { 304.0f, 52.0f } };

void fn_1_5020(void)
{
    M657_ESPWORK *work = lbl_1_bss_48->data;
    s16 i;
    for (i = 0; i < 9; i++) {
        espDispOff(work->espId[i]);
    }
    espDispOff(work->faceId[0]);
    espDispOff(work->faceId[1]);
}

void fn_1_5094(void)
{
    M657_ESPWORK *work = lbl_1_bss_48->data;
    s16 i;
    s16 grpNo;
    for (i = 0; i < 9; i++) {
        work->espId[i] = espEntry(lbl_1_data_280[i], lbl_1_data_2A4[i], 0);
        espPosSet(work->espId[i], lbl_1_data_2F0[i][0], lbl_1_data_2F0[i][1]);
    }
    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            work->faceId[grpNo] = espEntry(lbl_1_data_2B8[GwPlayerConf[i].charNo], 50, 0);
            espPosSet(work->faceId[grpNo], lbl_1_data_338[grpNo][0], lbl_1_data_338[grpNo][1]);
        }
    }
}

void fn_1_5248(OMOBJ *obj)
{
    M657_ESPWORK *work = lbl_1_bss_48->data;
    s16 i;
    s16 grpNo;
    for (i = 0; i < 9; i++) {
        work->espId[i] = espEntry(lbl_1_data_280[i], lbl_1_data_2A4[i], 0);
        espPosSet(work->espId[i], lbl_1_data_2F0[i][0], lbl_1_data_2F0[i][1]);
    }
    for (i = 0; i < 4; i++) {
        grpNo = GwPlayerConf[i].grpNo;
        if (grpNo == 0 || grpNo == 1) {
            work->faceId[grpNo] = espEntry(lbl_1_data_2B8[GwPlayerConf[i].charNo], 50, 0);
            espPosSet(work->faceId[grpNo], lbl_1_data_338[grpNo][0], lbl_1_data_338[grpNo][1]);
        }
    }
    obj->objFunc = fn_1_5414;
}

void fn_1_5414(OMOBJ *obj)
{
}
