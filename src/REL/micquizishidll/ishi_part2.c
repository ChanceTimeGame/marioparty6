#include "REL/micquizishidll/ishi.h"
#include "math.h"

/* PART1 */
s32 lbl_1_bss_20;
float lbl_1_bss_8C;
HU3D_MODELID lbl_1_bss_9C[2];
HU3D_MODELID lbl_1_bss_A0;
HU3D_MODELID lbl_1_bss_A2;
HU3D_MODELID lbl_1_bss_A4;
OMOBJ *lbl_1_bss_A8;
s32 lbl_1_bss_FC;
s32 lbl_1_bss_100;
float lbl_1_bss_104;
s32 lbl_1_bss_110;
HUPROCESS *lbl_1_bss_114;
GAMEMESID lbl_1_bss_18C;
s16 lbl_1_data_458[12] = { 1 };
HuVecF lbl_1_data_470 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_47C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_488 = { 255, 255, 255, 255 };
/* PART1 END */

/* .bss comes out in reverse definition order */
s32 lbl_1_bss_1CC4; /* the page of the character select, 0 to 5 */
HU3D_MODELID lbl_1_bss_1CB0[ISHI_CHAR_MAX];
HU3D_MOTIONID lbl_1_bss_1C60[ISHI_CHAR_MAX][4];
HU3D_MODELID lbl_1_bss_1C54[ISHI_NPC_MAX];
HU3D_MOTIONID lbl_1_bss_1C24[ISHI_NPC_MAX][4];
s32 lbl_1_bss_1C18[3]; /* the characters on the page */
HUMC_CONTEXTID lbl_1_bss_1C16;
HUWINID lbl_1_bss_1C12[2]; /* the names on a page of two */
HUWINID lbl_1_bss_1C0C[3]; /* the names on a page of three */
s32 lbl_1_bss_1C08;
s32 lbl_1_bss_1C04;
HUMC_RESPONSE *lbl_1_bss_1C00;
ANIMDATA *lbl_1_bss_1BF8;
HUSPR_GROUPID lbl_1_bss_1BF4;
HuVec2f lbl_1_bss_1BEC;
s32 lbl_1_bss_1BE8;
s32 lbl_1_bss_1BE0; /* number of items */
HU3D_MODELID lbl_1_bss_1BDC;
float lbl_1_bss_1BD8;
HU3D_MODELID lbl_1_bss_1BD4;
HU3D_MODELID lbl_1_bss_1BC4[8];
HU3D_MODELID lbl_1_bss_1BB4[8];
HU3D_MODELID lbl_1_bss_1BB2;
HU3D_MODELID lbl_1_bss_1BB0;
HU3D_MODELID lbl_1_bss_1BAC[2];
s32 lbl_1_bss_1BA8;
s32 lbl_1_bss_1BA4;
s32 lbl_1_bss_1BA0; /* the item asked for */
s32 lbl_1_bss_1B9C;
s32 lbl_1_bss_1B98;
float lbl_1_bss_1B94;
float lbl_1_bss_1B90;
OMOBJ *lbl_1_bss_1B8C;
HU3D_MODELID lbl_1_bss_1B8A;
HU3D_MODELID lbl_1_bss_1B88;
HU3D_MODELID lbl_1_bss_1B86;
HU3D_MODELID lbl_1_bss_1B84;
HU3D_MODELID lbl_1_bss_1B80[2];
HU3D_MODELID lbl_1_bss_1B7E;
HU3D_MODELID lbl_1_bss_1B7C;
HUSPR_GROUPID lbl_1_bss_1B7A;
HU3D_MODELID lbl_1_bss_1B76[2];
HU3D_MODELID lbl_1_bss_1B74;
ANIMDATA *lbl_1_bss_1B6C;
HU3D_ANIMID lbl_1_bss_1B68;
float lbl_1_bss_1B64;
HU3D_ANIMID lbl_1_bss_1B60;
s32 lbl_1_bss_1B5C;
float lbl_1_bss_1B58;
float lbl_1_bss_1B54;
float lbl_1_bss_1B50;
float lbl_1_bss_1B4C;
float lbl_1_bss_1B48;
HuVecF lbl_1_bss_1B30[2];
HUPROCESS *lbl_1_bss_1B2C;
ANIMDATA *lbl_1_bss_1B28;
OMOBJ *lbl_1_bss_1B20;
OMOBJ *lbl_1_bss_1B1C;
OMOBJ *lbl_1_bss_1B18;
HU3D_MODELID lbl_1_bss_1B16;
HU3D_MODELID lbl_1_bss_1B14;
ANIMDATA *lbl_1_bss_1A74[ISHI_PANEL_MAX][2];
HU3D_ANIMID lbl_1_bss_1A4C[ISHI_PANEL_MAX];
s32 lbl_1_bss_1A48;
ISHI_PANEL lbl_1_bss_1954[ISHI_PANEL_MAX];
HU3D_MODELID lbl_1_bss_1928[ISHI_PANEL_MAX];
HU3D_MODELID lbl_1_bss_1900[ISHI_PANEL_MAX];
HU3D_MODELID lbl_1_bss_18FC[2];
HU3D_MODELID lbl_1_bss_18F8[2];
s32 lbl_1_bss_18E0;
HUPROCESS *lbl_1_bss_18DC;
s32 lbl_1_bss_18D8;
s32 lbl_1_bss_18D4;
s32 lbl_1_bss_18D0;
s32 lbl_1_bss_18CA;
HU3D_MODELID lbl_1_bss_18C6[2];
HU3D_MODELID lbl_1_bss_18C2[2];
HU3D_MODELID lbl_1_bss_18C0;
HU3D_MODELID lbl_1_bss_18BC[2];
HU3D_MODELID lbl_1_bss_18B8[2];
HU3D_MODELID lbl_1_bss_18B4[2];
s32 lbl_1_bss_18AC[2]; /* number of balls on each side */
ANIMDATA *lbl_1_bss_18A8;
HU3D_MODELID lbl_1_bss_18A6;
HU3D_MODELID lbl_1_bss_18A4;
OMOBJ *lbl_1_bss_1844[2][12];
s32 lbl_1_bss_1840;
ANIMDATA *lbl_1_bss_1830[2];
HU3D_MODELID lbl_1_bss_182A[2];
s32 lbl_1_bss_1820[2];

