#include "REL/m603DLL/minigame.h"
#include "REL/m603DLL/zako.h"
#include "REL/m603DLL/random.h"
#include "REL/m603DLL/rider.h"

namespace m603 {

static const unsigned int s_mapNum[CZako::NUMBEROF_ZAKO] = {
    0x3E0014, 0x3E0015, 0x3E0016, 0x3E0017, 0x3E0018, 0x3E0019, 0x3E001A, 0x3E001B, 0x3E001C,
    0x3E001D, 0x3E001E, 0x3E001F, 0x3E0020, 0x3E0021, 0x3E0022, 0x3E0023, 0x3E0024,
};

CZakoMan::CZakoMan() : m_model(0x3E000AU)
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_PMOTION);
    addMotion(0x3E000B);
    addMotion(0x3E000C);
#line 57 "zako.cpp"
    assert(m_mot_id.size() == NUMBEROF_PMOTION);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < CZako::NUMBEROF_ZAKO; j++) {
            new CZako(m_model, s_mapNum[j], j, i);
        }
    }
    if (GWMgTimeGet() == 0) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 2; j++) {
                new CRider(j + i * 2, i);
            }
        }
    }
}

s16 CZakoMan::addMotion(unsigned int dataNum)
{
    s16 id = Hu3DJointMotion(m_model.id(), HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    m_mot_id.push_back(id);
    return id;
}

CZakoMan::~CZakoMan() {}

void CZakoMan::on_update()
{
    if ((CRandom::irandom() & 63) < 3) {
        CZako::StartRandom();
    }
    CZako::UpdateAll();
    CRider::UpdateAll();
}

void CZakoMan::on_new_mode(int mode)
{
    m_execFlags &= ~(1 << mode);
    switch (mode) {
        case 0:
        case 1:
        case 2:
        case 3:
            break;
        case 4:
            CZako::Close();
            CRider::Close();
            break;
    }
}

} // namespace m603
