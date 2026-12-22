/* The camera and its four motions */
#include "REL/mgmdecathlondll/mgmdecathlon.h"
#include "game/data.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "math.h"

#include "datadir_enum.h"

#define CAMERA_MOT_MAX 4

/* .bss comes out in reverse definition order */
HU3D_MOTIONID lbl_1_bss_A[CAMERA_MOT_MAX];
HU3D_MODELID lbl_1_bss_2[CAMERA_MOT_MAX];
s16 lbl_1_bss_0;

s32 lbl_1_data_0[CAMERA_MOT_MAX] = {
    DATANUM(DATA_mgmdecathlon, 0x1F),
    DATANUM(DATA_mgmdecathlon, 0x21),
    DATANUM(DATA_mgmdecathlon, 0x20),
    DATANUM(DATA_mgmdecathlon, 0x22),
};

/* MSL's __fpclassifyf (float.h) */
static inline s32 FpClassifyF(float value)
{
    switch (*(s32 *)&value & 0x7F800000) {
        case 0x7F800000:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 1;
            }
            return 2;
        case 0:
            if ((*(s32 *)&value & 0x7FFFFF) != 0) {
                return 5;
            }
            return 3;
    }
    return 4;
}

#define isnan(x) (FpClassifyF(x) == 1)
#define isinf(x) (FpClassifyF(x) == 2)

static void fn_1_1AC8(HU3D_MODELID modelId, HSF_TRACK *trackP, float curve, CAM_MOTION_WORK *work);

