/* Status sprites, the messages and the banner (0xE308-0x101C0) */
/* Retail keeps include/math.h out of this file: its .rodata has no sqrtf statics. */
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
#include "REL/mikeactdll.h"
#include "string.h"

#include "datadir_enum.h"
#include "messdir_enum.h"

/* One icon of the counter (size 0xC) */
typedef struct MikeCount_s {
    s16 state; /* 0x00 */
    s32 unk4; /* 0x04 */
    s16 time; /* 0x08 */
} MIKE_COUNT;

#define MIKE_COUNT_MAX 10

HUSPR_GROUPID lbl_1_bss_19C[6];
MIKE_COUNT lbl_1_bss_124[MIKE_COUNT_MAX];
OMOBJ *lbl_1_bss_120;
s16 lbl_1_bss_11C; /* icons lit */
s32 lbl_1_bss_118;
HUWINID lbl_1_bss_116;
s16 lbl_1_bss_114; /* message of the mode */
s16 lbl_1_bss_112;
s16 lbl_1_bss_110;
s16 lbl_1_bss_10E; /* message mode */
s16 lbl_1_bss_10C;
u32 lbl_1_bss_108;
OMOBJ *lbl_1_bss_104;
s32 lbl_1_bss_100;
s32 lbl_1_bss_FC;
OMOBJ *lbl_1_bss_F8;

/* The messages without and with a player who holds the star */
u32 lbl_1_data_4E8[2][9] = {
    { MESSNUM(MESS_MICGO, 2), MESSNUM(MESS_MICGO, 3), MESSNUM(MESS_MICGO, 31), 0, 0, 0, 0, 0, 0 },
    { MESSNUM(MESS_MICGO, 4), MESSNUM(MESS_MICGO, 5), MESSNUM(MESS_MICGO, 6), MESSNUM(MESS_MICGO, 7), MESSNUM(MESS_MICGO, 8),
        MESSNUM(MESS_MICGO, 9), MESSNUM(MESS_MICGO, 10), MESSNUM(MESS_MICGO, 37), 0 },
};

/* The files of the large font by character code; the top bit lowers a letter */
unsigned int lbl_1_data_530[198] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00270000, 0x00270001, 0x00270002, 0x00270003, 0x00270004, 0x00270005, 0x00270006, 0x00270007,
    0x00270008, 0x00270009, 0x00270000, 0x00270000, 0x00270000, 0x0027000A, 0x00270000, 0x00270000,
    0x00270000, 0x00270010, 0x00270011, 0x00270012, 0x00270013, 0x00270014, 0x00270015, 0x00270016,
    0x00270017, 0x00270018, 0x00270019, 0x0027001A, 0x0027001B, 0x0027001C, 0x0027001D, 0x0027001E,
    0x0027001F, 0x00270020, 0x00270021, 0x00270022, 0x00270023, 0x00270024, 0x00270025, 0x00270026,
    0x00270027, 0x00270028, 0x00270029, 0x0027001E, 0x0027000D, 0x0027001E, 0x0027001E, 0x0027001E,
    0x0027001E, 0x8027002A, 0x8027002B, 0x8027002C, 0x8027002D, 0x8027002E, 0x8027002F, 0x80270030,
    0x80270031, 0x80270032, 0x80270033, 0x80270034, 0x80270035, 0x80270036, 0x80270037, 0x80270038,
    0x80270039, 0x8027003A, 0x8027003B, 0x8027003C, 0x8027003D, 0x8027003E, 0x8027003F, 0x80270040,
    0x80270041, 0x80270042, 0x80270043, 0x00270000, 0x00270000, 0x00270000, 0x0027000E, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x0027000A, 0x8027000F, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000, 0x00270000,
    0x00270000, 0x00270000, 0x8027000B, 0x8027000C, 0x00270000, 0x00270000,
};

