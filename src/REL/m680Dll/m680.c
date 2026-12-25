/* Retail calls these unprototyped (no extsh on the s32 pan) */
#define HuAudFXPanning HuAudFXPanning_proto
#define HuAudFXPlayPan HuAudFXPlayPan_proto
/* called without a prototype in this file */
#define fn_1_BCBC fn_1_BCBC_proto
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudFXPlayPan
void HuAudFXPanning();
int HuAudFXPlayPan();
#include "REL/m680Dll/m680.h"
#include "math.h"

#include "datadir_enum.h"
#undef fn_1_BCBC
int fn_1_BCBC();

int mbPlayerRankGet(int playerNo);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

const u16 lbl_1_rodata_10[4] = { HU3D_CAM0, HU3D_CAM1, HU3D_CAM2, HU3D_CAM3 };

/* .bss comes out in reverse definition order */
OMOBJMAN *lbl_1_bss_8;
s32 lbl_1_bss_4;
OMOBJ *lbl_1_bss_0;

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_280,
    fn_1_308,
    fn_1_3C8,
    fn_1_42C,
    fn_1_15C0,
    fn_1_16E8,
    fn_1_17E4,
    fn_1_1974,
    fn_1_1978,
};

/* The grid's cell flags, [y][x] */
s32 lbl_1_data_28[15][14] = {
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1 },
    { -1, -1, -1, -1, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1 },
    { -1, -1, -1, -1, 0, -1, 0, -1, 0, 0, 0, -1, -1, -1 },
    { -1, -1, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 },
    { -1, -1, 0, 0, 0, 0, 0, -1, -1, 0, -1, -1, -1, -1 },
    { -1, -1, 0, 0, -1, -1, 0, -1, -1, 0, -1, -1, -1, -1 },
    { -1, -1, 0, 0, -1, -1, 0, 0, 0, 0, 0, -1, -1, -1 },
    { -1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1 },
    { -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
    { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};

s32 lbl_1_data_370[63] = {
    DATANUM(DATA_m680, 0x00), DATANUM(DATA_m680, 0x01), DATANUM(DATA_m680, 0x02), DATANUM(DATA_m680, 0x03),
    DATANUM(DATA_m680, 0x03), DATANUM(DATA_m680, 0x04), DATANUM(DATA_m680, 0x04), DATANUM(DATA_m680, 0x05),
    DATANUM(DATA_m680, 0x06), DATANUM(DATA_m680, 0x07), DATANUM(DATA_m680, 0x08), DATANUM(DATA_m680, 0x09),
    DATANUM(DATA_m680, 0x0A), DATANUM(DATA_m680, 0x0B), DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C),
    DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C),
    DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C), DATANUM(DATA_m680, 0x0C),
    DATANUM(DATA_m680, 0x0D), DATANUM(DATA_m680, 0x0D), DATANUM(DATA_m680, 0x0D), DATANUM(DATA_m680, 0x0D),
    DATANUM(DATA_m680, 0x0D), DATANUM(DATA_m680, 0x0E), DATANUM(DATA_m680, 0x0E), DATANUM(DATA_m680, 0x0E),
    DATANUM(DATA_m680, 0x0E), DATANUM(DATA_m680, 0x0E), DATANUM(DATA_m680, 0x0F), DATANUM(DATA_m680, 0x10),
    DATANUM(DATA_m680, 0x11), DATANUM(DATA_m680, 0x12), DATANUM(DATA_m680, 0x13), DATANUM(DATA_m680, 0x14),
    DATANUM(DATA_m680, 0x15), DATANUM(DATA_m680, 0x16), DATANUM(DATA_m680, 0x17), DATANUM(DATA_m680, 0x1B),
    DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B),
    DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B),
    DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B),
    DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x1B), DATANUM(DATA_m680, 0x18),
    DATANUM(DATA_m680, 0x19), DATANUM(DATA_m680, 0x1A), DATANUM(DATA_m680, 0x2B),
};

s32 lbl_1_data_46C[15] = {
    DATANUM(DATA_m680, 0x1C), DATANUM(DATA_m680, 0x1D), DATANUM(DATA_m680, 0x1E), DATANUM(DATA_m680, 0x1F),
    DATANUM(DATA_m680, 0x20), DATANUM(DATA_m680, 0x21), DATANUM(DATA_m680, 0x22), DATANUM(DATA_m680, 0x23),
    DATANUM(DATA_m680, 0x24), DATANUM(DATA_m680, 0x25), DATANUM(DATA_m680, 0x26), DATANUM(DATA_m680, 0x27),
    DATANUM(DATA_m680, 0x28), DATANUM(DATA_m680, 0x29), DATANUM(DATA_m680, 0x2A),
};


#define M680_MODEL_GET(work, no, mdlId)                                                                                \
    if ((work)->mdlId[no] < 0) {                                                                                       \
        mdlId = (work)->mdlId[no] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_370[no], HU_MEMNUM_OVL, HEAP_MODEL)); \
    }                                                                                                                  \
    else {                                                                                                             \
        mdlId = Hu3DModelLink((work)->mdlId[no]);                                                                      \
    }

#define M680_MOTION_SHIFT(mdlId, motId, attr)                                            \
    if ((motId) != Hu3DMotionIDGet(mdlId) && (motId) != Hu3DMotionShiftIDGet(mdlId)) {   \
        Hu3DMotionShiftSet(mdlId, motId, 0.0f, 5.0f, attr);                              \
    }

#define M680_NPC_MOVESET(work, npc)                  \
    (npc)->moveStart = (npc)->pos;                   \
    (npc)->moveEnd = (work)->cell[(npc)->x][(npc)->y].pos;

#define M680_NPC_LERP(npc, t)                                                                  \
    (npc)->pos.x = (npc)->moveEnd.x * (t) + (npc)->moveStart.x * (1.0f - (t));                \
    (npc)->pos.y = (npc)->moveEnd.y * (t) + (npc)->moveStart.y * (1.0f - (t));                \
    (npc)->pos.z = (npc)->moveEnd.z * (t) + (npc)->moveStart.z * (1.0f - (t));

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

void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;
    M680_WORK *work;
    M680_RANK rank[4];

    for (i = 0; i < 4; i++) {
        rank[i].playerNo = i;
        if (_CheckFlag(FLAG_INST_MG_MODE) || _CheckFlag(FLAG_BOARD_INIT)) {
            rank[i].rank = frandmod(4);
        }
        else {
            rank[i].rank = mbPlayerRankGet(i);
        }
    }
    fn_1_AB70(4, rank);
    lbl_1_bss_8 = omInitObjMan(10, 0x1000);
    omGameSysInit(lbl_1_bss_8);
    obj = omAddObjEx(lbl_1_bss_8, 0x65, 0, 0, -1, fn_1_1E2C);
    lbl_1_bss_0 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M680_WORK), HU_MEMNUM_OVL);
    work = obj->data;
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_8, 0x64, 1, 10, 0, fn_1_AD38);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M680_PLAYER), HU_MEMNUM_OVL);
        obj->work[0] = rank[i].playerNo;
        obj->work[1] = i;
    }
    Hu3DBGColorSet(0x3F, 0x3F, 0x3F);
    Hu3DNoSyncSet(1);
    fn_1_1D10(work);
    fn_1_19B4(work);
    fn_1_1B0C(work);
    fn_1_1BF8(work);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_280(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;

    work->timer = MgTimerCreate(0);
    MgTimerParamSet(work->timer, 600, 0, 0);
    MgTimerPosSet(work->timer, 525.0f, 64.0f);
    work->round = 0;
    work->playerNum = 0;
    MgSeqModeNext();
}

