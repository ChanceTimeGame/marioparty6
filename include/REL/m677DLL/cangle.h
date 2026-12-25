/* cangle.h -- CAngle<T>: a scalar wrapped into [min, max). Size 0x10 for float. */
#ifndef M677DLL_CANGLE_H
#define M677DLL_CANGLE_H

#include "REL/m677DLL/game.h"

template <class T>
inline T Min(T a, T b)
{
    return a < b ? a : b;
}

template <class T>
inline T Max(T a, T b)
{
    return a > b ? a : b;
}

template <class T>
inline T Abs(T v)
{
    return v < 0 ? -v : v;
}

template <class T>
class CAngle {
public:
    /* this order decides the order the instances come out in */
    CAngle(T a, T b, T v);
    T diff(T a, T b); /* the shortest signed difference b - a */
    void set(T v);
    void add(T v);
    T diff(T v);         /* the shortest signed difference v - m_value */
    T approach(T v, double rate); /* moves m_value toward v by rate times the difference */
    bool isEqual(T v);
    T wrap(T v);
    T get();

    T m_min;   /* 0x0 */
    T m_max;   /* 0x4 */
    T m_range; /* 0x8 */
    T m_value; /* 0xC */
};

template <class T>
CAngle<T>::CAngle(T a, T b, T v)
{
    m_min = Min(a, b);
    m_max = Max(a, b);
    m_range = m_max - m_min;
    m_value = wrap(v);
}

template <class T>
void CAngle<T>::set(T v)
{
    m_value = wrap(v);
}

template <class T>
void CAngle<T>::add(T v)
{
    m_value = wrap(m_value + v);
}

template <class T>
T CAngle<T>::get()
{
    return m_value;
}

template <class T>
T CAngle<T>::diff(T v)
{
    return diff(m_value, v);
}

template <class T>
T CAngle<T>::approach(T v, double rate)
{
    return m_value = wrap((T)(m_value + rate * diff(v)));
}

template <class T>
bool CAngle<T>::isEqual(T v)
{
    return m_value == wrap(v);
}

template <class T>
T CAngle<T>::wrap(T v)
{
    if (v < m_min) {
        return m_max - (T)fmod(m_min - v, m_range);
    }
    if (v >= m_max) {
        return m_min + (T)fmod(v - m_max, m_range);
    }
    return v;
}

template <class T>
T CAngle<T>::diff(T a, T b)
{
    T d = wrap(b) - wrap(a);
    T ad = d < 0 ? -d : d;
    return ad < m_range / 2 ? d : (m_range - ad) * (d < 0 ? 1 : -1);
}

#endif
