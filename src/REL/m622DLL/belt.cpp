#include "REL/m622DLL/minigame.h"
#include "REL/m622DLL/belt.h"
#include "REL/m622DLL/random.h"
#include "REL/m622DLL/sound3d.h"
#include "REL/m622DLL/stage.h"

namespace m622 {

TLinkList<CChest> CChest::list;
TLinkList<CChestBase> CChestBase::list;
TLinkList<CCoin> CCoin::list;
TLinkList<CCoinBag> CCoinBag::list;
TLinkList<CPunch> CPunch::list;
TLinkList<CBomb> CBomb::list;
static float s_speed;
static HU3D_MOTIONID s_bombMotion;
static HU3D_MOTIONID s_bombOpenMotion;
static int s_killNo;

template <class T>
static inline void Swap(T &a, T &b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

CBelt::CBelt()
    : m_chestModel(0x510004U), m_baseModel(0x510005U), m_gateModel(0x510006U), m_coinModel(0x510009U),
      m_punchModel(0x510007U), m_punchClosedModel(0x510008U), m_bagModel(0x51000AU), m_bombModel(0x51000BU),
      m_bombClosedModel(0x51000CU), m_blastModel(0x51000FU), m_sparkModel(0x510010U), m_beltModel(0x510001U),
      m_createNo(0), m_createF(false), m_unk30(0), m_wait(45), m_stopNum(0), m_move(0.0f), m_row(0), m_unk368(0),
      m_moveF(false)
{
    m_chestModel.setAttr(HU3D_ATTR_DISPOFF);
    m_baseModel.setAttr(HU3D_ATTR_DISPOFF);
    m_gateModel.setAttr(HU3D_ATTR_DISPOFF);
    m_coinModel.setAttr(HU3D_ATTR_DISPOFF);
    m_bagModel.setAttr(HU3D_ATTR_DISPOFF);
    m_punchModel.setAttr(HU3D_ATTR_DISPOFF);
    m_punchClosedModel.setAttr(HU3D_ATTR_DISPOFF);
    m_bombModel.setAttr(HU3D_ATTR_DISPOFF);
    m_bombClosedModel.setAttr(HU3D_ATTR_DISPOFF);
    m_blastModel.setAttr(HU3D_ATTR_DISPOFF);
    m_sparkModel.setAttr(HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(m_beltModel.id(), HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(m_beltModel.id(), m_beltX = 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(m_beltModel.id(), 2);
    HU3D_MODELID bombId = m_bombModel.id();
    s_bombMotion = Hu3DJointMotion(bombId, HuDataSelHeapReadNum(0x51000D, HU_MEMNUM_OVL, HEAP_MODEL));
    s_bombOpenMotion = Hu3DJointMotion(bombId, HuDataSelHeapReadNum(0x51000E, HU_MEMNUM_OVL, HEAP_MODEL));
    /* 0 coin, 1 coin bag, 2 punch, 3 bomb, 4 nothing; the first 24 rows are used */
    int table[50] = {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 4, 4, 4, 4,
        4, 4, 4, 4, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4, 0, 1, 2, 3, 4,
    };
    int first = CRandom::irandom() & 3;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 50; j++) {
            m_item[i][j] = table[j];
        }
        for (int j = 0; j < 24; j++) {
            int k = ((CRandom::irandom() & 0xFFFF) * 24) >> 16;
            int a = m_item[i][j];
            int b = m_item[i][k];
            m_item[i][j] = b;
            m_item[i][k] = a;
        }
        for (int j = 24; j < 50; j++) {
            int k = ((CRandom::irandom() & 0xFFFF) * 24) >> 16;
            int a = m_item[i][j];
            int b = m_item[i][k + 24];
            m_item[i][j] = b;
            m_item[i][k + 24] = a;
        }
        for (int j = 0; j < 24; j++) {
            if (m_item[i][j] == first) {
                int a = m_item[i][0];
                m_item[i][0] = first;
                m_item[i][j] = a;
                break;
            }
        }
    }
}

CBelt::~CBelt()
{
    CChest::Close();
    CChestBase::Close();
    CCoin::Close();
    CCoinBag::Close();
    CPunch::Close();
    CBomb::Close();
}

void CBelt::createChest()
{
    if (m_createNo < 4) {
        int no = m_createNo;
        Vec pos = { -730.0f, 60.0f, 0.0f };
        pos.z = no * 290 - 590;
        CChest *chest = new CChest(m_chestModel, &pos, no);
        new CChestBase(m_baseModel, m_gateModel, &pos, no);
        int item = m_item[no][m_row];
        CCoin *coin = 0;
        CCoinBag *bag = 0;
        CPunch *punch = 0;
        CBomb *bomb = 0;
        switch (item) {
            case 0:
                coin = new CCoin(m_coinModel, &pos, no);
                break;
            case 1:
                bag = new CCoinBag(m_bagModel, &pos, no);
                break;
            case 2:
                punch = new CPunch(m_punchModel, m_punchClosedModel, &pos, no);
                break;
            case 3:
                bomb = new CBomb(m_bombModel, m_bombClosedModel, m_blastModel, m_sparkModel, &pos, no);
                break;
        }
        chest->setItem(coin, bag, punch, bomb);
        m_createNo++;
        if (m_createNo == 4) {
            m_row++;
        }
    }
}

void CBelt::updateBelt()
{
    if (!m_createF) {
        m_createF = true;
        m_createNo = 0;
    }
    if (m_row < 24) {
        createChest();
    }
    if (--m_wait > 0) {
        s_speed = 0.0f;
        return;
    }
    s_speed = 8.5f;
    m_wait = 0;
    m_move += s_speed;
    if (m_move >= 235.0f) {
        s_speed = 235.0f - (m_move - s_speed);
        m_move = 0.0f;
        switch (m_stopNum) {
            case 0:
                m_wait = 180;
                break;
            default:
                m_wait = 45;
                break;
        }
        m_stopNum++;
        m_createF = false;
    }
    if ((m_beltX += s_speed) > 200.0f) {
        m_beltX -= 200.0f;
    }
    Hu3DModelPosSet(m_beltModel.id(), m_beltX, 0.0f, 0.0f);
}

void CBelt::on_update()
{
    s_killNo = (s_killNo + 1) & 3;
    updateBelt();
    if (s_speed > 0.0f) {
        CStage::getInstance()->startMotion();
        if (!m_moveF) {
            HuAudFXPlay(0x6F3);
        }
        m_moveF = true;
    } else {
        CStage::getInstance()->stopMotion();
        m_moveF = false;
    }
    CChest::UpdateAll();
    CChestBase::UpdateAll();
    CCoin::UpdateAll();
    CCoinBag::UpdateAll();
    CPunch::UpdateAll();
    CBomb::UpdateAll();
}

void CBelt::on_new_mode(int mode)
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

/* hides a model outside the gates; an unopened one is hidden in front of the players too */
void UpdateModelDisp(HU3D_MODELID id, const Vec *pos, bool open)
{
    float x = pos->x;
    if (x > 0.0f && !open) {
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    } else if ((x > -598.365f && x < -371.511f) || x > 160.0f) {
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        if (x > 0.0f) {
            Hu3DModelLayerSet(id, 2);
        } else {
            Hu3DModelLayerSet(id, 0);
        }
    } else {
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    }
}

CChest::CChest(CModel &model, Vec *pos, int playerNo) : m_open(false), m_playerNo(playerNo), m_pos(*pos), m_model(model)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 2);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(id, 0x4000);
    m_model.setPos(&m_pos);
    setProc(&CChest::procMove);
}

void CChest::Close()
{
    while (!list.isEmpty()) {
        CChest *chest = list.last();
        delete chest;
    }
}

void CChest::UpdateAll()
{
    TLinkList<CChest>::exec(&list, Update);
}

void CChest::procMove()
{
    m_pos.x += s_speed;
    m_model.setPos(&m_pos);
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

CChest *CChest::Find(int playerNo)
{
    CChest *chest = list.begin();
    CLinkNode *end = list.end();
    while (chest != end) {
        if (chest->m_pos.x > 60.0f && chest->m_pos.x < 230.0f && chest->m_playerNo == playerNo && !chest->m_open) {
            return chest;
        }
        chest = chest->next();
    }
    return 0;
}

int CChest::GetItemType(int playerNo)
{
    CChest *chest = list.begin();
    CLinkNode *end = list.end();
    while (chest != end) {
        if (chest->m_pos.x > 160.0f && chest->m_pos.x < 211.0f && chest->m_playerNo == playerNo) {
            if (chest->m_coin) {
                return 0;
            }
            if (chest->m_bag) {
                return 1;
            }
            if (chest->m_punch) {
                return 2;
            }
            if (chest->m_bomb) {
                return 3;
            }
            return 4;
        }
        chest = chest->next();
    }
    return -1;
}

bool CChest::isMoving()
{
    return s_speed > 0.0f;
}

bool CChest::open(HU3D_MODELID playerModel, s16 charNo)
{
    if (m_pos.x > 190.0f && m_pos.x < 230.0f) {
        m_open = true;
        m_playerModel = playerModel;
        m_charNo = charNo;
        m_frame = 0;
        char *hook = CharModelItemHookGet(m_charNo, 1, 0);
        Hu3DModelHookSet(m_playerModel, hook, m_model.id());
        Vec pos = { 0.0f, -10.0f, 0.0f };
        m_model.setPos(&pos);
        setProc(&CChest::procOpen);
        PlaySound3D(1, 0x6F4, &m_pos);
        return true;
    }
    return false;
}

int CChest::startItem()
{
    if (m_coin) {
        m_coin->start();
        return 0;
    }
    if (m_bag) {
        m_bag->start();
        return 1;
    }
    if (m_punch) {
        PlaySound3D(1, 0x6F7, &m_pos);
        m_punch->start();
        return 2;
    }
    if (m_bomb) {
        PlaySound3D(1, 0x3A1, &m_pos);
        m_bomb->start();
        return 3;
    }
    return 4;
}

void CChest::procOpen()
{
    m_frame++;
    float alpha = 1.0f;
    if (m_frame > 20) {
        alpha = 1.0f - (m_frame - 20) / 10.0f;
    }
    if (alpha < 0.0f) {
        char *hook = CharModelItemHookGet(m_charNo, 1, 0);
        Hu3DModelHookObjReset(m_playerModel, hook);
        alpha = 0.0f;
        setProc(&CChest::procDelete);
    }
    Hu3DModelTPLvlSet(m_model.id(), alpha);
}

void CChest::procDelete()
{
    delete this;
}

void CChest::Update(CChest *chest)
{
    (chest->*chest->m_proc)();
}

void CChest::setItem(CCoin *coin, CCoinBag *bag, CPunch *punch, CBomb *bomb)
{
    m_coin = coin;
    m_bag = bag;
    m_punch = punch;
    m_bomb = bomb;
}

CChestBase::CChestBase(CModel &model, CModel &gateModel, Vec *pos, int playerNo)
    : m_playerNo(playerNo), m_pos(*pos), m_model(model), m_gateModel(gateModel)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelLayerSet(id, 2);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(id, 0x4000);
    m_model.setPos(&m_pos);
    id = m_gateModel.id();
    Hu3DModelLayerSet(id, 1);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    m_gateModel.setPos(&m_pos);
}

void CChestBase::Close()
{
    while (!list.isEmpty()) {
        CChestBase *base = list.last();
        delete base;
    }
}

void CChestBase::UpdateAll()
{
    TLinkList<CChestBase>::exec(&list, Update);
}

void CChestBase::update()
{
    m_pos.x += s_speed;
    m_model.setPos(&m_pos);
    HU3D_MODELID id = m_gateModel.id();
    if (m_pos.x > -648.0f && m_pos.x < -321.0f) {
        Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
        m_gateModel.setPos(&m_pos);
    } else {
        Hu3DModelAttrSet(id, HU3D_ATTR_DISPOFF);
    }
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

void CChestBase::Update(CChestBase *base)
{
    base->update();
}

CCoin::CCoin(CModel &model, Vec *pos, int playerNo)
    : m_open(false), m_playerNo(playerNo), m_pos(*pos), m_scale(0.4f), m_height(0.0f), m_model(model)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelScaleSet(id, m_scale, m_scale, m_scale);
    UpdateModelDisp(id, &m_pos, false);
    Hu3DModelAttrSet(id, 0x4000);
    setProc(&CCoin::procMove);
}

void CCoin::Close()
{
    while (!list.isEmpty()) {
        CCoin *coin = list.last();
        delete coin;
    }
}

void CCoin::UpdateAll()
{
    TLinkList<CCoin>::exec(&list, Update);
}

void CCoin::procMove()
{
    m_pos.x += s_speed;
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    pos.y += 30.0f + m_height;
    m_model.setPos(&pos);
    UpdateModelDisp(m_model.id(), &m_pos, m_open);
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

void CCoin::start()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    m_open = true;
    setProc(&CCoin::procOpen);
}

void CCoin::procOpen()
{
    if ((m_scale += 0.1f) > 1.0f) {
        m_scale = 1.0f;
    }
    if ((m_height += 2.5f) > 25.0f) {
        m_height = 25.0f;
    }
    Hu3DModelScaleSet(m_model.id(), m_scale, m_scale, m_scale);
    procMove();
}

void CCoin::Update(CCoin *coin)
{
    (coin->*coin->m_proc)();
}

CCoinBag::CCoinBag(CModel &model, Vec *pos, int playerNo)
    : m_open(false), m_playerNo(playerNo), m_pos(*pos), m_scale(0.4f), m_model(model)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelScaleSet(id, m_scale, m_scale, m_scale);
    UpdateModelDisp(id, &m_pos, false);
    Hu3DModelAttrSet(id, 0x4000);
    setProc(&CCoinBag::procMove);
}