/* The width of each character */
u8 lbl_1_data_848[272] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    12, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    12, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 22, 30, 30,
    30, 30, 30, 30, 30, 28, 28, 30, 30, 20, 30, 30, 30, 32, 30, 32,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 16, 30, 30, 30,
    12, 24, 22, 24, 22, 24, 24, 22, 24, 16, 20, 22, 16, 24, 24, 24,
    24, 24, 22, 24, 22, 24, 24, 24, 24, 24, 24, 30, 30, 30, 30, 30,
    30, 30, 16, 30, 30, 16, 30, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 18, 24, 30, 30, 30, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 24, 30,
    30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30,
};

void fn_1_E308(void)
{
    int i;
    HUSPR_GROUPID grpId;
    HUSPRID sprId;
    ANIMDATA *anim;

    grpId = HuSprGrpCreate(2);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 13), HU_MEMNUM_OVL));
    sprId = HuSprCreate(anim, 1056, 0);
    HuSprGrpMemberSet(grpId, 0, sprId);
    HuSprPosSet(grpId, 0, 288.0f, 145.0f);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 12), HU_MEMNUM_OVL));
    sprId = HuSprCreate(anim, 1040, 0);
    HuSprGrpMemberSet(grpId, 1, sprId);
    HuSprPosSet(grpId, 1, 38.0f, 141.0f);
    lbl_1_bss_19C[0] = grpId;
    omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_E6AC);

    grpId = HuSprGrpCreate(9);
    lbl_1_bss_19C[1] = grpId;
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 14), HU_MEMNUM_OVL));
    sprId = HuSprCreate(anim, 1040, 0);
    HuSprGrpMemberSet(grpId, 0, sprId);
    HuSprPosSet(grpId, 0, 85.0f, 426.0f);
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 15), HU_MEMNUM_OVL));
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(anim, 1040, 0);
        HuSprGrpMemberSet(grpId, i + 1, sprId);
        HuSprPosSet(grpId, i + 1, i * 24 + 146, 427.0f);
    }
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 16), HU_MEMNUM_OVL));
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(anim, 1056, 0);
        HuSprGrpMemberSet(grpId, i + 5, sprId);
        HuSprPosSet(grpId, i + 5, i * 24 + 146, 427.0f);
        HuSprAttrSet(grpId, i + 5, HUSPR_ATTR_DISPOFF);
    }
    omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_E780);
    lbl_1_bss_118 = 1;
    fn_1_E648(FALSE);
}

void fn_1_E648(s32 dispF)
{
    fn_1_EA08(dispF);
    if (dispF) {
        HuSprGrpAttrReset(lbl_1_bss_19C[0], HUSPR_ATTR_DISPOFF);
    } else {
        HuSprGrpAttrSet(lbl_1_bss_19C[0], HUSPR_ATTR_DISPOFF);
    }
}

/* The marker on the bar of the course */
void fn_1_E6AC(OMOBJ *obj)
{
    float x = Center.x;
    int ofs;
    if (x < 0.0f) {
        x = 0.0f;
    }
    ofs = 488.0f * (x / 49000.0f);
    HuSprPosSet(lbl_1_bss_19C[0], 1, ofs + 38, 145.0f);
}

/* The speed gauge */
void fn_1_E780(OMOBJ *obj)
{
    HUSPR_GROUPID grpId = lbl_1_bss_19C[1];
    int i;
    s16 level;
    float scale;
    float ofs;
    u32 time;

    if (lbl_1_bss_118) {
        if (lbl_1_bss_B8) {
            level = lbl_1_bss_B8->level;
            if (fn_1_45D8(lbl_1_bss_B8, MIKE_PLAYER_INV | MIKE_PLAYER_DASH)) {
                level += 10;
            }
        } else {
            level = 0;
        }
        if (level >= 10) {
            time = lbl_1_bss_B8->dashTime;
            ofs = sin(M_PI * (90.0f * time / 30.0f) / 180.0);
            if (ofs < 0.0f) {
                ofs = -ofs;
            }
            scale = 1.0f + 0.2f * ofs;
        }
        for (i = 0; i < 4; i++) {
            if (level < 10) {
                if (i < level) {
                    HuSprBankSet(grpId, i + 1, 1);
                    HuSprTPLvlSet(grpId, i + 1, 1.0f);
                } else {
                    HuSprBankSet(grpId, i + 1, 0);
                    HuSprTPLvlSet(grpId, i + 1, 0.6f);
                }
                HuSprAttrSet(grpId, i + 5, HUSPR_ATTR_DISPOFF);
            } else {
                HuSprTPLvlSet(grpId, i + 1, 1.0f);
                HuSprBankSet(grpId, i + 1, 2);
                HuSprAttrReset(grpId, i + 5, HUSPR_ATTR_DISPOFF);
                HuSprScaleSet(grpId, i + 5, scale, scale);
            }
        }
    }
}

