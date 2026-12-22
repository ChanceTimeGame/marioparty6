/* chara_motion.cpp -- CCharaMotion: a character's motions, created when they are first used. */
#include "REL/m652DLL/chara_motion.h"
#include <algorithm>
#include <functional>

static const char rcsid[] = "$Id: chara_motion.cpp,v 1.19 2004/09/09 12:24:38 saf Exp $";

/* the motions by their number in the character's motion file */
static const char *motionName[] = {
    "c000m1_300", "c000m1_301", "c000m1_302", "c000m1_303", "c000m1_304", "c000m1_305", "c000m1_306", "c000m1_307",
    "c000m1_308", "c000m1_309", "c000m1_310", "c000m1_311", "c000m1_312", "c000m1_313", "c000m1_314", "c000m1_315",
    "c000m1_316", "c000m1_317", "c000m1_318", "c000m1_319", "c000m1_320", "c000m1_321", "c000m1_322", "c000m1_323",
    "c000m1_324", "c000m1_325", "c000m1_326", "c000m1_327", "c000m1_328", "c000m1_332", "c000m1_333", "c000m1_336",
    "c000m1_398", "c000m1_339", "c000m1_340", "c000m1_341", "c000m1_343", "c000m1_346", "c000m1_347", "c000m1_349",
    "c000m1_350", "c000m1_351", "c000m1_352", "c000m1_354", "c000m1_355", "c000m1_356", "c000m1_357", "c000m1_358",
    "c000m1_359", "c000m1_360", "c000m1_361", "c000m1_362", "c000m1_364", "c000m1_365", "c000m1_367", "c000m1_368",
    "c000m1_369", "c000m1_370", "c000m1_371", "c000m1_372", "c000m1_374", "c000m1_376", "c000m1_377", "c000m1_380",
    "c000m1_381", "c000m1_382", "c000m1_383", "c000m1_385", "c000m1_386", "c000m1_396", "c000m1_399", "c000m1_402",
    "c000m1_403", "c000m1_404", "c000m1_405", "c000m1_406", "c000m1_409", "c000m1_410", "c000m1_411", "c000m1_412",
    "c000m1_413", "c000m1_419", "c000m1_420", "c000m1_421", "c000m1_422", "c000m1_423", "c000m1_424", "c000m1_425",
    "c000m1_427", "c000m1_433", "c000m1_434", "c000m1_435", "c000m1_436", "c000m1_437", "c000m1_438", "c000m1_439",
    "c000m1_440", "c000m1_441", "c000m1_442", "c000m1_443", "c000m1_444", "c000m1_446", "c000m1_453", "c000m1_454",
    "c000m1_455", "c000m1_456", "c000m1_457", "c000m1_458", "c000m1_464", "c000m1_468", "c000m1_476", "c000m1_477",
    "c000m1_478", "c000m1_480", "c000m1_481", "c000m1_483", "c000m1_484", "c000m1_485", "c000m1_487", "c000m1_488",
    "c000m1_489", "c000m1_490", "c000m1_491", "c000m1_493", "c000m1_494", "c000m1_505", "c000m1_506", "c000m1_507",
    "c000m1_508", "c000m1_509", "c000m1_510", "c000m1_526", "c000m1_600", "c000m1_601", "c000m1_602", "c000m1_603",
    "c000m1_604", "c000m1_605", "c000m1_606", "c000m1_607", "c000m1_608", "c000m1_609", "c000m1_610", "c000m1_611",
    "c000m1_612", "c000m1_613", "c000m1_614", "c000m1_615", "c000m1_616", "c000m1_617", "c000m1_618", "c000m1_619",
    "c000m1_620", "c000m1_621", "c000m1_622", "c000m1_623", "c000m1_624", "c000m1_625", "c000m1_626", "c000m1_627",
    "c000m1_628", "c000m1_629", "c000m1_630", "c000m1_631", "c000m1_632", "c000m1_633", "c000m1_634", "c000m1_635",
    "c000m1_636", "c000m1_637", "c000m1_638", "c000m1_639", "c000m1_640", "c000m1_641", "c000m1_642", "c000m1_643",
    "c000m1_644", "c000m1_645", "c000m1_646", "c000m1_647", "c000m1_648", "c000m1_649", "c000m1_650", "c000m1_651",
    "c000m1_652", "c000m1_653", "c000m1_654", "c000m1_655", "c000m1_656", "c000m1_657", "c000m1_658", "c000m1_659",
    "c000m1_660", "c000m1_661", "c000m1_662", "c000m1_663", "c000m1_664", "c000m1_665", "c000m1_666", "c000m1_667",
    "c000m1_668", "c000m1_669", "c000m1_670", "c000m1_671", "c000m1_672", "c000m1_673", "c000m1_674", "c000m1_675",
    "c000m1_676", "c000m1_677", "c000m1_678", "c000m1_679", "c000m1_680", "c000m1_681", "c000m1_682", "c000m1_eye",
};

