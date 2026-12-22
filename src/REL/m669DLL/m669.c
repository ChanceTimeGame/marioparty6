/* @@HEAD@@ */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#include "REL/m669DLL/m669.h"
#include "string.h"

#include "datadir_enum.h"

#ifndef M_PI
#define M_PI 3.141592653589793
#endif

double cos(double x);
double sin(double x);
double atan2(double y, double x);
int rand8(void);
/* No header declares these */
void HuMCListenerCreate(HUMC_CONTEXTID ctxId, HUMC_CONTEXT_CALLBACK cb, u8 padNo);
void HuMCListenerKill(void);

extern inline double fabs(double x)
{
    return __fabs(x);
}

extern inline float fabsf(float x)
{
    return (float)fabs((double)x);
}

static inline float atan2f(float y, float x)
{
    return (float)atan2((double)y, (double)x);
}

M669_CROWD *lbl_1_bss_CC;
M669_KID *lbl_1_bss_3C[M669_KID_MAX];
M669_AREA *lbl_1_bss_38;
M669_PLAYER *lbl_1_bss_2C[M669_PLAYER_MAX];
M669_SOLO *lbl_1_bss_28;
M669_THWOMP *lbl_1_bss_1C[M669_THWOMP_MAX];
HUMC_CONTEXTID lbl_1_bss_8;

/* The areas' centers */
const HuVecF lbl_1_rodata_90[M669_AREA_MAX] = {
    { -600.0f, 0.0f, -600.0f }, { -200.0f, 0.0f, -600.0f }, { 200.0f, 0.0f, -600.0f }, { 600.0f, 0.0f, -600.0f },
    { -600.0f, 0.0f, -200.0f }, { -200.0f, 0.0f, -200.0f }, { 200.0f, 0.0f, -200.0f }, { 600.0f, 0.0f, -200.0f },
    { -600.0f, 0.0f, 200.0f }, { -200.0f, 0.0f, 200.0f }, { 200.0f, 0.0f, 200.0f }, { 600.0f, 0.0f, 200.0f },
    { -600.0f, 0.0f, 600.0f }, { -200.0f, 0.0f, 600.0f }, { 200.0f, 0.0f, 600.0f }, { 600.0f, 0.0f, 600.0f },
};

unsigned int lbl_1_data_68[6] = {
    DATANUM(DATA_m669, 0x01),
    DATANUM(DATA_m669, 0x02),
    DATANUM(DATA_m669, 0x03),
    DATANUM(DATA_m669, 0x04),
    DATANUM(DATA_m669, 0x05),
    DATANUM(DATA_m669, 0x06),
};
unsigned int lbl_1_data_80[19] = { 1 };
HuVecF lbl_1_data_CC[M669_THWOMP_MAX] = {
    { -630.0f, 135.0f, -910.0f },
    { 820.0f, 380.0f, -435.0f },
    { -550.0f, 380.0f, 1110.0f },
};
s16 lbl_1_data_168 = -1;
u16 lbl_1_data_17E = 0xFFFF;

/* @@PART1@@ */
M669_CROWD *fn_1_4F88(void)
{
    return lbl_1_bss_CC;
}

M669_KID *fn_1_4F98(s32 no)
{
    return lbl_1_bss_3C[no];
}

M669_AREA *fn_1_4FB0(void)
{
    return lbl_1_bss_38;
}

M669_PLAYER *fn_1_4FC0(s32 no)
{
    return lbl_1_bss_2C[no];
}

M669_SOLO *fn_1_4FD8(void)
{
    return lbl_1_bss_28;
}

M669_THWOMP *fn_1_4FE8(s32 no)
{
    return lbl_1_bss_1C[no];
}

/* Stereo position of a place on the screen */
static inline float M669PanGet(HuVecF *pos)
{
    HuVecF scr;
    float pan;

    Hu3D3Dto2D(pos, HU3D_CAM0, &scr);
    pan = 64.0f * (scr.x / 576.0f);
    pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
    pan += 32.0f;
    return pan;
}

void fn_1_88A0(void)
{
    s32 num = fn_1_4F88()->num20 + fn_1_4F88()->num22;

    if (num != 0) {
        HuVecF scr;
        HuVecF pos = fn_1_4F88()->center;
        float pan;

        Hu3D3Dto2D(&pos, HU3D_CAM0, &scr);
        pan = 64.0f * (scr.x / 576.0f);
        pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
        pan += 32.0f;
        if (num <= 5) {
            HuAudFXPlayPan(2194, pan);
        } else if (num <= 10) {
            HuAudFXPlayPan(2195, pan);
        } else if (num <= 25) {
            HuAudFXPlayPan(2196, pan);
        } else if (num <= 50) {
            HuAudFXPlayPan(2197, pan);
        }
    }
}

