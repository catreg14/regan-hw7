#include <fstream>
using namespace std;

int main() {
    ofstream fs;
    fs.open("/sys/class/gpio/gpio60/value");
    fs << "0";
    fs.close();
    return 0;
}
