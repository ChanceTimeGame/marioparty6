/* Retail keeps include/math.h out of this file (no sqrtf statics in its .rodata). */
#define _MATH_H
#include "REL/m646Dll/m646.h"

#define M_PI 3.141592653589793

double atan2(double y, double x);

HuVecF lbl_1_bss_84[4];
OMOBJ *lbl_1_bss_80;


void fn_1_8270(OMOBJ *obj);
void fn_1_8380(OMOBJ *obj, s32 grpNo);
void fn_1_89EC(OMOBJ *obj);
void fn_1_8ACC(OMOBJ *obj);
void fn_1_8C88(OMOBJ *obj);
s32 fn_1_8DAC(M646COLLCYL *coll);
void fn_1_8E74(void);

u32 lbl_1_data_2C0[4] = { DATANUM(DATA_m646, 0x4A), DATANUM(DATA_m646, 0x4C), DATANUM(DATA_m646, 0x4E), DATANUM(DATA_m646, 0x50) };
u32 lbl_1_data_2D0[4] = { DATANUM(DATA_m646, 0x4B), DATANUM(DATA_m646, 0x4D), DATANUM(DATA_m646, 0x4F), DATANUM(DATA_m646, 0x51) };
u32 lbl_1_data_2E0[5] = { DATANUM(DATA_m646, 0x52), DATANUM(DATA_m646, 0x54), DATANUM(DATA_m646, 0x56), DATANUM(DATA_m646, 0x58), DATANUM(DATA_m646, 0x5A) };
u32 lbl_1_data_2F4[5] = { DATANUM(DATA_m646, 0x53), DATANUM(DATA_m646, 0x55), DATANUM(DATA_m646, 0x57), DATANUM(DATA_m646, 0x59), DATANUM(DATA_m646, 0x5B) };
char lbl_1_data_308[7][0x1E] = {
    "no646matoate-n1_colA",
    "no646matoate-n2_colA",
    "no646matoate-n3_colA",
    "no646matoate-n4_colA",
    "no646matoate-n5_colA",
    "no646matoate-kaisi_colA",
    "no646matoate-luc_colA",
};
char lbl_1_data_3DA[] = "no646matoate-matkaisi_null";
char lbl_1_data_3F5[] = "no646matoate-matA_null";
char lbl_1_data_40C[] = "no646matoate-matB_null";
char lbl_1_data_423[] = "no646matoate-matC_null";
char lbl_1_data_43A[] = "no646matoate-matD_null";
char lbl_1_data_451[] = "no646matoate-matE_root";
char *lbl_1_data_468[] = { lbl_1_data_3DA, lbl_1_data_3F5, lbl_1_data_40C, lbl_1_data_423, lbl_1_data_43A, lbl_1_data_451 };
char lbl_1_data_480[] = "no646matoate-n1_nullR";
char lbl_1_data_496[] = "no646matoate-n1_nullD";
char lbl_1_data_4AC[] = "no646matoate-n1_nullE";
char lbl_1_data_4C2[] = "no646matoate-n1_nullF";
char lbl_1_data_4D8[] = "no646matoate-n1_nullG";
char *lbl_1_data_4F0[] = { lbl_1_data_496, lbl_1_data_4AC, lbl_1_data_4C2, lbl_1_data_4D8 };
char lbl_1_data_500[] = "no646matoate-n1_colD";
char lbl_1_data_515[] = "no646matoate-n1_colE";
char lbl_1_data_52A[] = "no646matoate-n1_colF";
char lbl_1_data_53F[] = "no646matoate-n1_colG";
char *lbl_1_data_554[] = { lbl_1_data_500, lbl_1_data_515, lbl_1_data_52A, lbl_1_data_53F };
char lbl_1_data_564[] = "no646matoate-n1_nullH";
char lbl_1_data_57A[] = "no646matoate-n1_nullI";
char lbl_1_data_590[] = "no646matoate-n1_nullJ";
char *lbl_1_data_5A8[] = { lbl_1_data_564, lbl_1_data_57A, lbl_1_data_590 };
char lbl_1_data_5B4[] = "no646matoate-n1_colH";
char lbl_1_data_5C9[] = "no646matoate-n1_colI";
char lbl_1_data_5DE[] = "no646matoate-n1_colJ";
char *lbl_1_data_5F4[] = { lbl_1_data_5B4, lbl_1_data_5C9, lbl_1_data_5DE };
char lbl_1_data_600[] = "no646matoate-n1_nullK";
char lbl_1_data_616[] = "no646matoate-n1_nullL";
char lbl_1_data_62C[] = "no646matoate-n1_nullM";
char *lbl_1_data_644[] = { lbl_1_data_600, lbl_1_data_616, lbl_1_data_62C };
char lbl_1_data_650[] = "no646matoate-n1_colK";
char lbl_1_data_665[] = "no646matoate-n1_colL";
char lbl_1_data_67A[] = "no646matoate-n1_colM";
char *lbl_1_data_690[] = { lbl_1_data_650, lbl_1_data_665, lbl_1_data_67A };
char lbl_1_data_69C[] = "no646matoate-n1_nullN";
char lbl_1_data_6B2[] = "no646matoate-n1_nullO";
char lbl_1_data_6C8[] = "no646matoate-n1_nullP";
char lbl_1_data_6DE[] = "no646matoate-n1_nullQ";
char *lbl_1_data_6F4[] = { lbl_1_data_69C, lbl_1_data_6B2, lbl_1_data_6C8, lbl_1_data_6DE };
char lbl_1_data_704[] = "no646matoate-n1_colN";
char lbl_1_data_719[] = "no646matoate-n1_colO";
char lbl_1_data_72E[] = "no646matoate-n1_colP";
char lbl_1_data_743[] = "no646matoate-n1_colQ";
char *lbl_1_data_758[] = { lbl_1_data_704, lbl_1_data_719, lbl_1_data_72E, lbl_1_data_743 };
char lbl_1_data_768[] = "no646matoate-n1_nullA";
char lbl_1_data_77E[] = "no646matoate-n1_nullB";
char lbl_1_data_794[] = "no646matoate-n1_nullC";
char *lbl_1_data_7AC[] = { lbl_1_data_768, lbl_1_data_77E, lbl_1_data_794 };
char lbl_1_data_7B8[] = "no646matoate-n1_colA";
char lbl_1_data_7CD[] = "no646matoate-n1_colB";
char lbl_1_data_7E2[] = "no646matoate-n1_colC";
char *lbl_1_data_7F8[] = { lbl_1_data_7B8, lbl_1_data_7CD, lbl_1_data_7E2 };
char lbl_1_data_804[] = "no646matoate-n2_nullR";
char lbl_1_data_81A[] = "no646matoate-n2_nullD";
char lbl_1_data_830[] = "no646matoate-n2_nullE";
char lbl_1_data_846[] = "no646matoate-n2_nullF";
char lbl_1_data_85C[] = "no646matoate-n2_nullG";
char *lbl_1_data_874[] = { lbl_1_data_81A, lbl_1_data_830, lbl_1_data_846, lbl_1_data_85C };
char lbl_1_data_884[] = "no646matoate-n2_colD";
char lbl_1_data_899[] = "no646matoate-n2_colE";
char lbl_1_data_8AE[] = "no646matoate-n2_colF";
char lbl_1_data_8C3[] = "no646matoate-n2_colG";
char *lbl_1_data_8D8[] = { lbl_1_data_884, lbl_1_data_899, lbl_1_data_8AE, lbl_1_data_8C3 };
char lbl_1_data_8E8[] = "no646matoate-n2_nullH";
char lbl_1_data_8FE[] = "no646matoate-n2_nullI";
char lbl_1_data_914[] = "no646matoate-n2_nullJ";
char *lbl_1_data_92C[] = { lbl_1_data_8E8, lbl_1_data_8FE, lbl_1_data_914 };
char lbl_1_data_938[] = "no646matoate-n2_colH";
char lbl_1_data_94D[] = "no646matoate-n2_colI";
char lbl_1_data_962[] = "no646matoate-n2_colJ";
char *lbl_1_data_978[] = { lbl_1_data_938, lbl_1_data_94D, lbl_1_data_962 };
char lbl_1_data_984[] = "no646matoate-n2_nullK";
char lbl_1_data_99A[] = "no646matoate-n2_nullL";
char lbl_1_data_9B0[] = "no646matoate-n2_nullM";
char *lbl_1_data_9C8[] = { lbl_1_data_984, lbl_1_data_99A, lbl_1_data_9B0 };
char lbl_1_data_9D4[] = "no646matoate-n2_colK";
char lbl_1_data_9E9[] = "no646matoate-n2_colL";
char lbl_1_data_9FE[] = "no646matoate-n2_colM";
char *lbl_1_data_A14[] = { lbl_1_data_9D4, lbl_1_data_9E9, lbl_1_data_9FE };
char lbl_1_data_A20[] = "no646matoate-n2_nullN";
char lbl_1_data_A36[] = "no646matoate-n2_nullO";
char lbl_1_data_A4C[] = "no646matoate-n2_nullP";
char lbl_1_data_A62[] = "no646matoate-n2_nullQ";
char *lbl_1_data_A78[] = { lbl_1_data_A20, lbl_1_data_A36, lbl_1_data_A4C, lbl_1_data_A62 };
char lbl_1_data_A88[] = "no646matoate-n2_colN";
char lbl_1_data_A9D[] = "no646matoate-n2_colO";
char lbl_1_data_AB2[] = "no646matoate-n2_colP";
char lbl_1_data_AC7[] = "no646matoate-n2_colQ";
char *lbl_1_data_ADC[] = { lbl_1_data_A88, lbl_1_data_A9D, lbl_1_data_AB2, lbl_1_data_AC7 };
char lbl_1_data_AEC[] = "no646matoate-n2_nullA";
char lbl_1_data_B02[] = "no646matoate-n2_nullB";
char lbl_1_data_B18[] = "no646matoate-n2_nullC";
char *lbl_1_data_B30[] = { lbl_1_data_AEC, lbl_1_data_B02, lbl_1_data_B18 };
char lbl_1_data_B3C[] = "no646matoate-n2_colA";
char lbl_1_data_B51[] = "no646matoate-n2_colB";
char lbl_1_data_B66[] = "no646matoate-n2_colC";
char *lbl_1_data_B7C[] = { lbl_1_data_B3C, lbl_1_data_B51, lbl_1_data_B66 };
char lbl_1_data_B88[] = "no646matoate-n3_nullR";
char lbl_1_data_B9E[] = "no646matoate-n3_nullD";
char lbl_1_data_BB4[] = "no646matoate-n3_nullE";
char lbl_1_data_BCA[] = "no646matoate-n3_nullF";
char lbl_1_data_BE0[] = "no646matoate-n3_nullG";
char *lbl_1_data_BF8[] = { lbl_1_data_B9E, lbl_1_data_BB4, lbl_1_data_BCA, lbl_1_data_BE0 };
char lbl_1_data_C08[] = "no646matoate-n3_colD";
char lbl_1_data_C1D[] = "no646matoate-n3_colE";
char lbl_1_data_C32[] = "no646matoate-n3_colF";
char lbl_1_data_C47[] = "no646matoate-n3_colG";
char *lbl_1_data_C5C[] = { lbl_1_data_C08, lbl_1_data_C1D, lbl_1_data_C32, lbl_1_data_C47 };
char lbl_1_data_C6C[] = "no646matoate-n3_nullH";
char lbl_1_data_C82[] = "no646matoate-n3_nullI";
char lbl_1_data_C98[] = "no646matoate-n3_nullJ";
char *lbl_1_data_CB0[] = { lbl_1_data_C6C, lbl_1_data_C82, lbl_1_data_C98 };
char lbl_1_data_CBC[] = "no646matoate-n3_colH";
char lbl_1_data_CD1[] = "no646matoate-n3_colI";
char lbl_1_data_CE6[] = "no646matoate-n3_colJ";
char *lbl_1_data_CFC[] = { lbl_1_data_CBC, lbl_1_data_CD1, lbl_1_data_CE6 };
char lbl_1_data_D08[] = "no646matoate-n3_nullK";
char lbl_1_data_D1E[] = "no646matoate-n3_nullL";
char lbl_1_data_D34[] = "no646matoate-n3_nullM";
char *lbl_1_data_D4C[] = { lbl_1_data_D08, lbl_1_data_D1E, lbl_1_data_D34 };
char lbl_1_data_D58[] = "no646matoate-n3_colK";
char lbl_1_data_D6D[] = "no646matoate-n3_colL";
char lbl_1_data_D82[] = "no646matoate-n3_colM";
char *lbl_1_data_D98[] = { lbl_1_data_D58, lbl_1_data_D6D, lbl_1_data_D82 };
char lbl_1_data_DA4[] = "no646matoate-n3_nullN";
char lbl_1_data_DBA[] = "no646matoate-n3_nullO";
char lbl_1_data_DD0[] = "no646matoate-n3_nullP";
char lbl_1_data_DE6[] = "no646matoate-n3_nullQ";
char *lbl_1_data_DFC[] = { lbl_1_data_DA4, lbl_1_data_DBA, lbl_1_data_DD0, lbl_1_data_DE6 };
char lbl_1_data_E0C[] = "no646matoate-n3_colN";
char lbl_1_data_E21[] = "no646matoate-n3_colO";
char lbl_1_data_E36[] = "no646matoate-n3_colP";
char lbl_1_data_E4B[] = "no646matoate-n3_colQ";
char *lbl_1_data_E60[] = { lbl_1_data_E0C, lbl_1_data_E21, lbl_1_data_E36, lbl_1_data_E4B };
char lbl_1_data_E70[] = "no646matoate-n3_nullA";
char lbl_1_data_E86[] = "no646matoate-n3_nullB";
char lbl_1_data_E9C[] = "no646matoate-n3_nullC";
char *lbl_1_data_EB4[] = { lbl_1_data_E70, lbl_1_data_E86, lbl_1_data_E9C };
char lbl_1_data_EC0[] = "no646matoate-n3_colA";
char lbl_1_data_ED5[] = "no646matoate-n3_colB";
char lbl_1_data_EEA[] = "no646matoate-n3_colC";
char *lbl_1_data_F00[] = { lbl_1_data_EC0, lbl_1_data_ED5, lbl_1_data_EEA };
char lbl_1_data_F0C[] = "no646matoate-n4_nullR";
char lbl_1_data_F22[] = "no646matoate-n4_nullD";
char lbl_1_data_F38[] = "no646matoate-n4_nullE";
char lbl_1_data_F4E[] = "no646matoate-n4_nullF";
char lbl_1_data_F64[] = "no646matoate-n4_nullG";
char *lbl_1_data_F7C[] = { lbl_1_data_F22, lbl_1_data_F38, lbl_1_data_F4E, lbl_1_data_F64 };
char lbl_1_data_F8C[] = "no646matoate-n4_colD";
char lbl_1_data_FA1[] = "no646matoate-n4_colE";
char lbl_1_data_FB6[] = "no646matoate-n4_colF";
char lbl_1_data_FCB[] = "no646matoate-n4_colG";
char *lbl_1_data_FE0[] = { lbl_1_data_F8C, lbl_1_data_FA1, lbl_1_data_FB6, lbl_1_data_FCB };
char lbl_1_data_FF0[] = "no646matoate-n4_nullH";
char lbl_1_data_1006[] = "no646matoate-n4_nullI";
char lbl_1_data_101C[] = "no646matoate-n4_nullJ";
char *lbl_1_data_1034[] = { lbl_1_data_FF0, lbl_1_data_1006, lbl_1_data_101C };
char lbl_1_data_1040[] = "no646matoate-n4_colH";
char lbl_1_data_1055[] = "no646matoate-n4_colI";
char lbl_1_data_106A[] = "no646matoate-n4_colJ";
char *lbl_1_data_1080[] = { lbl_1_data_1040, lbl_1_data_1055, lbl_1_data_106A };
char lbl_1_data_108C[] = "no646matoate-n4_nullK";
char lbl_1_data_10A2[] = "no646matoate-n4_nullL";
char lbl_1_data_10B8[] = "no646matoate-n4_nullM";
char *lbl_1_data_10D0[] = { lbl_1_data_108C, lbl_1_data_10A2, lbl_1_data_10B8 };
char lbl_1_data_10DC[] = "no646matoate-n4_colK";
char lbl_1_data_10F1[] = "no646matoate-n4_colL";
char lbl_1_data_1106[] = "no646matoate-n4_colM";
char *lbl_1_data_111C[] = { lbl_1_data_10DC, lbl_1_data_10F1, lbl_1_data_1106 };
char lbl_1_data_1128[] = "no646matoate-n4_nullN";
char lbl_1_data_113E[] = "no646matoate-n4_nullO";
char lbl_1_data_1154[] = "no646matoate-n4_nullP";
char lbl_1_data_116A[] = "no646matoate-n4_nullQ";
char *lbl_1_data_1180[] = { lbl_1_data_1128, lbl_1_data_113E, lbl_1_data_1154, lbl_1_data_116A };
char lbl_1_data_1190[] = "no646matoate-n4_colN";
char lbl_1_data_11A5[] = "no646matoate-n4_colO";
char lbl_1_data_11BA[] = "no646matoate-n4_colP";
char lbl_1_data_11CF[] = "no646matoate-n4_colQ";
char *lbl_1_data_11E4[] = { lbl_1_data_1190, lbl_1_data_11A5, lbl_1_data_11BA, lbl_1_data_11CF };
char lbl_1_data_11F4[] = "no646matoate-n4_nullA";
char lbl_1_data_120A[] = "no646matoate-n4_nullB";
char lbl_1_data_1220[] = "no646matoate-n4_nullC";
char *lbl_1_data_1238[] = { lbl_1_data_11F4, lbl_1_data_120A, lbl_1_data_1220 };
char lbl_1_data_1244[] = "no646matoate-n4_colA";
char lbl_1_data_1259[] = "no646matoate-n4_colB";
char lbl_1_data_126E[] = "no646matoate-n4_colC";
char *lbl_1_data_1284[] = { lbl_1_data_1244, lbl_1_data_1259, lbl_1_data_126E };
char lbl_1_data_1290[] = "no646matoate-n5_nullR";
char lbl_1_data_12A6[] = "no646matoate-n5_nullD";
char lbl_1_data_12BC[] = "no646matoate-n5_nullE";
char lbl_1_data_12D2[] = "no646matoate-n5_nullF";
char lbl_1_data_12E8[] = "no646matoate-n5_nullG";
char *lbl_1_data_1300[] = { lbl_1_data_12A6, lbl_1_data_12BC, lbl_1_data_12D2, lbl_1_data_12E8 };
char lbl_1_data_1310[] = "no646matoate-n5_colD";
char lbl_1_data_1325[] = "no646matoate-n5_colE";
char lbl_1_data_133A[] = "no646matoate-n5_colF";
char lbl_1_data_134F[] = "no646matoate-n5_colG";
char *lbl_1_data_1364[] = { lbl_1_data_1310, lbl_1_data_1325, lbl_1_data_133A, lbl_1_data_134F };
char lbl_1_data_1374[] = "no646matoate-n5_nullH";
char lbl_1_data_138A[] = "no646matoate-n5_nullI";
char lbl_1_data_13A0[] = "no646matoate-n5_nullJ";
char *lbl_1_data_13B8[] = { lbl_1_data_1374, lbl_1_data_138A, lbl_1_data_13A0 };
char lbl_1_data_13C4[] = "no646matoate-n5_colH";
char lbl_1_data_13D9[] = "no646matoate-n5_colI";
char lbl_1_data_13EE[] = "no646matoate-n5_colJ";
char *lbl_1_data_1404[] = { lbl_1_data_13C4, lbl_1_data_13D9, lbl_1_data_13EE };
char lbl_1_data_1410[] = "no646matoate-n5_nullK";
char lbl_1_data_1426[] = "no646matoate-n5_nullL";
char lbl_1_data_143C[] = "no646matoate-n5_nullM";
char *lbl_1_data_1454[] = { lbl_1_data_1410, lbl_1_data_1426, lbl_1_data_143C };
char lbl_1_data_1460[] = "no646matoate-n5_colK";
char lbl_1_data_1475[] = "no646matoate-n5_colL";
char lbl_1_data_148A[] = "no646matoate-n5_colM";
char *lbl_1_data_14A0[] = { lbl_1_data_1460, lbl_1_data_1475, lbl_1_data_148A };
char lbl_1_data_14AC[] = "no646matoate-n5_nullN";
char lbl_1_data_14C2[] = "no646matoate-n5_nullO";
char lbl_1_data_14D8[] = "no646matoate-n5_nullP";
char lbl_1_data_14EE[] = "no646matoate-n5_nullQ";
char *lbl_1_data_1504[] = { lbl_1_data_14AC, lbl_1_data_14C2, lbl_1_data_14D8, lbl_1_data_14EE };
char lbl_1_data_1514[] = "no646matoate-n5_colN";
char lbl_1_data_1529[] = "no646matoate-n5_colO";
char lbl_1_data_153E[] = "no646matoate-n5_colP";
char lbl_1_data_1553[] = "no646matoate-n5_colQ";
char *lbl_1_data_1568[] = { lbl_1_data_1514, lbl_1_data_1529, lbl_1_data_153E, lbl_1_data_1553 };
char lbl_1_data_1578[] = "no646matoate-n5_nullA";
char lbl_1_data_158E[] = "no646matoate-n5_nullB";
char lbl_1_data_15A4[] = "no646matoate-n5_nullC";
char *lbl_1_data_15BC[] = { lbl_1_data_1578, lbl_1_data_158E, lbl_1_data_15A4 };
char lbl_1_data_15C8[] = "no646matoate-n5_colA";
char lbl_1_data_15DD[] = "no646matoate-n5_colB";
char lbl_1_data_15F2[] = "no646matoate-n5_colC";
char *lbl_1_data_1608[] = { lbl_1_data_15C8, lbl_1_data_15DD, lbl_1_data_15F2 };
char lbl_1_data_1614[] = "no646matoate-kaisi_nullR";
char lbl_1_data_162D[] = "no646matoate-kaisi_nullA";
char lbl_1_data_1646[] = "no646matoate-kaisi_nullB";
char lbl_1_data_165F[] = "no646matoate-kaisi_nullC";
char lbl_1_data_1678[] = "no646matoate-kaisi_nullD";
char *lbl_1_data_1694[] = { lbl_1_data_162D, lbl_1_data_1646, lbl_1_data_165F, lbl_1_data_1678 };
char lbl_1_data_16A4[] = "no646matoate-kaisi_colA";
char lbl_1_data_16BC[] = "no646matoate-kaisi_colB";
char lbl_1_data_16D4[] = "no646matoate-kaisi_colC";
char lbl_1_data_16EC[] = "no646matoate-kaisi_colD";
char *lbl_1_data_1704[] = { lbl_1_data_16A4, lbl_1_data_16BC, lbl_1_data_16D4, lbl_1_data_16EC };
char lbl_1_data_1714[] = "no646matoate-luc_nullR";
char lbl_1_data_172B[] = "no646matoate-luc_nullF";
char lbl_1_data_1742[] = "no646matoate-luc_nullG";
char lbl_1_data_1759[] = "no646matoate-luc_nullH";
char lbl_1_data_1770[] = "no646matoate-luc_nullI";
char lbl_1_data_1787[] = "no646matoate-luc_nullJ";
char lbl_1_data_179E[] = "no646matoate-luc_nullK";
char lbl_1_data_17B5[] = "no646matoate-luc_nullL";
char lbl_1_data_17CC[] = "no646matoate-luc_nullM";
char lbl_1_data_17E3[] = "no646matoate-luc_nullN";
char lbl_1_data_17FA[] = "no646matoate-luc_nullO";
char lbl_1_data_1811[] = "no646matoate-luc_nullP";
char lbl_1_data_1828[] = "no646matoate-luc_nullQ";
char *lbl_1_data_1840[] = { lbl_1_data_172B, lbl_1_data_1742, lbl_1_data_1759, lbl_1_data_1770, lbl_1_data_1787, lbl_1_data_179E, lbl_1_data_17B5, lbl_1_data_17CC, lbl_1_data_17E3, lbl_1_data_17FA, lbl_1_data_1811, lbl_1_data_1828 };
char lbl_1_data_1870[] = "no646matoate-luc_colF";
char lbl_1_data_1886[] = "no646matoate-luc_colG";
char lbl_1_data_189C[] = "no646matoate-luc_colH";
char lbl_1_data_18B2[] = "no646matoate-luc_colI";
char lbl_1_data_18C8[] = "no646matoate-luc_colJ";
char lbl_1_data_18DE[] = "no646matoate-luc_colK";
char lbl_1_data_18F4[] = "no646matoate-luc_colL";
char lbl_1_data_190A[] = "no646matoate-luc_colM";
char lbl_1_data_1920[] = "no646matoate-luc_colN";
char lbl_1_data_1936[] = "no646matoate-luc_colO";
char lbl_1_data_194C[] = "no646matoate-luc_colP";
char lbl_1_data_1962[] = "no646matoate-luc_colQ";
char *lbl_1_data_1978[] = { lbl_1_data_1870, lbl_1_data_1886, lbl_1_data_189C, lbl_1_data_18B2, lbl_1_data_18C8, lbl_1_data_18DE, lbl_1_data_18F4, lbl_1_data_190A, lbl_1_data_1920, lbl_1_data_1936, lbl_1_data_194C, lbl_1_data_1962 };
char lbl_1_data_19A8[] = "no646matoate-luc_nullA";
char lbl_1_data_19BF[] = "no646matoate-luc_nullB";
char lbl_1_data_19D6[] = "no646matoate-luc_nullC";
char lbl_1_data_19ED[] = "no646matoate-luc_nullD";
char lbl_1_data_1A04[] = "no646matoate-luc_nullE";
char *lbl_1_data_1A1C[] = { lbl_1_data_19A8, lbl_1_data_19BF, lbl_1_data_19D6, lbl_1_data_19ED, lbl_1_data_1A04 };
char lbl_1_data_1A30[] = "no646matoate-luc_colA";
char lbl_1_data_1A46[] = "no646matoate-luc_colB";
char lbl_1_data_1A5C[] = "no646matoate-luc_colC";
char lbl_1_data_1A72[] = "no646matoate-luc_colD";
char lbl_1_data_1A88[] = "no646matoate-luc_colE";
char *lbl_1_data_1AA0[] = { lbl_1_data_1A30, lbl_1_data_1A46, lbl_1_data_1A5C, lbl_1_data_1A72, lbl_1_data_1A88 };
M646TARGETDATA lbl_1_data_1AB4[7] = {
    { DATANUM(DATA_m646, 0x3D), DATANUM(DATA_m646, 0x44), lbl_1_data_480,
        { { lbl_1_data_4F0, lbl_1_data_554, 4, 3 },
          { lbl_1_data_5A8, lbl_1_data_5F4, 3, 4 },
          { lbl_1_data_644, lbl_1_data_690, 3, 5 },
          { lbl_1_data_6F4, lbl_1_data_758, 4, 6 },
          { lbl_1_data_7AC, lbl_1_data_7F8, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3E), DATANUM(DATA_m646, 0x45), lbl_1_data_804,
        { { lbl_1_data_874, lbl_1_data_8D8, 4, 3 },
          { lbl_1_data_92C, lbl_1_data_978, 3, 4 },
          { lbl_1_data_9C8, lbl_1_data_A14, 3, 5 },
          { lbl_1_data_A78, lbl_1_data_ADC, 4, 6 },
          { lbl_1_data_B30, lbl_1_data_B7C, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3F), DATANUM(DATA_m646, 0x46), lbl_1_data_B88,
        { { lbl_1_data_BF8, lbl_1_data_C5C, 4, 3 },
          { lbl_1_data_CB0, lbl_1_data_CFC, 3, 4 },
          { lbl_1_data_D4C, lbl_1_data_D98, 3, 5 },
          { lbl_1_data_DFC, lbl_1_data_E60, 4, 6 },
          { lbl_1_data_EB4, lbl_1_data_F00, 3, 7 } } },
    { DATANUM(DATA_m646, 0x40), DATANUM(DATA_m646, 0x47), lbl_1_data_F0C,
        { { lbl_1_data_F7C, lbl_1_data_FE0, 4, 3 },
          { lbl_1_data_1034, lbl_1_data_1080, 3, 4 },
          { lbl_1_data_10D0, lbl_1_data_111C, 3, 5 },
          { lbl_1_data_1180, lbl_1_data_11E4, 4, 6 },
          { lbl_1_data_1238, lbl_1_data_1284, 3, 7 } } },
    { DATANUM(DATA_m646, 0x41), DATANUM(DATA_m646, 0x48), lbl_1_data_1290,
        { { lbl_1_data_1300, lbl_1_data_1364, 4, 3 },
          { lbl_1_data_13B8, lbl_1_data_1404, 3, 4 },
          { lbl_1_data_1454, lbl_1_data_14A0, 3, 5 },
          { lbl_1_data_1504, lbl_1_data_1568, 4, 6 },
          { lbl_1_data_15BC, lbl_1_data_1608, 3, 7 } } },
    { DATANUM(DATA_m646, 0x3C), DATANUM(DATA_m646, 0x43), lbl_1_data_1614,
        { { lbl_1_data_1694, lbl_1_data_1704, 4, 8 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 } } },
    { DATANUM(DATA_m646, 0x42), DATANUM(DATA_m646, 0x49), lbl_1_data_1714,
        { { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { 0x00000000, 0x00000000, 0, 4294967295 },
          { lbl_1_data_1840, lbl_1_data_1978, 12, 6 },
          { lbl_1_data_1A1C, lbl_1_data_1AA0, 5, 7 } } },
};
u32 lbl_1_data_1D38[6] = { DATANUM(DATA_m646, 0x30), DATANUM(DATA_m646, 0x32), DATANUM(DATA_m646, 0x34), DATANUM(DATA_m646, 0x36), DATANUM(DATA_m646, 0x38), DATANUM(DATA_m646, 0x3A) };
u32 lbl_1_data_1D50[6] = { DATANUM(DATA_m646, 0x31), DATANUM(DATA_m646, 0x33), DATANUM(DATA_m646, 0x35), DATANUM(DATA_m646, 0x37), DATANUM(DATA_m646, 0x39), DATANUM(DATA_m646, 0x3B) };

void fn_1_8158(OMOBJMAN *objman)
{
    OMOBJ *obj;
    M646STAGEWORK *work;

    obj = omAddObjEx(objman, 30, 6, 6, -1, fn_1_8ACC);
    lbl_1_bss_80 = obj;
    obj->stat |= OM_STAT_MODELPAUSE;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M646STAGEWORK), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M646STAGEWORK));
}

