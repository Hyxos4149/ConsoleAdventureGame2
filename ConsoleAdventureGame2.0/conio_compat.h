#pragma once
#if defined(_WIN32)
#include <conio.h>
#else
#include <cstdio>
inline int _getch() { return std::getchar(); }
#endif
