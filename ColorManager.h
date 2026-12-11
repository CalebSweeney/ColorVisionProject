#ifndef COLORMANAGER_H
#define COLORMANAGER_H

#include <string>
#include <vector>

using namespace std;

class ColorManager {
private:
    int r, g, b;
    int R, G, B;

    int colors[512][3];
    int type;
    double diff = 766.0;

    vector<string> colorHistory;

public:
    ColorManager();

    void best_fit();

    double to_linear(int value);

    int to_srgb(double c);

    void color_blindness(int type, int& r, int& b, int& g);

    void initialize_colors();

    void get_color(int red, int green, int blue, int colorType);

    int get_R();

    int get_G();

    int get_B();

    double get_diff();

    void add_color(int red, int green, int blue);

    void save_history();
};

#endif