void fn_1_308(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 i;
    M680_PLAYER *player;

    switch (work->fadeInMode) {
        case 0:
            MgSeqModeChangeOff();
            work->time = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                fn_1_B844(player, i, 1);
            }
            work->fadeInMode++;
        case 1:
            work->time++;
            if (work->time >= 75) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_3C8(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;

    switch (work->startMode) {
        case 0:
            lbl_1_bss_4 = HuAudBGMPlay(84);
            work->startMode++;
            break;
    }
}

void fn_1_42C(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 num;
    M680_NODE *node;
    s32 i;
    M680_PLAYER *player;

    switch (work->mainMode) {
        case 0:
            fn_1_7434(work);
            work->unk5E76 = 0;
            work->unk5E78 = 0;
            work->round++;
            work->mainMode++;
        case 1:
            work->time = 0;
            work->mainMode++;
        case 2:
            work->time++;
            if (work->time >= 30) {
                work->mainMode = 10;
            }
            break;
        case 10:
            work->time = 0;
            for (i = 0; i < 10; i++) {
                Hu3DModelPosSet(work->npc[i].lidMdlId, 0.0f, 800.0f, 0.0f);
            }
            HuAudFXPlay(0x91A);
            work->mainMode++;
        case 11:
            work->time++;
            fn_1_9630(work, 0);
            if (work->time >= 30) {
                fn_1_9898(work, 0);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 12:
            work->time++;
            if (work->time >= 20) {
                HuAudFXPlay(0x91A);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 13:
            work->time++;
            fn_1_9630(work, 5);
            if (work->time >= 30) {
                fn_1_9898(work, 5);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 14:
            work->time++;
            if (work->time >= 20) {
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 15:
            work->time++;
            if (work->time >= 20) {
                work->mainMode = 20;
            }
            break;
        case 20:
            work->catchNum = 0;
            work->mainMode++;
            fn_1_95C0(work);
            fn_1_A388(&work->unk5DC4);
            for (i = 0; i < 10; i++) {
                work->npc[i].mode = 1;
            }
        case 21:
            if (work->unk5E76 >= 10) {
                work->mainMode = 30;
            }
            break;
        case 30:
            player = work->nodeHead->player;
            fn_1_B844(player, 4, 0);
            work->time = 0;
            work->mainMode++;
        case 31:
            work->time++;
            if (work->time >= 60) {
                fn_1_9580(work);
                work->mainMode = 40;
            }
            break;
        case 40:
            MgTimerParamSet(work->timer, 600, 0, 0);
            MgTimerRecordDispOn(work->timer);
            MgTimerModeOnSet(work->timer, 1);
            work->npcCur = fn_1_7730(work);
            fn_1_A7E8(work);
            Hu3DModelAttrReset(work->unk5E14, HU3D_ATTR_DISPOFF);
            player = work->nodeHead->player;
            omVibrate(player->playerNo, 20, 7, 3);
            if (player->comF) {
                fn_1_9400(work);
            }
            work->mainMode++;
            break;
        case 41:
            if (MgTimerDoneCheck(work->timer)) {
                Hu3DModelAttrSet(work->unk5E14, HU3D_ATTR_DISPOFF);
                work->mainMode = 50;
            }
            else if (fn_1_8CAC(work)) {
                MgTimerRecordDispOff(work->timer);
                Hu3DModelAttrSet(work->unk5E14, HU3D_ATTR_DISPOFF);
                work->mainMode = 50;
            }
            break;
        case 50:
            work->npcCur->mode = 100;
            player = work->nodeHead->player;
            fn_1_B844(player, 5, 0);
            work->mainMode++;
            break;
        case 51:
            if (work->npcCur->mode == 0) {
                work->mainMode++;
            }
            break;
        case 52:
            player = work->nodeHead->player;
            if (player->motId[0] == Hu3DMotionIDGet(player->mdlId)) {
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 53:
            work->time++;
            if (work->time >= 15) {
                player = work->nodeHead->player;
                CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 5.0f, 0);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 54:
            work->time++;
            if (work->time >= 15) {
                HuAudFXPlay(0x912);
                player = work->nodeHead->player;
                Hu3DModelHookReset(work->npcCur->hookMdlId);
                Hu3DModelHookSet(player->mdlId, CharModelItemHookGet(player->charNo, 4, 0), work->npcCur->lidMdlId);
                fn_1_BE08(fn_1_9BDC, work->npcCur);
                work->npcCur->unk7DC = 0;
                work->mainMode++;
            }
            break;
        case 55:
            player = work->nodeHead->player;
            if (Hu3DMotionEndCheck(player->mdlId)) {
                Hu3DModelHookObjReset(player->mdlId, CharModelItemHookGet(player->charNo, 4, 0));
                Hu3DModelHookSet(work->npcCur->hookMdlId, "hook_futa", work->npcCur->lidMdlId);
                Hu3DModelAttrSet(work->npcCur->lidMdlId, HU3D_ATTR_DISPOFF);
                if (work->npcCur->unk7D4 == 0) {
                    work->unk5E80 = 0;
                    work->mainMode = 70;
                }
                else {
                    work->unk5E80 = 1;
                    work->mainMode = 60;
                }
                fn_1_7724(work->npcCur);
            }
            break;
        case 60:
            work->time = 0;
            work->mainMode++;
        case 61:
            work->time++;
            if (work->time >= 30) {
                player = work->nodeHead->player;
                CharMotionShiftSet(player->charNo, player->motId[6], 0.0f, 5.0f, 0);
                fn_1_BE08(fn_1_9CA0, work->npcCur);
                work->npcCur->unk7D8 = 0;
                HuAudFXPlay(999);
                CharFXPlay(player->charNo, 0x243);
                Hu3DMotionShiftSet(work->npcCur->mdlId, work->npcCur->motId[5], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                work->catchNum++;
                work->mainMode++;
            }
            break;
        case 62:
            player = work->nodeHead->player;
            if (player->motId[6] == Hu3DMotionIDGet(player->mdlId)) {
                work->mainMode++;
            }
            break;
        case 63:
            player = work->nodeHead->player;
            if (Hu3DMotionEndCheck(player->mdlId)) {
                fn_1_76E8(work, 0);
                work->mainMode = 80;
            }
            break;
        case 70:
            HuAudFXPlay(0x913);
            fn_1_BE08(fn_1_9F18, work->npcCur);
            for (node = work->nodeHead->next; node; node = node->next) {
                player = node->player;
                fn_1_BCBC(player);
            }
            work->npcCur->unk7E0 = 0;
            work->time = 0;
            work->mainMode++;
        case 71:
            work->time++;
            if (work->time == 50) {
                HuAudFXPlay(0x914);
                fn_1_9D5C(&work->unk5E18);
            }
            if (work->time >= 60) {
                player = work->nodeHead->player;
                omVibrate(player->playerNo, 40, 20, 0);
                CharMotionShiftSet(player->charNo, player->motId[5], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionShiftSet(work->npcCur->mdlId, work->npcCur->motId[7], 0.0f, 5.0f, 0);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 72:
            work->time++;
            player = work->nodeHead->player;
            player->pos.y += 60.0f;
            player->pos.x -= 20.0f;
            player->pos.z += 10.0f;
            work->npcCur->pos.y += 60.0f;
            work->npcCur->pos.x += 20.0f;
            work->npcCur->pos.z += 10.0f;
            if (work->time >= 15) {
                for (node = work->nodeHead->next; node; node = node->next) {
                    player = node->player;
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 15.0f, HU3D_MOTATTR_LOOP);
                }
                player = work->nodeHead->player;
                Hu3DModelAttrSet(work->npcCur->mdlId, HU3D_ATTR_DISPOFF);
                work->npcCur->mode = 0;
                player->doneF = 1;
                work->rankPlayer[work->rankNum] = player->playerNo;
                work->rankNum++;
                CharModelAttrSet(player->charNo, HU3D_ATTR_DISPOFF);
                fn_1_76E8(work, 1);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 73:
            work->time++;
            if (work->time >= 15) {
                work->mainMode = 80;
            }
            break;
        case 80:
            num = 0;
            for (node = work->nodeHead; node; node = node->next) {
                num++;
            }
            work->playerNum = num;
            if (num == 1) {
                work->mainMode = 110;
            }
            else if (work->catchNum >= 5) {
                work->mainMode = 120;
            }
            else {
                work->mainMode = 90;
            }
            break;
        case 90:
            node = work->nodeHead;
            player = node->player;
            fn_1_B844(player, 4, 0);
            node = node->next;
            num = work->playerNum;
            for (i = 1; i < num; i++) {
                player = node->player;
                fn_1_B844(player, i, 0);
                node = node->next;
            }
            work->npcCur->mode = 300;
            work->mainMode++;
            break;
        case 91:
            if (work->npcCur->mode == 0) {
                Hu3DModelAttrSet(work->npcCur->mdlId, HU3D_ATTR_DISPOFF);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 92:
            work->time++;
            if (work->time >= 45) {
                if (work->unk5E80) {
                    HuAudFXPlay(0x915);
                    fn_1_BE08(fn_1_A0E4, work);
                    work->unk5E7C = 0;
                    work->time = 0;
                    work->mainMode++;
                }
                else {
                    work->mainMode = 40;
                }
            }
            break;
        case 93:
            work->time++;
            if (work->time >= 30) {
                if (work->catchNum >= 5) {
                    work->mainMode = 120;
                }
                else {
                    work->mainMode = 40;
                }
            }
            break;
        case 100:
            for (i = 0; i < 10; i++) {
                if (work->npc[i].doneF == 0) {
                    work->npc[i].mode = 200;
                }
            }
            fn_1_BE08(fn_1_8288, &work->unk5D40);
            work->unk5D40.mode = 0;
            work->time = 0;
            work->mainMode++;
            break;
        case 101:
            work->time++;
            if (work->time == 60) {
                HuAudFXPlay(0x915);
                fn_1_BE08(fn_1_A234, work);
                work->unk5E7C = 0;
                for (i = 0; i < 5; i++) {
                    Hu3DModelAttrReset(work->unk5E6C[i], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(work->unk5E6C[i], HU3D_MOTATTR_LOOP);
                    Hu3DMotionTimeSet(work->unk5E6C[i], 0.0f);
                }
            }
            for (i = 0; i < 10; i++) {
                if (work->npc[i].mode != 0) {
                    break;
                }
            }
            if (i == 10) {
                Hu3DModelAttrSet(work->mdlId[5], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId[6], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId[3], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->mdlId[4], HU3D_ATTR_DISPOFF);
                if (work->time < 60) {
                    HuAudFXPlay(0x915);
                    fn_1_BE08(fn_1_A234, work);
                    work->unk5E7C = 0;
                    for (i = 0; i < 5; i++) {
                        Hu3DModelAttrReset(work->unk5E6C[i], HU3D_MOTATTR_PAUSE);
                        Hu3DModelAttrSet(work->unk5E6C[i], HU3D_MOTATTR_LOOP);
                        Hu3DMotionTimeSet(work->unk5E6C[i], 0.0f);
                    }
                }
                fn_1_6904(work);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 102:
            if (work->unk5E7C >= 240) {
                fn_1_99B4(&work->anim[0], 15, 0);
                work->unk5E76 = 0;
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 103:
            work->time++;
            if (work->time >= 15) {
                fn_1_99B4(&work->anim[1], 10, 0);
                work->mainMode++;
            }
            break;
        case 104:
            work->time++;
            if (work->time >= 12) {
                num = 9 - work->unk5E76;
                work->npc[num].mode = 400;
                Hu3DModelAttrReset(work->npc[num].mdlId, HU3D_ATTR_DISPOFF);
                work->unk5E76++;
                work->time = 0;
                if (work->unk5E76 >= 10) {
                    work->mainMode++;
                }
            }
            break;
        case 105:
            if (work->time < 31) {
                work->time++;
            }
            if (work->time == 30) {
                fn_1_99B4(&work->anim[0], 15, 1);
            }
            if (work->npc[0].mode == 0) {
                fn_1_99B4(&work->anim[1], 10, 1);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 106:
            work->time++;
            if (work->time >= 15) {
                Hu3DModelAttrReset(work->mdlId[5], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->mdlId[6], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(work->mdlId[3], HU3D_ATTR_DISPOFF);
                Hu3DModelAttrReset(work->mdlId[4], HU3D_ATTR_DISPOFF);
                fn_1_99B4(&work->anim[2], 10, 0);
                work->time = 0;
                work->unk5E76 = 0;
                work->mainMode++;
            }
            break;
        case 107:
            work->time++;
            if (work->time >= 12) {
                num = 9 - work->unk5E76;
                work->npc[num].mode = 500;
                work->unk5E76++;
                work->time = 0;
                if (work->unk5E76 >= 10) {
                    work->mainMode++;
                }
            }
            break;
        case 108:
            if (work->time < 25) {
                work->time++;
            }
            if (work->time == 24) {
                fn_1_99B4(&work->anim[2], 10, 1);
            }
            for (i = 0; i < 10; i++) {
                if (work->npc[i].mode != 0) {
                    break;
                }
            }
            if (i == 10) {
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 109:
            work->time++;
            if (work->time >= 60) {
                work->mainMode = 0;
            }
            break;
        case 110:
            MgSeqModeNext();
            break;
        case 120:
            node = work->nodeHead;
            player = node->player;
            fn_1_B844(player, 0, 0);
            node = node->next;
            num = work->playerNum;
            for (i = 1; i < num; i++) {
                player = node->player;
                fn_1_B844(player, i, 0);
                node = node->next;
            }
            work->npcCur->mode = 300;
            work->mainMode++;
            break;
        case 121:
            if (work->npcCur->mode == 0) {
                Hu3DModelAttrSet(work->npcCur->mdlId, HU3D_ATTR_DISPOFF);
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 122:
            work->time++;
            if (work->time >= 30) {
                HuAudFXPlay(0x915);
                fn_1_BE08(fn_1_A0E4, work);
                work->unk5E7C = 0;
                work->time = 0;
                work->mainMode++;
            }
            break;
        case 123:
            work->time++;
            if (work->time >= 90) {
                if (work->round >= 3) {
                    work->mainMode = 110;
                }
                else {
                    work->mainMode = 100;
                }
            }
            break;
    }
}

void fn_1_15C0(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 i;
    M680_PLAYER *player;
    s32 rank;

    switch (work->finishMode) {
        case 0:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->doneF) {
                    GWMgCoinBonusSet(player->playerNo, 0);
                }
            }
            rank = 1;
            for (i = work->rankNum - 1; i >= 0; i--) {
                GWMgCoinBonusSet(work->rankPlayer[i], rank);
                rank++;
            }
            HuAudSStreamFadeOut(lbl_1_bss_4, 100);
            work->finishMode++;
            break;
        case 1:
            break;
    }
}

void fn_1_16E8(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 i;
    M680_PLAYER *player;

    switch (work->preWinnerMode) {
        case 0:
            MgSeqModeChangeOff();
            work->doneNum = 0;
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->doneF) {
                    fn_1_BAF8(player);
                }
            }
            work->preWinnerMode++;
            break;
        case 1:
            if (work->doneNum == work->playerNum) {
                work->time = 0;
                work->preWinnerMode++;
            }
            break;
        case 2:
            work->time++;
            if (work->time >= 5) {
                MgSeqModeNext();
            }
            break;
    }
}

void fn_1_17E4(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 i;
    M680_PLAYER *player;

    switch (work->winnerMode) {
        case 0:
            for (i = 0; i < 4; i++) {
                player = work->player[i];
                if (!player->doneF) {
                    CharMotionShiftSet(player->charNo, player->motId[7], 0.0f, 5.0f, 0);
                }
            }
            for (i = 0; i < 10; i++) {
                if (!work->npc[i].doneF) {
                    Hu3DMotionShiftSet(work->npc[i].mdlId, work->npc[i].motId[5], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                    fn_1_BE08(fn_1_9BDC, &work->npc[i]);
                    work->npc[i].unk7DC = 0;
                }
            }
            HuAudJinglePlay(67);
            work->time = 0;
            work->winnerMode++;
            break;
        case 1:
            work->time++;
            fn_1_9754(work);
            if (work->time >= 30) {
                work->winnerMode++;
            }
            break;
        case 2:
            break;
    }
}

void fn_1_1974(s16 mode, s16 frameNo) { }

void fn_1_1978(s16 mode, s16 frameNo)
{
    M680_WORK *work = lbl_1_bss_0->data;

    MgTimerKill(work->timer);
}

void fn_1_19B4(M680_WORK *work)
{
    HuVecF pos = { 0.0f, 766.39f, 2312.93f };
    HuVecF target = { 0.0f, -165.4f, -42.98f };
    HuVecF dir;
    HuVecF camUp;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };

    Hu3DCameraCreate(lbl_1_rodata_10[0]);
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[0], 45.0f, 20.0f, 20000.0f, 1.2f);
    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], pos.x, pos.y, pos.z, camUp.x, camUp.y, camUp.z, target.x, target.y, target.z);
}

void fn_1_1B0C(M680_WORK *work)
{
    HuVecF pos = { 0.0f, 2000.0f, 8000.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    HuVecF dir;
    HU3D_LIGHTID lightId;

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    Hu3DLighInit();
    lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, 0xAF, 0xAF, 0xAF);
    Hu3DAmbColorSet(1.0f, 1.0f, 1.0f);
    Hu3DGLightStaticSet(lightId, TRUE);
    Hu3DGLightInfinitytSet(lightId);
}

void fn_1_1BF8(M680_WORK *work)
{
    HuVecF camUp;
    HuVecF dir;
    HuVecF side;
    HuVecF up = { 0.0f, 1.0f, 0.0f };
    HuVecF pos = { 0.0f, 2000.0f, 1000.0f };
    HuVecF target = { 0.0f, 0.0f, 1000.1f };

    PSVECSubtract(&target, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&up, &dir, &side);
    PSVECNormalize(&side, &side);
    PSVECCrossProduct(&dir, &side, &camUp);
    PSVECNormalize(&camUp, &camUp);
    Hu3DShadowCreate(45.0f, 20.0f, 20000.0f);
    Hu3DShadowPosSet(&pos, &camUp, &target);
    Hu3DShadowColSet(0x2F, 0x1F, 0x4F);
}

void fn_1_1D10(M680_WORK *work)
{
    s32 i;

    for (i = 0; i < 63; i++) {
        work->mdlId[i] = -1;
    }
    for (i = 0; i < 15; i++) {
        work->motId[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        work->player[i] = NULL;
    }
    work->nightF = GWMgTimeGet() == 1;
    work->mainMode = 0;
    work->fadeInMode = 0;
    work->startMode = 0;
    work->preWinnerMode = 0;
    work->finishMode = 0;
    work->winnerMode = 0;
    work->pad.btnDown = work->pad.btnPrev = work->pad.btn = 0;
    for (i = 0; i < 4; i++) {
        work->rankPlayer[i] = -1;
    }
    work->rankNum = 0;
}

void fn_1_1E2C(OMOBJ *obj)
{
    M680_WORK *work = lbl_1_bss_0->data;

    fn_1_65FC(work);
    fn_1_33D0(work);
    fn_1_1EEC(work);
    fn_1_7788(work);
    fn_1_6624(work);
    fn_1_BD64();
    obj->objFunc = fn_1_1EA4;
}

void fn_1_1EA4(OMOBJ *obj)
{
    M680_WORK *work = lbl_1_bss_0->data;

    fn_1_390C(work);
    fn_1_8AAC(work);
    fn_1_BEFC();
}

void fn_1_1EEC(M680_WORK *work)
{
    HU3D_MODELID mdlId;
    s32 i;
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 num;

    M680_MODEL_GET(work, 42, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 0, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 1, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 41, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    M680_MODEL_GET(work, 2, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    M680_MODEL_GET(work, 3, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 4, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    M680_MODEL_GET(work, 5, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 6, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowMapSet(mdlId);
    M680_MODEL_GET(work, 7, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 8, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 9, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    work->unk5E28.mdlId = mdlId;
    work->unk5E28.flag = 0;
    M680_MODEL_GET(work, 11, mdlId);
    work->anim[2].mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 10, mdlId);
    work->anim[1].mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 12, mdlId);
    work->anim[0].mdlId = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 13, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 62, mdlId);
    work->unk5E14 = mdlId;
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelScaleSet(mdlId, 0.6f, 0.6f, 0.6f);
    hsf = Hu3DData[mdlId].hsf;
    material = hsf->material;
    num = hsf->materialNum;
    for (i = 0; i < num; i++, material++) {
        material->color[0] = 0xFF;
        material->color[1] = 0xEF;
        material->color[2] = 0xEF;
    }
    M680_MODEL_GET(work, 36, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 37, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 263.0781f, -772.693f);
    Hu3DModelRotSet(mdlId, 0.0f, -30.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 5; i++) {
        M680_MODEL_GET(work, 38, mdlId);
        work->unk5E6C[i] = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 0);
        Hu3DModelPosSet(mdlId, 230.0f - 115.0f * i, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    }
    M680_MODEL_GET(work, 59, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 61, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 6);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 60, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        M680_MODEL_GET(work, 34, mdlId);
        work->unk5E18.mdlId[i] = mdlId;
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 6);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    }
}

void fn_1_33D0(M680_WORK *work)
{
    s32 i;
    HU3D_MODELID mdlId;
    s32 j;
    HU3D_MOTIONID motId;
    s16 motNo[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

    work->unk5E76 = 10;
    work->unk5E78 = 0;
    for (i = 0; i < 10; i++) {
        work->npc[i].pos.x = 0.0f;
        work->npc[i].pos.y = 0.0f;
        work->npc[i].pos.z = 0.0f;
        work->npc[i].rot.x = 0.0f;
        work->npc[i].rot.y = 0.0f;
        work->npc[i].rot.z = 0.0f;
        work->npc[i].rotY = 0.0f;
        M680_MODEL_GET(work, i + 43, mdlId);
        for (j = 0; j < 8; j++) {
            if (work->motId[motNo[j]] < 0) {
                motId = work->motId[motNo[j]] = Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(lbl_1_data_46C[motNo[j]], HU_MEMNUM_OVL, HEAP_MODEL));
            }
            else {
                motId = work->motId[motNo[j]];
            }
            work->npc[i].motId[j] = motId;
        }
        Hu3DMotionSet(mdlId, work->npc[i].motId[0]);
        work->npc[i].mdlId = mdlId;
        Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSetV(mdlId, &work->npc[i].pos);
        Hu3DModelRotSetV(mdlId, &work->npc[i].rot);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelShadowSet(mdlId);
        fn_1_395C(&work->npc[i]);
        M680_MODEL_GET(work, i + 24, mdlId);
        work->npc[i].hookMdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelHookSet(work->npc[i].mdlId, "itemhook_R", mdlId);
        M680_MODEL_GET(work, i + 14, mdlId);
        work->npc[i].lidMdlId = mdlId;
        Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
        Hu3DModelLayerSet(mdlId, 3);
        Hu3DModelPosSet(mdlId, 0.0f, 800.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelHookSet(work->npc[i].hookMdlId, "hook_futa", mdlId);
    }
    fn_1_73EC(work);
}

void fn_1_390C(M680_WORK *work)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        fn_1_39D0(&work->npc[i]);
    }
}

void fn_1_395C(M680_NPC *npc)
{
    npc->mode = 0;
    Hu3DMotionTimeSet(npc->mdlId, 12.0f * (s32)frandmod(5));
}

void fn_1_39D0(M680_NPC *npc)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 x;
    s32 y;
    float t;

    switch (npc->mode) {
        case 0:
            break;
        case 1:
            work->unk5E28.flag = 0;
            npc->count = 0;
            npc->unk7BC = 5;
            npc->mode++;
        case 2:
            x = npc->x;
            y = npc->y;
            if (fn_1_62FC(npc)) {
                Hu3DMotionShiftSet(npc->mdlId, npc->motId[4], 0.0f, 5.0f, 0);
                work->cell[npc->x][npc->y].flag = 1;
                M680_NPC_MOVESET(work, npc);
                npc->time = 0;
                npc->mode = 40;
                break;
            }
            work->cell[npc->x][npc->y].flag = 0;
            fn_1_6B38(npc);
            work->cell[npc->x][npc->y].flag = 1;
            if (npc->x == x && npc->y == y) {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            }
            else {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            }
            M680_NPC_MOVESET(work, npc);
            npc->time = 0;
            npc->mode++;
        case 3:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->count++;
                if (npc->count >= 20) {
                    npc->mode++;
                }
                else if (npc->x == 9 && npc->y == 7 && npc->count < 12) {
                    if (work->unk5E28.flag == 0 && work->cell[10][7].flag == 0 && work->cell[10][8].flag == 0) {
                        work->cell[10][7].flag = 1;
                        work->unk5E28.flag = 1;
                        npc->mode = 20;
                    }
                    else {
                        npc->mode = 2;
                    }
                }
                else {
                    npc->mode = 2;
                }
            }
            break;
        case 4:
            if (npc->unk7BC >= 5) {
                npc->pathNum = fn_1_7140(npc);
            }
            else {
                npc->pathNum = fn_1_6DCC(npc);
            }
            if (npc->pathNum > 0) {
                if (npc->pathNum == 1) {
                    npc->mode = 9;
                    break;
                }
                npc->unk7BC = 0;
                npc->pathNo = 0;
                npc->mode++;
            }
            else {
                npc->mode = 7;
                break;
            }
        case 5:
            if (fn_1_70BC(npc) < 0) {
                npc->mode = 7;
                break;
            }
            work->cell[npc->x][npc->y].flag = 0;
            npc->rotY = 90.0f * npc->path[npc->pathNo].dir;
            npc->pathNo++;
            npc->x = npc->path[npc->pathNo].x;
            npc->y = npc->path[npc->pathNo].y;
            work->cell[npc->x][npc->y].flag = 1;
            M680_NPC_MOVESET(work, npc);
            npc->time = 0;
            npc->mode++;
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
        case 6:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                if (npc->x == npc->homeX && npc->y == npc->homeY) {
                    npc->mode = 9;
                }
                else if (work->unk5E78) {
                    work->unk5E78 = 0;
                    npc->mode = 4;
                }
                else if (npc->pathNo == npc->pathNum - 1) {
                    npc->mode = 4;
                }
                else {
                    npc->mode = 5;
                }
            }
            break;
        case 7:
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            npc->unk7BC++;
            npc->time = 0;
            npc->mode++;
        case 8:
            npc->time++;
            if (npc->time >= 11) {
                npc->mode = 4;
            }
            break;
        case 9:
            work->unk5E76++;
            if (work->unk5E76 == 9) {
                work->unk5E78 = 1;
            }
            npc->rotY = 0.0f;
            npc->mode++;
        case 10:
            if (npc->rot.y > -1.0f && npc->rot.y < 1.0f) {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
                npc->mode = 0;
            }
            break;
        case 20:
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            npc->time = 0;
            npc->dir = 1;
            npc->rotY = 90.0f * npc->dir;
            fn_1_A5F4(&work->unk5E28, 0);
            npc->time = 0;
            npc->mode++;
        case 21:
            npc->time++;
            if (npc->time >= 12) {
                npc->count++;
                npc->mode++;
            }
            break;
        case 22:
            work->cell[npc->x][npc->y].flag = 0;
            npc->x = 10;
            npc->y = 7;
            npc->unk7BC = 0;
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            M680_NPC_MOVESET(work, npc);
            npc->time = 0;
            npc->mode++;
        case 23:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->count++;
                npc->mode++;
            }
            break;
        case 24:
            npc->x = 11;
            npc->y = 7;
            npc->dir = 1;
            M680_NPC_MOVESET(work, npc);
            npc->time = 0;
            npc->mode++;
        case 25:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->count++;
                npc->mode++;
            }
            break;
        case 26:
            npc->x = 12;
            npc->y = 7;
            M680_NPC_MOVESET(work, npc);
            fn_1_A5F4(&work->unk5E28, 1);
            npc->time = 0;
            npc->mode++;
            break;
        case 27:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->count++;
                npc->mode++;
            }
            break;
        case 28:
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            npc->dir = 3;
            npc->rotY = 270.0f;
            npc->rot.y = npc->rotY;
            npc->time = 0;
            npc->mode++;
        case 29:
            npc->time++;
            if (npc->time >= 12) {
                npc->count++;
                if (work->cell[10][7].flag == 0) {
                    work->cell[10][7].flag = 1;
                    npc->mode++;
                }
                else {
                    npc->mode = 28;
                }
            }
            break;
        case 30:
            npc->x = 10;
            npc->y = 7;
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            M680_NPC_MOVESET(work, npc);
            fn_1_A5F4(&work->unk5E28, 0);
            npc->time = 0;
            npc->mode++;
        case 31:
            npc->time++;
            t = npc->time / 24.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 24) {
                npc->count += 2;
                npc->mode++;
            }
            break;
        case 32:
            if (work->cell[9][7].flag == 0 && work->cell[10][8].flag == 0) {
                if ((s32)frandmod(2) == 0) {
                    npc->x = 9;
                    npc->y = 7;
                    npc->dir = 3;
                }
                else {
                    npc->x = 10;
                    npc->y = 8;
                    npc->dir = 0;
                }
            }
            else if (work->cell[9][7].flag == 0) {
                npc->x = 9;
                npc->y = 7;
                npc->dir = 3;
            }
            else if (work->cell[10][8].flag == 0) {
                npc->x = 10;
                npc->y = 8;
                npc->dir = 0;
            }
            else {
                npc->mode = 34;
                break;
            }
            work->cell[npc->x][npc->y].flag = 1;
            if (npc->x == 10 && npc->y == 7) {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            }
            else {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            }
            M680_NPC_MOVESET(work, npc);
            npc->rotY = 90.0f * npc->dir;
            npc->time = 0;
            npc->mode++;
        case 33:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                fn_1_A5F4(&work->unk5E28, 1);
                npc->count++;
                npc->mode = 2;
            }
            break;
        case 34:
            npc->time = 0;
            npc->mode++;
        case 35:
            npc->time++;
            if (npc->time >= 11) {
                npc->count++;
                npc->mode = 32;
            }
            break;
        case 40:
            npc->time++;
            t = npc->time / 29.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 29) {
                fn_1_646C(npc);
                Hu3DModelAttrSet(npc->mdlId, HU3D_MOTATTR_PAUSE);
                npc->time = 0;
                npc->mode++;
            }
            break;
        case 41:
            npc->time++;
            if (npc->time >= 24) {
                Hu3DModelAttrReset(npc->mdlId, HU3D_MOTATTR_PAUSE);
                npc->time = 0;
                npc->mode++;
            }
            break;
        case 42:
            npc->time++;
            if (npc->time >= 30) {
                npc->count += 7;
                npc->mode = 2;
            }
            break;
        case 100:
            npc->homeX = 7;
            npc->homeY = 13;
            work->cell[npc->x][npc->y].flag = 0;
            npc->pathNum = fn_1_6DCC(npc);
            npc->pathNo = 0;
            npc->mode++;
        case 101:
            npc->rotY = 90.0f * npc->path[npc->pathNo].dir;
            npc->pathNo++;
            npc->x = npc->path[npc->pathNo].x;
            npc->y = npc->path[npc->pathNo].y;
            M680_NPC_MOVESET(work, npc);
            npc->time = 0;
            npc->mode++;
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
        case 102:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                if (npc->x == npc->homeX && npc->y == npc->homeY) {
                    npc->mode++;
                }
                else {
                    npc->mode = 101;
                }
            }
            break;
        case 103:
            npc->rotY = -90.0f;
            npc->mode++;
        case 104:
            if (npc->rot.y > -91.0f && npc->rot.y < -89.0f) {
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[6], 0);
                npc->mode = 0;
            }
            break;
        case 200:
            npc->mode++;
        case 201:
            if (npc->y < 12 && work->cell[npc->x][npc->y + 1].flag == 0) {
                work->cell[npc->x][npc->y].flag = 0;
                npc->y++;
                work->cell[npc->x][npc->y].flag = 1;
                M680_NPC_MOVESET(work, npc);
                npc->rotY = 0.0f;
                npc->time = 0;
                npc->mode++;
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            }
            else if (npc->x < 12 && work->cell[npc->x + 1][npc->y].flag == 0) {
                work->cell[npc->x][npc->y].flag = 0;
                npc->x++;
                work->cell[npc->x][npc->y].flag = 1;
                M680_NPC_MOVESET(work, npc);
                npc->rotY = 90.0f;
                npc->time = 0;
                npc->mode++;
                M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
            }
            else {
                npc->mode = 203;
                break;
            }
        case 202:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                if (npc->x == 12 && npc->y == 12) {
                    npc->mode = 205;
                }
                else {
                    npc->mode = 201;
                }
            }
            break;
        case 203:
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[0], HU3D_MOTATTR_LOOP);
            npc->time = 0;
            npc->mode++;
        case 204:
            npc->time++;
            if (npc->time >= 11) {
                npc->mode = 201;
            }
            break;
        case 205:
            work->cell[npc->x][npc->y].flag = 0;
            npc->mode = 0;
            break;
        case 300:
            npc->x++;
            M680_NPC_MOVESET(work, npc);
            npc->rotY = 90.0f;
            npc->time = 0;
            npc->mode++;
            M680_MOTION_SHIFT(npc->mdlId, npc->motId[2], HU3D_MOTATTR_LOOP);
        case 301:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                if (npc->x == 12) {
                    npc->mode = 0;
                }
                else {
                    npc->mode = 300;
                }
            }
            break;
        case 400:
            npc->pos.x = 570.37006f;
            npc->pos.y = 225.41634f;
            npc->pos.z = -852.6945f;
            npc->moveStart = npc->pos;
            npc->moveEnd.x = 570.37006f;
            npc->moveEnd.y = 225.41634f;
            npc->moveEnd.z = -286.39212f;
            npc->rotY = 0.0f;
            npc->rot.y = 0.0f;
            npc->time = 0;
            npc->mode++;
        case 401:
            npc->time++;
            t = npc->time / 48.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 48) {
                npc->mode++;
            }
            break;
        case 402:
            npc->moveStart = npc->pos;
            npc->moveEnd.x = -548.4001f;
            npc->moveEnd.y = 225.41634f;
            npc->moveEnd.z = -286.39212f;
            npc->rotY = -90.0f;
            npc->time = 0;
            npc->mode++;
        case 403:
            npc->time++;
            t = npc->time / 96.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 96) {
                Hu3DModelAttrSet(npc->mdlId, HU3D_ATTR_DISPOFF);
                npc->mode++;
            }
            break;
        case 404:
            npc->mode = 0;
            break;
        case 500:
            npc->pos.x = -548.4001f;
            npc->pos.y = 0.0f;
            npc->pos.z = -286.39212f;
            npc->moveStart = npc->pos;
            npc->moveEnd.x = -412.5f;
            npc->moveEnd.y = 0.0f;
            npc->moveEnd.z = -286.775f;
            npc->rotY = 90.0f;
            npc->rot.y = 90.0f;
            Hu3DModelAttrReset(npc->mdlId, HU3D_ATTR_DISPOFF);
            npc->time = 0;
            npc->mode++;
            break;
        case 501:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->mode++;
            }
            break;
        case 502:
            npc->moveStart = npc->pos;
            npc->moveEnd.x = -412.5f;
            npc->moveEnd.y = 0.0f;
            npc->moveEnd.z = -46.27499f;
            npc->time = 0;
            npc->rotY = 0.0f;
            npc->mode++;
        case 503:
            npc->time++;
            t = npc->time / 12.0f;
            M680_NPC_LERP(npc, t);
            if (npc->time >= 12) {
                npc->x = 3;
                npc->y = 4;
                npc->dir = 0;
                npc->unk7BC = 0;
                work->cell[npc->x][npc->y].flag = 1;
                npc->mode = 4;
            }
            break;
    }
    fn_1_613C(npc);
    Hu3DModelPosSetV(npc->mdlId, &npc->pos);
    Hu3DModelRotSetV(npc->mdlId, &npc->rot);
}