OM_CAMERA_VIEW lbl_1_data_1714 = { { 0.0f, 360.0f, 0.0f }, { -5.05f, 0.0f, 0.0f }, 1442.0f };
HuVecF lbl_1_data_1730 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_173C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1748 = { 0.0f, 0.0f, -400.0f };
HuVecF lbl_1_data_1754[12] = {
    { -130.0f, 150.0f, -200.0f },
    { 130.0f, 150.0f, -200.0f },
    { 130.0f, 150.0f, 200.0f },
    { -130.0f, 150.0f, 200.0f },
    { 0.0f, 300.0f, -220.0f },
    { 220.0f, 300.0f, 0.0f },
    { 0.0f, 300.0f, -220.0f },
    { -220.0f, 300.0f, 0.0f },
    { -130.0f, 450.0f, -200.0f },
    { 130.0f, 450.0f, -200.0f },
    { 130.0f, 450.0f, 200.0f },
    { -130.0f, 450.0f, 200.0f },
}; /* where the balls start, from the middle of the bowl */
u32 lbl_1_data_17E4[2] = { 0xA40068, 0xA40069 };
s32 lbl_1_data_17EC[5] = { 4, 6, 8, 10, 12 }; /* number of balls, by difficulty */
s32 lbl_1_data_1800[5] = { 1, 2, 3, 4, 5 };
HU3D_PARMAN_PARAM lbl_1_data_18FC = {
    30, 0, 3.3f, 120.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
HU3D_PARMAN_PARAM lbl_1_data_194C = {
    30, 0, 3.3f, 120.0f, 7.0f, { 0.0f, -0.05f, 0.0f }, 2.0f, 1.0f, 30.0f, 0.98f, 2,
    { { 0, 0, 0, 255 }, { 0, 0, 0, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 64, 0, 64, 64 }, { 64, 0, 64, 64 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};
u32 lbl_1_data_19A0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
s16 lbl_1_data_19BC[ISHI_PANEL_MAX][4] = {
    { -90, 0, 180, 10 },
    { -90, 10, 180, 10 },
    { -90, 20, 180, 10 },
    { -90, 30, 180, 10 },
    { -90, 40, 180, 10 },
    { -90, 50, 180, 10 },
    { -90, 60, 180, 10 },
    { -90, 70, 180, 10 },
    { -90, 80, 180, 10 },
    { -90, 90, 180, 10 },
    { -90, 100, 180, 10 },
    { -90, 110, 180, 10 },
    { -90, 120, 180, 10 },
    { -90, 130, 180, 10 },
    { -90, 140, 180, 10 },
    { -90, 150, 180, 10 },
    { -90, 160, 180, 10 },
    { -90, 170, 180, 10 },
    { -90, 180, 180, 10 },
    { -90, 190, 180, 10 },
}; /* x, y, w, h of the strips */
u32 lbl_1_data_1A5C[14][3] = {
    { 0x930000, 0x930026, 0x930028 },
    { 0x3B0000, 0x3B0026, 0x3B0028 },
    { 0xC50000, 0xC50026, 0xC50028 },
    { 0xF80000, 0xF80026, 0xF80028 },
    { 0xF10000, 0xF10026, 0xF10028 },
    { 0x190000, 0x190026, 0x190028 },
    { 0xEB0000, 0xEB0026, 0xEB0028 },
    { 0x350000, 0x350026, 0x350028 },
    { 0xD40000, 0xD40026, 0xD40028 },
    { 0xBC0000, 0xBC0026, 0xBC0028 },
    { 0x2F0000, 0x2F0026, 0x2F0028 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
u32 lbl_1_data_1B04[14][3] = {
    { 0x930000, 0x930006, 0x930028 },
    { 0x3B0000, 0x3B0006, 0x3B0028 },
    { 0xC50000, 0xC50006, 0xC50028 },
    { 0xF80000, 0xF80006, 0xF80028 },
    { 0xF10000, 0xF10006, 0xF10028 },
    { 0x190000, 0x190006, 0x190028 },
    { 0xEB0000, 0xEB0006, 0xEB0028 },
    { 0x350000, 0x350006, 0x350028 },
    { 0xD40000, 0xD40006, 0xD40028 },
    { 0xBC0000, 0xBC0006, 0xBC0028 },
    { 0x2F0000, 0x2F0006, 0x2F0028 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
u32 lbl_1_data_1BAC[14] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xD30000, 0xBB0000, 0x2E0000, 0, 0, 0 };
s32 lbl_1_data_1BE4[5] = { 4, 5, 7, 8, 10 }; /* number of changes, by difficulty */
unsigned int lbl_1_data_1BF8[4] = { 0x930000, 0x930006, 0x930028, 0 };
OM_CAMERA_VIEW lbl_1_data_1C08 = { { 0.0f, 200.0f, 0.0f }, { -2.04f, 0.0f, 0.0f }, 5890.0f };
OM_CAMERA_VIEW lbl_1_data_1C24 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 800.0f };
HuVecF lbl_1_data_1C40 = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_1C4C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1C58 = { 0.0f, 0.0f, -400.0f };
u32 lbl_1_data_1D18[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_1D34 = { { 0.0f, 268.0f, -79.0f }, { -12.5f, 0.0f, 0.0f }, 2489.45f };
OM_CAMERA_VIEW lbl_1_data_1D50 = { { 76.0f, -50.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 477.0f };
u32 lbl_1_data_1D6C[11] = { 0xA40036, 0xA40037, 0xA40038, 0xA40039, 0xA4003A, 0xA4003B, 0xA4003C, 0xA4003D, 0xA4003E, 0xA4003F, 0xA40040 };
float lbl_1_data_1D98[5][2] = {
    { 2.0f, 600.0f },
    { 1.5f, 900.0f },
    { 1.0f, 1200.0f },
    { 0.5f, 1500.0f },
    { 0.5f, 1800.0f },
}; /* the width of the gap and its time, by difficulty */
u32 lbl_1_data_1E88[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
OM_CAMERA_VIEW lbl_1_data_1EA4 = { { 0.0f, 187.0f, -86.0f }, { -22.14f, 0.0f, 0.0f }, 1911.5f };
HuVecF lbl_1_data_1EC0 = { 0.0f, 4000.0f, 0.0f };
HuVecF lbl_1_data_1ECC = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_1ED8 = { 0.0f, 0.0f, -200.0f };
u32 lbl_1_data_1EE4[8] = { 0xA4006A, 0xA4006B, 0xA4006C, 0xA4006D, 0xA4006E, 0xA4006F, 0xA40070, 0xA40071 };
s32 lbl_1_data_1F04[5] = { 4, 5, 6, 7, 8 }; /* number of items, by difficulty */
s32 lbl_1_data_1F18[5] = { 1, 2, 3, 3, 3 };
HuVecF lbl_1_data_1F2C[5][8] = {
    { { -190.0f, 100.0f, -230.0f }, { -70.0f, 100.0f, -170.0f }, { 70.0f, 100.0f, -170.0f }, { 190.0f, 100.0f, -230.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -250.0f, 100.0f, -370.0f }, { -160.0f, 100.0f, -210.0f }, { 0.0f, 100.0f, -150.0f }, { 160.0f, 100.0f, -210.0f }, { 250.0f, 100.0f, -370.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -260.0f, 100.0f, -390.0f }, { -180.0f, 100.0f, -220.0f }, { -70.0f, 100.0f, -170.0f }, { 70.0f, 100.0f, -170.0f }, { 180.0f, 100.0f, -220.0f }, { 260.0f, 100.0f, -390.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -260.0f, 100.0f, -410.0f }, { -200.0f, 100.0f, -260.0f }, { -110.0f, 100.0f, -180.0f }, { 0.0f, 100.0f, -150.0f }, { 110.0f, 100.0f, -180.0f }, { 200.0f, 100.0f, -260.0f }, { 260.0f, 100.0f, -410.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -220.0f, 100.0f, -520.0f }, { -250.0f, 100.0f, -360.0f }, { -170.0f, 100.0f, -210.0f }, { -60.0f, 100.0f, -160.0f }, { 60.0f, 100.0f, -160.0f }, { 170.0f, 100.0f, -210.0f }, { 250.0f, 100.0f, -360.0f }, { 220.0f, 100.0f, -520.0f } },
}; /* positions of the items */
u32 lbl_1_data_22E0[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
HuVec2f lbl_1_data_22FC[6] = {
    { 279.0f, 116.0f },
    { 90.0f, 113.0f },
    { 393.0f, 110.0f },
    { 514.0f, 145.0f },
    { 509.0f, 306.0f },
    { 478.0f, 315.0f },
}; /* positions of the pointer */
HuVecF lbl_1_data_232C = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_2338 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_2344 = { 0.0f, 0.0f, -400.0f };
OM_CAMERA_VIEW lbl_1_data_2350 = { { 0.0f, 245.0f, 0.0f }, { -6.3f, 0.0f, 0.0f }, 6195.0f };
u32 lbl_1_data_2370[7] = { 0xA4007A, 0xA4007B, 0xA4007C, 0xA4007D, 0xA4007E, 0xA4007F, 0xA40080 }; /* unused */
u32 lbl_1_data_238C[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 0x21000C, 0x21000D, 0x21000E, 0x21000F, 0x210010, 0x210011 };
u32 lbl_1_data_23CC[10] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xBB0000, 0x2E0000 };
u32 lbl_1_data_23F4[10] = { 0x930000, 0x3B0000, 0xC50000, 0xF80000, 0xF10000, 0x190000, 0xEB0000, 0x350000, 0xBC0000, 0x2F0000 };
u32 lbl_1_data_241C[10] = { 0x920000, 0x3A0000, 0xC40000, 0xF70000, 0xF00000, 0x180000, 0xEA0000, 0x340000, 0xBB0000, 0x2E0000 };
u32 lbl_1_data_2444[10][4] = {
    { 0x930000, 0x930001, 0x930002, 0x930024 },
    { 0x3B0000, 0x3B0001, 0x3B0002, 0x3B0024 },
    { 0xC50000, 0xC50001, 0xC50002, 0xC50024 },
    { 0xF80000, 0xF80001, 0xF80002, 0xF80024 },
    { 0xF10000, 0xF10001, 0xF10002, 0xF10024 },
    { 0x190000, 0x190001, 0x190002, 0x190024 },
    { 0xEB0000, 0xEB0001, 0xEB0002, 0xEB0024 },
    { 0x350000, 0x350001, 0x350002, 0x350024 },
    { 0xBC0000, 0xBC0001, 0xBC0002, 0xBC0024 },
    { 0x2F0000, 0x2F0001, 0x2F0002, 0x2F0024 },
};
u32 lbl_1_data_24E4[6][4] = {
    { 0xA40001, 0xA40002, 0xA40003, 0xA40004 },
    { 0xA40006, 0xA40007, 0xA40008, 0xA40009 },
    { 0xA4000B, 0xA4000C, 0xA4000D, 0xA4000E },
    { 0xA40015, 0xA40016, 0xA40017, 0xA40019 },
    { 0xA4001B, 0xA40020, 0xA40021, 0xA4001F },
    { 0xA40010, 0xA40011, 0xA40012, 0xA40013 },
};
u32 lbl_1_data_2544[6] = { 0xA40000, 0xA40005, 0xA4000A, 0xA40014, 0xA4001A, 0xA4000F };
s16 lbl_1_data_255C[16] = { 579, 555, 699, 795, 747, 483, 771, 507, 651, 531, 960, 981, 986, 992, 939, 999 }; /* the voices */
HuVecF lbl_1_data_257C = { -100.0f, 8000.0f, -400.0f };
HuVecF lbl_1_data_2588 = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_2594 = { 0.0f, 0.0f, -400.0f };
OM_CAMERA_VIEW lbl_1_data_25A0 = { { 0.0f, 195.0f, 0.0f }, { -6.3f, 0.0f, 0.0f }, 6195.0f };
HuVecF lbl_1_data_25BC[6][3] = {
    { { -75.0f, 0.0f, -150.0f }, { 75.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -75.0f, 0.0f, -150.0f }, { 75.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
    { { -150.0f, 0.0f, -150.0f }, { 0.0f, 0.0f, -150.0f }, { 150.0f, 0.0f, -150.0f } },
}; /* positions on each page */
s32 lbl_1_data_2694[6][3] = {
    { 0, 1, -1 },
    { 2, 3, 4 },
    { 2, 3, 4 },
    { 9, 10, -1 },
    { 0, 0, 0 },
    { 0, 0, 0 },
}; /* unused */

void fn_1_229E0(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_1840 = 0;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 0;
    lbl_1_bss_8C = 13.333333f;
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1714);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1730, &lbl_1_data_173C, &lbl_1_data_1748);
    Hu3DShadowTPLvlSet(0.15f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40059, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A4, 1);
    Hu3DModelLayerSet(lbl_1_bss_A4, 0);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A0, 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 1);
    Hu3DModelPosSet(lbl_1_bss_A0, 0.0f, 130.0f, 0.0f);
    Hu3DModelLayerSet(lbl_1_bss_A0, 3);
    Hu3DModelLayerSet(lbl_1_bss_9C[0], 3);
    Hu3DModelLayerSet(lbl_1_bss_9C[1], 3);
    lbl_1_bss_18C6[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40055, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18C6[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40056, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_18C6[0]);
    Hu3DModelShadowMapSet(lbl_1_bss_18C6[1]);
    lbl_1_bss_18C2[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40057, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18C2[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40058, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_18C6[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C6[1], 350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C2[0], -350.0f, 0.0f, -450.0f);
    Hu3DModelPosSet(lbl_1_bss_18C2[1], 350.0f, 0.0f, -450.0f);
    lbl_1_bss_18C0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40064, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18C0, 2);
    lbl_1_bss_18BC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40065, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18BC[0], 2);
    Hu3DModelPosSet(lbl_1_bss_18BC[0], -350.0f, 830.0f, -450.0f);
    lbl_1_bss_18BC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40065, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_18BC[1], 2);
    Hu3DModelPosSet(lbl_1_bss_18BC[1], 350.0f, 830.0f, -450.0f);
    lbl_1_bss_18AC[0] = lbl_1_data_17EC[lbl_1_bss_100];
    lbl_1_bss_18AC[1] = lbl_1_bss_18AC[0];
    if (frandmod(2)) {
        lbl_1_bss_18AC[1]--;
        lbl_1_bss_18CA = 0;
    } else {
        lbl_1_bss_18AC[0] -= 1;
        lbl_1_bss_18CA = 1;
    }
    mqFn_122C(lbl_1_bss_18CA);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            lbl_1_bss_1844[i][j] = 0;
        }
    }
    lbl_1_bss_1820[0] = frandmod(2);
    lbl_1_bss_1820[1] = frandmod(2);
    lbl_1_bss_1830[0] = HuSprAnimRead(HuDataReadNum(lbl_1_data_17E4[lbl_1_bss_1820[0]], HU_MEMNUM_OVL));
    lbl_1_bss_1830[1] = HuSprAnimRead(HuDataReadNum(lbl_1_data_17E4[lbl_1_bss_1820[1]], HU_MEMNUM_OVL));
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1820[i] == 0) {
            lbl_1_bss_18B8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40066, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_18B4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40062, HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            lbl_1_bss_18B8[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40067, HU_MEMNUM_OVL, HEAP_MODEL));
            lbl_1_bss_18B4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40063, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        if (i == 0) {
            Hu3DModelPosSet(lbl_1_bss_18B8[i], -350.0f, 430.0f, -400.0f);
            Hu3DModelPosSet(lbl_1_bss_18B4[i], -350.0f, 430.0f, -450.0f);
        } else {
            Hu3DModelPosSet(lbl_1_bss_18B8[i], 350.0f, 430.0f, -400.0f);
            Hu3DModelPosSet(lbl_1_bss_18B4[i], 350.0f, 430.0f, -450.0f);
        }
        Hu3DModelLayerSet(lbl_1_bss_18B8[i], 1);
        Hu3DModelScaleSet(lbl_1_bss_18B8[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_18B4[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_18B8[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_18B8[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_18B4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(lbl_1_bss_18B4[i], HU3D_MOTATTR_PAUSE);
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            lbl_1_bss_1844[i][j] = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_239D4);
            lbl_1_bss_1844[i][j]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_BALL), HU_MEMNUM_OVL);
            lbl_1_bss_1844[i][j]->work[0] = lbl_1_bss_1820[i];
            lbl_1_bss_1844[i][j]->work[1] = j;
            lbl_1_bss_1844[i][j]->work[2] = i;
        }
    }
    if (lbl_1_bss_18AC[0] > lbl_1_bss_18AC[1]) {
        OSReport("COMP ANSER:LEFT\n");
    } else {
        OSReport("COMP ANSER:RIGHT\n");
    }
    OSReport("COMP LEFT:%d RIGHT:%d\n", lbl_1_bss_18AC[0], lbl_1_bss_18AC[1], lbl_1_bss_18AC);
    lbl_1_bss_18A8 = HuSprAnimRead(HuDataSelHeapReadNum(0xa4005f, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18A6 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40060, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40061, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_18A6, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_18A4, HU3D_ATTR_DISPOFF);
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(5);
    HuPrcChildCreate(fn_1_255E8, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_23878, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(103);
}

void fn_1_23878(void)
{
    float value;
    float value2;

    value2 = 0.0f;
    value = value2;
    while (1) {
        HuPrcVSleep();
        value += 1.0f;
        value2 += 0.5f;
        Hu3DModelRotSet(lbl_1_bss_18C6[0], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C6[1], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18BC[0], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18BC[1], 0.0f, value, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C2[0], 0.0f, -value2, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_18C2[1], 0.0f, -value2, 0.0f);
    }
}

void fn_1_239D4(OMOBJ *obj)
{
    ISHI_BALL *ball;
    float angle;
    float value;
    float value2;
    double value3;

    ball = obj->data;
    if (!obj->work[0]) {
        ball->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40062, HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        ball->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40063, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DModelShadowSet(ball->modelId);
    ball->mode = 4;
    ball->type = obj->work[0];
    ball->no = obj->work[1];
    ball->side = obj->work[2];
    ball->pos.x = ball->pos.y = ball->pos.z = 1000000.0f;
    value = 2.0f * frandf();
    value2 = frandf();
    if (ball->side == 0) {
        ball->target.x = 10.0 * (value2 * sin(M_PI * value)) - 350.0;
    } else {
        ball->target.x = 350.0 + 10.0 * (value2 * sin(M_PI * value));
    }
    ball->target.y = 130.0 + (300.0 + 50.0 * (value2 * cos(M_PI * value)));
    ball->target.z = 50.0 * (value2 * cos(M_PI * value)) - 450.0;
    ball->moveF = 1;
    ball->timer = 0;
    angle = 1.4117647f * (float)(u8)frand();
    value3 = cos(M_PI * angle / 180.0);
    ball->vel.x = sin(M_PI * angle / 180.0) * value3;
    value3 = cos(M_PI * angle / 180.0);
    ball->vel.z = cos(M_PI * angle / 180.0) * value3;
    value3 = cos(M_PI * angle / 180.0);
    ball->vel.y = cos(M_PI * angle / 180.0) * value3;
    ball->speed = 5.0f;
    PSVECNormalize(&ball->vel, &ball->vel);
    ball->vel.x *= ball->speed;
    ball->vel.y *= ball->speed;
    ball->vel.z *= ball->speed;
    Hu3DModelAttrSet(ball->modelId, HU3D_MOTATTR_LOOP);
    fn_1_24A68(obj, &ball->pos, ball->side, ball->no);
    ball->scale.x = ball->scale.y = ball->scale.z = 0.5f;
    ball->rot.x = ball->rot.y = ball->rot.z = 0.0f;
    Hu3DModelScaleSet(ball->modelId, ball->scale.x, ball->scale.y, ball->scale.z);
    Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y, ball->pos.z);
    Hu3DModelRotSet(ball->modelId, ball->rot.x, ball->rot.y, ball->rot.z);
    obj->objFunc = fn_1_23E44;
}

void fn_1_23E44(OMOBJ *obj)
{
    ISHI_BALL *ball;

    ball = obj->data;
    if (ball->mode == 1) {
        if (ball->timer >= 60) {
            ball->timer = 0;
            ball->mode = 3;
        } else {
            ball->rot.y += 5.0f;
            ball->scale.x -= 0.01f;
            ball->scale.y -= 0.01f;
            ball->scale.z -= 0.01f;
            ball->timer++;
        }
    } else if (ball->mode == 2) {
        if (ball->timer >= 60) {
            ball->timer = 0;
            ball->mode = 4;
        } else {
            ball->rot.y += 5.0f;
            ball->scale.x += 0.01f;
            ball->scale.y += 0.01f;
            ball->scale.z += 0.01f;
            ball->timer++;
        }
    } else if (ball->mode == 3) {
        ball->rot.y += 5.0f;
    } else if (ball->mode == 5) {
        ball->moveF = 0;
        PSVECSubtract(&ball->target, &ball->pos, &ball->vel);
        ball->timer = 0;
        ball->mode = 6;
        ball->angle = 0.0f;
        ball->posStart = ball->pos;
    } else if (ball->mode == 6) {
        ball->pos.x = ball->posStart.x + ball->vel.x * sin(M_PI * ball->angle / 180.0);
        ball->pos.y = ball->posStart.y + ball->vel.y * sin(M_PI * ball->angle / 180.0);
        ball->pos.z = ball->posStart.z + ball->vel.z * sin(M_PI * ball->angle / 180.0);
        ball->scale.x = ball->scale.y = ball->scale.z = 0.5 * sin(M_PI * (90.0f - ball->angle) / 180.0);
        ball->angle += 1.0f;
        ball->timer++;
        if (ball->timer > 90) {
            ball->mode = 7;
        }
    } else {
    }
    if (ball->moveF != 0) {
        PSVECAdd(&ball->pos, &ball->vel, &ball->pos);
        fn_1_24248(&ball->pos, &ball->vel, ball->side, 50.0f, ball->speed);
        fn_1_245FC(obj, &ball->pos, &ball->vel, ball->side, 50.0f, ball->speed);
    }
    Hu3DModelScaleSet(ball->modelId, ball->scale.x, ball->scale.y, ball->scale.z);
    Hu3DModelPosSet(ball->modelId, ball->pos.x, ball->pos.y, ball->pos.z);
    Hu3DModelRotSet(ball->modelId, ball->rot.x, ball->rot.y, ball->rot.z);
}

void fn_1_24248(HuVecF *pos, HuVecF *vel, s32 side, float radius, float bounce)
{
    float value;
    float value2;
    float value4;
    HuVecF base;
    HuVecF dir;
    HuVecF posXZ;
    HuVecF center;

    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    center = base;
    center.y = 0.0f;
    value = pos->x - base.x;
    value2 = pos->z - base.z;
    value4 = sqrtf(value * value + value2 * value2);
    if (value4 > 250.0f) {
        value /= value4;
        value2 /= value4;
        pos->x = base.x + value * (300.0f - radius);
        pos->z = base.z + value2 * (300.0f - radius);
        posXZ.x = pos->x;
        posXZ.y = 0.0f;
        posXZ.z = pos->z;
        PSVECSubtract(&center, &posXZ, &dir);
        PSVECNormalize(&dir, &dir);
        C_VECReflect(vel, &dir, vel);
        vel->x *= bounce;
        vel->y *= bounce;
        vel->z *= bounce;
    }
    if (pos->y < 180.0f) {
        pos->y = 180.0f;
        vel->y *= -1.0f;
    }
    if (pos->y > 680.0f) {
        pos->y = 680.0f;
        vel->y *= -1.0f;
    }
}

void fn_1_245FC(OMOBJ *obj, HuVecF *pos, HuVecF *vel, s32 side, float radius, float speed)
{
    ISHI_BALL *ball;
    ISHI_BALL *ball2;
    s32 i;
    s32 j;
    double value3;
    float value4;
    float value5;
    float value6;
    float value7;
    HuVecF base;
    HuVecF posNew;
    HuVecF dir;

    ball = obj->data;
    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            if (lbl_1_bss_1844[i][j] != obj && lbl_1_bss_1844[i][j]) {
                ball2 = lbl_1_bss_1844[i][j]->data;
                if (fn_1_259E8(&ball->pos, &ball2->pos, 50.0f, 50.0f) != 0) {
                    value3 = sqrt((ball->pos.z - ball2->pos.z) * (ball->pos.z - ball2->pos.z) + ((ball->pos.x - ball2->pos.x) * (ball->pos.x - ball2->pos.x) + (ball->pos.y - ball2->pos.y) * (ball->pos.y - ball2->pos.y)));
                    value4 = (100.0 - value3) / speed;
                    ball->pos.x -= value4 * ball->vel.x;
                    ball->pos.y -= value4 * ball->vel.y;
                    ball->pos.z -= value4 * ball->vel.z;
                    value5 = ball->pos.x - ball2->pos.x;
                    value6 = ball->pos.y - ball2->pos.y;
                    value7 = ball->pos.z - ball2->pos.z;
                    posNew.x = ball->pos.x - value5;
                    posNew.y = ball->pos.y - value6;
                    posNew.z = ball->pos.z - value7;
                    PSVECSubtract(&ball2->pos, &ball->pos, &dir);
                    PSVECNormalize(&dir, &dir);
                    C_VECReflect(&ball->vel, &dir, &ball->vel);
                    ball->vel.x *= ball->speed;
                    ball->vel.y *= ball->speed;
                    ball->vel.z *= ball->speed;
                }
            }
        }
    }
}

void fn_1_24A68(OMOBJ *obj, HuVecF *pos, s32 side, s32 no)
{
    HuVecF base;

    if (side == 0) {
        base.x = -350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    } else {
        base.x = 350.0f;
        base.y = 130.0f;
        base.z = -450.0f;
    }
    pos->x = base.x + lbl_1_data_1754[no].x;
    pos->y = base.y + lbl_1_data_1754[no].y;
    pos->z = base.z + lbl_1_data_1754[no].z;
}

void fn_1_24B40(void)
{
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 3;
                lbl_1_bss_104 = 0.0f;
                fn_1_235C();
            }
            break;
        case 3:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_25524();
            }
        case 4:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 8;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 5;
            } else if (mqFn_1294() == 0) {
            }
            break;
        case 5:
            lbl_1_bss_FC = 6;
            fn_1_252CC();
            break;
        case 6:
            if (lbl_1_bss_104 >= 300.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 7;
                fn_1_25368();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 7:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_1250();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 8:
            lbl_1_bss_FC = 9;
            break;
        case 9:
            lbl_1_bss_FC = 10;
            HuPrcChildCreate(fn_1_25A90, 100, 0x1800, 0, HuPrcCurrentGet());
            break;
        case 10:
            if (lbl_1_bss_1840 != 0) {
                lbl_1_bss_FC = 11;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" COMP END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_24F40(u8 left, u8 right)
{
    HUPROCESS *temp;

    temp = 0;
    temp = HuPrcCreate(fn_1_24FA4, 100, 0x1800, 0);
    temp->property = (void *)((left << 16) | (u16)right);
}

void fn_1_24FA4(void)
{
    s16 temp;
    u8 temp2;
    s16 temp3;
    s32 temp4;
    HUPROCESS *proc;
    u32 temp5;
    s32 temp6;
    u16 temp7;
    s16 temp8;
    s32 digit1;
    float angle;
    float value2;
    float value;
    float value3;
    float speed;
    HuVecF pos;

    proc = HuPrcCurrentGet();
    temp5 = (u32)proc->property;
    temp2 = temp5 >> 16;
    temp7 = temp5;
    value = value2 = 0.0f;
    value3 = 1.0f;
    speed = 2.2222223f;
    temp4 = 0;
    angle = 0.0f;
    if (temp2 >= 10) {
        temp = Hu3DModelLink(lbl_1_bss_18A4);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp8 = Hu3DAnimCreate(lbl_1_bss_18A8, temp, "10fig");
        temp3 = Hu3DAnimCreate(lbl_1_bss_18A8, temp, "1fig");
        temp6 = temp2 / 10;
        digit1 = temp2 - temp6 * 10;
        Hu3DAnimBankSet(temp8, temp6);
        Hu3DAnimBankSet(temp3, digit1);
    } else {
        temp = Hu3DModelLink(lbl_1_bss_18A6);
        Hu3DModelAttrReset(temp, HU3D_ATTR_DISPOFF);
        temp3 = Hu3DAnimCreate(lbl_1_bss_18A8, temp, "1fig");
        Hu3DAnimBankSet(temp3, temp2);
    }
    if (!temp7) {
        pos.x = -350.0f;
        pos.y = 280.0f;
        pos.z = -390.0f;
    } else {
        pos.x = 350.0f;
        pos.y = 280.0f;
        pos.z = -390.0f;
    }
    Hu3DModelPosSetV(temp, &pos);
    Hu3DModelScaleSet(temp, value, value2, 1.0f);
    Hu3DModelTPLvlSet(temp, value3);
    do {
        HuPrcVSleep();
        pos.y += speed;
        value2 = sin(M_PI * angle / 180.0);
        value = value2;
        value3 = sin(M_PI * angle / 180.0);
        angle += 2.0f;
        Hu3DModelPosSetV(temp, &pos);
        Hu3DModelScaleSet(temp, value, value2, 1.0f);
        Hu3DModelTPLvlSet(temp, value3);
        temp4++;
    } while (!((float)temp4 >= 90.0f));
    Hu3DModelKill(temp);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_252CC(void)
{
    s32 j;
    s32 i;
    ISHI_BALL *ball;
    s32 temp;

    temp = lbl_1_data_1800[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 1;
        }
    }
}

void fn_1_25368(void)
{
    s32 j;
    s32 i;
    ISHI_BALL *ball;
    s32 temp;

    temp = lbl_1_data_1800[lbl_1_bss_100];
    for (i = 0; i < 2; i++) {
        for (j = 0; j < temp; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 2;
        }
    }
}

void fn_1_25404(void)
{
    s32 i;
    s32 j;
    ISHI_BALL *ball;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            ball->mode = 5;
        }
    }
}

s32 fn_1_2548C(void)
{
    s32 i;
    s32 j;
    ISHI_BALL *ball;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < lbl_1_bss_18AC[i]; j++) {
            ball = lbl_1_bss_1844[i][j]->data;
            if (ball->mode != 7) {
                return 0;
            }
        }
    }
    return 1;
}

