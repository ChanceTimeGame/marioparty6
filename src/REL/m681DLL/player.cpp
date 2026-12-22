/* player.cpp -- the players: they copy the pose on the monitor, or fall into the pipe */
#define M681DLL_MINIGAME_LATER
#include "REL/m681DLL/unit.h"
#include "REL/m681DLL/minigame.h"
#include "REL/m681DLL/player.h"
#include "REL/m681DLL/angle.h"
#include "REL/m681DLL/pan.h"
#include "REL/m681DLL/random.h"
#include "REL/m681DLL/referee.h"

extern "C" {
#include "game/hsfex.h"
}

namespace m681 {

static const unsigned int s_motionNum[9] = {
    0x930000, 0x930001, 0x930006, 0x8E00C1, 0x930019, 0x8E0072, 0x8E00D5, 0x8E00C2, 0x8E00C5,
};

static inline void SetCoinBonus(int no, int coin)
{
    if (!_CheckFlag(FLAG_MG_PRACTICE)) {
        GwPlayer[no].mgCoinBonus = coin;
    }
}

CPlayer::CPlayer(int no, const Vec *pos)
    : CGameObj(0), CPlayerChara(no, 1),
      m_input(isCom() ? static_cast<CInput *>(new CInputCom(getComDif())) : static_cast<CInput *>(new CInputPad)),
      m_pipe(new CPipe(no)), m_pos(*pos), m_leftMot(0.0f, 0), m_rightMot(0.0f, 0), m_item1(new CModel(0x8C0009U)),
      m_item0(new CModel(0x8C000AU)), m_failFrame(0), m_dropFrame(0), m_frame(0.0f), m_comWait(0.0f), m_pipeWait(2.0f),
      m_pipeFrame(0.0f), m_poseTime(0.2f), m_unkAC(6.0f), m_unkB0(0.0f), m_unkB8(0), m_rank(0), m_aliveF(true),
      m_failF(false), m_hook1(CharModelItemHookGet(getCharNo(), 2, 1)), m_hook0(CharModelItemHookGet(getCharNo(), 2, 0))
{
    listen(0);
    listen(1);
    setProc(&CPlayer::procIdle);
    setLayer(4);
    add(s_motionNum, 9);
    set(0x8E00C1);
    setOverlay(*this, 0x8E00C2);
    m_poseMaxTime = getMotOverlayMaxTime();
    setOverlay(*this, 0x8E00D5);
    CModel::setAttr(HU3D_MOTATTR_OVL_LOOP);
    setItem(1, m_item1.get());
    setItem(0, m_item0.get());
    m_pose.left = DIR_NONE;
    m_pose.right = DIR_NONE;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    setPos(&m_pos);
    setRot(&m_rot);
    CharModelVoicePanSet(getCharNo(), GetPan(no));
}

CPlayer::~CPlayer() {}

/* moves both arms from where they are to m_pose; each arm's motion runs through the directions */
void CPlayer::startPose()
{
    set(0x8E00C5);
    CModel::setAttr(HU3D_MOTATTR_PAUSE);
    setOverlay(*this, 0x8E00C2);
    CModel::setAttr(HU3D_MOTATTR_OVL_PAUSE);
    float max = m_poseMaxTime;
    int time = SecToFrame(m_poseTime);
    float up = max;
    float side = 0.5 * max;
    float none = 0.2 * max;
    switch (m_pose.left) {
        case DIR_NONE:
            m_leftMot.set(none, time);
            break;
        case DIR_UP:
            m_leftMot.set(up, time);
            break;
        case DIR_DOWN:
            m_leftMot.set(0.0f, time);
            break;
        case DIR_LEFT:
            m_leftMot.set(side, time);
            break;
    }
    switch (m_pose.right) {
        case DIR_NONE:
            m_rightMot.set(none, time);
            break;
        case DIR_UP:
            m_rightMot.set(up, time);
            break;
        case DIR_DOWN:
            m_rightMot.set(0.0f, time);
            break;
        case DIR_RIGHT:
            m_rightMot.set(side, time);
            break;
    }
}

void CPlayer::clearPose()
{
    m_pose.left = DIR_NONE;
    m_pose.right = DIR_NONE;
    startPose();
}

void CPlayer::procIdle() {}

/* turns its back to the camera */
void CPlayer::procTurn()
{
    if (m_rot.y <= 180.0f) {
        m_rot.y += PerSec(150.0);
    }
}

/* shows the first pose */
void CPlayer::procExample()
{
    CReferee *referee = CReferee::getInstance();

    SendEvent(getNo() + 2, 0, 2.4f);
    m_pose.left = referee->m_pose.left;
    m_pose.right = referee->m_pose.right;
    startPose();
    setProc(&CPlayer::procIdle);
}

void CPlayer::procExampleEnd()
{
    if (!m_leftMot.isRunning() && !m_rightMot.isRunning()) {
        clearPose();
        setProc(&CPlayer::procIdle);
    }
}

void CPlayer::procRound()
{
    m_pose.left = DIR_NONE;
    m_pose.right = DIR_NONE;
}

/* the pose follows the input */
void CPlayer::procPose()
{
    CPose old = m_pose;

    if (m_aliveF == true) {
        m_input->get(this);
    }
    if (m_pose != old) {
        startPose();
    }
    m_frame += 1.0f;
}

void CPlayer::procJudge()
{
    CReferee *referee = CReferee::getInstance();

    if (m_aliveF == true) {
        if (m_pose != referee->m_pose) {
            m_failF = true;
            SendEvent(getNo() + 2, 1, 0.0f);
        } else {
            SendEvent(getNo() + 2, 0, 0.0f);
        }
    }
    referee->m_judgeNum++;
    if (referee->m_judgeNum >= 4) {
        referee->m_judgeNum = 4 - referee->m_aliveNum;
        SendEvent(0, EVENT_9, 0.0f);
    }
}

void CPlayer::procFail()
{
    CReferee *referee = CReferee::getInstance();

    if (m_failF == true && m_aliveF == true) {
        referee->m_aliveNum--;
        m_aliveF = false;
        m_pipeWait += referee->m_unk40;
        referee->m_unk40 += 0.2f;
        CharModelHookDustCreate(getCharNo(), m_hook1);
        CharModelHookDustCreate(getCharNo(), m_hook0);
        setProc(&CPlayer::procFall);
    }
    referee->m_judgeNum++;
    if (referee->m_judgeNum >= 4) {
        referee->m_judgeNum = 4 - referee->m_aliveNum;
        if (referee->m_aliveNum <= 1) {
            SendEvent(0, EVENT_END, 0.0f);
        } else {
            SendEvent(0, EVENT_ROUND, 0.0f);
        }
    }
}

void CPlayer::on_update()
{
    (this->*m_proc)();
    if (m_leftMot.isRunning()) {
        CChara::setMotTime(m_leftMot.update());
    }
    if (m_rightMot.isRunning()) {
        setMotOverlayTime(m_rightMot.update());
    }
    setPos(&m_pos);
    setRot(&m_rot);
}

/* turns to the camera again */
void CPlayer::procWin()
{
    if (m_rot.y <= 360.0f) {
        m_rot.y += PerSec(240.0);
    } else {
        shift(0x930000, 8.0f, 0.0f, HU3D_MOTATTR_LOOP);
        setProc(&CPlayer::procIdle);
    }
    CharModelHookDustCreate(getCharNo(), m_hook1);
    CharModelHookDustCreate(getCharNo(), m_hook0);
}

/* channel 1: a player has failed; channel 0: the game */
void CPlayer::on_event(const CEvent *event)
{
    if (event->ch == 1) {
        if (event->type == 0 && !m_aliveF) {
            m_rank++;
        }
        return;
    }
    CReferee *referee = CReferee::getInstance();
    switch (event->type) {
        case EVENT_INTRO0:
            setProc(&CPlayer::procTurn);
            break;
        case EVENT_INTRO1:
            break;
        case EVENT_INTRO2:
            setProc(&CPlayer::procExample);
            break;
        case EVENT_INTRO3:
            m_leftMot.set(0.2 * m_poseMaxTime, SecToFrame(m_poseTime));
            m_rightMot.set(0.2 * m_poseMaxTime, SecToFrame(m_poseTime));
            setProc(&CPlayer::procExampleEnd);
            break;
        case EVENT_ROUND:
            referee->m_unk40 = 0.0f;
            if (m_aliveF == true) {
                clearPose();
                setProc(&CPlayer::procRound);
            }
            if (referee->m_time >= 2.0f) {
                m_poseTime = 0.2f;
            } else if (referee->m_time >= 1.0f) {
                m_poseTime = 0.1f;
            } else {
                m_poseTime = 0.05f;
            }
            break;
        case EVENT_TIME_UP:
            if (m_aliveF == true) {
                setProc(&CPlayer::procPose);
            }
            m_frame = 0.0f;
            m_comWait = referee->m_time * CRandom::frandom(0.8f);
            break;
        case EVENT_JUDGE:
            if (m_aliveF == true) {
                m_leftMot.set(0.2 * m_poseMaxTime, SecToFrame(0.2));
                m_rightMot.set(0.2 * m_poseMaxTime, SecToFrame(0.2));
                setProc(&CPlayer::procJudge);
            }
            break;
        case EVENT_9:
            if (m_aliveF == true) {
                setProc(&CPlayer::procFail);
            }
            break;
        case EVENT_FINISH:
            resetMotOverlay();
            if (m_aliveF == true) {
                shift(0x930001, 8.0f, 0.0f, HU3D_MOTATTR_LOOP);
                setProc(&CPlayer::procWin);
                CReferee *winner = CReferee::getInstance();
                winner->m_winner = getNo();
            }
            break;
        case EVENT_RESULT: {
            /* a draw in the first round pays 3 coins to all */
            int coin = referee->isWinner() != false ? m_rank : referee->m_round == 1 ? 3 : m_rank - 1;
            SetCoinBonus(getNo(), coin);
            if (m_aliveF) {
                CharModelVoicePanSet(getCharNo(), 64);
                shift(0x930006, 8.0f, 0.0f, 0);
            }
            setProc(&CPlayer::procIdle);
            break;
        }
        default:
            if (m_aliveF == true) {
                setProc(&CPlayer::procIdle);
            }
            break;
    }
}

void CPlayer::setItem(s16 hand, CModel *model)
{
    char *hook = CharModelItemHookGet(getCharNo(), 2, hand);

    setHook(hook, *model);
}

void CPlayer::procFall()
{
    m_failFrame++;
    if (m_failFrame >= SecToFrame(1.0)) {
        shift(0x930019, 8.0f, 0.0f, 0);
        setProc(&CPlayer::procHang);
    }
}

void CPlayer::procHang()
{
    m_failFrame++;
    if (m_failFrame >= SecToFrame(2.0)) {
        rumble(RUMBLE_HEAVY, 24);
        shift(0x8E0072, 8.0f, 0.0f, 0);
        resetShadow();
        CharFXPlayPan(getCharNo(), 0x24C, GetPan(getCharNo())); /* GetPan takes the player's number */
        setProc(&CPlayer::procDrop);
    }
}

/* falls through the hole, then waits below before the pipe spits it out */
void CPlayer::procDrop()
{
    CReferee *referee = CReferee::getInstance();

    m_dropFrame++;
    m_pos.y -= 1.5f * m_dropFrame;
    if (m_pos.y <= -300.0f) {
        m_pipeFrame += 1.0f;
        if (m_pipeFrame >= SecToFrame(m_pipeWait)) {
            m_pipe->start();
            setProc(&CPlayer::procPipe);
            setLayer(1);
            set(0x8E00C5);
            CModel::setAttr(HU3D_MOTATTR_PAUSE);
            m_leftMot.set(m_poseMaxTime, SecToFrame(0.1f));
            m_rightMot.set(m_poseMaxTime, SecToFrame(0.1f));
        }
    }
}

void CPlayer::procPipe()
{
    Mtx mtx;

    m_pipe->getMtx(mtx);
    Hu3DMtxTransGet(mtx, &m_pos);
    Hu3DMtxRotGet(mtx, &m_rot);
}

} // namespace m681
