#include "shapes.h"
#include <iostream>
#include <cmath>
using namespace std;

void plot_pixel(Picture& img, int col, int row, int red, int green, int blue) {
    if (col >= 0 && col < img.W && row >= 0 && row < img.H) {
        img.pic[row][col][0] = (unsigned char)red;
        img.pic[row][col][1] = (unsigned char)green;
        img.pic[row][col][2] = (unsigned char)blue;
    }
}

void line(Picture& img, int start_x, int start_y, int end_x, int end_y, int red, int green, int blue) {
    int dist_x = end_x - start_x;
    int step_x = 1;
    if (dist_x < 0) {
        dist_x = -dist_x;
        step_x = -1;
    }

    int dist_y = end_y - start_y;
    int step_y = 1;
    if (dist_y < 0) {
        dist_y = -dist_y;
        step_y = -1;
    }

    int curr_x = start_x;
    int curr_y = start_y;
    int count = 0;

    if (dist_x >= dist_y) {
        int y_nudge = dist_x / 2;
        while (count <= dist_x) {
            plot_pixel(img, curr_x, curr_y, red, green, blue);
            curr_x = curr_x + step_x;
            y_nudge = y_nudge + dist_y;
            if (y_nudge >= dist_x) {
                curr_y = curr_y + step_y;
                y_nudge = y_nudge - dist_x;
            }
            count++;
        }
    } else {
        int x_nudge = dist_y / 2;
        while (count <= dist_y) {
            plot_pixel(img, curr_x, curr_y, red, green, blue);
            curr_y = curr_y + step_y;
            x_nudge = x_nudge + dist_x;
            if (x_nudge >= dist_y) {
                curr_x = curr_x + step_x;
                x_nudge = x_nudge - dist_y;
            }
            count++;
        }
    }
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, int red, int green, int blue, bool fill) {
    int left = x1;
    int right = x2;
    if (left > right) {
        left = x2;
        right = x1;
    }

    int top = y1;
    int bottom = y2;
    if (top > bottom) {
        top = y2;
        bottom = y1;
    }

    if (fill) {
        int row = top;
        while (row <= bottom) {
            int col = left;
            while (col <= right) {
                plot_pixel(img, col, row, red, green, blue);
                col++;
            }
            row++;
        }
    } else {
        line(img, left, top, right, top, red, green, blue);
        line(img, right, top, right, bottom, red, green, blue);
        line(img, right, bottom, left, bottom, red, green, blue);
        line(img, left, bottom, left, top, red, green, blue);
    }
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int red, int green, int blue, bool fill) {
    if (fill) {
        int dist_x = x3 - x2;
        int dist_y = y3 - y2;

        int steps = dist_x;
        if (steps < 0) {
            steps = -steps;
        }

        int abs_y = dist_y;
        if (abs_y < 0) {
            abs_y = -abs_y;
        }
        if (abs_y > steps) {
            steps = abs_y;
        }

        if (steps > 0) {
            int count = 0;
            while (count <= steps) {
                int edge_x = x2 + (dist_x * count) / steps;
                int edge_y = y2 + (dist_y * count) / steps;
                line(img, x1, y1, edge_x, edge_y, red, green, blue);
                count++;
            }
        }
    }

    line(img, x1, y1, x2, y2, red, green, blue);
    line(img, x2, y2, x3, y3, red, green, blue);
    line(img, x3, y3, x1, y1, red, green, blue);
}

void circle(Picture& img, int center_x, int center_y, int radius, int red, int green, int blue, bool fill) {
    if (radius <= 0) {
        plot_pixel(img, center_x, center_y, red, green, blue);
        return;
    }

    if (fill) {
        int max_sq = radius * radius;
        int dy = -radius;
        while (dy <= radius) {
            int dx = -radius;
            while (dx <= radius) {
                int dist_sq = dx * dx + dy * dy;
                if (dist_sq <= max_sq) {
                    plot_pixel(img, center_x + dx, center_y + dy, red, green, blue);
                }
                dx++;
            }
            dy++;
        }
    } else {
        int steps = radius * 8;
        double pi = 3.14159265;
        int count = 0;

        while (count <= steps) {
            double angle = (2.0 * pi * count) / steps;
            int px = center_x + (int)round(radius * cos(angle));
            int py = center_y + (int)round(radius * sin(angle));
            plot_pixel(img, px, py, red, green, blue);
            count++;
        }
    }
}

void arc(Picture& img, int center_x, int center_y, int radius, double start_deg, double end_deg, int red, int green, int blue) {
    if (radius <= 0) {
        plot_pixel(img, center_x, center_y, red, green, blue);
        return;
    }

    double pi = 3.14159265;
    double start_rad = start_deg * (pi / 180.0);
    double end_rad = end_deg * (pi / 180.0);

    double span = end_rad - start_rad;
    if (span < 0.0) {
        span = -span;
    }

    int steps = (int)(radius * span * 2.0) + 10;
    int count = 0;

    while (count <= steps) {
        double angle = start_rad + ((end_rad - start_rad) * count) / steps;
        int px = center_x + (int)round(radius * cos(angle));
        int py = center_y + (int)round(radius * sin(angle));
        plot_pixel(img, px, py, red, green, blue);
        count++;
    }
}

void shape(Picture& img, int x_pts[], int y_pts[], int num_pts, int red, int green, int blue, bool fill) {
    if (num_pts < 3) {
        return;
    }

    if (fill) {
        int idx = 1;
        while (idx < num_pts - 1) {
            triangle(img, x_pts[0], y_pts[0], x_pts[idx], y_pts[idx], x_pts[idx + 1], y_pts[idx + 1], red, green, blue, true);
            idx++;
        }
    }

    int idx = 0;
    while (idx < num_pts) {
        int next_idx = idx + 1;
        if (next_idx == num_pts) {
            next_idx = 0;
        }
        line(img, x_pts[idx], y_pts[idx], x_pts[next_idx], y_pts[next_idx], red, green, blue);
        idx++;
    }
}

int read_number() {
    char input[100];

    while (true) {
        cin.getline(input, 100);

        // If a previous cin >> left a trailing '\n' in the buffer, read the actual line
        if (input[0] == '\0') {
            cin.getline(input, 100);
        }

        int i = 0;
        int number = 0;
        bool valid = true;

        if (input[0] == '\0') {
            valid = false;
        }

        while (input[i] != '\0') {
            if (input[i] >= '0' && input[i] <= '9') {
                number = number * 10 + (input[i] - '0');
            } else {
                valid = false;
                break;
            }
            i++;
        }

        if (valid) {
            return number;
        }

        cout << "Invalid input. Enter again: ";
    }
}