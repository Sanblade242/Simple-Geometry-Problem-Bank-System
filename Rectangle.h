#pragma once
#include <string>
#include "Shape.h"

class Rectangle : public Shape {
public:
    double len, wid;                   
    Rectangle(double l = 0, double w = 0) : len(l), wid(w) {}

    double calcc()          const override;  
    double calare()        const override;  
    std::string gettype()  const override;
    std::string describe() const override;
};

