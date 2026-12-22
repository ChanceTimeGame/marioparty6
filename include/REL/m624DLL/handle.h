/* handle.h -- CHandleMan (handle.cpp): objects behind 32-bit handles, an index and a serial number. Size 0xC. */
#ifndef M624DLL_HANDLE_H
#define M624DLL_HANDLE_H

#include "REL/m624DLL/game.h"

class CHandleMan {
public:
    struct Node {
        Node *next; /* 0x0 */
        Node *prev; /* 0x4 */
        void *ptr;  /* 0x8 */
        union {
            struct {
                u32 index : 20;
                u32 serial : 12;
            } bits;
            u32 handle;
        }; /* 0xC */
    };

    CHandleMan(unsigned int num);
    ~CHandleMan();
    u32 insertHandle(void *ptr);
    void *removeHandle(u32 handle);
    void *getHandlePtr(u32 handle); /* NULL when the object is gone */

    Node *m_node; /* 0x0 node 0 heads the free ring */
    Node *m_used; /* 0x4 the head of the used ring */
    u32 m_num;    /* 0x8 */
};

#endif
