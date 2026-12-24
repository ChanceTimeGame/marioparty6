/* The variables of the quiz code that the quiz overlays share. An overlay includes this before its own variables. */

/* .bss comes out in reverse definition order */
HUSPR_GROUPID mqBss_2D8[6]; /* [0]: the answer timer with the player's face */
MICQUIZ_ENTRY mqBss_258[8];
HUPROCESS *mqBss_254; /* the quiz's main process, parent of the effects */
s32 mqBss_250;
s32 mqBss_24C;
s32 mqBss_248;
s32 mqBss_244;
s32 mqBss_240;
s32 mqBss_23C;
s32 mqBss_238;
s32 mqBss_234;
s32 mqBss_230;
s32 mqBss_22C;
s32 mqBss_228;
s32 mqBss_224;
s32 mqBss_220;
s32 mqBss_21C;
HUMC_CONTEXTID mqBss_218;
s32 mqBss_214;
HUWINID mqBss_210;
s32 mqBss_20C;
s32 mqBss_208;
s32 mqBss_204;
ANIMDATA *mqBss_200;
HUSPR_GROUPID mqBss_1F8[4];
s32 mqBss_1F4; /* the music */
float mqBss_1F0; /* position of the panel bss_178 */
float mqBss_1EC;
s32 mqBss_1E8; /* whether that panel is on the screen */
MICQUIZ_WORK *mqBss_1E4;
ANIMDATA *mqBss_1E0;
ANIMDATA *mqBss_1D8[2];
ANIMDATA *mqBss_1D4;
ANIMDATA *mqBss_1D0;
ANIMDATA *mqBss_1CC;
ANIMDATA *mqBss_1C8;
ANIMDATA *mqBss_1C4;
ANIMDATA *mqBss_1C0;
ANIMDATA *mqBss_1BC;
ANIMDATA *mqBss_1B8;
HUSPR_GROUPID mqBss_1B4;
ANIMDATA *mqBss_1B0;
ANIMDATA *mqBss_1AC;
ANIMDATA *mqBss_1A8;
ANIMDATA *mqBss_1A4;
ANIMDATA *mqBss_1A0;
ANIMDATA *mqBss_19C;
ANIMDATA *mqBss_198;
ANIMDATA *mqBss_194;
ANIMDATA *mqBss_18C[2];
HUSPR_GROUPID mqBss_18A;
HUSPR_GROUPID mqBss_180[5];
HUSPR_GROUPID mqBss_17E;
HUSPR_GROUPID mqBss_17C;
HUSPR_GROUPID mqBss_17A;
HUSPR_GROUPID mqBss_178;
HUSPR_GROUPID mqBss_176;
HUSPR_GROUPID mqBss_174;
HUSPR_GROUPID mqBss_172;
HUSPR_GROUPID mqBss_16C[3];
ANIMDATA *mqBss_15C[4];
ANIMDATA *mqBss_158;
ANIMDATA *mqBss_154;
ANIMDATA *mqBss_150;
ANIMDATA *mqBss_14C;
s32 mqBss_148; /* the camera the pause screen is drawn with */
ANIMDATA *mqBss_144;
HUSPR_GROUPID mqBss_140;
ANIMDATA *mqBss_130[4];
HUSPR_GROUPID mqBss_128[4];
ANIMDATA *mqBss_F8[4][3];
HUSPR_GROUPID mqBss_E0[4][3];
ANIMDATA *mqBss_DC;
HUSPR_GROUPID mqBss_D8;
ANIMDATA *mqBss_C8[4];
HUSPR_GROUPID mqBss_C0[4];
MGSCORE *mqBss_B8[2]; /* pause screen: the question, the number of questions */
HUWINID mqBss_B6;
HUWINID mqBss_B4;
HUPROCESS *mqBss_B0; /* mqFn_2700, the pause watcher */
s32 mqBss_AC;
s32 mqBss_A8;
ANIMDATA *mqBss_A4;
ANIMDATA *mqBss_A0;
HUSPR_GROUPID mqBss_9C; /* "right" mark */
HUSPR_GROUPID mqBss_9A; /* "wrong" mark */
GAMEMESID mqBss_98; /* start message */
HUWINID mqBss_92[3];
HUWINID mqBss_90;
HUWINID mqBss_8E;
HUWINID mqBss_8C;
HUWINID mqBss_8A;
HUWINID mqBss_88;
HUWINID mqBss_86; /* the open window */
HUSPR_GROUPID mqBss_84; /* the mark mqFn_8728 blinks */
HU3D_MODELID mqBss_82;
HU3D_MOTIONID mqBss_74[7];
HUPROCESS *mqBss_4C[10];
HUPROCESS *mqBss_24[10]; /* unused */

u32 mqData_0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 };
u32 mqData_1C[11] = { 0x9B0000, 0x9B0001, 0x9B0002, 0x9B0003, 0x9B0004, 0x9B0005, 0x9B0006, 0x9B0007, 0x9B0008, 0x9B0009, 0x9B000A };
s32 mqData_48[5] = { 10, 20, 30, 40, 50 };
u32 mqData_5C[17] = { 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x490016 };
u32 mqData_A0[18] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0x490016 };
u32 mqData_E8[17] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011, 0x490016 };
u32 mqData_12C[20] = { 0x210022, 0x210023, 0x210024, 0x210025, 0x210026, 0x210027, 0x210028, 0x210029, 0x21002A, 0x21002B, 0x21002C, 0x21002D, 0x21002E, 0x21002F, 0x210030, 0x210031, 0x210032, 0x210033, 0x210034, 0x210035 };
u32 mqData_17C[20] = { 0x21003A, 0x21003B, 0x21003C, 0x21003D, 0x21003E, 0x21003F, 0x210040, 0x210041, 0x210042, 0x210043, 0x210044, 0x210045, 0x210046, 0x210047, 0x210048, 0x210049, 0x21004A, 0x21004B, 0x21004C, 0x21004D };
u32 mqData_1CC[2] = { 0x210037, 0x210038 };
u32 mqData_1D4[8] = { 0x210019, 0x21001A, 0x21001B, 0x21001C, 0x21001D, 0x21001E, 0x21001F, 0x210020 };
s32 mqData_1F4 = -1; /* the message in the guide window */
s32 mqData_1F8 = -1;
s32 mqData_1FC[3] = { -1, -1, -1 };
HUWINID mqData_208 = -1;
HUSPR_GROUPID mqData_20A = -1;
HUSPR_GROUPID mqData_20C = -1;
HUSPR_GROUPID mqData_20E = -1;
HUSPR_GROUPID mqData_210[4] = { -1, -1, -1, -1 };
HUSPR_GROUPID mqData_218 = -1;
HUSPR_GROUPID mqData_21A = -1;
HuVec2f mqData_21C[4] = {
    { 222.0f, 40.0f },
    { 357.0f, 55.0f },
    { 227.0f, 74.0f },
    { 345.0f, 80.0f },
};
u32 mqData_23C[16] = { 0x1D0000, 0x1D0001, 0x1D0002, 0x1D0003, 0x1D0005, 0x1D0006, 0x1D0007, 0x1D0008, 0x1D000B, 0x1D000C, 0x1D000D, 0x1D000E, 0x1D000F, 0x1D0010, 0x1D0011, 0x1D0012 };
