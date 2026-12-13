/* @@HEAD@@ */
#include "REL/m642dll/m642.h"

#pragma dont_inline on

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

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
M642_KEY lbl_1_data_374[4] = {
    { 0, { 0.3f, 0.3f, 0.3f } },
    { 10, { 1.0f, 1.0f, 1.0f } },
    { 30, { 0.0f, 0.0f, 0.0f } },
    { -1, { 0.0f, 0.0f, 0.0f } },
};
M642_KEYTRACK lbl_1_data_3B4 = { 0, 3, 30, lbl_1_data_374 };
M642_KEYTRACK *lbl_1_data_3C0[3] = { NULL, NULL, &lbl_1_data_3B4 };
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
        work->rotYEnd = hsfObj->mesh.base.rot.y;
        MgActorRotYSet(work->player->actor, work->rotYEnd);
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
            len = sqrtf(dist.z * dist.z + (dist.x * dist.x + dist.y * dist.y));
            range = itemRadius + radius;
            if (fabs(len) < range) {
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
    fn_1_8870(eff->tracks, eff->time, 2, &scale.x);
    Hu3DModelScaleSet(mdlId, scale.x, scale.y, scale.z);
    if (fn_1_8814(eff->tracks, eff->time)) {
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
                    dist = fabs(pos.x - from->x);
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
                list[num].dist = sqrtf(d.x * d.x + d.y * d.y);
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
                lbl_1_bss_18->range[0][0] = pos3d.x;
                pos2d.x = 540.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 1, &pos3d);
                lbl_1_bss_18->range[0][1] = pos3d.x;
                pos2d.x = 40.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 2, &pos3d);
                lbl_1_bss_18->range[1][0] = pos3d.x;
                pos2d.x = 560.0f;
                pos2d.y = 0.0f;
                pos2d.z = 1000.0f;
                Hu3D2Dto3D(&pos2d, 2, &pos3d);
                lbl_1_bss_18->range[1][1] = pos3d.x;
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
    work->view[0].target.x = lbl_1_data_32C.x;
    work->view[0].target.y = lbl_1_data_32C.y;
    work->view[0].target.z = lbl_1_data_32C.z;
    work->view[0].pos.x = work->view[0].target.x + lbl_1_data_344.x;
    work->view[0].pos.y = work->view[0].target.y + lbl_1_data_344.y;
    work->view[0].pos.z = work->view[0].target.z + lbl_1_data_344.z;
    Hu3DCameraPosSetV(1, &work->view[0].pos, &lbl_1_data_368, &work->view[0].target);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    work->time = 0;
    fn_1_140(obj, fn_1_4BBC);
}

/* @@PART2@@ */
float lbl_1_data_488[2] = { 2700.0f, 1500.0f };
float lbl_1_data_490[2] = { 2750.0f, 1450.0f };
float lbl_1_data_498[2] = { 1.0f, -1.0f };

void fn_1_4460(OMOBJ *obj)
{
    M642_CAMERA *work = obj->data;

    work->time++;
    if (work->time > 30) {
        work->time = 0;
        work->mode = 2;
    }
}

