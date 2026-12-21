/* @@HEAD@@ */
#include "REL/m680Dll/m680.h"
#include "math.h"

#include "datadir_enum.h"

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
    work->unk5E22 = work->unk5E24 = work->unk5E20 = 0;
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

/* @@PART2@@ */
/* @@END@@ */