void fn_1_0(void)
{
    s16 i;

    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    for (i = 0; i < CAMERA_MOT_MAX; i++) {
        lbl_1_bss_A[i] = Hu3DMotionCreate(HuDataSelHeapReadNum(lbl_1_data_0[i], HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_2[i] = Hu3DModelCameraCreate(lbl_1_bss_A[i], HU3D_CAM0);
        Hu3DCameraMotionOff(lbl_1_bss_2[i]);
    }
    lbl_1_bss_0 = 0;
    Hu3DCameraMotionOn(lbl_1_bss_2[0], HU3D_CAM0);
}

void fn_1_184(void)
{
}

void fn_1_188(s16 no)
{
    s16 i;

    if (no < 0 || no >= CAMERA_MOT_MAX) {
        return;
    }
    if (lbl_1_bss_0 == no) {
        return;
    }
    for (i = 0; i < CAMERA_MOT_MAX; i++) {
        Hu3DCameraMotionOff(lbl_1_bss_2[i]);
    }
    fn_1_264(lbl_1_bss_2[no], HU3D_CAM0, 30.0f, 0);
    lbl_1_bss_0 = no;
    HuPrcVSleep();
}

/* game/hsfex.c's CamMotionEx2 and CamMotionEx, with a check of every interpolated value */
void fn_1_264(HU3D_MODELID modelId, s16 cameraBit, float maxTime, s16 mode)
{
    s16 i;
    HU3D_CAMERA *cameraP;
    for(i=0; i<HU3D_CAM_MAX; i++) {
        if(cameraBit & (1 << i)) {
            break;
        }
    }
    cameraP = &Hu3DCamera[i];
    fn_1_310(modelId, cameraBit, &cameraP->pos, &cameraP->up, &cameraP->target, maxTime, mode);
}

void fn_1_310(HU3D_MODELID modelId, s16 cameraBit, HuVecF *pos, HuVecF *up, HuVecF *target, float maxTime, s16 mode)
{
    HU3D_MODEL *modelP = &Hu3DData[modelId];
    HU3D_MOTION *motP = &Hu3DMotion[modelP->motId];
    HSF_DATA *hsf = modelP->hsf;
    HSF_DATA  *motHsf = motP->hsf;
    HSF_MOTION *hsfMotP = motHsf->motion;
    s16 j;
    s16 i;
    
    HSF_TRACK *trackP;
    HSF_TRACK *trackEnd;
    s16 cameraNo;
    HU3D_CAMERA *cameraP;
    float time;
    float motTime;
    float motMaxTime;
    float dist;
    float distMax;
    HuVecF diff;
    float p2[4];
    float p1[4];
    s16 stepNum;
    CAM_MOTION_WORK *workBegin;
    CAM_MOTION_WORK *work;
    HSF_OBJECT *objP;
    for(cameraNo=0; cameraNo<HU3D_CAM_MAX; cameraNo++) {
        if(cameraBit & (1 << cameraNo)) {
            break;
        }
    }
    cameraP = &Hu3DCamera[cameraNo];
    motMaxTime = hsfMotP->maxTime;
    stepNum = 1+(motMaxTime/6.0)+1;
    
    work = workBegin = HuMemDirectMallocNum(HEAP_HEAP, (stepNum+1)*sizeof(CAM_MOTION_WORK), HU_MEMNUM_OVL);
    work->time = 0;
    work->pos = *pos;
    work->target = *target;
    work->up = *up;
    work++;
    for(i=1, time=0; time<=motMaxTime; time += 6, work++, i++) {
        work->time = time;
        trackP = hsfMotP->track;
        trackEnd = &trackP[hsfMotP->numTracks];
        if(!(modelP->attr & HU3D_ATTR_CAMERA)) {
            for(; trackP<trackEnd; trackP++) {
                if(trackP->type == HSF_TRACK_TRANSFORM) {
                    objP = &hsf->object[trackP->target];
                    if(objP->type == HSF_OBJ_CAMERA) {
                        fn_1_1AC8(modelId, trackP, GetCurve(trackP, time), work);
                    }
                }
            }
        } else {
            for(; trackP<trackEnd; trackP++) {
                if(trackP->type == HSF_TRACK_TRANSFORM) {
                   if(trackP->index ==  HSF_OBJ_CAMERA) {
                       fn_1_1AC8(modelId, trackP, GetCurve(trackP, time), work);
                   }
                }
            }
        }
    }
    if(time != motMaxTime) {
        work->time = motMaxTime;
        trackP = hsfMotP->track;
        trackEnd = &trackP[hsfMotP->numTracks];
        if(!(modelP->attr & HU3D_ATTR_CAMERA)) {
            for(; trackP<trackEnd; trackP++) {
                if(trackP->type == HSF_TRACK_TRANSFORM) {
                    objP = &hsf->object[trackP->target];
                    if(objP->type == HSF_OBJ_CAMERA) {
                        fn_1_1AC8(modelId, trackP, GetCurve(trackP, motMaxTime), work);
                    }
                }
            }
        } else {
            for(; trackP<trackEnd; trackP++) {
                if(trackP->type == HSF_TRACK_TRANSFORM) {
                   if(trackP->index ==  HSF_OBJ_CAMERA) {
                       fn_1_1AC8(modelId, trackP, GetCurve(trackP, motMaxTime), work);
                   }
                }
            }
        }
        i++;
    }
    workBegin[0].fov = workBegin[1].fov;
    work = workBegin;
    work[0].dist = 0;
    for(time=distMax=0; time<i-1; time++, work++) {
        VECSubtract(&work[1].pos, &work[0].pos, &diff);
        work[1].dist = VECMag(&diff);
        distMax += work[1].dist;
    }
    work = workBegin;
    for(time=dist=0; time<i; time++, work++) {
        dist += work->dist;
        work->time = maxTime*(dist/distMax);
    }
    for(time=0; time<=maxTime; time++) {
        switch(mode) {
            case 0:
                motTime = time;
                break;
           
            case 1:
                motTime = maxTime*HuSin((time/maxTime)*90);
                break;
           
            case 2:
                motTime = maxTime*(1-HuCos((time/maxTime)*90));
                break;
        }
        for(work=workBegin, j=0; j<i; j++, work++) {
            if(work->time <= motTime && work[1].time > motTime) {
                break;
            }

        }
        if(j == i) {
            break;
        }
        if(j == 0) {
            p1[0] = -1;
        } else {
            p1[0] = work[-1].time;
        }
        p1[1] = work[0].time;
        if(j >= i-1) {
            p1[2] = 1+work[0].time;
        }
        p1[2] = work[1].time;
        if(j >= i-2) {
            p1[3] = 1+p1[2];
        } else {
            p1[3] = work[2].time;
        }
        if(j == 0) {
            p2[0] = work[0].pos.x;
        } else {
            p2[0] = work[-1].pos.x;
        }
        p2[1] = work[0].pos.x;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].pos.x;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].pos.x;
        }
        cameraP->pos.x = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->pos.x)) {
            cameraP->pos.x = p2[2];
        }
        if(isinf(cameraP->pos.x)) {
            cameraP->pos.x = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].pos.y;
        } else {
            p2[0] = work[-1].pos.y;
        }
        p2[1] = work[0].pos.y;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].pos.y;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].pos.y;
        }
        cameraP->pos.y = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->pos.y)) {
            cameraP->pos.y = p2[2];
        }
        if(isinf(cameraP->pos.y)) {
            cameraP->pos.y = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].pos.z;
        } else {
            p2[0] = work[-1].pos.z;
        }
        p2[1] = work[0].pos.z;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].pos.z;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].pos.z;
        }
        cameraP->pos.z = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->pos.z)) {
            cameraP->pos.z = p2[2];
        }
        if(isinf(cameraP->pos.z)) {
            cameraP->pos.z = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].target.x;
        } else {
            p2[0] = work[-1].target.x;
        }
        p2[1] = work[0].target.x;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].target.x;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].target.x;
        }
        cameraP->target.x = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->target.x)) {
            cameraP->target.x = p2[2];
        }
        if(isinf(cameraP->target.x)) {
            cameraP->target.x = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].target.y;
        } else {
            p2[0] = work[-1].target.y;
        }
        p2[1] = work[0].target.y;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].target.y;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].target.y;
        }
        cameraP->target.y = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->target.y)) {
            cameraP->target.y = p2[2];
        }
        if(isinf(cameraP->target.y)) {
            cameraP->target.y = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].target.z;
        } else {
            p2[0] = work[-1].target.z;
        }
        p2[1] = work[0].target.z;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].target.z;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].target.z;
        }
        cameraP->target.z = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->target.z)) {
            cameraP->target.z = p2[2];
        }
        if(isinf(cameraP->target.z)) {
            cameraP->target.z = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].up.x;
        } else {
            p2[0] = work[-1].up.x;
        }
        p2[1] = work[0].up.x;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].up.x;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].up.x;
        }
        cameraP->up.x = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->up.x)) {
            cameraP->up.x = p2[2];
        }
        if(isinf(cameraP->up.x)) {
            cameraP->up.x = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].up.y;
        } else {
            p2[0] = work[-1].up.y;
        }
        p2[1] = work[0].up.y;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].up.y;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].up.y;
        }
        cameraP->up.y = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->up.y)) {
            cameraP->up.y = p2[2];
        }
        if(isinf(cameraP->up.y)) {
            cameraP->up.y = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].up.z;
        } else {
            p2[0] = work[-1].up.z;
        }
        p2[1] = work[0].up.z;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].up.z;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].up.z;
        }
        cameraP->up.z = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->up.z)) {
            cameraP->up.z = p2[2];
        }
        if(isinf(cameraP->up.z)) {
            cameraP->up.z = p2[2];
        }
        if(j == 0) {
            p2[0] = work[0].fov;
        } else {
            p2[0] = work[-1].fov;
        }
        p2[1] = work[0].fov;
        if(j >= i-1) {
            p2[2] = p2[1];
        } else {
            p2[2] = work[1].fov;
        }
        if(j >= i-2) {
            p2[3] = p2[2];
        } else {
            p2[3] = work[2].fov;
        }
        cameraP->fov = InterpolateBMLine(p2, p1, motTime);
        if(isnan(cameraP->fov)) {
            cameraP->fov = p2[2];
        }
        if(isinf(cameraP->fov)) {
            cameraP->fov = p2[2];
        }
        HuPrcVSleep();
    }
    HuMemDirectFree(workBegin);
}

