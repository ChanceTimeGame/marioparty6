/* lerp.h -- CLerp<T>: a value that moves to its goal in a number of frames. */
#ifndef M655DLL_LERP_H
#define M655DLL_LERP_H

/* size 0x14 for float */
template <class T>
class CLerp {
public:
    CLerp(T to = 0, int n = 0) { set(to, n); }
    T update();
    void set(T to, int n); /* from the present value */
    void set(T from, T to, int n);
    T get() const { return m_value; }
    bool isRunning() const { return m_count <= m_n; }

private:
    int m_n;     /* 0x00 frames */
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
        double count = ++m_count;
        double t = count / (m_n + 1);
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
