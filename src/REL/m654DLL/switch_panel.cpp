#include "REL/m654DLL/switch_panel.h"
#include "REL/m654DLL/assert.h"
#include "REL/m654DLL/game_object_man.h"
#include "REL/m654DLL/param.h"
#include "REL/m654DLL/sec.h"
#include "REL/m654DLL/random.h"
#include "REL/m654DLL/sound3d.h"
#include "REL/m654DLL/man_map.h"
#include <algorithm>

namespace m654 {

/* the panels' objects in the stage model, by row */
static char *s_row0[] = { "s1_null", NULL };
static char *s_row1[] = { "s2_null", "s3_null", "s4_null", "s5_null", NULL };
static char *s_row2[] = { "s6_null", "s7_null", "s8_null", "s9_null", NULL };
static char *s_row3[] = { "s11_null", "s14_null", "s17_null", "s20null2", NULL };
static char *s_row4[] = { "s10_null", "s12_null", "s13_null", "s15_null", "s16_null", "s18_null", "s19_null", "s21_null", NULL };
static char **s_row[] = { s_row0, s_row1, s_row2, s_row3, s_row4 };

static const unsigned int s_panelData[CSwitchPanel::NUMBER_OF_TYPE] = { 0x710005, 0x710006, 0x710007 };
static const unsigned int s_effectData[CSwitchPanel::NUMBER_OF_TYPE] = { 0x710008, 0x710009, 0x71000B };

/* the random seeds: only these 71 arrangements occur */
static const int s_seed[] = {
    0x0082FCE1, 0x0119910D, 0x017F8444, 0x027CF502, 0x0323043B, 0x0330996C, 0x0AE3A80E, 0x0B2F6F96, 0x0CCF181E, 0x0DD9B868,
    0x0EEC8598, 0x100573FE, 0x13A8A37A, 0x15B3E39C, 0x16E4EDA8, 0x17612174, 0x1AF3DF7E, 0x1C485B70, 0x1EE3882F, 0x1F605CA0,
    0x1F8CE492, 0x20B0EE59, 0x214F0C51, 0x2870D22A, 0x28DCDE3C, 0x29315BFD, 0x29FEA8F0, 0x2BABEC0D, 0x2BE576B1, 0x2CBD7A9B,
    0x2FB522C3, 0x30003610, 0x31020380, 0x34153691, 0x342A8015, 0x34644A63, 0x36107B91, 0x383696B2, 0x393C19C2, 0x3A6F8CBB,
    0x3AC0DEC9, 0x3B896FDA, 0x3FDE13AD, 0x423C5227, 0x4262440D, 0x43F667CA, 0x457F43CF, 0x4784ABCC, 0x4793CDF9, 0x489F44B1,
    0x49429F30, 0x4943AE90, 0x49ECA332, 0x52F05780, 0x585FD426, 0x5E9E4222, 0x5FC639BD, 0x65EDD99E, 0x6854FF8F, 0x685AFB0E,
    0x6A1455AF, 0x6C791188, 0x6E262F78, 0x6FD122ED, 0x70022C70, 0x70F5CCD4, 0x72835779, 0x76B82B8C, 0x78155BE7, 0x78274CA5,
    0x79C4BA46,
};

static std::vector<s16> s_effect; /* the effect models, by type */

static int Random(int max)
{
    return CRandom::irandom(max);
}

void CSwitchPanel::CreateAll(CModel *stage)
{
    int seed = s_seed[CRandom::irandom() % 71];
    CRandom::setSeed(seed);
    std::vector<int> types(21);
    types.clear();
    types.insert(types.end(), 5, TYPE_POINT);
    types.insert(types.end(), 4, TYPE_MISS);
    types.insert(types.end(), 12, TYPE_NONE);
    for (int i = 0; i < 13; i++) {
        std::random_shuffle(types.begin(), types.end(), Random);
    }
    for (int i = 0; i < 5; i++) {
        char **name = s_row[i];
        while (*name) {
            new CSwitchPanel(types.back(), i, stage, *name++);
            types.pop_back();
        }
    }
#line 92
    assert(types.empty());

    s_effect.clear();
    for (int i = 0; i < NUMBER_OF_TYPE; i++) {
        CModel *model = new CModel(s_effectData[i]); /* never deleted: the destructor kills the Hu3D models */
        model->setAttr(HU3D_ATTR_DISPOFF);
        s_effect.push_back(model->id());
    }
}

/* the positions of the closed panels, those that score first; returns how many of them score */
int CSwitchPanel::GetClosedPos(std::vector<Vec> &out)
{
    std::vector<CGameObj *> objs;
    CGameObjMan::GetObjs(1, objs);
    int num = objs.size();
    out.clear();
    int ret = 0;
    for (int i = 0; i < num; i++) {
        CSwitchPanel *panel = (CSwitchPanel *)objs[i];
        if (!panel->isOpen()) {
            if (panel->m_type == TYPE_POINT) {
                out.insert(out.begin(), panel->m_pos);
                ret++;
            } else {
                out.push_back(panel->m_pos);
            }
        }
    }
    return ret;
}

CSwitchPanel::CSwitchPanel(int type, int row, CModel *stage, char *name)
    : CGameObj(1), m_stage(stage), m_name(name), m_type(type), m_closedModel(0x710004U), m_openModel(s_panelData[type]),
      m_seNo(-1), m_timer(0)
{
#line 135
    assert((type >= 0) && (type < NUMBER_OF_TYPE));
    m_closedModel.setLayer(2);
    m_openModel.setLayer(2);
    m_closedModel.setShadowMap();
    m_openModel.setShadowMap();
    open();
    listen(row + 5);
    for (int i = 0; i < 4; i++) {
        listen(i + 1);
    }
}

CSwitchPanel::~CSwitchPanel()
{
    while (!s_effect.empty()) {
        Hu3DModelKill(s_effect.back());
        s_effect.pop_back();
    }
}

void CSwitchPanel::open()
{
    m_closedModel.setAttr(HU3D_ATTR_DISPOFF);
    m_openModel.resetAttr(HU3D_ATTR_DISPOFF);
    m_openF = 1;
}

void CSwitchPanel::close()
{
    m_closedModel.resetAttr(HU3D_ATTR_DISPOFF);
    m_openModel.setAttr(HU3D_ATTR_DISPOFF);
    m_openF = 0;
}

void CSwitchPanel::on_update()
{
    m_stage->getObjPos(m_name, &m_pos);
    float rotY = m_stage->getRotY();
    m_closedModel.setPos(&m_pos);
    m_closedModel.setRotY(rotY);
    m_openModel.setPos(&m_pos);
    m_openModel.setRotY(rotY);
    if (m_seNo != -1) {
        if (countDown()) {
            HuAudFXStop(m_seNo);
            m_seNo = -1;
        }
    }
}

void CSwitchPanel::on_event(const CEvent *event)
{
    switch (event->type) {
        case EVENT_CLOSE:
            close();
            break;
        case EVENT_PUSH:
            if (event->data) {
                push(event->ch, (Vec *)event->data);
            }
            break;
    }
}

/* pos: the feet of the player who listens to channel ch */
void CSwitchPanel::push(int ch, Vec *pos)
{
    if (isOpen()) {
        return;
    }
    float dist = sqrt(Square(pos->x - m_pos.x) + Square(pos->z - m_pos.z));
    if (dist > 75.0) {
        return;
    }
    open();
    if (m_type == TYPE_NONE) {
        startEffect(&m_pos);
        return;
    }
    int event[] = { 2, 3 };
    SendEvent(ch, event[m_type], 0.0f);
    switch (m_type) {
        case TYPE_POINT:
            startEffect(&m_pos);
            m_timer = 0;
            PlaySound3D(1, 0x81B, &m_pos);
            break;
        case TYPE_MISS: {
            Vec effectPos = { 0, 0, 0 };
            effectPos.x = pos->x;
            effectPos.y = m_pos.y;
            effectPos.z = pos->z;
            startEffect(&effectPos);
            CMapMan::getInstance()->startMiss();
            m_seNo = PlaySound3D(1, 0x81A, &effectPos);
            break;
        }
    }
}

void CSwitchPanel::startEffect(Vec *pos)
{
    int type = m_type;
    s16 &model = s_effect.__elem(type);
    s16 id = (int)model;
    Hu3DMotionSet(id, -1);
    Hu3DModelAttrSet((int)id, HU3D_MOTATTR_PAUSE);
    Hu3DModelPosSetV((int)id, (HuVecF *)pos);
    s16 link = Hu3DModelLinkDieCreate((int)id);
    Hu3DModelLayerSet((int)link, 4);
    Hu3DModelAttrReset((int)link, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset((int)link, HU3D_MOTATTR_PAUSE | HU3D_MOTATTR_LOOP);
    Hu3DMotionTimeSet((int)link, 0.0f);
    Hu3DModelPosSetV((int)link, (HuVecF *)pos);
    int time = Hu3DMotionMaxTimeGet((int)link);
    m_timer = time;
}

} // namespace m654
