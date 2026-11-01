#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

int main()
{
    string input_name = "";
    string output_name = "";

    cout << "Input file: ";
    getline(cin, input_name);
    cout << "Output file: ";
    getline(cin, output_name);

    ifstream input_file(input_name);
    if (not input_file) {
        cout << "Error! The file " << input_name
             << " cannot be opened." << endl;
        return EXIT_FAILURE;
    }

    ofstream output_file(output_name);

    string line = "";
    int line_number = 1;
    while (getline(input_file, line)) {
        output_file << line_number << " " << line << endl;
        ++line_number;
    }

    input_file.close();
    output_file.close();

    cout << "The file " << input_name
         << " opened and output written in the file "
         << output_name << "." << endl;

    return EXIT_SUCCESS;
}
