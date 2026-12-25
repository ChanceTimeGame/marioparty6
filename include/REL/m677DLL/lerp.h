/* lerp.h -- CLerp<T>: a value that moves to its goal in a number of frames. The functions are templates of their own: they
 * come out in the reverse order of this file, after the instances of SecToFrame where that is declared later. */
#ifndef M677DLL_LERP_H
#define M677DLL_LERP_H

template <class T>
class CLerp;

template <class T>
void SetLerp(CLerp<T> &lerp, T from, T to, int n)
{
    lerp.m_n = n;
    lerp.m_count = 0;
    if (n == 0) {
        lerp.m_value = to;
        lerp.m_from = to;
        lerp.m_to = to;
    } else {
        lerp.m_value = from;
        lerp.m_from = from;
        lerp.m_to = to;
    }
}

/* from the present value */
template <class T>
void SetLerp(CLerp<T> &lerp, T to, int n)
{
    SetLerp(lerp, lerp.m_value, to, n);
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

/* size 0x14 for float */
template <class T>
class CLerp {
public:
    CLerp(T to, int n) { SetLerp(*this, to, n); }
    T get() const { return m_value; }
    bool isEnd() const { return m_count > m_n; }

    int m_n;     /* 0x00 frames */
    int m_count; /* 0x04 */
    T m_value;   /* 0x08 */
    T m_from;    /* 0x0C */
    T m_to;      /* 0x10 */
};

#endif
