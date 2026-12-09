#include "Square.h"
#include <iostream>
#include <sstream>
using namespace std;

double Square::calcc() const { return 4 * side; }
double Square::calare() const { return side * side; }
string  Square::gettype() const { return "正方形"; }

string Square::describe() const {
    ostringstream os;
    os << "正方形边长为：" << side;
    return os.str();
}