void fn_1_44A0(OMOBJ *obj)
{
    M642_CAMERA *work;
    float t;
    float scissorX;
    float vpW;
    float vpX;
    float vpX2;
    HuVecF ofs;

    work = obj->data;
    t = work->time / 60.0f;
    scissorX = 640.0f + -320.0f * t;
    vpW = 640.0f * t;
    vpX = (640.0f + -304.0f * t) / 2.0f - 320.0f;
    vpX2 = 640.0f - 3.0f * vpW / 4.0f - 8.0f * t;
    fn_1_89F8(&lbl_1_data_344, &lbl_1_data_350, t, &ofs);
    work->view[0].target.x = lbl_1_data_32C.x;
    work->view[0].target.y = lbl_1_data_32C.y;
    work->view[0].target.z = lbl_1_data_32C.z;
    work->view[0].pos.x = work->view[0].target.x + ofs.x;
    work->view[0].pos.y = work->view[0].target.y + ofs.y;
    work->view[0].pos.z = work->view[0].target.z + ofs.z;
    Hu3DCameraPosSetV(1, &work->view[0].pos, &lbl_1_data_368, &work->view[0].target);
    work->view[1] = work->view[0];
    Hu3DCameraPosSetV(2, &work->view[1].pos, &lbl_1_data_368, &work->view[1].target);
    Hu3DCameraViewportSet(1, vpX, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    if (scissorX > 2.0f) {
        Hu3DCameraScissorSet(1, 0, 0, (u32)scissorX - 2, 480);
    } else {
        Hu3DCameraScissorSet(1, 0, 0, 0, 480);
    }
    if (work->time >= 1) {
        Hu3DCameraViewportSet(2, vpX2, 0.0f, vpW, 480.0f, 0.0f, 1.0f);
        if (scissorX > 2.0f) {
            Hu3DCameraScissorSet(2, (u32)scissorX + 2, 0, 638 - (u32)scissorX, 480);
        } else {
            Hu3DCameraScissorSet(2, 0, 0, 0, 480);
        }
    }
    work->time++;
    if (work->time > 60) {
        work->time = 0;
        work->mode = 3;
    }
}

void fn_1_486C(OMOBJ *obj)
{
    M642_CAMERA *work;
    HuVecF up;

    if (MgSeqModeGet() == 5) {
        work = obj->data;
        Hu3DCameraPosGet(1, &work->view[0].pos, &up, &work->view[0].target);
        Hu3DCameraPosGet(2, &work->view[1].pos, &up, &work->view[1].target);
        work->time = 0;
        work->mode = 4;
    }
}

void fn_1_48E4(OMOBJ *obj)
{
    M642_CAMERA *work;
    s32 i;
    s32 camBit;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    HuVecF playerPos;

    work = obj->data;
    for (i = 0; i < 2; i++) {
        camBit = (i == 0) ? 1 : 2;
        Hu3DCameraPosGet(camBit, &pos, &up, &target);
        if (work->view[i].focus) {
            MgActorPosGet(work->view[i].focus->player->actor, &playerPos);
            if (playerPos.y < 4900.0f) {
                target.y = playerPos.y;
            } else {
                target.y = 4900.0f;
            }
            pos.y = target.y + lbl_1_data_344.y;
            Hu3DCameraPosSetV(camBit, &pos, &up, &target);
        } else {
            target.y = 700.0f;
            pos.y = target.y + lbl_1_data_344.y;
            Hu3DCameraPosSetV(camBit, &pos, &up, &target);
        }
    }
}

void fn_1_4A28(OMOBJ *obj)
{
    M642_CAMERA *work;
    float t;
    HuVecF target;
    HuVecF ofs;

    work = obj->data;
    work->time++;
    t = work->time / 60.0f;
    if (t <= 1.0f) {
        fn_1_89F8(&lbl_1_data_32C, &lbl_1_data_338, t, &target);
        fn_1_89F8(&lbl_1_data_350, &lbl_1_data_35C, t, &ofs);
        work->view[0].target.x = target.x;
        work->view[0].target.y = target.y;
        work->view[0].target.z = target.z;
        work->view[0].pos.x = work->view[0].target.x + ofs.x;
        work->view[0].pos.y = work->view[0].target.y + ofs.y;
        work->view[0].pos.z = work->view[0].target.z + ofs.z;
        Hu3DCameraPosSetV(1, &work->view[0].pos, &lbl_1_data_368, &work->view[0].target);
        work->view[1] = work->view[0];
        Hu3DCameraPosSetV(2, &work->view[1].pos, &lbl_1_data_368, &work->view[1].target);
    } else {
        work->mode = 6;
    }
}

void fn_1_4BBC(OMOBJ *obj)
{
    M642_CAMERA *work = obj->data;

    switch (work->mode) {
        case 1:
            fn_1_4460(obj);
            break;
        case 2:
            fn_1_44A0(obj);
            break;
        case 3:
            fn_1_486C(obj);
            break;
        case 4:
            fn_1_48E4(obj);
            break;
        case 5:
            fn_1_4A28(obj);
            break;
        case 6:
            break;
    }
}

void fn_1_4C60(OMOBJ *obj)
{
    s32 x;
    s32 y;
    s32 z;
    u8 r;
    u8 g;
    u8 b;
    HU3D_LIGHTID lightId;

    if (fn_1_7890() == 0) {
        x = 0x94;
        y = 0xE0;
        z = 0x410;
        r = 0xE5;
        g = 0xF2;
        b = 0xFF;
    } else {
        x = 0x94;
        y = 0xE0;
        z = 0x410;
        r = 0x72;
        g = 0x66;
        b = 0xB2;
    }
    lightId = Hu3DGLightCreate((u8)x, (u8)y, (u8)z, -1.0f, -1.0f, -1.0f, r, g, b);
    Hu3DGLightInfinitytSet(lightId);
    {
        HuVecF pos = { -100.0f, 8000.0f, 0.0f };
        HuVecF up = { 0.0f, 1.0f, 0.0f };
        HuVecF target = { 0.0f, 0.0f, 0.0f };

        Hu3DShadowMultiCreate(15.0f, 10.0f, 10000.0f, 3);
        Hu3DShadowMultiColSet(16, 16, 16, 3);
        Hu3DShadowMultiPosSet(&pos, &up, &target, 3);
        Hu3DShadowMultiTPLvlSet(0.3f, 3);
    }
    fn_1_140(obj, fn_1_4E58);
}

void fn_1_4E58(OMOBJ *obj)
{
}

void fn_1_4E5C(OMOBJ *obj)
{
    fn_1_6E4(&lbl_1_data_30[0]);
    fn_1_6E4(&lbl_1_data_30[1]);
    fn_1_914(0, 1);
    fn_1_914(1, 1);
    fn_1_140(obj, fn_1_4EC0);
}

void fn_1_4EC0(OMOBJ *obj)
{
}

void fn_1_4EC4(OMOBJ *obj)
{
    M642_STAGE *work;
    s32 no;
    COL_ATTRPARAM param;

    work = obj->data;
    work->pool[0] = fn_1_8618(work->buf[0], 0xE10, 0x30);
    work->pool[1] = fn_1_8618(work->buf[1], 0xE10, 0x30);
    work->timingMot = -1;
    Hu3DModelLayerSet(lbl_1_bss_2C->obj[4]->mdlId[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_2C->obj[5]->mdlId[0], 1);
    MgActorColMapInit(&lbl_1_bss_2C->obj[0]->mdlId[1], 0, 40);
    Hu3DModelAttrSet(lbl_1_bss_2C->obj[6]->mdlId[0], 1);
    Hu3DModelAttrSet(lbl_1_bss_2C->obj[7]->mdlId[0], 1);
    no = frand() % 5;
    fn_1_11E4(0, no);
    fn_1_11E4(1, no);
    Hu3DModelCameraSet(lbl_1_bss_2C->obj[0]->mdlId[2], 1);
    Hu3DModelCameraSet(lbl_1_bss_2C->obj[0]->mdlId[3], 2);
    MgActorColAttrParamGet(&param, 1);
    param.yDeviate = 0.0f;
    MgActorColAttrParamSet(&param, 1);
    fn_1_140(obj, fn_1_5080);
}

void fn_1_5080(OMOBJ *obj)
{
    s32 i;
    s32 j;
    M642_PLAYER *player;
    float dist;
    HuVecF pos;
    HuVecF effPos;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_1C[i];
        MgActorPosGet(player->player->actor, &pos);
        for (j = 0; j < 2; j++) {
            dist = fn_1_2A38(&player->pos, &pos, lbl_1_data_490[j]);
            if (0.0f != dist) {
                effPos = pos;
                effPos.y = lbl_1_data_488[j];
                fn_1_2B28(player->side, 2.0f, &effPos, lbl_1_data_498[j]);
                break;
            }
        }
    }
    fn_1_E48(0, fn_1_CAC(0));
    fn_1_E48(1, fn_1_CAC(1));
}

void fn_1_51D4(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    s32 camBit;
    MGACTOR_PARAM param = { 0 };
    HuVecF pos;

    work->time = 0;
    work->charNo = GwPlayerConf[work->playerNo].charNo;
    work->side = fn_1_594(work);
    work->dif = GwPlayerConf[work->playerNo].comDif;
    work->mode = 0;
    work->unk14 = 0;
    camBit = (work->side == 0) ? 1 : 2;
    param.height = 150.0f;
    param.radius = 40.0f;
    param.param = work->playerNo;
    param.type = 0;
    param.attr = 14;
    param.correctHookParam = 0;
    param.narrowHook = NULL;
    param.correctHook = NULL;
    work->player = MgPlayerCreate(work->playerNo, &param, 2, camBit, 1, lbl_1_data_D8);
    work->comF = GwPlayerConf[work->playerNo].type;
    work->dif = GwPlayerConf[work->playerNo].comDif;
    work->comTime = 0;
    MgPlayerComStkOn(work->player);
    MgPlayerModeFuncSet(work->player, lbl_1_data_3CC);
    MgActorColMaskSet(work->player->actor, (work->side == 0) ? 1 : 2);
    Hu3DModelCameraSet(work->player->actor->mdlId, camBit);
    Hu3DModelShadowSet(work->player->actor->mdlId);
    CharMotionVoiceOnSet(work->player->charNo, 3, FALSE);
    CharMotionVoiceOnSet(work->player->charNo, 4, FALSE);
    CharMotionVoiceOnSet(work->player->charNo, 0x75, FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x03), FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x04), FALSE);
    CharMotionUpdateSet(work->player->charNo, DATANUM(DATA_mariomot, 0x75), FALSE);
    CharEffectLayerSet(1);
    fn_1_A90(work);
    pos = work->pos;
    pos.x += lbl_1_data_30C.x;
    pos.y += lbl_1_data_30C.y;
    pos.z += lbl_1_data_30C.z;
    Hu3DLLightCreateV(work->player->actor->mdlId, &pos, &lbl_1_data_318, &lbl_1_data_324[fn_1_7890()]);
    if (work->comF != 0) {
        work->comTbl = &lbl_1_data_F4[work->dif];
    }
    work->seNo = -1;
    work->time = 0;
    fn_1_140(obj, fn_1_68F0);
}

