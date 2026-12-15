// Roll number: BSCS26054
#ifndef FILTERS_H
#define FILTERS_H

#include "picture.h"

void grey(Picture& img);

void red(Picture& img);

void tint(Picture& img, int tr, int tg, int tb, int percent);

#endif