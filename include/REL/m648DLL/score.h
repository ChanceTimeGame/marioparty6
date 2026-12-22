/* score.h -- score.cpp: m648::CGameTimer, the clock that counts up, and m648::CScore, the four players' score boxes. */
#ifndef M648DLL_SCORE_H
#define M648DLL_SCORE_H

#include "REL/m648DLL/gameobject.h"
#include "REL/m648DLL/singleton.h"

struct MgScore_s;

namespace m648 {

/* Size 0x1C */
class CGameTimer : public CGameObject, public CSingleton<CGameTimer> {
public:
    CGameTimer(u32 record, bool decaF);
    virtual ~CGameTimer();
    void create();
    void createDeca();
    void start();
    void stop();
    bool isDone();
    int getValue();
    void setRecord(int record) { MgTimerRecordSet(m_timer, record); }
    virtual void on_new_mode(int mode);

    MGTIMER *m_timer; /* 0x10 */
    u32 m_record;     /* 0x14 */
    bool m_createF;   /* 0x18 */
    bool m_decaF;     /* 0x19 a Decathlon event: the timer is made in mode 1, with a shorter limit */
};

/* Size 0x84 */
class CScore : public CGameObject, public CSingleton<CScore> {
public:
    struct Entry {
        s16 box;          /* 0x00 MgScoreBox group */
        s16 grpId;        /* 0x02 not used */
        MgScore_s *score; /* 0x04 */
        float tpLvl;      /* 0x08 not used */
        int charNo;       /* 0x0C */
        int value;        /* 0x10 */
        HuVec2f pos;      /* 0x14 */
    };

    CScore();
    virtual ~CScore();
    void create(int no, int charNo);
    void setScore(int no, int score);
    void dispEntry(Entry *entry);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    bool m_disp;      /* 0x10 set by mode 2 */
    Entry m_entry[4]; /* 0x14 */
};

} // namespace m648

#endif