void fn_1_25524(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_255E8(void)
{
    mqFn_B664(5);
}

void fn_1_2560C(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[0] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[0].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[0].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[0].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[0].x += 5.0f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1714);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

s32 fn_1_259E8(HuVecF *posA, HuVecF *posB, float radiusA, float radiusB)
{
    float value;
    float value2;

    value = (posB->z - posA->z) * (posB->z - posA->z) + ((posB->x - posA->x) * (posB->x - posA->x) + (posB->y - posA->y) * (posB->y - posA->y));
    value2 = (radiusA + radiusB) * (radiusA + radiusB);
    if (value < value2) {
        return 1;
    } else {
        return 0;
    }
}

void fn_1_25A90(void)
{
    s32 i;
    s32 temp;
    float angle;
    float value;
    float value2;

    temp = 0;
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_18B8[i], HU3D_ATTR_DISPOFF);
    }
    angle = 0.0f;
    value = 0.0f;
    fn_1_25404();
    while (1) {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        angle += 1.5f;
        if (angle >= 90.0f) {
            break;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelScaleSet(lbl_1_bss_18B8[i], value, value, value);
        }
    }
    angle = 0.0f;
    value = 1.0f;
    value2 = 1.0f;
    while (1) {
        HuPrcVSleep();
        value = 1.0 + sin(M_PI * angle / 180.0);
        value2 = 1.0 - sin(M_PI * angle / 180.0);
        angle += 9.0f;
        if (angle >= 90.0f) {
            break;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelScaleSet(lbl_1_bss_18B8[i], value, value, value);
            Hu3DModelTPLvlSet(lbl_1_bss_18B8[i], value2);
        }
        if (angle >= 45.0f && temp == 0) {
            temp = 1;
            fn_1_262D4(0, lbl_1_bss_1820[0]);
            fn_1_262D4(1, lbl_1_bss_1820[1]);
            fn_1_26438(-350.0f, 430.0f, -450.0f, 0, 0.0f);
            fn_1_26438(350.0f, 430.0f, -450.0f, 1, 0.0f);
            HuPrcCreate(fn_1_25DF4, 100, 0x1800, 0);
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_25DF4(void)
{
    s32 i;
    ANIMDATA *anim;
    float angle;
    float value;
    float value2;
    s16 parManId[2];

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x210001, HU_MEMNUM_OVL, HEAP_MODEL));
    HuDataDirClose(0x210000);
    parManId[0] = fn_1_26168(anim, lbl_1_bss_1820[0], 0);
    parManId[1] = fn_1_26168(anim, lbl_1_bss_1820[1], 1);
    Hu3DParManAttrSet(parManId[0], 1);
    Hu3DParManAttrSet(parManId[1], 1);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrReset(lbl_1_bss_18B4[i], HU3D_ATTR_DISPOFF);
    }
    angle = 0.0f;
    value = 0.0f;
    value2 = 0.0f;
    if (lbl_1_bss_1820[0] == 0) {
        HuAudFXPlay(1098);
    } else {
        HuAudFXPlay(1118);
    }
    if (lbl_1_bss_1820[1] == 0) {
        HuAudFXPlay(1098);
    } else {
        HuAudFXPlay(1118);
    }
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_18AC[0] > lbl_1_bss_18AC[1]) {
            value = 2.0 * sin(M_PI * angle / 180.0);
            value2 = 1.5 * sin(M_PI * angle / 180.0);
        } else {
            value = 1.5 * sin(M_PI * angle / 180.0);
            value2 = 2.0 * sin(M_PI * angle / 180.0);
        }
        angle += 3.0f;
        if (angle >= 90.0f) {
            break;
        }
        Hu3DModelScaleSet(lbl_1_bss_18B4[0], value, value, value);
        Hu3DModelScaleSet(lbl_1_bss_18B4[1], value2, value2, value2);
    }
    Hu3DParManAttrReset(parManId[0], 1);
    Hu3DParManAttrReset(parManId[1], 1);
    fn_1_24F40(lbl_1_bss_18AC[0], 0);
    fn_1_24F40(lbl_1_bss_18AC[1], 1);
    HuAudFXPlay(1325);
    HuPrcSleep(120);
    lbl_1_bss_1840 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

HU3D_MODELID fn_1_26168(ANIMDATA *anim, s32 type, s32 no)
{
    s16 temp;
    s16 temp2;
    HuVecF pos;

    if (no == 0) {
        pos.x = -350.0f;
    } else {
        pos.x = 350.0f;
    }
    pos.y = 430.0f;
    pos.z = -400.0f;
    if (type == 0) {
        temp = Hu3DParManCreate(anim, 100, &lbl_1_data_18FC);
    } else {
        temp = Hu3DParManCreate(anim, 100, &lbl_1_data_194C);
    }
    Hu3DParManAttrSet(temp, 100);
    Hu3DParManRotSet(temp, 90.0f, 0.0f, 0.0f);
    temp2 = Hu3DParManModelIDGet(temp);
    if (type == 0) {
        Hu3DParticleBlendModeSet(temp2, 1);
    } else {
        Hu3DParticleBlendModeSet(temp2, 2);
    }
    Hu3DModelLayerSet(temp2, 2);
    Hu3DModelCameraSet(temp2, 1);
    Hu3DParManPosSet(temp, pos.x, pos.y, pos.z);
    return temp;
}

void fn_1_262D4(s32 no, s32 type)
{
    HU3D_PARTICLE *particleP;
    s16 temp;
    s32 i;

    temp = lbl_1_bss_182A[no] = Hu3DParticleCreate(lbl_1_bss_1830[no], 200);
    particleP = Hu3DData[temp].hookData;
    if (type == 0) {
        Hu3DParticleBlendModeSet(temp, 1);
    } else {
        Hu3DParticleBlendModeSet(temp, 2);
    }
    Hu3DModelLayerSet(temp, 2);
    Hu3DModelPosSet(temp, 0.0f, 0.0f, 0.0f);
    Hu3DParticleAttrSet(temp, 100);
    Hu3DParticleHookSet(temp, fn_1_26558);
    for (i = 0; i < particleP->maxCnt; i++) {
        memset(&particleP->data[i].time, 0, 72);
        particleP->data[i].time = -1;
        particleP->data[i].cameraBit = 1;
    }
}

void fn_1_26438(float x, float y, float z, s32 no, float rotZ)
{
    HU3D_PARTICLE_DATA *data;
    HU3D_PARTICLE *particleP;
    s32 temp;
    s16 temp2;
    HuVecF ofs;

    temp2 = lbl_1_bss_182A[no];
    Hu3DModelRotSet(temp2, 0.0f, rotZ, 0.0f);
    Hu3DModelPosSet(temp2, x, y, z);
    particleP = Hu3DData[temp2].hookData;
    data = particleP->data;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 0.0f;
    for (temp = 0; temp < particleP->maxCnt; temp++, data++) {
        if (data->time < 0) {
            data->time = 0;
        }
    }
}

void fn_1_26558(HU3D_MODEL *modelP, HU3D_PARTICLE *particleP, Mtx mtx)
{
    HU3D_PARTICLE_DATA *data;
    s32 temp;
    s32 temp2;
    float value;
    float value2;
    s32 sp8;

    data = particleP->data;
    for (temp = 0; temp < particleP->maxCnt; temp++, data++) {
        if (data->time == 0) {
            value = 2.0f * frandf();
            value2 = frandf();
            sp8 = rand8() % 14;
            data->time++;
            data->parManId = rand8() % 32;
            data->vel.x = 8.0 * (value2 * sin(M_PI * value));
            data->vel.y = 8.0 * (value2 * cos(M_PI * value));
            data->vel.z = 0.0f;
            data->pos.x += 20.0 * (value2 * sin(M_PI * value));
            data->pos.y += 20.0 * (value2 * cos(M_PI * value));
            data->color.r = 255;
            data->color.g = 255;
            data->color.b = 255;
            data->color.a = 255;
            data->scale = rand8() % 40;
        }
        if (data->time == 1) {
            temp2 = data->color.a - 6;
            data->pos.y += data->vel.y;
            data->parManId++;
            data->pos.x += data->vel.x;
            if (temp2 <= 0) {
                temp2 = 0;
                data->scale = 0.0f;
                data->time = -1;
            }
            data->color.a = temp2;
        }
    }
}

