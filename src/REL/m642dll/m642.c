/* @@HEAD@@ */
#include "REL/m642dll/m642.h"

#pragma dont_inline on

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* A key of an effect's scale track (lbl_1_data_374). */
typedef struct M642ScaleKey_s {
    s32 time;
    float value[3];
} M642_SCALEKEY;

typedef struct M642ScaleTrack_s {
    s16 type;
    s16 num;
    u32 unk4;
    M642_SCALEKEY *key;
} M642_SCALETRACK;

MGSEQ_PARAM lbl_1_data_0 = {
    0, 0,
    fn_1_1C0, fn_1_1F4, fn_1_1F8, fn_1_254, fn_1_280, fn_1_2E0, fn_1_30C, fn_1_310, fn_1_314
};
s32 lbl_1_data_28[2] = { -1, 0 };
M642_SCOREDEF lbl_1_data_30[2] = {
    { 59.0f, 420.0f, 0.0f, 8.0f, 0.0f, 0, { 250, 0, 30, 255 }, 2, 2, { { 0, -28.0f, 0.0f }, { 1, -8.0f, 0.0f } } },
    { 517.0f, 420.0f, 0.0f, 8.0f, 0.0f, 0, { 0, 50, 250, 255 }, 2, 2, { { 0, -28.0f, 0.0f }, { 1, -8.0f, 0.0f } } },
};
unsigned int lbl_1_data_D8[] = {
    DATANUM(DATA_mariomot, 0x00), DATANUM(DATA_mariomot, 0x01), DATANUM(DATA_mariomot, 0x02),
    DATANUM(DATA_mariomot, 0x03), DATANUM(DATA_mariomot, 0x04), DATANUM(DATA_mariomot, 0x26), 0
};
s32 lbl_1_data_F4[4] = { 5, 11, 15, -1 };
char *lbl_1_data_124[2] = { "642seesaw-P1st", "642seesaw-P2st" };
/* fn_1_1F98's actions per seesaw motion, each step ending at a 0 */
s32 lbl_1_data_12C[6][20] = {
    { 11, 0, 2, 0, 4, 0, 12, 9, 0 },
    { 13, 0, 6, 0, 8, 0, 7, 10, 0, 1, 9, 0 },
    { 2, 0, 3, 9, 0, 5, 10, 0 },
    { 6, 0, 7, 10, 0, 1, 9, 0 },
    { 2, 0, 3, 9, 0, 5, 10, 0 },
    { 6, 0, 14, 10, 0 },
};
HuVecF lbl_1_data_30C = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_318 = { 0.0f, 0.0f, -1.0f };
GXColor lbl_1_data_324[2] = { { 255, 255, 255, 0 }, { 242, 234, 255, 0 } };
HuVecF lbl_1_data_32C = { 0.0f, 700.0f, 0.0f };
HuVecF lbl_1_data_338 = { 0.0f, 490.0f, 0.0f };
HuVecF lbl_1_data_344 = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_350 = { 0.0f, 0.0f, 2000.0f };
HuVecF lbl_1_data_35C = { 0.0f, 0.0f, 1500.0f };
HuVecF lbl_1_data_368 = { 0.0f, 1.0f, 0.0f };
M642_SCALEKEY lbl_1_data_374[4] = {
    { 0, { 0.3f, 0.3f, 0.3f } },
    { 10, { 1.0f, 1.0f, 1.0f } },
    { 30, { 0.0f, 0.0f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f } },
};
M642_SCALETRACK lbl_1_data_3B4 = { 0, 3, 0x001E0000, lbl_1_data_374 };
M642_SCALETRACK *lbl_1_data_3C0[3] = { NULL, NULL, (M642_SCALETRACK *)&lbl_1_data_3B4 };
MGPLAYER_MODE_FUNC lbl_1_data_3CC[MGPLAYER_MODE_MAX] = {
    NULL, fn_1_31C, fn_1_318, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};

/* defined with part 2's tables (it sits after them); fn_1_92C0 returns it */
extern s32 lbl_1_data_1578[][9][9];

/* .bss is laid out in reverse definition order */
M642_MAIN *lbl_1_bss_2C;
M642_PLAYER *lbl_1_bss_1C[4];
M642_STAGE *lbl_1_bss_18;
M642_CAMERA *lbl_1_bss_14;
void *lbl_1_bss_10;
M642_EFFMAN *lbl_1_bss_C;
void *lbl_1_bss_8;
s32 lbl_1_bss_4;
OMOBJMAN *lbl_1_bss_0;

/* @@PART1@@ */
int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void *fn_1_A0(int prio, u32 size, OMOBJ_FUNC func)
{
    OMOBJ *obj = omAddObjEx(lbl_1_bss_0, prio, 0, 0, 0, func);
    if (size != 0) {
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, size, HU_MEMNUM_OVL);
        memset(obj->data, 0, size);
    } else {
        obj->data = NULL;
    }
    return obj->data;
}

void fn_1_140(OMOBJ *obj, OMOBJ_FUNC func)
{
    obj->objFunc = func;
}

void ObjectSetup(void)
{
    lbl_1_bss_0 = MgActorObjectSetup();
    MgActorColCylReset();
    HuPrcChildCreate(fn_1_19C, 100, 0x3000, 0, lbl_1_bss_0);
}

void fn_1_19C(void)
{
    MgSeqCreate(&lbl_1_data_0);
    while (TRUE) {
        MgActorExec();
        HuPrcVSleep();
    }
}

void fn_1_1C0(s16 mode, s16 frameNo)
{
    lbl_1_data_28[0] = -1;
    fn_1_5CC();
    MgSeqModeNext();
}

