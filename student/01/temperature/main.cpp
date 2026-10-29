#include <iostream>
#include <string>

using namespace std;

int main()
{
    int temperature= 0;
    cout << "Enter a temperature: ";

    cin>>temperature;

    float celsius = (temperature-32)/1.8;
    float farenheit=(temperature*1.8)+32;

    cout << temperature << " degrees Celsius is " << farenheit << " degrees Fahrenheit" << endl;
    cout << temperature << " degrees Fahrenheit is " << celsius << " degrees Celsius" << endl;

    return EXIT_SUCCESS;
}
