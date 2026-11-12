#include <cstdlib>
#include <iostream>
#include <vector>


// Prints the elements in the parameter vector ints.
void print_integers(const std::vector< int >& ints)
{
    for(auto elem : ints) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

// Reads as many integers as the parameter count indicates
// and stores them into the parameter vector ints.
void read_integers(std::vector< int >& ints, int count)
{
    int new_integer = 0;
    for(int i = 0; i < count; ++i) {
        std::cin >> new_integer;
        // TODO: Implement your solution here
        ints.push_back(new_integer);
    }
}

// TODO: Implement your solution here
bool is_ordered_non_strict_ascending(const std::vector<int>& ints){
    int last_integer = ints.at(0);
    for (std::size_t i = 1; i < ints.size(); ++i){
        if (ints.at(i) < last_integer){
           return false;
        }

        last_integer = ints.at(i);
    }
    return true;
}

bool is_arithmetic_series(std::vector<int>& ints){
    int diff;
    for (std::size_t i = 1; i < ints.size(); ++i){
        if (i == 1){
            diff = ints.at(i)-ints.at(i-1);
            continue;
        }
        if(ints.at(i)-ints.at(i-1) != diff){
            return false;
        }
        diff = ints.at(i)-ints.at(i-1);
    }
    return true;
}

bool is_geometric_series(std::vector<int>& ints){
    int multiplier;
    for (std::size_t i = 1; i < ints.size(); ++i){
        if(ints.at(i) == 0){return false;}
        if (i == 1){
            multiplier = ints.at(i)/ints.at(i-1);
            continue;
        }
        if(ints.at(i)/ints.at(i-1) != multiplier){
            return false;
        }
        multiplier = ints.at(i)/ints.at(i-1);
    }
    return true;
}

void triple_integers(std::vector<int>& ints){
    for (std::size_t i = 0; i < ints.size(); ++i){
       ints.at(i) = 3*ints.at(i);
    }
}

bool same_values(const std::vector<int>& ints){

    int start_integer = ints.at(0);
    std::size_t counter = 1;
    while (counter < ints.size()){
        if (ints.at(counter) != start_integer){
            return false;
        }
        ++counter;
    }
    return true;
}



int main()
{
    std::cout << "How many integers are there? ";
    int how_many = 0;
    std::cin >> how_many;

    if(how_many <= 0) {
        return EXIT_FAILURE;
    }

    std::cout << "Enter the integers: ";
    std::vector<int> integers;
    read_integers(integers, how_many);

    if(same_values(integers)) {
        std::cout << "All the integers are the same" << std::endl;
    } else {
        std::cout << "All the integers are not the same" << std::endl;
    }

    if(is_ordered_non_strict_ascending(integers)) {
        std::cout << "The integers are in a non-strict ascending order" << std::endl;
    } else {
        std::cout << "The integers are not in a non-strict ascending order" << std::endl;
    }

    if(is_arithmetic_series(integers)) {
        std::cout << "The integers form an arithmetic series" << std::endl;
    } else {
        std::cout << "The integers do not form an arithmetic series" << std::endl;
    }

    if(is_geometric_series(integers)) {
        std::cout << "The integers form a geometric series" << std::endl;
    } else {
        std::cout << "The integers do not form a geometric series" << std::endl;
    }

    triple_integers(integers);
    std::cout << "Tripled values: ";
    print_integers(integers);

    return EXIT_SUCCESS;
}

