/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m659Dll/m659.h"

void fn_1_329C(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M659_STAGEWORK *work;

    obj = omAddObjEx(objman, 30, 5, 1, -1, fn_1_39A8);
    lbl_1_bss_4C = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M659_STAGEWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M659_STAGEWORK));
}

void fn_1_3324(void) { }
void fn_1_3328(void)
{
    M659_STAGEWORK *work = lbl_1_bss_4C->data;
    M659_PART *part = NULL;
    s16 i;

    for (i = 0; i < work->partNum; i++) {
        part = &work->part[i];
        part->coll.active = 0;
        Hu3DModelAttrSet(part->mdlId, HU3D_ATTR_DISPOFF);
    }
}

s16 fn_1_33B0(void)
{
    M659_STAGEWORK *work = lbl_1_bss_4C->data;
    return work->rowNo;
}

void fn_1_33D8(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    s16 unk = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        u32 dataTbl[5] = { DATANUM(DATA_m659, 0x0D), DATANUM(DATA_m659, 0x0E), DATANUM(DATA_m659, 0x0F), DATANUM(DATA_m659, 0x10),
            DATANUM(DATA_m659, 0x11) };
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(dataTbl[i]);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelCameraSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, -1000.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_3510(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_ROW *row = NULL;
    M659_PART *part = NULL;
    s16 i = 0;
    s16 j = 0;

    for (i = 0; i < 22; i++) {
        row = &work->row[i];
        for (j = 0; j < 7; j++) {
            part = row->part[j];
            if (part != NULL) {
                if (part->pos.z < -500.0f && part->dispF == 0) {
                    continue;
                }
                part->pos.z -= 25.0f + work->speed / 66.0f;
                if (part->dispF == 0) {
                    if (part->pos.z < 11000.0f) {
                        fn_1_3898(part);
                        work->rowNo2 = i;
                    }
                } else if (part->pos.z < -500.0f) {
                    fn_1_38E8(part);
                    work->rowNo = i + 1;
                } else if (part->tpLvl < 1.0f) {
                    part->tpLvl += 0.01f;
                    if (part->tpLvl > 1.0f) {
                        part->tpLvl = 1.0f;
                    }
                    Hu3DModelTPLvlSet(part->mdlId, part->tpLvl);
                }
            }
        }
    }
    work->speed += 0.88f;
}

void fn_1_36DC(OMOBJ *obj, s16 rowNo)
{
    M659_STAGEWORK *work = obj->data;
    M659_ROW *row = &work->row[rowNo];
    M659_ROW *prev = NULL;
    M659_PART *part = NULL;
    u16 mask = row->mask;
    u16 full = 0;
    u16 bit = 0;
    s16 i;
    s16 col;

    for (i = 0; i < 7; i++) {
        full |= (1 << i);
    }
    row->num = 5 - ((rowNo < 5) ? 1 : 0);
    OSReport("parts index : %d ( %d )\n", rowNo, row->num);
    if (rowNo - 1 >= 0) {
        prev = &work->row[rowNo - 1];
        mask |= prev->mask;
    }
    for (i = 0; i < row->num; i++) {
        do {
            if (prev && (mask ^ full) == 0) {
                mask ^= prev->mask;
            }
            col = frand() % 7;
        } while (mask & (1 << col));
        bit = 1 << col;
        mask |= bit;
        row->mask |= bit;
        part = row->part[col] = &work->part[work->partNum];
        work->partNum++;
    }
}

void fn_1_3894(void)
{
}

void fn_1_3898(M659_PART *part)
{
    part->coll.active = 1;
    part->dispF = 1;
    Hu3DModelAttrReset(part->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(part->mdlId, part->tpLvl);
}

void fn_1_38E8(M659_PART *part)
{
    part->coll.active = 0;
    part->dispF = 0;
    Hu3DModelAttrSet(part->mdlId, HU3D_ATTR_DISPOFF);
}

s32 fn_1_392C(void)
{
    s32 no = rand8() % 16;
    s32 mdlTbl[17] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 2, 2, 2 };
    return mdlTbl[no];
}

void fn_1_39A8(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_PART *part = NULL;
    s32 unk18 = 0;
    s32 unk14 = 0;
    M659_ROW *row;
    M659COLL *col;
    s16 i;
    s16 j;
    s32 k;

    fn_1_33D8(obj);
    memset(work, 0, sizeof(work->row));
    work->partNum = 0;
    for (i = 0; i < 22; i++) {
        fn_1_36DC(obj, i);
        for (j = 0; j < 7; j++) {
            row = &work->row[i];
            if (row->mask & (1 << j)) {
                part = row->part[j];
                part->mdlId = Hu3DModelLink(obj->mdlId[fn_1_392C()]);
                Hu3DModelAttrReset(part->mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelLayerSet(part->mdlId, 6);
                part->pos.x = lbl_1_data_70[j] = 1200.0f - 400.0f * j;
                part->pos.y = 0.0f;
                part->pos.z = (11000.0f + 3050.0f * i) - ((rand8() % 200 - 100) * 4);
                part->rotSpeed.x = 0.1f * (frand() % 10);
                part->rotSpeed.y = 0.1f * (frand() % 10);
                Hu3DModelPosSetV(part->mdlId, &part->pos);
                Hu3DModelCameraSet(part->mdlId, 3);
                if (part->pos.z > 11000.0f) {
                    fn_1_38E8(part);
                }
                col = &part->coll;
                col->active = 1;
                col->group = 3;
                col->unk8 = 1;
                col->unkC = 0;
                col->unk10 = 0;
                col->obj = obj;
                col->func = NULL;
                col->hook = NULL;
                col->pos = &part->pos;
                col->unk24 = &part->vel;
                col->unk28 = part->pos;
                col->radius = 150.0f;
                col->unk38 = 1.0f;
                fn_1_4CA4(col);
            }
        }
    }
    work->mode = 0;
    lbl_1_bss_3C[0] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x15));
    lbl_1_bss_3C[7] = Hu3DModelLink(lbl_1_bss_3C[0]);
    lbl_1_bss_3C[1] = Hu3DModelCreateData(DATANUM(DATA_m659, 0x16));
    for (k = 2; k < 7; k++) {
        lbl_1_bss_3C[k] = Hu3DModelLink(lbl_1_bss_3C[1]);
    }
    for (k = 0; k < 8; k++) {
        Hu3DModelPosSet(lbl_1_bss_3C[k], 1400.0f - 400.0f * k, 0.0f, (k == 0 || k == 7) ? 0.0f : -3000.0f);
        Hu3DModelAttrReset(lbl_1_bss_3C[k], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_3C[k], HU3D_MOTATTR_LOOP);
        Hu3DMotionSpeedSet(lbl_1_bss_3C[k], 2.0f);
        Hu3DModelLayerSet(lbl_1_bss_3C[k], 4);
    }
    obj->objFunc = fn_1_4094;
}

void fn_1_4094(OMOBJ *obj)
{
    M659_STAGEWORK *work = obj->data;
    M659_PART *part = NULL;
    s16 i;

    switch (work->mode) {
        case 0:
            work->speed = 0.0f;
            work->mode++;
            break;
        case 1:
            if (MgSeqModeGet() > 6) {
                work->mode++;
            } else if (!fn_1_1840(0) && !fn_1_1840(1)) {
                fn_1_3510(obj);
            }
            break;
        case 2:
            if (MgSeqModeGet() == 7) {
                work->mode++;
            }
            break;
        case 3:
            break;
    }
    for (i = 0; i < work->partNum; i++) {
        part = &work->part[i];
        part->rot.x += part->rotSpeed.x;
        part->rot.y += part->rotSpeed.y;
        if (part->dispF == 1) {
            Hu3DModelPosSetV(part->mdlId, &part->pos);
            Hu3DModelRotSetV(part->mdlId, &part->rot);
        }
    }
}

/* Unreferenced .data at 0x194, after fn_1_36DC's string. */
struct {
    s32 unk0[4];
    char name[5][10];
} lbl_1_data_194 = { { 0, 0, 0, 0 }, { "col", "post_R", "post_L", "post_R_C", "post_L_C" } };
