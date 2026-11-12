#include <iostream>
#include <map>
#include <fstream>

int main()
{
    std::string input_file = "";

    std::cout << "Input file: ";
    std::cin >> input_file;
    std::ifstream input_obj(input_file);
    if(!input_obj){
        std::cout << "Error! The file " << input_file
                  <<" cannot be opened." << std::endl;
        return EXIT_FAILURE;
    }
    std::map<std::string, int> points;

    std::string row;
    int counter = 1;
    while (getline(input_obj, row)){

        std::string name = row.substr(0, row.find(":"));
        int point = stoi(row.substr(row.find(":")+1, row.size()));

        if(points.find(name) != points.end()){
            points.at(name) += point;
        } else {
            points.insert({name, point});
        }

        counter++;
    }

    input_obj.close();

    std::cout << "Final scores:" << std::endl;

    std::map<std::string, int>::iterator iter;
    iter = points.begin();
    while (iter != points.end()) {
        std::cout << iter->first << ": "
                << iter->second << std::endl;
        iter++;
    }

}
