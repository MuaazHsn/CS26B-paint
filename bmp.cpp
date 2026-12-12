// Roll number: BSCS26054
#include "bmp.h"
#include <iostream>
#include <fstream>
using namespace std;

bool load_bmp(const char filename[], Picture& img, char data_header[54]) {
    int R;            // Total number of rows (height)
    int C;            // Total number of columns (width)
    int row_padding;  // Extra empty bytes at the end of each row
    int pixel_offset; // Where the actual image pixels start in the file
    int bytes;        // Number of bytes read from the file

    ifstream filein(filename, ios::in | ios::binary);
    if (!filein) {
        cout << filename << " could not be opened" << endl;
        return false;
    }

    filein.read(data_header, 54);
    bytes = filein.gcount();
    if (bytes < 54) {
        cout << "Header could not be read: " << bytes << endl;
        filein.close();
        return false;
    }

    if (data_header[0] != 0x42 || data_header[1] != 0x4d || data_header[28] != 0x18) {
        cout << "Not a valid 24-bit BMP file" << endl;
        filein.close();
        return false;
    }

    C = *((int*)&data_header[18]);           
    R = *((int*)&data_header[22]);           
    pixel_offset = *((int*)&data_header[10]); 

    if (C <= 0 || R <= 0 || C > 1000 || R > 1000) {
        cout << "Image dimensions must be between 1x1 and 1000x1000" << endl;
        filein.close();
        return false;
    }


    filein.seekg(pixel_offset, ios::beg);

    row_padding = 0;
    if ((C * 3) % 4 != 0) {
        row_padding = 4 - ((C * 3) % 4);
    }

    img.W = C;
    img.H = R;

    char bgr[3];
    char pad_buf[3];

 
    int r = R - 1;
    while (r >= 0) {
        int c = 0;
        while (c < C) {
            filein.read(bgr, 3);
            img.pic[r][c][0] = (unsigned char)bgr[2];
            img.pic[r][c][1] = (unsigned char)bgr[1]; 
            img.pic[r][c][2] = (unsigned char)bgr[0]; 
            c++;
        }
        if (row_padding > 0) {
            filein.read(pad_buf, row_padding);
        }
        r--;
    }

    filein.close();
    return true;
}

bool save_bmp(const char filename[], Picture& img, char data_header[54]) {
    int C = img.W;
    int R = img.H;
    char padding[] = { 0, 0, 0 };

    int row_padding = 0;
    if ((C * 3) % 4 != 0) {
        row_padding = 4 - ((C * 3) % 4);
    }

    int row_bytes = (C * 3) + row_padding;
    int pixel_data_size = row_bytes * R;
    int file_size = 54 + pixel_data_size;

    data_header[0] = 0x42; // 'B'
    data_header[1] = 0x4d; // 'M'
    *((int*)&data_header[2]) = file_size;
    *((int*)&data_header[10]) = 54;
    *((int*)&data_header[14]) = 40;
    *((int*)&data_header[18]) = C;
    *((int*)&data_header[22]) = R;
    *((short*)&data_header[26]) = 1;
    *((short*)&data_header[28]) = 24;
    *((int*)&data_header[30]) = 0;
    *((int*)&data_header[34]) = pixel_data_size;

    ofstream fileout(filename, ios::out | ios::binary | ios::trunc);
    if (!fileout) {
        cout << filename << " could not be opened for saving" << endl;
        return false;
    }

    fileout.write(data_header, 54);
    if (!fileout) {
        cout << "Header could not be written" << endl;
        fileout.close();
        return false;
    }

    char bgr[3];

    int r = R - 1;
    while (r >= 0) {
        int c = 0;
        while (c < C) {
            bgr[0] = (char)img.pic[r][c][2]; // Blue
            bgr[1] = (char)img.pic[r][c][1]; // Green
            bgr[2] = (char)img.pic[r][c][0]; // Red
            fileout.write(bgr, 3);
            c++;
        }
        if (row_padding > 0) {
            fileout.write(padding, row_padding);
        }
        r--;
    }

    fileout.close();
    return true;
}