#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
#include <cmath>
#define CHECK(x) do { if(!(x)) throw std::runtime_error(std::string(__FILE__)+":"+std::to_string(__LINE__)+" " #x); } while(false)
inline void near(double a,double b,double e=1e-6) { CHECK(std::abs(a-b)<=e); }
