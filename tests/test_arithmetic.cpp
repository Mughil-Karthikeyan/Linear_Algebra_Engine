#include "test_helpers.hpp"

using namespace std;

int main()
{
    string name;
    const Matrix A = {{1, 2}, {3, 4}};
    const Matrix B = {{5, 6}, {7, 8}};
    const Matrix R = {{1, 2, 3}, {4, 5, 6}};
    const Matrix I = {{1, 0}, {0, 1}};

    name = "identity 3x3";
    try
    {
        reportTest(equalMatrix(identity(3), {{1,0,0},{0,1,0},{0,0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "identity 1x1";
    try
    {
        reportTest(equalMatrix(identity(1), {{1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "identity size zero";
    try
    {
        reportTest(equalMatrix(identity(0), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero rectangular";
    try
    {
        reportTest(equalMatrix(zero(2,3), {{0,0,0},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero columns";
    try
    {
        reportTest(equalMatrix(zero(2,0), {{},{}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "diagonal signed values";
    try
    {
        reportTest(equalMatrix(diagonal({2,-3,0}), {{2,0,0},{0,-3,0},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "diagonal empty";
    try
    {
        reportTest(equalMatrix(diagonal({}), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addition";
    try
    {
        reportTest(equalMatrix(add(A,B), {{6,8},{10,12}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addition rectangular cancellation";
    try
    {
        reportTest(equalMatrix(add(R,{{-1,-2,-3},{-4,-5,-6}}), {{0,0,0},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addition commutes";
    try
    {
        reportTest(equalMatrix(add(B,A), {{6,8},{10,12}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addition different rows";
    try
    {
        add(A,{{1,2}});
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addition different columns";
    try
    {
        add(A,R);
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "square multiplication";
    try
    {
        reportTest(equalMatrix(multiply(A,B), {{19,22},{43,50}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "multiplication is not commutative";
    try
    {
        reportTest(equalMatrix(multiply(B,A), {{23,34},{31,46}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rectangular multiplication";
    try
    {
        reportTest(equalMatrix(multiply(R,{{1,2},{0,1},{-1,3}}), {{-2,13},{-2,31}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "row times column";
    try
    {
        reportTest(equalMatrix(multiply({{1,2,3}},{{4},{-1},{2}}), {{8}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "right identity";
    try
    {
        reportTest(equalMatrix(multiply(A,I), A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "left identity";
    try
    {
        reportTest(equalMatrix(multiply(I,A), A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero product";
    try
    {
        reportTest(equalMatrix(multiply(A,{{0,0},{0,0}}), {{0,0},{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "incompatible multiplication";
    try
    {
        multiply(A,Matrix{{1,2}});
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "distributivity";
    try
    {
        reportTest(equalMatrix(multiply(A,add(B,I)), {{20,24},{46,54}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "associativity";
    try
    {
        bool ok = true;
        const Matrix C={{2,1},{-1,3}};
        ok = (equalMatrix(multiply(multiply(A,B),C), {{16,85},{36,193}})) && ok;
        ok = (equalMatrix(multiply(A,multiply(B,C)), {{16,85},{36,193}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "transpose rectangular";
    try
    {
        reportTest(equalMatrix(transpose(R), {{1,4},{2,5},{3,6}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "transpose twice";
    try
    {
        reportTest(equalMatrix(transpose(transpose(R)), R), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "transpose row";
    try
    {
        reportTest(equalMatrix(transpose({{1,2,3}}), {{1},{2},{3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "transpose product";
    try
    {
        reportTest(equalMatrix(transpose(multiply(A,B)), {{19,43},{22,50}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "negative scaling";
    try
    {
        reportTest(equalMatrix(scale(R,-2), {{-2,-4,-6},{-8,-10,-12}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scale by zero";
    try
    {
        reportTest(equalMatrix(scale(A,0), {{0,0},{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "fractional scaling";
    try
    {
        reportTest(equalMatrix(scale(A,0.5), {{0.5,1},{1.5,2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scale preserves original";
    try
    {
        bool ok = true;
        Matrix c=A;
        scale(c,5);
        ok = (equalMatrix(c,A)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "power zero";
    try
    {
        reportTest(equalMatrix(power(A,0), I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power one";
    try
    {
        reportTest(equalMatrix(power(A,1), A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power two";
    try
    {
        reportTest(equalMatrix(power(A,2), {{7,10},{15,22}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power three";
    try
    {
        reportTest(equalMatrix(power(A,3), {{37,54},{81,118}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power large exponent";
    try
    {
        reportTest(equalMatrix(power({{2,0},{0,-1}},10), {{1024,0},{0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power negative rejected";
    try
    {
        power(A,-1);
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power rectangular rejected";
    try
    {
        power(R,2);
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "power preserves original";
    try
    {
        bool ok = true;
        Matrix c=A;
        power(c,3);
        ok = (equalMatrix(c,A)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "Kronecker square";
    try
    {
        reportTest(equalMatrix(kronecker(A,{{0,5},{6,7}}),
        {{0,5,0,10},{6,7,12,14},{0,15,0,20},{18,21,24,28}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "Kronecker rectangular";
    try
    {
        reportTest(equalMatrix(kronecker({{1,2}},{{3},{4}}), {{3,6},{4,8}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "Kronecker scalar";
    try
    {
        reportTest(equalMatrix(kronecker({{-2}},A), {{-2,-4},{-6,-8}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "trace";
    try
    {
        reportTest(equalValue(trace(A),5), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "trace signed 3x3";
    try
    {
        reportTest(equalValue(trace({{2,1,0},{3,-4,1},{0,0,7}}),5), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "trace scalar";
    try
    {
        reportTest(equalValue(trace({{-3}}),-3), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "trace rectangular rejected";
    try
    {
        trace(R);
        reportTest(false, name);
    }
    catch (const invalid_argument&)
    {
        reportTest(true, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    return testSummary();
}
