#pragma once
#include "globals.h"
#ifndef G_LEVELS_H
#define G_LEVELS_H

#if DEMO
const int START_WORLD = 0;
const int START_LEVEL = 0;
const int CHEAT_MINI_WORLD = 0;
const int CHEAT_MINI_LEVEL = 0;
const int CHEAT_MINI_STAGE = 0;
#else
const int START_WORLD = 2;
const int START_LEVEL = 5;
const int CHEAT_MINI_WORLD = 0;
const int CHEAT_MINI_LEVEL = 0;
const int CHEAT_MINI_STAGE = 3;
#endif

#endif