void fn_1_1F4(s16 mode, s16 frameNo)
{
}

void fn_1_1F8(s16 mode, s16 frameNo)
{
    if (lbl_1_data_28[0] == -1 && GameMesFXPlayCheck(MgSeqGameMesIdGet())) {
        lbl_1_data_28[0] = HuAudSStreamPlay(0x4C);
    }
}

void fn_1_254(s16 mode, s16 frameNo)
{
    if (fn_1_64C()) {
        MgSeqModeNext();
    }
}

void fn_1_280(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0 && lbl_1_data_28[0] != -1) {
        HuAudSStreamFadeOut(lbl_1_data_28[0], 100);
        lbl_1_data_28[0] = -1;
    }
}

void fn_1_2E0(s16 mode, s16 frameNo)
{
    if (fn_1_698()) {
        MgSeqModeNext();
    }
}

void fn_1_30C(s16 mode, s16 frameNo)
{
}

void fn_1_310(s16 mode, s16 frameNo)
{
}

void fn_1_314(s16 mode, s16 frameNo)
{
}

void fn_1_318(MGPLAYER *player)
{
}

void fn_1_31C(MGPLAYER *player)
{
}

float fn_1_320(HuVecF *vec)
{
    return atan2(vec->x, vec->z) * 180.0 / M_PI;
}