void fn_1_26810(void)
{
    s32 j;
    s32 i;
    s32 temp;
    s32 temp2;

    lbl_1_bss_104 = 0.0f;
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_FC = 2;
    lbl_1_bss_8C = 11.111111f;
    do {
        temp = frandmod(11);
    } while (temp == 8);
    mqFn_122C(temp);
    mqFn_12B68(mqFn_9134());
    Hu3DCameraCreate(7);
    Hu3DCameraPerspectiveSet(4, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(4, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    omCameraViewSetMulti(4, &lbl_1_data_1C08);
    omCameraViewSetMulti(1, &lbl_1_data_1C24);
    omCameraViewSetMulti(2, &lbl_1_data_1C24);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 3;
    CenterM[0].y = 375.0f;
    CZoomM[0] = 5172.0f;
    CenterM[1].y = 375.0f;
    CZoomM[1] = 5172.0f;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_1C40, &lbl_1_data_1C4C, &lbl_1_data_1C58);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40034, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40035, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    Hu3DModelCameraSet(lbl_1_bss_A4, 4);
    Hu3DModelCameraSet(lbl_1_bss_A2, 4);
    lbl_1_bss_1B16 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40042, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B16, HU3D_MOTATTR_LOOP);
    Hu3DModelCameraSet(lbl_1_bss_1B16, 4);
    lbl_1_bss_1B14 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40049, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelScaleSet(lbl_1_bss_1B14, 1.5f, 1.5f, 1.5f);
    Hu3DModelPosSet(lbl_1_bss_1B14, 0.0f, 0.0f, -200.0f);
    Hu3DModelCameraSet(lbl_1_bss_1B14, 4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_A0, 4);
    Hu3DModelCameraSet(lbl_1_bss_9C[0], 4);
    Hu3DModelCameraSet(lbl_1_bss_9C[1], 4);
    lbl_1_bss_18FC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40047, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_18FC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40047, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_18FC[0], 0.0f, 0.0f, -300.0f);
    Hu3DModelCameraSet(lbl_1_bss_18FC[0], 1);
    Hu3DModelRotSet(lbl_1_bss_18FC[0], 0.0f, 180.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_18FC[1], 0.0f, 0.0f, -300.0f);
    Hu3DModelCameraSet(lbl_1_bss_18FC[1], 2);
    lbl_1_bss_18F8[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40048, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_18F8[0], 1);
    Hu3DModelScaleSet(lbl_1_bss_18F8[0], 1.5f, 1.5f, 1.5f);
    lbl_1_bss_18F8[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40048, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_18F8[1], 2);
    Hu3DModelScaleSet(lbl_1_bss_18F8[1], 1.5f, 1.5f, 1.5f);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            HuMemMemoryNumSet(lbl_1_bss_1A74[j][i] = HuSprAnimMake(180, 10, 0), HU_MEMNUM_OVL);
            lbl_1_bss_1A74[j][i]->bmp->palData = 0;
            lbl_1_bss_1A74[j][i]->bmp->palNum = 0;
            temp2 = GXGetTexBufferSize(180, 10, 6, 0, 0);
            lbl_1_bss_1A74[j][i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, temp2, HU_MEMNUM_OVL);
        }
    }
    lbl_1_bss_1B20 = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_27740);
    lbl_1_bss_1B20->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B20->work[0] = temp;
    lbl_1_bss_1B1C = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_278F4);
    lbl_1_bss_1B1C->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B1C->work[0] = temp;
    lbl_1_bss_1B18 = omAddObjEx(lbl_1_bss_114, 100, 1, 3, -1, fn_1_27AA8);
    lbl_1_bss_1B18->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(ISHI_CHAR), HU_MEMNUM_OVL);
    lbl_1_bss_1B18->work[0] = temp;
    for (j = 0; j < 20; j++) {
        lbl_1_bss_1928[j] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40045, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1928[j], 4);
        lbl_1_bss_1A4C[j] = Hu3DAnimCreate(lbl_1_bss_1A74[j][0], lbl_1_bss_1928[j], "v77_front");
        Hu3DModelPosSet(lbl_1_bss_1928[j], 0.0f, 75.0f + (375.0f - 18.75f * (float)j - 9.375f), -200.0f);
        Hu3DModelScaleSet(lbl_1_bss_1928[j], 1.5f, 1.5f, 1.5f);
        lbl_1_bss_1900[j] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40046, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_1900[j], 4);
        Hu3DModelPosSet(lbl_1_bss_1900[j], 0.0f, 75.0f + (375.0f - 18.75f * (float)j - 9.375f), -200.0f);
        Hu3DModelScaleSet(lbl_1_bss_1900[j], 1.5f, 1.5f, 1.5f);
        Hu3DModelAttrSet(lbl_1_bss_1900[j], HU3D_ATTR_DISPOFF);
        lbl_1_bss_1954[j].no = j;
        lbl_1_bss_1954[j].pairNo = -1;
        lbl_1_bss_1954[j].usedF = 0;
    }
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    Hu3DCameraLayerHookSet(4, 0, fn_1_281AC);
    Hu3DCameraLayerHookSet(2, 0, fn_1_28288);
    lbl_1_bss_18D8 = 1;
    HuPrcChildCreate(fn_1_27C7C, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_27740(OMOBJ *obj)
{
    ISHI_CHAR *charP;
    s32 i;

    charP = obj->data;
    charP->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1BAC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_29300(charP->modelId);
    for (i = 0; i < 3; i++) {
        charP->motId[i] = Hu3DJointMotion(charP->modelId, HuDataSelHeapReadNum(lbl_1_data_1A5C[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 0.0f;
    charP->pos.z = 0.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(charP->modelId, 1);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_278F4(OMOBJ *obj)
{
    ISHI_CHAR *charP;
    s32 i;

    charP = obj->data;
    charP->modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1BAC[obj->work[0]], HU_MEMNUM_OVL, HEAP_MODEL));
    fn_1_29300(charP->modelId);
    for (i = 0; i < 3; i++) {
        charP->motId[i] = Hu3DJointMotion(charP->modelId, HuDataSelHeapReadNum(lbl_1_data_1A5C[obj->work[0]][i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 0.0f;
    charP->pos.z = 0.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(charP->modelId, 2);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_27AA8(OMOBJ *obj)
{
    ISHI_CHAR *charP;

    charP = obj->data;
    charP->modelId = CharModelMotListCreate(obj->work[0], 4, lbl_1_data_1BF8, &charP->motId[0]);
    CharMotionVoiceOnSet(obj->work[0], lbl_1_data_1B04[obj->work[0]][1], 0);
    charP->unk8 = 0;
    charP->charNo = obj->work[0];
    charP->pos.x = 0.0f;
    charP->pos.y = 75.0f;
    charP->pos.z = -200.0f;
    Hu3DModelAttrSet(charP->modelId, HU3D_MOTATTR_LOOP);
    Hu3DMotionSet(charP->modelId, charP->motId[0]);
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(charP->modelId, 4);
    Hu3DModelScaleSet(charP->modelId, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_27C08;
}

void fn_1_27C08(OMOBJ *obj)
{
    ISHI_CHAR *charP;

    charP = obj->data;
    Hu3DModelPosSet(charP->modelId, charP->pos.x, charP->pos.y, charP->pos.z);
    Hu3DModelRotSet(charP->modelId, 0.0f, 0.0f, 0.0f);
}

void fn_1_27C7C(void)
{
    mqFn_B664(3);
}

void fn_1_27CA0(void)
{
    HUPROCESS *proc;
    s32 temp;

    proc = 0;
    temp = mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                fn_1_1B28();
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_280E8();
            }
            break;
        case 4:
            proc = HuPrcChildCreate(fn_1_284F0, 100, 0x1800, 0, lbl_1_bss_114);
            proc->property = (void *)lbl_1_data_1BE4[lbl_1_bss_100];
            lbl_1_bss_1A48 = 0;
            lbl_1_bss_FC = 5;
            break;
        case 5:
            if (lbl_1_bss_1A48 != 0) {
                lbl_1_bss_FC = 0;
            }
            break;
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 6;
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_18DC = HuPrcChildCreate(fn_1_28C98, 100, 0x1800, 0, lbl_1_bss_114);
                lbl_1_bss_18E0 = 1;
                mqFn_123C();
            }
            break;
        case 6:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 10;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 8;
            }
            if (temp == 1) {
                lbl_1_bss_18E0 = 0;
            } else if (temp == 0) {
                lbl_1_bss_18E0 = 1;
            }
            break;
        case 8:
            HuPrcChildCreate(fn_1_29380, 100, 0x1800, 0, lbl_1_bss_114);
            lbl_1_bss_FC = 9;
            lbl_1_bss_18E0 = 0;
            break;
        case 9:
            if (lbl_1_bss_18D0 != 0) {
                mqFn_1250();
                lbl_1_bss_FC = 6;
                lbl_1_bss_18E0 = 1;
            }
            break;
        case 10:
            lbl_1_bss_18E0 = 2;
            lbl_1_bss_FC = 11;
            break;
        case 11:
            if (lbl_1_bss_1A48 != 0) {
                HuPrcChildCreate(fn_1_294F4, 100, 0x1800, 0, lbl_1_bss_114);
                lbl_1_bss_FC = 12;
            }
            break;
        case 12:
            if (lbl_1_bss_18D4 != 0) {
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                lbl_1_bss_FC = 13;
            }
            break;
        case 13:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(4, 0);
                Hu3DCameraLayerHookReset(2, 0);
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" CUBE END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_280E8(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_281AC(s16 layerNo)
{
    s32 i;

    if (lbl_1_bss_18D8 == 0) {
        Hu3DZClear();
    } else {
        for (i = 0; i < 20; i++) {
            fn_1_28364(lbl_1_data_19BC[i][0] + 320, lbl_1_data_19BC[i][1] + 240, lbl_1_data_19BC[i][2], lbl_1_data_19BC[i][3], 6, lbl_1_bss_1A74[i][0]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_28288(s16 layerNo)
{
    s32 i;

    if (lbl_1_bss_18D8 == 0) {
        Hu3DZClear();
    } else {
        for (i = 0; i < 20; i++) {
            fn_1_28364(lbl_1_data_19BC[i][0] + 320, lbl_1_data_19BC[i][1] + 240, lbl_1_data_19BC[i][2], lbl_1_data_19BC[i][3], 6, lbl_1_bss_1A74[i][1]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_28364(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 0);
}

void fn_1_283E4(s32 *no1, s32 *no2)
{
    s32 temp;
    s32 temp2;

    do {
        temp = frandmod(20);
        temp2 = frandmod(20);
    } while (temp == temp2 || lbl_1_bss_1954[temp].no == -1 || lbl_1_bss_1954[temp2].no == -1 || lbl_1_bss_1954[temp].usedF != 0 || lbl_1_bss_1954[temp2].usedF != 0);
    *no1 = temp;
    *no2 = temp2;
    lbl_1_bss_1954[temp].usedF = 1;
    lbl_1_bss_1954[temp2].usedF = 1;
}

void fn_1_284F0(void)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 temp3;
    HUPROCESS *proc;
    ISHI_CHAR *charP;
    ISHI_CHAR *charP2;
    u32 temp6;
    float value;
    float angle;
    HuVecF pos;
    HuVecF pos2;

    proc = HuPrcCurrentGet();
    temp6 = (u32)proc->property;
    for (i = 0; i < temp6; i++) {
        fn_1_283E4(&temp, &temp2);
        Hu3DModelPosGet(lbl_1_bss_1928[temp], &pos);
        Hu3DModelPosGet(lbl_1_bss_1928[temp2], &pos2);
        angle = 0.0f;
        value = 0.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[temp], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[temp2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
        HuAudFXPlay(1327);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
            angle += 10.0f;
        } while (!(angle >= 90.0f));
        Hu3DModelPosSetV(lbl_1_bss_1928[temp], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1928[temp2], &pos);
        Hu3DModelPosSetV(lbl_1_bss_1900[temp], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1900[temp2], &pos);
        lbl_1_bss_1954[temp].pairNo = lbl_1_bss_1954[temp2].no;
        lbl_1_bss_1954[temp2].pairNo = lbl_1_bss_1954[temp].no;
        temp3 = lbl_1_bss_1954[temp].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp3]);
        lbl_1_bss_1A4C[temp3] = Hu3DAnimCreate(lbl_1_bss_1A74[temp3][1], lbl_1_bss_1928[temp3], "v77_front");
        temp3 = lbl_1_bss_1954[temp2].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp3]);
        lbl_1_bss_1A4C[temp3] = Hu3DAnimCreate(lbl_1_bss_1A74[temp3][1], lbl_1_bss_1928[temp3], "v77_front");
        angle = 90.0f;
        value = 1.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[temp], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[temp2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[temp2], value);
            angle -= 10.0f;
        } while (!(angle <= 0.0f));
    }
    angle = 0.0f;
    value = 0.0f;
    for (i = 0; i < 20; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1900[i], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
    }
    HuAudFXPlay(1328);
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
        }
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelAttrSet(lbl_1_bss_18F8[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(lbl_1_bss_18F8[1], HU3D_ATTR_DISPOFF);
    charP = lbl_1_bss_1B20->data;
    charP2 = lbl_1_bss_1B1C->data;
    Hu3DModelAttrReset(charP->modelId, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(charP2->modelId, HU3D_ATTR_DISPOFF);
    angle = 90.0f;
    value = 1.0f;
    for (i = 0; i < 20; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1900[i], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
    }
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
        }
        angle -= 3.0f;
    } while (!(angle <= 0.0f));
    for (i = 0; i < 20; i++) {
        Hu3DModelTPLvlSet(lbl_1_bss_1900[i], 0.0f);
    }
    lbl_1_bss_1A48 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_28C98(void)
{
    s32 temp;
    float value;
    float angle;
    s32 no;
    s32 no2;
    HuVecF pos;
    HuVecF pos2;

    while (1) {
        fn_1_291E4(&no, &no2);
        Hu3DModelPosGet(lbl_1_bss_1928[no], &pos);
        Hu3DModelPosGet(lbl_1_bss_1928[no2], &pos2);
        angle = 0.0f;
        value = 0.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[no], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[no2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
        HuAudFXPlay(1329);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
            angle += 0.75f;
        } while (!(angle >= 90.0f));
        Hu3DModelPosSetV(lbl_1_bss_1928[no], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1928[no2], &pos);
        Hu3DModelPosSetV(lbl_1_bss_1900[no], &pos2);
        Hu3DModelPosSetV(lbl_1_bss_1900[no2], &pos);
        lbl_1_bss_1954[no].pairNo = lbl_1_bss_1954[no].no;
        lbl_1_bss_1954[no2].pairNo = lbl_1_bss_1954[no2].no;
        temp = lbl_1_bss_1954[no].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[temp] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        temp = lbl_1_bss_1954[no2].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[temp] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        angle = 90.0f;
        value = 1.0f;
        Hu3DModelAttrReset(lbl_1_bss_1900[no], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrReset(lbl_1_bss_1900[no2], HU3D_ATTR_DISPOFF);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
        do {
            HuPrcVSleep();
            value = sin(M_PI * angle / 180.0);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no], value);
            Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], value);
            angle -= 0.75f;
        } while (!(angle <= 0.0f));
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no], 0.0f);
        Hu3DModelTPLvlSet(lbl_1_bss_1900[no2], 0.0f);
        do {
            HuPrcVSleep();
        } while (lbl_1_bss_18E0 == 0);
        if (lbl_1_bss_18E0 == 2 || fn_1_29294() != 0) {
            break;
        }
        HuPrcSleep(120);
    }
    lbl_1_bss_1A48 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_291E4(s32 *no1, s32 *no2)
{
    s32 temp;

    do {
        temp = frandmod(20);
    } while (lbl_1_bss_1954[temp].pairNo == -1 || lbl_1_bss_1954[temp].no == lbl_1_bss_1954[temp].pairNo);
    *no1 = temp;
    *no2 = lbl_1_bss_1954[temp].pairNo;
}

s32 fn_1_29294(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (lbl_1_bss_1954[i].pairNo != -1 && i != lbl_1_bss_1954[i].pairNo) {
            return 0;
        }
    }
    return 1;
}

void fn_1_29300(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 temp;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (temp = 0; temp < hsf->materialNum; temp++, material++) {
        material->color[0] = 0;
        material->color[1] = 0;
        material->color[2] = 0;
    }
}

void fn_1_29380(void)
{
    ISHI_CHAR *charP;
    s16 temp;
    ISHI_CHAR *charP2;
    s32 temp2;

    charP = lbl_1_bss_1B20->data;
    charP2 = lbl_1_bss_1B1C->data;
    temp2 = frandmod(2);
    if (temp2 == 0) {
        temp = 1;
    } else {
        temp = 2;
    }
    Hu3DMotionShiftSet(charP->modelId, charP->motId[temp], 0.0f, 8.0f, 0);
    Hu3DMotionShiftSet(charP2->modelId, charP->motId[temp], 0.0f, 8.0f, 0);
    HuPrcSleep(8);
    HuPrcSleep(120);
    HuPrcSleep(120);
    temp = 0;
    Hu3DMotionShiftSet(charP->modelId, charP->motId[temp], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    Hu3DMotionShiftSet(charP2->modelId, charP->motId[temp], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    HuPrcSleep(18);
    lbl_1_bss_18D0 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_294F4(void)
{
    s32 i;
    ISHI_CHAR *charP;
    s32 temp;
    HUPROCESS *proc;
    float angle;
    float value;
    s32 modeF[20];

    proc = 0;
    charP = lbl_1_bss_1B18->data;
    for (i = 0; i < 20; i++) {
        modeF[i] = -1;
    }
    angle = 0.0f;
    value = 0.0f;
    HuAudFXPlay(1329);
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            if (lbl_1_bss_1954[i].pairNo != -1 && lbl_1_bss_1954[i].no != lbl_1_bss_1954[i].pairNo) {
                Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
                modeF[i] = 1;
            }
        }
        angle += 0.75f;
    } while (!(angle >= 90.0f));
    for (i = 0; i < 20; i++) {
        Hu3DModelPosSet(lbl_1_bss_1928[i], 0.0f, 75.0f + (375.0f - 18.75f * (float)i - 9.375f), -200.0f);
        Hu3DModelPosSet(lbl_1_bss_1900[i], 0.0f, 75.0f + (375.0f - 18.75f * (float)i - 9.375f), -200.0f);
        temp = lbl_1_bss_1954[i].no;
        Hu3DAnimKill(lbl_1_bss_1A4C[temp]);
        lbl_1_bss_1A4C[i] = Hu3DAnimCreate(lbl_1_bss_1A74[temp][0], lbl_1_bss_1928[temp], "v77_front");
        lbl_1_bss_1954[i].pairNo = lbl_1_bss_1954[i].no;
    }
    angle = 90.0f;
    value = 1.0f;
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        for (i = 0; i < 20; i++) {
            if (modeF[i] == 1) {
                Hu3DModelTPLvlSet(lbl_1_bss_1900[i], value);
            }
        }
        angle += 0.75f;
    } while (!(angle >= 180.0f));
    for (i = 0; i < 20; i++) {
        proc = HuPrcChildCreate(fn_1_29A0C, 100, 0x1800, 0, lbl_1_bss_114);
        proc->property = (void *)i;
        HuPrcSleep(5);
    }
    HuPrcSleep(60);
    lbl_1_bss_18D8 = 0;
    for (i = 0; i < 20; i++) {
        Hu3DModelKill(lbl_1_bss_1928[i]);
    }
    Hu3DCameraScissorSet(1, 0, 0, 0, 0);
    Hu3DCameraScissorSet(2, 0, 0, 0, 0);
    HuAudFXPlay(lbl_1_data_458[charP->charNo]);
    Hu3DMotionShiftSet(charP->modelId, charP->motId[1], 0.0f, 8.0f, 0);
    HuPrcSleep(120);
    HuPrcSleep(60);
    lbl_1_bss_18D4 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_29A0C(void)
{
    s32 temp;
    HUPROCESS *proc;
    float angle;
    float value;
    HuVecF pos;

    proc = HuPrcCurrentGet();
    temp = (s32)proc->property;
    Hu3DModelPosGet(lbl_1_bss_1928[temp], &pos);
    angle = 0.0f;
    HuAudFXPlay(1330);
    do {
        HuPrcVSleep();
        value = 1000.0 * sin(M_PI * angle / 180.0);
        Hu3DModelPosSet(lbl_1_bss_1928[temp], pos.x, pos.y + value, pos.z);
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelAttrSet(lbl_1_bss_1928[temp], HU3D_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_29B20(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[2] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[2] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[2].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[2].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[2].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[2].x += 5.0f;
    }
    CRotM[2].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[2].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(4, &lbl_1_data_1C08);
    }
    CZoomM[2] += (float)((HuPadTrigL[1]) / 5);
    CZoomM[2] -= (float)((HuPadTrigR[1]) / 5);
    if ((HuPadBtn[1] & 4) != 0) {
        CenterM[2].y -= 5.0f;
    }
    if ((HuPadBtn[1] & 8) != 0) {
        CenterM[2].y += 5.0f;
    }
    if ((HuPadBtn[1] & 1) != 0) {
        CenterM[2].x -= 5.0f;
    }
    if ((HuPadBtn[1] & 2) != 0) {
        CenterM[2].x += 5.0f;
    }
    CRotM[2].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[2].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    if ((HuPadBtnDown[1] & 2048) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1C24);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[2].x, CenterM[2].y, CenterM[2].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[2].x, CRotM[2].y, CRotM[2].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[2]);
}

void fn_1_2A164(void)
{
    s32 temp;
    s32 temp2;
    s32 temp3;
    GXColor color[4] = { { 255, 0, 0, 0 }, { 0, 255, 0, 0 }, { 0, 255, 0, 0 }, { 0, 255, 255, 0 } };

    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 25.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    Hu3DCameraPerspectiveSet(2, 25.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1D50);
    omCameraViewSetMulti(2, &lbl_1_data_1D34);
    lbl_1_bss_1B8C = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_1B8C->work[0] = 2;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    lbl_1_bss_1B7E = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40032, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B7E, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1B8A = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40034, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B88 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40035, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1B8A, 0);
    Hu3DModelLayerSet(lbl_1_bss_1B88, 0);
    Hu3DModelCameraSet(lbl_1_bss_1B8A, 2);
    Hu3DModelCameraSet(lbl_1_bss_1B88, 2);
    lbl_1_bss_1B84 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B80[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1B80[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_1B84, 2);
    Hu3DModelCameraSet(lbl_1_bss_1B80[0], 2);
    Hu3DModelCameraSet(lbl_1_bss_1B80[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_1B84, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B80[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_1B80[1], 1);
    lbl_1_bss_1B86 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40033, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1B86, HU3D_MOTATTR_LOOP);
    Hu3DModelPosSet(lbl_1_bss_1B86, 0.0f, 0.0f, -20.0f);
    Hu3DModelCameraSet(lbl_1_bss_1B86, 2);
    Hu3DModelLayerSet(lbl_1_bss_1B86, 0);
    lbl_1_bss_1B7C = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40031, HU_MEMNUM_OVL, HEAP_MODEL));
    do {
        temp2 = frandmod(11);
    } while (temp2 == 8);
    lbl_1_bss_1B6C = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_1D6C[temp2], HU_MEMNUM_OVL, HEAP_MODEL));
    mqFn_122C(temp2);
    Hu3DModelCameraSet(lbl_1_bss_1B7C, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B7C, 1);
    lbl_1_bss_1B7A = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1B7A, 0, HuSprCreate(lbl_1_bss_1B6C, 10, 0));
    HuSprAttrSet(lbl_1_bss_1B7A, 0, HUSPR_ATTR_DISPOFF);
    Hu3DModelPosSet(lbl_1_bss_1B7C, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1B7C, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_1B7C, 1.0f);
    lbl_1_bss_1B68 = Hu3DAnimCreate(lbl_1_bss_1B6C, lbl_1_bss_1B7C, "mari02");
    Hu3DAnimBankSet(lbl_1_bss_1B68, 0);
    temp = frandmod(4);
    fn_1_2BDE0(lbl_1_bss_1B7C, (float)color[temp].r, (float)color[temp].g, (float)color[temp].b);
    lbl_1_bss_1B64 = 0.0f;
    lbl_1_bss_1B74 = Hu3DModelLink(lbl_1_bss_1B7E);
    Hu3DModelCameraSet(lbl_1_bss_1B74, 1);
    Hu3DModelLayerSet(lbl_1_bss_1B74, 1);
    Hu3DModelPosSet(lbl_1_bss_1B74, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1B74, HU3D_ATTR_DISPOFF);
    Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
    lbl_1_bss_1B76[0] = Hu3DModelLink(lbl_1_bss_1B7E);
    lbl_1_bss_1B76[1] = Hu3DModelLink(lbl_1_bss_1B7E);
    fn_1_2BD60(lbl_1_bss_1B76[0]);
    fn_1_2BD60(lbl_1_bss_1B76[1]);
    Hu3DModelAttrReset(lbl_1_bss_1B76[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(lbl_1_bss_1B76[1], HU3D_ATTR_DISPOFF);
    Hu3DModelCameraSet(lbl_1_bss_1B76[0], 1);
    Hu3DModelCameraSet(lbl_1_bss_1B76[1], 1);
    Hu3DModelLayerSet(lbl_1_bss_1B76[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_1B76[1], 2);
    lbl_1_bss_FC = 0;
    lbl_1_bss_18C = -1;
    lbl_1_bss_104 = 0.0f;
    HuMemMemoryNumSet(lbl_1_bss_1B28 = HuSprAnimMake(256, 256, 0), HU_MEMNUM_OVL);
    lbl_1_bss_1B28->bmp->palData = 0;
    lbl_1_bss_1B28->bmp->palNum = 0;
    temp3 = GXGetTexBufferSize(256, 256, 6, 0, 0);
    lbl_1_bss_1B28->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, temp3, HU_MEMNUM_OVL);
    lbl_1_bss_1B60 = Hu3DAnimCreate(lbl_1_bss_1B28, lbl_1_bss_1B86, "mari02");
    Hu3DCameraLayerHookSet(2, 0, fn_1_2AEBC);
    lbl_1_bss_100 = mqFn_90D4();
    mqFn_10FD0();
    lbl_1_bss_8C = 11.111111f;
    lbl_1_bss_1B58 = lbl_1_data_1D98[lbl_1_bss_100][0];
    lbl_1_bss_1B4C = 3.5f / lbl_1_data_1D98[lbl_1_bss_100][1];
    lbl_1_bss_1B5C = 1;
    Hu3DModelPosSet(lbl_1_bss_1B76[0], -(50.0f + lbl_1_bss_1B58), 0.0f, 5.0f);
    Hu3DModelPosSet(lbl_1_bss_1B76[1], 50.0f + lbl_1_bss_1B58, 0.0f, 5.0f);
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(3);
    lbl_1_bss_1B2C = HuPrcChildCreate(fn_1_2AF88, 100, 0x1800, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_2B26C, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(104);
}

void fn_1_2ADF8(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1B80[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_8C;
    pos[1].x += lbl_1_bss_8C;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_1B80[i], &pos[i]);
    }
}

void fn_1_2AEBC(s16 layerNo)
{
    fn_1_2AF08(0, 0, 256, 256, 6, lbl_1_bss_1B28->bmp->data);
    Hu3DZClear();
}

void fn_1_2AF08(s16 x, s16 y, s32 w, s32 h, s32 format, void *buf)
{
    GXSetTexCopySrc(x, y, w, h);
    GXSetTexCopyDst(w, h, format, 0);
    GXCopyTex(buf, 1);
}

void fn_1_2AF88(void)
{
    s32 i;
    s32 temp;
    float value;
    HuVecF pos[2];

    temp = 1;
    value = 0.0f;
    lbl_1_bss_1B50 = 0.0f;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1B76[i], &pos[i]);
    }
    while (1) {
        HuPrcVSleep();
        if (lbl_1_bss_1B5C != 1) {
            value += lbl_1_bss_1B50;
            if (temp != 0) {
                if (value >= 50.0f) {
                    HuAudFXPlay(1326);
                    temp = 0;
                    value = 50.0f;
                    lbl_1_bss_1B50 = -lbl_1_bss_1B54;
                } else {
                    lbl_1_bss_1B50 = lbl_1_bss_1B54;
                }
            } else if (value <= -50.0f) {
                HuAudFXPlay(1326);
                temp = 1;
                value = -50.0f;
                lbl_1_bss_1B50 = lbl_1_bss_1B54;
            } else {
                lbl_1_bss_1B50 = -lbl_1_bss_1B54;
            }
            pos[0].x = value - (50.0f + lbl_1_bss_1B58);
            pos[1].x = value + (50.0f + lbl_1_bss_1B58);
            if (lbl_1_bss_1B5C == 2) {
                lbl_1_bss_1B50 = 0.0f;
            }
        }
        if (lbl_1_bss_1B58 >= 100.0f) {
            lbl_1_bss_1B58 = 100.0f;
        }
        for (i = 0; i < 2; i++) {
            Hu3DModelPosSetV(lbl_1_bss_1B76[i], &pos[i]);
        }
        if (lbl_1_bss_1B5C == 0) {
            lbl_1_bss_1B54 += lbl_1_bss_1B4C;
            if (lbl_1_bss_1B54 >= 3.5f) {
                lbl_1_bss_1B54 = 3.5f;
            }
        }
    }
}

void fn_1_2B26C(void)
{
    mqFn_B664(2);
}

void fn_1_2B290(void)
{
    s32 i;
    s32 temp;
    float value;
    HuVecF pos[2];

    temp = mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
                fn_1_1730();
                mqFn_123C();
                lbl_1_bss_1B5C = 0;
            } else {
                lbl_1_bss_104 += 1.0f;
                for (i = 0; i < 2; i++) {
                    Hu3DModelPosGet(lbl_1_bss_1B80[i], &pos[i]);
                }
                pos[0].x -= lbl_1_bss_8C;
                pos[1].x += lbl_1_bss_8C;
                for (i = 0; i < 2; i++) {
                    Hu3DModelPosSetV(lbl_1_bss_1B80[i], &pos[i]);
                }
            }
            break;
        case 3:
            if (mqFn_1294() == 3 || mqFn_1294() == 4) {
                lbl_1_bss_FC = 9;
                lbl_1_bss_1B5C = 1;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 4;
            }
            if (temp == 1) {
                lbl_1_bss_1B5C = 1;
            } else if (temp == 0) {
                lbl_1_bss_1B5C = 0;
            }
            break;
        case 4:
            lbl_1_bss_1B5C = 0;
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 5;
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT_EFF\n");
            } else {
                value = sin(M_PI * (3.0f * lbl_1_bss_104) / 180.0);
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, value);
            }
            break;
        case 5:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_FC = 6;
                lbl_1_bss_1B58 = 2.0f * lbl_1_data_1D98[lbl_1_bss_100][0];
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT_OPEN\n", lbl_1_bss_100 * 8, 6, 2.0f);
            } else {
                lbl_1_bss_1B58 += 2.0f * lbl_1_data_1D98[lbl_1_bss_100][0] / 120.0f;
            }
            break;
        case 6:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_FC = 7;
                lbl_1_bss_104 = 0.0f;
                OSReport("LED_HINT\n", lbl_1_bss_104);
            }
            break;
        case 7:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 120.0f) {
                lbl_1_bss_FC = 8;
                lbl_1_bss_1B58 = lbl_1_data_1D98[lbl_1_bss_100][0];
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B58 -= lbl_1_data_1D98[lbl_1_bss_100][0] / 120.0f;
                OSReport("LED_HINT_CLOSE\n", lbl_1_bss_100 * 8, lbl_1_data_1D98[lbl_1_bss_100][0], lbl_1_bss_1B58);
            }
            break;
        case 8:
            lbl_1_bss_104 += 1.0f;
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 3;
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, 0.0f);
                lbl_1_bss_104 = 0.0f;
                mqFn_1250();
                lbl_1_bss_1B5C = 0;
            } else {
                value = sin(M_PI * (3.0f * lbl_1_bss_104) / 180.0);
                Hu3DModelTPLvlSet(lbl_1_bss_1B74, value);
            }
            break;
        case 9:
            HuPrcKill(lbl_1_bss_1B2C);
            Hu3DModelPosGet(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
            Hu3DModelPosGet(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
            lbl_1_bss_1B48 = (-50.0f + lbl_1_bss_1B58 - lbl_1_bss_1B30[0].x) / 30.0f;
            lbl_1_bss_FC = 10;
            break;
        case 10:
            if (lbl_1_bss_104 >= 30.0f) {
                lbl_1_bss_FC = 11;
                HuAudFXPlay(1331);
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B30[0].x += lbl_1_bss_1B48;
                lbl_1_bss_1B30[1].x += lbl_1_bss_1B48;
                Hu3DModelPosSetV(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
                Hu3DModelPosSetV(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_FC = 12;
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_1B30[0].x -= 2.5f;
                lbl_1_bss_1B30[1].x += 2.5f;
                Hu3DModelPosSetV(lbl_1_bss_1B76[0], &lbl_1_bss_1B30[0]);
                Hu3DModelPosSetV(lbl_1_bss_1B76[1], &lbl_1_bss_1B30[1]);
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_FC = 13;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
                lbl_1_bss_104 = 0.0f;
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 13:
            if (!WipeCheck()) {
                Hu3DCameraLayerHookReset(2, 0);
                HuSprAnimKill(lbl_1_bss_1B28);
                HuMCListenerMQKill();
                HuMCClose();
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2BD60(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 temp;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (temp = 0; temp < hsf->materialNum; temp++, material++) {
        material->color[0] = 0;
        material->color[1] = 0;
        material->color[2] = 0;
    }
}

void fn_1_2BDE0(HU3D_MODELID modelId, float r, float g, float b)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 i;
    s32 temp;
    HU3D_MODEL *modelP;
    HSF_ATTRIBUTE *attr;

    modelP = &Hu3DData[modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    Hu3DModelAmbSet(modelId, r, g, b);
    for (temp = 0; temp < hsf->materialNum; temp++, material++) {
        for (i = 0; i < material->attrNum; i++) {
            attr = &hsf->attribute[material->attr[i]];
            strcmp("vq_kao", attr->bitmap->name);
            material->color[0] = r;
            material->color[1] = g;
            material->color[2] = b;
        }
    }
}

void fn_1_2BEF8(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[1]) / 40);
    CZoomM[0] -= (float)((HuPadTrigR[1]) / 40);
    if ((HuPadBtn[1] & 4) != 0) {
        CenterM[0].y -= 0.5f;
    }
    if ((HuPadBtn[1] & 8) != 0) {
        CenterM[0].y += 0.5f;
    }
    if ((HuPadBtn[1] & 1) != 0) {
        CenterM[0].x -= 0.5f;
    }
    if ((HuPadBtn[1] & 2) != 0) {
        CenterM[0].x += 0.5f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[1] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[1] / 44.0f);
    CZoomM[1] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[1] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[1].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[1].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[1].x -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[1].x += 5.0f;
    }
    CRotM[1].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[1].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(2, &lbl_1_data_1D34);
    }
    if ((HuPadBtnDown[1] & 2048) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1D50);
    }
    printWin(16, 40, 240, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    print8(16, 88, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[1].x, CenterM[1].y, CenterM[1].z);
    print8(16, 100, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[1].x, CRotM[1].y, CRotM[1].z);
    print8(16, 112, 1.0f, "CZoom:%.02f", CZoomM[1]);
}

void fn_1_2C624(void)
{
    s32 i;
    HuVecF pos;

    lbl_1_bss_100 = mqFn_90D4();
    lbl_1_bss_1BE0 = lbl_1_data_1F04[lbl_1_bss_100];
    fn_1_2E138();
    lbl_1_bss_1BA0 = frandmod(lbl_1_bss_1BE0);
    mqFn_122C(mqBss_258[lbl_1_bss_1BA0].unk0);
    switch (mqBss_258[lbl_1_bss_1BA0].unk0) {
        case 0:
            OSReport("    ANS:STRAWBERRY\n");
            break;
        case 1:
            OSReport("    ANS:MELON\n");
            break;
        case 2:
            OSReport("    ANS:APPLE\n");
            break;
        case 3:
            OSReport("    ANS:ORANGE\n");
            break;
        case 4:
            OSReport("    ANS:GRAPE\n");
            break;
        case 5:
            OSReport("    ANS:CHERRY\n");
            break;
        case 6:
            OSReport("    ANS:BANANA\n");
            break;
        case 7:
            OSReport("    ANS:PINE\n");
            break;
    }
    lbl_1_bss_FC = 0;
    lbl_1_bss_1BD8 = 7.7777777f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_1EA4);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(64, 64, 64);
    Hu3DShadowPosSet(&lbl_1_data_1EC0, &lbl_1_data_1ECC, &lbl_1_data_1ED8);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_1BDC = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40072, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BDC, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowMapSet(lbl_1_bss_1BDC);
    Hu3DModelLayerSet(lbl_1_bss_1BDC, 0);
    lbl_1_bss_1BD4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40074, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BD4, HU3D_ATTR_DISPOFF);
    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        pos.x = lbl_1_data_1F2C[lbl_1_bss_100][i].x;
        pos.y = lbl_1_data_1F2C[lbl_1_bss_100][i].y;
        pos.z = lbl_1_data_1F2C[lbl_1_bss_100][i].z;
        lbl_1_bss_1BC4[i] = Hu3DModelLink(lbl_1_bss_1BD4);
        Hu3DModelAttrReset(lbl_1_bss_1BC4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_1BC4[i], pos.x, pos.y, pos.z);
        Hu3DModelShadowMapSet(lbl_1_bss_1BC4[i]);
        lbl_1_bss_1BB4[i] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40078, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(lbl_1_bss_1BB4[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1BB4[i], HU3D_ATTR_DISPOFF);
        Hu3DModelPosSet(lbl_1_bss_1BB4[i], pos.x, pos.y, 40.0f + pos.z);
        mqBss_258[i].unk8 = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1EE4[mqBss_258[i].unk0], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelPosSet(mqBss_258[i].unk8, pos.x, pos.y, pos.z);
        Hu3DModelShadowSet(mqBss_258[i].unk8);
    }
    mqFn_128BC();
    lbl_1_bss_1BB2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40073, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    lbl_1_bss_1BB0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40075, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BAC[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40076, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BAC[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40077, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_1BB0, 3);
    Hu3DModelLayerSet(lbl_1_bss_1BAC[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_1BAC[1], 2);
    HuDataDirClose(0xa40000);
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_261C(lbl_1_bss_114);
    mqFn_B4A0(6);
    HuPrcChildCreate(fn_1_2CE80, 100, 0x1800, 0, lbl_1_bss_114);
    lbl_1_bss_20 = HuAudSStreamPlay(105);
}

void fn_1_2CE80(void)
{
    mqFn_CD50(6);
}

void fn_1_2CEA4(void)
{
    float value;
    float value2;
    HuVecF camPos;
    HuVecF itemPos;
    HuVecF dir;

    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            lbl_1_bss_18C = GameMesCreate(2, 0);
            lbl_1_bss_FC = 1;
            lbl_1_bss_104 = 0.0f;
            fn_1_2558();
            break;
        case 1:
            if (!GameMesStatGet(lbl_1_bss_18C)) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                mqFn_123C();
            } else {
                fn_1_2E074();
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 4:
            if (mqFn_1294() == 3) {
                lbl_1_bss_FC = 17;
            } else if (mqFn_1294() == 4) {
                lbl_1_bss_FC = 18;
            } else if (mqFn_1294() == 2) {
                lbl_1_bss_FC = 14;
            } else if (mqFn_1294() == 5) {
                lbl_1_bss_FC = 5;
                lbl_1_bss_1B9C = -1;
            }
            break;
        case 5:
            lbl_1_bss_1BA8 = mqFn_12238();
            lbl_1_bss_1BA4 = fn_1_2E29C(lbl_1_bss_1BA8);
        case 6:
            camPos.x = 0.0f;
            camPos.y = 0.0f;
            camPos.z = -410.0f;
            itemPos.x = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].x;
            itemPos.y = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].y;
            itemPos.z = lbl_1_data_1F2C[lbl_1_bss_100][lbl_1_bss_1BA4].z;
            dir.x = itemPos.x - camPos.x;
            dir.y = 0.0f;
            dir.z = itemPos.z - camPos.z;
            PSVECNormalize(&dir, &dir);
            value2 = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            value = fmod(value2, 360.0);
            if (0.0f > value) {
                value += 360.0f;
            }
            if (180.0f < value) {
                value -= 360.0f;
            }
            lbl_1_bss_1B90 = value / 90.0f;
            lbl_1_bss_1B94 = 0.0f;
            mqFn_129C8(2, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 7;
            lbl_1_bss_104 = 0.0f;
            break;
        case 7:
            if (lbl_1_bss_104 >= 90.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 8;
            } else {
                lbl_1_bss_104 += 1.0f;
                lbl_1_bss_1B94 += lbl_1_bss_1B90;
                Hu3DModelRotSet(mqBss_82, 0.0f, lbl_1_bss_1B94, 0.0f);
            }
            break;
        case 8:
            mqFn_129C8(4, 8.0f, 0);
            lbl_1_bss_104 = 0.0f;
            lbl_1_bss_FC = 9;
            break;
        case 9:
            if (lbl_1_bss_104 >= 50.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 10;
                Hu3DModelAttrSet(mqBss_82, HU3D_MOTATTR_PAUSE);
                HuPrcChildCreate(fn_1_2E2EC, 100, 0x2000, 0, lbl_1_bss_114);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 10:
            if (lbl_1_bss_104 >= 160.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 11;
                Hu3DModelAttrReset(mqBss_82, HU3D_MOTATTR_PAUSE);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 11:
            if (lbl_1_bss_104 >= 30.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 12;
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 12:
            mqFn_129C8(2, 8.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 13;
            break;
        case 13:
            if (lbl_1_bss_104 >= 90.0f) {
                lbl_1_bss_104 = 0.0f;
                if (lbl_1_bss_1B9C == -1) {
                    lbl_1_bss_FC = 4;
                } else {
                    lbl_1_bss_FC = lbl_1_bss_1B9C;
                }
                mqFn_935C();
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
            } else {
                lbl_1_bss_104 += 1.0f;
                lbl_1_bss_1B94 -= lbl_1_bss_1B90;
                Hu3DModelRotSet(mqBss_82, 0.0f, lbl_1_bss_1B94, 0.0f);
            }
            break;
        case 14:
            mqFn_129C8(5, 0.0f, 0);
            lbl_1_bss_FC = 15;
            break;
        case 15:
            if (lbl_1_bss_104 >= 47.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 16;
                fn_1_2E85C();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 16:
            if (lbl_1_bss_104 >= 200.0f) {
                mqFn_129C8(0, 8.0f, HU3D_MOTATTR_LOOP);
                lbl_1_bss_FC = 4;
                mqFn_1250();
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 17:
            lbl_1_bss_FC = 20;
            break;
        case 18:
            fn_1_2670();
            lbl_1_bss_1BA4 = lbl_1_bss_1BA0;
            lbl_1_bss_FC = 6;
            lbl_1_bss_1B9C = 21;
            lbl_1_bss_1B98 = 1;
            break;
        case 21:
            if (lbl_1_bss_104 >= 60.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 22;
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 22:
            HuAudFXPlay(971);
            mqFn_129C8(3, 16.0f, HU3D_MOTATTR_LOOP);
            lbl_1_bss_FC = 20;
            break;
        case 20:
            if (lbl_1_bss_104 >= 180.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 23;
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                HuAudSStreamFadeOut(lbl_1_bss_20, 500);
            } else {
                lbl_1_bss_104 += 1.0f;
            }
            break;
        case 23:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                OSReport(" KOOPA END==========================\n");
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2DA80(void)
{
    float angle;
    float angle2;
    float value;
    HuVecF camPos;
    HuVecF center;
    GXColor color;
    float rotZ;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[0] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[0].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[0].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[0].z -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[0].z += 5.0f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_1EA4);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
    angle = CRotM[0].x;
    angle2 = CRotM[0].y;
    rotZ = CRotM[0].z;
    value = cos(M_PI * angle / 180.0);
    camPos.x = CenterM[0].x + CZoomM[0] * (sin(M_PI * angle2 / 180.0) * value);
    camPos.y = CenterM[0].y + CZoomM[0] * -sin(M_PI * angle / 180.0);
    value = cos(M_PI * angle / 180.0);
    camPos.z = CenterM[0].z + CZoomM[0] * (cos(M_PI * angle2 / 180.0) * value);
    center.x = CenterM[0].x;
    center.y = CenterM[0].y;
    center.z = CenterM[0].z;
    print8(16, 88, 1.0f, "CAMPOS X:%.02f Y:%.02f Z:%.02f\n", camPos.x, camPos.y, camPos.z);
    print8(16, 100, 1.0f, "CAMINT X:%.02f Y:%.02f Z:%.02f\n", center.x, center.y, center.z);
}

void fn_1_2E074(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_1BAC[i], &pos[i]);
    }
    pos[0].x -= lbl_1_bss_1BD8;
    pos[1].x += lbl_1_bss_1BD8;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_1BAC[i], &pos[i]);
    }
}

void fn_1_2E138(void)
{
    s32 i;
    s32 temp;

    for (i = 0; i < 8; i++) {
        mqBss_258[i].unk0 = -1;
        mqBss_258[i].unk4 = 0;
        mqBss_258[i].unk8 = 0;
        mqBss_258[i].unkC = 1;
    }
    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        do {
            temp = frandmod(8);
        } while (fn_1_2E240(temp) == 0);
        mqBss_258[i].unk0 = temp;
        mqBss_258[i].unkC = 0;
    }
}

s32 fn_1_2E240(s32 itemNo)
{
    s32 i;

    for (i = 0; i < lbl_1_bss_1BE0; i++) {
        if (itemNo == mqBss_258[i].unk0) {
            return 0;
        }
    }
    return 1;
}

s32 fn_1_2E29C(s32 itemNo)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        if (itemNo == mqBss_258[i].unk0) {
            return i;
        }
    }
    return -1;
}

void fn_1_2E2EC(void)
{
    s32 temp;
    s32 j;
    float angle;
    float value;
    float value2;
    float value3;
    HuVecF hookPos;
    HuVecF headPos;
    HuVecF dir;
    HuVecF itemPos;
    HuVecF dist;
    HuVecF vel;

    value2 = 0.0f;
    if (lbl_1_bss_1B98 != 0) {
        temp = lbl_1_bss_1BA4;
    } else {
        temp = fn_1_2E29C(lbl_1_bss_1BA8);
    }
    fn_1_2D18(mqBss_82, "g000m0-itemhook_M", &hookPos);
    fn_1_2D18(mqBss_82, "g000m0-ns_hed", &headPos);
    PSVECSubtract(&hookPos, &headPos, &dir);
    value3 = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    Hu3DModelPosSet(lbl_1_bss_1BB2, hookPos.x, hookPos.y, hookPos.z);
    Hu3DModelRotSet(lbl_1_bss_1BB2, 15.0f, value3, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    angle = 0.0f;
    HuAudFXPlay(1332);
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_1BB2, value, value, value);
        angle += 3.0f;
    } while (!(angle >= 90.0f));
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 1.0f, 1.0f, 1.0f);
    itemPos.x = lbl_1_data_1F2C[lbl_1_bss_100][temp].x;
    itemPos.y = lbl_1_data_1F2C[lbl_1_bss_100][temp].y;
    itemPos.z = lbl_1_data_1F2C[lbl_1_bss_100][temp].z;
    PSVECSubtract(&hookPos, &itemPos, &dist);
    vel.x = dist.x / 120.0f;
    vel.y = dist.y / 120.0f;
    vel.z = dist.z / 120.0f;
    angle = 90.0f;
    for (j = 0; j < 120; j++) {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        itemPos.x += vel.x;
        itemPos.y += vel.y;
        itemPos.z += vel.z;
        angle += 0.75f;
        Hu3DModelPosSet(mqBss_258[temp].unk8, itemPos.x, itemPos.y, itemPos.z);
        Hu3DModelScaleSet(mqBss_258[temp].unk8, value, value, value);
        Hu3DModelRotSet(mqBss_258[temp].unk8, 0.0f, value2, 0.0f);
        value2 += 10.0f;
    }
    HuAudFXPlay(1333);
    mqBss_258[temp].unkC = 1;
    Hu3DModelAttrSet(mqBss_258[temp].unk8, HU3D_ATTR_DISPOFF);
    angle = 90.0f;
    do {
        HuPrcVSleep();
        value = sin(M_PI * angle / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_1BB2, value, value, value);
        angle += 3.0f;
    } while (!(angle >= 180.0f));
    Hu3DModelScaleSet(lbl_1_bss_1BB2, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_1BB2, HU3D_ATTR_DISPOFF);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2E85C(void)
{
    HuPrcChildCreate(fn_1_2E89C, 100, 0x1800, 0, lbl_1_bss_114);
}

