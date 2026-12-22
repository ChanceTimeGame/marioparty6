/* lerp.h -- CLerp<T>: a value that moves in a straight line to its goal over a number of frames. Size 0x14.
 * Its update is a free function template here. The compiler emits a file's free templates in the reverse order of their
 * definitions, so where this header comes among a file's includes counts. */
#ifndef M653DLL_LERP_H
#define M653DLL_LERP_H

template <class T>
class CLerp {
public:
    CLerp(T to, int time = 0) { set(to, time); }
    void set(T to, int time);
    void set(T from, T to, int time);
    bool isDone() const { return m_count > m_time; }
    T get() const { return m_value; }

    int m_time;  /* 0x00 */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

/* one frame; returns the new value */
template <class T>
T UpdateLerp(CLerp<T> &lerp)
{
    T value = lerp.m_value;
    if (lerp.m_count <= lerp.m_time) {
        double count = ++lerp.m_count;
        double t = count / (lerp.m_time + 1);
        value = lerp.m_from * (1.0 - t) + lerp.m_to * t;
        lerp.m_value = value;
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
