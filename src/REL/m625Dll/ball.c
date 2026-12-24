#include "REL/m625Dll/m625.h"

/* CodeWarrior emits .bss in reverse definition order. */
s16 lbl_1_bss_7C4;

M625BALL lbl_1_bss_4B8[13];

void fn_1_11040(void)
{
    s16 i;

    if (GWMgTimeGet() == 0) {
        lbl_1_bss_7C4 = Hu3DModelCreateData(M625_FILE(9));
    } else {
        lbl_1_bss_7C4 = Hu3DModelCreateData(M625_FILE(11));
    }
    Hu3DModelAttrSet(lbl_1_bss_7C4, HU3D_ATTR_DISPOFF);
    Hu3DZClearLayerSet(4);
    for (i = 0; i < 13; i++) {
        lbl_1_bss_4B8[i].mode = -1;
        lbl_1_bss_4B8[i].mdlId = Hu3DModelLink(lbl_1_bss_7C4);
        if (GWMgTimeGet() == 0) {
            lbl_1_bss_4B8[i].effMdlId = Hu3DModelCreateData(M625_FILE(10));
        } else {
            lbl_1_bss_4B8[i].effMdlId = Hu3DModelCreateData(M625_FILE(10));
        }
        lbl_1_bss_4B8[i].pos.x = lbl_1_bss_4B8[i].pos.y = lbl_1_bss_4B8[i].pos.z = 0.0f;
        lbl_1_bss_4B8[i].vel.x = lbl_1_bss_4B8[i].vel.y = lbl_1_bss_4B8[i].vel.z = 0.0f;
        lbl_1_bss_4B8[i].speed = 0.0f;
        lbl_1_bss_4B8[i].hitOfs.x = lbl_1_bss_4B8[i].hitOfs.z = 0.0f;
        lbl_1_bss_4B8[i].hitOfs.y = 25.0f;
        lbl_1_bss_4B8[i].radius = 25.0f;
        lbl_1_bss_4B8[i].waterF = FALSE;
        lbl_1_bss_4B8[i].bubbleTime = 0;
        lbl_1_bss_4B8[i].effTime = 0;
        Hu3DModelPosSet(lbl_1_bss_4B8[i].mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_4B8[i].mdlId, 4);
        Hu3DModelPosSet(lbl_1_bss_4B8[i].effMdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(lbl_1_bss_4B8[i].effMdlId, 4);
    }
}

void fn_1_11470(HuVecF pos)
{
    s16 i;

    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_4B8[i].mode == -1) {
            lbl_1_bss_4B8[i].mode = 0;
            lbl_1_bss_4B8[i].pos = pos;
            lbl_1_bss_4B8[i].vel.x = lbl_1_bss_4B8[i].vel.y = lbl_1_bss_4B8[i].vel.z = 0.0f;
            lbl_1_bss_4B8[i].speed = 8.0f;
            lbl_1_bss_4B8[i].bubbleTime = 0;
            lbl_1_bss_4B8[i].effTime = 0;
            Hu3DModelPosSetV(lbl_1_bss_4B8[i].mdlId, &lbl_1_bss_4B8[i].pos);
            Hu3DModelAttrReset(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelPosSetV(lbl_1_bss_4B8[i].effMdlId, &lbl_1_bss_4B8[i].pos);
            Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
            lbl_1_bss_4B8[i].waterF = FALSE;
            break;
        }
    }
}

void fn_1_11698(void)
{
    s16 i;

    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_4B8[i].mode == 1) {
            lbl_1_bss_4B8[i].mode = 2;
        }
    }
}