void fn_1_81F8(void) { }

void fn_1_81FC(s16 no, HuVecF *pos)
{
    M646STAGEWORK *work = lbl_1_bss_80->data;
    pos->x = lbl_1_bss_84[no].x;
    pos->y = lbl_1_bss_84[no].y;
    pos->z = lbl_1_bss_84[no].z;
}

void fn_1_8270(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId;
    s32 i;

    fn_1_89EC(obj);
    for (i = 0; i < 6; i++) {
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_1D38[i]);
        motId = obj->mtnId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_1D50[i]);
        Hu3DMotionSet(mdlId, motId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_8380(obj, i);
    }
}

#pragma dont_inline on
void fn_1_8380(OMOBJ *obj, s32 grpNo)
{
    M646STAGEWORK *work = obj->data;
    M646STAGEPART *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    u32 type;
    HU3D_MODELID mdlId;
    HU3D_MODELID mdlId2;
    HU3D_MODELID parentMdlId;
    M646TARGET *target;
    HU3D_MODELID targetMdlId;
    s16 j;
    s32 row;
    HU3D_MOTIONID motId;
    HSF_OBJECT *objPtr;
    HSF_OBJECT *collObjPtr;
    M646COLLCYL *coll;
    M646COLLOBJ *grpColl;

    grp = &work->part[grpNo];
    memset(grp, 0, sizeof(M646STAGEPART));
    type = work->type[grpNo];
    grp->type = type;
    data = &lbl_1_data_1AB4[type];
    mdlId = grp->mdlId = Hu3DModelCreateData(data->mdlFile);
    Hu3DModelLayerSet(mdlId, 4);
    parentMdlId = obj->mdlId[grpNo];
    Hu3DModelHookSet(parentMdlId, lbl_1_data_468[grpNo], mdlId);
    grp->parentMdlId = parentMdlId;
    mdlId2 = grp->mdlId2 = Hu3DModelCreateData(data->mdl2File);
    Hu3DModelHookSet(mdlId, data->hookName, mdlId2);
    Hu3DModelLayerSet(mdlId2, 4);
    Hu3DModelAttrSet(mdlId2, HU3D_ATTR_DISPOFF);
    for (row = 0; row < 5; row++) {
        rowData = &data->row[row];
        for (j = 0; j < rowData->num; j++) {
            target = &grp->target[row][j];
            if (type == 5 && row == 0) {
                targetMdlId = Hu3DModelCreateData(lbl_1_data_2C0[j]);
                motId = target->motId = Hu3DJointMotionData(targetMdlId, lbl_1_data_2D0[j]);
                Hu3DMotionSet(targetMdlId, motId);
                Hu3DMotionSpeedSet(targetMdlId, 0.0f);
            }
            else {
                targetMdlId = Hu3DModelCreateData(lbl_1_data_2E0[row]);
                motId = target->motId = Hu3DJointMotionData(targetMdlId, lbl_1_data_2F4[row]);
                Hu3DMotionSet(targetMdlId, motId);
                Hu3DMotionSpeedSet(targetMdlId, 0.0f);
            }
            target->mdlId = targetMdlId;
            target->hitCnt = 0;
            Hu3DModelHookSet(mdlId, rowData->names[j], targetMdlId);
            target->parentMdlId = mdlId;
            Hu3DModelLayerSet(targetMdlId, 5);
            objPtr = Hu3DModelObjPtrGet(mdlId2, rowData->colNames[grp->num[row]]);
            if (objPtr != NULL) {
                coll = &grp->target[row][j].coll;
                coll->obj = &grp->target[row][j];
                coll->active = 1;
                coll->group = 10;
                coll->shape = 11;
                coll->func = (void (*)(void *))fn_1_8E74;
                coll->hook = (M646COLL_HOOK)fn_1_8DAC;
                coll->rangeNo = row;
                if (type == 5) {
                    coll->type = rowData->score + j;
                }
                else {
                    coll->type = rowData->score;
                }
                if (type == 5) {
                    Hu3DModelObjPosGet(parentMdlId, rowData->names[j], &lbl_1_bss_84[j]);
                }
                fn_1_48DC(coll, objPtr, parentMdlId, rowData->names[j]);
            }
            grp->num[row]++;
        }
    }
    collObjPtr = Hu3DModelObjPtrGet(mdlId2, lbl_1_data_308[type]);
    if (collObjPtr != NULL) {
        grpColl = &grp->coll;
        grpColl->active = 1;
        grpColl->group = 4;
        grpColl->type = 12;
        grpColl->unkC = 0;
        grpColl->shape = 10;
        grpColl->obj = obj;
        grpColl->func = NULL;
        grpColl->hook = NULL;
        fn_1_436C(grpColl, collObjPtr);
        fn_1_43A0(grpColl);
        fn_1_3EF8((M646COLL *)grpColl);
    }
}
#pragma dont_inline reset