float fn_1_378(float start, float end, float t)
{
    float diff;
    float result;

    diff = fmod(end - start, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    result = fmod(start + t * diff, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

void fn_1_47C(M642_MAIN *work)
{
    s32 num[4];
    s32 i;
    s32 side;

    if (lbl_1_bss_2C != NULL) {
        for (i = 0; i < 4; i++) {
            num[i] = 0;
        }
        for (i = 0; i < 4; i++) {
            side = GwPlayerConf[i].grpNo;
            lbl_1_bss_2C->side[i] = side;
            num[side]++;
        }
        if (num[0] != 2 || num[1] != 2 || num[2] != 0 || num[3] != 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_2C->side[i] = i % 2;
            }
        }
    }
}

int fn_1_594(M642_PLAYER *work)
{
    if (lbl_1_bss_2C == NULL) {
        return;
    }
    return lbl_1_bss_2C->side[work->playerNo];
}

void fn_1_5CC(void)
{
    lbl_1_bss_2C = fn_1_A0(100, sizeof(M642_MAIN), fn_1_31CC);
}

void fn_1_608(void)
{
    if (lbl_1_bss_2C != NULL) {
        lbl_1_bss_2C->mode == 1;
    }
}

BOOL fn_1_64C(void)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    return lbl_1_bss_2C->mode == 1;
}

BOOL fn_1_698(void)
{
    if (lbl_1_bss_2C == NULL) {
        return FALSE;
    }
    return lbl_1_bss_2C->mode == 2;
}

void fn_1_6E4(M642_SCOREDEF *def)
{
    s32 boxId;
    s32 grpId;
    MGSCORE *score;
    s32 no;
    s32 i;
    s32 sprNo;
    s32 sprId;

    boxId = MgScoreBoxCreate(88, 40);
    MgScoreBoxPosSet(boxId, def->x, def->y);
    MgScoreBoxColorSet(boxId, def->color.r, def->color.g, def->color.b);
    score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
    MgScoreMaxDigitSet(score, def->digit);
    MgScorePosSet(score, def->x + def->dx, def->y + def->dy);
    MgScoreColorSet(score, 255, 216, 21);
    no = lbl_1_bss_2C->scoreNum;
    lbl_1_bss_2C->score[no].boxId = boxId;
    lbl_1_bss_2C->score[no].score = score;
    lbl_1_bss_2C->score[no].num = def->num;
    grpId = HuSprGrpCreate(def->num);
    HuSprGrpPosSet(grpId, def->x, def->y);
    for (i = 0; i < def->num; i++) {
        sprNo = def->spr[i].no;
        sprId = HuSprCreate(lbl_1_bss_2C->animDef[sprNo].anim, 10, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
        HuSprPosSet(grpId, i, def->spr[i].x, def->spr[i].y);
    }
    lbl_1_bss_2C->score[no].grpId = grpId;
    lbl_1_bss_2C->scoreNum++;
    lbl_1_bss_2C->score[no].value = 0;
    MgScoreValueSet(score, 0);
    fn_1_914(no, FALSE);
}

void fn_1_914(s32 no, s32 disp)
{
    M642_SCORE *score = &lbl_1_bss_2C->score[no];
    s32 i;

    if (disp == TRUE) {
        MgScoreBoxDispSet(score->boxId, TRUE);
        MgScoreDispOn(score->score);
        for (i = 0; i < score->num; i++) {
            HuSprAttrReset(score->grpId, i, HUSPR_ATTR_DISPOFF);
        }
    } else {
        MgScoreBoxDispSet(score->boxId, FALSE);
        MgScoreDispOff(score->score);
        for (i = 0; i < score->num; i++) {
            HuSprAttrSet(score->grpId, i, HUSPR_ATTR_DISPOFF);
        }
    }
}

void fn_1_9FC(s32 no, s32 value)
{
    M642_SCORE *score = &lbl_1_bss_2C->score[no];

    score->value += value;
    MgScoreValueSet(score->score, score->value);
}

s32 fn_1_A60(s32 no)
{
    M642_SCORE *score = &lbl_1_bss_2C->score[no];

    return score->value;
}

void fn_1_A90(M642_PLAYER *work)
{
    HSF_OBJECT *hsfObj = NULL;
    s32 side;
    s32 slot;
    HuVecF pos;

    if (lbl_1_bss_18 != NULL) {
        side = work->side;
        slot = frandmod(2);
        if (lbl_1_bss_18->player[side][slot]) {
            slot = 1 - slot;
        }
        lbl_1_bss_18->player[side][slot] = work;
        hsfObj = Hu3DModelObjPtrGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[slot]);
        pos.x = hsfObj->mesh.base.pos.x;
        pos.y = hsfObj->mesh.base.pos.y;
        pos.z = hsfObj->mesh.base.pos.z;
        MgActorPosSet(work->player->actor, &pos);
        work->pos = pos;
        work->slot = slot;
        work->rotY = hsfObj->mesh.base.rot.y;
        MgActorRotYSet(work->player->actor, work->rotY);
        work->player->actor->gravity = 0.0f;
        lbl_1_bss_18->num[side]++;
    }
}

BOOL fn_1_C14(M642_PLAYER *work)
{
    if (lbl_1_bss_18 == NULL) {
        return;
    }
    if (lbl_1_bss_18->player[0][lbl_1_bss_18->turn] == work) {
        return TRUE;
    }
    if (lbl_1_bss_18->player[1][lbl_1_bss_18->turn] == work) {
        return TRUE;
    }
    return FALSE;
}

M642_PLAYER *fn_1_CAC(s32 side)
{
    if (lbl_1_bss_18 == NULL) {
        return;
    }
    lbl_1_bss_18->player[side][lbl_1_bss_18->turn];
    return lbl_1_bss_18->player[side][lbl_1_bss_18->turn];
}

void fn_1_D2C(void)
{
    lbl_1_bss_18->turn = (lbl_1_bss_18->turn + 1) % 2;
}

M642_ITEM *fn_1_D6C(s32 side, M642_ITEM *def)
{
    M642_ITEM *item;

    if (lbl_1_bss_18 == NULL) {
        return;
    }
    item = fn_1_86B0(lbl_1_bss_18->pool[side]);
    if (!item) {
        return;
    }
    *item = *def;
    return item;
}

void fn_1_E48(s32 side, M642_PLAYER *work)
{
    M642_STAGE *stage;
    M642_POOL *pool;
    M642_ITEM *item;
    M642_PLAYER *player;
    MGACTOR *actor;
    COLBODY *body;
    float itemRadius;
    float radius;
    float len;
    float range;
    HuVecF itemPos;
    HuVecF pos;
    HuVecF dist;

    stage = lbl_1_bss_18;
    pool = stage->pool[side];
    for (item = fn_1_8794(pool); item; item = fn_1_87D0(pool, item)) {
        item->flags &= ~2;
    }
    player = work;
    actor = player->player->actor;
    body = ColBodyGet(actor->no);
    radius = body->param.radius;
    MgActorPosGet(actor, &pos);
    pos.y += 75.0f;
    for (item = fn_1_8794(pool); item; item = fn_1_87D0(pool, item)) {
        if (!(item->flags & 4) && item->update) {
            item->update(item);
        }
        if (!(item->flags & 6)) {
            itemRadius = item->radius;
            itemPos = item->pos;
            PSVECSubtract(&pos, &itemPos, &dist);
            len = fn_1_77AC(dist.z * dist.z + (dist.x * dist.x + dist.y * dist.y));
            range = itemRadius + radius;
            if (fn_1_77A4(len) < range) {
                item->flags |= 2;
                if (item->hit) {
                    item->hit(player, item);
                }
            }
        }
    }
}

void fn_1_105C(void)
{
    if (lbl_1_bss_14 != NULL) {
        lbl_1_bss_14->mode = 1;
    }
}

void fn_1_108C(void)
{
    if (lbl_1_bss_14 != NULL) {
        lbl_1_bss_14->mode = 5;
    }
}

void fn_1_10BC(M642_ITEM *item)
{
    Hu3DModelRotSetV(item->mdlId, &item->rot);
    item->rot.y += 5.0f;
}

void fn_1_1108(M642_PLAYER *work, M642_ITEM *item)
{
    s32 camBit;

    item->flags |= 4;
    camBit = (item->side == 0) ? 1 : 2;
    CharEffectCoinGlowCreate(camBit, &item->pos);
    {
        s32 seNo = 7;
        float vol = 0.0f;
        float pan = 640.0f;
        fn_1_8F9C(&item->pos, camBit, vol, pan, seNo);
    }
    Hu3DModelAttrSet(item->mdlId, HU3D_ATTR_DISPOFF);
    fn_1_9FC(work->side, 1);
}

void fn_1_11E4(s32 side, s32 tblNo)
{
    M642_STAGE *stage = lbl_1_bss_18;
    M642_ITEM def = { 0 };
    struct {
        u32 unk[8];
    } unused = { 0 };
    s32 i = 0;
    s32 j = 0;
    s32 num = 0;
    s32 camBit;
    s32 mdlId;
    float w;
    float h;
    HuVecF pos;

    camBit = (side == 0) ? 1 : 2;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (num >= 20) {
                goto end;
            }
            if (lbl_1_data_1578[tblNo][i][j] != 0) {
                mdlId = lbl_1_bss_2C->obj[6]->mdlId[lbl_1_bss_18->itemNum + 1];
                def.mdlId = mdlId;
                def.hit = fn_1_1108;
                def.update = fn_1_10BC;
                def.side = side;
                def.height = 40.0f;
                def.radius = 40.0f;
                lbl_1_bss_18->item[side][i][j] = fn_1_D6C(side, &def);
                w = 100.0f;
                h = 200.0f;
                pos.x = -450.0f + w * j + 0.5f * w;
                pos.y = 5400.0f - h * i - 0.5f * h;
                pos.z = 0.0f;
                lbl_1_bss_18->item[side][i][j]->pos = pos;
                Hu3DModelPosSetV(mdlId, &pos);
                Hu3DModelCameraSet(mdlId, camBit);
                lbl_1_bss_18->itemNum++;
                num++;
            }
        }
    }