void fn_1_2E89C(void)
{
    s32 i;
    s32 temp;
    s32 temp2;
    s32 j;
    float angle;
    float value;
    float value2;
    s32 no[5];

    temp = lbl_1_data_1F18[lbl_1_bss_100];
    for (i = 0; i < temp; i++) {
        do {
            temp2 = frandmod(lbl_1_bss_1BE0);
        } while (temp2 == lbl_1_bss_1BA0 || mqBss_258[temp2].unk4 != 0);
        no[i] = temp2;
        mqBss_258[temp2].unk4 = 1;
    }
    for (i = 0; i < temp; i++) {
        Hu3DModelAttrReset(lbl_1_bss_1BB4[no[i]], HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], 0.0f, 0.0f, 0.0f);
    }
    angle = 0.0f;
    value = 0.0f;
    do {
        HuPrcVSleep();
        value = 2.0 * sin(M_PI * angle / 180.0);
        for (i = 0; i < temp; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], value, value, value);
        }
        angle += 4.5f;
    } while (!(angle >= 90.0f));
    angle = 90.0f;
    value = 2.0f;
    do {
        HuPrcVSleep();
        value = 2.0 * sin(M_PI * angle / 180.0);
        for (i = 0; i < temp; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], value, value, value);
        }
        angle += 2.0f;
    } while (!(angle >= 150.0f));
    HuPrcSleep(60);
    for (j = 0; j < 60; j++) {
        HuPrcVSleep();
        for (i = 0; i < temp; i++) {
            fn_1_2EC80(mqBss_258[no[i]].unk8);
        }
    }
    value2 = value;
    angle = 90.0f;
    do {
        HuPrcVSleep();
        value = value2 * sin(M_PI * angle / 180.0);
        for (i = 0; i < temp; i++) {
            Hu3DModelScaleSet(lbl_1_bss_1BB4[no[i]], value, value, value);
        }
        angle += 3.0f;
    } while (!(angle >= 180.0f));
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2EC80(HU3D_MODELID modelId)
{
    HSF_MATERIAL *material;
    HSF_DATA *hsf;
    s32 temp;
    HU3D_MODEL *modelP;

    modelP = &Hu3DData[(s16)modelId];
    hsf = modelP->hsf;
    material = hsf->material;
    for (temp = 0; temp < hsf->materialNum; temp++, material++) {
        material->color[0] *= 0.9f;
        material->color[1] *= 0.9f;
        material->color[2] *= 0.9f;
    }
}

