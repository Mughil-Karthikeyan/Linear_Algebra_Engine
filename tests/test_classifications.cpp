#include "test_helpers.hpp"

using namespace std;

int main()
{
    string name;
    const Matrix I = {{1,0},{0,1}};
    const Matrix Z = {{0,0},{0,0}};
    const Matrix R = {{1,2,3},{4,5,6}};
    const Matrix U = {{2,3},{0,4}};
    const Matrix L = {{2,0},{3,4}};
    const Matrix D = {{2,0},{0,-3}};
    const Matrix Q = {{0,-1},{1,0}};

    name = "square";
    try
    {
        reportTest(isSquare(I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not square";
    try
    {
        reportTest(!isSquare(R), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "square scalar";
    try
    {
        reportTest(isSquare({{2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "identity";
    try
    {
        reportTest(isIdentity(I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not identity";
    try
    {
        reportTest(!isIdentity(D), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "identity below EPS";
    try
    {
        reportTest(isIdentity({{1,5e-10},{0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "identity above EPS";
    try
    {
        reportTest(!isIdentity({{1,2e-9},{0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "symmetric";
    try
    {
        reportTest(isSymmetric({{1,3},{3,2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not symmetric";
    try
    {
        reportTest(!isSymmetric(U), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "symmetric tolerance";
    try
    {
        reportTest(isSymmetric({{1,5e-10},{0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "skew symmetric";
    try
    {
        reportTest(isSkewSymmetric(Q), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not skew symmetric diagonal";
    try
    {
        reportTest(!isSkewSymmetric(I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero is skew symmetric";
    try
    {
        reportTest(isSkewSymmetric(Z), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "diagonal";
    try
    {
        reportTest(isDiagonal(D), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not diagonal";
    try
    {
        reportTest(!isDiagonal(U), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "diagonal tolerance";
    try
    {
        reportTest(isDiagonal({{2,5e-10},{0,3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "upper triangular";
    try
    {
        reportTest(isUpperTriangular(U), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not upper triangular";
    try
    {
        reportTest(!isUpperTriangular(L), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "lower triangular";
    try
    {
        reportTest(isLowerTriangular(L), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not lower triangular";
    try
    {
        reportTest(!isLowerTriangular(U), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "diagonal triangular both ways";
    try
    {
        bool ok = true;
        ok = (isUpperTriangular(D)) && ok;
        ok = (isLowerTriangular(D)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "orthogonal rotation";
    try
    {
        reportTest(isOrthogonal(Q), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "orthogonal fractional rotation";
    try
    {
        reportTest(isOrthogonal({{.6,-.8},{.8,.6}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not orthogonal";
    try
    {
        reportTest(!isOrthogonal(D), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "normal symmetric";
    try
    {
        reportTest(isNormal(D), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "normal nonsymmetric";
    try
    {
        reportTest(isNormal(Q), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not normal";
    try
    {
        reportTest(!isNormal(U), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "idempotent nonsymmetric";
    try
    {
        reportTest(isIdempotent({{1,2},{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero idempotent";
    try
    {
        reportTest(isIdempotent(Z), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not idempotent";
    try
    {
        reportTest(!isIdempotent(D), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "nilpotent order three";
    try
    {
        reportTest(isNilpotent({{0,1,0},{0,0,1},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "nilpotent zero";
    try
    {
        reportTest(isNilpotent(Z), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not nilpotent";
    try
    {
        reportTest(!isNilpotent(I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "involutory reflection";
    try
    {
        reportTest(isInvolutory({{0,1},{1,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "involutory nonorthogonal";
    try
    {
        reportTest(isInvolutory({{1,2},{0,-1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "not involutory";
    try
    {
        reportTest(!isInvolutory(Q), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "all square-only classifications reject rectangular";
    try
    {
        bool ok = true;
        ok = (!isIdentity(R)) && ok;
        ok = (!isSymmetric(R)) && ok;
        ok = (!isSkewSymmetric(R)) && ok;
        ok = (!isDiagonal(R)) && ok;
        ok = (!isUpperTriangular(R)) && ok;
        ok = (!isLowerTriangular(R)) && ok;
        ok = (!isOrthogonal(R)) && ok;
        ok = (!isNormal(R)) && ok;
        ok = (!isIdempotent(R)) && ok;
        ok = (!isNilpotent(R)) && ok;
        ok = (!isInvolutory(R)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    return testSummary();
}