end:
    num = 0;
}

void fn_1_1564(M642_EFFECT *eff)
{
    s32 mdlId = eff->mdlId;
    s32 time = eff->time;
    HuVecF scale;
    HuVecF pos;

    if (time == 0) {
        Hu3DModelCameraSet(mdlId, eff->camBit);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        pos = eff->pos;
        pos.z += 400.0f;
        pos.x *= 0.8f;
        Hu3DModelPosSetV(mdlId, &pos);
    }
    fn_1_8870(eff->anim, eff->time, 2, &scale.x);
    Hu3DModelScaleSet(mdlId, scale.x, scale.y, scale.z);
    if (fn_1_8814(eff->anim, eff->time)) {
        fn_1_3190(eff);
    }
}

typedef struct M642ComCand_s {
    M642_ITEM *item;
    float dist;
    s16 i;
    s16 j;
} M642_COMCAND;

BOOL fn_1_1660(s32 side, HuVecF *from, HuVecF *out, u32 flags)
{
    s32 num;
    s32 sel;
    s32 a;
    s32 i;
    s32 j;
    s32 b;
    M642_ITEM *cand;
    s32 row;
    s32 ok;
    M642_ITEM *item;
    s32 found;
    float dist;
    M642_COMCAND list[9];
    HuVecF pos;
    M642_COMCAND tmp;

    row = (5400.0f - from->y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return FALSE;
    }
    num = 0;
    item = NULL;
    found = FALSE;
    for (i = row; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            cand = lbl_1_bss_18->item[side][i][j];
            if (cand) {
                ok = !(cand->flags & 4) ? TRUE : FALSE;
                if ((flags & 3) && lbl_1_bss_2C->lastI == i && lbl_1_bss_2C->lastJ == j) {
                    ok = FALSE;
                    found = TRUE;
                }
                if (ok) {
                    Hu3DModelPosGet(cand->mdlId, &pos);
                    dist = fn_1_77A4(pos.x - from->x);
                    list[num].item = cand;
                    list[num].dist = dist;
                    list[num].i = i;
                    list[num].j = j;
                    num++;
                }
            }
        }
        if (num != 0) {
            break;
        }
    }
    for (a = 0; a < num; a++) {
        for (b = a + 1; b < num; b++) {
            ok = (list[a].dist > list[b].dist) ? TRUE : FALSE;
            if (ok) {
                tmp = list[a];
                list[a] = list[b];
                list[b] = tmp;
            }
        }
    }
    if (num == 0) {
        return FALSE;
    }
    if (num == 1) {
        sel = 0;
    } else if (flags & 1) {
        if (flags & 4) {
            if (found) {
                sel = 0;
            } else {
                sel = frandmod(2);
            }
        } else {
            sel = frandmod(num);
        }
    } else if (flags & 4) {
        sel = 0;
    } else {
        sel = frandmod(2);
    }
    item = list[sel].item;
    if (flags & 3) {
        lbl_1_bss_2C->lastI = list[sel].i;
        lbl_1_bss_2C->lastJ = list[sel].j;
    }
    Hu3DModelPosGet(item->mdlId, out);
    if (flags & 2) {
        dist = out->x - from->x;
        out->x += 100.0f * (!(dist > 0.0f) ? -1 : 1);
        out->y += 200.0f;
    }
    return TRUE;
}

int fn_1_1ABC(s32 side, s32 i, s32 j)
{
    s16 a;
    s16 b;
    M642_ITEM *item;
    s16 jMin;
    s16 jMax;
    s16 iMin;
    s16 iMax;
    s16 num;
    s32 rangeJ = 2;
    s32 rangeI = 2;

    iMin = i;
    if (iMin < 0) {
        iMin = 0;
    }
    iMax = i + rangeI;
    if (iMax >= 8) {
        iMax = 8;
    }
    jMin = j - rangeJ;
    if (jMin < 0) {
        jMin = 0;
    }
    jMax = j + rangeJ;
    if (jMax >= 8) {
        jMax = 8;
    }
    num = 0;
    for (a = iMin; a <= iMax; a++) {
        for (b = jMin; b <= jMax; b++) {
            item = lbl_1_bss_18->item[side][a][b];
            if (item && !(item->flags & 4)) {
                num++;
            }
        }
    }
    return num;
}

typedef struct M642ComCell_s {
    float dist;
    s32 num;
    float x;
    float y;
} M642_COMCELL;