void CCoinBag::Close()
{
    while (!list.isEmpty()) {
        CCoinBag *bag = list.last();
        delete bag;
    }
}

void CCoinBag::UpdateAll()
{
    TLinkList<CCoinBag>::exec(&list, Update);
}

void CCoinBag::procMove()
{
    m_pos.x += s_speed;
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    pos.y += 4.3f;
    m_model.setPos(&pos);
    UpdateModelDisp(m_model.id(), &m_pos, m_open);
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

void CCoinBag::start()
{
    m_open = true;
    setProc(&CCoinBag::procOpen);
}

void CCoinBag::procOpen()
{
    if ((m_scale += 0.1f) > 1.0f) {
        m_scale = 1.0f;
    }
    Hu3DModelScaleSet(m_model.id(), m_scale, m_scale, m_scale);
    procMove();
}

void CCoinBag::Update(CCoinBag *bag)
{
    (bag->*bag->m_proc)();
}

CBomb::CBomb(CModel &model, CModel &closedModel, CModel &blastModel, CModel &sparkModel, Vec *pos, int playerNo)
    : m_open(false), m_playerNo(playerNo), m_pos(*pos), m_scale(0.4f), m_model(model), m_closedModel(closedModel),
      m_blastModel(blastModel), m_sparkModel(sparkModel)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelScaleSet(id, m_scale, m_scale, m_scale);
    Hu3DModelAttrSet(id, 0x4000);
    id = m_closedModel.id();
    Hu3DModelScaleSet(id, m_scale, m_scale, m_scale);
    m_model.setAttr(HU3D_ATTR_DISPOFF);
    m_closedModel.setAttr(HU3D_ATTR_DISPOFF);
    m_blastModel.setAttr(HU3D_ATTR_DISPOFF);
    m_sparkModel.setAttr(HU3D_ATTR_DISPOFF);
    setProc(&CBomb::procMove);
}