void fn_1_8A70(M669_KID *work)
{
    HuVecF pos = work->pos;

    pos.y = 0.01f;
    Hu3DModelPosSetV(work->shadowMdlId, &pos);
    if (work->effF != 0) {
        if (fabsf(Hu3DMotionTimeGet(work->effMdlId) - Hu3DMotionMaxTimeGet(work->effMdlId)) <= 0.01f) {
            work->effF = 0;
            Hu3DModelAttrSet(work->effMdlId, HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_8ED8(M669_KID *work, s16 motNo)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        Hu3DMotionSet(work->mdlId, work->motId[work->motNo]);
    }
}

/* Turns a kid towards an angle, returns what was left */
float fn_1_8F3C(M669_KID *work, float rotY, float div)
{
    HuVecF goalDir;
    HuVecF dir;
    float angle;
    float cross;
    float rot;

    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    fn_1_31C(&dir, sin(work->rotY), 0.0f, cos(work->rotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    rot = work->rotY;
    rot += cross >= 0.0f ? angle / div : -(angle / div);
    while (rot > 2.0 * M_PI) {
        rot -= 2.0 * M_PI;
    }
    while (rot < -2.0 * M_PI) {
        rot += 2.0 * M_PI;
    }
    work->rotY = rot;
    Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * work->rotY / M_PI, 0.0f);
    return angle;
}

/* @@PART2@@ */
void fn_1_C040(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    switch (fn_1_4FD8()->order) {
        case 0:
            fn_1_248(obj, fn_1_D830);
            return;
        case 1:
            fn_1_248(obj, fn_1_DA54);
            return;
        case 2:
            fn_1_248(obj, fn_1_DC78);
            return;
        case 3:
            fn_1_248(obj, fn_1_DE9C);
            return;
        case 4:
            fn_1_248(obj, fn_1_E474);
            return;
        case 5:
            fn_1_248(obj, fn_1_D010);
            return;
    }
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

void fn_1_C2A8(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    switch (fn_1_4FD8()->order) {
        case 0:
            fn_1_248(obj, fn_1_D830);
            return;
        case 1:
            fn_1_248(obj, fn_1_DA54);
            return;
        case 2:
            fn_1_248(obj, fn_1_DC78);
            return;
        case 3:
            fn_1_248(obj, fn_1_DE9C);
            return;
        case 4:
            fn_1_248(obj, fn_1_E474);
            return;
        case 5:
            fn_1_248(obj, fn_1_D010);
            return;
    }
    fn_1_8ED8(work, 2);
    work->maxTime = 60.0f * (2.0f * frandf());
    work->timer = 0;
    work->speed = 2.0f + 3.0f * frandf();
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_C59C);
}

void fn_1_C59C(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    switch (fn_1_4FD8()->order) {
        case 0:
            fn_1_248(obj, fn_1_D830);
            return;
        case 1:
            fn_1_248(obj, fn_1_DA54);
            return;
        case 2:
            fn_1_248(obj, fn_1_DC78);
            return;
        case 3:
            fn_1_248(obj, fn_1_DE9C);
            return;
        case 4:
            fn_1_248(obj, fn_1_E474);
            return;
        case 5:
            fn_1_248(obj, fn_1_D010);
            return;
    }
    work->move.x += work->speed * sin(work->rotY);
    work->move.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

void fn_1_C844(OMOBJ *obj)
{
    M669_KID *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    switch (fn_1_4FD8()->order) {
        case 0:
            fn_1_248(obj, fn_1_D830);
            return;
        case 1:
            fn_1_248(obj, fn_1_DA54);
            return;
        case 2:
            fn_1_248(obj, fn_1_DC78);
            return;
        case 3:
            fn_1_248(obj, fn_1_DE9C);
            return;
        case 4:
            fn_1_248(obj, fn_1_E474);
            return;
        case 5:
            fn_1_248(obj, fn_1_D010);
            return;
    }
    fn_1_8ED8(work, 0);
    if (MgSeqTimerValueGet() > 1320U) {
        fn_1_51C(&dir, &center, &work->pos);
    } else {
        fn_1_51C(&dir, &work->pos, &center);
    }
    fn_1_554(&dir, &dir);
    work->goalRotY = atan2f(dir.x, dir.z) + M_PI * (frandf() - 0.5f);
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_248(obj, fn_1_CBB4);
}

void fn_1_CBB4(OMOBJ *obj)
{
    M669_KID *work = obj->data;
    float left;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    switch (fn_1_4FD8()->order) {
        case 0:
            fn_1_248(obj, fn_1_D830);
            return;
        case 1:
            fn_1_248(obj, fn_1_DA54);
            return;
        case 2:
            fn_1_248(obj, fn_1_DC78);
            return;
        case 3:
            fn_1_248(obj, fn_1_DE9C);
            return;
        case 4:
            fn_1_248(obj, fn_1_E474);
            return;
        case 5:
            fn_1_248(obj, fn_1_D010);
            return;
    }
    left = fn_1_8F3C(work, work->goalRotY, 20.0f);
    if (left <= 0.1f) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

void fn_1_D010(OMOBJ *obj)
{
    M669_KID *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 2);
    fn_1_51C(&dir, &center, &work->pos);
    fn_1_554(&dir, &dir);
    work->goalRotY = atan2f(dir.x, dir.z) + M_PI * (frandf() - 0.5f);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_D2EC);
}

void fn_1_D2EC(OMOBJ *obj)
{
    M669_KID *work = obj->data;
    HuVecF dir = { 0.0f, 0.0f, 0.0f };

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    {
        HuVecF center = { 0.0f, 0.0f, 0.0f };
        HuVecF centerDir;
        HuVecF nearDir;
        HuVecF nearPos;
        float min = 3.4028235e38f;
        s32 i;

        for (i = 0; i < M669_PLAYER_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);
            HuVecF diff;
            HuVecF pos;
            float len;

            MgActorPosGet(player->player->actor, &pos);
            fn_1_51C(&diff, &work->pos, &pos);
            len = fn_1_44C(&diff);
            if (len < min) {
                min = len;
                nearDir = diff;
                nearPos = pos;
            }
        }
        fn_1_554(&nearDir, &nearDir);
        fn_1_51C(&centerDir, &center, &nearPos);
        fn_1_554(&centerDir, &centerDir);
        fn_1_4E4(&dir, &centerDir, &nearDir);
        fn_1_554(&dir, &dir);
        fn_1_8F3C(work, atan2f(dir.x, dir.z), 20.0f);
    }
    work->move.x += work->speed * sin(work->rotY);
    work->move.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

void fn_1_D830(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 3.1415927f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DA54(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 0.0f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DC78(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = -1.5707964f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_DE9C(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 2);
    work->maxTime = 60;
    work->timer = 0;
    work->speed = 2.0f * (2.0f + 4.0f * frandf());
    work->goalRotY = 1.5707964f;
    Hu3DMotionSpeedSet(work->mdlId, work->speed / 3.0f);
    fn_1_248(obj, fn_1_E0C0);
}

void fn_1_E0C0(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8F3C(work, work->goalRotY, 10.0f);
    work->move.x += work->speed * sin(work->rotY);
    work->move.z += work->speed * cos(work->rotY);
    work->timer++;
    if (work->timer >= work->maxTime) {
        fn_1_248(obj, fn_1_AAAC);
        return;
    }
}

void fn_1_E474(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    if (work->state == 2) {
        fn_1_248(obj, fn_1_B1C0);
        return;
    }
    if (work->state == 1) {
        fn_1_248(obj, fn_1_AD6C);
        return;
    }
    if (MgSeqModeGet() == 8) {
        fn_1_248(obj, fn_1_E648);
        return;
    }
    fn_1_8ED8(work, 1);
    work->maxTime = 60;
    work->timer = 0;
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_248(obj, fn_1_C040);
}

void fn_1_E648(OMOBJ *obj)
{
    M669_KID *work = obj->data;

    fn_1_8A70(work);
    fn_1_8ED8(work, 0);
    Hu3DMotionSpeedSet(work->mdlId, 1.0f);
    fn_1_8F3C(work, 0.0f, 30.0f);
}

/* The microphone's answer */
void fn_1_E968(HUMC_RESPONSE *resp)
{
    if (resp->result != 0 || resp->nbrWords == 0) {
        return;
    }
    if (resp->conf < 3000) {
        lbl_1_data_17E = 0xFFFF;
        return;
    }
    lbl_1_data_17E = *resp->itemP;
}

void fn_1_E9C4(M669_SOLO *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        CharMotionShiftSet(work->charNo, work->player->omObj->mtnId[work->motNo], 0.0f, shift, attr);
    }
}

void fn_1_EA4C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->charNo = GwPlayerConf[work->no].charNo;
    {
        MGACTOR_PARAM param = { 0 };

        param.height = 150.0f;
        param.radius = 40.0f;
        param.param = work->no;
        param.type = 0;
        param.attr = 0;
        param.correctHookParam = 0;
        param.narrowHook = NULL;
        param.correctHook = NULL;
        work->player = MgPlayerCreate(work->no, &param, 2, HU3D_CAM0,
            MGPLAYER_ACTFLAG_WALK | MGPLAYER_ACTFLAG_PUNCH | MGPLAYER_ACTFLAG_STUN, lbl_1_data_80);
    }
    MgActorGravitySet(work->player->actor, 0.0f);
    MgPlayerComStkOn(work->player);
    MgPlayerVibrateCreate(work->player);
    MgActorColAttrSet(work->player->actor, 6);
    {
        HuVecF pos = { 0.0f, 300.0f, -680.0f };

        MgActorPosSetRaw(work->player->actor, &pos);
    }
    work->order = -1;
    work->motNo = -1;
    fn_1_E9C4(work, 0, 0.0f, HU3D_MOTATTR_LOOP);
    work->timer = 0;
    fn_1_248(obj, fn_1_EC3C);
}

void fn_1_EC3C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->timer++;
    if (work->timer == 20) {
        fn_1_E9C4(work, 12, 4.0f, 0);
        fn_1_88A0();
        fn_1_248(obj, fn_1_EE80);
        return;
    }
}

void fn_1_EE80(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 5) {
        HuMCListenerCreate(lbl_1_bss_8, fn_1_E968, GwPlayerConf[work->no].padNo);
        work->motNo = -1;
        fn_1_248(obj, fn_1_EF10);
        return;
    }
}

void fn_1_EF10(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (GwPlayerConf[work->no].type != 0) {
        fn_1_248(obj, fn_1_FAFC);
        return;
    }
    fn_1_248(obj, fn_1_EFB0);
}

/* A person gives the orders */
void fn_1_EFB0(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (lbl_1_data_17E == 0) {
        work->order = 0;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 1) {
        work->order = 1;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 2) {
        work->order = 3;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 3) {
        work->order = 2;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 4) {
        work->order = 5;
        fn_1_E9C4(work, 13, 4.0f, 0);
        fn_1_88A0();
    } else if (lbl_1_data_17E == 5) {
        work->order = 6;
        fn_1_E9C4(work, 13, 4.0f, 0);
    }
    if (work->order != -1) {
        lbl_1_data_17E = 0xFFFF;
        work->timer = 60;
        fn_1_248(obj, fn_1_1097C);
        return;
    }
}

/* The computer gives the orders */
void fn_1_FAFC(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;
    float rate[4] = { 0.125f, 0.32f, 0.7f, 2.8f };
    s16 comDif = (s32)GwPlayerConf[work->no].comDif;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    if (60.0f * frandf() <= rate[comDif]) {
        M669_SPHERE playerSphere[M669_PLAYER_MAX];
        M669_SPHERE sphere;
        s32 i;

        sphere.pos = fn_1_4F88()->center;
        sphere.radius = 300.0f;
        for (i = 0; i < M669_PLAYER_MAX; i++) {
            MgActorPosGet(fn_1_4FC0(i)->player->actor, &playerSphere[i].pos);
            playerSphere[i].radius = 100.0f;
        }
        if (fn_1_4FB0()->unk40 > 0 && fn_1_4FB0()->unk40 % 10 == 0) {
            work->order = 6;
            fn_1_E9C4(work, 13, 4.0f, 0);
        } else if (fn_1_4F88()->num20 + fn_1_4F88()->num22 <= 10
            && (fn_1_2C24(&sphere, &playerSphere[0]) <= 0.0f || fn_1_2C24(&sphere, &playerSphere[1]) <= 0.0f
                || fn_1_2C24(&sphere, &playerSphere[2]) <= 0.0f)) {
            work->order = 5;
            fn_1_E9C4(work, 13, 4.0f, 0);
            fn_1_88A0();
        } else {
            s16 maxX = fn_1_4F88()->num24 > fn_1_4F88()->num26 ? fn_1_4F88()->num24 : fn_1_4F88()->num26;
            s16 maxZ = fn_1_4F88()->num28 > fn_1_4F88()->num2A ? fn_1_4F88()->num28 : fn_1_4F88()->num2A;

            if (maxX > maxZ) {
                if (fn_1_4F88()->num24 > fn_1_4F88()->num26) {
                    work->order = 1;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                } else {
                    work->order = 0;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                }
            } else {
                if (fn_1_4F88()->num28 > fn_1_4F88()->num2A) {
                    work->order = 3;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                } else {
                    work->order = 2;
                    fn_1_E9C4(work, 13, 4.0f, 0);
                    fn_1_88A0();
                }
            }
        }
    }
    if (work->order != -1) {
        work->timer = 60;
        fn_1_248(obj, fn_1_1097C);
        return;
    }
}

void fn_1_1097C(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    if (MgSeqModeGet() == 6) {
        MgPlayerComStkOn(work->player);
        fn_1_248(obj, fn_1_10A74);
        return;
    }
    work->timer--;
    if (work->timer <= 0) {
        fn_1_E9C4(work, 0, 10.0f, HU3D_MOTATTR_LOOP);
        work->order = -1;
        lbl_1_data_17E = 0xFFFF;
        fn_1_248(obj, fn_1_EF10);
        return;
    }
}

void fn_1_10A74(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    HuMCListenerKill();
    fn_1_248(obj, fn_1_10AB8);
}

void fn_1_10AB8(OMOBJ *obj)
{
    M669_SOLO *work = obj->data;

    work->order = -1;
    fn_1_E9C4(work, 0, 4.0f, HU3D_MOTATTR_LOOP);
    if (MgSeqModeGet() == 8) {
        if (lbl_1_data_168 == work->side) {
            fn_1_E9C4(work, 14, 4.0f, 0);
        } else {
            fn_1_E9C4(work, 15, 4.0f, 0);
        }
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_10C24(OMOBJ *obj)
{
    M669_THWOMPMAN *work = obj->data;
    s32 i;

    for (i = 0; i < M669_THWOMP_MAX; i++) {
        lbl_1_bss_1C[i] = fn_1_1A8(10, sizeof(M669_THWOMP), fn_1_11134);
        lbl_1_bss_1C[i]->no = i;
    }
    for (i = 0; i < M669_THWOMP_MAX; i++) {
        work->order[i] = i;
    }
    for (i = 0; i < M669_THWOMP_MAX; i++) {
        s8 no = rand8() % 3;
        s16 temp = work->order[i];

        work->order[i] = work->order[no];
        work->order[no] = temp;
    }
    work->no = 0;
    fn_1_248(obj, fn_1_10D48);
}

void fn_1_10D48(OMOBJ *obj)
{
    M669_THWOMPMAN *work = obj->data;

    if (fn_1_4FD8()->order == 6) {
        fn_1_4FE8(work->order[work->no])->attackF = 1;
        work->no++;
        work->timer = 60;
        fn_1_248(obj, fn_1_10DE8);
        return;
    }
}

void fn_1_10DE8(OMOBJ *obj)
{
    M669_THWOMPMAN *work = obj->data;

    work->timer--;
    if (work->timer <= 0) {
        if (work->no == M669_THWOMP_MAX) {
            fn_1_248(obj, NULL);
            return;
        }
        fn_1_248(obj, fn_1_10D48);
        return;
    }
}

void fn_1_10E64(M669_THWOMP *work, s16 motNo, float shift, u32 attr)
{
    if (work->motNo != motNo) {
        work->motNo = motNo;
        Hu3DMotionShiftSet(work->mdlId, work->motId[work->motNo], 0.0f, shift, attr);
    }
}

/* Turns a thwomp towards an angle, returns the step */
float fn_1_10EE4(M669_THWOMP *work, float rotY, float div)
{
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;

    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / div;
    } else if (cross < 0.0f) {
        newRotY -= angle / div;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    return fabsf(newRotY - oldRotY);
}

/* Turns a thwomp towards a direction, returns the step */
static inline float M669ThwompDirTurn(M669_THWOMP *work, HuVecF *goal, float div)
{
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float diff;
    float z = goal->z;
    float x = goal->x;
    float angle;
    float cross;
    float rotY = atan2(x, z);
    float oldRotY;
    float newRotY;

    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / div;
    } else if (cross < 0.0f) {
        newRotY -= angle / div;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    diff = fabsf(newRotY - oldRotY);
    return diff;
}

void fn_1_11134(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    s32 i;

    work->attackF = 0;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x00));
    for (i = 0; i < 6; i++) {
        work->motId[i] = Hu3DJointMotionData(work->mdlId, lbl_1_data_68[i]);
    }
    work->motNo = 0;
    Hu3DMotionSet(work->mdlId, work->motId[work->motNo]);
    Hu3DModelAttrSet(work->mdlId, HU3D_MOTATTR_LOOP);
    work->pos = lbl_1_data_CC[work->no];
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    {
        HuVecF center = { 0.0f, 0.0f, 0.0f };
        HuVecF dir;

        fn_1_51C(&dir, &center, &lbl_1_data_CC[work->no]);
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * atan2f(dir.x, dir.z) / M_PI, 0.0f);
    }
    if (work->no == 0) {
        Hu3DModelShadowSet(work->mdlId);
    }
    work->ball = fn_1_1A8(10, sizeof(M669_BALL), fn_1_130C8);
    work->ball->thwomp = work;
    fn_1_248(obj, fn_1_11368);
}

