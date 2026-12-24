/* p_info.cpp -- CPlayerInfo: a player's setup and pad. The assert sits on line 75. */
#include "REL/m610DLL/p_info.h"
#include "REL/m610DLL/assert.h"
#include <vector>

























static bool rumbleOnF = true;

CPlayerInfo::CPlayerInfo(int playerNo) : m_playerNo(playerNo) {}

int CPlayerInfo::getPadNo()
{
    return isCom() ? -1 : GwPlayerConf[m_playerNo].padNo;
}

int CPlayerInfo::getCharNo()
{
    return GwPlayerConf[m_playerNo].charNo;
}

int CPlayerInfo::getGrpNo()
{
    return GwPlayerConf[m_playerNo].grpNo;
}

bool CPlayerInfo::isCom()
{
    return GwPlayerConf[m_playerNo].type != 0;
}

int CPlayerInfo::getComDif()
{
    return GwPlayerConf[m_playerNo].comDif;
}

void CPlayerInfo::rumble(int type, int duration)
{
    if (rumbleOnF) {
        int playerNo = m_playerNo;
        if (playerNo >= 0) {
            switch (type) {
                case RUMBLE_LIGHT:
                    omVibrate(playerNo, duration, 4, 4);
                    break;
                case RUMBLE_MIDDLE:
                    omVibrate(playerNo, duration, 7, 3);
                    break;
                case RUMBLE_HEAVY:
                    omVibrate(playerNo, duration, 20, 0);
                    break;
                default:
                    assert(!"rumble type error");
                    break;
            }
        }
    }
}

bool CPlayerInfo::CheckNoRumble()
{
    static const u32 padBit[4] = { PAD_CHAN0_BIT, PAD_CHAN1_BIT, PAD_CHAN2_BIT, PAD_CHAN3_BIT };

    if (!GWVibrateGet()) {
        return false;
    }
    std::vector<s16> pad(4);
    pad.clear();
    for (int i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            pad.push_back(GwPlayerConf[i].padNo);
        }
    }
    int num = pad.size();
    if (num <= 0) {
        return true;
    }
    int noRumbleNum = 0;
    for (int i = 0; i < num; i++) {
        s16 padNo;
        const s16 &ref = pad.__ref(i);
        padNo = ref;
        if (HuPadStatGet(padNo) != 0 || (HuPadRumbleGet() & padBit[padNo])) {
            noRumbleNum++;
        }
    }
    return noRumbleNum == num;
}

int CPlayerInfo::getBtn()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadBtn[padNo];
}

int CPlayerInfo::getBtnDown()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadBtnDown[padNo];
}

int CPlayerInfo::getBtnRep()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadBtnRep[padNo];
}

float CPlayerInfo::getStkX()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadStkXf[padNo];
}

float CPlayerInfo::getStkY()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadStkYf[padNo];
}

float CPlayerInfo::getSubStkX()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadSubStkXf[padNo];
}

float CPlayerInfo::getSubStkY()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadSubStkYf[padNo];
}

float CPlayerInfo::getTrigL()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadTrigLf[padNo];
}

float CPlayerInfo::getTrigR()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0.0f : HuPadTrigRf[padNo];
}

int CPlayerInfo::getDStk()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadDStk[padNo];
}

int CPlayerInfo::getDStkDown()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadDStkDown[padNo];
}

int CPlayerInfo::getDStkRep()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadDStkRep[padNo];
}

int CPlayerInfo::getStkDir()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadStkDirGet(padNo);
}

int CPlayerInfo::getSubStkDir()
{
    int padNo = getPadNo();
    return padNo < 0 ? 0 : HuPadSubStkDirGet(padNo);
}

float CPlayerInfo::getHeight()
{
    return CharModelHeightGet(getCharNo());
}

void CPlayerInfo::SetRumble(bool rumbleF)
{
    rumbleOnF = rumbleF;
}
