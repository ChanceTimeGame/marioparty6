/* count_down.h -- CCountDown: a timer in frames that runs once. Size 4. */
#ifndef M677DLL_COUNT_DOWN_H
#define M677DLL_COUNT_DOWN_H

namespace m677 {

class CCountDown {
public:
    CCountDown(int frame) : m_frame(frame) {}
    void set(int frame) { m_frame = frame; }
    bool update() /* true on the frame that it reaches 0 */
    {
        bool end = false;

        if (m_frame > 0 && --m_frame == 0) {
            end = true;
        }
        return end;
    }

private:
    int m_frame; /* 0x0 */
};

} // namespace m677

#endif
