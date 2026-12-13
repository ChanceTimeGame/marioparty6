/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m644dll/m644.h"
#include "game/wipe.h"
#include "game/esprite.h"
#include "game/charman.h"

int rand8(void);

/* Third retail file (0x7CB8-0x9190): the carts and their NPCs. */
typedef struct M644Grp_s {
    s32 no;
    s32 stage;
    s16 mdlId;
    s16 npcMdlId;
    s16 npc2MdlId;
    s16 hookMdlId[2];
    s16 state;
    s32 unk14;
    s16 unk18;
    s32 unk1C;
    float speed;
    s32 seNo;
    s32 pitch;
} M644_GRP;

void fn_1_1FB4(s32 no, s32 stage);
void fn_1_205C(s32 no);
void fn_1_20A0(s32 no);
void fn_1_B0(s16 no);
s32 fn_1_7C8(s32 stage);
void fn_1_690(s32 no, s32 arg1);
void fn_1_1510(void);
void fn_1_836C(OMOBJ *obj);
void fn_1_8760(OMOBJ *obj);
void fn_1_8A70(OMOBJ *obj);
void fn_1_8B40(OMOBJ *obj);
void fn_1_8BDC(OMOBJ *obj);
void fn_1_8E5C(OMOBJ *obj);
void fn_1_8FFC(OMOBJ *obj);
int abs(int x);

unsigned int lbl_1_data_3D8[12] = {
    DATANUM(DATA_m644, 0x07), DATANUM(DATA_m644, 0x0C), DATANUM(DATA_m644, 0x08), DATANUM(DATA_m644, 0x0D),
    DATANUM(DATA_m644, 0x09), DATANUM(DATA_m644, 0x0E), DATANUM(DATA_m644, 0x0A), DATANUM(DATA_m644, 0x0F),
    DATANUM(DATA_m644, 0x0B), DATANUM(DATA_m644, 0x10), DATANUM(DATA_m644, 0x11), DATANUM(DATA_m644, 0x12)
};
HU3D_MOTIONID lbl_1_data_408[12] = { HU3D_MOTIONID_NONE };

/* .bss comes out in reverse definition order */
M644_GRP lbl_1_bss_764[2];
s16 lbl_1_bss_760;

void fn_1_7CB8(M644_GRP *work)
{
    HuVecF up = { 0.0f, 0.0f, 1.0f };
    s32 camBit[2] = { 1, 2 };
    HuVecF target;
    HuVecF pos;
    Mtx mtx;

    fn_1_1EA8(work->stage >> 1, &pos, mtx);
    target = pos;
    pos.y += 3000.0f;
    pos.x -= 200.0f;
    Hu3DShadowMultiPosSet(&pos, &up, &target, camBit[work->no]);
}

s32 fn_1_7D98(void)
{
    s32 i = 0;
    OMOBJ *obj;
    M644_GRP *work;

    for (i = 0; i < 2; i++) {
        obj = omAddObjEx(fn_1_A0(), 0x160, 0, 0, 0, fn_1_836C);
        obj->data = &lbl_1_bss_764[i];
        memset(obj->data, 0, sizeof(M644_GRP));
        work = obj->data;
        work->no = i;
        work->stage = 0;
        work->unk18 = 0;
        work->speed = 1.0f;
        work->seNo = -1;
    }
}

void fn_1_7E5C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    lbl_1_bss_764[grpNo].hookMdlId[grpIdx] = mdlId;
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelHookSet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], mdlId);
}

void fn_1_7F50(s16 grpNo)
{
    Hu3DModelHookReset(lbl_1_bss_764[grpNo].mdlId);
}

void fn_1_7F8C(HU3D_MODELID mdlId, s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelHookObjReset(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx]);
}

void fn_1_7FF4(s32 grpNo, s32 grpIdx, HuVecF *pos)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelObjPosGet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], pos);
}

void fn_1_8064(s32 grpNo, s32 grpIdx, Mtx mtx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };

    Hu3DModelObjMtxGet(lbl_1_bss_764[grpNo].mdlId, hookName[grpIdx], mtx);
}

void fn_1_80D4(s32 grpNo, Mtx mtx)
{
    Hu3DModelObjMtxGet(lbl_1_bss_764[grpNo].mdlId, "no644douro-NPC01", mtx);
}

HSF_OBJECT *fn_1_8120(s32 grpNo, s32 grpIdx)
{
    char *hookName[2] = { "no644douro-P1", "no644douro-P2" };
    s32 idx = grpIdx & 1;

    return Hu3DModelObjPtrGet(lbl_1_bss_764[grpNo].mdlId, hookName[idx]);
}

void fn_1_8194(s32 grpNo)
{
    lbl_1_bss_764[grpNo].unk18--;
}

