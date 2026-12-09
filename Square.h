#pragma once
#include <string>
#include "Shape.h"

class Square : public Shape {
    double side;
public:
    Square(double s = 0) : side(s) {}

    double calcc() const override;
    double calare() const override; 
    std::string gettype() const override;
    std::string describe() const override;
};
