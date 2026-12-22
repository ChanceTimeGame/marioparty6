/* switch_panel.h -- switch_panel.cpp: m654::CSwitchPanel, one of the 21 panels of the stage. A player who pushes a closed
 * panel opens it: it scores, is a miss, or does nothing. */
#ifndef M654DLL_SWITCH_PANEL_H
#define M654DLL_SWITCH_PANEL_H

#include "REL/m654DLL/game.h"
#include "REL/m654DLL/event.h"
#include "REL/m654DLL/game_object.h"
#include "REL/m654DLL/model.h"
#include <vector>

namespace m654 {

/* Size 0x3C */
class CSwitchPanel : public CGameObj, public CEventListener {
public:
    enum { TYPE_POINT, TYPE_MISS, TYPE_NONE, NUMBER_OF_TYPE };
    enum { EVENT_CLOSE, EVENT_PUSH }; /* EVENT_PUSH: data is the player's position */

    static void CreateAll(CModel *stage);
    static int GetClosedPos(std::vector<Vec> &out);
    CSwitchPanel(int type, int row, CModel *stage, char *name);
    virtual ~CSwitchPanel();
    void open();
    void close();
    virtual void on_update();
    virtual void on_event(const CEvent *event);
    void push(int ch, Vec *pos);
    void startEffect(Vec *pos);
    bool isOpen() { return m_openF; }
    bool countDown()
    {
        bool endF = false;
        if (m_timer > 0 && --m_timer == 0) {
            endF = true;
        }
        return endF;
    }

    CModel *m_stage;      /* 0x14 */
    char *m_name;         /* 0x18 the object of the stage model */
    int m_type;           /* 0x1C */
    u8 m_openF : 1;       /* 0x20 */
    CModel m_closedModel; /* 0x22 */
    CModel m_openModel;   /* 0x24 */
    Vec m_pos;            /* 0x28 */
    int m_seNo;           /* 0x34 */
    int m_timer;          /* 0x38 frames until the sound stops */
};

} // namespace m654

#endif
