/* shutter.cpp -- CShutterMan, CShutter and CFrame. The file name is ours: retail has no Id string here. */
#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/shutter.h"
#include "REL/m603DLL/camera_obj.h"
#include "REL/m603DLL/stage.h"

namespace m603 {

TLinkList<CShutter> CShutter::list;
TLinkList<CFrame> CFrame::list;

CShutterMan::CShutterMan() {}

CShutterMan::~CShutterMan()
{
    CShutter::DeleteAll();
}

void CShutterMan::deleteFrame()
{
    CFrame::DeleteAll();
}

void CShutterMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
}

void CShutterMan::on_update()
{
    CShutter::UpdateAll();
    CFrame::UpdateAll();
}

CShutter::CShutter(int no) : m_frame(0), m_no(no), m_closeF(false)
{
    insertBack(&list);
    m_model = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook);
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    modelP->hookData = this;
    Hu3DModelLayerSet(m_model, 6);
    static const int camBit[4] = { 1, 2, 4, 8 };
    Hu3DModelCameraSet(m_model, camBit[no]);
    if (GWMgTimeGet() != 0) {
        CCameraObj::getInstance()->startBack(m_no);
        CStage::getInstance()->pause(m_no);
        new CFrame(m_no);
    }
}

CShutter::~CShutter()
{
    Hu3DModelKill(m_model);
}

void CShutter::DeleteAll()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CShutter::UpdateAll()
{
    TLinkList<CShutter>::exec(&list, Update);
}

void CShutter::Update(CShutter *shutter)
{
    shutter->m_frame++;
}

void CShutter::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CShutter *shutter = (CShutter *)modelP->hookData;
    shutter->draw(mtx);
}

void CShutter::draw(Mtx *mtx)
{
    if (GWMgTimeGet() == 0) {
        drawDay(mtx);
    } else {
        drawNight(mtx);
    }
}

/* four black triangles close from the corners, then open; deletes itself at the end */
void CShutter::drawDay(Mtx *mtx)
{
    Mtx m;
    MTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);

    float t = m_frame / 5.0f;
    if (t > 1.0f) {
        t = 2.0f - t;
        if (!m_closeF) {
            m_closeF = true;
            CCameraObj::getInstance()->startBack(m_no);
            CStage::getInstance()->pause(m_no);
            new CFrame(m_no);
        }
    }
    if (t < 0.0f) {
        delete this;
        return;
    }
    t = 2.0f * (70.0f * t);

    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(-70.0f, -70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(-70.0f, 70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(-70.0f + t, 70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXEnd();

    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(-70.0f, 70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(70.0f, 70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(70.0f, 70.0f - t, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXEnd();

    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(70.0f, 70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(70.0f, -70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(70.0f - t, -70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXEnd();

    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 3);
    GXPosition3f32(70.0f, -70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(-70.0f, -70.0f, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXPosition3f32(-70.0f, -70.0f + t, -110.0f);
    GXColor4u8(0, 0, 0, 255);
    GXEnd();
}

/* the flash: a white square that fades in eight frames; deletes itself at the end */
void CShutter::drawNight(Mtx *mtx)
{
    Mtx m;
    MTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);

    float t = m_frame / 8.0f;
    float tpLvl = 1.0f - t;
    if (tpLvl < 0.0f) {
        delete this;
        return;
    }
    int alpha = 255.0f * tpLvl;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-70.0f, -70.0f, -110.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(70.0f, -70.0f, -110.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(70.0f, 70.0f, -110.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXPosition3f32(-70.0f, 70.0f, -110.0f);
    GXColor4u8(255, 255, 255, alpha);
    GXEnd();
}

CFrame::CFrame(int no) : m_frame(0), m_no(no), m_unk12(false)
{
    insertBack(&list);
    m_model = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook);
    HU3D_MODEL *modelP = &Hu3DData[m_model];
    modelP->hookData = this;
    Hu3DModelLayerSet(m_model, 6);
    static const int camBit[4] = { 1, 2, 4, 8 };
    Hu3DModelCameraSet(m_model, camBit[no]);
}

CFrame::~CFrame()
{
    Hu3DModelKill(m_model);
}

void CFrame::DeleteAll()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CFrame::UpdateAll()
{
    TLinkList<CFrame>::exec(&list, Update);
}

void CFrame::Update(CFrame *frame)
{
    frame->m_frame++;
}

void CFrame::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CFrame *frame = (CFrame *)modelP->hookData;
    frame->draw(mtx);
}

void CFrame::draw(Mtx *mtx)
{
    drawFrame(mtx);
}

/* an orange tint over the whole photo and a white border */
void CFrame::drawFrame(Mtx *mtx)
{
    Mtx m;
    MTXIdentity(m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);

    float w = 66.92521f;
    float h = 50.0f;
    float inW = 0.89f * w;
    float inH = 0.87f * h;
    static Vec vtx[16] = {
        { -w, -h, -111.0f }, { w, -h, -111.0f }, { inW, -inH, -111.0f }, { -inW, -inH, -111.0f },
        { w, -h, -111.0f }, { w, h, -111.0f }, { inW, inH, -111.0f }, { inW, -inH, -111.0f },
        { -w, h, -111.0f }, { w, h, -111.0f }, { inW, inH, -111.0f }, { -inW, inH, -111.0f },
        { -w, -h, -111.0f }, { -w, h, -111.0f }, { -inW, inH, -111.0f }, { -inW, -inH, -111.0f },
    };
    int no = 0;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w, -h, -111.0f);
    GXColor4u8(255, 192, 64, 32);
    GXPosition3f32(w, -h, -111.0f);
    GXColor4u8(255, 192, 64, 32);
    GXPosition3f32(w, h, -111.0f);
    GXColor4u8(255, 192, 64, 32);
    GXPosition3f32(-w, h, -111.0f);
    GXColor4u8(255, 192, 64, 32);
    GXEnd();
    for (int i = 0; i < 4; i++) {
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        for (int j = 0; j < 4; j++) {
            GXPosition3f32(vtx[no].x, vtx[no].y, -111.0f);
            GXColor4u8(255, 255, 255, 255);
            no++;
        }
        GXEnd();
    }
}

} // namespace m603