void fn_1_5564(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    MGACTOR *actor;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    actor = work->player->actor;
    if (!Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &pos);
        if (fn_1_C14(work)) {
            if (pos.y < 700.0f) {
                work->flags |= 1;
            } else if (!lbl_1_bss_14->view[work->side].focus && (work->flags & 1) && pos.y >= 700.0f
                && work->vel.y > 0.0f) {
                lbl_1_bss_14->view[work->side].focus = work;
            }
        }
        MgActorPosSet(actor, &pos);
        work->vel.y = pos.y - work->pos.y;
    } else {
        pos = work->pos;
        pos.y += work->vel.y;
        MgActorPosSet(actor, &pos);
        work->comTime = 0;
        work->comWait = 0;
        work->time = 0;
        work->modeNext = 0;
        work->mode = 0;
        work->flags &= ~4;
    }
}

void fn_1_577C(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 camBit;
    s32 seNo;
    float min;
    float max;
    HuVecF pos;
    HuVecF dir;
    HuVecF effPos;

    work = obj->data;
    pos = work->pos;
    if (pos.y < 2600.0f) {
        pos.y += work->vel.y;
    }
    work->vel.y += 0.5f;
    if (work->vel.y > 56.0f) {
        work->vel.y = 56.0f;
    }
    if (work->time == 0 && work->seNo == -1) {
        camBit = work->player->camBit;
        seNo = (camBit == 1) ? 0x79A : 0x79B;
        min = 0.0f;
        max = 640.0f;
        work->seNo = fn_1_8F9C(&pos, camBit, min, max, seNo);
    }
    if (pos.y >= 1500.0f && pos.y <= 2300.0f && work->time % 2 == 0) {
        dir = work->vel;
        VECNormalize(&dir, &dir);
        effPos.x = pos.x + 2.0f * (100.0f * dir.x);
        effPos.y = pos.y + 2.0f * (100.0f * dir.y);
        effPos.z = pos.z + 2.0f * (100.0f * dir.z);
        fn_1_30EC(work->side, &effPos);
    }
    work->time++;
    MgActorPosSet(work->player->actor, &pos);
    if (pos.y < 2600.0f) {
        return;
    }
    if (work->seNo != -1) {
        HuAudFXStop(work->seNo);
        work->seNo = -1;
    }
    work->time = 0;
    work->modeNext = 3;
    work->mode = 0;
    work->comMode = 0;
    work->stick.x = 0.0f;
    work->stick.z = 1.0f;
    work->flags &= ~4;
    work->flags &= ~0x1000;
}

void fn_1_5A84(OMOBJ *obj)
{
    M642_PLAYER *work;
    MGPLAYER *player;
    float dir;
    float height;
    float mag;
    HuVecF pos;

    work = obj->data;
    player = work->player;
    MgActorPosGet(work->player->actor, &pos);
    if (work->time == 0) {
        height = 5400.0f - pos.y;
        work->gravity = (work->vel.y * work->vel.y) / height / 2.0f;
        work->vel.x = 0.0f;
        work->vel.z = 0.0f;
        work->comStick.x = 0.0f;
        work->comStick.z = 0.0f;
    }
    work->stick.x = 0.0f;
    work->stick.z = 0.0f;
    if (work->comF != 0) {
        fn_1_74B4(obj);
    } else {
        work->stick.x = HuPadStkX[player->padNo];
        work->stick.y = 0.0f;
        work->stick.z = -HuPadStkY[player->padNo];
    }
    mag = sqrtf(work->stick.x * work->stick.x + work->stick.z * work->stick.z);
    if (0.0f != mag) {
        work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
    }
    MgActorRotYSet(work->player->actor, work->rotY);
    dir = 0.0f;
    if (work->stick.x > 0.0f) {
        dir = 1.0f;
    } else if (work->stick.x < 0.0f) {
        dir = -1.0f;
    }
    work->vel.x += 0.3f * dir;
    if (work->vel.x * dir > 0.0f && fabs(work->vel.x) > 7.0) {
        work->vel.x = 7.0f * dir;
    }
    if (work->vel.y > 0.0f && work->vel.y <= work->gravity) {
        work->flags &= ~4;
    }
    pos.x += work->vel.x;
    pos.y += work->vel.y;
    work->vel.y -= work->gravity;
    if (pos.x < lbl_1_bss_18->range[work->side][0]) {
        work->vel.x = 0.0f;
        pos.x = lbl_1_bss_18->range[work->side][0];
    } else if (pos.x > lbl_1_bss_18->range[work->side][1]) {
        work->vel.x = 0.0f;
        pos.x = lbl_1_bss_18->range[work->side][1];
    }
    MgActorPosSet(work->player->actor, &pos);
    work->time++;
    if (pos.y > 2400.0f) {
        return;
    }
    player = work->player;
    player->actor->gravity = 0.0f;
    player->actor->velY = 0.0f;
    MgPlayerComStkOn(player);
    work->jumpNum++;
    work->comMode = 0;
    work->time = 0;
    work->modeNext = 4;
    work->mode = 0;
    work->flags &= ~4;
}

