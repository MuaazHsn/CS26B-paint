//BSCS26054
#ifndef SHAPES_H
#define SHAPES_H

#include "picture.h"

int read_number();

void plot_pixel(Picture& img, int col, int row, int red, int green, int blue);

void line(Picture& img, int start_x, int start_y, int end_x, int end_y, int red, int green, int blue);

void rectangle(Picture& img, int x1, int y1, int x2, int y2, int red, int green, int blue, bool fill);

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int red, int green, int blue, bool fill);

void circle(Picture& img, int center_x, int center_y, int radius, int red, int green, int blue, bool fill);

void arc(Picture& img, int center_x, int center_y, int radius, double start_deg, double end_deg, int red, int green, int blue);

void shape(Picture& img, int x_pts[], int y_pts[], int num_pts, int red, int green, int blue, bool fill);

void text(Picture& img, int start_x, int start_y, const char str[], int scale, int red, int green, int blue);

void text(Picture& img, int x, int y, const char message[], int size, int r, int g, int b);

#endif