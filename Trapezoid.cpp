#include "Trapezoid.h"
#include <iostream>
#include <sstream>
#include <cmath>
using namespace std;

double Trapezoid::calare() const {
    double s = (top + bottom) * height / 2.0;
    return floor(s + 0.5);              
}

double Trapezoid::calcc() const {
    double half = (bottom - top) / 2.0;           
    double leg = sqrt(half * half + height * height);   
    return floor(top + bottom + 2 * leg + 0.5);    
}

string Trapezoid::gettype() const { return "等腰梯形"; }

string Trapezoid::describe() const {
    ostringstream os;
    os << "梯形上底为：" << top << "，下底为：" << bottom
        << "，高为：" << height ;
    return os.str();
}
