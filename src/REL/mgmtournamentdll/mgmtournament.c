/* Tournament mode: ObjectSetup, _prolog and the main process (0xD544 to 0xE378) */
#include "REL/mgmtournamentdll/mgmtournament.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

/* .bss is laid out in reverse definition order */
OMOBJMAN *lbl_1_bss_12C;
s16 lbl_1_bss_128;

s32 lbl_1_data_848 = -1;
s32 lbl_1_data_84C = -1;
s32 lbl_1_data_850 = -1;
s32 lbl_1_data_854 = -1;
s32 lbl_1_data_858 = -1;