void CBomb::Close()
{
    while (!list.isEmpty()) {
        CBomb *bomb = list.last();
        delete bomb;
    }
}

void CBomb::UpdateAll()
{
    TLinkList<CBomb>::exec(&list, Update);
}

void CBomb::procMove()
{
    m_pos.x += s_speed;
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    pos.y += 4.3f;
    m_model.setPos(&pos);
    m_closedModel.setPos(&pos);
    if (m_pos.x > 0.0f) {
        UpdateModelDisp(m_model.id(), &m_pos, m_open);
        m_closedModel.setAttr(HU3D_ATTR_DISPOFF);
    } else {
        UpdateModelDisp(m_closedModel.id(), &m_pos, false);
        m_model.setAttr(HU3D_ATTR_DISPOFF);
    }
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

void CBomb::start()
{
    m_state = 0;
    HU3D_MODELID id = m_model.id();
    Hu3DMotionSet(id, s_bombMotion);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
    m_open = true;
    setProc(&CBomb::procOpen);
}

void CBomb::procOpen()
{
    switch (m_state) {
        case 0:
            if ((m_scale += 0.1f) > 1.0f) {
                m_scale = 1.0f;
                m_timer = 0;
                Hu3DMotionSet(m_model.id(), s_bombOpenMotion);
                HU3D_MODELID id = m_sparkModel.id();
                Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(id, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
                Hu3DModelHookSet(m_model.id(), "itemhook_c", id);
                m_state = 1;
            }
            Hu3DModelScaleSet(m_model.id(), m_scale, m_scale, m_scale);
            procMove();
            break;
        case 1:
            if (s_speed > 0.0f) {
                Hu3DModelAttrSet(m_sparkModel.id(), HU3D_ATTR_DISPOFF);
                Hu3DModelAttrSet(m_model.id(), HU3D_ATTR_DISPOFF);
                HU3D_MODELID id = m_blastModel.id();
                Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
                Hu3DMotionTimeSet(id, 0.0f);
                Hu3DModelPosSet(id, m_pos.x, 4.3 + m_pos.y, m_pos.z);
                Hu3DModelLayerSet(id, 5);
                PlaySound3D(1, 0x6F6, &m_pos);
                m_state = 2;
            } else {
                procMove();
            }
            break;
        case 2:
            if (Hu3DMotionEndCheck(m_blastModel.id())) {
                delete this;
            }
            break;
    }
}

void CBomb::Update(CBomb *bomb)
{
    (bomb->*bomb->m_proc)();
}

CPunch::CPunch(CModel &model, CModel &closedModel, Vec *pos, int playerNo)
    : m_open(false), m_playerNo(playerNo), m_pos(*pos), m_model(model), m_closedModel(closedModel)
{
    insertBack(&list);
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DMotionTimeSet(id, 0.0f);
    id = m_closedModel.id();
    Hu3DModelAttrSet(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(id, 0x4000);
    Hu3DModelAttrSet(m_model.id(), HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(m_closedModel.id(), HU3D_ATTR_DISPOFF);
    setProc(&CPunch::procMove);
}

void CPunch::Close()
{
    while (!list.isEmpty()) {
        CPunch *punch = list.last();
        delete punch;
    }
}

void CPunch::UpdateAll()
{
    TLinkList<CPunch>::exec(&list, Update);
}

void CPunch::procMove()
{
    m_pos.x += s_speed;
    Vec pos;
    pos.x = m_pos.x;
    pos.y = m_pos.y;
    pos.z = m_pos.z;
    m_model.setPos(&pos);
    m_closedModel.setPos(&pos);
    if (m_pos.x > 0.0f) {
        UpdateModelDisp(m_model.id(), &m_pos, m_open);
        Hu3DModelAttrSet(m_closedModel.id(), HU3D_ATTR_DISPOFF);
    } else {
        UpdateModelDisp(m_closedModel.id(), &m_pos, false);
        Hu3DModelAttrSet(m_model.id(), HU3D_ATTR_DISPOFF);
    }
    if (m_pos.x > 550.0f && s_killNo == m_playerNo) {
        delete this;
    }
}

void CPunch::start()
{
    HU3D_MODELID id = m_model.id();
    Hu3DModelAttrReset(id, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(id, HU3D_MOTATTR_LOOP);
    m_open = true;
    setProc(&CPunch::procOpen);
}

void CPunch::procOpen()
{
    procMove();
}

void CPunch::Update(CPunch *punch)
{
    (punch->*punch->m_proc)();
}

} // namespace m622