void fn_1_2EDB4(void)
{
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_2350);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_232C, &lbl_1_data_2338, &lbl_1_data_2344);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40022, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40081, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelPosSet(lbl_1_bss_9C[0], -500.0f, 0.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_9C[1], 500.0f, 0.0f, 0.0f);
    lbl_1_bss_1BF8 = HuSprAnimRead(HuDataSelHeapReadNum(0xa20032, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1BF4 = HuSprGrpCreate(1);
    HuSprGrpMemberSet(lbl_1_bss_1BF4, 0, HuSprCreate(lbl_1_bss_1BF8, 48, 2));
    HuSprAttrSet(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    HuPrcChildCreate(fn_1_2F3E4, 100, 0x1000, 0, lbl_1_bss_114);
    lbl_1_bss_1BEC.x = 0.0f;
    lbl_1_bss_1BEC.y = 0.0f;
    lbl_1_bss_1BE8 = 2;
    mqFn_10FD0();
    mqFn_12B68(mqFn_9134());
    mqFn_12D78();
    mqFn_E8A4(0);
    lbl_1_bss_FC = 0;
    HuPrcChildCreate(fn_1_2F3E4, 100, 0x1000, 0, lbl_1_bss_114);
    HuPrcChildCreate(fn_1_2F83C, 100, 0x1000, 0, lbl_1_bss_114);
    mqFn_B60C();
}

void fn_1_2F2B8(void)
{
    OMOVLHIS *his;

    his = omOvlHisGet(-1);
    mqFn_11198();
    switch (lbl_1_bss_FC) {
        case 0:
            HuPrcChildCreate(fn_1_2F368, 100, 0x1000, 0, lbl_1_bss_114);
            lbl_1_bss_FC = 1;
            break;
        case 2:
            if (!WipeCheck()) {
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_2F368(void)
{
    mqFn_F820(0);
    if (HuMCSelWinCheck() != 0) {
        mqFn_1FC0(8);
    } else {
        mqFn_1FC0(7);
    }
    fn_1_2F57C();
    HuSprAttrSet(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    lbl_1_bss_FC = 2;
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2F3E4(void)
{
    float value;
    float angle;

    angle = 0.0f;
    while (1) {
        HuPrcVSleep();
        value = 5.0 * sin(M_PI * angle / 180.0);
        if (lbl_1_bss_1BE8 == 0) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 0);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x, lbl_1_bss_1BEC.y - value);
        } else if (lbl_1_bss_1BE8 == 1) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 1);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x, lbl_1_bss_1BEC.y + value);
        } else if (lbl_1_bss_1BE8 == 2) {
            HuSprBankSet(lbl_1_bss_1BF4, 0, 2);
            HuSprPosSet(lbl_1_bss_1BF4, 0, lbl_1_bss_1BEC.x + value, lbl_1_bss_1BEC.y - value);
        }
        angle += 18.0f;
    }
}

void fn_1_2F57C(void)
{
    mqFn_1CD0(0);
    mqFn_1BAC(0x1f001e, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(0);
    HuSprAttrReset(lbl_1_bss_1BF4, 0, HUSPR_ATTR_DISPOFF);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1f001f, 1, 1);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(1);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1f0020, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(2);
    mqFn_1CD0(1);
    mqFn_1BAC(0x1f0021, 1, 1);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 0;
    fn_1_2F7F8(3);
    mqFn_1CD0(0);
    mqFn_1BAC(0x1f0023, 1, 0);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f0028, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f0029, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    mqFn_E8A4(1);
    fn_1_2F7F8(4);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f002a, 1, 2);
    mqFn_1DF0();
    lbl_1_bss_1BE8 = 1;
    fn_1_2F7F8(5);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f002b, 1, 2);
    mqFn_1DF0();
    mqFn_E8A4(0);
    HuPrcVSleep();
    mqFn_12C7C();
    mqFn_E8A4(2);
    mqFn_12A80(0);
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f002c, 1, 2);
    mqFn_1DF0();
    mqFn_1CD0(2);
    mqFn_1BAC(0x1f002d, 1, 2);
    mqFn_1DF0();
}