/* .bss comes out in reverse definition order */

void fn_1_613C(M680_NPC *unit)
{
    float diff;

    while (unit->rotY > 180.0f) {
        unit->rotY -= 360.0f;
    }
    while (unit->rotY < -180.0f) {
        unit->rotY += 360.0f;
    }
    while (unit->rot.y > 180.0f) {
        unit->rot.y -= 360.0f;
    }
    while (unit->rot.y < -180.0f) {
        unit->rot.y += 360.0f;
    }
    diff = unit->rotY - unit->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        if (diff > 15.0f) {
            diff = 15.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -15.0f) {
            diff = -15.0f;
        }
    }
    unit->rot.y += diff;
}

s32 fn_1_62FC(M680_NPC *unit)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 x;
    s32 y;
    s32 dirX[4] = { 0, 1, 0, -1 };
    s32 dirY[4] = { 1, 0, -1, 0 };

    if (unit->count < 15 && unit->unk7BC == 3) {
        x = unit->x + dirX[unit->dir];
        y = unit->y + dirY[unit->dir];
        if (work->cell[x][y].flag == 0 && (s32)frandmod(100) < 30) {
            unit->x = x;
            unit->y = y;
            unit->rotY = 90.0f * unit->dir;
            unit->unk7BC++;
            return 1;
        }
    }
    return 0;
}

