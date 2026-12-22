/* lerp.h -- CLerp<T>: a value that moves to its goal in a number of frames. m681 has UpdateLerp as a member function;
 * here it comes out after the instances of SecToFrame, as a function template declared before SecToFrame does. */
#ifndef M655DLL_LERP_H
#define M655DLL_LERP_H

/* size 0x14 for float */
template <class T>
class CLerp {
public:
    CLerp(T to, int n) { set(to, n); }
    void set(T to, int n); /* from the present value */
    void set(T from, T to, int n);
    T get() const { return m_value; }

    int m_n;     /* 0x00 frames */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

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

/* moves the value on by a frame */
template <class T>
T UpdateLerp(CLerp<T> &lerp)
{
    T value = lerp.m_value;

    if (lerp.m_count <= lerp.m_n) {
        double count = ++lerp.m_count;
        double t = count / (lerp.m_n + 1);
        value = lerp.m_from * (1.0 - t) + lerp.m_to * t;
        lerp.m_value = value;
    }
    return value;
}

#endif
