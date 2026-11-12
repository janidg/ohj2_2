#include <iostream>
#include <map>
#include <fstream>
#include <set>
#include <sstream>
#include <vector>

void read_file(std::ifstream& input_obj, std::map<std::string, std::set<int>>& wordcounts);

void print_results(std::map<std::string, std::set<int>>& wordcounts);

struct testi {

};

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
    std::map<std::string, std::set<int>> wordcounts;

    read_file(input_obj, wordcounts);

    input_obj.close();

    print_results(wordcounts);


}


void read_file(std::ifstream& input_obj, std::map<std::string, std::set<int>>& wordcounts){
    std::string row;
    std::string word;
    std::istringstream iss;

    int counter = 1;
    while (getline(input_obj, row)){

        iss.clear();
        iss.str(row);

        while (iss.good()){
            iss >> word;

            if (wordcounts.find(word) != wordcounts.end()){
                wordcounts.at(word).insert(counter);
            } else {
                wordcounts.insert({ word, { counter }} );
            }

        }

        counter++;
    }
    return;
}


void print_results(std::map<std::string, std::set<int>>& wordcounts){

    std::map<std::string, std::set<int>>::iterator iter;
    iter = wordcounts.begin();
    while (iter != wordcounts.end()) {

        std::cout << iter->first << " " << iter->second.size()
                  << ": ";
        for (int row_num : iter->second){
            std::cout << row_num;

            if (iter->second.find(row_num) != --iter->second.end()){
                std::cout << ", ";
            }
        }

        std::cout << std::endl;
        iter++;
    }
}
