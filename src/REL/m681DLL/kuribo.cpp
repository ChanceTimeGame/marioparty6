#include "REL/m681DLL/kuribo.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/random.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

struct MotionList {
    const unsigned int *no;
    int num;
};

static const unsigned int s_modelNo[2] = { 0x8C0010, 0x8C0013 };
static const unsigned int s_motionNo0[2] = { 0x8C0011, 0x8C0012 };
static const unsigned int s_motionNo1[2] = { 0x8C0014, 0x8C0015 };
static const MotionList s_motion[2] = { { s_motionNo0, 2 }, { s_motionNo1, 2 } };

CKuribo::CKuribo(const Vec *pos, int no)
    : CGameObj(2), CModelMotion(s_modelNo[no]), m_motionNo(s_motion[no].no), m_idleF(false)
{
    setPos(pos);
    setLayer(5);
    const MotionList &motion = s_motion[no];
    addMotion(motion.no, motion.num);
    setMotion(motion.no[0]);
    setMotSpeed(CRandom::frandom(0.9f, 1.1f));
    setAttr(HU3D_MOTATTR_LOOP);
    listen(0);
}

CKuribo::~CKuribo() {}

void CKuribo::on_update()
{
    float time = getMotTime();
    if (m_idleF) {
        resetAttr(HU3D_MOTATTR_LOOP);
        if (isMotEnd()) {
            shiftMotion(m_motionNo[0], SecToFrame(0.2), 0.0f, HU3D_MOTATTR_LOOP);
            m_idleF = false;
        }
    }
}

void CKuribo::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_START_MES:
        case EVENT_TIME_UP:
        case EVENT_END:
            m_idleF = true;
            break;
        case EVENT_INTRO3:
        case EVENT_JUDGE:
        case EVENT_RESULT:
            shiftMotion(m_motionNo[1], SecToFrame(0.2), 0.0f, HU3D_MOTATTR_LOOP);
            break;
    }
}

} // namespace m681