void fn_1_EA08(s32 dispF)
{
    int i;
    lbl_1_bss_118 = dispF;
    if (dispF) {
        for (i = 0; i < 4; i++) {
            HuSprAttrReset(lbl_1_bss_19C[1], i + 1, HUSPR_ATTR_DISPOFF);
        }
        HuSprAttrReset(lbl_1_bss_19C[1], 0, HUSPR_ATTR_DISPOFF);
        HuSprTPLvlSet(lbl_1_bss_19C[1], 0, 1.0f);
    } else {
        HuSprGrpAttrSet(lbl_1_bss_19C[1], HUSPR_ATTR_DISPOFF);
    }
}

/* The counter of ten icons */
void fn_1_EACC(void)
{
    HUSPR_GROUPID grpId;
    HUSPRID sprId;
    ANIMDATA *anim;
    int i;

    grpId = HuSprGrpCreate(20);
    lbl_1_bss_19C[2] = grpId;
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 17), HU_MEMNUM_OVL));
    for (i = 0; i < MIKE_COUNT_MAX; i++) {
        sprId = HuSprCreate(anim, 1056, 1);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprPosSet(grpId, i, (i % 5) * 25 + 445, (i / 5) * 42 + 375);
    }
    anim = HuSprAnimRead(HuDataReadNum(DATANUM(DATA_mikeact, 18), HU_MEMNUM_OVL));
    for (i = 0; i < MIKE_COUNT_MAX; i++) {
        sprId = HuSprCreate(anim, 1040, 0);
        HuSprGrpMemberSet(grpId, i + 10, sprId);
        HuSprPosSet(grpId, i + 10, (i % 5) * 25 + 445, (i / 5) * 42 + 375);
        HuSprAttrSet(grpId, i + 10, HUSPR_ATTR_DISPOFF);
    }
    memset(&lbl_1_bss_124, 0, sizeof(lbl_1_bss_124));
    lbl_1_bss_11C = 0;
    lbl_1_bss_120 = omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_ED94);
    lbl_1_bss_120->work[0] = 0;
    lbl_1_bss_120->work[1] = 0;
}

void fn_1_ED94(OMOBJ *obj)
{
    HUSPR_GROUPID grpId = lbl_1_bss_19C[2];
    int i;
    float tpLvl;

    if (obj->work[0] == 1) {
        obj->work[1]++;
    }
    for (i = 0; i < MIKE_COUNT_MAX; i++) {
        switch (lbl_1_bss_124[i].state) {
            case 0:
                break;
            case 1:
                lbl_1_bss_124[i].time = 0;
                HuSprAttrReset(grpId, i + 10, HUSPR_ATTR_DISPOFF);
                HuSprTPLvlSet(grpId, i + 10, 0.0f);
                lbl_1_bss_124[i].state = 2;
                HuAudFXPlay(1339);
                break;
            case 2:
                lbl_1_bss_124[i].time++;
                tpLvl = 0.04f * lbl_1_bss_124[i].time;
                HuSprTPLvlSet(grpId, i + 10, tpLvl);
                if (lbl_1_bss_124[i].time == 20) {
                    HuSprBankSet(grpId, i, 0);
                    lbl_1_bss_124[i].state = 3;
                }
                break;
            case 3:
                lbl_1_bss_124[i].time--;
                tpLvl = 0.04f * lbl_1_bss_124[i].time;
                HuSprTPLvlSet(grpId, i + 10, tpLvl);
                if (lbl_1_bss_124[i].time == 0) {
                    HuSprAttrSet(grpId, i + 10, HUSPR_ATTR_DISPOFF);
                    lbl_1_bss_124[i].state = 4;
                }
                break;
            case 4:
                if (i == lbl_1_bss_11C - 1 && obj->work[1] >= 30) {
                    obj->work[1] = 0;
                    HuSprBankSet(grpId, i, 1);
                    lbl_1_bss_124[i].state = 5;
                    lbl_1_bss_11C--;
                }
                break;
            case 5:
                break;
        }
    }
}

