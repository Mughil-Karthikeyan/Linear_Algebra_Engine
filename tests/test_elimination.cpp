#include "test_helpers.hpp"

using namespace std;

int main()
{
    string name;
    const Matrix A = {{1,2},{3,4}};
    const Matrix I = {{1,0},{0,1}};
    const Matrix S = {{1,2},{2,4}};
    const Matrix R = {{1,2,3},{2,4,6},{0,1,1}};

    name = "RREF invertible";
    try
    {
        reportTest(equalMatrix(rref(A), I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF row swap";
    try
    {
        reportTest(equalMatrix(rref({{0,2},{3,4}}), I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF rank deficient";
    try
    {
        reportTest(equalMatrix(rref(S), {{1,2},{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF rectangular";
    try
    {
        reportTest(equalMatrix(rref(R), {{1,0,1},{0,1,1},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF leading zero columns";
    try
    {
        reportTest(equalMatrix(rref({{0,2,4},{0,0,0}}), {{0,1,2},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF zero";
    try
    {
        reportTest(equalMatrix(rref({{0,0},{0,0}}), {{0,0},{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF scalar";
    try
    {
        reportTest(equalMatrix(rref({{-4}}), {{1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF idempotence";
    try
    {
        reportTest(equalMatrix(rref(rref(R)), {{1,0,1},{0,1,1},{0,0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "RREF input unchanged";
    try
    {
        bool ok = true;
        Matrix c=R;
        rref(c);
        ok = (equalMatrix(c,R)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "determinant identity";
    try
    {
        reportTest(equalValue(determinant(I),1), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant zero";
    try
    {
        reportTest(equalValue(determinant({{0,0},{0,0}}),0), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant diagonal";
    try
    {
        reportTest(equalValue(determinant({{2,0,0},{0,-3,0},{0,0,4}}),-24), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant triangular";
    try
    {
        reportTest(equalValue(determinant({{2,4,8},{0,3,2},{0,0,-5}}),-30), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant singular";
    try
    {
        reportTest(equalValue(determinant(S),0), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant general";
    try
    {
        reportTest(equalValue(determinant({{3,2,-1},{2,-2,4},{-1,0.5,-1}}),-3), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant row swap";
    try
    {
        reportTest(equalValue(determinant({{0,1},{1,0}}),-1), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant even permutation";
    try
    {
        reportTest(equalValue(determinant({{0,1,0},{0,0,1},{1,0,0}}),1), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant 1x1";
    try
    {
        reportTest(equalValue(determinant({{-7}}),-7), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant product";
    try
    {
        reportTest(equalValue(determinant(multiply(A,{{5,6},{7,8}})),4), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant transpose";
    try
    {
        reportTest(equalValue(determinant(transpose(A)),-2), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "determinant nonsquare rejected";
    try
    {
        determinant({{1,2,3}});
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


    name = "cofactor positive sign";
    try
    {
        reportTest(equalValue(cofactor(A,0,0),4), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "cofactor negative sign";
    try
    {
        reportTest(equalValue(cofactor(A,0,1),-3), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "cofactor 3x3";
    try
    {
        reportTest(equalValue(cofactor({{1,2,3},{0,4,5},{1,0,6}},1,2),2), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "cofactor 1x1";
    try
    {
        reportTest(equalValue(cofactor({{6}},0,0),1), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "cofactor invalid row";
    try
    {
        cofactor(A,-1,0);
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

    name = "cofactor invalid scalar index";
    try
    {
        cofactor({{2}},0,1);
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

    name = "cofactor nonsquare";
    try
    {
        cofactor({{1,2}},0,0);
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


    name = "inverse known entries";
    try
    {
        reportTest(equalMatrix(inverse(A), {{-2,1},{1.5,-0.5}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "inverse both sides";
    try
    {
        bool ok = true;
        Matrix b=inverse(A);
        ok = (equalMatrix(multiply(A,b),I)) && ok;
        ok = (equalMatrix(multiply(b,A),I)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "inverse 3x3";
    try
    {
        reportTest(equalMatrix(inverse({{1,2,0},{0,1,0},{0,0,2}}), {{1,-2,0},{0,1,0},{0,0,0.5}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "inverse scalar";
    try
    {
        reportTest(equalMatrix(inverse({{4}}), {{0.25}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "inverse singular rejected";
    try
    {
        inverse(S);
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

    name = "inverse nonsquare rejected";
    try
    {
        inverse({{1,2,3}});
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

    name = "inverse near-singular rejected by tolerance";
    try
    {
        inverse({{1,0},{0,1e-10}});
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


    name = "rank invertible";
    try
    {
        reportTest(mrank(A)==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank deficiency";
    try
    {
        reportTest(mrank(R)==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank zero";
    try
    {
        reportTest(mrank({{0,0,0},{0,0,0}})==0, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank tall";
    try
    {
        reportTest(mrank({{1,0},{0,1},{1,1}})==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank row vector";
    try
    {
        reportTest(mrank({{0,0,5}})==1, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank below tolerance";
    try
    {
        reportTest(mrank({{1,0},{0,1e-10}})==1, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank above tolerance";
    try
    {
        reportTest(mrank({{1,0},{0,1e-8}})==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank unchanged by row swap";
    try
    {
        reportTest(mrank({{3,4},{1,2}})==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    return testSummary();
}
