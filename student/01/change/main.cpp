#include <iostream>

using namespace std;

int main()
{
    int price =0;
    int paid =0;

    cout << "Purchase price: ";
    cin >> price;
    cout << "Paid amount of money: ";
    cin >> paid;

    int change = paid - price;

    if (change <= 0){
        cout << "No change" << endl;
        return 0;

    }

    cout << "Offer change:" << endl;
    int tens = change /10;
    change = change %10;

    int fives = change/5;
    change= change % 5;

    int twos = change /2;
    int ones = change % 2;

    if (tens > 0){
        cout << tens << " ten-euro notes"<< endl;
    }
    if (fives >0){
        cout << fives << " five-euro notes" << endl;
    }
    if (twos >0){
        cout << twos << " two-euro coins" << endl;
    }
    if  (ones >0){
        cout<< ones<< " one-euro coins" << endl;
    }
    return 0;
}