void fn_1_11700(void)
{
    s16 i;
    s16 j;
    s16 num;
    s16 prevWaterF;
    HuVecF pos;
    f32 pan;
    f32 maxTime;

    for (i = 0; i < 13; i++) {
        switch (lbl_1_bss_4B8[i].mode) {
            case 0:
                lbl_1_bss_4B8[i].mode = 1;
            case 1:
                prevWaterF = lbl_1_bss_4B8[i].waterF;
                if (lbl_1_bss_4B8[i].pos.y < 0.0f) {
                    lbl_1_bss_4B8[i].speed = 4.0f;
                    lbl_1_bss_4B8[i].waterF = TRUE;
                }
                lbl_1_bss_4B8[i].vel.y = -lbl_1_bss_4B8[i].speed;
                if (lbl_1_bss_4B8[i].pos.y < -800.0f) {
                    lbl_1_bss_4B8[i].mode = 6;
                }
                if (prevWaterF == FALSE && lbl_1_bss_4B8[i].waterF == TRUE) {
                    fn_1_1BB0(lbl_1_bss_4B8[i].pos);
                    fn_1_EF54();
                    pan = (lbl_1_bss_4B8[i].pos.x - -600.0f) / 1200.0f;
                    pan = 32.0f + (64.0f * pan);
                    HuAudFXPanning(HuAudFXPlay(1797), pan);
                    HuAudFXPanning(HuAudFXPlay(1798), pan);
                }
                if (lbl_1_bss_4B8[i].bubbleTime == 0 && lbl_1_bss_4B8[i].pos.y <= -10.0f) {
                    lbl_1_bss_4B8[i].bubbleTime = 60;
                }
                if (lbl_1_bss_4B8[i].bubbleTime > 0) {
                    num = 0.083333336f * (60 - lbl_1_bss_4B8[i].bubbleTime);
                    num = 5 - num;
                    for (j = 0; j < num; j++) {
                        pos = lbl_1_bss_4B8[i].pos;
                        pos.x += frandmod(50) - 25;
                        pos.y += frandmod(25);
                        fn_1_10E90(pos, 8.0f, 1.0f, -10.0f);
                    }
                    lbl_1_bss_4B8[i].bubbleTime--;
                    if (lbl_1_bss_4B8[i].bubbleTime <= 0) {
                        lbl_1_bss_4B8[i].bubbleTime = -1;
                    }
                }
                break;
            case 2:
                if (Hu3DModelAttrGet(lbl_1_bss_4B8[i].mdlId) & HU3D_ATTR_DISPOFF) {
                    Hu3DModelAttrReset(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrSet(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
                }
                if (lbl_1_bss_4B8[i].pos.y < 0.0f) {
                    lbl_1_bss_4B8[i].speed = 4.0f;
                }
                lbl_1_bss_4B8[i].vel.y = -lbl_1_bss_4B8[i].speed;
                if (lbl_1_bss_4B8[i].pos.y < -800.0f) {
                    lbl_1_bss_4B8[i].mode = 6;
                }
                break;
            case 3:
                lbl_1_bss_4B8[i].effTime++;
                if (lbl_1_bss_4B8[i].effTime < 0) {
                    break;
                }
                Hu3DModelAttrSet(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(lbl_1_bss_4B8[i].effMdlId, HU3D_MOTATTR_PAUSE);
                Hu3DMotionTimeSet(lbl_1_bss_4B8[i].effMdlId, 0.0f);
                Hu3DModelPosSetV(lbl_1_bss_4B8[i].effMdlId, &lbl_1_bss_4B8[i].pos);
                lbl_1_bss_4B8[i].mode = 4;
            case 4:
                if (Hu3DMotionTimeGet(lbl_1_bss_4B8[i].effMdlId) + Hu3DData[lbl_1_bss_4B8[i].effMdlId].motWork.speed >= 5.0f) {
                    lbl_1_bss_4B8[i].mode = 5;
                }
                break;
            case 5:
                prevWaterF = lbl_1_bss_4B8[i].waterF;
                if (Hu3DMotionTimeGet(lbl_1_bss_4B8[i].effMdlId) + Hu3DData[lbl_1_bss_4B8[i].effMdlId].motWork.speed >= 10.0f) {
                    if (Hu3DModelAttrGet(lbl_1_bss_4B8[i].effMdlId) & HU3D_ATTR_DISPOFF) {
                        Hu3DModelAttrReset(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
                    }
                }
                if (lbl_1_bss_4B8[i].pos.y < 0.0f) {
                    lbl_1_bss_4B8[i].speed = 4.0f;
                    lbl_1_bss_4B8[i].waterF = TRUE;
                }
                lbl_1_bss_4B8[i].vel.y = -lbl_1_bss_4B8[i].speed;
                maxTime = Hu3DMotionMaxTimeGet(lbl_1_bss_4B8[i].effMdlId);
                if (Hu3DMotionTimeGet(lbl_1_bss_4B8[i].effMdlId) + Hu3DData[lbl_1_bss_4B8[i].effMdlId].motWork.speed >= maxTime) {
                    Hu3DModelAttrReset(lbl_1_bss_4B8[i].effMdlId, HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_MOTATTR_PAUSE);
                    lbl_1_bss_4B8[i].mode = 6;
                }
                break;
            case 6:
                lbl_1_bss_4B8[i].mode = -1;
                lbl_1_bss_4B8[i].vel.x = lbl_1_bss_4B8[i].vel.y = lbl_1_bss_4B8[i].vel.z = 0.0f;
                lbl_1_bss_4B8[i].speed = 0.0f;
                Hu3DModelAttrSet(lbl_1_bss_4B8[i].mdlId, HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(lbl_1_bss_4B8[i].effMdlId, HU3D_ATTR_DISPOFF);
                break;
        }
    }
}

s32 fn_1_12254(HuVecF pos, HuVecF *vel, f32 radius)
{
    s16 i;
    s16 hitNum;
    HuVecF ballPos;

    hitNum = 0;
    if ((u32)MgSeqTimerValueGet() == 0) {
        return 0;
    }
    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_4B8[i].mode == 1) {
            pos.x += vel->x;
            pos.y += vel->y;
            pos.z = 0.0f;
            ballPos = lbl_1_bss_4B8[i].pos;
            ballPos.x += lbl_1_bss_4B8[i].vel.x;
            ballPos.y += lbl_1_bss_4B8[i].vel.y;
            ballPos.z = 0.0f;
            if (fn_1_13318(pos, radius, ballPos, lbl_1_bss_4B8[i].radius)) {
                hitNum++;
                lbl_1_bss_4B8[i].vel.x = 0.0f;
                lbl_1_bss_4B8[i].vel.y = 0.0f;
                fn_1_12464(i);
            }
        }
    }
    if (hitNum != 0) {
        return 1;
    }
    return 0;
}

void fn_1_12464(s16 no)
{
    f32 pan;

    if (no >= 0 && no < 13 && lbl_1_bss_4B8[no].mode == 1) {
        lbl_1_bss_4B8[no].mode = 3;
        pan = (lbl_1_bss_4B8[no].pos.x - -600.0f) / 1200.0f;
        pan = 32.0f + (64.0f * pan);
        HuAudFXPanning(HuAudFXPlay(1799), pan);
    }
}

void fn_1_12560(void)
{
    s16 i;

    for (i = 0; i < 13; i++) {
        lbl_1_bss_4B8[i].pos.x += lbl_1_bss_4B8[i].vel.x;
        lbl_1_bss_4B8[i].pos.y += lbl_1_bss_4B8[i].vel.y;
        lbl_1_bss_4B8[i].pos.z += lbl_1_bss_4B8[i].vel.z;
        lbl_1_bss_4B8[i].vel.x = lbl_1_bss_4B8[i].vel.y = lbl_1_bss_4B8[i].vel.z = 0.0f;
        Hu3DModelPosSetV(lbl_1_bss_4B8[i].mdlId, &lbl_1_bss_4B8[i].pos);
        Hu3DModelPosSetV(lbl_1_bss_4B8[i].effMdlId, &lbl_1_bss_4B8[i].pos);
    }
}

s16 fn_1_12700(void)
{
    s16 i;
    s16 num = 0;

    for (i = 0; i < 13; i++) {
        if (lbl_1_bss_4B8[i].mode == 1) {
            num++;
        }
    }
    return num;
}

s16 fn_1_12760(void)
{
    return 13;
}

s32 fn_1_12768(s16 no)
{
    if (no >= 0 && no < 13 && lbl_1_bss_4B8[no].mode == 1) {
        return 1;
    }
    return 0;
}

void fn_1_127B0(s16 no, HuVecF *pos)
{
    *pos = lbl_1_bss_4B8[no].pos;
    pos->x += lbl_1_bss_4B8[no].hitOfs.x;
    pos->y += lbl_1_bss_4B8[no].hitOfs.y;
    pos->z += lbl_1_bss_4B8[no].hitOfs.z;
}