void fn_1_11368(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    if (MgSeqModeGet() == 6) {
        fn_1_248(obj, fn_1_12C58);
        return;
    }
    if (work->attackF == 1 && work->ball->state == 0) {
        fn_1_248(obj, fn_1_113EC);
        return;
    }
}

void fn_1_113EC(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF nearPos;
    float min = 3.4028235e38f;
    s32 i;

    for (i = 0; i < M669_PLAYER_MAX; i++) {
        M669_PLAYER *player = fn_1_4FC0(i);

        if (player->hitF != 1) {
            HuVecF pos;
            HuVecF diff;
            float len;

            MgActorPosGet(player->player->actor, &pos);
            fn_1_51C(&diff, &pos, &work->pos);
            len = fn_1_44C(&diff);
            if (len < min) {
                min = len;
                nearPos = pos;
            }
        }
    }
    {
        HuVecF dir;

        fn_1_51C(&dir, &nearPos, &work->pos);
        Hu3DModelRotSet(work->mdlId, 0.0f, 180.0f * atan2f(dir.x, dir.z) / M_PI, 0.0f);
    }
    fn_1_10E64(work, 5, 4.0f, 0);
    work->timer = 0;
    {
        HuVecF scr;
        float pan;

        Hu3D3Dto2D(&work->pos, HU3D_CAM0, &scr);
        pan = 64.0f * (scr.x / 576.0f);
        pan = pan < 0.0f ? 0.0f : (pan > 64.0f ? 64.0f : pan);
        pan += 32.0f;
        HuAudFXPlayPan(2192, pan);
    }
    fn_1_248(obj, fn_1_116C0);
}