void fn_1_646C(M680_NPC *unit)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 x;
    s32 y;
    s32 dirX[4] = { 0, 1, 0, -1 };
    s32 dirY[4] = { 1, 0, -1, 0 };

    x = unit->x - dirX[unit->dir];
    y = unit->y - dirY[unit->dir];
    work->cell[x][y].flag = 0;
}

void fn_1_6538(M680_PLAYER *player, s32 idx)
{
    M680_WORK *work;

    work = lbl_1_bss_0->data;
    work->player[idx] = player;
    player->pos.x = (100.0f + (-150.0f * idx)) - 700.0f;
    player->pos.y = 0.0f;
    player->pos.z = 1350.0f;
    player->angle = 180.0f;
    player->rot.y = 180.0f;
}

void fn_1_65FC(M680_WORK *work)
{
    fn_1_765C(work);
}

void fn_1_6624(M680_WORK *work)
{
    s32 i;
    s32 j;

    for (i = 0; i < 14; i++) {
        for (j = 0; j < 15; j++) {
            work->cell[i][j].pos.x = 137.5f * (i - 1) - 687.5f;
            work->cell[i][j].pos.y = 0.0f;
            work->cell[i][j].pos.z = 137.5f * (j - 1) - 458.775f;
            work->cell[i][j].flag = lbl_1_data_28[j][i];
        }
    }
    work->cell[7][8].pos.y = 3.59992f;
    work->cell[7][9].pos.y = 3.59992f;
    work->cell[8][8].pos.y = 3.59992f;
    work->cell[8][9].pos.y = 3.59992f;
    work->cell[11][7].pos.y = 22.0f;
    for (i = 0; i < 10; i++) {
        work->npc[i].x = (i % 5) * 2 + 2;
        work->npc[i].y = (i / 5) * 2 + 9;
        work->npc[i].dir = 0;
        work->npc[i].unk7BC = 5;
        work->npc[i].pos = work->cell[work->npc[i].x][work->npc[i].y].pos;
        work->cell[work->npc[i].x][work->npc[i].y].flag = 1;
        work->npc[i].homeX = work->npc[i].x;
        work->npc[i].homeY = work->npc[i].y;
    }
}

