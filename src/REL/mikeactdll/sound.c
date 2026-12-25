#include "REL/mikeactdll.h"

s32 fn_1_3024(HuVecF *pos)
{
    HuVecF pos2D;
    s32 pan;

    Hu3D3Dto2D(pos, HU3D_CAM0, &pos2D);
    pan = 32.0f + 64.0f * (pos2D.x / 576.0f);
    return pan;
}

s32 fn_1_30A0(HuVecF *pos, s32 seId)
{
    if (lbl_1_bss_6A >= 4) {
        return -1;
    } else {
        return HuAudFXPlay(seId);
    }
}

s32 fn_1_30E4(s32 seId)
{
    if (lbl_1_bss_6A >= 4) {
        return -1;
    } else {
        return HuAudFXPlay(seId);
    }
}

void fn_1_3128(s32 seNo)
{
    HuAudFXStop(seNo);
}

void fn_1_3150(s16 streamId)
{
    HuAudSStreamChanPlay(streamId, 0);
}

void fn_1_317C(s16 streamId)
{
    HuAudSStreamParamSet(0, 90, 500);
    HuAudSStreamPauseFadeOut(0, 1, 500);
    HuAudSStreamChanPlay(streamId, 2);
}

void fn_1_31C8(void)
{
    HuAudSStreamStop(2);
    HuAudSStreamParamSet(0, 127, 500);
    HuAudSStreamPause(0, 0);
}