void fn_1_116C0(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    work->timer++;
    if (work->timer == 10) {
        work->ball->state = 1;
        return;
    }
    if (work->timer >= 120) {
        fn_1_248(obj, fn_1_1173C);
        return;
    }
}

void fn_1_1173C(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    if (work->no == 0) {
        fn_1_248(obj, fn_1_12238);
        return;
    }
    if (work->no == 1) {
        fn_1_248(obj, fn_1_117D0);
        return;
    }
    if (work->no == 2) {
        fn_1_248(obj, fn_1_11D04);
        return;
    }
}

void fn_1_117D0(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669ThwompDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 5.0f);
        fn_1_31C(&work->move, dir.x, 20.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_11C04);
        return;
    }
}

void fn_1_11C04(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_11C64);
        return;
    }
}

void fn_1_11C64(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->move.y <= 0.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_11D04(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669ThwompDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 10.0f);
        fn_1_31C(&work->move, dir.x, 10.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_12138);
        return;
    }
}

void fn_1_12138(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_12198);
        return;
    }
}

void fn_1_12198(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->move.y <= 0.0f) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_12238(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF diff;
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&diff, &center, &work->pos);
    fn_1_4AC(&dir, &diff, &up);
    if (M669ThwompDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_554(&dir, &dir);
        fn_1_734(&dir, &dir, 4.0f);
        fn_1_31C(&work->move, dir.x, 3.0f, dir.z);
        work->timer = 0;
        fn_1_10E64(work, 4, 4.0f, 0);
        fn_1_248(obj, fn_1_1268C);
        return;
    }
}

