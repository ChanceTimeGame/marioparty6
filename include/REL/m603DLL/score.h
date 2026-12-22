/* score.h -- score.cpp: m603::CScore, the four score boxes of the result, and m603::CNamePlate, the players' pictures
 * in their quarters. */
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
        s16 box;          /* 0x00 */
        MgScore_s *score; /* 0x04 */
        float tpLvl;      /* 0x08 */
        int charNo;       /* 0x0C */
        int value;        /* 0x10 */
        HuVec2f pos;      /* 0x14 */
    };

    CScore();
    virtual ~CScore();
    void create(int no, int charNo);
    void setScore(int no, int score);
    int getScore(int no);
    void setResultPos();
    void dispEntry(Entry *entry);
    virtual void on_new_mode(int mode);
    virtual void on_update();

    bool m_disp;      /* 0x10 */
    bool m_unk12;     /* 0x12 */
    Entry m_entry[4]; /* 0x14 */
};

/* Size 0x4C */
class CNamePlate : public CGameObject, public CSingleton<CNamePlate> {
public:
    CNamePlate(int *charNo);
    virtual ~CNamePlate();
    virtual void on_new_mode(int mode);
    virtual void on_update();
    void setDispOff() { m_disp = false; }

    bool m_unk10;   /* 0x10 */
    bool m_disp;    /* 0x11 */
    int m_unk14;    /* 0x14 */
    float m_tpLvl;  /* 0x18 */
    int m_unk1C[12];
};

} // namespace m603

#endif
