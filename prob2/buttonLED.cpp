#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ifstream button;
    ofstream led;
    string value;

    while(true) {
        button.open("/sys/class/gpio/gpio46/value");
        button >> value;
        button.close();

        led.open("/sys/class/gpio/gpio60/value");

        if(value == "1") {
            led << "1";  // turn LED ON
        } else {
            led << "0";  // turn LED OFF
        }

        led.close();
    }

    return 0;
}
