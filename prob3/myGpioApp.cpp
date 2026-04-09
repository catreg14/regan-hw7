/*
Description: Demonstrates MYGPIO class
Args: none
Example: ./myGpioApp
*/

#include "myGpio.h"
#include <iostream>
#include <unistd.h>

int main() {

    // p9.12 = 60
    MYGPIO led(60);

    // p8.16 = 46
    MYGPIO button(46);

    led.setDirection(1);    // output
    button.setDirection(0); // input

    // set HIGH
    led.setValue(1);
    std::cout << "LED HIGH: " << led.getValue() << std::endl;

    sleep(3);

    // set LOW
    led.setValue(0);
    std::cout << "LED LOW: " << led.getValue() << std::endl;

    // read button
    std::cout << "Button value: " << button.getValue() << std::endl;

    return 0;
}