void fn_1_1268C(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    work->timer++;
    if (work->timer > 15) {
        fn_1_248(obj, fn_1_126EC);
        return;
    }
}

void fn_1_126EC(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    fn_1_4E4(&work->pos, &work->pos, &work->move);
    work->move.y -= 0.3f;
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.y <= 0.0f) {
        work->pos.y = 0.0f;
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        fn_1_248(obj, fn_1_127A0);
        return;
    }
}

void fn_1_127A0(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_51C(&dir, &work->pos, &center);
    dir.y = 0.0f;
    fn_1_554(&dir, &dir);
    if (M669ThwompDirTurn(work, &dir, 20.0f) < 0.01f) {
        fn_1_734(&dir, &dir, 5.0f);
        fn_1_31C(&work->move, dir.x, 0.0f, dir.z);
        work->timer = 0;
        fn_1_248(obj, fn_1_12B8C);
        return;
    }
}

void fn_1_12B8C(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    fn_1_10E64(work, 1, 4.0f, HU3D_MOTATTR_LOOP);
    fn_1_4E4(&work->pos, &work->pos, &work->move);
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->timer++ > 120) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_12C58(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    if (MgSeqModeGet() == 7) {
        fn_1_248(obj, fn_1_12CA8);
        return;
    }
}

void fn_1_12CA8(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;
    HuVecF rot;
    HuVecF goalDir;
    HuVecF dir;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;

    fn_1_10E64(work, 1, 4.0f, 0);
    Hu3DModelRotGet(work->mdlId, &rot);
    oldRotY = M_PI * (rot.y / 180.0f);
    fn_1_31C(&goalDir, sin(0.0), 0.0f, cos(0.0));
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle / 20.0f;
    } else if (cross < 0.0f) {
        newRotY -= angle / 20.0f;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    rot.y = 180.0f * newRotY / M_PI;
    Hu3DModelRotSetV(work->mdlId, &rot);
    if (fabsf(newRotY - oldRotY) <= 0.01f) {
        fn_1_10E64(work, 0, 4.0f, 0);
        fn_1_248(obj, fn_1_12FD0);
        return;
    }
}

