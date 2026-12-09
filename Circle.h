#pragma once
#include <string>
#include "Shape.h"

class Circle : public Shape {
    double r;
public:
    explicit Circle(double radius = 0) : r(radius) {}

    double calcc()         const override;
    double calare()        const override;
    std::string gettype()  const override;
    std::string describe() const override;
};

