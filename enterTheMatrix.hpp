#pragma once

#include "interfaces.hpp"
#include "Matrix.hpp"
#include "Vector.hpp"
#include <cmath>

template <typename T>
bool isFmable(T &p)
{
    // try
    // {
    // 	int &Atest = reinterpret_cast<int &>(p);
    // 	Atest.~int();
    // 	return true;
    // }
    // catch (std::exception &e)
    // {
    // 	try
    // 	{
    // 		float &Btest = reinterpret_cast<float &>(p);
    // 		Btest.~float();
    // 		return true;
    // 	}
    // 	catch (std::exception &e)
    // 	{
    // 		try
    // 		{
    // 			double &Ctest = reinterpret_cast<double &>(p);
    // 			Ctest.~double();
    // 		    return true;
    // 		}
    // 		catch (std::exception &e)
    // 		{
    // 			return false;
    // 		}
    // 	}
    // }
    // std::cout<<"is fmable"<<std::endl;
    // std::cout << typeid(p).name() << std::endl;
    // std::cout << (std::is_same<long double,T>::value  || std::is_same<float,T>::value  || std::is_same<double,T>::value )<< std::endl;
    return (std::is_same<long double, T>::value || std::is_same<float, T>::value || std::is_same<double, T>::value);
}

template <typename T>
bool isFmable(T *p)
{
    long double *test;
    float *testf;
    double *testd;

    std::cout << "is fmable" << std::endl;
    std::cout << typeid(p).name() << std::endl;

    test = reinterpret_cast<long double *>(p);
    if (test != 0)
        return true;
    testf = reinterpret_cast<float *>(p);
    if (testf != 0)
        return true;
    testd = reinterpret_cast<double *>(p);
    if (testd != 0)
        return true;
    return false;
}

template <typename T>
T max(T u, T v)
{
    if (u > v)
        return u;
    return v;
}

template <typename T>
void trueFma(T *x, T *y, T *z)
{
    if (std::is_same<float, T>::value)
    {
        *z = fmaf((float)*x, (float)*y, (float)*z);
        // fmaf((float)*x, (float)*y,(float)*z);
        return;
    }
    if (std::is_same<double, T>::value)
    {
        *z = fma((double)*x, (double)*y, (double)*z);
        // fma((double)*x, (double)*y,(double)*z);
        return;
    }
    if (std::is_same<long double, T>::value)
    {
        *z = fma((long double)*x, (long double)*y, (long double)*z);
        // fma((long double)*x, (long double)*y,(long double)*z);
        return;
    }
    return;
}

template <typename T>
void trueFmaI(int *x, T *y, T *z)
{
    if (std::is_same<float, T>::value)
    {
        *z = fmaf((float)*x, (float)*y, (float)*z);
        return;
    }
    if (std::is_same<double, T>::value)
    {
        *z = fma((double)*x, (double)*y, (double)*z);
        return;
    }
    if (std::is_same<long double, T>::value)
    {
        *z = fma((long double)*x, (long double)*y, (long double)*z);
        return;
    }
    return;
}

template <typename T>
Vector<T> linear_combination(std::initializer_list<Vector<T>> u, std::initializer_list<T> coefs)
{
    Vector<T> retour({});
    if (!u.size() || !coefs.size() || u.size() != coefs.size())
        return retour;
    // std::cout << "hello" << u.size() << std::endl;
    retour.setSize((*u.begin()).getSize());
    auto it_vec = u.begin();
    auto it_coef = coefs.begin();
    for (; it_vec != u.end() && it_coef != coefs.end(); it_coef++, it_vec++)
    {
        Vector<T> temp = *it_vec;
        retour += temp *= *it_coef;
    }
    return retour;
}

template <typename T>
T lerp(T u, T v, double t)
{
    if (t < 0)
        t = 0;
    else if (t > 1)
        t = 1;
    // if(isFmable(u))
    // {
    //     T retour = u;
    //     retour = 0;
    //     retour = fma(retour, u, 1 - t);
    //     retour = fma(retour, v , t);
    //     return retour;
    // }
    return (u * (1 - t)) + (v * t);
}

template <typename T>
double angle_cos(Vector<T> u, Vector<T> v)
{
    T top = u.dot(v);
    double bot = u.norm() * v.norm();
    return top / bot;
}

template <typename T>
Vector<T> *cross_product(Vector<T> u, Vector<T> v)
{
    if (u.getSize() != 3 || v.getSize() != 3)
        throw std::invalid_argument("cross product");
    return new Vector<T>({u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]});
}