BOOL fn_1_1BC8(s32 side, HuVecF *from, HuVecF *out)
{
    s32 row;
    s32 num;
    s32 unused;
    s32 i;
    s32 j;
    M642_ITEM *item;
    s32 ok;
    s32 a;
    s32 b;
    M642_COMCELL *cell;
    s32 sel;
    M642_COMCELL list[9];
    HuVecF d;
    M642_COMCELL tmp;

    row = (5400.0f - from->y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return FALSE;
    }
    num = 0;
    unused = 0;
    for (i = row; i <= row; i++) {
        for (j = 0; j < 9; j++) {
            item = lbl_1_bss_18->item[side][i][j];
            if (!item) {
                ok = TRUE;
            } else if (item->flags & 4) {
                ok = TRUE;
            }
            if (ok) {
                list[num].x = 50.0f + (-450.0f + 100.0f * j);
                list[num].y = 5400.0f - 200.0f * i - 100.0f;
                list[num].num = fn_1_1ABC(side, i, j);
                d.x = list[num].x - from->x;
                d.y = list[num].y - from->y;
                list[num].dist = fn_1_77AC(d.x * d.x + d.y * d.y);
                if (list[num].dist < 40.0f) {
                    num++;
                }
            }
        }
        if (num != 0) {
            break;
        }
    }
    for (a = 0; a < num; a++) {
        for (b = a + 1; b < num; b++) {
            ok = FALSE;
            if (list[a].num > list[b].num) {
                ok = TRUE;
            }
            if (ok) {
                tmp = list[a];
                list[a] = list[b];
                list[b] = tmp;
            }
        }
    }
    if (num == 0) {
        return FALSE;
    }
    if (num == 1) {
        cell = &list[0];
    } else {
        sel = frandmod(2);
        cell = &list[sel];
    }
    out->x = cell->x;
    out->y = cell->y;
    out->z = 0.0f;
    return TRUE;
}

/* Sound and voice helpers of the seesaw timing hook: statement sequences on the hook's
   locals (an inline function would fold the constants into the calls). */
#define SEESAW_FX(p, se)                                     \
    {                                                        \
        player = (p);                           \
        seNo = (se);                                     \
        _CharFXPlay(player->player->charNo, seNo, FALSE);    \
    }

#define SEESAW_SE(p, se1, se2)                               \
    {                                                        \
        player = (p);                           \
        camBit = player->player->camBit;                 \
        seNo = (camBit == 1) ? (se1) : (se2);            \
        vol = 0.0f;                                    \
        pan = 640.0f;                                  \
        fn_1_8F9C(&pos, camBit, vol, pan, seNo);             \
    }

#define SEESAW_SE_POS(p, se1, se2)                           \
    {                                                        \
        player = (p);                           \
        camBit = player->player->camBit;                 \
        seNo = (camBit == 1) ? (se1) : (se2);            \
        vol = 0.0f;                                    \
        pan = 640.0f;                                  \
        MgActorPosGet(player->player->actor, &pos);          \
        fn_1_8F9C(&pos, camBit, vol, pan, seNo);             \
    }

#define SEESAW_SE_ALL(p, se1, se2)                           \
    {                                                        \
        player = (p);                           \
        camBit = player->player->camBit;                 \
        seNo = (camBit == 1) ? (se1) : (se2);            \
        vol = 0.0f;                                    \
        pan = 640.0f;                                  \
        fn_1_9008(&pos, vol, pan, seNo);                     \
    }

#define SEESAW_SE_ALL_POS(p, se1, se2)                       \
    {                                                        \
        player = (p);                           \
        camBit = player->player->camBit;                 \
        seNo = (camBit == 1) ? (se1) : (se2);            \
        vol = 0.0f;                                    \
        pan = 640.0f;                                  \
        MgActorPosGet((p)->player->actor, &pos);             \
        fn_1_9008(&pos, vol, pan, seNo);                     \
    }

void fn_1_1F98(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 i;
    M642_PLAYER *player;
    s32 seNo;
    s32 camBit;
    s32 j;
    s32 loop;
    s32 code;
    float vol;
    float pan;
    s32 mot[6];
    HuVecF pos;
    M642_PLAYER *front[2];
    M642_PLAYER *back[2];

    front[0] = lbl_1_bss_18->player[0][0];
    front[1] = lbl_1_bss_18->player[1][0];
    back[0] = lbl_1_bss_18->player[0][1];
    back[1] = lbl_1_bss_18->player[1][1];
    if (lagF) {
        if (lbl_1_bss_18->timingMot != motId) {
            lbl_1_bss_18->timingMot = motId;
            lbl_1_bss_18->timingStep = 0;
            mot[0] = lbl_1_bss_2C->obj[3]->mtnId[1];
            mot[1] = lbl_1_bss_2C->obj[3]->mtnId[3];
            mot[2] = lbl_1_bss_2C->obj[3]->mtnId[4];
            mot[3] = lbl_1_bss_2C->obj[3]->mtnId[5];
            mot[4] = lbl_1_bss_2C->obj[3]->mtnId[6];
            mot[5] = lbl_1_bss_2C->obj[3]->mtnId[7];
            lbl_1_bss_18->timingRow = -1;
            for (j = 0; j < 6; j++) {
                if (motId == mot[j]) {
                    lbl_1_bss_18->timingRow = j;
                    break;
                }
            }
        }
        for (loop = TRUE; loop; lbl_1_bss_18->timingStep++) {
            code = lbl_1_data_12C[lbl_1_bss_18->timingRow][lbl_1_bss_18->timingStep];
            switch (code) {
                case 11:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(front[i], 3, 5.0f, 0);
                        if (i == 0) {
                            SEESAW_FX(front[i], 0xC1);
                        }
                    }
                    break;
                case 12:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(front[i], 0, 5.0f, 0);
                        MgActorPosGet(front[i]->player->actor, &pos);
                        CharModelLandDustCreate(front[i]->charNo, &pos);
                        if (i == 0) {
                            SEESAW_SE_ALL(front[i], 0x79C, 0x79D);
                        }
                    }
                    break;
                case 1:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(front[i], 3, 5.0f, 0);
                        SEESAW_SE_POS(front[i], 0x798, 0x799);
                    }
                    break;
                case 2:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(front[i], 4, 5.0f, 0);
                    }
                    break;
                case 3:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(front[i], 0, 5.0f, 0);
                        MgActorPosGet(front[i]->player->actor, &pos);
                        CharModelLandDustCreate(front[i]->charNo, &pos);
                        SEESAW_SE(front[i], 0x79C, 0x79D);
                    }
                    break;
                case 4:
                    Hu3DMotionShiftSet(lbl_1_bss_2C->obj[4]->mdlId[0], lbl_1_bss_2C->obj[4]->mtnId[1], 0.0f, 0.0f, 0);
                    for (i = 0; i < 2; i++) {
                        if (i == 0) {
                            SEESAW_SE_ALL_POS(front[i], 0x796, 0x797);
                        }
                    }
                    break;
                case 13:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(back[i], 3, 5.0f, 0);
                        SEESAW_FX(back[i], 0xC1);
                    }
                    break;
                case 5:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(back[i], 3, 5.0f, 0);
                        SEESAW_SE_POS(back[i], 0x798, 0x799);
                    }
                    break;
                case 6:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(back[i], 4, 5.0f, 0);
                    }
                    break;
                case 7:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(back[i], 0, 5.0f, 0);
                        MgActorPosGet(back[i]->player->actor, &pos);
                        CharModelLandDustCreate(back[i]->charNo, &pos);
                        SEESAW_SE(back[i], 0x79C, 0x79D);
                    }
                    break;
                case 14:
                    for (i = 0; i < 2; i++) {
                        fn_1_29BC(back[i], 0, 5.0f, 0);
                        MgActorPosGet(back[i]->player->actor, &pos);
                        CharModelLandDustCreate(back[i]->charNo, &pos);
                        SEESAW_FX(back[i], 0xB9);
                    }
                    break;
                case 8:
                    Hu3DMotionShiftSet(lbl_1_bss_2C->obj[5]->mdlId[0], lbl_1_bss_2C->obj[5]->mtnId[1], 0.0f, 0.0f, 0);
                    for (i = 0; i < 2; i++) {
                        SEESAW_SE(back[i], 0x796, 0x797);
                    }
                    break;
                case 9:
                    for (i = 0; i < 2; i++) {
                        omVibrate(front[i]->player->playerNo, 20, 4, 4);
                    }
                    break;
                case 10:
                    for (i = 0; i < 2; i++) {
                        omVibrate(back[i]->player->playerNo, 20, 4, 4);
                    }
                    break;
                case 0:
                    loop = FALSE;
                    break;
            }
        }
    }
}

