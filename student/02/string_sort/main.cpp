#include <iostream>
#include <vector>

#ifndef RECURSIVE_FUNC_SORT
#define RECURSIVE_FUNC_SORT
#endif

#ifndef RECURSIVE_FUNC_IOS
#define RECURSIVE_FUNC_IOS
#endif

using namespace std;

// Returns the index of the smallest character in the given string s.
// The parameter current_ind holds the current index of the string,
// and result_ind holds the index of the smallest characters so far
// (until the current_ind).
string::size_type index_of_smallest(const string& s,
                                    string::size_type current_ind = 0,
                                    string::size_type result_ind = 0)
{
    // -------------------------------------------------------------------------
    // This macro definition is needed for the unit testing of your solution, so 
    // don't touch it!
       RECURSIVE_FUNC_IOS
    // Write your solution below, please.
    // -------------------------------------------------------------------------
    if (current_ind>= s.length()){
           return result_ind;
       }

    if (s.at(current_ind)<s.at(result_ind)){
        result_ind = current_ind;
    }

    return index_of_smallest(s, current_ind +1, result_ind);

}

void swap(string& s,unsigned int ind1, unsigned int ind2)
{
    char temp =s.at(ind1);
    s.at(ind1) = s.at(ind2);
    s.at(ind2) = temp;
}
// Sorts the given string s based on the ASCII codes of the characters.
// The parameter current_ind holds the end index of the sorted substring so far.
void sort(string& s, string::size_type current_ind = 0)
{
    // -------------------------------------------------------------------------
    // This macro definition is needed for the unit testing of your solution, so 
    // don't touch it!
       RECURSIVE_FUNC_SORT
    // Write your solution below, please.
    // -------------------------------------------------------------------------
    if ( current_ind + 1 >= s.length() ) {
           return;
    }
    swap(s, current_ind, index_of_smallest(s, current_ind, current_ind));

    sort(s, current_ind + 1);
}

#ifndef UNIT_TESTS
// Main function asks input, calls other functions, and prints results.
int main()
{
    cout << "Enter a string: ";
    string input_str = "";
    cin >> input_str;
    cout << "Index of smallest character: " << index_of_smallest(input_str)
         << endl;
    sort(input_str);
    cout << "Sorted string: " << input_str << endl;
    return EXIT_SUCCESS;
}
#endif