void fn_1_5F5C(OMOBJ *obj)
{
    M642_PLAYER *work;
    float t;
    s32 camBit;
    s32 seNo;
    s16 pan;
    float min;
    float max;
    HuVecF pos;
    HuVecF dir;
    M642_EFFECT *eff;

    work = obj->data;
    if (work->time == 0) {
        work->posStart = work->pos;
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &work->posEnd);
    }
    t = work->time / 60.0f;
    fn_1_89F8(&work->posStart, &work->posEnd, t, &pos);
    camBit = work->player->camBit;
    seNo = (camBit == 1) ? 0x79A : 0x79B;
    min = 0.0f;
    max = 640.0f;
    if (work->time == 0) {
        if (work->seNo == -1) {
            work->seNo = fn_1_8F9C(&pos, camBit, min, max, seNo);
        }
    } else if (work->seNo != -1) {
        pan = fn_1_8E68(&pos, camBit, min, max);
        HuAudFXPanning(work->seNo, pan);
    }
    MgActorPosSet(work->player->actor, &pos);
    work->time++;
    if (pos.y >= 1650.0f && work->time % 5 == 0) {
        VECSubtract(&work->posStart, &work->posEnd, &dir);
        VECNormalize(&dir, &dir);
        pos.x -= 30.0f * dir.x;
        pos.y -= 30.0f * dir.y;
        pos.z -= 30.0f * dir.z;
        eff = fn_1_30EC(work->side, &pos);
    }
    if (t < 1.0f) {
        return;
    }
    if (work->seNo != -1) {
        HuAudFXStop(work->seNo);
        work->seNo = -1;
    }
    MgActorRotYSet(work->player->actor, work->rotYEnd);
    work->time = 0;
    work->modeNext = 5;
    work->mode = 0;
    work->flags &= ~4;
}

void fn_1_6268(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    MGACTOR *actor;
    s32 side;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };

    actor = work->player->actor;
    if (!Hu3DMotionEndCheck(lbl_1_bss_2C->obj[3]->mdlId[0])) {
        Hu3DModelObjPosGet(lbl_1_bss_2C->obj[3]->mdlId[0], lbl_1_data_124[work->slot], &pos);
        side = work->side;
        if (lbl_1_bss_14->view[side].focus == work) {
            if (pos.y <= 700.0f) {
                lbl_1_bss_14->view[side].focus = NULL;
            }
        } else if (pos.y >= 700.0f) {
            lbl_1_bss_14->view[side].focus = work;
        }
        MgActorPosSet(work->player->actor, &pos);
        work->vel.y = pos.y - work->pos.y;
    } else {
        if (work->vel.y > 0.0f) {
            pos = work->pos;
            pos.y += work->vel.y;
            MgActorPosSet(actor, &pos);
        }
        work->time = 0;
        work->mode = 0;
        work->flags &= ~4;
    }
}

void fn_1_645C(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused = { 0.0f, 0.0f, 0.0f };

    if (work->motNo == 0) {
        work->time = 0;
        work->mode = 0;
    }
}

void fn_1_64B0(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused1 = { 0.0f, 0.0f, 0.0f };
    HuVecF pos;
    HuVecF target;
    HuVecF unused2 = { 0.0f, 0.0f, 0.0f };

    pos = work->pos;
    target = pos;
    target.x = 0.0f;
    fn_1_29BC(work, 2, 4.0f, HU3D_MOTATTR_LOOP);
    CharNpcDustVoiceOffSet(work->player->actor->mdlId, work->player->omObj->mtnId[2], 1);
    VECSubtract(&target, &pos, &work->stick);
    fn_1_8A50(&work->stick, &work->stick);
    work->posEnd = target;
    work->time = 0;
    work->mode = 8;
}

void fn_1_65F0(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    float distSq;
    HuVecF pos = { 0.0f, 0.0f, 0.0f };
    HuVecF diff = { 0.0f, 0.0f, 0.0f };

    work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
    MgActorRotYSet(work->player->actor, work->rotY);
    MgActorPosGet(work->player->actor, &pos);
    pos.x += 5.6f * work->stick.x;
    pos.z += 5.6f * work->stick.z;
    MgActorPosSet(work->player->actor, &pos);
    VECSubtract(&work->posEnd, &pos, &diff);
    distSq = diff.z * diff.z + (diff.x * diff.x + diff.y * diff.y);
    if (distSq <= 8100.0f) {
        fn_1_29BC(work, 0, 4.0f, 0);
        work->time = 0;
        work->mode = 9;
    }
}

void fn_1_6788(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;
    HuVecF unused1 = { 0.0f, 0.0f, 0.0f };
    HuVecF unused2 = { 0.0f, 0.0f, 0.0f };

    work->time++;
    if (work->time > 0) {
        work->stick.x = 0.0f;
        work->stick.z = 1.0f;
        work->rotY = fn_1_378(work->rotY, fn_1_320(&work->stick), 0.2f);
        MgActorRotYSet(work->player->actor, work->rotY);
    }
    if (work->time > 40) {
        fn_1_29BC(work, 5, 4.0f, 0);
        work->time = 0;
        work->mode = 10;
    }
}

void fn_1_68A0(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    if (CharMotionEndCheck(work->player->charNo)) {
        work->mode = 0;
    }
}

void fn_1_68F0(OMOBJ *obj)
{
    M642_PLAYER *work;
    MGACTOR *actor;
    M642_SCORE *side;

    work = obj->data;
    actor = work->player->actor;
    if (work->mode != 0) {
        MgActorPosGet(work->player->actor, &work->pos);
    }
    side = &lbl_1_bss_2C->score[work->side];
    if (work->comF != 0 && work->comTbl && *work->comTbl >= 0 && side->value >= *work->comTbl) {
        lbl_1_bss_2C->endF[work->side] = TRUE;
    }
    switch (work->mode) {
        case 1:
            fn_1_5564(obj);
            break;
        case 2:
            fn_1_577C(obj);
            break;
        case 3:
            fn_1_5A84(obj);
            break;
        case 4:
            fn_1_5F5C(obj);
            break;
        case 5:
            fn_1_6268(obj);
            break;
        case 6:
            fn_1_645C(obj);
            break;
        case 7:
            fn_1_64B0(obj);
            break;
        case 8:
            fn_1_65F0(obj);
            break;
        case 9:
            fn_1_6788(obj);
            break;
        case 10:
            fn_1_68A0(obj);
            break;
    }
}

void fn_1_6A74(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 row;
    s32 flag;
    float dx;
    float time;
    float riseTime;
    float moveTime;
    float riseDist;
    HuVecF pos;
    HuVecF from;
    HuVecF target;
    HuVecF diff;

    work = obj->data;
    MgActorPosGet(work->player->actor, &pos);
    work->comStick.x = 0.0f;
    work->comStick.y = 0.0f;
    from.x = pos.x;
    from.y = 5400.0f;
    from.z = 0.0f;
    row = (5400.0f - from.y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return;
    }
    if (lbl_1_bss_2C->endF[work->side] == FALSE) {
        flag = 1;
        if (work->comF != 0 && work->comTbl && *work->comTbl == -1) {
            flag |= 4;
        }
        if (!fn_1_1660(work->side, &from, &target, flag)) {
            return;
        }
        if (work->jumpNum == 0) {
            work->comTarget = target;
        }
    } else if (work->jumpNum == 0) {
        if (!fn_1_1660(work->side, &from, &target, 2)) {
            return;
        }
        if (work->jumpNum == 0) {
            work->comTarget = target;
        }
    } else {
        target = work->comTarget;
    }
    VECSubtract(&target, &pos, &diff);
    dx = fabs(diff.x);
    time = fabs(work->vel.y / work->gravity);
    if (time < 23.333332f) {
        riseTime = time;
        moveTime = 0.0f;
    } else {
        riseTime = 23.333332f;
        riseDist = 7.0f * riseTime / 2.0f;
        moveTime = (dx - riseDist) / 7.0f;
    }
    if (time > riseTime + moveTime) {
        work->comWait = (s16)(s32)((riseTime + moveTime) - riseTime / 2.0f);
        work->flags |= 0x800;
    } else {
        work->comWait = (s16)(s32)(riseTime + moveTime);
        work->flags &= ~0x800;
    }
    work->comTime = time;
    if (diff.x < 0.0f) {
        work->comStick.x = -1.0f;
        work->comStick.z = 0.0f;
    }
    if (diff.x > 0.0f) {
        work->comStick.x = 1.0f;
        work->comStick.z = 0.0f;
    }
    work->flags &= ~0x800;
    work->flags |= 0x800;
    work->comMode = 1;
}

