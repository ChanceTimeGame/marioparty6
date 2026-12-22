/* monitor.cpp -- the screen. The assert sits on line 119. */
#include "REL/m681DLL/monitor.h"
#include "REL/m681DLL/game_object2.h"
#include "REL/m681DLL/referee.h"
#include "REL/m681DLL/sound3d.h"
#include "REL/m681DLL/unit.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

namespace m681 {

static const unsigned int s_animNo[CMonitor::NUMBEROF_ANIM] = { 0x8C000E, 0x8C000F, 0x8C000D };

/* a copy of the frame, taken every frame; the monitor shows it at the end. Size 0x40 */
class CScreenCopy : public CHookObj, public CSingleton<CScreenCopy> {
public:
    enum { WIDTH = 320, HEIGHT = 240 };

    CScreenCopy();
    virtual ~CScreenCopy() {}
    virtual void on_update() {}
    virtual void draw(Mtx *mtx);
    void load(GXTexMapID map);

private:
    std::vector<s8> m_buf; /* 0x14 */
    GXTexObj m_tex;        /* 0x20 */
};

CScreenCopy::CScreenCopy() : CHookObj(4), m_buf(GXGetTexBufferSize(WIDTH, HEIGHT, GX_TF_RGB565, GX_FALSE, 0))
{
    setLayer(6);
    GXInitTexObj(&m_tex, GetData(m_buf), WIDTH, HEIGHT, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
}

void CScreenCopy::load(GXTexMapID map)
{
    GXLoadTexObj(&m_tex, map);
}

void CScreenCopy::draw(Mtx *mtx)
{
    GXSetTexCopySrc(0, 0, WIDTH * 2, HEIGHT * 2);
    GXSetTexCopyDst(WIDTH, HEIGHT, GX_TF_RGB565, GX_TRUE);
    GXCopyTex(GetData(m_buf), GX_FALSE);
    GXPixModeSync();
}

























































CMonitor::CMonitor()
    : CGameObj(4), CModelMotion(0x8C000B), m_proc(&CMonitor::procIdle), max_frames(0.0f), m_width(48), m_height(36), m_count(0),
      m_maxCount(0)
{
    m_pose.left = DIR_NONE;
    m_pose.right = DIR_NONE;
    m_frame = 0;
    m_copyF = false;
    setLayer(3);
    setAttr(HU3D_MOTATTR_LOOP);
    addMotion(0x8C000C);
    setMotionOverlay(0x8C000C);
    setAttr(HU3D_MOTATTR_OVL_PAUSE);
    max_frames = getMotOverlayMaxTime();
    assert(max_frames > 0);
    setMotOverlayTime(0.0f);
    for (int i = 0; i < NUMBEROF_ANIM; i++) {
        m_anim.push_back(HuSprAnimDataRead(s_animNo[i]));
    }
    Hu3DModelMatHookSet(static_cast<CModelMotion *>(this)->id(), MatHook);
    listen(0);
}

CMonitor::~CMonitor() {}

/* shows pose for sec seconds */
void CMonitor::setPose(const CPose &pose, float sec)
{
    m_pose = pose;
    int count = SecToFrame(sec);
    m_count = count;
    m_maxCount = count;
    setProc(&CMonitor::procCount);
}

void CMonitor::on_update()
{
    (this->*m_proc)();
    m_frame++;
    float rate = m_maxCount <= 0 ? 0.0 : 1.0 - (float)getCount() / m_maxCount;
    setMotOverlayTime(rate * max_frames);
    if (m_copyF) {
        if (CScreenCopy::getInstancePtr() == NULL) {
            new CScreenCopy;
        }
    }
}

void CMonitor::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_INTRO3:
            m_pose.left = DIR_NONE;
            m_pose.right = DIR_NONE;
            break;
        case EVENT_FINISH:
            if (CReferee::getInstance()->isWinner()) {
                m_copyF = true;
            }
            break;
    }
}

bool CMonitor::isTimeUp()
{
    return m_pose.left != DIR_NONE && m_pose.right != DIR_NONE && isCountEnd();
}

void CMonitor::procIdle() {}

void CMonitor::procCount()
{
    bool end;
    int old = LerpInt(1.0, 4.0, (float)getCount() / m_maxCount);
    end = false;
    if (m_count > 0 && --m_count == 0) {
        end = true;
    }
    int no = LerpInt(1.0, 4.0, (float)getCount() / m_maxCount);
    if (m_count > 0) {
        if (old != no) {
            PlaySe(0x91B);
        }
    } else {
        PlaySe(0x91C);
        setProc(&CMonitor::procIdle);
    }
}