void fn_1_12FD0(OMOBJ *obj)
{
    M669_THWOMP *work = obj->data;

    if (MgSeqModeGet() == 8) {
        if (lbl_1_data_168 == 0) {
            fn_1_10E64(work, 2, 4.0f, 0);
        } else {
            fn_1_10E64(work, 3, 4.0f, 0);
        }
        fn_1_248(obj, NULL);
        return;
    }
}

void fn_1_130C8(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    work->state = 0;
    work->pos = work->thwomp->pos;
    work->mdlId = Hu3DModelCreateData(DATANUM(DATA_m669, 0x0D));
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(work->mdlId);
    fn_1_248(obj, fn_1_1316C);
}

void fn_1_1316C(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    if (work->state == 1) {
        HuVecF nearPos;
        HuVecF dir;
        float min = 3.4028235e38f;
        float len;
        s32 i;

        for (i = 0; i < M669_PLAYER_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);

            if (player->hitF != 1) {
                HuVecF pos;
                HuVecF diff;
                float dist;

                MgActorPosGet(player->player->actor, &pos);
                fn_1_51C(&diff, &pos, &work->thwomp->pos);
                dist = fn_1_44C(&diff);
                if (dist < min) {
                    min = dist;
                    nearPos = pos;
                }
            }
        }
        work->pos = work->oldPos = work->thwomp->pos;
        work->goal = nearPos;
        work->goal.y += 40.0f;
        fn_1_51C(&dir, &work->goal, &work->thwomp->pos);
        len = fn_1_554(&dir, &dir);
        work->accel = dir;
        fn_1_734(&work->accel, &work->accel, 40.0f);
        fn_1_31C(&work->vel, 0.0f, 0.0f, 0.0f);
        fn_1_31C(&work->move, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        work->hitF = 0;
        work->insideF = 0;
        fn_1_248(obj, fn_1_133B0);
        return;
    }
}

void fn_1_133B0(OMOBJ *obj)
{
    M669_BALL *work = obj->data;
    HuVecF gravity = { 0.0f, 0.0f, 0.0f };
    HuVecF center = { 0.0f, 0.0f, 0.0f };

    fn_1_4E4(&work->vel, &work->vel, &work->accel);
    fn_1_4E4(&work->vel, &work->vel, &gravity);
    work->move = work->vel;
    work->accel.x = work->accel.y = work->accel.z = 0.0f;
    if (work->hitF == 0) {
        HuVecF zero = { 0.0f, 0.0f, 0.0f };
        M669_SPHERE sphere;
        float min = 1.0f;
        M669_PLAYER *hitPlayer = NULL;
        s32 i;

        sphere.pos = work->pos;
        sphere.radius = 30.0f;
        for (i = 0; i < M669_PLAYER_MAX; i++) {
            M669_PLAYER *player = fn_1_4FC0(i);

            if (player->hitF == 0) {
                M669_SPHERE playerSphere;
                HuVecF hitPos;
                HuVecF pos;
                float time;

                MgActorPosGet(player->player->actor, &pos);
                playerSphere.pos = pos;
                playerSphere.radius = 40.0f;
                if (fn_1_286C(&sphere, &work->move, &playerSphere, &zero, 1.0f, &time, &hitPos)) {
                    if (time <= min) {
                        min = time;
                        hitPlayer = player;
                    }
                }
            }
        }
        if (hitPlayer) {
            hitPlayer->hitF = 1;
            hitPlayer->vel = work->move;
            fn_1_31C(&work->vel, 0.0f, work->vel.y, 0.0f);
            fn_1_554(&work->move, &work->move);
            fn_1_734(&work->move, &work->move, min);
            work->hitF = 1;
        }
    }
    work->oldPos = work->pos;
    fn_1_4E4(&work->pos, &work->pos, &work->move);
    if (work->insideF == 0) {
        HuVecF diff;

        fn_1_51C(&diff, &work->pos, &center);
        if (fn_1_32C(&diff) < 770.0f) {
            work->insideF = 1;
        }
    }
    if (work->insideF != 0) {
        HuVecF diff;
        M669_SPHERE ballSphere;
        M669_SPHERE stageSphere;
        float len;

        stageSphere.pos = center;
        stageSphere.radius = 800.0f;
        ballSphere.pos = work->pos;
        ballSphere.radius = 30.0f;
        fn_1_51C(&diff, &stageSphere.pos, &ballSphere.pos);
        len = fn_1_554(&diff, &diff);
        if (len > stageSphere.radius - ballSphere.radius) {
            fn_1_734(&diff, &diff, len - (stageSphere.radius - ballSphere.radius));
            fn_1_4E4(&work->pos, &work->pos, &diff);
        }
    }
    Hu3DModelPosSetV(work->mdlId, &work->pos);
    if (work->pos.y < 0.0f) {
        work->pos.y = 0.0f;
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        work->timer = 0;
        fn_1_248(obj, fn_1_137A0);
        return;
    }
}

void fn_1_137A0(OMOBJ *obj)
{
    M669_BALL *work = obj->data;

    work->timer++;
    if (work->timer > 30 && (work->timer & 1) != 0) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
    } else {
        Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
    }
    if (work->timer >= 90) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        work->state = 0;
        fn_1_248(obj, fn_1_1316C);
        return;
    }
}