void fn_1_6904(M680_WORK *work)
{
    s32 i;
    HSF_DATA *hsf;
    HSF_MATERIAL *material;

    for (i = 0; i < 10; i++) {
        work->npc[i].homeX = (i % 5) * 2 + 2;
        work->npc[i].homeY = (i / 5) * 2 + 9;
        Hu3DModelAttrReset(work->npc[i].lidMdlId, HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(work->npc[i].lidMdlId, 0.0f, 800.0f, 0.0f);
        if (i == 3) {
            Hu3DMotionTimeSet(work->npc[i].mdlId, 12.0f);
        }
        else {
            Hu3DMotionTimeSet(work->npc[i].mdlId, 0.0f);
        }
        Hu3DMotionTimeSet(work->npc[i].hookMdlId, 0.0f);
        Hu3DModelScaleSet(work->npc[i].lidMdlId, 1.0f, 1.0f, 1.0f);
        if (i < 5) {
            hsf = Hu3DData[work->npc[i].hookMdlId].hsf;
            material = hsf->material;
            material += 2;
            material->color[0] = 27;
            material->color[1] = 149;
            material->color[2] = 206;
        }
    }
}

void fn_1_6AE0(HuVecF *pos, M680_STEP *step)
{
    M680_WORK *work;

    work = lbl_1_bss_0->data;
    *pos = work->cell[step->x][step->y].pos;
}

void fn_1_6B38(M680_NPC *unit)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 num;
    s32 dir;
    s32 i;
    s32 x;
    s32 y;
    s32 dirX[4] = { 0, 1, 0, -1 };
    s32 dirY[4] = { 1, 0, -1, 0 };
    s32 dirList[4];

    num = 0;
    dir = unit->dir;
    for (i = 0; i < 4; i++) {
        x = unit->x + dirX[dir];
        y = unit->y + dirY[dir];
        if (work->cell[x][y].flag == 0) {
            dirList[num] = dir;
            num++;
        }
        dir++;
        dir %= 4;
    }
    if (num != 0) {
        if (num == 1) {
            unit->x += dirX[dirList[0]];
            unit->y += dirY[dirList[0]];
            if (unit->dir == dirList[0]) {
                unit->unk7BC++;
            }
            else {
                unit->dir = dirList[0];
                unit->unk7BC = 0;
            }
        }
        else {
            if (dirList[0] != unit->dir || (s32)frandmod(100) < unit->unk7BC * 20) {
                i = frandmod(num);
            }
            else {
                i = 0;
            }
            unit->x += dirX[dirList[i]];
            unit->y += dirY[dirList[i]];
            if (unit->dir == dirList[i]) {
                unit->unk7BC++;
            }
            else {
                unit->dir = dirList[i];
                unit->unk7BC = 0;
            }
        }
    }
    unit->rotY = 90.0f * unit->dir;
}

s32 fn_1_6DCC(M680_NPC *unit)
{
    M680_STEP *step;
    M680_WORK *work = lbl_1_bss_0->data;
    s32 dir;
    s32 num;
    s32 x;
    s32 y;
    s32 dir2;
    s32 i;
    s32 x2;
    s32 y2;
    s32 dirX[4] = { 0, 1, 0, -1 };
    s32 dirY[4] = { 1, 0, -1, 0 };

    step = unit->path;
    num = 1;
    step->x = unit->x;
    step->y = unit->y;
    dir2 = fn_1_700C(unit, step->x, step->y);
    dir = (dir2 < 0) ? 0 : dir2;
    while (num > 0) {
        x = step->x;
        y = step->y;
        if (work->cell[x][y].flag == 0) {
            work->cell[x][y].flag = 2;
        }
        if (work->cell[x][y].flag == 1) {
            work->cell[x][y].flag = 3;
        }
        if (x == unit->homeX && y == unit->homeY) {
            fn_1_7340(work);
            return num;
        }
        dir2 = fn_1_700C(unit, step->x, step->y);
        dir = (dir2 < 0) ? dir : dir2;
        for (i = 0; i < 4; i++) {
            x2 = x + dirX[dir];
            y2 = y + dirY[dir];
            if (work->cell[x2][y2].flag == 0) {
                step->dir = dir;
                num++;
                step++;
                step->x = x2;
                step->y = y2;
                break;
            }
            dir++;
            dir %= 4;
        }
        if (i == 4) {
            num--;
            step--;
        }
    }
    fn_1_7340(work);
    return 0;
}

s32 fn_1_700C(M680_NPC *unit, s32 x, s32 y)
{
    s32 absX;
    s32 absY;

    x -= unit->homeX;
    y -= unit->homeY;
    absX = (x < 0) ? -x : x;
    absY = (y < 0) ? -y : y;
    if (absX == absY) {
        return -1;
    }
    if (absX > absY) {
        if (x < 0) {
            return 1;
        }
        else {
            return 3;
        }
    }
    else if (y < 0) {
        return 0;
    }
    else {
        return 2;
    }
}

s32 fn_1_70BC(M680_NPC *unit)
{
    M680_WORK *work;
    s32 x;
    s32 y;

    work = lbl_1_bss_0->data;
    x = unit->path[unit->pathNo + 1].x;
    y = unit->path[unit->pathNo + 1].y;
    if (work->cell[x][y].flag == 0) {
        return 0;
    }
    else {
        return -1;
    }
}