void fn_1_2F7F8(s32 no)
{
    lbl_1_bss_1BEC.x = lbl_1_data_22FC[no].x;
    lbl_1_bss_1BEC.y = lbl_1_data_22FC[no].y;
}

void fn_1_2F83C(void)
{
    do {
        HuPrcVSleep();
    } while ((HuPadBtnDown[0] & 0x1000) == 0);
    lbl_1_bss_FC = 2;
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_2F890(void)
{
    s32 i;
    HUWIN *winP;

    lbl_1_bss_104 += 1.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 10.0f, 10.0f, 20000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    omCameraViewSetMulti(1, &lbl_1_data_25A0);
    lbl_1_bss_A8 = omAddObjEx(lbl_1_bss_114, 0x7fda, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_A8->work[0] = 1;
    Hu3DLighInit();
    lbl_1_bss_110 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_110, &lbl_1_data_470, &lbl_1_data_47C);
    Hu3DGLightStaticSet(lbl_1_bss_110, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_110);
    Hu3DGLightColorSet(lbl_1_bss_110, lbl_1_data_488.r, lbl_1_data_488.g, lbl_1_data_488.b, lbl_1_data_488.a);
    Hu3DShadowCreate(20.0f, 10.0f, 8000.0f);
    Hu3DShadowColSet(16, 16, 16);
    Hu3DShadowPosSet(&lbl_1_data_257C, &lbl_1_data_2588, &lbl_1_data_2594);
    Hu3DShadowTPLvlSet(0.3f);
    lbl_1_bss_A4 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40022, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A2 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa40081, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A4);
    lbl_1_bss_A0 = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002b, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002c, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_9C[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xa4002d, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1CC4 = 0;
    for (i = 0; i < 10; i++) {
        lbl_1_bss_1CB0[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_1C54[i] = -1;
    }
    fn_1_31548(0);
    mqFn_B638();
    HuMCInit(0);
    HuMCSelWinCreate(-10000.0f, 88.0f);
    lbl_1_bss_1C16 = HuMCContextCreate("/mic/ctx/micquiz_mix");
    HuMCSelWinItemSet(0x21004e, 3, 0);
    lbl_1_bss_FC = 0;
    lbl_1_bss_1C12[0] = HuWinCreate(148.0f, 150.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C12[0]];
    winP->mesRectY += 4;
    lbl_1_bss_1C12[1] = HuWinCreate(300.0f, 150.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C12[1]];
    winP->mesRectY += 4;
    for (i = 0; i < 2; i++) {
        HuWinMesSpeedSet(lbl_1_bss_1C12[i], 0);
        HuWinAttrSet(lbl_1_bss_1C12[i], 2048);
        HuWinExOpen(lbl_1_bss_1C12[i]);
        HuWinDispOff(lbl_1_bss_1C12[i]);
    }
    lbl_1_bss_1C0C[0] = HuWinCreate(148.0f, 170.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[0]];
    winP->mesRectY += 4;
    lbl_1_bss_1C0C[1] = HuWinCreate(228.0f, 120.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[1]];
    winP->mesRectY += 4;
    lbl_1_bss_1C0C[2] = HuWinCreate(300.0f, 170.0f, 121, 33, 1);
    winP = &winData[lbl_1_bss_1C0C[2]];
    winP->mesRectY += 4;
    for (i = 0; i < 3; i++) {
        HuWinMesSpeedSet(lbl_1_bss_1C0C[i], 0);
        HuWinAttrSet(lbl_1_bss_1C0C[i], 2048);
        HuWinExOpen(lbl_1_bss_1C0C[i]);
        HuWinDispOff(lbl_1_bss_1C0C[i]);
    }
}

void fn_1_2FFA4(void)
{
    switch (lbl_1_bss_FC) {
        case 0:
            if (!WipeCheck()) {
                lbl_1_bss_FC = 1;
                HuPrcChildCreate(fn_1_326F0, 100, 0x1800, 0, lbl_1_bss_114);
                HuPrcChildCreate(fn_1_31F4C, 100, 0x1800, 0, lbl_1_bss_114);
            }
            break;
        case 1:
            if (lbl_1_bss_1C04 != 0) {
                lbl_1_bss_FC = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_104 >= 45.0f) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 3;
                fn_1_30FD8(0);
                fn_1_3066C(1, 0);
            } else {
                lbl_1_bss_104 += 1.0f;
                fn_1_301DC();
            }
            break;
        case 3:
            if (lbl_1_bss_1C08 != 0) {
                lbl_1_bss_104 = 0.0f;
                lbl_1_bss_FC = 4;
                OSReport("                           START2\n");
                HuPrcChildCreate(fn_1_31DF0, 100, 0x1800, 0, lbl_1_bss_114);
                if (HuMCSelWinCheck() != 0) {
                    mqFn_1FC0(10);
                } else {
                    mqFn_1FC0(9);
                }
            }
            break;
        case 5:
            if (!WipeCheck()) {
                HuMCListenerMQKill();
                HuMCClose();
                omOvlReturnEx(1, 1);
            }
            break;
    }
}

void fn_1_301DC(void)
{
    s32 i;
    HuVecF pos[2];

    for (i = 0; i < 2; i++) {
        Hu3DModelPosGet(lbl_1_bss_9C[i], &pos[i]);
    }
    pos[0].x -= 8.888889f;
    pos[1].x += 8.888889f;
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSetV(lbl_1_bss_9C[i], &pos[i]);
    }
}

void fn_1_302A0(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 144;
    color.a = 192;
    CZoomM[0] += (float)((HuPadTrigL[0]) / 5);
    CZoomM[0] -= (float)((HuPadTrigR[0]) / 5);
    if ((HuPadBtn[0] & 4) != 0) {
        CenterM[0].y -= 5.0f;
    }
    if ((HuPadBtn[0] & 8) != 0) {
        CenterM[0].y += 5.0f;
    }
    if ((HuPadBtn[0] & 1) != 0) {
        CenterM[0].z -= 5.0f;
    }
    if ((HuPadBtn[0] & 2) != 0) {
        CenterM[0].z += 5.0f;
    }
    CRotM[0].x += 5.0f * ((float)HuPadSubStkY[0] / 44.0f);
    CRotM[0].y -= 5.0f * ((float)HuPadSubStkX[0] / 44.0f);
    if ((HuPadBtnDown[0] & PAD_BUTTON_Y) != 0) {
        omCameraViewSetMulti(1, &lbl_1_data_25A0);
    }
    printWin(16, 40, 384, 84, &color);
    fontcolor = 14;
    print8(16, 40, 1.0f, "Center X:%.02f Y:%.02f Z:%.02f", CenterM[0].x, CenterM[0].y, CenterM[0].z);
    print8(16, 52, 1.0f, "CRot X:%.02f Y:%.02f Z:%.02f", CRotM[0].x, CRotM[0].y, CRotM[0].z);
    print8(16, 64, 1.0f, "CZoom:%.02f", CZoomM[0]);
}

void fn_1_3066C(s32 dispF, s32 dir)
{
    s32 k;
    s16 temp;
    s32 i;
    s32 temp2;
    s32 j;
    s32 temp3;
    float value;
    float speed;
    float speed2;
    HuVecF pos;

    lbl_1_bss_1C08 = 0;
    if (lbl_1_bss_1CC4 == 0) {
        temp2 = 2;
        temp3 = 0;
    } else if (lbl_1_bss_1CC4 == 3) {
        temp2 = 2;
        temp3 = 1;
    } else {
        temp2 = 3;
        temp3 = 1;
    }
    if (dispF != 0) {
        for (i = 0; i < 3; i++) {
            HuWinDispOff(lbl_1_bss_1C0C[i]);
        }
        for (i = 0; i < 2; i++) {
            HuWinDispOff(lbl_1_bss_1C12[i]);
        }
    }
    value = 0.0f;
    speed = 9.0f;
    for (j = 0; (float)j < 10.0f; j++) {
        HuPrcVSleep();
        if (dir != 0) {
            value += speed;
        } else {
            value -= speed;
        }
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < temp2; k++) {
                temp = k + lbl_1_bss_1CC4 * 3 - temp3;
                fn_1_31C50(temp, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1CB0[temp], 0.0f, value, 0.0f);
            }
        } else {
            for (k = 0; k < temp2; k++) {
                temp = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(temp, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1C54[temp], 0.0f, value, 0.0f);
            }
        }
    }
    speed2 = 9.285714f;
    for (j = 0; (float)j < 70.0f; j++) {
        HuPrcVSleep();
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < temp2; k++) {
                temp = k + lbl_1_bss_1CC4 * 3 - temp3;
                fn_1_31C50(temp, 2, 16.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelPosGet(lbl_1_bss_1CB0[temp], &pos);
                if (dir != 0) {
                    pos.x += speed2;
                } else {
                    pos.x -= speed2;
                }
                Hu3DModelPosSet(lbl_1_bss_1CB0[temp], pos.x, pos.y, pos.z);
                if (dir != 0) {
                    Hu3DModelRotSet(lbl_1_bss_1CB0[temp], 0.0f, 90.0f, 0.0f);
                } else {
                    Hu3DModelRotSet(lbl_1_bss_1CB0[temp], 0.0f, -90.0f, 0.0f);
                }
            }
        } else {
            for (k = 0; k < temp2; k++) {
                temp = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(temp, 2, 16.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelPosGet(lbl_1_bss_1C54[temp], &pos);
                if (dir != 0) {
                    pos.x += speed2;
                } else {
                    pos.x -= speed2;
                }
                Hu3DModelPosSet(lbl_1_bss_1C54[temp], pos.x, pos.y, pos.z);
                if (dir != 0) {
                    Hu3DModelRotSet(lbl_1_bss_1C54[temp], 0.0f, 90.0f, 0.0f);
                } else {
                    Hu3DModelRotSet(lbl_1_bss_1C54[temp], 0.0f, -90.0f, 0.0f);
                }
            }
        }
    }
    speed = 9.0f;
    for (j = 0; (float)j < 10.0f; j++) {
        HuPrcVSleep();
        if (dir != 0) {
            value -= speed;
        } else {
            value += speed;
        }
        if (lbl_1_bss_1CC4 <= 3) {
            for (k = 0; k < temp2; k++) {
                temp = k + lbl_1_bss_1CC4 * 3 - temp3;
                fn_1_31C50(temp, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1CB0[temp], 0.0f, value, 0.0f);
            }
        } else {
            for (k = 0; k < temp2; k++) {
                temp = k + (lbl_1_bss_1CC4 - 4) * 3;
                fn_1_31D20(temp, 1, 8.0f, HU3D_MOTATTR_LOOP);
                Hu3DModelRotSet(lbl_1_bss_1C54[temp], 0.0f, value, 0.0f);
            }
        }
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (k = 0; k < temp2; k++) {
            temp = k + lbl_1_bss_1CC4 * 3 - temp3;
            fn_1_31C50(temp, 0, 8.0f, HU3D_MOTATTR_LOOP);
        }
    } else {
        for (k = 0; k < temp2; k++) {
            temp = k + (lbl_1_bss_1CC4 - 4) * 3;
            fn_1_31D20(temp, 0, 8.0f, HU3D_MOTATTR_LOOP);
        }
    }
    if (dispF != 0) {
        for (i = 0; i < 3; i++) {
            HuWinDispOff(lbl_1_bss_1C0C[i]);
        }
        for (i = 0; i < 2; i++) {
            HuWinDispOff(lbl_1_bss_1C12[i]);
        }
        for (k = 0; k < temp2; k++) {
            if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
                HuWinDispOn(lbl_1_bss_1C12[k]);
                HuWinMesSet(lbl_1_bss_1C12[k], lbl_1_data_238C[lbl_1_bss_1C18[k]]);
            } else {
                HuWinDispOn(lbl_1_bss_1C0C[k]);
                HuWinMesSet(lbl_1_bss_1C0C[k], lbl_1_data_238C[lbl_1_bss_1C18[k]]);
            }
        }
    }
    OSReport("                           START1\n");
    lbl_1_bss_1C08 = 1;
}

