#include "test_helpers.hpp"

using namespace std;

bool validNullVectors(const Matrix& a, const Matrix& basis, size_t nullity)
{
    if (basis.size() != nullity) return false;
    for (const vector<double>& v : basis)
    {
        if (v.size() != a[0].size()) return false;
        for (const vector<double>& row : a)
        {
            double dot = 0;
            for (size_t j = 0; j < row.size(); ++j) dot += row[j] * v[j];
            if (!equalValue(dot, 0)) return false;
        }
    }
    return true;
}

int main()
{
    string name;
    const Matrix A = {{1,2,3},{2,4,6}};
    const Matrix Z = {{0,0,0},{0,0,0}};
    const Matrix I = {{1,0},{0,1}};
    const Matrix T = {{1,2},{2,4},{3,6}};

    name = "null space rank one";
    try
    {
        reportTest(equalMatrix(nullSpace(A), {{-2,1,0},{-3,0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null vectors satisfy Ax = 0";
    try
    {
        reportTest(validNullVectors(A,nullSpace(A),2), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero matrix null space";
    try
    {
        reportTest(equalMatrix(nullSpace(Z), {{1,0,0},{0,1,0},{0,0,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "full rank null space";
    try
    {
        reportTest(equalMatrix(nullSpace(I), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null space with leading free column";
    try
    {
        reportTest(equalMatrix(nullSpace({{0,2,4}}), {{1,0,0},{0,-2,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null space rank two";
    try
    {
        reportTest(equalMatrix(nullSpace({{1,0,3},{0,1,-2}}), {{-3,2,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null space scalar zero";
    try
    {
        reportTest(equalMatrix(nullSpace({{0}}), {{1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null space scalar nonzero";
    try
    {
        reportTest(equalMatrix(nullSpace({{2}}), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank-nullity wide";
    try
    {
        reportTest(mrank(A)+nullSpace(A).size()==3, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rank-nullity tall";
    try
    {
        reportTest(mrank(T)+nullSpace(T).size()==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "null space basis independent";
    try
    {
        reportTest(linearIndependence(nullSpace(A)), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "row space rank one";
    try
    {
        reportTest(equalMatrix(rowSpace(A), {{1,2,3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "row space rank two";
    try
    {
        reportTest(equalMatrix(rowSpace({{1,2,3},{0,1,1}}), {{1,0,1},{0,1,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "row space zero";
    try
    {
        reportTest(equalMatrix(rowSpace(Z), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "row space full rank";
    try
    {
        reportTest(equalMatrix(rowSpace(I), I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "row space dimension";
    try
    {
        reportTest(rowSpace(A).size()==1, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "column space rank one wide";
    try
    {
        reportTest(equalMatrix(columnSpace(A), {{1,2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "column space tall";
    try
    {
        reportTest(equalMatrix(columnSpace(T), {{1,2,3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "column space full rank";
    try
    {
        reportTest(equalMatrix(columnSpace({{1,2,3},{0,1,1}}), I), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "column space zero";
    try
    {
        reportTest(equalMatrix(columnSpace(Z), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "column space dimension";
    try
    {
        reportTest(columnSpace(T).size()==1, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    // API defines independence of ROW vectors, not columns.
    name = "independent rows";
    try
    {
        reportTest(linearIndependence({{1,0,2},{0,1,-1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "dependent rows";
    try
    {
        reportTest(!linearIndependence(A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "too many rows";
    try
    {
        reportTest(!linearIndependence({{1,0},{0,1},{1,1}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "zero vector dependent";
    try
    {
        reportTest(!linearIndependence({{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "one nonzero vector independent";
    try
    {
        reportTest(linearIndependence({{1,2,3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "independence below EPS";
    try
    {
        reportTest(!linearIndependence({{1,0},{0,1e-10}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "independence above EPS";
    try
    {
        reportTest(linearIndependence({{1,0},{0,1e-8}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    return testSummary();
}
