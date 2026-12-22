/* handle.h -- CHandleMan (handle.cpp): a fixed pool of handles. A handle is (index << 12) | serial; the serial goes up
 * at every insert, so a stale handle no longer matches its node. Size 0xC */
#ifndef M624DLL_HANDLE_H
#define M624DLL_HANDLE_H

#include "REL/m624DLL/game.h"

class CHandleMan {
public:
    enum { MAXCOUNT = 0x1000 };
    union Handle {
        u32 handle;
        struct {
            u32 index : 20;
            u32 serial : 12;
        } bits;
    };
    struct Node {
        Node *next; /* 0x0 */
        Node *prev; /* 0x4 */
        void *ptr;  /* 0x8 */
        Handle id;  /* 0xC */
    };

    CHandleMan(unsigned int n);
    ~CHandleMan();
    int insertHandle(void *ptr); /* 0 when the pool is full */
    void *removeHandle(int handle);
    void *getHandlePtr(int handle); /* 0 for a stale handle */
    int getHandleNum();
    int getEndHandleNum();   /* the used nodes */
    int getBeginHandleNum(); /* the free nodes */

    Node *m_nodes; /* 0x0 node 0 is the free ring's sentinel */
    Node *m_used;  /* 0x4 node n, the used ring's sentinel */
    u32 m_count;   /* 0x8 */
};

#endif