void fn_1_29BC(M642_PLAYER *work, int motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[motNo], 0.0f, shift, attr);
    }
}

float fn_1_2A38(HuVecF *a, HuVecF *b, float y)
{
    float dy = b->y - a->y;

    if (dy > 0.0f) {
        if (a->y < y && b->y >= y) {
            return 1.0f;
        }
    } else if (dy < 0.0f) {
        if (a->y > y && b->y <= y) {
            return -1.0f;
        }
    }
    return 0.0f;
}

void fn_1_2AEC(M642_PLAYER *work, s32 mode)
{
    work->mode = work->modeNext = mode;
}

void fn_1_2AFC(M642_PLAYER *work)
{
    work->mode = work->modeNext;
}

u32 fn_1_2B08(M642_EFFECT *eff, u32 mask)
{
    if (eff->time == 0) {
        return 0;
    }
    return eff->flags & mask;
}

M642_PARPARAM lbl_1_data_450 = {
    0, { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 0.0f, 2.0f, 1.0f }, { 0.8f, 0.8f, 0.8f }, 0.2f, 10.0f, 8.0f, -8.0f, 0.02f
};

void fn_1_2B28(s32 side, float scale, HuVecF *pos, float yScale)
{
    s16 i;
    s32 num;
    s32 camBit;
    float dist;
    float speedMin;
    float velMul;
    float angStep;
    float angle;
    float s;
    float c;
    float size;
    float sizeMin;
    float gravityBase;
    float distMin;
    float speedRange;
    float gravityAdd;
    float speed;
    float sizeRange;
    float distRange;
    float gravityMul;
    HuVecF parPos;
    HuVecF dir;
    HuVecF vec;

    camBit = (side == 0) ? 1 : 2;
    num = 12;
    speedMin = 70.0f;
    speedRange = 70.0f;
    velMul = 0.8f;
    gravityBase = 0.0f;
    gravityAdd = 20.0f;
    gravityMul = 0.01f;
    angStep = 360.0f / num;
    distMin = 10.0f;
    distRange = 10.0f;
    angle = 60.0f;
    sizeMin = 30.0f;
    sizeRange = 10.0f;
    for (i = 0; i < num; i++) {
        s = sin(M_PI * (angStep * i) / 180.0);
        c = cos(M_PI * (angStep * i) / 180.0);
        dist = scale * (distMin + frandmod(distRange));
        vec.x = dist;
        vec.y = dist / sin(M_PI * (90.0f - angle) / 180.0) * sin(M_PI * angle / 180.0);
        vec.z = 0.0f;
        fn_1_8A50(&vec, &vec);
        dir.x = s * vec.x;
        dir.y = vec.y * yScale;
        dir.z = c * vec.x;
        fn_1_8A50(&dir, &dir);
        parPos.x = pos->x + s * dist;
        parPos.y = pos->y;
        parPos.z = pos->z + c * dist;
        speed = scale * (speedMin + frandmod(speedRange));
        lbl_1_data_450.vel.x = dir.x * speedMin;
        lbl_1_data_450.vel.y = dir.y * speedMin;
        lbl_1_data_450.vel.z = dir.z * speedMin;
        lbl_1_data_450.velMul.x = velMul;
        lbl_1_data_450.velMul.y = velMul;
        lbl_1_data_450.velMul.z = velMul;
        lbl_1_data_450.gravity = gravityMul * (gravityBase + gravityAdd);
        size = scale * (sizeMin + frandmod(sizeRange));
        fn_1_7D1C(&lbl_1_bss_2C->parDef[side], camBit, parPos.x, parPos.y, parPos.z, size, &lbl_1_data_450);
    }
}