void fn_1_6E64(OMOBJ *obj)
{
    M642_PLAYER *work = obj->data;

    work->stick = work->comStick;
    if (work->comWait > 0.0) {
        work->comWait--;
        return;
    }
    if (work->flags & 0x800) {
        if (work->comStick.x < 0.0f) {
            work->comStick.x = 1.0f;
            work->comStick.z = 0.0f;
        } else if (work->comStick.x > 0.0f) {
            work->comStick.x = -1.0f;
            work->comStick.z = 0.0f;
        }
    }
    work->comMode = 2;
}

void fn_1_6F6C(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    work->stick = work->comStick;
    if (work->flags & 0x800) {
        if (fabs(work->vel.x) < 0.3f) {
            work->comStick.x = 0.0f;
            work->comStick.z = 1.0f;
            work->comMode = 3;
        }
    } else {
        work->comMode = 3;
    }
}

void fn_1_7018(OMOBJ *obj)
{
    M642_PLAYER *work;
    s32 row;
    s32 flag;
    float riseTime;
    float time;
    float moveTime;
    float vy;
    float a;
    float disc;
    float t0;
    float t1;
    float dx;
    float dy;
    float riseDist;
    HuVecF pos;
    HuVecF from;
    HuVecF target;
    HuVecF diff;

    work = obj->data;
    if (work->vel.y > 0.0f) {
        return;
    }
    if (work->comTime > 0) {
        return;
    }
    MgActorPosGet(work->player->actor, &pos);
    work->comStick.x = 0.0f;
    work->comStick.z = 1.0f;
    row = (5400.0f - pos.y) / 200.0f;
    row = abs(row);
    if (row >= 9) {
        return;
    }
    if (lbl_1_bss_2C->endF[work->side] == FALSE) {
        flag = 0;
        if (work->comF != 0 && work->comTbl && *work->comTbl == -1) {
            flag = 4;
        }
        if (!fn_1_1660(work->side, &pos, &target, flag)) {
            return;
        }
    } else if (!(work->flags & 0x1000)) {
        from = pos;
        if (!fn_1_1BC8(work->side, &from, &target)) {
            return;
        }
    } else {
        return;
    }
    VECSubtract(&target, &pos, &diff);
    dx = fabs(diff.x);
    a = work->gravity / 2.0f;
    vy = work->vel.y;
    dy = fabs(diff.y);
    disc = sqrtf(vy * vy - 4.0f * a * dy);
    t0 = a * ((-vy - disc) / 2.0f);
    t1 = a * ((-vy + disc) / 2.0f);
    if (t0 > t1) {
        time = t0;
    } else {
        time = t1;
    }
    if (time < 23.333332f) {
        riseTime = time;
        moveTime = 0.0f;
    } else {
        riseTime = 23.333332f;
        riseDist = 7.0f * riseTime / 2.0f;
        moveTime = (dx - riseDist) / 7.0f;
    }
    if (time >= riseTime + moveTime) {
        work->comWait = (s16)(s32)((riseTime + moveTime) - riseTime / 2.0f);
    } else {
        work->comWait = (s16)(s32)(riseTime + moveTime);
    }
    work->comTime = time;
    if (work->comWait > 10) {
        work->flags |= 0x800;
    } else {
        work->flags &= ~0x800;
    }
    if (fabs(diff.x) >= 40.0) {
        if (diff.x < 0.0f) {
            work->comStick.x = -1.0f;
            work->comStick.z = 0.0f;
        }
        if (diff.x > 0.0f) {
            work->comStick.x = 1.0f;
            work->comStick.z = 0.0f;
        }
    }
    work->comMode = 1;
}

void fn_1_74B4(OMOBJ *obj)
{
    M642_PLAYER *work;

    work = obj->data;
    if (work->comTime != 0) {
        work->comTime--;
    }
    switch (work->comMode) {
        case 0:
            fn_1_6A74(obj);
            break;
        case 1:
            fn_1_6E64(obj);
            break;
        case 2:
            fn_1_6F6C(obj);
            break;
        case 3:
            fn_1_7018(obj);
            break;
    }
}

void fn_1_7558(OMOBJ *obj)
{
    M642_EFFMAN *work = obj->data;
    M642_EFFECT *eff;
    s32 i;
    s32 mdlId;
    M642_EFFECT unused = { 0 };

    work->pool = fn_1_8618(work->buf, 0x1010, sizeof(M642_EFFECT));
    for (i = 0; i < 30; i++) {
        eff = fn_1_86B0(work->pool);
        if (eff == NULL) {
            return;
        }
        mdlId = lbl_1_bss_2C->obj[7]->mdlId[lbl_1_bss_18->effNum + 1];
        eff->type = 0;
        eff->mdlId = mdlId;
        eff->func = fn_1_1564;
        eff->tracks = lbl_1_data_3C0;
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelScaleSet(mdlId, 0.0f, 0.0f, 0.0f);
        lbl_1_bss_18->effNum++;
    }
    fn_1_140(obj, fn_1_7708);
}

void fn_1_7708(OMOBJ *obj)
{
    M642_EFFMAN *work;
    M642_EFFECT *eff;

    work = obj->data;
    for (eff = fn_1_8794(work->pool); eff; eff = fn_1_87D0(work->pool, eff)) {
        if ((eff->flags & 1) && eff->func) {
            eff->func(eff);
            eff->time++;
        }
    }
}

void fn_1_7878(s32 playerNo, s16 coin)
{
    GwPlayer[playerNo].mgCoin = coin;
}

s16 fn_1_7890(void)
{
    return GwMgTime;
}

/* File 2 (0x78A0 on, .rodata from 0x288, .data 0x4D0): the shared minigame library (m667dll's util.c). */