void fn_1_81B4(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 grpNo = 0;

    if (mdlId == lbl_1_bss_764[0].mdlId) {
        grpNo = 0;
    }
    else {
        grpNo = 1;
    }
    if (lagF == TRUE) {
        switch (lbl_1_bss_764[grpNo].state) {
            case 0:
                lbl_1_bss_764[grpNo].state = 1;
                fn_1_5444(grpNo);
                break;
            case 1:
                fn_1_54F0(grpNo);
                lbl_1_bss_764[grpNo].state = 2;
                break;
            case 2:
                break;
        }
    }
}

void fn_1_8290(HU3D_MODELID mdlId, HU3D_MOTIONID motId, BOOL lagF)
{
    s32 grpNo = 0;

    if (lagF == TRUE) {
        if (mdlId == lbl_1_bss_764[0].mdlId) {
            grpNo = 0;
        }
        else {
            grpNo = 1;
        }
        switch (lbl_1_bss_764[grpNo].state) {
            case 0:
                lbl_1_bss_764[grpNo].state = 1;
                fn_1_5444(grpNo);
                break;
            case 1:
                lbl_1_bss_764[grpNo].state = 2;
                fn_1_54F0(grpNo);
                break;
            case 2:
                break;
        }
    }
}

static inline void GrpSeStart(M644_GRP *work)
{
    work->pitch = 0;
    if (work->no == 0) {
        work->seNo = HuAudFXPlay(0x7AA);
        HuAudFXPitchSet(work->seNo, work->pitch);
    }
    else {
        work->seNo = HuAudFXPlay(0x7AC);
        HuAudFXPitchSet(work->seNo, work->pitch);
    }
}

