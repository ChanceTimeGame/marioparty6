/* shadow.cpp -- the scene's one shadow camera. */
#include "REL/m639DLL/shadow.h"
#include "REL/m639DLL/angle.h"
#include "REL/m639DLL/camera_ut0.h"
#include "REL/m639DLL/fan.h"
#include "REL/m639DLL/player.h"

namespace m639 {

/* the shadow camera for a light in the direction dir, just wide enough for the players and the fans */
void CreateShadow(const Vec *dir)
{
    std::vector<CSphere> players;
    CPlayer::GetShadowPoints(players);
    int playerNum = players.size();
    std::vector<CSphere> fans;
    CFan::GetShadowPoints(fans);
    int fanNum = fans.size();
    std::vector<CCtrlPoint *> points;
    for (int i = 0; i < playerNum; i++) {
        points.push_back((CCtrlPoint *)&players[i]);
    }
    for (int i = 0; i < fanNum; i++) {
        points.push_back((CCtrlPoint *)&fans[i]);
    }
    CCameraFrame frame;
    frame.left = 8;
    frame.right = 8;
    frame.top = 8;
    frame.bottom = 8;
    frame.fov = DEG_TO_RAD(10.0f);
    CCamera camera;
    camera.m_pos.x = 0.0f;
    camera.m_pos.y = 0.0f;
    camera.m_pos.z = 0.0f;
    PSVECScale(dir, &camera.m_target, -1.0f);
    camera.m_up.x = 0.0f;
    camera.m_up.y = 1.0f;
    camera.m_up.z = 0.0f;
    float dist = FitCamera(&camera, frame, points);
    Hu3DShadowCreate(10.0f, 0.1f, dist);
    Hu3DShadowPosSet(&camera.m_pos, &camera.m_up, &camera.m_target);
    Hu3DShadowSizeSet(480);
    Hu3DShadowTPLvlSet(0.4f);
}

} // namespace m639