float fn_1_89E8(float a, float b, float t);

void fn_1_78A0(HU3D_MODEL *model, HU3D_PARTICLE *particle, Mtx mtx)
{
    M642_PARPARAM *param;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    float alpha;
    float alphaSpeed;

    param = particle->work;
    if (particle->count == 0) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            data->scale = 0.0f;
        }
    }
    data = particle->data;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            continue;
        }
        if (data->parManId != -1) {
            continue;
        }
        data->vel.x *= param[i].velMul.x;
        data->vel.y *= param[i].velMul.y;
        data->vel.z *= param[i].velMul.z;
        VECAdd(&data->vel, &data->pos, &data->pos);
        data->vel.y += param[i].gravity;
        data->color.r = fn_1_89E8(param[i].colorStart.r, param[i].colorEnd.r, param[i].colorT);
        data->color.g = fn_1_89E8(param[i].colorStart.g, param[i].colorEnd.g, param[i].colorT);
        data->color.b = fn_1_89E8(param[i].colorStart.b, param[i].colorEnd.b, param[i].colorT);
        alpha = data->color.a;
        alphaSpeed = param[i].alphaSpeed;
        alpha = data->color.a + param[i].alphaSpeed;
        if (alpha <= 0.0f) {
            data->scale = 0.0f;
        }
        data->color.a = alpha;
        if (data->scale) {
            if (param[i].attr & 1) {
                data->scale = data->scaleBase * (((data->time + i) & 1) ? 1.0 : 0.5);
            } else {
                data->scale = data->scaleBase;
            }
            data->scaleBase += param[i].scaleSpeed;
            if (data->scaleBase <= 0.01f) {
                data->scale = 0.0f;
            }
        }
        data->time++;
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3D_PARTICLE_DATA));
}

s16 fn_1_7D1C(M642_PARDEF *def, s16 camBit, float x, float y, float z, float scale, M642_PARPARAM *param)
{
    HU3D_MODEL *model;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;
    s16 result;
    s16 mdlId;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = &particle->data[particle->emitCnt];
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (!data->scale) {
            break;
        }
    }
    if (i >= particle->maxCnt) {
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (!data->scale) {
                break;
            }
        }
    }
    if (i != particle->maxCnt) {
        work[i] = *param;
        data->cameraBit = camBit;
        data->pos.x = x;
        data->pos.y = y;
        data->pos.z = z;
        data->vel = param->vel;
        data->color.r = param->colorEnd.r;
        data->color.g = param->colorEnd.g;
        data->color.b = param->colorEnd.b;
        data->color.a = param->colorEnd.a;
        data->scaleBase = scale;
        data->scale = scale;
        data->time = 0;
        data->parManId = -1;
        particle->emitCnt = i;
        result = i;
    } else {
        result = -1;
    }
    Hu3DModelLayerSet(mdlId, 1);
    return result;
}

BOOL fn_1_7F68(M642_PARDEF *def)
{
    s16 result;
    HU3D_MODEL *model;
    s16 mdlId;
    HU3D_PARTICLE *particle;
    M642_PARPARAM *work;
    HU3D_PARTICLE_DATA *data;
    s16 i;

    result = -1;
    mdlId = def->mdlId;
    if (mdlId == -1) {
        return -1;
    }
    model = &Hu3DData[mdlId];
    particle = model->hookData;
    work = particle->work;
    data = particle->data;
    for (i = particle->emitCnt; i < particle->maxCnt; i++, data++) {
        if (data->scale) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8024(OMOBJ *obj, M642_MDLTBL *tbl)
{
    s32 mdlCnt;
    s32 motCnt;
    s32 i;
    M642_MDLDEF *def;
    void *data;
    s32 mdlId;
    s32 motId;
    s32 j;
    ANIMDATA *anim;

    mdlCnt = 0;
    motCnt = 0;
    for (i = 0;; i++) {
        def = &tbl->def[i];
        data = NULL;
        if (def->type == 8) {
            break;
        }
        if (def->dataNum >= 0) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        }
        switch (def->type) {
            case 0:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                if (def->linkNum != 0) {
                    for (j = 0; j < def->linkNum; j++) {
                        obj->mdlId[mdlCnt++] = Hu3DModelLink(mdlId);
                    }
                }
                break;
            case 2:
                mdlId = Hu3DModelCreate(data);
                obj->mdlId[mdlCnt++] = mdlId;
                Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
                break;
            case 3:
                motId = Hu3DMotionCreate(data);
                obj->mtnId[motCnt++] = motId;
                mdlId = Hu3DModelCameraCreate(motId, 1);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 1:
                if (def->parent < 0) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                motId = Hu3DJointMotion(mdlId, data);
                if (Hu3DData[mdlId].motId < 0) {
                    Hu3DMotionSet(mdlId, motId);
                }
                if (def->attr != 0) {
                    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
                }
                obj->mtnId[motCnt++] = motId;
                break;
            case 6:
                anim = HuSprAnimRead(data);
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 7:
                if (!anim) {
                    break;
                }
                mdlId = obj->mdlId[def->parent];
                mdlId = Hu3DParticleCreate(anim, def->linkNum);
                Hu3DParticleBlendModeSet(mdlId, def->attr);
                obj->mdlId[mdlCnt++] = mdlId;
                break;
            case 4:
            case 5:
                break;
        }
    }
}

void fn_1_82D4(M642_PARDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_PARDEF *def;
    void *data;
    ANIMDATA *anim;
    s32 blendMode;
    void *work;
    HU3D_PARTICLE *particle;
    HU3D_PARTICLE_DATA *pdata;
    s32 j;
    s32 maxCnt;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        if (!(def->attr & 1)) {
            data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
            anim = def->anim = HuSprAnimRead(data);
            maxCnt = def->maxCnt;
            blendMode = def->blendMode;
        }
        if (!(def->attr & 2)) {
            work = HuMemDirectMallocNum(HEAP_HEAP, maxCnt * sizeof(M642_PARPARAM), HU_MEMNUM_OVL);
            memset(work, 0, maxCnt * sizeof(M642_PARPARAM));
        }
        def->mdlId = Hu3DParticleCreate(anim, maxCnt);
        Hu3DParticleBlendModeSet(def->mdlId, blendMode);
        Hu3DParticleHookSet(def->mdlId, fn_1_78A0);
        particle = Hu3DData[def->mdlId].hookData;
        particle->emitCnt = 0;
        particle->work = work;
        particle->count = 1;
        pdata = particle->data;
        for (j = 0; j < particle->maxCnt; j++, pdata++) {
            pdata->scale = 0.0f;
        }
    }
}

