/* score.h -- score.cpp: m603::CScore, the four players' score boxes, and m603::CFace, the four characters' faces that
 * mark the parts of the screen until the game starts. The names are guesses. */
#ifndef M603DLL_SCORE_H
#define M603DLL_SCORE_H

#include "REL/m603DLL/gameobject.h"
#include "REL/m603DLL/singleton.h"

struct MgScore_s;

namespace m603 {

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
    void create(int no, int charNo);
    void addScore(int no, int score);
    int getScore(int no);
    void setResultPos(); /* the four boxes in one row */
    void dispEntry(Entry *entry);
    virtual void on_update();
    virtual void on_new_mode(int mode);
    virtual ~CScore();
    void playSe() { m_seF = true; }

    bool m_disp;      /* 0x10 */
    bool m_unk11;     /* 0x11 not used */
    bool m_seF;       /* 0x12 the next update plays the hit sound */
    Entry m_entry[4]; /* 0x14 */
};

/* Size 0x4C */
class CFace : public CGameObject, public CSingleton<CFace> {
public:
    struct Entry {
        HUSPR_GROUPID grpId; /* 0x0 */
        HuVec2f pos;         /* 0x4 */
    };

    CFace(const int *charNo);
    virtual ~CFace();
    virtual void on_update();
    void updateWait();
    void updateFade();
    virtual void on_new_mode(int mode);
    void start() { m_waitF = false; }

    bool m_outF;      /* 0x10 fades out, then deletes itself */
    bool m_waitF;     /* 0x11 */
    int m_time;       /* 0x14 not used */
    float m_tpLvl;    /* 0x18 */
    Entry m_entry[4]; /* 0x1C */
};

} // namespace m603

#endif