void fn_1_8800(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    M646STAGEPART *grp = NULL;
    M646TARGETDATA *data = NULL;
    M646TARGETROW *rowData = NULL;
    s32 i = 0;
    s32 row = 0;
    s32 j = 0;
    HuVecF pos;

    for (i = 0; i < 6; i++) {
        grp = &work->part[i];
        data = &lbl_1_data_1AB4[grp->type];
        Hu3DModelPosGet(obj->mdlId[i], &pos);
        (*grp->coll.xform)->pos.x = pos.x;
        (*grp->coll.xform)->pos.y = pos.y;
        (*grp->coll.xform)->pos.z = pos.z;
        for (row = 0; row < 5; row++) {
            rowData = &data->row[row];
            for (j = 0; j < rowData->num; j++) {
                fn_1_4DD0(&grp->target[row][j].coll);
            }
        }
    }
}

void fn_1_8914(void)
{
    s32 i;
    HU3D_MODELID mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = lbl_1_bss_80->mdlId[i];
        Hu3DMotionSpeedSet(mdlId, 0.0f);
    }
}

void fn_1_8980(void)
{
    s32 i;
    HU3D_MODELID mdlId;
    for (i = 0; i < 6; i++) {
        mdlId = lbl_1_bss_80->mdlId[i];
        Hu3DMotionSpeedSet(mdlId, 1.0f);
    }
}