M642_EFFECT *fn_1_302C(s32 type)
{
    M642_EFFECT *eff;

    for (eff = fn_1_8794(lbl_1_bss_C->pool); eff; eff = fn_1_87D0(lbl_1_bss_C->pool, eff)) {
        if (!(eff->flags & 1) && eff->type == type) {
            eff->flags |= 1;
            eff->time = 0;
            return eff;
        }
    }
    return NULL;
}

void fn_1_30D8(M642_EFFECT *eff)
{
    eff->flags &= ~1;
}

M642_EFFECT *fn_1_30EC(s32 side, HuVecF *pos)
{
    M642_EFFECT *eff = fn_1_302C(0);

    if (eff) {
        eff->camBit = (side == 0) ? 1 : 2;
        eff->unkA = 0;
        eff->time = 0;
        eff->pos = *pos;
        return eff;
    }
    return NULL;
}

void fn_1_3190(M642_EFFECT *eff)
{
    fn_1_30D8(eff);
    Hu3DModelAttrSet(eff->mdlId, HU3D_ATTR_DISPOFF);
}

void fn_1_31CC(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    fn_1_47C(work);
    work->obj[0] = fn_1_84D8(fn_1_91EC(1));
    work->obj[1] = fn_1_84D8(fn_1_91EC(2));
    work->obj[2] = fn_1_84D8(fn_1_91EC(3));
    work->obj[3] = fn_1_84D8(fn_1_91EC(4));
    work->obj[4] = fn_1_84D8(fn_1_91EC(5));
    work->obj[5] = fn_1_84D8(fn_1_91EC(6));
    work->obj[6] = fn_1_84D8(fn_1_91EC(7));
    work->obj[7] = fn_1_84D8(fn_1_91EC(8));
    work->parDef = fn_1_8568(fn_1_9250(0));
    work->animDef = fn_1_859C(fn_1_92B4());
    frandom(OSGetTick());
    lbl_1_bss_14 = fn_1_A0(10, sizeof(M642_CAMERA), fn_1_42D0);
    lbl_1_bss_10 = fn_1_A0(10, 8, fn_1_4C60);
    lbl_1_bss_18 = fn_1_A0(10, sizeof(M642_STAGE), fn_1_4EC4);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_1C[i] = fn_1_A0(20, sizeof(M642_PLAYER), fn_1_51D4);
        lbl_1_bss_1C[i]->playerNo = i;
    }
    lbl_1_bss_C = fn_1_A0(10, sizeof(M642_EFFMAN), fn_1_7558);
    lbl_1_bss_8 = fn_1_A0(10, 8, fn_1_4E5C);
    work->seNo = -1;
    work->seMode = 0;
    work->seTime = 0;
    fn_1_140(obj, fn_1_33D4);
}

void fn_1_33D4(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;
    HuVecF pos2d;
    HuVecF pos3d;

    if (MgSeqModeGet() == 2) {
        work->seTime++;
        switch (lbl_1_bss_2C->seMode) {
            case 0:
                lbl_1_bss_2C->seNo = fn_1_9120(0x79E);
                work->seMode = 1;
                break;
            case 1:
                if (work->seTime >= 210) {
                    HuAudFXFadeOut(work->seNo, 500);
                    work->seMode = 2;
                    lbl_1_bss_2C->seNo = -1;
                }
                break;
        }
    }
    switch (lbl_1_bss_2C->subMode) {
        case 0:
            if (MgSeqModeGet() == 2) {
                Hu3DMotionTimingHookSet(lbl_1_bss_2C->obj[3]->mdlId[0], fn_1_1F98);
                Hu3DMotionShiftSet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_bss_2C->obj[3]->mtnId[1], 0.0f, 0.0f, 0);
                Hu3DMotionShiftSet(lbl_1_bss_2C->obj[1]->mdlId[0], lbl_1_bss_2C->obj[1]->mtnId[1], 0.0f, 0.0f, 0);
                for (i = 0; i < 4; i++) {
                    fn_1_2AEC(lbl_1_bss_1C[i], 1);
                }
                lbl_1_bss_2C->subMode++;
            }
            break;
        case 1:
            if (Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
                fn_1_105C();
                lbl_1_bss_2C->subMode++;
            }
            break;
        case 2:
            if (MgSeqModeGet() == 5) {
                pos2d.x = 20.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 1, &pos3d);
                lbl_1_bss_18->edge[0] = pos3d.x;
                pos2d.x = 540.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 1, &pos3d);
                lbl_1_bss_18->edge[1] = pos3d.x;
                pos2d.x = 40.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 2, &pos3d);
                lbl_1_bss_18->edge[2] = pos3d.x;
                pos2d.x = 560.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 2, &pos3d);
                lbl_1_bss_18->edge[3] = pos3d.x;
                work->time = 0;
                fn_1_140(obj, fn_1_37B4);
                return;
            }
            break;
    }
}

