#include "types.h"

/* A pointer to a member function: this offset, offset of the vtable entry (negative: not virtual), function or offset of the vtable */
typedef struct PTMF {
    long this_delta;
    long v_offset;
    union {
        void *f_addr;
        long ventry_offset;
    } f_data;
} PTMF;

const PTMF __ptmf_null = { 0, 0, { 0 } };

/* clang-format off */
asm long __ptmf_test(register PTMF *ptmf)
{
    nofralloc
    lwz r5, PTMF.this_delta(r3)
    lwz r6, PTMF.v_offset(r3)
    lwz r7, PTMF.f_data(r3)
    li r3, 1
    cmpwi cr0, r5, 0
    cmpwi cr6, r6, 0
    cmpwi cr7, r7, 0
    bnelr cr0
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

asm long __ptmf_cmpr(register PTMF *lhs, register PTMF *rhs)
{
    nofralloc
    lwz r5, PTMF.this_delta(r3)
    lwz r6, PTMF.this_delta(r4)
    lwz r7, PTMF.v_offset(r3)
    lwz r8, PTMF.v_offset(r4)
    lwz r9, PTMF.f_data(r3)
    lwz r10, PTMF.f_data(r4)
    li r3, 1
    cmpw cr0, r5, r6
    cmpw cr6, r7, r8
    cmpw cr7, r9, r10
    bnelr cr0
    bnelr cr6
    bnelr cr7
    li r3, 0
    blr
}

/* call through the pointer in r12, this in r3 */
asm void __ptmf_call(...)
{
    nofralloc
    lwz r0, PTMF.this_delta(r12)
    lwz r11, PTMF.v_offset(r12)
    lwz r12, PTMF.f_data(r12)
    cmpwi r11, 0
    add r3, r3, r0
    blt @1
    lwzx r12, r3, r12
    add r12, r12, r11
    lwz r0, 4(r12)
    lwz r12, 0(r12)
    add r3, r3, r0
@1
    mtctr r12
    bctr
}

/* the same with the result's address in r3 and this in r4 */
asm void __ptmf_call4(...)
{
    nofralloc
    lwz r0, PTMF.this_delta(r12)
    lwz r11, PTMF.v_offset(r12)
    lwz r12, PTMF.f_data(r12)
    cmpwi r11, 0
    add r4, r4, r0
    blt @1
    lwzx r12, r4, r12
    add r12, r12, r11
    lwz r0, 4(r12)
    lwz r12, 0(r12)
    add r4, r4, r0
@1
    mtctr r12
    bctr
}

asm void __ptmf_scall(...)
{
    nofralloc
    lwz r0, PTMF.this_delta(r12)
    lwz r11, PTMF.v_offset(r12)
    lwz r12, PTMF.f_data(r12)
    add r3, r3, r0
    cmpwi r11, 0
    blt @1
    lwzx r12, r3, r12
    lwzx r12, r12, r11
@1
    mtctr r12
    bctr
}

asm void __ptmf_scall4(...)
{
    nofralloc
    lwz r0, PTMF.this_delta(r12)
    lwz r11, PTMF.v_offset(r12)
    lwz r12, PTMF.f_data(r12)
    add r4, r4, r0
    cmpwi r11, 0
    blt @1
    lwzx r12, r4, r12
    lwzx r12, r12, r11
@1
    mtctr r12
    bctr
}
/* clang-format on */

PTMF *__ptmf_cast(long offset, const PTMF *ptmf, PTMF *result)
{
    result->this_delta = ptmf->this_delta + offset;
    result->v_offset = ptmf->v_offset;
    result->f_data = ptmf->f_data;
    return result;
}
