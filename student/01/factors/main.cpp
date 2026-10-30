#include <iostream>

using namespace std;

int main()
{
    cout << "Enter a positive number: ";
    int tulo=0;
    cin >> tulo;

    if (tulo <= 0){
        cout << "Only positive numbers accepted" << endl;
        return 0;
    }
    int erotus = tulo;
    int jakaja =1;
    for (int i=1; i<tulo; i++){
        int jako= tulo/i;

        if(i*jako == tulo && i !=1){
            if((jako-i)<erotus && (jako-i)>=0){
                erotus = jako-i;
                jakaja = i;
            };
        }
    }
    cout << tulo << " = " << jakaja << " * "<< tulo/jakaja << endl;

    return EXIT_SUCCESS;
}