/* Walks a computer player towards an angle, away from the other two */
void fn_1_1384C(M669_PLAYER *work, float rotY, float rate, float speed)
{
    HuVecF goalDir;
    HuVecF dir;
    M669_SPHERE sphere;
    float oldRotY;
    float newRotY;
    float angle;
    float cross;
    s32 i;

    if (work->player->mode == MGPLAYER_MODE_PUNCH) {
        return;
    }
    oldRotY = M_PI * (work->player->actor->rotY / 180.0f);
    fn_1_31C(&goalDir, sin(rotY), 0.0f, cos(rotY));
    MgActorPosGet(work->player->actor, &sphere.pos);
    sphere.radius = 80.0f;
    for (i = 0; i < M669_PLAYER_MAX; i++) {
        M669_PLAYER *player = fn_1_4FC0(i);

        if (work != player) {
            M669_SPHERE playerSphere;

            MgActorPosGet(player->player->actor, &playerSphere.pos);
            playerSphere.radius = 80.0f;
            if (fn_1_2C24(&sphere, &playerSphere) <= 0.0f) {
                HuVecF diff;

                fn_1_51C(&diff, &sphere.pos, &playerSphere.pos);
                fn_1_554(&diff, &diff);
                fn_1_4E4(&goalDir, &goalDir, &diff);
                fn_1_554(&goalDir, &goalDir);
            }
        }
    }
    fn_1_31C(&dir, sin(oldRotY), 0.0f, cos(oldRotY));
    angle = fn_1_298(fn_1_47C(&goalDir, &dir));
    cross = goalDir.x * dir.z - goalDir.z * dir.x;
    newRotY = oldRotY;
    if (cross >= 0.0f) {
        newRotY += angle * rate;
    } else if (cross < 0.0f) {
        newRotY -= angle * rate;
    }
    while (newRotY > 2.0 * M_PI) {
        newRotY -= 2.0 * M_PI;
    }
    while (newRotY < -2.0 * M_PI) {
        newRotY += 2.0 * M_PI;
    }
    work->player->actor->rotY = 180.0f * newRotY / M_PI;
    fn_1_31C(&work->player->actor->vel, 0.0f, 0.0f, speed);
}

