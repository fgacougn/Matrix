#pragma once
#include <vector>
#include <initializer_list>
#include <iostream>
#include "Vector.hpp"
#include "interfaces.hpp"

template <typename T>
class Vector;

template <typename T>
class Matrix
{
    // friend class Vector<T>;

private:
    std::vector<int> shape;
    Vector<Vector<T>> matrix;
    T ideterminant;
    int irank;
    bool has_determinant = false;

    void setSize(int a, int b)
    {
        if (a < 0)
            a = 0;
        if (b < 0)
            b = 0;

        this->matrix.setSize(a, Vector<T>({0}));
        if (shape.size() == 0)
        {
            shape.push_back(a);
            shape.push_back(b);
        }
        else
        {
            shape[0] = a;
            shape[1] = b;
        }
        for (int i = 0; i < a; i++)
            this->matrix[i].setSize(b);
        has_determinant = false;
    }

    std::vector<int> getShape() const
    {
        return this->shape;
    }

    std::vector<int> &getShape()
    {
        return this->shape;
    }

    Vector<Vector<T>> getMatrix() const
    {
        return this->matrix;
    }

    Vector<Vector<T>> &getMatrix()
    {
        return this->matrix;
    }

public:
    Matrix<T> &operator=(std::initializer_list<Vector<T>> list)
    {
        // std::cout << "hello" << shape.size() << std::endl;
        if (list.size() == 0)
        {
            this->setSize(0, 0);
            this->matrix = {{}};
            return;
        }
        int size = list.begin()->getSize();
        for (Vector<T> val : list)
        {
            if (val.getSize() != size)
            {
                this->setSize(0, 0);
                this->matrix = {{}};
                return;
            }
        }
        this->setSize(list.size(), list.begin()->getSize());
        matrix = Vector<Vector<T>>(list);
        // for (std::vector<T> val : list)
        // {
        //     this->matrix.push_back(val);
        // }

        has_determinant = false;
    }

    ~Matrix()
    {
    }

    // Vector<Vector<T>> &getMatrix()
    // {
    //     return this->matrix;
    // }

    Matrix(std::vector<Vector<T>> from)
    {
        if (from.size() == 0)
        {
            this->setSize(0, 0);
            this->matrix = {{}};
            return;
        }
        int size = from[0].getSize();
        for (std::vector<T> val : from)
        {
            if (val.size() != size)
            {
                this->shape[0] = 0;
                this->shape[1] = 0;
                this->matrix = {{}};
                return;
            }
        }
        this->setSize(from.size(), from.begin()->getSize());
        matrix = Vector<Vector<T>>(from);

        has_determinant = false;
    }

    Matrix(std::initializer_list<Vector<T>> list)
    {
        // std::cout << "hello" << shape.size() << std::endl;
        if (list.size() == 0)
        {
            this->setSize(0, 0);
            this->matrix = {{}};
            return;
        }
        int size = list.begin()->getSize();
        for (std::vector<T> val : list)
        {
            if (val.size() != size)
            {
                this->setSize(0, 0);
                this->matrix = {{}};
                return;
            }
        }
        this->setSize(list.size(), list.begin()->getSize());
        matrix = Vector<Vector<T>>(list);
        // for (std::vector<T> val : list)
        // {
        //     this->matrix.push_back(val);
        // }
        has_determinant = false;
    }

    Matrix(std::initializer_list<std::initializer_list<T>> list)
    {
        std::vector<Vector<T>> rows;
        for (const Vector<T> &row : list)
        {
            rows.emplace_back(row); // Calls Vector<T>(std::initializer_list<T>)
        }
        // Assuming you already have a constructor that takes vector<Vector<T>>
        *this = Matrix(rows);
        has_determinant = false;
    }

    Matrix(const Matrix<T> &from)
    {
        this->shape = from.getShape();
        this->matrix = from.getMatrix();
        has_determinant = false;
    }

    Matrix()
    {
        this->shape[0] = 0;
        this->shape[1] = 0;
        this->matrix = {{}};
        has_determinant = false;
    }

    // std::vector<int> getShape()
    // {
    //     return this->shape;
    // }

    bool isSquare()
    {
        if (this->shape[0] == this->shape[1])
            return true;
        return false;
    }

    void print() const
    {
        std::cout << "{";
        for (int i = 0; i < this->matrix.getSize() - 1; i++)
        {
            std::cout << matrix[i] << ",\n";
        }
        if (this->matrix.getSize() > 0)
            std::cout << matrix[this->matrix.getSize() - 1];
        std::cout << "}";
    }

    void print()
    {
        std::cout << "{";
        for (int i = 0; i < this->matrix.getSize() - 1; i++)
        {
            std::cout << "/";
            std::cout << matrix[i] << ",\n ";
        }
        if (this->matrix.getSize() > 0)
            std::cout << matrix[this->matrix.getSize() - 1];
        std::cout << "}";
    }

    // Vector<T> reshape();
    void add(Matrix<T> &v)
    {
        if (v.getShape() != this->getShape())
            return;
        Vector<Vector<T>> &m = v.getMatrix();
        this->matrix.add(m);
        has_determinant = false;
    }

