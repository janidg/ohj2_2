#include <iostream>
#include <string>

using namespace std;

int main()
{
    string longer = "";
    string shorter = "";

    cout << "Enter a (longer) string: ";
    getline(cin, longer);
    cout << "Enter a (shorter) string to be found: ";
    getline(cin, shorter);

    string::size_type position = longer.find(shorter);

    if (position == string::npos) {
        cout << "Not found" << endl;
        return 0;
    }

    cout << "Found at " << position;

    position = longer.find(shorter, position + 1);
    while (position != string::npos) {
        cout << ", " << position;
        position = longer.find(shorter, position + 1);
    }

    cout << endl;

    return 0;
}
