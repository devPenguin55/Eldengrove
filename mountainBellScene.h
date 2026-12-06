#ifndef MOUNTAIN_BELL_SCENE_H
#define MOUNTAIN_BELL_SCENE_H

#include "vectors.h"

void initMountainBellScene();
void cleanupMountainBellSceneSpecifics();
void mountainBellSceneRender();

extern Vec3 bellFragments[3];

#endif