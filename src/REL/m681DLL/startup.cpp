/* startup.cpp -- the REL's entry points. */
#include "REL/m681DLL/startup.h"

static const char rcsid[] = "$Id: startup.cpp,v 1.16.2.6 2004/06/23 07:40:41 hanamasu Exp $";

typedef void (*VoidFunc)();

extern "C" {
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];
void ObjectSetup();
}

static void CallFuncs(const VoidFunc *funcs);

extern "C" void _prolog()
{
    CallFuncs(_ctors);
    ObjectSetup();
}

extern "C" void _epilog()
{
    CallFuncs(_dtors);
}

static void CallFuncs(const VoidFunc *funcs)
{
    VoidFunc func;

    while ((func = *funcs++) != 0) {
        func();
    }
}

void startup()
{
}
