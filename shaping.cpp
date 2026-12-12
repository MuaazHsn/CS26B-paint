//Roll number: BSCS2054
#include "shaping.h"

unsigned char temp_pic[1000][1000][3];

void copy_temp(Picture& img){
    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            temp_pic[r][c][0] = img.pic[r][c][0];
            temp_pic[r][c][1] = img.pic[r][c][1];
            temp_pic[r][c][2] = img.pic[r][c][2];
            c++;
        }
        r++;
    }
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y1 > y2) {
        int tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 >= img.W) {
        x2 = img.W - 1;
    }
    if (y2 >= img.H) {
        y2 = img.H - 1;
    }

    int newW = x2 - x1 + 1;
    int newH = y2 - y1 + 1;
    if (newW <= 0 || newH <= 0) {
        return;
    }

    copy_temp(img);

    int r = 0;
    while (r < newH) {
        int c = 0;
        while (c < newW) {
            img.pic[r][c][0] = temp_pic[y1 + r][x1 + c][0];
            img.pic[r][c][1] = temp_pic[y1 + r][x1 + c][1];
            img.pic[r][c][2] = temp_pic[y1 + r][x1 + c][2];
            c++;
        }
        r++;
    }

    img.W = newW;
    img.H = newH;
}

void mirror(Picture& img, bool horizontal) {
    if (horizontal) {
        int r = 0;
        while (r < img.H) {
            int c = 0;
            while (c < img.W / 2) {
                int opposite_c = img.W - 1 - c;
                int color = 0;
                while (color < 3) {
                    unsigned char temp = img.pic[r][c][color];
                    img.pic[r][c][color] = img.pic[r][opposite_c][color];
                    img.pic[r][opposite_c][color] = temp;
                    color++;
                }
                c++;
            }
            r++;
        }
    } else {
        int r = 0;
        while (r < img.H / 2) {
            int opposite_r = img.H - 1 - r;
            int c = 0;
            while (c < img.W) {
                int color = 0;
                while (color < 3) {
                    unsigned char temp = img.pic[r][c][color];
                    img.pic[r][c][color] = img.pic[opposite_r][c][color];
                    img.pic[opposite_r][c][color] = temp;
                    color++;
                }
                c++;
            }
            r++;
        }
    }
}

void stretch(Picture& img, int newW, int newH) {
    if (newW < 1) {
        newW = 1;
    }
    if (newH < 1) {
        newH = 1;
    }
    if (newW > 1000) {
        newW = 1000;
    }
    if (newH > 1000) {
        newH = 1000;
    }

    int oldW = img.W;
    int oldH = img.H;
    if (oldW <= 0 || oldH <= 0) {
        return;
    }

    copy_temp(img);

    int r = 0;
    while (r < newH) {
        int src_r = (r * oldH) / newH;
        if (src_r >= oldH) {
            src_r = oldH - 1;
        }

        int c = 0;
        while (c < newW) {
            int src_c = (c * oldW) / newW;
            if (src_c >= oldW) {
                src_c = oldW - 1;
            }

            img.pic[r][c][0] = temp_pic[src_r][src_c][0];
            img.pic[r][c][1] = temp_pic[src_r][src_c][1];
            img.pic[r][c][2] = temp_pic[src_r][src_c][2];
            c++;
        }
        r++;
    }

    img.W = newW;
    img.H = newH;
}

void scale(Picture& img, int percent) {
    if (percent <= 0) {
        return;
    }
    int newW = (img.W * percent) / 100;
    int newH = (img.H * percent) / 100;
    stretch(img, newW, newH);
}

void border(Picture& img, int thickness, int red, int green, int blue) {
    if (thickness <= 0) {
        return;
    }

    int r = 0;
    while (r < img.H) {
        int c = 0;
        while (c < img.W) {
            if (r < thickness || r >= img.H - thickness ||
                c < thickness || c >= img.W - thickness) {
                img.pic[r][c][0] = (unsigned char)red;
                img.pic[r][c][1] = (unsigned char)green;
                img.pic[r][c][2] = (unsigned char)blue;
            }
            c++;
        }
        r++;
    }
}

void frame(Picture& img, int thickness, int fred, int fgreen, int fblue) {
    if (thickness <= 0) {
        return;
    }

    int newW = img.W + 2 * thickness;
    int newH = img.H + 2 * thickness;

    if (newW > 1000 || newH > 1000) {
        int max_t_w = (1000 - img.W) / 2;
        int max_t_h = (1000 - img.H) / 2;
        if (max_t_w < max_t_h) {
            thickness = max_t_w;
        } else {
            thickness = max_t_h;
        }
        if (thickness <= 0) {
            return;
        }
        newW = img.W + 2 * thickness;
        newH = img.H + 2 * thickness;
    }

    int oldW = img.W;
    int oldH = img.H;
    copy_temp(img);

    int r = 0;
    while (r < newH) {
        int c = 0;
        while (c < newW) {
            if (r < thickness || r >= thickness + oldH ||
                c < thickness || c >= thickness + oldW) {
                img.pic[r][c][0] = (unsigned char)fred;
                img.pic[r][c][1] = (unsigned char)fgreen;
                img.pic[r][c][2] = (unsigned char)fblue;
            } else {
                img.pic[r][c][0] = temp_pic[r - thickness][c - thickness][0];
                img.pic[r][c][1] = temp_pic[r - thickness][c - thickness][1];
                img.pic[r][c][2] = temp_pic[r - thickness][c - thickness][2];
            }
            c++;
        }
        r++;
    }

    img.W = newW;
    img.H = newH;
}