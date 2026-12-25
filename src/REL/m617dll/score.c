#define _MATH_H
#include "REL/m617dll/m617_part2.h"

void fn_1_187C8(void)
{
    ANIMDATA *anim[3];
    HuVec2f posTbl[2] = { { 120.0f, 58.0f }, { 455.0f, 58.0f } };
    s16 i;
    s16 j;
    M617_PLAYER *player;
    M617_SCORESPR *spr;
    M617_SCOREGRP *grp;

    anim[1] = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgconst, 0x1F), HU_MEMNUM_OVL, HEAP_MODEL));
    anim[2] = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_mgconst, 0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        spr = &lbl_1_bss_0[i + 20];
        spr->pos = posTbl[i];
        spr->unk14 = 216;
        spr->unk16 = 48;
        spr->unk18 = 0.0f;
        spr->color.r = spr->color.g = spr->color.b = spr->color.a = 64;
        spr->tpLvl = 0.0f;
        spr->unk00 = MgScoreBoxCreateChar(spr->unk14, spr->unk16, player->charNo);
        MgScoreBoxPosSet(spr->unk00, spr->pos.x, spr->pos.y);
        MgScoreBoxColorSet(spr->unk00, spr->color.r, spr->color.g, spr->color.b);
        MgScoreBoxTPLvlSet(spr->unk00, spr->tpLvl);
        MgScoreBoxDispSet(spr->unk00, TRUE);
        grp = &lbl_1_bss_370[i];
        grp->pos = posTbl[i];
        grp->scale.y = grp->scale.x = 0.0f;
        grp->grpId = HuSprGrpCreate(10);
        HuSprGrpPosSet(grp->grpId, grp->pos.x, grp->pos.y);
        HuSprGrpScaleSet(grp->grpId, grp->scale.x, grp->scale.y);
        for (j = 0; j < 5; j++) {
            spr = &lbl_1_bss_0[j + (i * 10)];
            spr->unk02 = grp->grpId;
            spr->unk04 = j + 0;
            spr->pos.x = 16.0f + (32.0f * (-2.0f + j));
            spr->pos.y = 0.0f;
            spr->unk24 = 1;
            spr->unk00 = HuSprCreate(anim[1], spr->unk24, 0);
            HuSprGrpMemberSet(spr->unk02, spr->unk04, spr->unk00);
            HuSprPosSet(spr->unk02, spr->unk04, spr->pos.x, spr->pos.y);
            HuSprAttrSet(spr->unk02, spr->unk04, HUSPR_ATTR_DISPOFF);
        }
        for (j = 0; j < 5; j++) {
            spr = &lbl_1_bss_0[5 + (i * 10) + j];
            spr->unk02 = grp->grpId;
            spr->unk04 = j + 5;
            spr->pos.x = 16.0f + (32.0f * (-2.0f + j));
            spr->pos.y = 0.0f;
            spr->unk24 = 2;
            spr->unk00 = HuSprCreate(anim[2], spr->unk24, 0);
            HuSprGrpMemberSet(spr->unk02, spr->unk04, spr->unk00);
            HuSprPosSet(spr->unk02, spr->unk04, spr->pos.x, spr->pos.y);
            HuSprAttrReset(spr->unk02, spr->unk04, HUSPR_ATTR_ADDCOL | HUSPR_ATTR_INVCOL);
        }
    }
}

void fn_1_18BD4(void)
{
    s16 i;
    M617_PLAYER *player;
    M617_SCORESPR *spr;
    s16 j;

    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_AB0[i];
        for (j = 0; j < player->unkC8; j++) {
            if (player->unkC8 < 6) {
                spr = &lbl_1_bss_0[j + (i * 10)];
                HuSprAttrReset(spr->unk02, spr->unk04, HUSPR_ATTR_DISPOFF);
            }
        }
        for (j = 4; j >= player->unkC8; j--) {
            spr = &lbl_1_bss_0[j + (i * 10)];
            HuSprAttrSet(spr->unk02, spr->unk04, HUSPR_ATTR_DISPOFF);
        }
    }
}
