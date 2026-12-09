#pragma once
#include<string>
using namespace std;

class Shape
{
public:
	virtual double calcc()const =0;
	virtual double calare()const =0;
	virtual string gettype()const =0;
	virtual ~Shape() = default;
	virtual string describe() const = 0;

};