void fn_1_836C(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    s32 no = work->no;
    s32 camBit[2] = { 1, 2 };
    HU3D_MODELID npcMdlId;
    HU3D_MODELID npc2MdlId;
    HU3D_MODELID mdlId;
    s32 i;

    if (no == 0) {
        npcMdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x4C));
        npc2MdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x4B));
        if (GWMgTimeGet() == 0) {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x13));
        }
        else {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x15));
        }
        for (i = 0; i < 12; i++) {
            lbl_1_data_408[i] = Hu3DJointMotionData(mdlId, lbl_1_data_3D8[i]);
        }
    }
    else {
        if (GWMgTimeGet() == 0) {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x14));
        }
        else {
            mdlId = Hu3DModelCreateData(DATANUM(DATA_m644, 0x16));
        }
        npcMdlId = Hu3DModelLink(lbl_1_bss_764[0].npcMdlId);
        npc2MdlId = Hu3DModelLink(lbl_1_bss_764[0].npc2MdlId);
    }
    work->mdlId = mdlId;
    work->npcMdlId = npcMdlId;
    work->npc2MdlId = npc2MdlId;
    Hu3DMotionSet(mdlId, lbl_1_data_408[0]);
    Hu3DMotionSpeedSet(mdlId, 1.0f);
    Hu3DModelCameraSet(npcMdlId, camBit[no]);
    Hu3DModelCameraSet(npc2MdlId, camBit[no]);
    Hu3DModelCameraSet(mdlId, camBit[no]);
    Hu3DModelLayerSet(mdlId, 4);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(npcMdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(npc2MdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(npc2MdlId, 420.0f, -1645.0f, -52500.0f);
    Hu3DModelShadowSet(npc2MdlId);
    work->state = 0;
    Hu3DMotionTimingHookSet(mdlId, fn_1_81B4);
    Hu3DModelHookSet(work->mdlId, "no644douro-NPC01", npcMdlId);
    work->unk18 = fn_1_6588(work->stage);
    fn_1_7CB8(work);
    GrpSeStart(work);
    obj->objFunc = fn_1_8760;
}

void fn_1_8760(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    s32 no = work->no;
    float time;
    float pitchTime;
    s16 pitch;
    float slowTime;
    HU3D_MOTIONID motId;

    if (work->stage == 2) {
        time = Hu3DMotionTimeGet(work->mdlId);
        if (129.0f < time && time < 131.0f) {
            fn_1_7C24(work->no, work->stage >> 1);
        }
    }
    pitchTime = Hu3DMotionTimeGet(work->mdlId);
    pitch = 8191 - abs((s16)(8191.0f * (pitchTime - 130.0f) / 130.0f));
    if (pitch < 0) {
        pitch = 0;
    }
    if (pitch > 8191) {
        pitch = 8191;
    }
    HuAudFXPitchSet(work->seNo, pitch);
    if (Hu3DMotionTimeGet(work->mdlId) == 260.0f) {
        if (work->no == 0) {
            HuAudFXPlay(0x7AB);
        }
        else {
            HuAudFXPlay(0x7AD);
        }
    }
    if (Hu3DMotionEndCheck(work->mdlId)) {
        fn_1_51B4(work->no, 2);
        obj->objFunc = fn_1_8A70;
    }
    if (work->unk1C == 1) {
        slowTime = Hu3DMotionTimeGet(work->mdlId);
        motId = Hu3DMotionIDGet(work->mdlId);
        if ((motId == lbl_1_data_408[0] || motId == lbl_1_data_408[2] || motId == lbl_1_data_408[4] || motId == lbl_1_data_408[6]
                || motId == lbl_1_data_408[8] || motId == lbl_1_data_408[10])
            && slowTime < 249.0f) {
            Hu3DMotionSpeedSet(work->mdlId, work->speed);
            work->speed -= 0.02f;
            if (work->seNo != -1) {
                HuAudFXVolSet(work->seNo, 127.0f * work->speed);
            }
            if (work->speed < 0.0f) {
                work->speed = 0.0f;
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
        }
        fn_1_205C(work->no);
    }
}

void fn_1_8A70(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (fn_1_65A4(work->no, work->stage, 0) <= 0.0f && fn_1_65A4(work->no, work->stage, 1) <= 0.0f
        && fn_1_65A4(work->no, work->stage, 2) <= 0.0f) {
        work->stage++;
        fn_1_51B4(work->no, 3);
        obj->objFunc = fn_1_8B40;
    }
}

void fn_1_8B40(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (fn_1_5210(work->no) == 0) {
        Hu3DMotionSet(work->mdlId, lbl_1_data_408[work->stage]);
        work->state = 0;
        Hu3DMotionTimingHookSet(work->mdlId, fn_1_8290);
        fn_1_51B4(work->no, 4);
        work->state = 0;
        obj->objFunc = fn_1_8BDC;
    }
}

void fn_1_8BDC(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (Hu3DMotionEndCheck(work->mdlId)) {
        work->stage++;
        work->unk18 = fn_1_6588(work->stage);
        Hu3DMotionSet(work->mdlId, lbl_1_data_408[work->stage]);
        Hu3DMotionTimeSet(work->mdlId, 0.0f);
        fn_1_690(work->no, fn_1_7C8(work->stage));
        if (work->stage == 10) {
            fn_1_51B4(work->no, 5);
            GrpSeStart(work);
            obj->objFunc = fn_1_8E5C;
        }
        else {
            fn_1_1FB4(work->no, work->stage);
            fn_1_51B4(work->no, 1);
            Hu3DMotionTimingHookSet(work->mdlId, fn_1_81B4);
            work->state = 0;
            fn_1_7CB8(work);
            GrpSeStart(work);
            if (work->stage != 2) {
                fn_1_7C24(work->no, work->stage >> 1);
            }
            obj->objFunc = fn_1_8760;
        }
    }
}

void fn_1_8E5C(OMOBJ *obj)
{
    M644_GRP *work = obj->data;
    float time;

    if (work->unk1C == 1) {
        time = Hu3DMotionTimeGet(work->mdlId);
        if (time < 249.0f) {
            Hu3DMotionSpeedSet(work->mdlId, work->speed);
            work->speed -= 0.02f;
            if (work->seNo != -1) {
                HuAudFXVolSet(work->seNo, 127.0f * work->speed);
            }
            if (work->speed < 0.0f) {
                work->speed = 0.0f;
                HuAudFXStop(work->seNo);
                work->seNo = -1;
            }
        }
        fn_1_205C(work->no);
    }
    else if (Hu3DMotionTimeGet(work->mdlId) == 160.0f) {
        if (work->no == 0) {
            HuAudFXPlay(0x7AB);
        }
        else {
            HuAudFXPlay(0x7AD);
        }
    }
    if (MgSeqModeGet() == 5 && Hu3DMotionTimeGet(work->mdlId) >= 180.0f) {
        lbl_1_bss_760 = 1;
        fn_1_B0(work->no);
        obj->objFunc = fn_1_8FFC;
        MgSeqModeNext();
    }
}

void fn_1_8FFC(OMOBJ *obj)
{
    M644_GRP *work = obj->data;

    if (MgSeqModeGet() == 7) {
        if (MgSeqFrameNoGet() == 0) {
            HuAudFXAllStop();
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        }
        if (MgSeqFrameNoGet() == 60) {
            fn_1_1510();
            WipeCreate(WIPE_MODE_IN, 5, 60);
            OSReport("Set.\n");
            Hu3DModelPosSet(work->npc2MdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(work->mdlId, "no644douro-NPC02B", work->npc2MdlId);
            Hu3DMotionSet(work->mdlId, lbl_1_data_408[11]);
            Hu3DMotionTimeSet(work->mdlId, 0.0f);
            fn_1_690(work->no, fn_1_7C8(work->stage + 1));
            fn_1_20A0(work->no);
        }
    }
}

s16 fn_1_9114(void)
{
    return lbl_1_bss_760;
}

s32 fn_1_9124(s32 grpNo)
{
    return lbl_1_bss_764[grpNo].stage;
}

void fn_1_913C(s32 grpNo)
{
    lbl_1_bss_764[grpNo].unk1C = 1;
    lbl_1_bss_764[grpNo].speed = 1.0f;
}

float fn_1_9178(s32 grpNo)
{
    return lbl_1_bss_764[grpNo].speed;
}


