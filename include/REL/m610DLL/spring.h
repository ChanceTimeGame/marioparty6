/* spring.h -- m610::CSpring (spring.cpp): keeps two points at the distance that they had when it was made. Size 0xC. The names
 * are guesses. */
#ifndef M610DLL_SPRING_H
#define M610DLL_SPRING_H

#include "REL/m610DLL/mass_point.h"

namespace m610 {

class CSpring {
public:
    CSpring(CMassPoint *a, CMassPoint *b);
    double getLength() const;
    void update();

    CMassPoint *getA() const { return m_a; }
    CMassPoint *getB() const { return m_b; }

private:
    CMassPoint *m_a; /* 0x0 */
    CMassPoint *m_b; /* 0x4 */
    real m_length;   /* 0x8 */
};

} // namespace m610

#endif
