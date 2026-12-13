#include "test_helpers.hpp"

using namespace std;

int main()
{
    string name;
    const Matrix original = {{1,2,3},{4,5,6}};
    Matrix a;

    name = "swapRows";
    try
    {
        bool ok = true;
        a=original;
        swapRows(a,0,1);
        ok = (equalMatrix(a,{{4,5,6},{1,2,3}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapRows same index";
    try
    {
        bool ok = true;
        a=original;
        swapRows(a,1,1);
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapRows invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            swapRows(a,-1,0);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapCols";
    try
    {
        bool ok = true;
        a=original;
        swapCols(a,0,2);
        ok = (equalMatrix(a,{{3,2,1},{6,5,4}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapCols twice";
    try
    {
        bool ok = true;
        a=original;
        swapCols(a,0,2);
        swapCols(a,0,2);
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "swapCols invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            swapCols(a,0,3);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleRow";
    try
    {
        bool ok = true;
        a=original;
        scaleRow(a,1,-2);
        ok = (equalMatrix(a,{{1,2,3},{-8,-10,-12}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleRow by zero";
    try
    {
        bool ok = true;
        a=original;
        scaleRow(a,0,0);
        ok = (equalMatrix(a,{{0,0,0},{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleRow invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            scaleRow(a,2,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleCol";
    try
    {
        bool ok = true;
        a=original;
        scaleCol(a,2,.5);
        ok = (equalMatrix(a,{{1,2,1.5},{4,5,3}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleCol by zero";
    try
    {
        bool ok = true;
        a=original;
        scaleCol(a,1,0);
        ok = (equalMatrix(a,{{1,0,3},{4,0,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scaleCol invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            scaleCol(a,-1,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addRows source to destination";
    try
    {
        bool ok = true;
        a=original;
        addRows(a,0,1,-2);
        ok = (equalMatrix(a,{{1,2,3},{2,1,0}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addRows same index";
    try
    {
        bool ok = true;
        a=original;
        addRows(a,0,0,2);
        ok = (equalMatrix(a,{{3,6,9},{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addRows invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            addRows(a,0,2,1);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addCols source to destination";
    try
    {
        bool ok = true;
        a=original;
        addCols(a,0,2,2);
        ok = (equalMatrix(a,{{1,2,5},{4,5,14}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addCols zero factor";
    try
    {
        bool ok = true;
        a=original;
        addCols(a,0,2,0);
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "addCols invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            addCols(a,3,1,1);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "newRow middle";
    try
    {
        bool ok = true;
        a=original;
        newRow(a,1,{7,8,9});
        ok = (equalMatrix(a,{{1,2,3},{7,8,9},{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newRow append";
    try
    {
        bool ok = true;
        a=original;
        newRow(a,2,{7,8,9});
        ok = (equalMatrix(a,{{1,2,3},{4,5,6},{7,8,9}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newRow prepend";
    try
    {
        bool ok = true;
        a=original;
        newRow(a,0,{7,8,9});
        ok = (equalMatrix(a,{{7,8,9},{1,2,3},{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newRow invalid index";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            newRow(a,3,{7,8,9});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newRow size mismatch";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            newRow(a,1,{7});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol middle";
    try
    {
        bool ok = true;
        a=original;
        newCol(a,1,{7,8});
        ok = (equalMatrix(a,{{1,7,2,3},{4,8,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol append";
    try
    {
        bool ok = true;
        a=original;
        newCol(a,3,{7,8});
        ok = (equalMatrix(a,{{1,2,3,7},{4,5,6,8}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol prepend";
    try
    {
        bool ok = true;
        a=original;
        newCol(a,0,{7,8});
        ok = (equalMatrix(a,{{7,1,2,3},{8,4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol invalid index";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            newCol(a,-1,{7,8});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "newCol size mismatch";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            newCol(a,1,{7});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "deleteRow";
    try
    {
        bool ok = true;
        a=original;
        deleteRow(a,0);
        ok = (equalMatrix(a,{{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "delete last row";
    try
    {
        bool ok = true;
        a={{1,2}};
        deleteRow(a,0);
        ok = (equalMatrix(a,{})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "deleteRow invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            deleteRow(a,2);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "deleteCol";
    try
    {
        bool ok = true;
        a=original;
        deleteCol(a,1);
        ok = (equalMatrix(a,{{1,3},{4,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "delete last column";
    try
    {
        bool ok = true;
        a={{1},{2}};
        deleteCol(a,0);
        ok = (equalMatrix(a,{{},{}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "deleteCol invalid";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            deleteCol(a,-1);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "insertion then deletion row";
    try
    {
        bool ok = true;
        a=original;
        newRow(a,1,{7,8,9});
        deleteRow(a,1);
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "insertion then deletion column";
    try
    {
        bool ok = true;
        a=original;
        newCol(a,1,{7,8});
        deleteCol(a,1);
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "setRow";
    try
    {
        bool ok = true;
        a=original;
        setRow(a,0,{9,8,7});
        ok = (equalMatrix(a,{{9,8,7},{4,5,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setRow wrong index";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setRow(a,-1,{9,8,7});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setRow wrong size";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setRow(a,1,{9,8});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setCol";
    try
    {
        bool ok = true;
        a=original;
        setCol(a,1,{9,8});
        ok = (equalMatrix(a,{{1,9,3},{4,8,6}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setCol wrong index";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setCol(a,3,{9,8});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setCol wrong size";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setCol(a,1,{9});
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setVal";
    try
    {
        bool ok = true;
        a=original;
        setVal(a,1,2,-7);
        ok = (equalMatrix(a,{{1,2,3},{4,5,-7}})) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setVal invalid row";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setVal(a,2,0,9);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "setVal invalid col";
    try
    {
        bool ok = true;
        a=original;
        bool caught = false;
        try
        {
            setVal(a,0,-1,9);
        }
        catch (const invalid_argument&)
        {
            caught = true;
        }
        ok = caught && ok;
        ok = (equalMatrix(a,original)) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "getRow";
    try
    {
        reportTest(getRow(original,1)==vector<double>({4,5,6}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "getRow invalid";
    try
    {
        getRow(original,-1);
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

    name = "getCol";
    try
    {
        reportTest(getCol(original,2)==vector<double>({3,6}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "getCol invalid";
    try
    {
        getCol(original,3);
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

    name = "get";
    try
    {
        reportTest(equalValue(get(original,1,2),6), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "get invalid row";
    try
    {
        get(original,2,0);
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

    name = "get invalid col";
    try
    {
        get(original,0,-1);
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

    name = "rows and cols";
    try
    {
        bool ok = true;
        ok = (rows(original)==2) && ok;
        ok = (cols(original)==3) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "scalar dimensions";
    try
    {
        bool ok = true;
        ok = (rows({{5}})==1) && ok;
        ok = (cols({{5}})==1) && ok;
        reportTest(ok, name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }


    name = "augment";
    try
    {
        reportTest(equalMatrix(augment(original,{{7},{8}}),{{1,2,3,7},{4,5,6,8}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "augment rectangular";
    try
    {
        reportTest(equalMatrix(augment({{1},{2}},original),{{1,1,2,3},{2,4,5,6}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "augment incompatible rows";
    try
    {
        augment(original,{{7}});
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

    name = "subMatrix inclusive endpoints";
    try
    {
        reportTest(equalMatrix(subMatrix(original,0,1,1,2),{{2,3},{5,6}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "subMatrix single cell";
    try
    {
        reportTest(equalMatrix(subMatrix(original,1,1,0,0),{{4}}), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "subMatrix all entries";
    try
    {
        reportTest(equalMatrix(subMatrix(original,0,1,0,2),original), name);
    }
    catch (const exception& e)
    {
        reportException(name, e.what());
    }

    name = "subMatrix negative";
    try
    {
        subMatrix(original,-1,1,0,1);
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

    name = "subMatrix reversed";
    try
    {
        subMatrix(original,1,0,0,1);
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

    name = "subMatrix beyond end";
    try
    {
        subMatrix(original,0,1,0,3);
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
