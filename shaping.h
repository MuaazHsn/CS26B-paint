// Roll number: BSCS26054
#ifndef SHAPING_H
#define SHAPING_H

#include "picture.h"

void mirror(Picture& img, bool horizontal);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void scale(Picture& img, int percent);
void stretch(Picture& img, int newW, int newH);
void border(Picture& img, int thickness, int br, int bg, int bb);
void frame(Picture& img, int thickness, int fr, int fg, int fb);

#endif