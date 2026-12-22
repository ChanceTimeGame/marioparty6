/* course.h -- m604::CPatapataSet: each player's 49 rows of footholds. */
#ifndef M604DLL_COURSE_H
#define M604DLL_COURSE_H

#include "REL/m604DLL/gameobject.h"
#include "REL/m604DLL/singleton.h"

namespace m604 {

class CPatapataSet : public CGameObject, public CSingleton<CPatapataSet> {
public:
    enum { NUM_PLAYER = 4, NUM_ROW = 49 };

    /* Size 0x44 */
    struct Row {
        int type;  /* 0x00 */
        int unk4;  /* 0x04 */
        int move;  /* 0x08 */
        Vec pos;   /* 0x0C */
        int unk18[11];
    };

    CPatapataSet();
    virtual ~CPatapataSet();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    Row *getRow(int player, int row) { return &m_row[player][row]; }

    Row m_row[NUM_PLAYER][NUM_ROW]; /* 0x10 */
    int m_unk3420[13];
};

} // namespace m604

#endif
