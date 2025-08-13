#pragma once
#include <vector>
#include "interfaces.hpp"
#include <initializer_list>
#include "enterTheMatrix.hpp"
#include <iostream>
#include "Matrix.hpp"
#include <stdexcept>
#include <algorithm>

template <typename T>
class Matrix;

template <typename T>
class Ilinear_combination;

template <typename T>
void trueFma(T *x, T *y, T *z);

template <typename T>
class Vector
{
private:
    int size;
    std::vector<T> data;

protected:
    std::vector<T> &getTrueData()
    {
        return (this->data);
    }
    
    std::vector<T> getData()
    {
        return (this->data);
    }

public:
    void setSize(int newSize)
    {
        if (newSize < 0)
            newSize = 0;
        this->data.resize(newSize, 0);
        if (this->size < newSize)
        {
            this->data.shrink_to_fit();
        }
        this->size = newSize;
    }

    void setSize(int newSize, T zero)
    {
        if (newSize < 0)
            newSize = 0;
        this->data.resize(newSize, zero);
        if (this->size < newSize)
        {
            this->data.shrink_to_fit();
        }
        this->size = newSize;
    }

    operator std::vector<T>() const
    {
        return this->data;
    }

    Vector(std::initializer_list<T> list)
    {
        this->size = list.size();
        data = {};
        for (T val : list)
        {
            data.push_back(val);
        }
    }

    Vector(std::vector<T> list)
    {
        this->size = list.size();
        data = {};
        for (T val : list)
        {
            data.push_back(val);
        }
    }

    template <typename P>
    Vector<T> *newVector(T elem)
    {
        if (std::is_same<T, Vector<P>>::value)
        {
            Vector<P> *temp = new Vector({elem});
            Vector<T> *ret = new Vector(temp);
            delete temp;
            return ret;
        }
        return new Vector({elem});
    }

    Vector<T> *newVector(T elem)
    {
        return new Vector({elem});
    }

    operator T() const
    {
        if (this->size)
            return this->data[0];
        return T(0);
    }

    Vector<T> &operator=(std::initializer_list<T> list)
    {
        this->size = list.size();
        data = {};
        for (T val : list)
        {
            data.push_back(val);
        }
        return *this;
    }

    Vector<T> &operator=(T value)
    {
        for (int i = 0; i < this->size; i++)
        {
            this->data[i] = value;
        }
        return *this;
    }

    void zero()
    {
        for (int i = 0; i < this->size; i++)
        {
            this->data[i] = 0;
        }
    }

    // Vector<T> &operator=(Vector<T> &tocopy)
    // {
    //     for(int i = 0; i < this->size ; i++)
    //     {
    //         this->data[i] = tocopy[i];
    //     }
    //     return *this;
    // }

    // Vector<T> &operator=(int value)
    // {
    //     for(int i = 0; i < this->size ; i++)
    //     {
    //         this->data[i] = value;
    //     }
    //     return *this;
    // }

    Vector()
    {
        this->size = 0;
        this->data = {};
    }

    // Vector(std::vector<T> from)
    // {
    //     this->size = from.size();
    //     this->data = from;
    // }

    Vector(Vector<T> &from)
    {
        this->size = from.getSize();
        this->data = std::vector<T>(from.getData());
    }

    // Vector(Vector<T> from)
    // {
    //     this->size = from->getSize();
    //     this->data = std::vector<T>(from->getData());
    // }

    void setTo(Vector<T> &tocopy)
    {
        if (this->size != tocopy.getSize())
            throw std::invalid_argument("set to");
        for (int i = 0; i < this->size; i++)
        {
            this->data[i] = tocopy[i];
        }
    }

    int getSize() const
    {
        return this->size;
    }

    void print() const
    {
        std::cout << "{";
        if (this->data.size())
        {
            for (int i = 0; i < this->data.size() - 1; i++)
            {
                std::cout << data[i] << ", ";
            }
            std::cout << data[this->data.size() - 1];
        }
        std::cout << "}";
    }

