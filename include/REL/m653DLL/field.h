/* field.h -- field.cpp: the four walls of the field, which close in as its outer blocks fall, and its height. The names
 * are guesses. */
#ifndef M653DLL_FIELD_H
#define M653DLL_FIELD_H

#include "REL/m653DLL/game.h"

namespace m653 {

void FieldInit();
float FieldGetHeight(float x, float z); /* -1000 outside of the walls */
void FieldUpdate();
void FieldSetStage(int stage); /* moves the walls after the blocks of a stage (1-4) have fallen */
float FieldGetWall(float x, float z, Vec *normal); /* the nearest wall's distance and normal */
/* true when two walls or more are nearer than dist; normal is their mean */
bool FieldGetCorner(float x, float z, Vec *normal, float dist);

} // namespace m653

#endif
