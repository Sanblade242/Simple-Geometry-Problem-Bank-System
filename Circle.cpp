#include "Circle.h"
#include <iostream>
#include <sstream>
#include <cmath>
using namespace std;

static const double PI = 3.14;

double Circle::calcc() const { return floor(2 * PI * r + 0.5); }
double Circle::calare() const { return floor(PI * r * r + 0.5); }
string  Circle::gettype() const { return "Ô²ÐÎ"; }
string Circle::describe() const {
    ostringstream os;
    os << "Ô²ÐÎ°ë¾¶Îª£º" << r;
    return os.str();
}