    void sub(Matrix<T> &v)
    {
        if (v.getShape() != this->getShape())
            return;
        Vector<Vector<T>> &m = v.getMatrix();
        this->matrix.sub(m);
        has_determinant = false;
    }

    void scl(T a)
    {
        for (int i = 0; i < this->shape[0]; i++)
        {
            this->matrix[i].scl(a);
        }
        has_determinant = false;
    }

    Vector<T> *reshape()
    {
        if (this->shape[0] == 0)
            return new Vector<T>({});
        std::vector<T> tab = matrix[0].toTab(), tab2;
        for (int i = 1; i < this->shape[0]; i++)
        {
            tab2 = matrix[i].toTab();
            tab.insert(tab.end(), tab2.begin(), tab2.end());
        }
        return new Vector<T>(tab);
    }

    Matrix<T> &operator=(T value)
    {
        for (int i = 0; i < this->shape[0]; i++)
        {
            this->matrix[i] = value;
        }
        has_determinant = false;
        return *this;
    }

    const Vector<T> &operator[](int index) const
    {
        return this->matrix[index];
    }

    Vector<T> &operator[](int index)
    {
        return this->matrix[index];
    }

    Matrix<T> &operator+=(Matrix<T> &from)
    {
        this->add(from);
        return *this;
    }

    Matrix<T> &operator+(Matrix<T> &from)
    {
        this->add(from);
        return *this;
    }

    Matrix<T> &operator-=(Matrix<T> &from)
    {
        this->sub(from);
        return *this;
    }

    Matrix<T> &operator-(Matrix<T> &from)
    {
        this->sub(from);
        return *this;
    }

    Matrix<T> &operator*=(T from)
    {
        this->scl(from);
        return *this;
    }

    Matrix<T> &operator*(T from)
    {
        this->scl(from);
        return *this;
    }

    Vector<T> *mul_vec(Vector<T> &from)
    {
        if (this->shape[1] != from.getSize())
            throw std::invalid_argument("multiplication vectorielle");
        Vector<T> *retour;
        retour = new Vector<T>({0});
        retour->setSize(this->shape[0]);
        for (int i = 0; i < this->shape[0]; i++)
        {
            for (int j = 0; j < from.getSize(); j++)
            {
                trueFma<T>(&(this->matrix[i][j]), &(from[j]), &((*retour)[i]));
            }
        }
        return retour;
    }

    Matrix<T> *mul_mat(Matrix<T> &from)
    {
        if (this->shape[1] != from.getShape()[0])
            throw std::invalid_argument("multiplication matricielle");
        Matrix<T> *retour;
        retour = new Matrix<T>({{0}});
        retour->setSize(this->shape[0], from.getShape()[1]);
        for (int i = 0; i < this->shape[0]; i++)
        {
            for (int j = 0; j < this->shape[1]; j++)
            {
                for (int k = 0; k < from.getShape()[1]; k++)
                {
                    T a, b, c;
                    a = this->matrix[i][j];
                    b = from[j][k];
                    c = (*retour)[i][k];
                    trueFma<T>(&(this->matrix[i][j]), &(from[j][k]), &((*retour)[i][k]));
                }
            }
        }
        return retour;
    }

    T trace()
    {
        if (!this->isSquare())
            throw std::invalid_argument("trace");
        T sum = 0;
        for (int i = 0; i < this->shape[0]; i++)
            sum += matrix[i][i];
        return sum;
    }

    Matrix<T> *transpose()
    {
        Matrix<T> *retour;
        retour = new Matrix<T>({{0}});
        retour->setSize(this->shape[1], this->shape[0]);
        for (int i = 0; i < this->shape[0]; i++)
        {
            for (int j = 0; j < this->shape[1]; j++)
            {
                (*retour)[j][i] = (this->matrix)[i][j];
            }
        }
        return retour;
    }

    void copyData(Matrix<T> *tocopy)
    {
        this->setSize(tocopy->shape[0], tocopy->shape[1]);
        for (int i = 0; i < tocopy->shape[0]; i++)
            for (int j = 0; j < tocopy->shape[1]; j++)
            {
                (*this)[i][j] = (*tocopy)[i][j];
            }
        has_determinant = false;
    }

