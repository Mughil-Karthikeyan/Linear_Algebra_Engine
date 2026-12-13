#include <bits/stdc++.h>
#include "Matrix.hpp"

using namespace std;

void displayMenu()
{
    cout << "\n========== LINEAR ALGEBRA ENGINE ==========\n";

    cout << "\n--- Matrix Initialization ---\n";
    cout << "1. Identity Matrix\n";
    cout << "2. Zero Matrix\n";
    cout << "3. Diagonal Matrix\n";

    cout << "\n--- Matrix Operations ---\n";
    cout << "4. Add\n";
    cout << "5. Multiply\n";
    cout << "6. Transpose\n";
    cout << "7. RREF\n";
    cout << "8. Inverse\n";
    cout << "9. Cofactor\n";
    cout << "10. Scale\n";
    cout << "11. Power\n";
    cout << "12. Kronecker Product\n";
    cout << "13. Submatrix\n";
    cout << "14. Augment\n";
    cout << "15. Get Row\n";
    cout << "16. Get Column\n";
    cout << "17. Null Space\n";
    cout << "18. Row Space\n";
    cout << "19. Column Space\n";
    cout << "20. Linear Independence\n";
    cout << "21. Trace\n";
    cout << "22. Determinant\n";
    cout << "23. Rank\n";
    cout << "24. Get Element\n";

    cout << "\n--- Matrix Manipulations ---\n";
    cout << "25. Swap Columns\n";
    cout << "26. Swap Rows\n";
    cout << "27. Scale Column\n";
    cout << "28. Scale Row\n";
    cout << "29. Add Columns\n";
    cout << "30. Add Rows\n";
    cout << "31. Insert Row\n";
    cout << "32. Insert Column\n";
    cout << "33. Delete Row\n";
    cout << "34. Delete Column\n";
    cout << "35. Set Row\n";
    cout << "36. Set Column\n";
    cout << "37. Set Element\n";

    cout << "\n--- Matrix Classifications ---\n";
    cout << "38. Square\n";
    cout << "39. Identity\n";
    cout << "40. Symmetric\n";
    cout << "41. Skew Symmetric\n";
    cout << "42. Diagonal\n";
    cout << "43. Upper Triangular\n";
    cout << "44. Lower Triangular\n";
    cout << "45. Orthogonal\n";
    cout << "46. Normal\n";
    cout << "47. Idempotent\n";
    cout << "48. Nilpotent\n";
    cout << "49. Involutory\n";
    cout << "50. Equality\n";

    cout << "\n--- Matrix Management ---\n";
    cout << "51. Display Matrix\n";
    cout << "52. Replace Matrix\n";
    cout << "53. Display All Matrices\n";
    cout << "54. Matrix Dimensions\n";

    cout << "\n0. Exit\n";
    cout << "===========================================\n";
}

// Select one of the three stored matrices.
Matrix &selectMatrix(Matrix &A, Matrix &B, Matrix &C)
{
    char ch;

    cout << "Select matrix (A/B/C): ";
    cin >> ch;

    switch (ch)
    {
        case 'A':
        case 'a': return A;

        case 'B':
        case 'b': return B;

        case 'C':
        case 'c': return C;

        default:
            throw invalid_argument("Invalid matrix selection");
    }
}

// Read a vector of specified size.
vector<double> readVector(int n)
{
    if (n <= 0)
        throw invalid_argument("Invalid vector size");

    vector<double> v(n);

    cout << "Enter " << n << " elements: ";

    for (int i = 0; i < n; i++)
        cin >> v[i];

    return v;
}

// Display a vector.
void printVector(const vector<double> &v)
{
    for (double x : v)
        cout << x << " ";

    cout << endl;
}

// Display a boolean result.
void printBool(bool result)
{
    cout << (result ? "True" : "False") << endl;
}

// Display a result and optionally save it.
void displayResult(Matrix result, Matrix &A, Matrix &B, Matrix &C)
{
    cout << "\nResult:\n";
    printMatrix(result);

    char ch;
    cout << "Save result to A/B/C or N for no: ";
    cin >> ch;

    switch (ch)
    {
        case 'A':
        case 'a': A = result; break;

        case 'B':
        case 'b': B = result; break;

        case 'C':
        case 'c': C = result; break;

        case 'N':
        case 'n': break;

        default:
            throw invalid_argument("Invalid destination");
    }
}

