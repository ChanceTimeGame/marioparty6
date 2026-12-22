/* lerp.h -- CLerp<T>: a value that moves in a straight line to its goal over a number of frames. Size 0x14 */
#ifndef M639DLL_LERP_H
#define M639DLL_LERP_H

template <class T>
class CLerp {
public:
    CLerp(T to, int time = 0) { set(to, time); }
    /* this order decides the order the instances come out in */
    void set(T to, int time);
    void set(T from, T to, int time);
    T update();
    bool isDone() const { return m_count > m_time; }
    T get() const { return m_value; }
    operator T() const { return m_value; }

    int m_time;  /* 0x00 */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

template <class T>
T CLerp<T>::update()
{
    T value = m_value;
    if (m_count <= m_time) {
        double count = ++m_count;
        double t = count / (m_time + 1);
        value = m_from * (1.0 - t) + m_to * t;
        m_value = value;
    }
    return value;
}

template <class T>
void CLerp<T>::set(T to, int time)
{
    set(m_value, to, time);
}

template <class T>
void CLerp<T>::set(T from, T to, int time)
{
    m_time = time;
    m_count = 0;
    if (time == 0) {
        m_value = to;
        m_from = to;
        m_to = to;
    } else {
        m_value = from;
        m_from = from;
        m_to = to;
    }
}

#endif