/* calls f with the second member of every pair */
template <class Iterator, class Function>
void ForEachSecond(Iterator first, Iterator last, Function f)
{
    for (; first != last; ++first) {
        f(first->second);
    }
}

CCharaMotion::CCharaMotion(int charNo) : m_charNo(charNo), m_dataNum(-1)
{
    CharMotionDataClose(m_charNo);
}

CCharaMotion::~CCharaMotion()
{
    ForEachSecond(m_motion.begin(), m_motion.end(), std::bind1st(std::ptr_fun(CharMotionKill), m_charNo));
    CharMotionDataClose(m_charNo);
}

void CCharaMotion::add(unsigned int dataNum)
{
    const HU3D_MOTIONID motId = CharMotionCreate(m_charNo, dataNum);
    m_motion.push_back(std::make_pair(dataNum, motId));
    CharMotionDataClose(m_charNo);
}

void CCharaMotion::add(const unsigned int *dataNum, int num)
{
    const unsigned int *end = dataNum + num;
    for (const unsigned int *p = dataNum; p != end; ++p) {
        add(*p);
    }
}

void CCharaMotion::set(unsigned int dataNum)
{
    if (dataNum != m_dataNum || CharMotionEndCheck(m_charNo)) {
        CharMotionSet(m_charNo, getMotion(dataNum));
        m_dataNum = dataNum;
    }
}

void CCharaMotion::setAttr(unsigned int dataNum, u16 attr)
{
    Hu3DMotionAttrSet(getMotion(dataNum), attr);
}

void CCharaMotion::setTime(float time)
{
    CharMotionTimeSet(m_charNo, time);
}

float CCharaMotion::getTime()
{
    if (CharMotionShiftIDGet(m_charNo) >= 0) {
        return CharMotionShiftTimeGet(m_charNo) - 1.0f;
    }
    return CharMotionTimeGet(m_charNo);
}

float CCharaMotion::getMaxTime()
{
    return CharMotionMaxTimeGet(m_charNo);
}

bool CCharaMotion::isEnd()
{
    return CharMotionEndCheck(m_charNo);
}

bool CCharaMotion::isShiftEnd()
{
    return CharMotionShiftIDGet(m_charNo) < 0;
}

void CCharaMotion::shift(unsigned int dataNum, float frame, float start, u32 attr)
{
    if (dataNum != m_dataNum || CharMotionEndCheck(m_charNo)) {
        CharModelAttrSet(m_charNo, HU3D_MOTATTR_PAUSE);
        CharMotionShiftSet(m_charNo, getMotion(dataNum), start, frame, attr);
        m_dataNum = dataNum;
    }
}

void CCharaMotion::setOverlay(HU3D_MODELID model, unsigned int dataNum)
{
    Hu3DMotionOverlaySet(model, getMotion(dataNum));
}

bool IsMotion(const CMotionEntry &motion, unsigned int dataNum)
{
    return motion.first == dataNum;
}

/* creates the motion when it is not there */
HU3D_MOTIONID CCharaMotion::getMotion(unsigned int dataNum)
{
    std::vector<CMotionEntry>::const_iterator it = m_motion.begin();
    std::vector<CMotionEntry>::const_iterator end = m_motion.end();

    it = std::find_if(it, end, std::bind2nd(std::ptr_fun(IsMotion), dataNum));
    if (it == end) {
        printf("****** Requested %s is not registered.\n", motionName[(u16)dataNum]);
        add(dataNum);
        return m_motion.back().second;
    }
    return it->second;
}
