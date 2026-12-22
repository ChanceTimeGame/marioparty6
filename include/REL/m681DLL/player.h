#ifndef M681DLL_PLAYER_H
#define M681DLL_PLAYER_H
#include "REL/m681DLL/game.h"
#include "REL/m681DLL/p_info.h"
#include "REL/m681DLL/pose.h"
namespace m681 { class CPlayer { public: CPlayer(int no, const Vec *pos); int m_unk00[4]; CPlayerInfo m_info; int m_unk14[9]; CPose m_pose; int m_unk40[22]; float m_poseFrame; float m_poseTime; int m_unkA0[14]; }; }
#endif