/* A computer player's step */
BOOL fn_1_13BA0(M669_PLAYER *work)
{
    M669_BOX box;
    M669_BOX kidBox;
    float div[4] = { 50.0f, 40.0f, 20.0f, 5.0f };
    float punchRate[4] = { 6.25f, 25.0f, 56.25f, 100.0f };
    HuVecF center = { 0.0f, 0.0f, 0.0f };
    s16 comDif = (s32)GwPlayerConf[work->no].comDif;
    M669_CROWD *crowd = fn_1_4F88();
    M669_AREA *area = fn_1_4FB0();
    HuVecF pos;
    s32 i;

    MgActorPosGet(work->player->actor, &pos);
    box.min = box.max = pos;
    box.min.x -= 300.0f;
    box.min.y -= 300.0f;
    box.min.z -= 300.0f;
    box.max.x += 300.0f;
    box.max.y += 300.0f;
    box.max.z += 300.0f;
    if (crowd->num20 < crowd->num22) {
        float max = -1.0f;
        M669_KID *goal = NULL;
        HuVecF outDir;

        fn_1_51C(&outDir, &pos, &center);
        fn_1_554(&outDir, &outDir);
        for (i = 0; i < M669_KID_MAX; i++) {
            M669_KID *kid = fn_1_4F98(i);

            if (kid->state != 2 && kid->state != 3) {
                HuVecF kidDir;
                float len;
                float dot;

                fn_1_51C(&kidDir, &kid->pos, &pos);
                len = fn_1_554(&kidDir, &kidDir);
                dot = fn_1_47C(&outDir, &kidDir);
                if (max < dot && dot >= 0.75f && len < 200.0f) {
                    max = dot;
                    goal = kid;
                }
            }
        }
        if (goal) {
            float speed = 7.0f;
            HuVecF goalDir;
            HuVecF dir;
            HuVecF centerDir;
            float len;
            float rotY;

            fn_1_51C(&goalDir, &goal->pos, &pos);
            len = fn_1_554(&goalDir, &goalDir);
            if (len - 40.0f - 50.0f < speed) {
                speed = len - 40.0f - 50.0f;
            }
            if (speed < 2.0f) {
                speed = 2.0f;
            }
            rotY = M_PI * (work->player->actor->rotY / 180.0f);
            fn_1_31C(&dir, sin(rotY), 0.0f, cos(rotY));
            fn_1_554(&dir, &dir);
            fn_1_51C(&centerDir, &pos, &center);
            fn_1_554(&centerDir, &centerDir);
            if (fn_1_47C(&dir, &centerDir) >= 0.0f) {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    if (100.0f * frandf() < punchRate[comDif]) {
                        MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                    }
                    speed = 1.0f;
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            } else {
                speed = 7.0f;
            }
            /* Retail: the step above is taken twice */
            fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            return TRUE;
        }
    }
    {
        M669_KID *goal = NULL;
        float min = 3.4028235e38f;

        for (i = 0; i < M669_KID_MAX; i++) {
            M669_KID *kid = fn_1_4F98(i);

            if (kid->state != 2 && kid->state != 3) {
                HuVecF diff;
                M669_SPHERE sphere;

                sphere.pos = kid->pos;
                sphere.radius = 50.0f;
                fn_1_2504(&kidBox, &sphere);
                if (fn_1_27FC(&box, &kidBox)) {
                    float len;

                    fn_1_51C(&diff, &kid->pos, &pos);
                    len = fn_1_44C(&diff);
                    if (len < min) {
                        min = len;
                        goal = kid;
                    }
                }
            }
        }
        if (goal) {
            float minSpeed[4] = { 2.0f, 3.0f, 4.0f, 5.0f };
            float speed = 7.0f;
            HuVecF goalDir;
            HuVecF dir;
            HuVecF centerDir;
            float len;
            float centerLen;
            float rotY;

            fn_1_51C(&centerDir, &pos, &center);
            centerLen = fn_1_554(&centerDir, &centerDir);
            fn_1_51C(&goalDir, &goal->pos, &pos);
            len = fn_1_554(&goalDir, &goalDir);
            if (len - 40.0f - 50.0f < speed) {
                speed = len - 40.0f - 50.0f;
            }
            if (speed < minSpeed[comDif]) {
                speed = minSpeed[comDif];
            }
            rotY = M_PI * (work->player->actor->rotY / 180.0f);
            fn_1_31C(&dir, sin(rotY), 0.0f, cos(rotY));
            if (fn_1_47C(&dir, &centerDir) >= 0.0f) {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    if (100.0f * frandf() < punchRate[comDif]) {
                        MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                    }
                    speed = 1.0f;
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], speed);
            } else if ((comDif == 3 || comDif == 2) && len <= 120.0f) {
                HuVecF up = { 0.0f, 1.0f, 0.0f };
                HuVecF down = { 0.0f, -1.0f, 0.0f };
                HuVecF sideDir;

                if (centerDir.x * goalDir.z - centerDir.z * goalDir.x > 0.0f) {
                    fn_1_4AC(&sideDir, &goalDir, &up);
                } else {
                    fn_1_4AC(&sideDir, &goalDir, &down);
                }
                fn_1_1384C(work, atan2f(sideDir.x, sideDir.z), 0.2f, 6.0f);
            } else {
                if (len < 110.0f && fn_1_47C(&dir, &goalDir) >= 0.9f) {
                    MgPlayerModeSet(work->player, MGPLAYER_MODE_PUNCH);
                }
                fn_1_1384C(work, atan2f(goalDir.x, goalDir.z), 1.0f / div[comDif], 7.0f);
            }
            return TRUE;
        }
    }
    if (crowd->num20 < crowd->num22) {
        s16 max = 0;
        s16 areaNo = -1;

        for (i = 0; i < M669_AREA_MAX; i++) {
            s32 num = crowd->areaNum[i];

            if (area->nearNo[i] == work->startNo || num > 3) {
                if (num > max || (num == max && (rand8() & 1))) {
                    max = num;
                    areaNo = i;
                }
            }
        }
        if (areaNo != -1) {
            HuVecF diff;

            fn_1_51C(&diff, (HuVecF *)&lbl_1_rodata_90[areaNo], &pos);
            fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
            return TRUE;
        }
    }
    {
        float min = 3.4028235e38f;
        M669_KID *goal = NULL;

        for (i = 0; i < M669_KID_MAX; i++) {
            M669_KID *kid = fn_1_4F98(i);

            if (kid->state != 2 && kid->state != 3) {
                HuVecF diff;
                float len;

                fn_1_51C(&diff, &kid->pos, &pos);
                len = fn_1_44C(&diff);
                if (len < min || (len == min && (rand8() & 1))) {
                    min = len;
                    goal = kid;
                }
            }
        }
        if (goal) {
            HuVecF diff;

            fn_1_51C(&diff, &goal->pos, &pos);
            fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
            return TRUE;
        }
    }
    {
        HuVecF diff;

        fn_1_51C(&diff, &center, &pos);
        fn_1_1384C(work, atan2f(diff.x, diff.z), 1.0f / (2.0f * div[comDif]), 7.0f);
    }
    return TRUE;
}
/* @@END@@ */
/* stubs: part 1 */
void *fn_1_1A8(int prio, u32 size, OMOBJ_FUNC func)
{
    return 0;
}

void fn_1_248(OMOBJ *obj, OMOBJ_FUNC func)
{
}

float fn_1_298(float x)
{
    return 0;
}

void fn_1_31C(HuVecF *vec, float x, float y, float z)
{
}

float fn_1_32C(HuVecF *vec)
{
    return 0;
}

float fn_1_44C(HuVecF *vec)
{
    return 0;
}

float fn_1_47C(HuVecF *a, HuVecF *b)
{
    return 0;
}

void fn_1_4AC(HuVecF *out, HuVecF *a, HuVecF *b)
{
}

void fn_1_4E4(HuVecF *out, HuVecF *a, HuVecF *b)
{
}

void fn_1_51C(HuVecF *out, HuVecF *a, HuVecF *b)
{
}

float fn_1_554(HuVecF *out, HuVecF *in)
{
    return 0;
}

void fn_1_734(HuVecF *out, HuVecF *in, float scale)
{
}

void fn_1_2504(M669_BOX *box, M669_SPHERE *sphere)
{
}

BOOL fn_1_27FC(M669_BOX *a, M669_BOX *b)
{
    return 0;
}

BOOL fn_1_286C(M669_SPHERE *a, HuVecF *moveA, M669_SPHERE *b, HuVecF *moveB, float max, float *time, HuVecF *hitPos)
{
    return 0;
}

float fn_1_2C24(M669_SPHERE *a, M669_SPHERE *b)
{
    return 0;
}

void fn_1_AAAC(OMOBJ *obj)
{
}

void fn_1_AD6C(OMOBJ *obj)
{
}

void fn_1_B1C0(OMOBJ *obj)
{
}