    void add(Vector &v)
    {
        if (this->size != v.getSize())
            return;
        std::vector<T> vData = v.getTrueData();
        if (this->size && isFmable<T>(this->data[0]))
        {
            for (int i = 0; i < this->data.size(); i++)
            {
                // Vector<T> *coef = Vector<T>::newVector(1);
                // trueFma<T>(&this->data[i], &vData[i], &(coef->getTrueData()[0]));
                int z = 1;
                trueFmaI<T>(&z, &vData[i], &this->data[i]);
            }
        }
        else
            for (int i = 0; i < this->data.size(); i++)
            {
                this->data[i] += vData[i];
            }
    }

    T dot(Vector &v)
    {
        if (this->size != v.getSize() || this->size == 0)
            throw std::invalid_argument("dot product");
        T retour = this->data[0] * v.data[0];
        // if (isFmable<T>(this->data[0]))
        // {
        //     for (int i = 1; i < this->data.size(); i++)
        //     {
        //         trueFma<T>(&this->data[i], &v.data[i], &this->data[i]);
        //     }
        // }
        // else
        for (int i = 1; i < this->size; i++)
            retour += this->data[i] * v.data[i];
        return retour;
    }

    void sub(Vector &v)
    {
        if (this->size != v.getSize())
            return;
        std::vector<T> vData = v.getTrueData();
        if (this->size && isFmable<T>(this->data[0]))
        {
            for (int i = 0; i < this->data.size(); i++)
            {
                // Vector<T> *coef = Vector<T>::newVector(1);
                // trueFma<T>(&this->data[i], &vData[i], &(coef->getTrueData()[0]));
                int z = -1;
                trueFmaI<T>(&z, &vData[i], &this->data[i]);
            }
        }
        else
            for (int i = 0; i < this->data.size(); i++)
            {
                this->data[i] -= vData[i];
            }
    }

    void scl(T a)
    {
        for (int i = 0; i < this->data.size(); i++)
        {
            this->data[i] *= a;
        }
    }

    const T &operator[](int index) const
    {
        if (index > this->size)
            throw std::invalid_argument("[]operator");
        return data[index];
    }

    T &operator[](int index)
    {
        if (index > this->size)
            throw std::invalid_argument("[]operator");
        return data[index];
    }

    Vector<T> &operator+=(Vector<T> &from)
    {
        this->add(from);
        return *this;
    }

    Vector<T> &operator+(Vector<T> &from)
    {
        this->add(from);
        return *this;
    }

    Vector<T> &operator-=(Vector<T> &from)
    {
        this->sub(from);
        return *this;
    }

    Vector<T> &operator-(Vector<T> &from)
    {
        this->sub(from);
        return *this;
    }

    Vector<T> &operator*=(T from)
    {
        this->scl(from);
        return *this;
    }

    Vector<T> &operator*(T from)
    {
        this->scl(from);
        return *this;
    }

    std::vector<T> toTab()
    {
        return this->data;
    }

    Matrix<T> *reshape(int dima, int dimb)
    {
        if (dima * dimb != this->size)
            return new Matrix<T>({{}});
        std::vector<Vector<T>> tab;
        for (int i = 0; i < dima; i++)
        {
            std::vector<T> temp({});
            temp.insert(temp.end(), this->data.begin() + i * dimb, this->data.begin() + i * dimb + dimb);
            tab.push_back(temp);
        }
        return new Matrix<T>(tab);
    }

    double norm_1()
    {
        double sum = 0;
        for (int i = 0; i < this->size; i++)
        {
            sum += std::max(this->data[i], -this->data[i]);
        }
        return sum;
    }

    double norm()
    {
        double sum = 0;
        for (int i = 0; i < this->size; i++)
        {
            sum += std::pow(this->data[i], 2);
        }
        return std::pow(sum, 0.5);
    }

    double norm_inf()
    {
        double sum = 0;
        for (int i = 0; i < this->size; i++)
        {
            sum = std::max(sum, std::max(this->data[i], -this->data[i]));
        }
        return sum;
    }
};

template <typename T>
std::ostream &operator<<(std::ostream &flux, Vector<T> const &toprint)
{
    toprint.print();
    return flux;
}