#pragma once
#ifndef GLOBALS_H
#define GLOBALS_H

#define DEMO 0
// 0 = non demo, 1 = demo
#if DEMO
const int START_WORLD = 0;
const int START_LEVEL = 0;
const int CHEAT_MINI_WORLD = 0;
const int CHEAT_MINI_LEVEL = 0;
const int CHEAT_MINI_STAGE = 0;
#else
const int START_WORLD = 0;
const int START_LEVEL = 0;
const int CHEAT_MINI_WORLD = 0;
const int CHEAT_MINI_LEVEL = 3;
const int CHEAT_MINI_STAGE = 0;
#endif

#define DEBUG 1
// 0 = non debug, 1 = debug

#define COLLISION_SYSTEM 0
// 0 = old stable collision system, 1 = new experimental collision system

#endif