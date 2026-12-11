#include <iostream>
#include "ColorManager.h"

using namespace std;

int main() {
    ColorManager colors;

    int r, g, b;
    int type;

    while (true) {
        cout << "Select a type of color-blindness:" << endl;
        cout << "0: Normal Vision" << endl;
        cout << "1: Protanopia" << endl;
        cout << "2: Deuteranopia" << endl;
        cout << "3: Tritanopia" << endl;
        cout << "4: Achromatopsia" << endl;
        cout << "5: Exit" << endl;

        cin >> type;

        if (type == 5) {
            break;
        }

        cout << "Please provide an RGB color, with spaces between each number." << endl;
        cin >> r >> g >> b;

        colors.get_color(r, g, b, type);

        cout << "Closest matching palette color: "
             << colors.get_R() << ", "
             << colors.get_G() << ", "
             << colors.get_B() << endl;

        cout << "Difference: " << colors.get_diff() << endl;

        cout << "Would you like to add this color to the history? (1 = Yes, 0 = No)" << endl;

        int choice;
        cin >> choice;

        if (choice == 1) {
            colors.add_color(
                colors.get_R(),
                colors.get_G(),
                colors.get_B()
            );

            cout << "Color added to history." << endl;
        }

        cout << endl;
    }

    colors.save_history();

    return 0;
}