void fn_1_F0B8(void)
{
    if (lbl_1_bss_11C != MIKE_COUNT_MAX) {
        if (lbl_1_bss_124[lbl_1_bss_11C].state == 0) {
            lbl_1_bss_124[lbl_1_bss_11C].state = 1;
        }
        lbl_1_bss_11C++;
    }
}

s16 fn_1_F138(void)
{
    return lbl_1_bss_11C;
}

void fn_1_F148(void)
{
    if (lbl_1_bss_11C == MIKE_COUNT_MAX) {
        lbl_1_bss_120->work[0] = 1;
        lbl_1_bss_120->work[1] = 0;
    }
}

void fn_1_F188(void)
{
    if (lbl_1_bss_120 != NULL) {
        HuSprGrpKill(lbl_1_bss_19C[2]);
        omDelObjEx(lbl_1_bss_6C, lbl_1_bss_120);
        lbl_1_bss_120 = NULL;
    }
}

void fn_1_F1F8(void)
{
    HuWinInit(1);
    lbl_1_bss_116 = HuWinExCreateFrame(166.0f, 34.0f, 400, 96, 6, 4);
    HuWinDispOff(lbl_1_bss_116);
    lbl_1_bss_114 = 0;
    lbl_1_bss_112 = 0;
    lbl_1_bss_10E = 99;
    lbl_1_bss_100 = 0;
    lbl_1_bss_104 = omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_F630);
}

void fn_1_F2D8(s32 dispF)
{
    if (dispF) {
        HuWinDispOn(lbl_1_bss_116);
    } else {
        HuWinDispOff(lbl_1_bss_116);
    }
}

void fn_1_F328(void)
{
    omDelObjEx(lbl_1_bss_6C, lbl_1_bss_104);
    HuWinKill(lbl_1_bss_116);
}

void fn_1_F370(u32 mess, u16 time)
{
    if (mess) {
        lbl_1_bss_108 = mess;
        HuWinMesSet(lbl_1_bss_116, mess);
        if (time) {
            lbl_1_bss_112 = time;
            lbl_1_bss_10E = 4;
        } else {
            lbl_1_bss_10E = 3;
        }
    } else {
        HuWinHomeClear(lbl_1_bss_116);
    }
}

void fn_1_F420(u32 mess, u16 time)
{
    fn_1_F370(mess, time);
    HuWinInsertMesSet(lbl_1_bss_116, lbl_1_bss_C4[0]->charNo, 0);
}

void fn_1_F4F4(u32 mess)
{
    if (lbl_1_bss_10E != 5) {
        if (lbl_1_bss_10E <= 1) {
            lbl_1_bss_108 = 0;
        }
        lbl_1_bss_110 = 0;
        lbl_1_bss_10C = lbl_1_bss_10E;
        lbl_1_bss_10E = 5;
        HuWinMesSet(lbl_1_bss_116, mess);
    }
}

void fn_1_F598(void)
{
    lbl_1_bss_10E = 0;
    lbl_1_bss_112 = 0;
}

void fn_1_F5BC(void)
{
    HuAudFXPlay(950);
    lbl_1_bss_10E = 2;
    lbl_1_bss_112 = 0;
    HuWinMesSet(lbl_1_bss_116, MESSNUM(MESS_MICGO, 11));
    lbl_1_bss_108 = MESSNUM(MESS_MICGO, 11);
    fn_1_1E78();
}

