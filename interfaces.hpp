#pragma once

// #include "Vector.hpp"

template <typename T>
class Vector;

template <typename T>
class Ilinear_combination
{
    public:
        virtual ~Ilinear_combination(){};
        virtual void linear_combination(std::initializer_list<Vector<T>> u, std::initializer_list<T> coefs) = 0;
};

class FMable
{
    public:
        virtual ~FMable(){};
        virtual void fma();
};