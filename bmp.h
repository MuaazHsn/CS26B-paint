// Roll number: BSCS26054
#ifndef BMP_H
#define BMP_H

#include "picture.h"

bool load_bmp(const char filename[], Picture& img, char data_header[54]);

bool save_bmp(const char filename[], Picture& img, char data_header[54]);

#endif