void fn_1_F630(OMOBJ *obj)
{
    switch (lbl_1_bss_10E) {
        case 0:
            if (lbl_1_bss_114 == 0 && lbl_1_bss_100 == 0) {
                lbl_1_bss_100 = 1;
                HuAudFXPlay(952);
            }
        case 1:
            if (lbl_1_bss_F0->player == NULL) {
                if (lbl_1_bss_10E == 1) {
                    lbl_1_bss_10E = 0;
                    lbl_1_bss_114 = 0;
                    lbl_1_bss_112 = 0;
                }
            } else {
                if (lbl_1_bss_10E == 0) {
                    lbl_1_bss_10E = 1;
                    lbl_1_bss_114 = 0;
                    lbl_1_bss_112 = 0;
                }
            }
            if (lbl_1_bss_112++ == 0) {
                HuWinMesSet(lbl_1_bss_116, lbl_1_data_4E8[lbl_1_bss_10E][lbl_1_bss_114]);
            } else if (lbl_1_bss_112 == 180) {
                lbl_1_bss_112 = 0;
                lbl_1_bss_114++;
                if (!lbl_1_data_4E8[lbl_1_bss_10E][lbl_1_bss_114]) {
                    lbl_1_bss_114 = 0;
                }
            }
            break;
        case 2:
            if (fn_1_1F70()) {
                HuWinHomeClear(lbl_1_bss_116);
                lbl_1_bss_10E = 3;
            }
            break;
        case 3:
            break;
        case 4:
            lbl_1_bss_112--;
            if (lbl_1_bss_112 == 0) {
                lbl_1_bss_10E = 0;
                lbl_1_bss_114 = 0;
            }
            break;
        case 5:
            if (lbl_1_bss_110++ >= 90) {
                lbl_1_bss_10E = lbl_1_bss_10C;
                if (lbl_1_bss_108) {
                    HuWinMesSet(lbl_1_bss_116, lbl_1_bss_108);
                }
            }
            break;
    }
}

/* The banner: work[0] window, work[1] sprite group, work[2] time, work[3] mode */
void fn_1_F968(OMOBJ *obj)
{
    float t;

    switch (obj->work[3]) {
        case 0:
            break;
        case 1:
            lbl_1_bss_FC = HuAudFXPlay(1340);
            HuWinDispOn(obj->work[0]);
            HuSprGrpAttrReset(obj->work[1], HUSPR_ATTR_DISPOFF);
            HuWinBGTPLvlSet(obj->work[0], 0.5f);
            HuSprGrpTPLvlSet(obj->work[1], 1.0f);
            obj->work[2] = 0;
            obj->work[3] = 2;
            HuWinScaleSet(obj->work[0], 0.0f, 0.0f);
            HuSprGrpScaleSet(obj->work[1], 0.0f, 0.0f);
            break;
        case 2:
            obj->work[2]++;
            t = obj->work[2] / 20.0f;
            /* Grows past 1 and comes back to it */
            t = sin(M_PI * (120.0f * t) / 180.0) * (1.0 / sin(M_PI * 120.0 / 180.0));
            HuWinScaleSet(obj->work[0], t, t);
            HuSprGrpScaleSet(obj->work[1], t, t);
            if (obj->work[2] >= 20) {
                obj->work[2] = 0;
                obj->work[3] = 0;
            }
            break;
        case 3:
            fn_1_3128(lbl_1_bss_FC);
            obj->work[2] = 0;
            obj->work[3] = 4;
            break;
        case 4:
            obj->work[2]++;
            HuWinBGTPLvlSet(obj->work[0], 0.5f * ((15 - obj->work[2]) / 15.0f));
            HuSprGrpTPLvlSet(obj->work[1], (15 - obj->work[2]) / 15.0f);
            if (obj->work[2] >= 15) {
                obj->work[2] = 0;
                HuWinDispOff(obj->work[0]);
                HuSprGrpAttrSet(obj->work[1], HUSPR_ATTR_DISPOFF);
                obj->work[3] = 0;
            }
            break;
    }
}