s32 fn_1_7140(M680_NPC *unit)
{
    M680_WORK *work = lbl_1_bss_0->data;
    s32 num;
    s32 i;
    s32 dir;
    s32 x;
    s32 y;
    s32 dirX[4] = { 0, 1, 0, -1 };
    s32 dirY[4] = { 1, 0, -1, 0 };
    s32 dirList[4];

    num = 0;
    dir = unit->dir;
    for (i = 0; i < 4; i++) {
        x = unit->x + dirX[dir];
        y = unit->y + dirY[dir];
        if (work->cell[x][y].flag == 0) {
            dirList[num] = dir;
            num++;
        }
        dir++;
        dir %= 4;
    }
    if (num == 0) {
        return 0;
    }
    if (num == 1) {
        unit->path[0].x = unit->x;
        unit->path[0].y = unit->y;
        unit->path[0].dir = dirList[0];
        unit->path[1].x = unit->x + dirX[dirList[0]];
        unit->path[1].y = unit->y + dirY[dirList[0]];
        return 2;
    }
    i = frandmod(num);
    unit->path[0].x = unit->x;
    unit->path[0].y = unit->y;
    unit->path[0].dir = dirList[i];
    unit->path[1].x = unit->x + dirX[dirList[i]];
    unit->path[1].y = unit->y + dirY[dirList[i]];
    return 2;
}

void fn_1_7340(M680_WORK *work)
{
    s32 i;
    s32 j;

    for (i = 1; i < 13; i++) {
        for (j = 1; j < 14; j++) {
            if (work->cell[i][j].flag == 2) {
                work->cell[i][j].flag = 0;
            }
            if (work->cell[i][j].flag == 3) {
                work->cell[i][j].flag = 1;
            }
        }
    }
}

void fn_1_73EC(M680_WORK *work)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        work->npc[i].unk7D4 = (i >= 5);
    }
}

void fn_1_7434(M680_WORK *work)
{
    M680_NPC *unit;
    s32 i;
    s32 col;
    s32 a;
    s32 row;
    s32 b;
    s32 temp;

    for (i = 0; i < 10; i++) {
        work->npcOrder[i] = i;
    }
    for (i = 0; i < 20; i++) {
        a = frandmod(10);
        b = (s32)(a + frandmod(9)) % 10;
        temp = work->npcOrder[a];
        work->npcOrder[a] = work->npcOrder[b];
        work->npcOrder[b] = temp;
    }
    work->npcHead = &work->npc[work->npcOrder[0]];
    for (i = 0; i < 10; i++) {
        unit = &work->npc[work->npcOrder[i]];
        col = i % 5;
        row = i / 5;
        unit->homeX = col * 2 + 2;
        unit->homeY = row * 2 + 9;
        if (col > 0) {
            unit->left = &work->npc[work->npcOrder[i - 1]];
        }
        else {
            unit->left = NULL;
        }
        if (col < 4) {
            unit->right = &work->npc[work->npcOrder[i + 1]];
        }
        else {
            unit->right = NULL;
        }
        if (row == 0) {
            unit->up = NULL;
            unit->down = &work->npc[work->npcOrder[i + 5]];
        }
        else {
            unit->up = &work->npc[work->npcOrder[i - 5]];
            unit->down = NULL;
        }
        unit->doneF = 0;
    }
}

void fn_1_765C(M680_WORK *work)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        work->node[i].player = work->player[i];
        work->node[i].next = &work->node[i + 1];
    }
    work->node[i].player = work->player[i];
    work->node[i].next = NULL;
    work->nodeHead = &work->node[0];
    work->nodeTail = &work->node[3];
}

void fn_1_76E8(M680_WORK *work, s32 removeF)
{
    M680_NODE *turn;

    turn = work->nodeHead;
    work->nodeHead = turn->next;
    if (removeF == 0) {
        turn->next = NULL;
        work->nodeTail->next = turn;
        work->nodeTail = turn;
    }
}

void fn_1_7724(M680_NPC *unit)
{
    unit->doneF = 1;
}

M680_NPC *fn_1_7730(M680_WORK *work)
{
    M680_NPC *unit;

    for (unit = work->npcHead; unit; unit = unit->right) {
        if (unit->doneF == 0) {
            return unit;
        }
        if (unit->down->doneF == 0) {
            return unit->down;
        }
    }
    return unit;
}

#define M680_MOTION_GET(mot, work, mdl, no)                                                                                   \
    if ((work)->motId[no] < 0) {                                                                                         \
        mot = (work)->motId[no] = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_46C[no], HU_MEMNUM_OVL, HEAP_MODEL)); \
    }                                                                                                                    \
    else {                                                                                                               \
        mot = (work)->motId[no];                                                                                         \
    }

void fn_1_7788(M680_WORK *work)
{
    HU3D_MODELID mdlId;
    HU3D_MOTIONID motId;

    M680_MODEL_GET(work, 53, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 8);
    Hu3DMotionSet(mdlId, motId);
    work->unk5DB0[1] = motId;
    work->unk5DB0[0] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 608.0f, 320.0f, 207.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 90.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 40, mdlId);
    Hu3DModelHookSet(work->unk5DB0[0], "itemhook_L", mdlId);
    M680_MODEL_GET(work, 54, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 11);
    Hu3DMotionSet(mdlId, motId);
    work->unk5DC0[1] = motId;
    work->unk5DC0[0] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 628.0f, 194.0f, 560.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 270.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 54, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 11);
    Hu3DMotionSet(mdlId, motId);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 273.0f, -615.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 55, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 12);
    Hu3DMotionSet(mdlId, motId);
    work->unk5D9C[1] = motId;
    work->unk5D9C[0] = mdlId;
    M680_MOTION_GET(motId, work, mdlId, 14);
    work->unk5D9C[2] = motId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, -213.0f, 231.0f, 291.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    M680_MODEL_GET(work, 56, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 10);
    Hu3DMotionSet(mdlId, motId);
    work->unk5DC4.mdlId[1] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 270.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
    M680_MODEL_GET(work, 57, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 10);
    Hu3DMotionSet(mdlId, motId);
    work->unk5DC4.mdlId[2] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 270.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
    M680_MODEL_GET(work, 35, mdlId);
    work->unk5DC4.mdlId[0] = mdlId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 270.0f, 0.0f);
    Hu3DModelAttrSet(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_SHAPE_LOOP);
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_SHAPE_PAUSE);
    M680_MODEL_GET(work, 58, mdlId);
    M680_MOTION_GET(motId, work, mdlId, 9);
    Hu3DMotionSet(mdlId, motId);
    work->unk5D40.mdlId[1] = motId;
    work->unk5D40.mdlId[0] = mdlId;
    M680_MOTION_GET(motId, work, mdlId, 13);
    work->unk5D40.mdlId[2] = motId;
    Hu3DModelAttrReset(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    Hu3DModelLayerSet(mdlId, 3);
    work->unk5D40.pos.x = -825.0f;
    work->unk5D40.pos.y = 0.0f;
    work->unk5D40.pos.z = 1191.225f;
    work->unk5D40.rot.x = 0.0f;
    work->unk5D40.rot.y = 0.0f;
    work->unk5D40.rot.z = 0.0f;
    Hu3DModelPosSetV(mdlId, &work->unk5D40.pos);
    Hu3DModelRotSetV(mdlId, &work->unk5D40.rot);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(mdlId);
    M680_MODEL_GET(work, 39, mdlId);
    Hu3DModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelPosSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelHookSet(work->unk5D40.mdlId[0], "itemhook_R", mdlId);
}

