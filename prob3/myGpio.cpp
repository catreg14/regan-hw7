#include "myGpio.h"
#include <iostream>
#include <unistd.h>

MYGPIO::MYGPIO(int number) {
    this->number = number;
    this->name = "gpio" + to_string(number);
    this->path = "/sys/class/gpio/" + name + "/";

    // export gpio
    ofstream fs;
    fs.open("/sys/class/gpio/export");
    fs << number;
    fs.close();
}

int MYGPIO::getNumber() {
    return this->number;
}

void MYGPIO::write(string path, string filename, string value) {
    ofstream fs;
    fs.open(path + filename);
    fs << value;
    fs.close();
}

void MYGPIO::write(string path, string filename, int value) {
    ofstream fs;
    fs.open(path + filename);
    fs << value;
    fs.close();
}

string MYGPIO::read(string path, string filename) {
    ifstream fs;
    string value;
    fs.open(path + filename);
    fs >> value;
    fs.close();
    return value;
}

void MYGPIO::setDirection(int dir) {
    if(dir == 0)
        write(path, "direction", "in");
    else
        write(path, "direction", "out");
}

string MYGPIO::getDirection() {
    return read(path, "direction");
}

void MYGPIO::setValue(int val) {
    write(path, "value", val);
}

int MYGPIO::getValue() {
    string val = read(path, "value");

    // 🚨 FIX FOR YOUR CRASH
    if(val == "0" || val == "1")
        return stoi(val);

    return 0;  // fallback safety
}

void MYGPIO::toggleOutput() {
    int val = getValue();
    setValue(!val);
}

void MYGPIO::toggleOutputNumberOfTimes(int n, int delay) {
    for(int i = 0; i < n; i++) {
        toggleOutput();
        usleep(delay * 1000);
    }
}

MYGPIO::~MYGPIO() {
    ofstream fs;
    fs.open("/sys/class/gpio/unexport");
    fs << number;
    fs.close();
}
