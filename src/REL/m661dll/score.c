#define _MATH_H
#include "REL/m661dll/m661.h"

void fn_1_249A8(void)
{
    HuVec2f size = { 96.0f, 48.0f };
    HuVec2f boxPos[2] = { { 60.0f, 58.0f }, { 514.0f, 58.0f } };
    HuVec2f scorePos[2] = { { 67.0f, 59.0f }, { 521.0f, 59.0f } };
    GXColor boxColor = { 64, 64, 64, 64 };
    GXColor scoreColor = { 255, 216, 21, 255 };
    float tpLvl = 0.0f;
    s16 i;
    M661_SCORE *score;
    M661_PLAYER *player;

    for (i = 0; i < 2; i++) {
        score = &lbl_1_bss_0[i];
        player = &lbl_1_bss_1C04[i];
        score->boxId = MgScoreBoxCreateChar(size.x, size.y, player->charNo);
        MgScoreBoxPosSet(score->boxId, boxPos[i].x, boxPos[i].y);
        MgScoreBoxColorSet(score->boxId, boxColor.r, boxColor.g, boxColor.b);
        MgScoreBoxTPLvlSet(score->boxId, tpLvl);
        MgScoreBoxDispSet(score->boxId, TRUE);
        score->score = MgScoreCreate(DATANUM(DATA_mgconst, 0x31), -1, TRUE);
        MgScoreMaxDigitSet(score->score, 2);
        MgScoreDispOff(score->score);
        MgScorePosSet(score->score, scorePos[i].x, scorePos[i].y);
        MgScoreColorSet(score->score, scoreColor.r, scoreColor.g, scoreColor.b);
        MgScoreValueSet(score->score, 0);
    }
}