    Matrix<T> *row_echelon()
    {
        T determinant = T(1);
        int pivotage = 0;
        Matrix<T> *retour;
        retour = new Matrix<T>({{0}});
        retour->copyData(this);
        Vector<T> temp({0});
        temp.setSize(this->shape[1]);
        int line = -1, index;
        T dmax;
        for (int column = 0; column < this->shape[1] && line + 1 < this->shape[0]; column++)
        {
            // std::cout << "line " << line << "/column " << column << std::endl;
            index = line + 1;
            dmax = this->matrix[index][column];
            for (int i = index + 1; i < this->shape[0]; i++)
            {
                if (max((*retour)[i][column], -(*retour)[i][column]) > dmax)
                {
                    dmax = max((*retour)[i][column], -(*retour)[i][column]);
                    index = i;
                }
                // std::cout << dmax << " zero ++ " << (*retour)[index][column] << std::endl;
            }
            // std::cout << "dmax " << dmax << std::endl;
            // std::cout << *retour << std::endl;
            determinant *= (*retour)[index][column];
            if ((*retour)[index][column])
            {
                line += 1;
                // std::cout << dmax << " zero ?? " << (*retour)[index][column] << std::endl;
                (*retour)[index] *= 1 / (*retour)[index][column];
                if (index != line && line < this->shape[0])
                {
                    pivotage++;
                    temp.zero();
                    temp = (*retour)[index];
                    // std::cout << "//" << temp << std::endl;
                    (*retour)[index].setTo((*retour)[line]);
                    (*retour)[line].setTo(temp);
                    // this->matrix[line] = this->matrix[index];
                }
                for (int i = 0; i < this->shape[0]; i++)
                {
                    if (i != line)
                    {
                        // std::cout << (*retour)[i] << " moins " << (*retour)[i][column] << " fois " << (*retour)[line] << " = ";
                        temp.zero();
                        temp += (*retour)[line];
                        (*retour)[i] -= temp * (*retour)[i][column];
                        // std::cout << (*retour)[i] << std::endl;
                    }
                }
            }
        }
        this->irank = line + 1;
        this->has_determinant = true;
        this->ideterminant = determinant * (pivotage % 2 ? -1 : 1);
        return retour;
    }

    T determinant()
    {
        if (!this->isSquare())
            throw std::invalid_argument("determinant");
        if (!this->has_determinant)
            delete this->row_echelon();
        return this->ideterminant;
    };

    Matrix<T> *identite()
    {
        if (!this->isSquare())
            throw std::invalid_argument("identite");
        Matrix<T> *retour;
        retour = new Matrix<T>({{0}});
        retour->setSize(this->shape[1], this->shape[0]);
        for (int i = 0; i < retour->shape[0]; i++)
            (*retour)[i][i] = 1;
        return retour;
    }

    Matrix<T> *gauss_Inverse()
    {
        Matrix<T> *identite = this->identite();
        Matrix<T> *retour;
        T coef;
        retour = new Matrix<T>({{0}});
        retour->copyData(this);
        Vector<T> temp({0});
        temp.setSize(this->shape[1]);
        Vector<T> temp2({0});
        temp2.setSize(this->shape[1]);
        int line = -1, index;
        T dmax;
        for (int column = 0; column < this->shape[1] && line + 1 < this->shape[0]; column++)
        {
            index = line + 1;
            dmax = this->matrix[index][column];
            for (int i = index + 1; i < this->shape[0]; i++)
            {
                if (max((*retour)[i][column], -(*retour)[i][column]) > dmax)
                {
                    dmax = max((*retour)[i][column], -(*retour)[i][column]);
                    index = i;
                }
            }
            if ((*retour)[index][column])
            {
                line += 1;
                coef = (*retour)[index][column];
                (*retour)[index] *= 1 / coef;
                (*identite)[index] *= 1 / coef;
                if (index != line && line < this->shape[0])
                {
                    temp.zero();
                    temp = (*retour)[index];
                    temp2.zero();
                    temp2 = (*identite)[index];
                    (*retour)[index].setTo((*retour)[line]);
                    (*retour)[line].setTo(temp);
                    (*identite)[index].setTo((*identite)[line]);
                    (*identite)[line].setTo(temp2);
                }
                for (int i = 0; i < this->shape[0]; i++)
                {
                    if (i != line)
                    {
                        temp.zero();
                        temp += (*retour)[line];
                        temp2.zero();
                        temp2 += (*identite)[line];
                        coef = (*retour)[i][column];
                        (*retour)[i] -= temp * coef;
                        (*identite)[i] -= temp2 * coef;
                    }
                }
            }
            else
            {
                delete retour;
                delete identite;
                return 0;
            }
        }
        // bool perfection = false;
        // while (!perfection)
        // {
        //     perfection = true;
            for (int i = 0; i < retour->shape[0]; i++)
            {
                for (int j = i + 1; j < retour->shape[1]; j++)
                {
                    if ((*retour)[i][j])
                    {
                        // perfection = false;
                        temp.zero();
                        temp += (*retour)[j];
                        temp2.zero();
                        temp2 += (*identite)[j];
                        coef = (*retour)[i][j];
                        (*retour)[i] -= temp * coef;
                        (*identite)[i] -= temp2 * coef;
                    }
                }
            }
        // }
        delete retour;
        return identite;
    }

    Matrix<T> *inverse()
    {
        if (!this->isSquare())
            throw std::invalid_argument("inverse");
        if (!this->has_determinant)
            return this->gauss_Inverse();
        else if (!this->ideterminant)
            return 0;
        Matrix<T> *retour;
        retour = new Matrix<T>({{0}});
        retour->setSize(this->shape[1], this->shape[0]);
        return retour;
    }

    int rank()
    {
        if (!this->has_determinant)
            delete this->row_echelon();
        return this->irank;
    }
};

template <typename T>
std::ostream &operator<<(std::ostream &flux, Matrix<T> const &toprint)
{
    toprint.print();
    return flux;
}