void fn_1_8440(M642_ANIMDEF *tbl)
{
    s32 unused;
    s32 i;
    M642_ANIMDEF *def;
    void *data;
    ANIMDATA *anim;

    unused = 0;
    for (i = 0;; i++) {
        def = &tbl[i];
        data = NULL;
        if (def->dataNum < 0) {
            break;
        }
        data = HuDataSelHeapReadNum(def->dataNum, HU_MEMNUM_OVL, HEAP_MODEL);
        anim = def->anim = HuSprAnimRead(data);
        def->anim = anim;
    }
}

OMOBJ *fn_1_84D8(M642_MDLTBL *tbl)
{
    s32 unused;
    OMOBJ *obj;
    s32 mdlNum;
    s32 motNum;

    unused = 1;
    mdlNum = tbl->mdlNum + tbl->linkNum;
    motNum = tbl->motNum;
    obj = omAddObjEx(lbl_1_bss_0, 0x7FDA, mdlNum, motNum, -1, NULL);
    fn_1_8024(obj, tbl);
    return obj;
}

M642_PARDEF *fn_1_8568(M642_PARDEF *tbl)
{
    fn_1_82D4(tbl);
    return tbl;
}

M642_ANIMDEF *fn_1_859C(M642_ANIMDEF *tbl)
{
    fn_1_8440(tbl);
    return tbl;
}

void fn_1_85D0(M642_NODE *node)
{
    M642_NODE *n = node;

    if (n->prev) {
        n->prev->next = n->next;
    }
    if (n->next) {
        n->next->prev = n->prev;
    }
}

M642_POOL *fn_1_8618(u8 *buf, s32 size, s32 itemSize)
{
    M642_POOL *pool;
    M642_NODE *node;
    s32 step;

    memset(buf, 0, size);
    pool = (M642_POOL *)buf;
    buf += sizeof(M642_POOL);
    size -= sizeof(M642_POOL);
    while (size > 0) {
        node = (M642_NODE *)buf;
        if (pool->free) {
            pool->free->prev = node;
        }
        node->next = pool->free;
        pool->free = node;
        step = itemSize + sizeof(M642_NODE);
        buf += step;
        size -= step;
    }
    return pool;
}

void *fn_1_86B0(M642_POOL *pool)
{
    M642_NODE *node;
    u8 *data;

    if (!pool->free) {
        return NULL;
    }
    node = pool->free;
    pool->free = pool->free->next;
    if (pool->used) {
        pool->used->prev = node;
    }
    node->prev = NULL;
    node->next = pool->used;
    pool->used = node;
    data = (u8 *)node;
    data += sizeof(M642_NODE);
    return data;
}

void fn_1_8724(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    u8 *p;

    p = data;
    p -= sizeof(M642_NODE);
    node = (M642_NODE *)p;
    fn_1_85D0(node);
    if (pool->free) {
        pool->free->prev = node;
    }
    node->next = pool->free;
    pool->free = node;
}

void *fn_1_8794(M642_POOL *pool)
{
    M642_NODE *node;
    M642_NODE *head;

    head = pool->used;
    node = head;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

void *fn_1_87D0(M642_POOL *pool, void *data)
{
    M642_NODE *node;
    M642_NODE *curr;

    node = data;
    node--;
    curr = node;
    node = curr->next;
    if (node == NULL) {
        return NULL;
    }
    return (u8 *)node + sizeof(M642_NODE);
}

BOOL fn_1_8814(M642_KEYTRACK **list, s32 time)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (list[i] != NULL && time <= list[i]->time) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_1_8870(M642_KEYTRACK **tracks, s32 time, s32 no, float *out)
{
    M642_KEYTRACK *track;
    M642_KEY *key;
    M642_KEY *prev;
    M642_KEY *next;
    s32 i;
    s32 elapsed;
    s32 len;
    float t;
    s32 j;

    track = tracks[no];
    key = track->key;
    prev = NULL;
    next = NULL;
    for (i = 0;; i++) {
        if (key[i].time < 0) {
            next = prev;
            break;
        }
        if (time >= key[i].time) {
            prev = &key[i];
        } else {
            next = &key[i];
            break;
        }
    }
    switch (track->type) {
        case 0:
            elapsed = time - prev->time;
            len = next->time - prev->time;
            if (len == 0) {
                t = 0.0f;
            } else {
                t = (float)elapsed / (float)len;
            }
            for (j = 0; j < track->num; j++) {
                out[j] = fn_1_89E8(prev->value[j], next->value[j], t);
            }
            break;
    }
}

float fn_1_89E8(float a, float b, float t)
{
    return a + t * (b - a);
}

void fn_1_89F8(HuVecF *a, HuVecF *b, float t, HuVecF *out)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
}

s32 fn_1_8A50(HuVecF *in, HuVecF *out)
{
    s32 result;

    if (VECSquareMag(in) < 0.000001) {
        out->x = 0.01f * (frandmod(20) - 10.0f);
        out->z = 0.01f * (frandmod(20) - 10.0f);
        out->y = frandmod(1) ? 0.01f : -0.01f;
        VECNormalize(out, out);
        result = FALSE;
    } else {
        VECNormalize(in, out);
        result = TRUE;
    }
    return result;
}

void fn_1_8BA8(Mtx mtx, s32 camBit)
{
    HuVecF eye;
    HuVecF center;
    HuVecF camUp;
    HuVecF x;
    HuVecF y;
    HuVecF z;
    HuVecF tmp;
    HuVecF dir;
    HuVecF pos;
    HuVecF target;
    HuVecF up;

    Hu3DCameraPosGet(camBit, &pos, &up, &target);
    eye.x = pos.x;
    eye.y = pos.y;
    eye.z = pos.z;
    center.x = target.x;
    center.y = target.y;
    center.z = target.z;
    camUp.x = up.x;
    camUp.y = up.y;
    camUp.z = up.z;
    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    y.x = 0.0f;
    y.y = 1.0f;
    y.z = 0.0f;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 1.0f;
    VECSubtract(&center, &eye, &dir);
    tmp = dir;
    tmp.y = 0.0f;
    if (VECSquareMag(&tmp) < 0.001) {
        tmp = dir;
        dir = camUp;
        VECScale(&tmp, &camUp, -1.0f);
    }
    dir.y = 0.0f;
    fn_1_8A50(&dir, &dir);
    if (VECDotProduct(&y, &camUp) < 0.0f) {
        y.y *= -1.0f;
        z.z *= -1.0f;
    }
    VECCrossProduct(&dir, &y, &x);
    z = dir;
    mtx[0][0] = x.x;
    mtx[0][1] = x.y;
    mtx[0][2] = x.z;
    mtx[0][3] = 0.0f;
    mtx[1][0] = y.x;
    mtx[1][1] = y.y;
    mtx[1][2] = y.z;
    mtx[1][3] = 0.0f;
    mtx[2][0] = z.x;
    mtx[2][1] = z.y;
    mtx[2][2] = z.z;
    mtx[2][3] = 0.0f;
}

