#ifndef _REL_MYOKO_H
#define _REL_MYOKO_H

#include "game/charman.h"
#include "game/hsfex.h"

#include "REL/micquiz/micquiz.h"

#define MYOKO_HOUSE_MAX 5
#define MYOKO_CHAR_MAX 11
#define MYOKO_NPC_MAX 6
#define MYOKO_ITEM_MAX 5
#define MYOKO_MOTION_MAX 9
#define MYOKO_ANSWER_MAX 20

/* What the question asks for */
enum {
    MYOKO_QUESTION_CHAR, /* who lived in the house */
    MYOKO_QUESTION_ITEM, /* how many of an item there were */
    MYOKO_QUESTION_NPC /* how many of an enemy there were */
};

/* A house of the walk, and who and what is in front of it */
typedef struct MyokoHouse_s {
    s16 type; //0x00
    s16 charNo; //0x02
    s16 npcNo; //0x04
    s16 npcNum; //0x06
    s16 itemNo; //0x08
    s16 itemNum; //0x0A
    s16 mode; //0x0C
    HU3D_MODELID mdlId; //0x0E
    HU3D_MODELID partMdlId; //0x10
    HU3D_MOTIONID motId; //0x12
    HU3D_MODELID charMdlId; //0x14
    HU3D_MOTIONID charMotId[MYOKO_MOTION_MAX]; //0x16
    HU3D_MODELID npcMdlId[5]; //0x28
    HU3D_MODELID itemMdlId[5]; //0x32
    float work[4]; //0x3C
} MYOKO_HOUSE;

/* The scenery and the state of the walk */
typedef struct MyokoStage_s {
    HU3D_MODELID nearMdlId[2]; //0x00
    HU3D_MODELID farMdlId[2]; //0x04
    HU3D_MODELID groundMdlId; //0x08
    HU3D_MODELID frameMdlId; //0x0A
    HU3D_MODELID doorLMdlId; //0x0C
    HU3D_MODELID doorRMdlId; //0x0E
    HU3D_MODELID unk10; //0x10
    s16 mode; //0x12
    s16 timer; //0x14
    s16 loseF; //0x16
    s16 charNum; //0x18
    u8 difficulty; //0x1A
    u8 houseNo; //0x1B
    u8 scrollF : 1; //0x1C
    u8 walkF : 1;
} MYOKO_STAGE;

/* The character of the player who answers */
typedef struct MyokoPlayer_s {
    s16 charNo; //0x00
    HU3D_MODELID mdlId; //0x02
    HU3D_MOTIONID motId[MYOKO_MOTION_MAX]; //0x04
} MYOKO_PLAYER;

/* The question and the state of its answer */
typedef struct MyokoQuestion_s {
    s16 no; //0x00
    s16 answer; //0x02
    s16 type; //0x04
    s16 houseNo; //0x06
    s16 micMode; //0x08
    s16 mode; //0x0A
    s16 timer; //0x0C
    float work[4]; //0x10
} MYOKO_QUESTION;

typedef struct MyokoNpc_s {
    HU3D_MODELID mdlId; //0x00
    HU3D_MOTIONID motId[4]; //0x02
} MYOKO_NPC;

/* The pictures of the houses that the hint shows */
typedef struct MyokoPhoto_s {
    HU3D_MODELID mdlId[MYOKO_HOUSE_MAX]; //0x00
    s16 mode[MYOKO_HOUSE_MAX]; //0x0A
    s16 timer; //0x14
    s16 no; //0x16
    HU3D_ANIMID animId[MYOKO_HOUSE_MAX]; //0x18
    ANIMDATA *anim[MYOKO_HOUSE_MAX]; //0x24
    s16 copyF[MYOKO_HOUSE_MAX]; //0x38
} MYOKO_PHOTO;

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);
void fn_1_110(OMOBJ *obj);
void fn_1_148(void);
void fn_1_1F4(void);
void fn_1_220(OMOBJ *obj);
void fn_1_938(void);
s16 fn_1_16B4(void);
s16 fn_1_17A8(void);
void fn_1_1898(void);
void fn_1_1A4C(void);
void fn_1_1BAC(s32 messNo);
void fn_1_1EB4(void);
void fn_1_1F04(void);
void fn_1_2B14(s16 houseNo);
void fn_1_31CC(s16 houseNo);
void fn_1_3258(void);
s16 fn_1_45B0(s16 houseNo);
s16 fn_1_4728(s16 houseNo);
void fn_1_48C8(void);
void fn_1_5194(void);
void fn_1_5288(void);
void fn_1_7188(void);
void fn_1_71D0(void);
void fn_1_7754(void);
s16 fn_1_7FAC(void);
void fn_1_8200(void);
void fn_1_8280(s32 no);
void fn_1_829C(s16 layerNo);
void fn_1_834C(void);

#endif
