#include <iostream>

using namespace std;

int main()
{
    cout << "How many numbers would you like to have? ";
    int count =0;
    cin>>count;

    for (int i = 1 ; i <= count ; i++) {

        if (i % 3==0);
            cout <<"zip"<< endl;
    }


    return EXIT_SUCCESS;
}
