/* hit.h -- m610::CHitObj (hit.cpp): a sphere on the global list of the things that can touch each other. Size 0x20 */
#ifndef M610DLL_HIT_H
#define M610DLL_HIT_H

#include "REL/m610DLL/sphere.h"

namespace m610 {

/* what a CHitObj belongs to; HitCheck gives the lower type first */
enum { HIT_PLAYER = 0, HIT_DOSSUN = 1, HIT_BAR = 3 };

/* a and b are the objects' owners */
typedef void (*HitFunc)(int typeA, void *a, int typeB, void *b);

class CHitObj : public CSphere {
public:
    CHitObj(int type, void *owner);
    ~CHitObj();
    static void Check(HitFunc func); /* calls func for every pair that touches */
    void deactivate();
    void activate();

private:
    int m_type;      /* 0x10 */
    void *m_owner;   /* 0x14 */
    bool m_active;   /* 0x18 */
    CHitObj *m_next; /* 0x1C */
};

} // namespace m610

#endif
