//Muaaz Hassan BSCS26054
#include "picture.h"
#include "bmp.h"
#include "filters.h"
#include "shaping.h"
#include "shapes.h"
#include "helper.h"
#include <iostream>
#include <cmath>
using namespace std;

Picture img;
Picture backup_img;

void clear_canvas(Picture& pic, int red_val, int green_val, int blue_val) {
    int y = 0;
    while (y < pic.H) {
        int x = 0;
        while (x < pic.W) {
            plot_pixel(pic, x, y, red_val, green_val, blue_val);
            x++;
        }
        y++;
    }
}

void copy_picture(const Picture& src, Picture& dst) {
    dst.W = src.W;
    dst.H = src.H;
    int y = 0;
    while (y < src.H) {
        int x = 0;
        while (x < src.W) {
            dst.pic[y][x][0] = src.pic[y][x][0];
            dst.pic[y][x][1] = src.pic[y][x][1];
            dst.pic[y][x][2] = src.pic[y][x][2];
            x++;
        }
        y++;
    }
}

int main() {
    char bmp_header[54];
    int h_i = 0;
    while (h_i < 54) {
        bmp_header[h_i] = 0;
        h_i++;
    }

    // Try loading input.bmp on startup; otherwise create a clean 800x600 white canvas
    if (load_bmp("input.bmp", img, bmp_header)) {
        cout << "Loaded input.bmp (" << img.W << "x" << img.H << ")\n";
    } else {
        img.W = 800;
        img.H = 600;
        clear_canvas(img, 255, 255, 255);
        cout << "Created 800x600 white canvas.\n";
    }

    // Backup copy so you can reset after testing filters/transforms
    copy_picture(img, backup_img);

    // Active drawing color (starts as black)
    int cur_r = 0;
    int cur_g = 0;
    int cur_b = 0;

    // Tool IDs:
    // 0 = Brush, 1 = Line, 2 = Rectangle, 3 = Triangle, 4 = Circle, 5 = Arc, 6 = Shape, 7 = Crop, 8 = Text
    int tool = 0;
    bool fill = false;

    // Click tracking for multi-click tools
    int x_pts[50];
    int y_pts[50];
    int click_count = 0;

    // Text tool state
    int text_x = 0;
    int text_y = 0;
    int text_size = 5;
    bool text_started = false;

    cout << "\n=== CS26B Paint ===\n";
    cout << "[File]    I: Load BMP | S: Save BMP | U: Reset to Backup\n";
    cout << "[Filters] G: Grey | D: Red Filter | M: Tint \n";
    cout << "[Shaping] H: Mirror H | V: Mirror V | X: Crop (2 clicks) | Z: Scale | N: Stretch | W: Border | J: Frame\n";
    cout << "[Tools]   B: Brush | L: Line | R: Rect | T: Triangle | O: Circle | A: Arc | P: Shape | 9: Text\n";
    cout << "[Colors]  1: Black | 2: Red | 3: Green | 4: Blue | 5: Yellow | 6: White (Eraser)\n";
    cout << "[Other]   F: Toggle Fill | Enter/E: Finish Shape | C: Clear | Q: Quit\n";

    while (display(img, 60)) {
        // --- Hotkeys disabled while actively typing text ---
        if (!text_started) {
            // --- Quit ---
            if (is_key_pressed('Q')) {
                close_display();
            }

            // --- Phase 2: BMP File I/O ---
            if (is_key_pressed('I')) {
                char filename[100];
                cout << "Enter BMP filename to load (e.g., input.bmp): ";
                cin >> filename;
                if (load_bmp(filename, img, bmp_header)) {
                    copy_picture(img, backup_img);
                    click_count = 0;
                    cout << "Loaded " << filename << " (" << img.W << "x" << img.H << ")\n";
                } else {
                    cout << "Failed to load " << filename << "\n";
                }
            }

            if (is_key_pressed('S')) {
                char filename[100];
                cout << "Enter BMP filename to save (e.g., output.bmp): ";
                cin >> filename;
                if (save_bmp(filename, img, bmp_header)) {
                    cout << "Saved to " << filename << "\n";
                } else {
                    cout << "Failed to save " << filename << "\n";
                }
            }

            if (is_key_pressed('U')) {
                copy_picture(backup_img, img);
                click_count = 0;
                cout << "Reset canvas to backup.\n";
            }

            // --- Phase 3: Filters (filters.h) ---
            if (is_key_pressed('G')) {
                grey(img);
                cout << "Applied Grey filter.\n";
            }

            if (is_key_pressed('D')) {
                red(img);
                cout << "Applied Red filter.\n";
            }

            if (is_key_pressed('M')) {
                cout << "Enter tint percentage (0-100): ";
                int pct = read_number();
                tint(img, cur_r, cur_g, cur_b, pct);
                cout << "Applied " << pct << "% Tint with active color.\n";
            }

            // --- Phase 3: Shaping (shaping.h) ---
            if (is_key_pressed('H')) {
                mirror(img, true);
                cout << "Mirrored horizontally.\n";
            }

            if (is_key_pressed('V')) {
                mirror(img, false);
                cout << "Mirrored vertically.\n";
            }

            if (is_key_pressed('Z')) {
                cout << "Enter scale percentage (e.g., 50 or 150): ";
                int pct = read_number();
                scale(img, pct);
                cout << "Scaled to " << pct << "% (" << img.W << "x" << img.H << ")\n";
            }

            if (is_key_pressed('N')) {
                cout << "Enter new width (1-1000): ";
                int new_w = read_number();
                cout << "Enter new height (1-1000): ";
                int new_h = read_number();
                stretch(img, new_w, new_h);
                cout << "Stretched to " << img.W << "x" << img.H << "\n";
            }

            if (is_key_pressed('W')) {
                cout << "Enter border thickness in pixels: ";
                int thick = read_number();
                border(img, thick, cur_r, cur_g, cur_b);
                cout << "Added " << thick << "px border.\n";
            }

            if (is_key_pressed('J')) {
                cout << "Enter frame thickness in pixels: ";
                int thick = read_number();
                frame(img, thick, cur_r, cur_g, cur_b);
                cout << "Added " << thick << "px outer frame (" << img.W << "x" << img.H << ")\n";
            }

            // --- Canvas Controls ---
            if (is_key_pressed('C')) {
                clear_canvas(img, 255, 255, 255);
                copy_picture(img, backup_img);
                click_count = 0;
                cout << "Canvas cleared.\n";
            }

            if (is_key_pressed('F')) {
                fill = !fill;
                if (fill) {
                    cout << "Fill mode: ON\n";
                } else {
                    cout << "Fill mode: OFF\n";
                }
            }

            // --- Phase 4, Crop & Text Tool Selection ---
            if (is_key_pressed('B')) { tool = 0; click_count = 0; cout << "Tool: Brush\n"; }
            if (is_key_pressed('L')) { tool = 1; click_count = 0; cout << "Tool: Line (2 clicks)\n"; }
            if (is_key_pressed('R')) { tool = 2; click_count = 0; cout << "Tool: Rectangle (2 clicks)\n"; }
            if (is_key_pressed('T')) { tool = 3; click_count = 0; cout << "Tool: Triangle (3 clicks)\n"; }
            if (is_key_pressed('O')) { tool = 4; click_count = 0; cout << "Tool: Circle (center, then edge)\n"; }
            if (is_key_pressed('A')) { tool = 5; click_count = 0; cout << "Tool: Arc (center, then edge)\n"; }
            if (is_key_pressed('P')) { tool = 6; click_count = 0; cout << "Tool: Shape (click corners, Enter/E to finish)\n"; }
            if (is_key_pressed('X')) { tool = 7; click_count = 0; cout << "Tool: Crop (click 2 opposite corners)\n"; }
            if (is_key_pressed('9')) {
                tool = 8;
                click_count = 0;
                text_started = false;
                cout << "Text tool activated (click canvas to place cursor, press Enter when done)\n";
            }

            // --- Color Selection ---
            if (is_key_pressed('1')) { cur_r = 0;   cur_g = 0;   cur_b = 0;   cout << "Color: Black\n"; }
            if (is_key_pressed('2')) { cur_r = 220; cur_g = 30;  cur_b = 30;  cout << "Color: Red\n"; }
            if (is_key_pressed('3')) { cur_r = 30;  cur_g = 180; cur_b = 50;  cout << "Color: Green\n"; }
            if (is_key_pressed('4')) { cur_r = 30;  cur_g = 100; cur_b = 230; cout << "Color: Blue\n"; }
            if (is_key_pressed('5')) { cur_r = 240; cur_g = 210; cur_b = 20;  cout << "Color: Yellow\n"; }
            if (is_key_pressed('6')) { cur_r = 255; cur_g = 255; cur_b = 255; cout << "Color: White\n"; }
        }

        // --- Tool 0: Freehand Brush ---
        if (tool == 0 && is_mouse_left_down()) {
            Position pos = get_mouse_pos();
            rectangle(img, pos.x - 2, pos.y - 2, pos.x + 2, pos.y + 2, cur_r, cur_g, cur_b, true);
        }

        // --- Tools 1–7: Multi-click Shape & Crop Tools ---
        if (tool >= 1 && tool <= 7 && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            if (click_count < 50) {
                x_pts[click_count] = pos.x;
                y_pts[click_count] = pos.y;
                click_count++;
                cout << "Point " << click_count << ": (" << pos.x << ", " << pos.y << ")\n";
            }

            // 1: Line
            if (tool == 1 && click_count == 2) {
                line(img, x_pts[0], y_pts[0], x_pts[1], y_pts[1], cur_r, cur_g, cur_b);
                click_count = 0;
            }

            // 2: Rectangle
            if (tool == 2 && click_count == 2) {
                rectangle(img, x_pts[0], y_pts[0], x_pts[1], y_pts[1], cur_r, cur_g, cur_b, fill);
                click_count = 0;
            }

            // 3: Triangle
            if (tool == 3 && click_count == 3) {
                triangle(img, x_pts[0], y_pts[0], x_pts[1], y_pts[1], x_pts[2], y_pts[2], cur_r, cur_g, cur_b, fill);
                click_count = 0;
            }

            // 4: Circle
            if (tool == 4 && click_count == 2) {
                int dx = x_pts[1] - x_pts[0];
                int dy = y_pts[1] - y_pts[0];
                int radius = (int)round(sqrt(dx * dx + dy * dy));
                circle(img, x_pts[0], y_pts[0], radius, cur_r, cur_g, cur_b, fill);
                click_count = 0;
            }

            // 5: Arc
            if (tool == 5 && click_count == 2) {
                int dx = x_pts[1] - x_pts[0];
                int dy = y_pts[1] - y_pts[0];
                int radius = (int)round(sqrt(dx * dx + dy * dy));
                arc(img, x_pts[0], y_pts[0], radius, 0.0f, 180.0f, cur_r, cur_g, cur_b);
                click_count = 0;
            }

            // 7: Crop
            if (tool == 7 && click_count == 2) {
                crop(img, x_pts[0], y_pts[0], x_pts[1], y_pts[1]);
                click_count = 0;
                cout << "Cropped to " << img.W << "x" << img.H << "\n";
            }
        }

        // 6: Multi-point Shape
        if (tool == 6 && click_count >= 3 && (is_key_pressed(13) || is_key_pressed('E'))) {
            shape(img, x_pts, y_pts, click_count, cur_r, cur_g, cur_b, fill);
            click_count = 0;
            cout << "Shape drawn!\n";
        }

        // --- Tool 8: Text ---
        if (tool == 8 && is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            text_x = pos.x;
            text_y = pos.y;
            text_started = true;
            cout << "Typing at (" << text_x << ", " << text_y << ") - press Enter when done.\n";
        }

        if (tool == 8 && text_started) {
            int code = 'A';
            while (code <= 'Z') {
                if (is_key_pressed(code)) {
                    char letter[2];
                    letter[0] = (char)code;
                    letter[1] = '\0';
                    text(img, text_x, text_y, letter, text_size, cur_r, cur_g, cur_b);
                    text_x = text_x + 6 * text_size;
                }
                code++;
            }

            if (is_key_pressed(' ')) {
                text_x = text_x + 6 * text_size;
            }

            if (is_key_pressed(257)) {
                text_started = false;
                cout << "Finished typing text.\n";
            }
        }
    }

    return 0;
}