int main()
{
    cout << "Enter Matrix A:\n";
    Matrix A = readMatrix();

    cout << "\nEnter Matrix B:\n";
    Matrix B = readMatrix();

    cout << "\nEnter Matrix C:\n";
    Matrix C = readMatrix();

    int choice;

    while (true)
    {
        displayMenu();

        cout << "\nEnter operation: ";

        if (!(cin >> choice))
            break;

        if (choice == 0)
            break;

        try
        {
            switch (choice)
            {
                // Matrix Initialization

                case 1:
                {
                    int n;
                    cout << "Enter dimension: ";
                    cin >> n;

                    displayResult(identity(n), A, B, C);
                    break;
                }

                case 2:
                {
                    int r, c;
                    cout << "Enter rows and columns: ";
                    cin >> r >> c;

                    displayResult(zero(r, c), A, B, C);
                    break;
                }

                case 3:
                {
                    int n;
                    cout << "Enter dimension: ";
                    cin >> n;

                    vector<double> v = readVector(n);

                    displayResult(diagonal(v), A, B, C);
                    break;
                }

                // Matrix Operations

                case 4:
                {
                    Matrix &X = selectMatrix(A, B, C);
                    Matrix &Y = selectMatrix(A, B, C);

                    displayResult(add(X, Y), A, B, C);
                    break;
                }

                case 5:
                {
                    Matrix &X = selectMatrix(A, B, C);
                    Matrix &Y = selectMatrix(A, B, C);

                    displayResult(multiply(X, Y), A, B, C);
                    break;
                }

                case 6:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(transpose(X), A, B, C);
                    break;
                }

                case 7:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(rref(X), A, B, C);
                    break;
                }

                case 8:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(inverse(X), A, B, C);
                    break;
                }

                case 9:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    cout << "Enter row and column: ";
                    cin >> i >> j;

                    cout << cofactor(X, i, j) << endl;
                    break;
                }

                case 10:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    double k;
                    cout << "Enter scalar: ";
                    cin >> k;

                    displayResult(scale(X, k), A, B, C);
                    break;
                }

                case 11:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int n;
                    cout << "Enter exponent: ";
                    cin >> n;

                    displayResult(power(X, n), A, B, C);
                    break;
                }

                case 12:
                {
                    Matrix &X = selectMatrix(A, B, C);
                    Matrix &Y = selectMatrix(A, B, C);

                    displayResult(kronecker(X, Y), A, B, C);
                    break;
                }

                case 13:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i1, i2, j1, j2;

                    cout << "Enter i1, i2, j1, j2: ";
                    cin >> i1 >> i2 >> j1 >> j2;

                    displayResult(
                        subMatrix(X, i1, i2, j1, j2), A, B, C
                    );

                    break;
                }

                case 14:
                {
                    Matrix &X = selectMatrix(A, B, C);
                    Matrix &Y = selectMatrix(A, B, C);

                    displayResult(augment(X, Y), A, B, C);
                    break;
                }

                case 15:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    cout << "Enter row index: ";
                    cin >> i;

                    printVector(getRow(X, i));
                    break;
                }

                case 16:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int j;
                    cout << "Enter column index: ";
                    cin >> j;

                    printVector(getCol(X, j));
                    break;
                }

                case 17:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(nullSpace(X), A, B, C);
                    break;
                }

                case 18:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(rowSpace(X), A, B, C);
                    break;
                }

                case 19:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    displayResult(columnSpace(X), A, B, C);
                    break;
                }

                case 20:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    printBool(linearIndependence(X));
                    break;
                }

                case 21:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    cout << trace(X) << endl;
                    break;
                }

                case 22:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    cout << determinant(X) << endl;
                    break;
                }

                case 23:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    cout << mrank(X) << endl;
                    break;
                }

                case 24:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    cout << "Enter row and column: ";
                    cin >> i >> j;

                    cout << get(X, i, j) << endl;
                    break;
                }

                // Matrix Manipulations

                case 25:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    cout << "Enter column indices: ";
                    cin >> i >> j;

                    swapCols(X, i, j);
                    printMatrix(X);
                    break;
                }

                case 26:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    cout << "Enter row indices: ";
                    cin >> i >> j;

                    swapRows(X, i, j);
                    printMatrix(X);
                    break;
                }

                case 27:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    double k;

                    cout << "Enter column index and scalar: ";
                    cin >> i >> k;

                    scaleCol(X, i, k);
                    printMatrix(X);
                    break;
                }

                case 28:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    double k;

                    cout << "Enter row index and scalar: ";
                    cin >> i >> k;

                    scaleRow(X, i, k);
                    printMatrix(X);
                    break;
                }

                case 29:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    double k;

                    cout << "Enter i, j, k for Cj += k * Ci: ";
                    cin >> i >> j >> k;

                    addCols(X, i, j, k);
                    printMatrix(X);
                    break;
                }

                case 30:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    double k;

                    cout << "Enter i, j, k for Rj += k * Ri: ";
                    cin >> i >> j >> k;

                    addRows(X, i, j, k);
                    printMatrix(X);
                    break;
                }

                case 31:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    cout << "Enter insertion index: ";
                    cin >> i;

                    vector<double> v = readVector(cols(X));

                    newRow(X, i, v);
                    printMatrix(X);
                    break;
                }

                case 32:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int j;
                    cout << "Enter insertion index: ";
                    cin >> j;

                    vector<double> v = readVector(rows(X));

                    newCol(X, j, v);
                    printMatrix(X);
                    break;
                }

                case 33:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    cout << "Enter row index: ";
                    cin >> i;

                    deleteRow(X, i);
                    printMatrix(X);
                    break;
                }

                case 34:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int j;
                    cout << "Enter column index: ";
                    cin >> j;

                    deleteCol(X, j);
                    printMatrix(X);
                    break;
                }

                case 35:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i;
                    cout << "Enter row index: ";
                    cin >> i;

                    vector<double> v = readVector(cols(X));

                    setRow(X, i, v);
                    printMatrix(X);
                    break;
                }

                case 36:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int j;
                    cout << "Enter column index: ";
                    cin >> j;

                    vector<double> v = readVector(rows(X));

                    setCol(X, j, v);
                    printMatrix(X);
                    break;
                }

                case 37:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    int i, j;
                    double k;

                    cout << "Enter row, column and value: ";
                    cin >> i >> j >> k;

                    setVal(X, i, j, k);
                    printMatrix(X);
                    break;
                }

                // Matrix Classifications

                case 38:
                    printBool(isSquare(selectMatrix(A, B, C)));
                    break;

                case 39:
                    printBool(isIdentity(selectMatrix(A, B, C)));
                    break;

                case 40:
                    printBool(isSymmetric(selectMatrix(A, B, C)));
                    break;

                case 41:
                    printBool(isSkewSymmetric(selectMatrix(A, B, C)));
                    break;

                case 42:
                    printBool(isDiagonal(selectMatrix(A, B, C)));
                    break;

                case 43:
                    printBool(isUpperTriangular(selectMatrix(A, B, C)));
                    break;

                case 44:
                    printBool(isLowerTriangular(selectMatrix(A, B, C)));
                    break;

                case 45:
                    printBool(isOrthogonal(selectMatrix(A, B, C)));
                    break;

                case 46:
                    printBool(isNormal(selectMatrix(A, B, C)));
                    break;

                case 47:
                    printBool(isIdempotent(selectMatrix(A, B, C)));
                    break;

                case 48:
                    printBool(isNilpotent(selectMatrix(A, B, C)));
                    break;

                case 49:
                    printBool(isInvolutory(selectMatrix(A, B, C)));
                    break;

                case 50:
                {
                    Matrix &X = selectMatrix(A, B, C);
                    Matrix &Y = selectMatrix(A, B, C);

                    printBool(isEqual(X, Y));
                    break;
                }

                // Matrix Management

                case 51:
                {
                    printMatrix(selectMatrix(A, B, C));
                    break;
                }

                case 52:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    X = readMatrix();
                    break;
                }

                case 53:
                {
                    cout << "Matrix A:\n";
                    printMatrix(A);

                    cout << "Matrix B:\n";
                    printMatrix(B);

                    cout << "Matrix C:\n";
                    printMatrix(C);

                    break;
                }

                case 54:
                {
                    Matrix &X = selectMatrix(A, B, C);

                    cout << rows(X) << " x " << cols(X) << endl;
                    break;
                }

                default:
                    cout << "Invalid operation\n";
            }
        }

        catch (const exception &e)
        {
            cout << "\nError: " << e.what() << endl;
        }

        if (cin.fail())
        {
            if (cin.eof())
                break;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input\n";
        }
    }

    cout << "\nProgram terminated.\n";

    return 0;
}
