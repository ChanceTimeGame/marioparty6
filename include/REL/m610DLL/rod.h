/* rod.h -- m610::CRod (rod.cpp): keeps two points at the distance that they had when it was made. Size 0xC. The names
 * are guesses. */
#ifndef M610DLL_ROD_H
#define M610DLL_ROD_H

#include "REL/m610DLL/point_mass.h"

namespace m610 {

class CRod {
public:
    CRod(CPointMass *a, CPointMass *b);
    double getDistance() const;
    void update();

private:
    CPointMass *m_a; /* 0x0 */
    CPointMass *m_b; /* 0x4 */
    real m_length;   /* 0x8 */
};

} // namespace m610

#endif