void fn_1_30FD8(s32 dir)
{
    s32 i;
    s16 temp;
    s32 temp2;
    s32 temp3;
    float value;

    if (dir != 0) {
        value = -650.0f;
    } else {
        value = 650.0f;
    }
    if (lbl_1_bss_1CC4 == 0) {
        temp2 = 2;
        temp3 = 0;
    } else if (lbl_1_bss_1CC4 == 3) {
        temp2 = 2;
        temp3 = 1;
    } else {
        temp2 = 3;
        temp3 = 1;
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_1C18[i] = -1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < temp2; i++) {
            if (lbl_1_bss_1CC4 == 0) {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3;
            } else {
                lbl_1_bss_1C18[i] = i + ((lbl_1_bss_1CC4 - 1) * 3 + 2);
            }
            temp = i + lbl_1_bss_1CC4 * 3 - temp3;
            Hu3DModelAttrReset(lbl_1_bss_1CB0[temp], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_1CB0[temp], value + lbl_1_data_25BC[lbl_1_bss_1CC4][i].x, lbl_1_data_25BC[lbl_1_bss_1CC4][i].y, lbl_1_data_25BC[lbl_1_bss_1CC4][i].z);
            fn_1_31C50(i + lbl_1_bss_1CC4 * 3 - temp3, 2, 16.0f, HU3D_MOTATTR_LOOP);
        }
    } else {
        for (i = 0; i < temp2; i++) {
            if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
                lbl_1_bss_1C18[i] = i + lbl_1_bss_1CC4 * 3;
            } else {
                lbl_1_bss_1C18[i] = i + ((lbl_1_bss_1CC4 - 4) * 3 + 10);
            }
            temp = i + (lbl_1_bss_1CC4 - 4) * 3;
            Hu3DModelAttrReset(lbl_1_bss_1C54[temp], HU3D_ATTR_DISPOFF);
            Hu3DModelPosSet(lbl_1_bss_1C54[temp], value + lbl_1_data_25BC[lbl_1_bss_1CC4][i].x, lbl_1_data_25BC[lbl_1_bss_1CC4][i].y, lbl_1_data_25BC[lbl_1_bss_1CC4][i].z);
            fn_1_31D20(i + (lbl_1_bss_1CC4 - 4) * 3, 2, 16.0f, HU3D_MOTATTR_LOOP);
        }
    }
    for (i = 0; i < 3; i++) {
        OSReport("NOW CAST:%d\n", lbl_1_bss_1C18[i]);
    }
}

void fn_1_31430(void)
{
    s32 i;
    s32 temp;
    s32 temp2;

    if (lbl_1_bss_1CC4 == 0 || lbl_1_bss_1CC4 == 3) {
        temp = 2;
        temp2 = 0;
    } else {
        temp = 3;
        temp2 = 1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < temp; i++) {
            Hu3DModelAttrSet(lbl_1_bss_1CB0[i + lbl_1_bss_1CC4 * 3 - temp2], HU3D_ATTR_DISPOFF);
        }
    } else {
        for (i = 0; i < temp; i++) {
            Hu3DModelAttrSet(lbl_1_bss_1C54[i + (lbl_1_bss_1CC4 - 4) * 3], HU3D_ATTR_DISPOFF);
        }
    }
}

void fn_1_31548(s32 no)
{
    s32 temp;
    s32 j;
    s32 i;
    s32 temp2;
    s32 temp3;

    if (no == 0) {
        temp2 = 2;
        temp3 = 0;
    } else if (no == 3) {
        temp2 = 2;
        temp3 = 1;
    } else {
        temp2 = 3;
        temp3 = 1;
    }
    if (lbl_1_bss_1CC4 <= 3) {
        for (i = 0; i < temp2; i++) {
            temp = i + no * 3 - temp3;
            if (lbl_1_bss_1CB0[temp] == -1) {
                lbl_1_bss_1CB0[temp] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_241C[temp], HU_MEMNUM_OVL, HEAP_MODEL));
                HuDataDirClose(lbl_1_data_23CC[temp]);
                for (j = 0; j < 4; j++) {
                    lbl_1_bss_1C60[temp][j] = Hu3DJointMotion(lbl_1_bss_1CB0[temp], HuDataSelHeapReadNum(lbl_1_data_2444[temp][j], HU_MEMNUM_OVL, HEAP_MODEL));
                }
                HuDataDirClose(lbl_1_data_23F4[temp]);
                Hu3DModelAttrSet(lbl_1_bss_1CB0[temp], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_1CB0[temp], HU3D_ATTR_DISPOFF);
                Hu3DMotionSet(lbl_1_bss_1CB0[temp], lbl_1_bss_1C60[temp][0]);
                Hu3DModelShadowSet(lbl_1_bss_1CB0[temp]);
            }
        }
    } else {
        for (i = 0; i < temp2; i++) {
            temp = i + (no - 4) * 3;
            if (lbl_1_bss_1C54[temp] == -1) {
                lbl_1_bss_1C54[temp] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2544[temp], HU_MEMNUM_OVL, HEAP_MODEL));
                if (temp == 4) {
                    Hu3DModelScaleSet(lbl_1_bss_1C54[temp], 0.5f, 0.5f, 0.5f);
                }
                for (j = 0; j < 4; j++) {
                    lbl_1_bss_1C24[temp][j] = Hu3DJointMotion(lbl_1_bss_1C54[temp], HuDataSelHeapReadNum(lbl_1_data_24E4[temp][j], HU_MEMNUM_OVL, HEAP_MODEL));
                }
                Hu3DModelAttrSet(lbl_1_bss_1C54[temp], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(lbl_1_bss_1C54[temp], HU3D_ATTR_DISPOFF);
                Hu3DMotionSet(lbl_1_bss_1C54[temp], lbl_1_bss_1C24[temp][0]);
                Hu3DModelShadowSet(lbl_1_bss_1C54[temp]);
            }
        }
    }
}

void fn_1_31904(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_1CB0[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_241C[i], HU_MEMNUM_OVL, HEAP_MODEL));
        HuDataDirClose(lbl_1_data_23CC[i]);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_1C60[i][j] = Hu3DJointMotion(lbl_1_bss_1CB0[i], HuDataSelHeapReadNum(lbl_1_data_2444[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        HuDataDirClose(lbl_1_data_23F4[i]);
        Hu3DModelAttrSet(lbl_1_bss_1CB0[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1CB0[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_1CB0[i], lbl_1_bss_1C60[i][0]);
        Hu3DModelShadowSet(lbl_1_bss_1CB0[i]);
    }
}

void fn_1_31AA0(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        lbl_1_bss_1C54[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_2544[i], HU_MEMNUM_OVL, HEAP_MODEL));
        if (i == 4) {
            Hu3DModelScaleSet(lbl_1_bss_1C54[i], 0.5f, 0.5f, 0.5f);
        }
        for (j = 0; j < 4; j++) {
            lbl_1_bss_1C24[i][j] = Hu3DJointMotion(lbl_1_bss_1C54[i], HuDataSelHeapReadNum(lbl_1_data_24E4[i][j], HU_MEMNUM_OVL, HEAP_MODEL));
        }
        Hu3DModelAttrSet(lbl_1_bss_1C54[i], HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(lbl_1_bss_1C54[i], HU3D_ATTR_DISPOFF);
        Hu3DMotionSet(lbl_1_bss_1C54[i], lbl_1_bss_1C24[i][0]);
        Hu3DModelShadowSet(lbl_1_bss_1C54[i]);
    }
}

void fn_1_31C50(s32 no, s32 motNo, float time, u32 attr)
{
    s16 temp;

    temp = Hu3DMotionIDGet(lbl_1_bss_1CB0[no]);
    if (temp != lbl_1_bss_1C60[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_1CB0[no], lbl_1_bss_1C60[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_31D20(s32 no, s32 motNo, float time, u32 attr)
{
    s16 temp;

    temp = Hu3DMotionIDGet(lbl_1_bss_1C54[no]);
    if (temp != lbl_1_bss_1C24[no][motNo]) {
        Hu3DMotionShiftSet(lbl_1_bss_1C54[no], lbl_1_bss_1C24[no][motNo], 0.0f, time, attr);
    }
}

void fn_1_31DF0(void)
{
    s32 temp;

    while (1) {
        HuPrcVSleep();
        temp = fn_1_3232C();
        if (HuMCSelWinCheck() != 0) {
            if (temp == 1) {
                mqFn_E8A4(0);
                fn_1_325D8();
                continue;
            }
            if (temp == 2) {
                mqFn_E8A4(0);
                fn_1_32664();
                continue;
            }
            if (temp != 3) {
                continue;
            }
            mqFn_E8A4(0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
            lbl_1_bss_FC = 5;
            break;
        }
        if (temp == -2) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (temp == -3) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (temp == -4) {
            mqFn_E8A4(0);
            HuPrcSleep(60);
        } else if (temp == 0) {
            mqFn_E8A4(0);
            fn_1_325D8();
        } else if (temp == 1) {
            mqFn_E8A4(0);
            fn_1_32664();
        } else {
            if (temp == 2) {
                mqFn_E8A4(0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
                lbl_1_bss_FC = 5;
                break;
            }
            fn_1_31FA0(temp - 3);
        }
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_31F4C(void)
{
    do {
        HuPrcVSleep();
    } while ((HuPadBtnDown[0] & 0x1000) == 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 20);
    lbl_1_bss_FC = 5;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_31FA0(s32 no)
{
    s32 temp;
    s32 i;
    s32 temp2;

    temp2 = 0;
    OSReport("plnum:%d\n", no);
    for (i = 0; i < 3; i++) {
        if (no == lbl_1_bss_1C18[i]) {
            if (no >= 10) {
                temp2 = 1;
            }
            mqFn_E8A4(0);
            if (temp2 != 0) {
                temp = no - 10;
                OSReport("ActNpc:%d\n", temp);
                HuAudFXPlay(lbl_1_data_255C[no]);
                fn_1_31D20(temp, 3, 8.0f, 0);
            } else {
                temp = no;
                OSReport("ActPl:%d\n", temp);
                HuAudFXPlay(lbl_1_data_255C[no]);
                fn_1_31C50(no, 3, 0.0f, 0);
            }
            HuPrcSleep(8);
                while (1) {
                HuPrcVSleep();
                if (temp2 != 0) {
                    if (Hu3DMotionEndCheck(lbl_1_bss_1C54[temp]) != 0) {
                        fn_1_31D20(temp, 0, 8.0f, HU3D_MOTATTR_LOOP);
                        return;
                    }
                } else if (Hu3DMotionEndCheck(lbl_1_bss_1CB0[temp]) != 0) {
                    fn_1_31C50(no, 0, 0.0f, HU3D_MOTATTR_LOOP);
                    return;
                }
            }
        }
    }
    OSReport("Nothing \n");
    mqFn_E8A4(0);
    HuPrcSleep(60);
}

s32 fn_1_3232C(void)
{
    HUPROCESS *proc;
    s32 temp;
    s32 sp8;

    proc = 0;
    sp8 = 0x490056;
    proc = HuPrcChildCreate(fn_1_32470, 100, 0x1800, 0, lbl_1_bss_114);
    mqFn_E8A4(1);
    HuMCListenerMQCreate(lbl_1_bss_1C16, 0, 0);
    HuMCListenerMQWait();
    HuPrcKill(proc);
    lbl_1_bss_1C00 = HuMCCurResponseGet();
    if (lbl_1_bss_1C00->result == 0) {
        temp = lbl_1_bss_1C00->val;
    } else {
        if (lbl_1_bss_1C00->result == -1) {
            return -2;
        }
        if (lbl_1_bss_1C00->result == -2) {
            return -2;
        }
        if (lbl_1_bss_1C00->result == -4) {
            return -3;
        }
    }
    OSReport("MIC RET:%d \n", temp);
    return temp;
}

void fn_1_32470(void)
{
    s32 temp;

    temp = 0;
    while (1) {
        HuPrcVSleep();
        if (HuMCSelWinCheck() != 0) {
            if (HuMCSelModeGet() == 1) {
                if (temp == 0) {
                    mqFn_EB68();
                    mqFn_E8A4(3);
                    temp = 1;
                }
            } else {
                temp = 0;
            }
        } else {
            if (HuMCButtonGet() != 0) {
                mqFn_EB68();
                mqFn_E8A4(3);
            } else {
                mqFn_EBC8();
            }
            if (HuMCButtonDownGet() != 0) {
                mqFn_EB68();
                mqFn_E8A4(3);
            } else {
                temp = 0;
            }
        }
    }
}

void fn_1_3250C(void)
{
    s32 winId;
    HuVec2f size;

    HuWinMesMaxSizeGet(1, &size, 0x1c003a);
    winId = HuWinExCreateFrame(-10000.0f, 200.0f, size.x, size.y, -1, 0);
    HuWinExOpen(winId);
    HuWinMesSpeedSet(winId, 0);
    HuWinAttrSet(winId, 2048);
    HuWinMesSet(winId, 0x1c003a);
    HuPrcSleep(60);
    HuWinExClose(winId);
    HuWinKill(winId);
}

void fn_1_325D8(void)
{
    fn_1_3066C(1, 0);
    lbl_1_bss_1CC4++;
    if (lbl_1_bss_1CC4 > 5) {
        lbl_1_bss_1CC4 = 0;
    }
    fn_1_31548(lbl_1_bss_1CC4);
    fn_1_30FD8(0);
    fn_1_3066C(1, 0);
}

void fn_1_32664(void)
{
    fn_1_3066C(1, 1);
    lbl_1_bss_1CC4 -= 1;
    if (lbl_1_bss_1CC4 < 0) {
        lbl_1_bss_1CC4 = 5;
    }
    fn_1_31548(lbl_1_bss_1CC4);
    fn_1_30FD8(1);
    fn_1_3066C(1, 1);
}

void fn_1_326F0(void)
{
    fn_1_32724();
    mqFn_92D4();
    fn_1_3275C();
    lbl_1_bss_1C04 = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_32724(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x220000, 1, 2);
    mqFn_1DF0();
}

void fn_1_3275C(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x220001, 1, 2);
    mqFn_1DF0();
}

void fn_1_32798(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1c0030, 1, 2);
    mqFn_1DF0();
}

void fn_1_327D4(void)
{
    mqFn_1CD0(2);
    mqFn_1BAC(0x1c0037, 1, 2);
    mqFn_1DF0();
}

