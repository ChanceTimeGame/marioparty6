/* score.cpp -- the players' score boxes. The file name is ours: retail has no Id string here. */
#include "REL/m654DLL/score.h"
#include "REL/m654DLL/game_object_man.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/sec.h"

namespace m654 {

static const u32 s_animNo[] = { 0x9B001E, 0x9B001F };

static int s_popTime = SecToFrame(0.5);
static int s_fadeTime = SecToFrame(0.2);

template <class T>
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

CScore::CScore(int charNo, int x, int y)
    : CGameObj(2), m_box(MgScoreBoxCreateChar(128, 48, charNo)),
      m_backAnim(HuSprAnimRead(HuDataSelHeapReadNum(s_animNo[0], HU_MEMNUM_OVL, HEAP_MODEL))),
      m_pointAnim(HuSprAnimRead(HuDataSelHeapReadNum(s_animNo[1], HU_MEMNUM_OVL, HEAP_MODEL))), m_point(0)
{
    MgScoreBoxPosSet((int)m_box, x, y);
    MgScoreBoxTPLvlSet((int)m_box, 0.0f);
    MgScoreBoxDispSet((int)m_box, TRUE);
    float px = 12.0 + (48.0 + (x - 64.0));
    for (int i = 0; i < NUMBEROF_POINT; i++) {
        CIcon back(m_backAnim);
        back.m_x = px;
        back.m_y = y;
        back.m_scale = 1.0f;
        back.m_tpLvl = 1.0f;
        m_back.push_back(back);
        CIcon mark(m_pointAnim);
        mark.m_x = px;
        mark.m_y = y;
        mark.m_scale = 4.0f;
        mark.m_tpLvl = 0.0f;
        m_mark.push_back(mark);
        px += 24.0f;
    }
}

CScore::~CScore() {}

int CScore::addPoint()
{
    return m_point = Min(m_point + 1, (int)NUMBEROF_POINT);
}

void CScore::on_update()
{
    MgScoreBoxTPLvlSet((int)m_box, g_scoreTPLvl.Get());
    if (m_point > 0) {
        CIcon *last = &m_mark.back();
        if (!(last->m_scale <= 1.0)) {
            for (int i = 0; i < m_point; i++) {
                CIcon *mark = &m_mark[i];
                if (!(mark->m_scale <= 1.0)) {
                    mark->m_scale -= 3.0 / s_popTime;
                    mark->m_tpLvl += 1.0 / s_popTime;
                    if (mark->m_scale <= 1.0) {
                        mark->m_scale = 1.0f;
                        mark->m_tpLvl = 1.0f;
                    }
                }
            }
        }
    }
}

void CScoreMan::Draw()
{
    std::vector<CGameObj *> objs(2);
    CGameObjMan::GetObjs(2, objs);
    int num = objs.size();
    CIcon::SetupGX();
    for (int i = 0; i < num; i++) {
        ((CScore *)objs[i])->draw();
    }
}

void CScore::draw()
{
    for (int i = 0; i < NUMBEROF_POINT; i++) {
        m_back[i].draw();
    }
    for (int i = 0; i < m_point; i++) {
        m_mark[i].draw();
    }
}

CScoreMan::CScoreMan()
{
    s16 grp = HuSprGrpCreate(1);
    s16 spr = HuSprFuncCreate(DrawHook, 99);
    HuSprGrpMemberSet((int)grp, 0, (int)spr);
    g_scoreTPLvl = CLerp<float>(0.0f, 0);
}

CScoreMan::~CScoreMan() {}

CScore *CScoreMan::Create(int no, int charNo, int x)
{
    /* fakematch: without the cast retail's copy of the pointer on the stack is missing */
    if (!(void *)getInstancePtr()) {
        new CScoreMan;
    }
    float px = x < 0 ? 80.0f : 496.0f;
    std::auto_ptr<CScore> &score = getInstance()->m_score[no];
    score.reset(new CScore(charNo, px, 64));
    return score.get();
}

void CScoreMan::on_new_mode(int mode)
{
    if (mode == 3) {
        g_scoreTPLvl.Set(1.0f, s_fadeTime);
    }
    m_execFlags &= ~(1 << mode);
}

void CScoreMan::on_update()
{
    g_scoreTPLvl.Update();
}

void CScoreMan::DrawHook(HUSPRITE *sp)
{
    Draw();
}

} // namespace m654
