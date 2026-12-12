// Roll number: BSCS26054
#include "filters.h"

void grey(Picture& img) {
    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            int gray = (img.pic[r][c][0] + img.pic[r][c][1] + img.pic[r][c][2]) / 3;
            img.pic[r][c][0] = gray;
            img.pic[r][c][1] = gray;
            img.pic[r][c][2] = gray;
            c++;
        }
        r++;
    }
}

void red(Picture& img) {
    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            int v = img.pic[r][c][0] + 80; // use int, so the sum can go above 255
            if (v > 255) v = 255;          // cap
            img.pic[r][c][0] = v;
            c++;
        }
        r++;
    }
}

void tint(Picture& img, int tr, int tg, int tb, int percent) {
    if (percent < 0) {
        percent = 0;
    }
    if (percent > 100) {
        percent = 100;
    }

    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            int v0 = (img.pic[r][c][0] * (100 - percent) + tr * percent) / 100;
            int v1 = (img.pic[r][c][1] * (100 - percent) + tg * percent) / 100;
            int v2 = (img.pic[r][c][2] * (100 - percent) + tb * percent) / 100;

            if (v0 < 0) {
                v0 = 0;
            }
            if (v0 > 255) {
                v0 = 255;
            }
            if (v1 < 0) {
                v1 = 0;
            }
            if (v1 > 255) {
                v1 = 255;
            }
            if (v2 < 0) {
                v2 = 0;
            }
            if (v2 > 255) {
                v2 = 255;
            }

            img.pic[r][c][0] = v0;
            img.pic[r][c][1] = v1;
            img.pic[r][c][2] = v2;
            c++;
        }
        r++;
    }
}