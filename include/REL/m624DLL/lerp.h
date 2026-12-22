/* lerp.h -- CLerp<T>: a value that moves from one number to another in n + 1 steps. Size 0x14 for float. */
#ifndef M624DLL_LERP_H
#define M624DLL_LERP_H

template <class T>
class CLerp {
public:
    CLerp(T to, int n = 0) { set(to, n); }
    T update();
    void set(T to, int n);
    void set(T from, T to, int n);
    bool isEnd() const { return m_count > m_n; }
    T get() const { return m_value; }
    operator T() const { return m_value; }

    int m_n;     /* 0x00 */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

template <class T>
T CLerp<T>::update()
{
    T value = m_value;
    if (m_count <= m_n) {
        double num = ++m_count;
        double t = num / (m_n + 1);
        value = m_from * (1.0 - t) + m_to * t;
        m_value = value;
    }
    return value;
}

template <class T>
void CLerp<T>::set(T to, int n)
{
    set(m_value, to, n);
}

template <class T>
void CLerp<T>::set(T from, T to, int n)
{
    m_n = n;
    m_count = 0;
    if (n == 0) {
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
