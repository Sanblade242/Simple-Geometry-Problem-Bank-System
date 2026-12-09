#include "Rectangle.h"
#include <iostream>
#include <sstream>
#include <cmath>
using namespace std;

double Rectangle::calare() const {
    return floor(len * wid + 0.5);          
}

double Rectangle::calcc() const {
    return floor(2 * (len + wid) + 0.5);
}
    string Rectangle::gettype() const { return "长方形"; }

string Rectangle::describe() const {
    ostringstream os;
    os << "长方形长为：" << len << "，宽为：" << wid;
    return os.str();
}
