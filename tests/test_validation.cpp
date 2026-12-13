#include "test_helpers.hpp"
#include <sstream>

using namespace std;


// Replace keyboard input with a string and hide the input prompts.
Matrix readTestMatrix(const string& text)
{
    istringstream input(text);
    ostringstream output;
    streambuf* oldInput = cin.rdbuf(input.rdbuf());
    streambuf* oldOutput = cout.rdbuf(output.rdbuf());

    Matrix result;
    try
    {
        result = readMatrix();
    }
    catch (...)
    {
        cin.rdbuf(oldInput);
        cout.rdbuf(oldOutput);
        throw;
    }
    cin.rdbuf(oldInput);
    cout.rdbuf(oldOutput);
    return result;
}

// Capture printMatrix output instead of printing it to the terminal.
string captureMatrixPrint(const Matrix& a)
{
    ostringstream output;
    streambuf* oldOutput = cout.rdbuf(output.rdbuf());
    try
    {
        printMatrix(a);
    }
    catch (...)
    {
        cout.rdbuf(oldOutput);
        throw;
    }
    cout.rdbuf(oldOutput);
    return output.str();
}

int main()
{
    string name;
    const Matrix empty = {};
    const Matrix noCols = {{},{}};
    const Matrix A = {{1,2},{3,4}};
    Matrix a;

    name = "empty zero rows";
    try
    {
        reportTest(isEmpty(empty), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "empty zero columns";
    try
    {
        reportTest(isEmpty(noCols), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "nonempty zero entries";
    try
    {
        reportTest(!isEmpty({{0,0}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "nonempty regular";
    try
    {
        reportTest(!isEmpty(A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rows empty";
    try
    {
        reportTest(rows(empty)==0, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "rows without columns";
    try
    {
        reportTest(rows(noCols)==2, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "cols empty rejected";
    try
    {
        cols(empty);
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

    name = "cols without columns rejected";
    try
    {
        cols(noCols);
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


    name = "isZero exact";
    try
    {
        reportTest(isZero(0), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isZero positive below EPS";
    try
    {
        reportTest(isZero(5e-10), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isZero negative below EPS";
    try
    {
        reportTest(isZero(-5e-10), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isZero at EPS";
    try
    {
        bool ok = true;
        ok = (!isZero(1e-9)) && ok;
        ok = (!isZero(-1e-9)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isZero above EPS";
    try
    {
        bool ok = true;
        ok = (!isZero(2e-9)) && ok;
        ok = (!isZero(-2e-9)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "isEqual identical";
    try
    {
        reportTest(isEqual(A,A), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual different entries";
    try
    {
        reportTest(!isEqual(A,{{1,2},{3,5}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual row mismatch";
    try
    {
        reportTest(!isEqual(A,{{1,2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual column mismatch";
    try
    {
        reportTest(!isEqual(A,{{1},{3}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual absolute tolerance";
    try
    {
        reportTest(isEqual({{0}},{{5e-10}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual exact absolute boundary";
    try
    {
        reportTest(isEqual({{0}},{{1e-9}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual outside absolute tolerance";
    try
    {
        reportTest(!isEqual({{0}},{{2e-9}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual relative tolerance";
    try
    {
        reportTest(isEqual({{1e9}},{{1e9+0.5}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual outside relative tolerance";
    try
    {
        reportTest(!isEqual({{1e9}},{{1e9+2}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual symmetry negative large values";
    try
    {
        reportTest(isEqual({{-1e9-0.5}},{{-1e9}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "isEqual empty first operand";
    try
    {
        isEqual(empty,A);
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

    name = "isEqual empty second operand";
    try
    {
        isEqual(A,noCols);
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


    name = "add empty first";
    try
    {
        add(empty,A);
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

    name = "add empty second";
    try
    {
        add(A,noCols);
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

    name = "multiply empty first";
    try
    {
        multiply(empty,A);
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

    name = "multiply empty second";
    try
    {
        multiply(A,noCols);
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

    name = "transpose empty";
    try
    {
        transpose(noCols);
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

    name = "rref empty";
    try
    {
        rref(empty);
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

    name = "determinant empty";
    try
    {
        determinant(empty);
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

    name = "inverse empty";
    try
    {
        inverse(noCols);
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

    name = "cofactor empty";
    try
    {
        cofactor(empty,0,0);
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

    name = "scale empty";
    try
    {
        scale(empty,2);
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

    name = "power empty";
    try
    {
        power(noCols,0);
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

    name = "kronecker empty first";
    try
    {
        kronecker(empty,A);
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

    name = "kronecker empty second";
    try
    {
        kronecker(A,noCols);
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

    name = "subMatrix empty";
    try
    {
        subMatrix(empty,0,0,0,0);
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

    name = "augment empty first";
    try
    {
        augment(empty,A);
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

    name = "augment empty second";
    try
    {
        augment(A,noCols);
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

    name = "getRow empty";
    try
    {
        getRow(empty,0);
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

    name = "getCol empty";
    try
    {
        getCol(noCols,0);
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

    name = "get empty";
    try
    {
        get(empty,0,0);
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

    name = "nullSpace empty";
    try
    {
        nullSpace(empty);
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

    name = "rowSpace empty";
    try
    {
        rowSpace(noCols);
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

    name = "columnSpace empty";
    try
    {
        columnSpace(empty);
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

    name = "linearIndependence empty";
    try
    {
        linearIndependence(empty);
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

    name = "trace empty";
    try
    {
        trace(noCols);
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

    name = "mrank empty";
    try
    {
        mrank(empty);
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


    name = "swapRows empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            swapRows(a,0,0);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapCols empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            swapCols(a,0,0);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleRow empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            scaleRow(a,0,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleCol empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            scaleCol(a,0,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addRows empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            addRows(a,0,0,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addCols empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            addCols(a,0,0,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newRow empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            newRow(a,0,{1});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            newCol(a,0,{1,2});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "deleteRow empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            deleteRow(a,0);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "deleteCol empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            deleteCol(a,0);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setRow empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            setRow(a,0,{1});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setCol empty";
    try
    {
        bool ok = true;
        a=noCols;
        bool caught = false;
        try
        {
            setCol(a,0,{1,2});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setVal empty";
    try
    {
        bool ok = true;
        a=empty;
        bool caught = false;
        try
        {
            setVal(a,0,0,1);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "isSquare empty";
    try
    {
        isSquare(empty);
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

    name = "isIdentity empty";
    try
    {
        isIdentity(empty);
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

    name = "isSymmetric empty";
    try
    {
        isSymmetric(empty);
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

    name = "isSkewSymmetric empty";
    try
    {
        isSkewSymmetric(empty);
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

    name = "isDiagonal empty";
    try
    {
        isDiagonal(empty);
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

    name = "isUpperTriangular empty";
    try
    {
        isUpperTriangular(empty);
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

    name = "isLowerTriangular empty";
    try
    {
        isLowerTriangular(empty);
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

    name = "isOrthogonal empty";
    try
    {
        isOrthogonal(empty);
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

    name = "isNormal empty";
    try
    {
        isNormal(empty);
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

    name = "isIdempotent empty";
    try
    {
        isIdempotent(empty);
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

    name = "isNilpotent empty";
    try
    {
        isNilpotent(empty);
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

    name = "isInvolutory empty";
    try
    {
        isInvolutory(empty);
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


    name = "readMatrix rectangular valid input";
    try
    {
        reportTest(equalMatrix(readTestMatrix("2 3\n1 -2 3.5\n4 0 6\n"), {{1,-2,3.5},{4,0,6}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "readMatrix zero rows";
    try
    {
        reportTest(equalMatrix(readTestMatrix("0 3\n"), {}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "printMatrix row layout";
    try
    {
        bool ok = true;
        istringstream lines(captureMatrixPrint({{1,-2},{3.5,4}}));
        string line;
        vector<vector<double>> parsed;
        while (getline(lines,line))
        {
            istringstream row(line);
            vector<double> values;
            double x;
            while (row >> x) values.push_back(x);
            if (!values.empty()) parsed.push_back(values);
        }
        ok = (equalMatrix(parsed,{{1,-2},{3.5,4}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "printMatrix rounds near-zero entries to zero";
    try
    {
        bool ok = true;
        istringstream values(captureMatrixPrint({{5e-10,-5e-10,2e-9}}));
        double x = 0, y = 0, z = 0;
        ok = (bool(values>>x>>y>>z)) && ok;
        ok = (x==0) && ok;
        ok = (y==0) && ok;
        ok = (equalValue(z,2e-9,1e-15)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "printMatrix empty is safe";
    try
    {
        bool ok = true;
        string output = captureMatrixPrint(empty);
        ok = (output.find_first_not_of(" \t\r\n")==string::npos) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    return testSummary();
}