void CMonitor::MatHook(HU3D_DRAW_OBJ *drawObj, HSF_MATERIAL *material)
{
    CMonitor::getInstance()->setMaterial();
}

void CMonitor::setMaterial()
{
    if (m_copyF) {
        setCopyMaterial();
    } else {
        setPoseMaterial();
    }
}

/* turns a hand's texture by angle and moves it by (x, y) */
static void SetHandMtx(Mtx m, float angle, float x, float y)
{
    Mtx trans;

    PSMTXRotRad(m, 'z', angle);
    PSMTXScaleApply(m, m, 2.0f, 2.0f, 1.0f);
    PSMTXTrans(trans, -0.5f, -0.5f, 0.0f);
    PSMTXConcat(m, trans, m);
    PSMTXTransApply(m, m, 0.5f, 0.5f, 0.0f);
    PSMTXTrans(trans, x, y, 0.0f);
    PSMTXConcat(m, trans, m);
}

static void SetTev(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXTevColorArg a, GXTevColorArg b, GXTevColorArg c,
    GXTevColorArg d, GXTevAlphaArg alpha)
{
    GXSetTevOrder(stage, coord, map, GX_COLOR_NULL);
    GXSetTevColorIn(stage, a, b, c, d);
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, alpha);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

/* the two hands over the number, then the dots of the screen */
void CMonitor::setPoseMaterial()
{
    static const float s_angle[] = { 0.0f, M_PI / 2, -M_PI / 2, M_PI, 0.0f };
    int no = isCountEnd() ? (isPoseEnd() ? 0 : 4) : LerpInt(1.0, 4.0, (float)getCount() / m_maxCount);

    HuSprTexLoad(m_anim[2], no, GX_TEXMAP0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(m_anim[0], 0, GX_TEXMAP1, GX_CLAMP, GX_CLAMP, GX_NEAR);
    HuSprTexLoad(m_anim[1], 0, GX_TEXMAP2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    const float &left = s_angle[m_pose.left];
    const float &right = s_angle[m_pose.right];
    Mtx leftMtx;
    Mtx rightMtx;
    Mtx dotMtx;
    SetHandMtx(leftMtx, left, 0.25f, 0.0f);
    SetHandMtx(rightMtx, right, -0.25f, 0.0f);
    PSMTXScale(dotMtx, m_width, m_width, 1.0f);
    GXLoadTexMtxImm(leftMtx, GX_TEXMTX0, GX_MTX2x4);
    GXLoadTexMtxImm(rightMtx, GX_TEXMTX1, GX_MTX2x4);
    GXLoadTexMtxImm(dotMtx, GX_TEXMTX2, GX_MTX2x4);
    GXSetNumTexGens(4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);
    GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX2);
    GXSetNumTevStages(4);
    SetTev(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC, GX_CA_ZERO);
    GXTevColorArg hand = isPoseEnd() ? GX_CC_TEXA : GX_CC_ZERO;
    SetTev(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_CC_CPREV, GX_CC_TEXC, hand, GX_CC_ZERO, GX_CA_ZERO);
    SetTev(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP1, GX_CC_CPREV, GX_CC_TEXC, hand, GX_CC_ZERO, GX_CA_ZERO);
    SetTev(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXA, GX_CC_ZERO, GX_CA_KONST);
}

/* the copy of the frame, tinted, and the dots */
void CMonitor::setCopyMaterial()
{
    if (CScreenCopy::getInstancePtr() == NULL) {
        return;
    }
    CScreenCopy::getInstance()->load(GX_TEXMAP0);
    HuSprTexLoad(m_anim[1], 0, GX_TEXMAP1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    Mtx m;
    PSMTXScale(m, 0.6f, 0.7f, 1.0f);
    PSMTXTransApply(m, m, 0.2f, 0.15f, 0.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX0, GX_MTX2x4);
    PSMTXScale(m, m_width, m_width, 1.0f);
    GXLoadTexMtxImm(m, GX_TEXMTX1, GX_MTX2x4);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);
    GXColor color = { 255, 192, 128, 80 };
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(2);
    SetTev(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_CC_TEXC, GX_CC_C0, GX_CC_A0, GX_CC_ZERO, GX_CA_ZERO);
    SetTev(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXA, GX_CC_ZERO, GX_CA_KONST);
}

} // namespace m681
