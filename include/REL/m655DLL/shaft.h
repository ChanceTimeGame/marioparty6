#ifndef M655DLL_SHAFT_H
#define M655DLL_SHAFT_H

#include "REL/m655DLL/singleton.h"

namespace m655 {

class CShaft : public CSingleton<CShaft> {
public:
    void setLevel(float level);
};

} // namespace m655

#endif