HUSPR_GROUPID fn_1_FC80(u32 mess)
{
    HUSPR_GROUP *grpP;
    HuVec2f size;

    lbl_1_bss_F8 = omAddObjEx(lbl_1_bss_6C, 0x2F00, 0, 0, OM_GRP_NONE, fn_1_F968);
    lbl_1_bss_F8->work[1] = fn_1_FF58(mess);
    HuDataDirClose(DATA_instfont);
    grpP = &HuSprGrpData[lbl_1_bss_F8->work[1]];
    size.x = (grpP->work[0] + 31) & 0xFFF0;
    size.y = 48.0f;
    HuSprGrpPosSet(lbl_1_bss_F8->work[1], 288.0f, 240.0f);
    lbl_1_bss_F8->work[0] = HuWinCreate(288.0f, 240.0f, size.x, size.y, 0);
    HuWinCenterPosSet(lbl_1_bss_F8->work[0], size.x / 2.0f, size.y / 2.0f);
    HuWinBGTPLvlSet(lbl_1_bss_F8->work[0], 0.5f);
    HuWinDispOff(lbl_1_bss_F8->work[0]);
    HuSprGrpAttrSet(lbl_1_bss_F8->work[1], HUSPR_ATTR_DISPOFF);
    return lbl_1_bss_F8->work[1];
}

void fn_1_FE94(s32 dispF)
{
    if (dispF) {
        lbl_1_bss_F8->work[3] = 1;
    } else {
        lbl_1_bss_F8->work[3] = 3;
    }
}

void fn_1_FECC(void)
{
    if (lbl_1_bss_F8) {
        HuWinKill(lbl_1_bss_F8->work[0]);
        HuSprGrpKill(lbl_1_bss_F8->work[1]);
        omDelObjEx(lbl_1_bss_6C, lbl_1_bss_F8);
        lbl_1_bss_F8 = NULL;
    }
}

/* A sprite group that spells a message in the large font */
HUSPR_GROUPID fn_1_FF58(u32 nameMes)
{
    char *mesP;
    s16 width;
    s16 i;
    s16 charNum;
    s16 *posY;
    s16 *posX;
    ANIMDATA **animP;
    HUSPR_GROUPID grpId;
    HUSPR_GROUP *grpP;
    unsigned int *fileTbl;
    unsigned int file;
    HUSPRID sprId;
    s16 c;

    fileTbl = lbl_1_data_530;
    animP = HuMemDirectMalloc(HEAP_HEAP, sizeof(ANIMDATA *) * 100);
    posX = HuMemDirectMalloc(HEAP_HEAP, sizeof(s16) * 100);
    posY = HuMemDirectMalloc(HEAP_HEAP, sizeof(s16) * 100);
    mesP = HuWinMesPtrGet(nameMes);
    for (width = 0, charNum = 0; *mesP; mesP++) {
        c = *mesP;
        if (*mesP == 0x20 || *mesP == 0x10) {
            width += lbl_1_data_848[*mesP];
        } else if (*mesP >= 0x30) {
            file = fileTbl[*mesP];
            animP[charNum] = HuSprAnimRead(HuDataSelHeapReadNum(file & 0x7FFFFFFF, HU_MEMNUM_OVL, HEAP_MODEL));
            posX[charNum] = width;
            posY[charNum] = 0;
            width += lbl_1_data_848[c];
            if (file & 0x80000000) {
                posY[charNum] = 4;
            }
            charNum++;
        }
    }
    grpId = HuSprGrpCreate(charNum);
    grpP = &HuSprGrpData[grpId];
    grpP->work[0] = width;
    width = (width / 2) - 14;
    for (i = 0; i < charNum; i++) {
        sprId = HuSprCreate(animP[i], 999, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprPosSet(grpId, i, posX[i] - width, posY[i]);
    }
    HuMemDirectFree(animP);
    HuMemDirectFree(posX);
    HuMemDirectFree(posY);
    return grpId;
}
