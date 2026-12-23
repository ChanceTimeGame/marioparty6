/* sparkle.cpp -- the stars over clean furniture. The file name is ours: retail has no Id string here. */
#include "REL/m634DLL/sparkle.h"
#include "REL/m634DLL/random.h"
#include "REL/m634DLL/util.h"

extern "C" void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT,
    GXTexFilter filter);

namespace m634 {

CSpriteObj::CSpriteObj(ANIMDATA *anim) : m_endF(false), m_anim(anim)
{
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_time = 0.0f;
    m_frame = 0;
    m_3C = 0;
}

CSpriteObj::~CSpriteObj() {}

CSparkle::CSparkle(ANIMDATA *anim, int num, int layer) : CSpriteObj(anim)
{
    setCamera(HU3D_CAM1);
    setLayer(layer);
    m_num = num;
    for (int i = 0; i < m_num; i++) {
        CStar star;
        m_pos.x = 0.0f;
        m_pos.y = 0.0f;
        m_pos.z = 0.0f;
        initStar(&star, 0);
        m_star.push_back(star);
    }
}

CSparkle::~CSparkle() {}

void CSparkle::initStar(CStar *star, int no)
{
    GXColor color = { 255, 220, 50, 255 };
    Vec ofs;
    ofs.x = CRandom::frandom(-100.0f, 100.0f);
    ofs.y = CRandom::frandom(-50.0f, 50.0f);
    ofs.z = CRandom::frandom(-100.0f, 100.0f);
    star->state = STATE_FREE;
    star->no = no;
    star->wait = 60.0 * no / 5.0 * CRandom::frandom(0.8f, 1.2f);
    star->center.x = m_pos.x;
    star->center.y = m_pos.y;
    star->center.z = m_pos.z;
    PSVECAdd(&star->center, &ofs, &star->pos);
    star->vel.x = 0.0f;
    star->vel.y = 0.0f;
    star->vel.z = 0.0f;
    star->width = 100.0;
    star->height = 100.0;
    star->rot = 45.0;
    star->scale = 0.0;
    star->rate = 1.05;
    star->max = 1.0;
    star->fade = 1.0;
    star->color = color;
}

void CSparkle::restartStar(CStar *star)
{
    Vec ofs;
    ofs.x = CRandom::frandom(-100.0f, 100.0f);
    ofs.y = CRandom::frandom(-50.0f, 50.0f);
    ofs.z = CRandom::frandom(-100.0f, 100.0f);
    star->state = STATE_AGAIN;
    star->wait = 60.0 * star->no / 5.0 * CRandom::frandom(0.8f, 1.2f);
    star->pos.x = star->center.x;
    star->pos.y = star->center.y;
    star->pos.z = star->center.z;
    PSVECAdd(&star->center, &ofs, &star->pos);
    star->rot = 45.0;
    star->scale = 0.0;
    star->rate = 1.05;
    if (star->max > 0.5) {
        star->max -= 0.05;
    }
    star->fade = 1.0;
    star->color.a = 255;
}

void CSparkle::start(const Vec *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    for (int i = 0, no = 0; i < m_num; i++) {
        CStar *star = &m_star.at(i);
        if (no == START_NUM) {
            break;
        }
        if (star->state == STATE_FREE) {
            initStar(star, no);
            star->state = STATE_FIRST;
            no++;
        }
    }
}

void CSparkle::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    for (int i = 0; i < m_num; i++) {
        CStar *star = &m_star.at(i);
        if (star->state == STATE_FREE) {
            continue;
        }
        if (star->wait > 1) {
            star->wait--;
            continue;
        }
        if (star->wait == 1) {
            star->wait--;
            star->scale = 0.2;
        }
        star->color.a -= star->fade;
        star->rot += 2.0;
        star->scale *= star->rate;
        if (star->scale > star->max && star->rate > 1.0) {
            star->rate = 1.0 - (star->rate - 1.0);
        }
        if (star->rate > 1.0 || star->scale > 0.2) {
            continue;
        }
        if (star->no > 2) {
            star->scale = 0.0;
            star->state = STATE_END; /* never free again */
        } else {
            restartStar(star);
        }
    }
}

void CSparkle::draw(Mtx *mtx)
{
    Mtx scale, m, rot, inv;
    PSMTXTranspose(*mtx, inv);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    HuSprTexLoad(m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (int i = 0; i < m_num; i++) {
        CStar star = getStar(i);
        if (0.0 == star.scale) {
            continue;
        }
        GXSetTevColor(GX_TEVREG0, star.color);
        PSMTXScale(scale, star.scale, star.scale, 1.0f);
        PSMTXTrans(m, star.pos.x, star.pos.y, star.pos.z);
        PSMTXRotRad(rot, 'z', MTXDegToRad(star.rot));
        PSMTXConcat(*mtx, m, m);
        PSMTXConcat(m, inv, m);
        PSMTXConcat(m, scale, m);
        PSMTXConcat(m, rot, m);
        GXLoadPosMtxImm(m, GX_PNMTX0);
        float w = star.width / 2.0;
        float h = star.height / 2.0;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-w, h, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(w, h, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(w, -h, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
        GXPosition3f32(-w, -h, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
    }
}

void CSparkle::onGame(int type)
{
    switch (type) {
        case GAME_FADEIN:
            m_time = 0.0f;
            m_frame = 0;
            setProc(&CSparkle::procStart);
            break;
        case GAME_START:
            setProc(&CSparkle::procPlay);
            break;
        case GAME_FINISH:
            m_endF = true;
            setProc(&CSparkle::procEnd);
            break;
    }
}

void CSparkle::procIdle() {}

void CSparkle::procStart() {}

void CSparkle::procPlay() {}

void CSparkle::procEnd() {}

} // namespace m634
