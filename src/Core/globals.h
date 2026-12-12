#pragma once
#ifndef GLOBALS_H
#define GLOBALS_H

// The Demo configuration passes /DDEMO=1. Every other configuration passes /DDEMO=0.
// Kept as a fallback for the hand-written Visual Studio projects, which do not pass it.
#ifndef DEMO
#define DEMO 0
#endif
// 0 = non demo, 1 = demo

#define DEBUG 0
// 0 = non debug, 1 = debug

#endif