void fn_1_89EC(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    s32 unused = 0;
    u32 mask = 0;
    u32 bit = 0;
    u32 n = 0;
    s32 i = 0;

    work->type[i] = 5;
    i++;
    while (mask != 0x1F) {
        n = frand() % 5;
        bit = 1 << n;
        if (!(mask & bit)) {
            work->type[i] = n;
            mask |= bit;
            i++;
        }
    }
    n = frand() % 3;
    work->type[n + 2] = 6;
}

void fn_1_8ACC(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    M646STAGEWORK *work2 = obj->data;
    HU3D_MODELID mdlId = 0;
    HU3D_MOTIONID motId;
    s32 i;

    fn_1_89EC(obj);
    for (i = 0; i < 6; i++) {
        mdlId = obj->mdlId[i] = Hu3DModelCreateData(lbl_1_data_1D38[i]);
        motId = obj->mtnId[i] = Hu3DJointMotionData(mdlId, lbl_1_data_1D50[i]);
        Hu3DMotionSet(mdlId, motId);
        Hu3DMotionSpeedSet(mdlId, 0.0f);
        Hu3DModelLayerSet(mdlId, 6);
        fn_1_8380(obj, i);
    }
    obj->objFunc = fn_1_8C88;
}

void fn_1_8C88(OMOBJ *obj)
{
    M646STAGEWORK *work = obj->data;
    s32 unused = 0;
    fn_1_8800(obj);
}

s32 fn_1_8DAC(M646COLLCYL *coll)
{
    M646STAGEWORK *work = lbl_1_bss_80->data;
    M646TARGET *target = coll->obj;

    if (target->hitCnt == 0) {
        target->pos.x = coll->xf.pos.x;
        target->pos.y = coll->xf.pos.y;
        target->pos.z = coll->xf.pos.z;
        Hu3DModelHookObjReset(target->parentMdlId, coll->name);
        target->parentMdlId = -1;
        Hu3DModelPosSetV(target->mdlId, &target->pos);
        switch (coll->type) {
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                Hu3DMotionSpeedSet(target->mdlId, 1.0f);
                break;
        }
    }
    target->hitCnt++;
    return TRUE;
}

void fn_1_8E74(void) { }
