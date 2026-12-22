/* frame.h -- SecToFrame<T> for the files that do not include minigame.h. */
#ifndef M624DLL_FRAME_H
#define M624DLL_FRAME_H

#ifndef M624DLL_MINIGAME_H
template <class T>
T SecToFrame(T sec)
{
    return 60 * sec;
}
#endif

#endif
