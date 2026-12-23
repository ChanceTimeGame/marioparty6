/* sparkle.h -- m634::CSparkle (sparkle.cpp): the stars that flash where a piece of furniture is clean. The names are
 * guesses. */
#ifndef M634DLL_SPARKLE_H
#define M634DLL_SPARKLE_H

#include "REL/m634DLL/effect_obj.h"
#include <vector>

namespace m634 {

/* a picture drawn in the scene. Size 0x44 */
class CSpriteObj : public CHookEffect {
public:
    CSpriteObj(ANIMDATA *anim);
    virtual ~CSpriteObj();
    virtual void on_update() = 0;
    virtual void draw(Mtx *mtx) = 0;
    virtual void onGame(int type) = 0;
    virtual void procIdle() = 0;
    virtual void procStart() = 0;
    virtual void procPlay() = 0;
    virtual void procEnd() = 0;

protected:
    int m_14;         /* 0x14 not read or written */
    Vec m_pos;        /* 0x18 */
    Vec m_24;         /* 0x24 not read or written */
    bool m_endF;      /* 0x30 */
    float m_time;     /* 0x34 */
    int m_frame;      /* 0x38 */
    int m_3C;         /* 0x3C never used */
    ANIMDATA *m_anim; /* 0x40 */
};

/* Size 0x60 */
class CSparkle : public CSpriteObj {
public:
    typedef void (CSparkle::*ProcFunc)();

    CSparkle(ANIMDATA *anim, int num, int layer);
    virtual ~CSparkle();
    void start(const Vec *pos); /* five of the stars that are free */
    virtual void on_update();
    virtual void draw(Mtx *mtx);
    virtual void onGame(int type);
    virtual void procIdle();
    virtual void procStart();
    virtual void procPlay();
    virtual void procEnd();

private:
    enum { START_NUM = 5 };
    enum { STATE_FREE, STATE_FIRST, STATE_AGAIN, STATE_END };

    /* Size 0x70 */
    struct CStar {
        int no;        /* 0x00 among the five */
        int state;     /* 0x04 */
        int wait;      /* 0x08 frames */
        Vec center;    /* 0x0C */
        Vec pos;       /* 0x18 */
        Vec vel;       /* 0x24 never used */
        double rot;    /* 0x30 degrees */
        double width;  /* 0x38 */
        double height; /* 0x40 */
        double scale;  /* 0x48 */
        double rate;   /* 0x50 of the scale, per frame */
        double max;    /* 0x58 the scale where the star starts to shrink */
        double fade;   /* 0x60 of the alpha, per frame */
        GXColor color; /* 0x68 */
    };

    void initStar(CStar *star, int no);
    void restartStar(CStar *star);
    const CStar &getStar(int no) const { return m_star.at(no); }
    void setProc(ProcFunc proc) { m_proc = proc; }

    int m_num;                 /* 0x44 */
    std::vector<CStar> m_star; /* 0x48 */
    ProcFunc m_proc;           /* 0x54 set by onGame() only */
};

} // namespace m634

#endif