s16 fn_1_8E68(HuVecF *pos, s32 camBit, float min, float max)
{
    s32 cam;
    s16 pan;
    s32 ofs;
    float t;
    HuVecF pos2D;
    HuVecF p;

    cam = camBit;
    ofs = (cam == 1) ? 0 : 32;
    p = *pos;
    p.z += 1000.0f;
    Hu3D3Dto2D(&p, cam, &pos2D);
    if (pos2D.x > max) {
        pan = ofs + 64;
    } else if (pos2D.x < min) {
        pan = ofs + 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = ofs + 32 + (int)(32.0f * t);
    }
    return pan;
}

int fn_1_8F9C(HuVecF *pos, s32 camBit, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;

    pan = fn_1_8E68(pos, camBit, min, max);
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9008(HuVecF *pos, float min, float max, s32 seNo)
{
    s16 pan;
    s16 vol;
    s32 camBit;
    float t;
    HuVecF pos2D;
    HuVecF p;

    camBit = 1;
    p = *pos;
    Hu3D3Dto2D(&p, camBit, &pos2D);
    if (pos2D.x > max) {
        pan = 96;
    } else if (pos2D.x < min) {
        pan = 32;
    } else {
        t = (pos2D.x - min) / (max - min);
        pan = (int)(64.0f * t) + 32;
    }
    vol = 127;
    return HuAudFXPlayVolPan(seNo, vol, pan);
}

int fn_1_9120(s32 seNo)
{
    return HuAudFXPlayVolPan(seNo, 127, 64);
}

s32 fn_1_9150(u32 max, s32 num, s32 *tbl)
{
    u32 sum;
    s32 i;
    u32 total;

    sum = 0;
    for (i = 0; i < num; i++) {
        sum += frandmod(max);
    }
    total = 0;
    for (i = 0;; i++) {
        total += tbl[i];
        if (total >= sum) {
            return i;
        }
    }
}

/* File 3 (0x91EC on, .data from 0x4F0): the model, particle and animation tables. */

M642_MDLTBL lbl_1_data_4F0 = {
    1, 0, 1,
    {
        { DATANUM(DATA_m642, 0x2D), 3, 0, 0, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_5F8 = {
    3, 1, 1,
    {
        { DATANUM(DATA_m642, 0x01), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x00), 2, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x02), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x03), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x13), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_700 = {
    3, 1, 1,
    {
        { DATANUM(DATA_m642, 0x0B), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x00), 2, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x0C), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x0D), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x14), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_808 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x05), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x1A), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1B), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1C), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1D), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1E), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1F), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x20), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_910 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x0F), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x1A), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1B), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1C), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1D), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1E), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x1F), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x20), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_A18 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x04), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x15), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x16), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x17), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x18), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x19), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_B20 = {
    1, 0, 5,
    {
        { DATANUM(DATA_m642, 0x0E), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x15), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x16), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x17), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x18), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x19), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_C28 = {
    1, 0, 6,
    {
        { DATANUM(DATA_m642, 0x06), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x21), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x22), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x23), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x24), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x25), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x26), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x27), 1, 0, 0, 0 },
        { DATANUM(DATA_m642, 0x28), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_D30 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x07), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x29), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2A), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_E38 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x11), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x29), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2A), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_F40 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x08), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x2B), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2C), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1048 = {
    1, 0, 2,
    {
        { DATANUM(DATA_m642, 0x10), 0, 0, 0, -1 },
        { DATANUM(DATA_m642, 0x2B), 1, HU3D_MOTATTR_LOOP, 0, 0 },
        { DATANUM(DATA_m642, 0x2C), 1, 0, 0, 0 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1150 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x0A), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1258 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x09), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL lbl_1_data_1360 = {
    41, 0, 0,
    {
        { DATANUM(DATA_m642, 0x12), 0, 0, 40, -1 },
        { 0, 8, 0, -1, -1 },
    }
};
M642_MDLTBL *lbl_1_data_1468[9] = {
    &lbl_1_data_4F0, &lbl_1_data_5F8, &lbl_1_data_808, &lbl_1_data_A18, &lbl_1_data_C28,
    &lbl_1_data_D30, &lbl_1_data_F40, &lbl_1_data_1150, &lbl_1_data_1258,
};
M642_MDLTBL *lbl_1_data_148C[9] = {
    &lbl_1_data_4F0, &lbl_1_data_700, &lbl_1_data_910, &lbl_1_data_B20, &lbl_1_data_C28,
    &lbl_1_data_E38, &lbl_1_data_1048, &lbl_1_data_1150, &lbl_1_data_1360,
};
M642_PARDEF lbl_1_data_14B0[3] = {
    { 0, DATANUM(DATA_m642, 0x2E), 40, 0, 0, NULL, 0 },
    { 1, 0, 0, 0, -1, NULL, 0 },
    { 0, -1, 0, 0, -1, NULL, 0 },
};
M642_PARDEF lbl_1_data_1504[3] = {
    { 0, DATANUM(DATA_m642, 0x2F), 40, 0, 0, NULL, 0 },
    { 1, 0, 0, 0, -1, NULL, 0 },
    { 0, -1, 0, 0, -1, NULL, 0 },
};
M642_PARDEF *lbl_1_data_1558[1] = { lbl_1_data_14B0 };
M642_PARDEF *lbl_1_data_155C[1] = { lbl_1_data_1504 };
M642_ANIMDEF lbl_1_data_1560[3] = {
    { DATANUM(DATA_mgconst, 0x1C), NULL },
    { DATANUM(DATA_mgconst, 0x46), NULL },
    { -1, NULL },
};
s32 lbl_1_data_1578[5][9][9] = {
    {
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 0, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 0 },
    },
    {
        { 1, 0, 1, 0, 0, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 0, 1, 0, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
    {
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 1, 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 1, 0, 1, 0, 1, 0, 1 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 1, 0, 1, 0, 1, 0, 1, 0 },
    },
};

s16 fn_1_92D4(void);

M642_MDLTBL *fn_1_91EC(s32 no)
{
    if (fn_1_92D4() == 0) {
        return lbl_1_data_1468[no];
    } else {
        return lbl_1_data_148C[no];
    }
}

M642_PARDEF *fn_1_9250(s32 no)
{
    if (fn_1_92D4() == 0) {
        return lbl_1_data_1558[no];
    } else {
        return lbl_1_data_155C[no];
    }
}

M642_ANIMDEF *fn_1_92B4(void)
{
    return lbl_1_data_1560;
}

s32 (*fn_1_92C0(s32 no))[9]
{
    return lbl_1_data_1578[no];
}

s16 fn_1_92D4(void)
{
    return GwMgTime;
}

/* @@END@@ */
