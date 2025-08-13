#include <iostream>
#include <vector>
#include <complex>
#include "Matrix.hpp"
#include "Vector.hpp"
#include "enterTheMatrix.hpp"
#include <complex>

using namespace std;

int main()
{

    cout << "====================== Exercise 00 ======================" << endl;
    try
    {
        {

            Vector<double> *v1 = new Vector<double>({1., 1.});
            Vector<double> v2({1., 1.});
            v2.add(v2);
            Vector<double> v3 = {1., 1., 1., 1.};
            v3.sub(v3);
            v1->scl(3);

            std::cout << *v1 << std::endl;
            std::cout << v2 << std::endl;
            std::cout << v3 << std::endl;
            delete (v1);
            // Matrix<double> *m1 = v3.reshape(2,2);
            Matrix<double> m2({{1, 1.}});
            m2.add(m2);
            Matrix<double> m3 = {{1., 2., 3., 4.}, {5., 6., 7., 8.}};
            m3.sub(m3);
            // m1->scl(3);

            // std::cout << *m1 << std::endl;
            std::cout << m2 << std::endl;
            std::cout << m3 << std::endl;
            // delete(m1);

            Vector<double> *v4 = m3.reshape();
            Matrix<double> *m4 = v4->reshape(4, 2);
            std::cout << *v4 << std::endl;
            std::cout << *m4 << std::endl;
            delete (v4);
            delete (m4); /* code */
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }
    cout << "====================== Exercise 01 ======================" << endl;
    try
    {
        Vector<double> e1({1., 0., 0.});
        Vector<double> e2({0., 1., 0.});
        Vector<double> e3({0., 0., 1.});
        Vector<double> v1({1., 2., 3.});
        Vector<double> v2({0., 10., -100.});
        std::cout << linear_combination<double>({e1, e2, e3}, {10., -2., 0.5}) << std::endl;
        // {10.}
        // {-2.}
        // {0.5}
        std::cout << linear_combination<double>({v1, v2}, {10., -2.}) << std::endl;
        // {10.}
        // {0.}
        // {230.}
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 02 ======================" << endl;
    try
    {
        std::cout << lerp<double>(0., 1., 0.) << std::endl;
        // 0.0
        std::cout << lerp<double>(0., 1., 1.) << std::endl;
        // 1.0
        std::cout << lerp<double>(0., 1., 0.5) << std::endl;
        // 0.5
        std::cout << lerp<double>(21., 42., 0.3) << std::endl;
        // 27.3
        std::cout << lerp<Vector<double>>(Vector<double>({2., 1.}), Vector<double>({4., 2.}), 0.3) << std::endl;
        // {2.6}
        // {1.3}
        std::cout << lerp<Matrix<double>>(Matrix<double>({{2., 1.}, {3., 4.}}), Matrix<double>({{20., 10.}, {30., 40.}}), 0.5) << std::endl;
        // {11., 5.5}
        // {16.5, 22.}
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 03 ======================" << endl;
    try
    {
        Vector<double> u({0., 0.});
        Vector<double> v({1., 1.});
        std::cout << u.dot(v) << std::endl;
        // 0.0
        Vector<double> u1({1., 1.});
        Vector<double> v1({1., 1.});
        std::cout << u1.dot(v1) << std::endl;
        // 2.0
        Vector<double> u2({-1., 6.});
        Vector<double> v2({3., 2.});
        std::cout << u2.dot(v2) << std::endl;
        // 9.0
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 04 ======================" << endl;
    try
    {
        Vector<double> u({0., 0., 0.});
        std::cout << " " << u.norm_1() << " " << u.norm() << " " << u.norm_inf() << std::endl;
        // 0.0, 0.0, 0.0
        Vector<double> u1({1., 2., 3.});
        std::cout << " " << u1.norm_1() << " " << u1.norm() << " " << u1.norm_inf() << std::endl;
        // 6.0, 3.74165738, 3.0
        Vector<double> u2({-1., -2.});
        std::cout << " " << u2.norm_1() << " " << u2.norm() << " " << u2.norm_inf() << std::endl;
        // 3.0, 2.236067977, 2.0
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 05 ======================" << endl;
    try
    {
        Vector<double> u({1., 0.});
        Vector<double> v({1., 0.});
        std::cout << angle_cos(u, v) << std::endl;
        // 1.0
        Vector<double> u1({1., 0.});
        Vector<double> v1({0., 1.});
        std::cout << angle_cos(u1, v1) << std::endl;
        // 0.0
        Vector<double> u2({-1., 1.});
        Vector<double> v2({1., -1.});
        std::cout << angle_cos(u2, v2) << std::endl;
        // -1.0
        Vector<double> u3({2., 1.});
        Vector<double> v3({4., 2.});
        std::cout << angle_cos(u3, v3) << std::endl;
        // 1.0
        Vector<double> u4({1., 2., 3.});
        Vector<double> v4({4., 5., 6.});
        std::cout << angle_cos(u4, v4) << std::endl;
        // 0.974631846
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 06 ======================" << endl;
    try
    {
        Vector<double> *w;
        Vector<double> u({0., 0., 1.});
        Vector<double> v({1., 0., 0.});
        w = cross_product(u, v);
        std::cout << *w << std::endl;
        delete w;
        // [0.]
        // [1.]
        // [0.]
        Vector<double> u1({1., 2., 3.});
        Vector<double> v1({4., 5., 6.});
        w = cross_product(u1, v1);
        std::cout << *w << std::endl;
        delete w;
        // [-3.]
        // [6.]
        // [-3.]
        Vector<double> u2({4., 2., -3.});
        Vector<double> v2({-2., -5., 16.});
        w = cross_product(u2, v2);
        std::cout << *w << std::endl;
        delete w;
        // [17.]
        // [-58.]
        // [-16.]
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 07 ======================" << endl;
    try
    {
        Matrix<double> *w;
        Vector<double> *w1;
        Matrix<double> u({
            {1., 0.},
            {0., 1.},
        });
        Vector<double> v({4., 2.});
        w1 = u.mul_vec(v);
        std::cout << *w1 << std::endl;
        delete w1;
        // {4.}
        // {2.}
        Matrix<double> u1({
            {2., 0.},
            {0., 2.},
        });
        Vector<double> v1({4., 2.});
        w1 = u1.mul_vec(v1);
        std::cout << *w1 << std::endl;
        delete w1;
        // {8.}
        // {4.}
        Matrix<double> u2({
            {2., -2.},
            {-2., 2.},
        });
        Vector<double> v2({4., 2.});
        w1 = u2.mul_vec(v2);
        std::cout << *w1 << std::endl;
        delete w1;
        // {4.}
        // {-4.}
        Matrix<double> u3({
            {1., 0.},
            {0., 1.},
        });
        Matrix<double> v3({
            {1., 0.},
            {0., 1.},
        });
        w = u3.mul_mat(v3);
        std::cout << *w << std::endl;
        delete w;
        // {1., 0.}
        // {0., 1.}
        Matrix<double> u4({
            {1., 0.},
            {0., 1.},
        });
        Matrix<double> v4({
            {2., 1.},
            {4., 2.},
        });
        w = u4.mul_mat(v4);
        std::cout << *w << std::endl;
        delete w;
        // {2., 1.}
        // {4., 2.}
        Matrix<double> u5({
            {3., -5.},
            {6., 8.},
        });
        Matrix<double> v5({
            {2., 1.},
            {4., 2.},
        });
        w = u5.mul_mat(v5);
        std::cout << *w << std::endl;
        delete w;
        // {-14., -7.}
        // {44., 22.}
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 08 ======================" << endl;
    try
    {
        Matrix<double> u({
            {1., 0.},
            {0., 1.},
        });
        std::cout << u.trace() << std::endl;
        // 2.0
        Matrix<double> u1({
            {2., -5., 0.},
            {4., 3., 7.},
            {-2., 3., 4.},
        });
        std::cout << u1.trace() << std::endl;
        // 9.0
        Matrix<double> u2({
            {-2., -8., 4.},
            {1., -23., 4.},
            {0., 6., 4.},
        });
        std::cout << u2.trace() << std::endl;
        // -21.0
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 09 ======================" << endl;
    try
    {
        Matrix<double> m = {
            {1., 2., 3.},
            {4., 5., 6.}};
        Matrix<double> *w = m.transpose();
        cout << *w << endl;
        delete w;
        //      {{1.,4.},
        //      {5.,2.},
        //      {6.,3.}}
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 10 ======================" << endl;
    try
    {
        Matrix<double> *v;
        Matrix<double> u({
            {1., 0., 0.},
            {0., 1., 0.},
            {0., 0., 1.},
        });
        v = u.row_echelon();
        std::cout << *v << std::endl;
        delete v;
        // {1.0, 0.0, 0.0}
        // {0.0, 1.0, 0.0}
        // {0.0, 0.0, 1.0}
        Matrix<double> u1({
            {1., 2.},
            {3., 4.},
        });
        v = u1.row_echelon();
        std::cout << *v << std::endl;
        delete v;
        // {1.0, 0.0}
        // {0.0, 1.0}
        Matrix<double> u2({
            {1., 2.},
            {2., 4.},
        });
        v = u2.row_echelon();
        std::cout << *v << std::endl;
        delete v;
        // {1.0, 2.0}
        // {0.0, 0.0}
        Matrix<double> u3({
            {8., 5., -2., 4., 28.},
            {4., 2.5, 20., 4., -4.},
            {8., 5., 1., 4., 17.},
        });
        v = u3.row_echelon();
        std::cout << *v << std::endl;
        delete v;
        // {1.0, 0.625, 0.0, 0.0, -12.1666667}
        // {0.0, 0.0, 1.0, 0.0, -3.6666667}
        // {0.0, 0.0, 0.0, 1.0, 29.5 }
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 11 ======================" << endl;
    try
    {
        Matrix<double> u({
            {1., -1.},
            {-1., 1.},
        });
        std::cout << u.determinant() << std::endl;
        // 0.0
        Matrix<double> u1({
            {2., 0., 0.},
            {0., 2., 0.},
            {0., 0., 2.},
        });
        std::cout << u1.determinant() << std::endl;
        // 8.0
        Matrix<double> u2({
            {8., 5., -2.},
            {4., 7., 20.},
            {7., 6., 1.},
        });
        std::cout << u2.determinant() << std::endl;
        // -174.0
        Matrix<double> u3({
            {8., 5., -2., 4.},
            {4., 2.5, 20., 4.},
            {8., 5., 1., 4.},
            {28., -4., 17., 1.},
        });
        std::cout << u3.determinant() << std::endl;
        // 1032
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 12 ======================" << endl;
    try
    {
        Matrix<double> *v;
        Matrix<double> *w;
        Matrix<double> u({
            {1., 0., 0.},
            {0., 1., 0.},
            {0., 0., 1.},
        });
        v = u.inverse();
        std::cout << *v << std::endl;
        delete v;
        // {1.0, 0.0, 0.0}
        // {0.0, 1.0, 0.0}
        // {0.0, 0.0, 1.0}
        Matrix<double> u1({
            {2., 0., 0.},
            {0., 2., 0.},
            {0., 0., 2.},
        });
        v = u1.inverse();
        std::cout << *v << std::endl;
        w = u1.mul_mat(*v);
        std::cout << *w << std::endl;
        delete w;
        delete v;
        // {0.5, 0.0, 0.0}
        // {0.0, 0.5, 0.0}
        // {0.0, 0.0, 0.5}
        Matrix<double> u2({
            {8., 5., -2.},
            {4., 7., 20.},
            {7., 6., 1.},
        });
        v = u2.inverse();
        std::cout << *v << std::endl;
        w = u2.mul_mat(*v);
        std::cout << *w << std::endl;
        delete w;
        delete v;
        // {0.649425287, 0.097701149, -0.655172414}
        // {-0.781609195, -0.126436782, 0.965517241}
        // {0.143678161, 0.074712644, -0.206896552}
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    cout << "====================== Exercise 13 ======================" << endl;
    try
    {
        Matrix<double> u  ({
            { 1., 0., 0. },
            { 0., 1., 0. },
            { 0., 0., 1. },
        });
        std::cout<< u.rank()<<std::endl;
        // 3
        Matrix<double> u1  ({
            { 1., 2., 0., 0. },
            { 2., 4., 0., 0. },
            { -1., 2., 1., 1. },
        });
        std::cout<< u1.rank()<<std::endl;
        // 2
        Matrix<double> u2  ({
            { 8., 5., -2. },
            { 4., 7., 20. },
            { 7., 6., 1. },
            { 21., 18., 7. },
        });
        std::cout<< u2.rank()<<std::endl;
        // 3
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
    }

    return 0;
}