s32 fn_1_8288(void *arg)
{
    M680_UNK5D40 *hook = arg;
    s32 result = 0;
    float t;
    float diff;
    s32 posX[8] = { 0, 3, 3, 5, 5, 7, 7, 12 };
    s32 posZ[8] = { 13, 13, 10, 10, 12, 12, 13, 13 };
    s32 dirTbl[8] = { 1, 2, 1, 0, 1, 0, 1, 1 };
    s32 stopTbl[8] = { 0, 0, 0, 1, 0, 0, 1, 0 };
    s32 lenTbl[8] = { 3, 3, 2, 2, 2, 1, 5, 0 };

    switch (hook->mode) {
        case 0:
            hook->unk4C = 0;
            hook->pos.y = 0.0f;
            hook->rot.y = 90.0f;
            Hu3DModelAttrReset(hook->mdlId[0], HU3D_ATTR_DISPOFF);
            Hu3DMotionSet(hook->mdlId[0], hook->mdlId[2]);
            Hu3DMotionSpeedSet(hook->mdlId[0], 1.3f);
            hook->mode++;
        case 1:
            hook->pos.x = 137.5f * (posX[hook->unk4C] - 1) - 687.5f;
            hook->pos.z = 137.5f * (posZ[hook->unk4C] - 1) - 458.775f;
            hook->unk18 = hook->pos;
            hook->end.x = 137.5f * (posX[hook->unk4C + 1] - 1) - 687.5f;
            hook->end.z = 137.5f * (posZ[hook->unk4C + 1] - 1) - 458.775f;
            hook->unk40 = 90.0f * dirTbl[hook->unk4C];
            hook->time = 0;
            hook->mode++;
        case 2:
            hook->time++;
            t = hook->time / (35.0f * lenTbl[hook->unk4C]);
            hook->pos.x = hook->end.x * t + hook->unk18.x * (1.0f - t);
            hook->pos.z = hook->end.z * t + hook->unk18.z * (1.0f - t);
            if (hook->time >= lenTbl[hook->unk4C] * 35) {
                hook->unk4C++;
                if (hook->unk4C == 7) {
                    hook->mode = 5;
                }
                else if (stopTbl[hook->unk4C] != 0) {
                    hook->mode++;
                }
                else {
                    hook->mode = 1;
                }
            }
            break;
        case 3:
            HuAudFXPlayPan(0x917, fn_1_AABC(hook->pos.x));
            Hu3DMotionShiftSet(hook->mdlId[0], hook->mdlId[1], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
            Hu3DMotionShiftSpeedSet(hook->mdlId[0], 1.0f);
            hook->time = 0;
            hook->mode++;
        case 4:
            hook->time++;
            if (hook->time >= 60) {
                Hu3DMotionShiftSet(hook->mdlId[0], hook->mdlId[2], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
                Hu3DMotionShiftSpeedSet(hook->mdlId[0], 1.3f);
                hook->mode = 1;
            }
            break;
        case 5:
            Hu3DModelAttrSet(hook->mdlId[0], HU3D_ATTR_DISPOFF);
            result = 1;
            break;
    }
    while (hook->unk40 > 180.0f) {
        hook->unk40 -= 360.0f;
    }
    while (hook->unk40 < -180.0f) {
        hook->unk40 += 360.0f;
    }
    while (hook->rot.y > 180.0f) {
        hook->rot.y -= 360.0f;
    }
    while (hook->rot.y < -180.0f) {
        hook->rot.y += 360.0f;
    }
    diff = hook->unk40 - hook->rot.y;
    while (diff > 180.0f) {
        diff -= 360.0f;
    }
    while (diff < -180.0f) {
        diff += 360.0f;
    }
    if (diff > 0.0f) {
        if (diff > 15.0f) {
            diff = 15.0f;
        }
    }
    else if (diff < 0.0f) {
        if (diff < -15.0f) {
            diff = -15.0f;
        }
    }
    hook->rot.y += diff;
    Hu3DModelPosSetV(hook->mdlId[0], &hook->pos);
    Hu3DModelRotSetV(hook->mdlId[0], &hook->rot);
    return result;
}

void fn_1_8AAC(M680_WORK *work)
{
    if (Hu3DMotionEndCheck(work->unk5D9C[0])) {
        if ((s32)frandmod(5) == 0) {
            Hu3DMotionSet(work->unk5D9C[0], work->unk5D9C[2]);
        }
        else {
            Hu3DMotionSet(work->unk5D9C[0], work->unk5D9C[1]);
        }
        Hu3DMotionTimeSet(work->unk5D9C[0], 0.0f);
    }
}

void fn_1_8B24(M680_WORK *work, M680_PLAYER *player)
{
    M680_PAD *pad;
    s32 padNo;

    if (player->comF) {
        pad = &work->pad;
        pad->btnPrev = pad->btn;
        pad->btn = 0;
        fn_1_9448(work);
        pad->btnDown = pad->btn & (pad->btnPrev ^ pad->btn);
    }
    else {
        padNo = player->padNo;
        pad = &work->pad;
        pad->btnPrev = pad->btn;
        pad->btn = 0;
        if (HuPadStkDirGet(padNo) & 1) {
            pad->btn = 1;
        }
        if (HuPadStkDirGet(padNo) & 2) {
            pad->btn |= 2;
        }
        if (HuPadStkDirGet(padNo) & 8) {
            pad->btn |= 4;
        }
        if (HuPadStkDirGet(padNo) & 4) {
            pad->btn |= 8;
        }
        if (HuPadBtn[padNo] & PAD_BUTTON_A) {
            pad->btn |= 0x10;
        }
        pad->btnDown = pad->btn & (pad->btnPrev ^ pad->btn);
    }
}

s32 fn_1_8CAC(M680_WORK *work)
{
    M680_NPC *unit;
    M680_PAD *pad;
    s32 numL;
    s32 numR;
    M680_NPC *unitL;

    fn_1_8B24(work, work->nodeHead->player);
    pad = &work->pad;
    if (pad->btnDown & 0x10) {
        HuAudFXPlay(0x911);
        return 1;
    }
    if (pad->btnDown & 1) {
        if ((pad->btnDown & 8) && work->npcCur->left && work->npcCur->left->down && work->npcCur->left->down->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->left->down;
            fn_1_A7E8(work);
            return 0;
        }
        if ((pad->btnDown & 4) && work->npcCur->left && work->npcCur->left->up && work->npcCur->left->up->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->left->up;
            fn_1_A7E8(work);
            return 0;
        }
        for (unit = work->npcCur->left; unit; unit = unit->left) {
            if (unit->doneF == 0) {
                HuAudFXPlay(0x910);
                work->npcCur = unit;
                fn_1_A7E8(work);
                return 0;
            }
        }
        if (unit == NULL) {
            if (work->npcCur->up) {
                unit = work->npcCur->up->left;
            }
            else {
                unit = work->npcCur->down->left;
            }
            for (; unit; unit = unit->left) {
                if (unit->doneF == 0) {
                    HuAudFXPlay(0x910);
                    work->npcCur = unit;
                    fn_1_A7E8(work);
                    return 0;
                }
            }
        }
    }
    if (pad->btnDown & 2) {
        if ((pad->btnDown & 8) && work->npcCur->right && work->npcCur->right->down && work->npcCur->right->down->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->right->down;
            fn_1_A7E8(work);
            return 0;
        }
        if ((pad->btnDown & 4) && work->npcCur->right && work->npcCur->right->up && work->npcCur->right->up->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->right->up;
            fn_1_A7E8(work);
            return 0;
        }
        for (unit = work->npcCur->right; unit; unit = unit->right) {
            if (unit->doneF == 0) {
                HuAudFXPlay(0x910);
                work->npcCur = unit;
                fn_1_A7E8(work);
                return 0;
            }
        }
        if (unit == NULL) {
            if (work->npcCur->up) {
                unit = work->npcCur->up->right;
            }
            else {
                unit = work->npcCur->down->right;
            }
            for (; unit; unit = unit->right) {
                if (unit->doneF == 0) {
                    HuAudFXPlay(0x910);
                    work->npcCur = unit;
                    fn_1_A7E8(work);
                    return 0;
                }
            }
        }
    }
    if ((pad->btnDown & 8) && work->npcCur->down) {
        if (work->npcCur->down->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->down;
            fn_1_A7E8(work);
            return 0;
        }
        numL = 0;
        numR = 0;
        unitL = NULL;
        for (unit = work->npcCur->down->left; unit; unit = unit->left) {
            numL++;
            if (unit->doneF == 0) {
                unitL = unit;
                break;
            }
        }
        for (unit = work->npcCur->down->right; unit; unit = unit->right) {
            numR++;
            if (unit->doneF == 0) {
                if (unitL && numL <= numR) {
                    HuAudFXPlay(0x910);
                    work->npcCur = unitL;
                    fn_1_A7E8(work);
                    return 0;
                }
                HuAudFXPlay(0x910);
                work->npcCur = unit;
                fn_1_A7E8(work);
                return 0;
            }
        }
        if (unitL) {
            HuAudFXPlay(0x910);
            work->npcCur = unitL;
            fn_1_A7E8(work);
            return 0;
        }
    }
    if ((pad->btnDown & 4) && work->npcCur->up) {
        if (work->npcCur->up->doneF == 0) {
            HuAudFXPlay(0x910);
            work->npcCur = work->npcCur->up;
            fn_1_A7E8(work);
            return 0;
        }
        numL = 0;
        numR = 0;
        unitL = NULL;
        for (unit = work->npcCur->up->left; unit; unit = unit->left) {
            numL++;
            if (unit->doneF == 0) {
                unitL = unit;
                break;
            }
        }
        for (unit = work->npcCur->up->right; unit; unit = unit->right) {
            numR++;
            if (unit->doneF == 0) {
                if (unitL && numL <= numR) {
                    HuAudFXPlay(0x910);
                    work->npcCur = unitL;
                    fn_1_A7E8(work);
                    return 0;
                }
                HuAudFXPlay(0x910);
                work->npcCur = unit;
                fn_1_A7E8(work);
                return 0;
            }
        }
        if (unitL) {
            HuAudFXPlay(0x910);
            work->npcCur = unitL;
            fn_1_A7E8(work);
            return 0;
        }
    }
    return 0;
}

void fn_1_9400(M680_WORK *work)
{
    work->unk5E84 = 0;
    work->unk5E8C = 0;
    work->unk5E88 = frandmod(10) + 5;
}

void fn_1_9448(M680_WORK *work)
{
    M680_PAD *pad;
    s32 rand;

    pad = &work->pad;
    work->unk5E84++;
    if (work->unk5E84 >= 30) {
        work->unk5E8C++;
        if (work->unk5E8C == work->unk5E88) {
            pad->btn = 0x10;
        }
        else {
            work->unk5E84 = 0;
            rand = frandmod(100);
            if (rand < 10) {
                pad->btn = 0;
            }
            else if (rand < 35) {
                if (work->npcCur->down) {
                    pad->btn = 8;
                }
                else {
                    pad->btn = 4;
                }
            }
            else if (work->npcCur->left == NULL) {
                pad->btn = 2;
            }
            else if (work->npcCur->right == NULL) {
                pad->btn = 1;
            }
            else if ((s32)frandmod(100) < 35) {
                pad->btn = 1;
            }
            else {
                pad->btn = 2;
            }
        }
    }
}

void fn_1_9580(M680_WORK *work)
{
    s32 i;

    for (i = 7; i < 12; i++) {
        work->cell[i][13].flag = 0;
    }
    work->cell[12][12].flag = 0;
}

void fn_1_95C0(M680_WORK *work)
{
    s32 i;

    for (i = 7; i < 12; i++) {
        work->cell[i][13].flag = 1;
    }
    work->cell[12][12].flag = 1;
}

void fn_1_9600(void)
{
    M680_WORK *work;

    work = lbl_1_bss_0->data;
    work->doneNum++;
}

void fn_1_9630(M680_WORK *work, s32 start)
{
    float t;
    float y;
    s32 i;

    t = work->time / 30.0f;
    y = 800.0f * (1.0f - t * t);
    for (i = start; i < start + 5; i++) {
        Hu3DModelPosSet(work->npc[i].lidMdlId, 0.0f, y, 0.0f);
        if (work->time >= 30) {
            Hu3DMotionTimeSet(work->npc[i].hookMdlId, 5.0f);
        }
    }
}

void fn_1_9754(M680_WORK *work)
{
    float t;
    float y;
    s32 i;

    t = work->time / 30.0f;
    y = 150.0 * sin(1.5707963267948966 * t);
    for (i = 0; i < 10; i++) {
        if (work->npc[i].doneF == 0) {
            Hu3DModelPosSet(work->npc[i].lidMdlId, 0.0f, y, 0.0f);
            Hu3DModelScaleSet(work->npc[i].lidMdlId, 1.0f - t, 1.0f - t, 1.0f - t);
        }
    }
}

void fn_1_9898(M680_WORK *work, s32 start)
{
    s32 i;

    for (i = start; i < start + 5; i++) {
        HuAudFXPlay(0x90E);
        Hu3DMotionShiftSet(work->npc[i].mdlId, work->npc[i].motId[3], 0.0f, 5.0f, 0);
        fn_1_BE08((M680_TASKFUNC)fn_1_9944, &work->npc[i]);
    }
}

s32 fn_1_9944(M680_NPC *unit)
{
    if (Hu3DMotionEndCheck(unit->mdlId)) {
        Hu3DMotionShiftSet(unit->mdlId, unit->motId[0], 0.0f, 5.0f, HU3D_MOTATTR_LOOP);
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_99B4(M680_ANIM *anim, s32 maxTime, s32 revF)
{
    anim->time = 0;
    anim->frame = maxTime;
    if (revF) {
        HuAudFXPlay(0x919);
        fn_1_BE08(fn_1_9B00, anim);
    }
    else {
        HuAudFXPlay(0x918);
        fn_1_BE08(fn_1_9A34, anim);
    }
}

s32 fn_1_9A34(void *arg)
{
    M680_ANIM *anim = arg;
    float t;

    anim->time++;
    t = anim->time / 15.0f;
    Hu3DMotionTimeSet(anim->mdlId, t * anim->frame);
    if (anim->time >= 15) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_9B00(void *arg)
{
    M680_ANIM *anim = arg;
    float t;

    anim->time++;
    t = anim->time / 15.0f;
    Hu3DMotionTimeSet(anim->mdlId, (1.0f - t) * anim->frame);
    if (anim->time >= 15) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_9BDC(void *arg)
{
    M680_NPC *unit = arg;
    float t;

    unit->unk7DC++;
    t = unit->unk7DC / 10.0f;
    Hu3DMotionTimeSet(unit->hookMdlId, 5.0 + 10.0f * t);
    if (unit->unk7DC >= 10) {
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_9CA0(void *arg)
{
    M680_NPC *unit = arg;
    float scale;

    unit->unk7D8++;
    scale = 1.0f - unit->unk7D8 / 10.0f;
    Hu3DModelScaleSet(unit->lidMdlId, scale, scale, scale);
    if (unit->unk7D8 >= 10) {
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_9D5C(M680_UNK5E18 *pop)
{
    pop->time = 0;
    fn_1_BE08(fn_1_9D9C, pop);
}

s32 fn_1_9D9C(void *arg)
{
    M680_UNK5E18 *pop = arg;
    HuVecF pos;

    pop->time++;
    if (pop->time == 1) {
        pos.x = 30.0f;
        pos.y = 150.0f;
        pos.z = 1300.0f;
        Hu3DModelAttrReset(pop->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(pop->mdlId[0], 0.0f);
        Hu3DModelPosSetV(pop->mdlId[0], &pos);
    }
    if (pop->time == 6) {
        pos.x = -70.0f;
        pos.y = 100.0f;
        pos.z = 1300.0f;
        Hu3DModelAttrReset(pop->mdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(pop->mdlId[1], 0.0f);
        Hu3DModelPosSetV(pop->mdlId[1], &pos);
    }
    if (pop->time == 11) {
        pos.x = 105.0f;
        pos.y = 180.0f;
        pos.z = 1350.0f;
        Hu3DModelAttrReset(pop->mdlId[2], HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(pop->mdlId[2], 0.0f);
        Hu3DModelPosSetV(pop->mdlId[2], &pos);
        return 1;
    }
    return 0;
}

s32 fn_1_9F18(void *arg)
{
    M680_NPC *unit = arg;
    float t;
    float s;
    HSF_DATA *hsf;
    HSF_MATERIAL *material;

    unit->unk7E0++;
    t = unit->unk7E0 / 60.0f;
    s = 0.5 * (1.0 + sin(25.132741228718345 * t));
    hsf = Hu3DData[unit->hookMdlId].hsf;
    material = hsf->material;
    material += 2;
    material->color[0] = 27.0f * (1.0f - s) + 255.0f * s;
    material->color[1] = 149.0f * (1.0f - s);
    material->color[2] = 206.0f * (1.0f - s);
    if (unit->unk7E0 >= 60) {
        Hu3DMotionTimeSet(unit->hookMdlId, 5.0f);
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_A0E4(void *arg)
{
    M680_WORK *work = arg;
    float t;
    float angle;
    float base;

    work->unk5E7C++;
    t = work->unk5E7C / 90.0f;
    base = 30.0f * work->catchNum;
    angle = base + 30.0f * t;
    Hu3DModelRotSet(work->mdlId[37], 0.0f, -angle, 0.0f);
    if (work->unk5E7C >= 90) {
        HuAudFXPlay(0x916);
        Hu3DModelAttrReset(work->unk5E6C[work->catchNum - 1], HU3D_MOTATTR_PAUSE);
        return 1;
    }
    else {
        return 0;
    }
}

s32 fn_1_A234(void *arg)
{
    M680_WORK *work = arg;
    float t;
    float angle;
    s32 i;

    work->unk5E7C++;
    t = work->unk5E7C / 240.0f;
    angle = 180.0f + 210.0f * t;
    Hu3DModelRotSet(work->mdlId[37], 0.0f, -angle, 0.0f);
    if (work->unk5E7C >= 240) {
        for (i = 0; i < 5; i++) {
            Hu3DModelAttrSet(work->unk5E6C[i], HU3D_MOTATTR_PAUSE);
            Hu3DModelAttrReset(work->unk5E6C[i], HU3D_MOTATTR_LOOP);
            Hu3DMotionTimeSet(work->unk5E6C[i], 0.0f);
        }
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_A388(M680_UNK5DC4 *car)
{
    Hu3DModelAttrReset(car->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(car->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(car->mdlId[2], HU3D_ATTR_DISPOFF);
    car->pos.x = 1000.0f;
    car->pos.y = 0.0f;
    car->pos.z = 1200.0f;
    car->time = 0;
    Hu3DModelPosSet(car->mdlId[0], car->pos.x, car->pos.y, car->pos.z);
    Hu3DModelPosSet(car->mdlId[1], car->pos.x, car->pos.y, car->pos.z - 43.0f);
    Hu3DModelPosSet(car->mdlId[2], car->pos.x, car->pos.y, 43.0f + car->pos.z);
    car->seNo = HuAudFXPlayPan(0x90F, fn_1_AABC(car->pos.x));
    fn_1_BE08(fn_1_A490, car);
}

s32 fn_1_A490(void *arg)
{
    M680_UNK5DC4 *car = arg;
    float t;

    car->time++;
    t = car->time / 240.0f;
    car->pos.x = -800.0f * t + 1000.0f * (1.0f - t);
    Hu3DModelPosSet(car->mdlId[0], car->pos.x, car->pos.y, car->pos.z);
    Hu3DModelPosSet(car->mdlId[1], car->pos.x, car->pos.y, car->pos.z - 43.0f);
    Hu3DModelPosSet(car->mdlId[2], car->pos.x, car->pos.y, 43.0f + car->pos.z);
    HuAudFXPanning(car->seNo, fn_1_AABC(car->pos.x));
    if (car->time >= 240) {
        Hu3DModelAttrSet(car->mdlId[0], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(car->mdlId[1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(car->mdlId[2], HU3D_ATTR_DISPOFF);
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_A5F4(M680_UNK5E28 *anim, s32 revF)
{
    anim->time = 0;
    if (revF) {
        fn_1_BE08(fn_1_A708, anim);
    }
    else {
        fn_1_BE08(fn_1_A658, anim);
    }
}

s32 fn_1_A658(void *arg)
{
    M680_UNK5E28 *anim = arg;
    float t;

    anim->time++;
    t = anim->time / 10.0f;
    Hu3DMotionTimeSet(anim->mdlId, 15.0f * t);
    return anim->time >= 10;
}

s32 fn_1_A708(void *arg)
{
    M680_UNK5E28 *anim = arg;
    M680_WORK *work;
    float t;

    work = lbl_1_bss_0->data;
    anim->time++;
    t = anim->time / 10.0f;
    Hu3DMotionTimeSet(anim->mdlId, 15.0f * (1.0f - t));
    if (anim->time >= 10) {
        work->cell[10][7].flag = 0;
        return 1;
    }
    else {
        return 0;
    }
}

void fn_1_A7E8(M680_WORK *work)
{
    s32 no;
    HuVecF ofs[10] = {
        { -40.0f, 230.0f, 100.0f },
        { -40.0f, 230.0f, 100.0f },
        { -58.0f, 230.0f, 100.0f },
        { -58.0f, 230.0f, 100.0f },
        { -76.0f, 230.0f, 100.0f },
        { -76.0f, 230.0f, 100.0f },
        { -94.0f, 230.0f, 100.0f },
        { -94.0f, 230.0f, 100.0f },
        { -112.0f, 230.0f, 100.0f },
        { -112.0f, 230.0f, 100.0f },
    };

    if (work->npcCur->pos.x < -300.0) {
        no = 0;
        Hu3DModelRotSet(work->unk5E14, 0.0f, 15.0f, 0.0f);
        if (work->npcCur->pos.z > 900.0f) {
            no++;
        }
    }
    else if (work->npcCur->pos.x < -100.0) {
        Hu3DModelRotSet(work->unk5E14, 0.0f, 7.5f, 0.0f);
        no = 2;
        if (work->npcCur->pos.z > 900.0f) {
            no++;
        }
    }
    else if (work->npcCur->pos.x > 300.0) {
        no = 8;
        Hu3DModelRotSet(work->unk5E14, 0.0f, -15.0f, 0.0f);
        if (work->npcCur->pos.z > 900.0f) {
            no++;
        }
    }
    else if (work->npcCur->pos.x > 100.0) {
        no = 6;
        Hu3DModelRotSet(work->unk5E14, 0.0f, -7.5f, 0.0f);
        if (work->npcCur->pos.z > 900.0f) {
            no++;
        }
    }
    else {
        no = 4;
        Hu3DModelRotSet(work->unk5E14, 0.0f, 0.0f, 0.0f);
        if (work->npcCur->pos.z > 900.0f) {
            no++;
        }
    }
    work->unk5E08.x = work->npcCur->pos.x + ofs[no].x;
    work->unk5E08.y = work->npcCur->pos.y + ofs[no].y;
    work->unk5E08.z = work->npcCur->pos.z + ofs[no].z;
    Hu3DModelPosSetV(work->unk5E14, &work->unk5E08);
}

s32 fn_1_AABC(float x)
{
    float t;
    s32 pan;

    t = (687.5f + x) / 1375.0f;
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (t < 0.0f) {
        t = 0.0f;
    }
    pan = 32.0f + 64.0f * t;
    return pan;
}

void fn_1_AB70(s32 num, M680_RANK *list)
{
    M680_RANK *base;
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    M680_RANK temp;

    base = list - 1;
    for (i = num / 2; i >= 1; i--) {
        j = i;
        temp = base[i];
        for (k = j * 2; k <= num; k = j * 2) {
            if (k < num && base[k].rank > base[k + 1].rank) {
                k++;
            }
            if (temp.rank <= base[k].rank) {
                break;
            }
            base[j] = base[k];
            j = k;
        }
        base[j] = temp;
    }
    for (n = num; n > 1;) {
        temp = base[n];
        base[n] = base[1];
        n--;
        j = 1;
        for (k = j * 2; k <= n; k = j * 2) {
            if (k < n && base[k].rank > base[k + 1].rank) {
                k++;
            }
            if (temp.rank <= base[k].rank) {
                break;
            }
            base[j] = base[k];
            j = k;
        }
        base[j] = temp;
    }
}
