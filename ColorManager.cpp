#include "ColorManager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>

using namespace std;

ColorManager::ColorManager() {
    initialize_colors();
}

void ColorManager::best_fit() {
    diff = 766.0;

    for (int i = 0; i < 512; i++) {
        int fileR = colors[i][0];
        int fileG = colors[i][1];
        int fileB = colors[i][2];

        double tempDif = (
            abs(r - fileR) +
            abs(g - fileG) +
            abs(b - fileB)
        ) / 3.0;

        if (tempDif < diff) {
            diff = tempDif;

            R = fileR;
            G = fileG;
            B = fileB;
        }
    }
}

double ColorManager::to_linear(int value) {
    double c = value / 255.0;

    if (c <= 0.04045) {
        return c / 12.92;
    }

    return pow((c + 0.055) / 1.055, 2.4);
}

int ColorManager::to_srgb(double c) {
    c = clamp(c, 0.0, 1.0);

    if (c <= 0.0031308) {
        c = 12.92 * c;
    }
    else {
        c = 1.055 * pow(c, 1.0 / 2.4) - 0.055;
    }

    return round(c * 255.0);
}

void ColorManager::color_blindness(int type, int& r, int& b, int& g) {
    double red = to_linear(r);
    double green = to_linear(g);
    double blue = to_linear(b);

    double newR = red;
    double newG = green;
    double newB = blue;

    switch (type) {
    case 1: // Protanopia
        newR = 0.152286 * red + 1.052583 * green - 0.204868 * blue;
        newG = 0.114503 * red + 0.786281 * green + 0.099216 * blue;
        newB = -0.003882 * red - 0.048116 * green + 1.051998 * blue;
        break;

    case 2: // Deuteranopia
        newR = 0.367322 * red + 0.860646 * green - 0.227968 * blue;
        newG = 0.280085 * red + 0.672501 * green + 0.047413 * blue;
        newB = -0.011820 * red + 0.042940 * green + 0.968881 * blue;
        break;

    case 3: // Tritanopia
        newR = 1.255528 * red - 0.076749 * green - 0.178779 * blue;
        newG = -0.078411 * red + 0.930809 * green + 0.147602 * blue;
        newB = 0.004733 * red + 0.691367 * green + 0.303900 * blue;
        break;

    case 4: // Achromatopsia
        newR = 0.2126 * red + 0.7152 * green + 0.0722 * blue;
        newG = newR;
        newB = newR;
        break;

    default:
        return;
    }

    r = to_srgb(newR);
    g = to_srgb(newG);
    b = to_srgb(newB);
}

void ColorManager::initialize_colors() {
    int values[8] = { 0, 36, 73, 109, 146, 182, 219, 255 };

    int index = 0;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (int k = 0; k < 8; k++) {

                colors[index][0] = values[i];
                colors[index][1] = values[j];
                colors[index][2] = values[k];

                index++;
            }
        }
    }
}

void ColorManager::get_color(int red, int green, int blue, int colorType) {
    r = red;
    g = green;
    b = blue;

    type = colorType;

    color_blindness(type, r, b, g);

    best_fit();
}

int ColorManager::get_R() {
    return R;
}

int ColorManager::get_G() {
    return G;
}

int ColorManager::get_B() {
    return B;
}

double ColorManager::get_diff() {
    return diff;
}

void ColorManager::add_color(int red, int green, int blue) {
    stringstream ss;

    ss << red << ", " << green << ", " << blue;

    colorHistory.push_back(ss.str());
}

void ColorManager::save_history() {
    ofstream file("ColorHistory.txt", ios::app);

    if (!file.is_open()) {
        cout << "Could not open ColorHistory.txt" << endl;
        return;
    }

    for (int i = 0; i < colorHistory.size(); i++) {
        file << colorHistory[i] << endl;
    }

    colorHistory.clear();
    file.close();
}
