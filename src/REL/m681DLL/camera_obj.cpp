/* camera_obj.cpp -- the game camera */
#include "REL/m681DLL/camera_obj.h"
#include "REL/m681DLL/pose.h"
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/unit.h"

namespace m681 {

enum { VIEW_GAME = 4, VIEW_FINISH = 5 };

/* the view of each player that can win, then the whole stage */
static const CCameraView s_view[6] = {
    { { -376.891f, 440.0f, 357.261f }, { -0.12025834f, 0.0f, -0.0f, 0.99274266f } },
    { { -147.315f, 380.0f, 530.0f }, { -0.12025834f, 0.0f, -0.0f, 0.99274266f } },
    { { 121.2674f, 390.0f, 355.03198f }, { -0.12025834f, 0.0f, -0.0f, 0.99274266f } },
    { { 334.3227f, 470.0f, 488.9128f }, { -0.12025834f, 0.0f, -0.0f, 0.99274266f } },
    { { 0.0f, 725.449f, 1221.631f }, { -0.12026043f, 0.0f, -0.0f, 0.9927424f } },
    { { 0.0f, 725.449f, 1221.631f }, { -0.12026043f, 0.0f, -0.0f, 0.9927424f } },
};

template <class T>
static inline T Min(T a, T b)
{
    return a < b ? a : b;
}

CCameraObj::CCameraObj() : CGameObj(3), m_frame(0)
{
    listen(0);
    setProc(&CCameraObj::procIdle);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 1.0f, 8000.0f, 1.2f);
    Hu3DBGColorSet(0, 0, 0);
    m_camera.setView(&s_view[VIEW_GAME]);
    m_debugCamera.setCamera(&m_camera);
}

CCameraObj::~CCameraObj() {}

void CCameraObj::on_update()
{
    (this->*m_proc)();
    m_camera.setPos(1);
    m_debugCamera.update(0, 1);
}

void CCameraObj::procIdle() {}

/* not used */
void CCameraObj::procIntro() {}

/* not used */
void CCameraObj::procGame() {}

/* one second to the winner; without a winner the camera stays */
void CCameraObj::procFinish()
{
    CReferee *referee = CReferee::getInstance();

    if (referee->isWinner() != false) {
        int no = referee->m_winner;
        float t = Min(1.0 / 60.0 * m_frame, 1.0);
        CCameraView *from = const_cast<CCameraView *>(&s_view[VIEW_FINISH]);
        CCameraView *to = const_cast<CCameraView *>(&s_view[no]);
        m_camera.lerpView(from, to, t);
        m_frame++;
    }
}

/* not used */
void CCameraObj::procResult() {}

void CCameraObj::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_FINISH:
            setProc(&CCameraObj::procFinish);
            break;
    }
}

} // namespace m681
