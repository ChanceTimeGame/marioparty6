/* sec.h -- the definition of SecToFrame for the files that do not include minigame.h. */
#ifndef M654DLL_SEC_H
#define M654DLL_SEC_H

template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}

#endif
