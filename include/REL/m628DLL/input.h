/* input.h -- m628::CPadInput: a stick and its buttons, from a pad or from a computer player. */
#ifndef M628DLL_INPUT_H
#define M628DLL_INPUT_H

namespace m628 {

/* Size 0x14 */
struct CPadInput {
    float x;     /* 0x00 */
    float y;     /* 0x04 */
    float len;   /* 0x08 of the stick */
    int btnDown; /* 0x0C */
    int btn;     /* 0x10 */
};

} // namespace m628

#endif