void fn_1_37B4(OMOBJ *obj)
{
    M642_SEQWORK *work = obj->data;
    s32 i;

    if (work->time == 0) {
        Hu3DMotionShiftSet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_bss_2C->obj[3]->mtnId[3], 0.0f, 0.0f, 0);
        Hu3DMotionShiftSet(lbl_1_bss_2C->obj[1]->mdlId[0], lbl_1_bss_2C->obj[1]->mtnId[3], 0.0f, 0.0f, 0);
        Hu3DMotionShiftSet(lbl_1_bss_2C->obj[2]->mdlId[0], lbl_1_bss_2C->obj[2]->mtnId[1], 0.0f, 0.0f, 0);
        for (i = 0; i < 4; i++) {
            fn_1_2AEC(lbl_1_bss_1C[i], 1);
        }
    }
    work->time++;
    if (Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_1C[i]->mode != 0) {
                return;
            }
        }
        for (i = 0; i < 4; i++) {
            if (fn_1_C14(lbl_1_bss_1C[i])) {
                fn_1_2AEC(lbl_1_bss_1C[i], 2);
            } else {
                fn_1_2AEC(lbl_1_bss_1C[i], 0);
            }
        }
        work->time = 0;
        fn_1_140(obj, fn_1_3A0C);
    }
}

void fn_1_3A0C(OMOBJ *obj)
{
    M642_SEQWORK *work = obj->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        fn_1_2AFC(lbl_1_bss_1C[i]);
    }
    work->time = 0;
    fn_1_140(obj, fn_1_3AC4);
}

void fn_1_3AC4(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    if (work->round < 3) {
        Hu3DMotionSet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_bss_2C->obj[3]->mtnId[work->round + 4]);
        Hu3DMotionSet(lbl_1_bss_2C->obj[1]->mdlId[0], lbl_1_bss_2C->obj[1]->mtnId[work->round + 4]);
        Hu3DMotionSet(lbl_1_bss_2C->obj[2]->mdlId[0], lbl_1_bss_2C->obj[2]->mtnId[work->round + 2]);
    } else {
        Hu3DMotionSet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_bss_2C->obj[3]->mtnId[7]);
    }
    Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[3]->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[1]->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[2]->mdlId[0], 0.0f);
    for (i = 0; i < 4; i++) {
        fn_1_2AFC(lbl_1_bss_1C[i]);
    }
    work->time = 0;
    fn_1_140(obj, fn_1_3CF8);
}

void fn_1_3CF8(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    Hu3DMotionTimeSet(lbl_1_bss_2C->obj[3]->mdlId[0], 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[3]->mdlId[0], 1.0f);
    if (work->round < 3) {
        Hu3DMotionTimeSet(lbl_1_bss_2C->obj[1]->mdlId[0], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[1]->mdlId[0], 1.0f);
        Hu3DMotionTimeSet(lbl_1_bss_2C->obj[2]->mdlId[0], 0.0f);
        Hu3DMotionSpeedSet(lbl_1_bss_2C->obj[2]->mdlId[0], 1.0f);
    }
    lbl_1_bss_2C->lastI = -1;
    lbl_1_bss_2C->lastJ = -1;
    for (i = 0; i < 4; i++) {
        fn_1_2AEC(lbl_1_bss_1C[i], 5);
    }
    work->time = 0;
    fn_1_140(obj, fn_1_3ED8);
}

void fn_1_3ED8(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    work->time = 0;
    work->round++;
    fn_1_D2C();
    if (work->round < 4) {
        for (i = 0; i < 4; i++) {
            if (fn_1_C14(lbl_1_bss_1C[i])) {
                fn_1_2AEC(lbl_1_bss_1C[i], 2);
            } else {
                fn_1_2AEC(lbl_1_bss_1C[i], 0);
            }
        }
        fn_1_140(obj, fn_1_3A0C);
    } else {
        for (i = 0; i < 4; i++) {
            fn_1_2AEC(lbl_1_bss_1C[i], 6);
        }
        work->time = 0;
        fn_1_140(obj, fn_1_403C);
    }
}

void fn_1_403C(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    lbl_1_bss_2C->mode = 1;
    work->time = 0;
    fn_1_140(obj, fn_1_40DC);
}

void fn_1_40DC(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;

    work->time++;
    if (MgSeqModeGet() == 7) {
        fn_1_108C();
        for (i = 0; i < 4; i++) {
            fn_1_2AEC(lbl_1_bss_1C[i], 7);
        }
        work->time = 0;
        fn_1_140(obj, fn_1_4180);
        return;
    }
}

void fn_1_4180(OMOBJ *obj)
{
    M642_MAIN *work = obj->data;
    s32 i;
    s32 coin;
    s32 side;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1C[i]->mode == 10 && lbl_1_bss_2C->seNo == -1) {
            lbl_1_bss_2C->seNo = HuAudJinglePlay(0x43);
        }
        if (lbl_1_bss_1C[i]->mode != 0) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        side = lbl_1_bss_1C[i]->side;
        coin = fn_1_A60(side);
        fn_1_7878(lbl_1_bss_1C[i]->playerNo, coin);
    }
    lbl_1_bss_2C->mode = 2;
    fn_1_140(obj, NULL);
}

void fn_1_42D0(OMOBJ *obj)
{
    M642_CAMERA *work = obj->data;
    s16 camBit;

    camBit = 3;
    Hu3DCameraCreate(camBit);
    Hu3DCameraPerspectiveSet(camBit, 45.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(camBit, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    work->target.x = lbl_1_data_32C.x;
    work->target.y = lbl_1_data_32C.y;
    work->target.z = lbl_1_data_32C.z;
    work->pos.x = work->target.x + lbl_1_data_344.x;
    work->pos.y = work->target.y + lbl_1_data_344.y;
    work->pos.z = work->target.z + lbl_1_data_344.z;
    Hu3DCameraPosSetV(1, &work->pos, &lbl_1_data_368, &work->target);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    work->time = 0;
    fn_1_140(obj, fn_1_4BBC);
}

/* @@PART2@@ */

/* @@END@@ */
