#pragma once
#include <string>
#include "Shape.h"

class Trapezoid : public Shape {
    double top, bottom, height;        // ÉÏµ×¡¢ÏÂµ×¡¢¸ß
public:
    Trapezoid(double t = 0, double b = 0, double h = 0)
        : top(t), bottom(b), height(h) {
    }

    double calcc()          const override;   
    double calare()        const override;   
    std::string gettype()  const override;
    std::string describe() const override;
};

