#include <iostream>
#include <cstdlib>

using namespace std;

unsigned long int factorial(unsigned long int n)
{
    unsigned long int result=1;
    for (unsigned long int i=2; i<=n; ++i) {
        result *=i;

    }
    return result;
}
unsigned long int number_of_rows(unsigned long int total, unsigned long int drawn)
{
    return factorial(total) / (factorial(total-drawn)* factorial(drawn));

}

int main()
{
    int total =0;
    int drawn=0;

    cout << "Enter the total number of lottery balls: ";
    cin >> total;
    cout << "Enter the number of drawn balls: ";
    cin >> drawn;

    if (total <= 0 or drawn <= 0) {
        cout << "The number of balls must be a positive number." << endl;
        return EXIT_FAILURE;

    }

    if (drawn > total) {
        cout << "The maximum number of drawn balls is the total amount of balls." << endl;
        return EXIT_FAILURE;
    }
    cout << "The probability of guessing all " << drawn
         << " balls correctly is 1/" <<number_of_rows(total,drawn)<< endl;

    return EXIT_SUCCESS;
}
