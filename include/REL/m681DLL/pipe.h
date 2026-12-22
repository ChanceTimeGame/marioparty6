/* pipe.h -- m681::CPipe (pipe.cpp): the path along which a player leaves its pipe, an object with an animation. Size 0x8 */
#ifndef M681DLL_PIPE_H
#define M681DLL_PIPE_H

#include "REL/m681DLL/model.h"

namespace m681 {

class CPipe : public CModel {
public:
    CPipe(int no); /* no is not used */
    ~CPipe();
    void start();
    void getPosRot(Vec *pos, Vec *rot);
    MtxPtr getMtx(Mtx mtx);

private:
    char *m_name; /* 0x4 the object that moves */
};

} // namespace m681

#endif
