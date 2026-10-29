#include <iostream>

using namespace std;

int main()
{
    cout << "How many numbers would you like to have? ";
    int count =0;
    cin>>count;

    for (int i = 1 ; i <= count ; i++) {

        if (i % 3==0){
            cout <<"zip"<< endl;
        } else if (i% 3==0 && i % 7==0){
            cout <<"zip boing"<< endl;
        } else if (i % 7==0){
            cout <<"boing"<< endl;
        }
        else {
            cout <<i<<endl;
        }

    }

    return EXIT_SUCCESS;
}
