/* watereff.h -- m611::CWaterEff (watereff.cpp): the surface of the sea, a disc that follows the camera and bends what is
 * under it. Size 0x130 */
#ifndef M611DLL_WATEREFF_H
#define M611DLL_WATEREFF_H

#include "REL/m611DLL/gameobject.h"
#include "REL/m611DLL/model.h"
#include "REL/m611DLL/singleton.h"
#include <vector>

namespace m611 {

class CWaterEff : public CGameObject, public CSingleton<CWaterEff>, public CModel {
public:
    CWaterEff();
    virtual ~CWaterEff();
    virtual void on_new_mode(int mode);
    static void GetCamera(Vec *pos, float *far);
    virtual void on_update();
    static void Hook(HU3D_MODEL *modelP, Mtx *mtx);
    void loadScreenTex(GXTexMapID map, u32 texMtx, Mtx mv);
    void loadBumpTex(GXTexMapID map, u32 texMtx);
    void loadWaveTex(GXTexMapID map, u32 texMtx);
    void setIndStage(GXIndTexStageID stage, GXTexMapID map, GXTexCoordID coord);
    void draw(Mtx *mtx);
    void drawDisc();

    /* 0x10 CModel base (the hook model) */
    GXTexObj m_screenTex;          /* 0x14 over m_copyBuf: 320x240 RGB565, clamp */
    GXTexObj m_bumpTex;            /* 0x34 over m_bumpData: 128x128 IA8, repeat, mipmapped (LOD 0..7) */
    std::vector<signed char> m_copyBuf;   /* 0x54 */
    void *m_bumpData;              /* 0x60 never freed (retail) */
    ANIMDATA *m_waveAnim;          /* 0x64 never killed (retail) */
    Mtx m_model;                   /* 0x68 disc model matrix */
    Mtx m_texMtxWave;              /* 0x98 TEXMTX3 (TC1) */
    Mtx m_texMtxBump;              /* 0xC8 TEXMTX1 (TC2 -> IND0) */
    Mtx m_texMtxWave2;             /* 0xF8 TEXMTX2 (TC3 -> IND1) */
    float m_scrollA;               /* 0x128 -= 10/7 a frame */
    float m_scrollB;               /* 0x12C -= 10/17 a frame */
};

} // namespace m611

#endif
