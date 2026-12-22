#include "REL/m648DLL/minigame.h"
#include "REL/m648DLL/kuribo.h"
#include "REL/m648DLL/angle.h"
#include "REL/m648DLL/random.h"

namespace m648 {

static Vec s_circle[33];
TLinkList<CKuribo> CKuribo::list;

CKuriboMan::CKuriboMan() : m_model(0x6B0009U), m_seatModel(0x6B000DU)
{
    static char *seatName[NUMBEROF_KURIBO] = {
        "kuri01", "kuri02", "kuri03", "kuri04", "kuri05", "kuri06", "kuri07", "kuri08",
        "kuri09", "kuri10", "kuri11", "kuri12", "kuri13", "kuri14", "kuri15", "kuri16",
    };
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_PMOTION);
    addMotion(0x6B000A);
    addMotion(0x6B000B);
    addMotion(0x6B000C);
#line 56 "kuribo.cpp"
    assert(m_mot_id.size() == NUMBEROF_PMOTION);
    for (int i = 0; i < 33; i++) {
        float angle = 360.0f * ((i & 31) / 32.0f) - 180.0f;
        angle += 90.0f;
        if (angle > 180.0f) {
            angle -= 360.0f;
        }
        float rad = DEG_TO_RAD(angle);
        s_circle[i].x = 50.0 * cos(rad);
        s_circle[i].y = 0.0f;
        s_circle[i].z = 50.0 * sin(rad);
    }
    id = m_seatModel.id();
    for (int i = 0; i < NUMBEROF_KURIBO; i++) {
        m_seatModel.shadowOnObj(seatName[i]);
        new CKuribo(m_model, i);
    }
}

s16 CKuriboMan::addMotion(unsigned int dataNum)
{
    s16 id = Hu3DJointMotion(m_model.id(), HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    m_mot_id.push_back(id);
    return id;
}

CKuriboMan::~CKuriboMan()
{
    CKuribo::Close();
}

void CKuriboMan::on_update()
{
    CKuribo::UpdateAll();
}

void CKuriboMan::getSeatPos(Vec *pos, int no)
{
    static char *seatName[NUMBEROF_KURIBO] = {
        "kuri01", "kuri02", "kuri03", "kuri04", "kuri05", "kuri06", "kuri07", "kuri08",
        "kuri09", "kuri10", "kuri11", "kuri12", "kuri13", "kuri14", "kuri15", "kuri16",
    };
    Hu3DModelObjPosGet(m_seatModel, seatName[no], (HuVecF *)pos);
}

void CKuriboMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

CKuribo::CKuribo(CModel &model, int no) : m_model(model), m_no(no), m_frame(0)
{
    insertBack(&list);
    m_motion = -1;
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelScaleSet(id, 1.5f, 1.5f, 1.5f);
    if (GWMgTimeGet() != 0) {
        Hu3DModelAmbSet(id, 0.4f, 0.4f, 0.4f);
    }
    m_shadowModel = Hu3DHookFuncCreate((HU3D_MODEL_HOOK)DrawHook);
    HU3D_MODEL *modelP = &Hu3DData[m_shadowModel];
    modelP->hookData = this;
    m_timer = SecToFrameF(CRandom::randomMantissa()) + SecToFrameF(1.0f);
    setMotion(0, false);
    setProc(&CKuribo::procIdle);
}

CKuribo::~CKuribo()
{
    Hu3DModelKill(m_shadowModel);
}

void CKuribo::Close()
{
    while (!list.isEmpty()) {
        delete list.last();
    }
}

void CKuribo::UpdateAll()
{
    TLinkList<CKuribo>::exec(&list, Update);
}

void CKuribo::Update(CKuribo *kuribo)
{
    (kuribo->*kuribo->m_proc)();
    kuribo->updateModel();
    kuribo->m_frame++;
}

void CKuribo::updateModel()
{
    CKuriboMan::getInstance()->getSeatPos(&m_pos, m_no);
    float angle = RAD_TO_DEG(atan2(m_pos.x, -m_pos.z));
    Vec rot;
    SetVec(&rot, 0.0f, -angle, 0.0f);
    m_model.setRot(&rot);
    m_model.setPos(&m_pos);
}

void CKuribo::setMotion(int no, bool once)
{
    CKuriboMan *man = CKuriboMan::getInstance();
    HU3D_MODELID id = m_model.id();
    s16 motion = man->m_mot_id[no];
    if (m_motion != no) {
        Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
        Hu3DMotionShiftSet(id, motion, 0.0f, 8.0f, !once ? HU3D_MOTATTR_LOOP : 0);
        m_motion = no;
    }
}

void CKuribo::nextMotion()
{
    int mode = CGameObject::GetUpdateMode();
    if (mode == 3) {
        setProc(&CKuribo::procEnd);
        return;
    }
    switch (CRandom::irandom() & 3) {
        case 0:
            m_timer = 10;
            setMotion(1, true);
            setProc(&CKuribo::procJump);
            break;
        case 1:
        case 2:
            m_timer = SecToFrameF(CRandom::randomMantissa()) + SecToFrameF(1.0f);
            setMotion(2, false);
            setProc(&CKuribo::procCheer);
            break;
        default:
            m_timer = SecToFrameF(CRandom::randomMantissa()) + SecToFrameF(1.0f);
            setMotion(0, false);
            setProc(&CKuribo::procIdle);
            break;
    }
}

void CKuribo::procIdle()
{
    if (--m_timer < 0) {
        nextMotion();
    }
}

void CKuribo::procJump()
{
    if (--m_timer < 0 && Hu3DMotionEndCheck(m_model.id())) {
        nextMotion();
    }
}

void CKuribo::procCheer()
{
    if (--m_timer < 0) {
        nextMotion();
    }
}

void CKuribo::procEnd()
{
    setMotion(2, false);
}

void CKuribo::DrawHook(HU3D_MODEL *modelP, Mtx *mtx)
{
    Hu3DModelObjDrawInit();
    CKuribo *kuribo = (CKuribo *)modelP->hookData;
    kuribo->draw(mtx);
}

void CKuribo::draw(Mtx *mtx)
{
    drawShadow(mtx);
}

void CKuribo::drawShadow(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
    GXPosition3f32(m_pos.x, 1.0f + m_pos.y, m_pos.z);
    GXColor4u8(0, 0, 0, 0x80);
    for (int i = 0; i < 33; i++) {
        GXPosition3f32(m_pos.x + s_circle[i].x, 2.0f + m_pos.y, m_pos.z + s_circle[i].z);
        GXColor4u8(0, 0, 0, 0);
    }
    GXEnd();
}

} // namespace m648