static void fn_1_1AC8(HU3D_MODELID modelId, HSF_TRACK *trackP, float curve, CAM_MOTION_WORK *work)
{
    HU3D_MODEL *modelP = &Hu3DData[modelId];
    Vec up;
    Vec dir;

    switch (trackP->channel) {
        case HSF_CHANNEL_POSX:
            work->pos.x = modelP->scale.x * (curve + modelP->pos.x);
            break;
            
        case HSF_CHANNEL_POSY:
            work->pos.y = modelP->scale.y * (curve + modelP->pos.y);
            break;
            
        case HSF_CHANNEL_POSZ:
            work->pos.z = modelP->scale.z * (curve + modelP->pos.z);
            break;
            
        case HSF_CHANNEL_TARGETX:
            work->target.x = modelP->scale.x * (curve + modelP->pos.x);
            break;
            
        case HSF_CHANNEL_TARGETY:
            work->target.y = modelP->scale.y * (curve + modelP->pos.y);
            break;
            
        case HSF_CHANNEL_TARGETZ:
            work->target.z = modelP->scale.z * (curve + modelP->pos.z);
            break;
        
        case HSF_CHANNEL_FOV:
            work->fov = curve;
            break;
            
        case HSF_CHANNEL_UPROT:
            VECSubtract(&work->pos, &work->target, &dir);
            VECNormalize(&dir, &dir);
            up.x = dir.x * dir.y * (1.0 - HuCos(curve)) - dir.z * HuSin(curve);
            up.y = dir.y * dir.y + (1.0f - dir.y * dir.y) * HuCos(curve);
            up.z = dir.y * dir.z * (1.0 - HuCos(curve)) + dir.x * HuSin(curve);
            VECNormalize(&up, &work->up);
            break;
    }
}
