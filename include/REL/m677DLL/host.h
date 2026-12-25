/* host.h -- m677::CHost (host.cpp): the host of the show. Size 0x18. */
#ifndef M677DLL_HOST_H
#define M677DLL_HOST_H

#include "REL/m677DLL/model_color.h"
#include "REL/m677DLL/model_motion.h"
#include "REL/m677DLL/singleton.h"
#include <memory>

namespace m677 {

class CHost : public CSingleton<CHost>, public CModelMotion {
public:
    CHost(const Vec *pos);
    ~CHost();
    void startTalk(int seId); /* -1 for none */
    void startWait();
    void startPoint();
    void startSurprise();
    void startLaugh();
    void createDrop();
    /* what the table of events has for the start, the announcement and the end */
    void startEvent();
    void startResult();
    void startEnd();
    void setColorRate(float rate);

private:
    std::auto_ptr<CModelColor> m_color; /* 0x14 */
};

} // namespace m677

#endif
