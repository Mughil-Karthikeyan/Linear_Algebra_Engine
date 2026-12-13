#include <bits/stdc++.h>
#include "Matrix.hpp"

using namespace std;

constexpr double EPS = 1e-9;

Matrix readMatrix()
{
	int r, c;
    cout << "Enter count of rows, columns of matrix:\n";
	cin >> r >> c;
    Matrix A(r, vector<double>(c));
    cout << "Enter values for matrix:\n";
	for (int i = 0; i < r; i++) for (int j = 0; j < c; j++) cin >> A[i][j];

	return A;
}

//Matrix initialization
Matrix identity(int n)
{
    Matrix A(n, vector<double>(n));
    for (int i = 0; i < n; i++) A[i][i] = 1;
    return A;
}

Matrix zero(int r, int c)
{
    return Matrix(r, vector<double>(c, 0));
}

Matrix diagonal(const vector<double> &v)
{
    int n = v.size();
    Matrix A(n, vector<double>(n));
    for (int i = 0; i < n; i++) A[i][i] = v[i];
    return A;
}

//Matrix operations
Matrix add(const Matrix &A, const Matrix &B)
{
    if (isEmpty(A) || isEmpty(B)) throw invalid_argument("Matrix is empty");
    if (A.size() != B.size()) throw invalid_argument("Row count mismatch");
    for (int i = 0; i < A.size(); i++) if (A[0].size() != B[0].size()) throw invalid_argument("Column count mismatch");

    Matrix C = A;

    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            C[i][j] += B[i][j];
        }
    }

    return C;
}

Matrix multiply(const Matrix &A, const Matrix &B)
{
    if (isEmpty(A) || isEmpty(B)) throw invalid_argument("Matrix is empty");
    if (A[0].size() != B.size()) throw invalid_argument("Row, Column count mismatch");

    Matrix C(A.size(), vector<double>(B[0].size()));
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < B[0].size(); j++)
        {
            C[i][j] = 0;
            for (int k = 0; k < B.size(); k++) C[i][j] += A[i][k]*B[k][j];
        }
    }

    return C;
}

Matrix transpose(const Matrix &A)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    Matrix B(A[0].size(), vector<double>(A.size()));
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            B[j][i] = A[i][j];
        }
    }
    return B;
}

Matrix rref(const Matrix &A)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    Matrix B = A;
    for (int i = 0; i < A.size(); i++)
    {
        int colIndex = 0;
        double pivotMult = 0;
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                pivotMult = B[i][j];
                colIndex = j;
                break;
            }
        }
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(pivotMult)) B[i][j] /= pivotMult;
        }
        if (!isZero(B[i][colIndex]))
        {
            for (int k = 0; k < A.size(); k++)
            {
                if (k != i && !isZero(B[k][colIndex]))
                {
                    double factor = B[k][colIndex] / B[i][colIndex];
                    for (int l = 0; l < A[0].size(); l++)
                    {
                        B[k][l] -= factor * B[i][l];
                    }
                }
            }
        }
    }

    vector<pair<int, int>> sorter;

    for (int i = 0; i < A.size(); i++)
    {
        int pivotIndex = A[0].size();
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                pivotIndex = j;
                break;
            }
        }
        sorter.push_back({pivotIndex, i});
    }

    sort(sorter.begin(), sorter.end());
    Matrix C;
    for (pair <int, int> p : sorter) C.push_back(B[p.second]);
    B = C;
    return B;
}

Matrix adjoint(const Matrix &A)
{
    Matrix C(A.size(), vector<double>(A[0].size()));
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            C[i][j] = cofactor(A, i, j);
        }
    }
    return transpose(C);
}

Matrix inverse(const Matrix &A)
{
    double det = determinant(A);
    if (isZero(det))
    {
        throw invalid_argument("Matrix is singular, cannot compute inverse");
        return {};
    }

    Matrix C(A.size(), vector<double>(A[0].size()));
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            C[i][j] = cofactor(A, i, j) / det;
        }
    }
    return transpose(C);
}

double cofactor(const Matrix &A, int row, int col)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (!isSquare(A)) throw invalid_argument("Matrix must be square");
    if (row < 0 || row >= A.size() || col < 0 || col >= A[0].size()) throw invalid_argument("Indices are out of bounds");
    Matrix B = A;
    if (A.size() == 1) return 1.0;
    deleteRow(B, row);
    deleteCol(B, col);
    int sign = ((row + col) % 2 == 0) ? 1 : -1;
    return sign * determinant(B);
}

Matrix scale(const Matrix &A, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    Matrix B = A;
    for (int i = 0; i < B.size(); i++)
    {
        for (int j = 0; j < B[0].size(); j++)
        {
            B[i][j] *= k;
        }
    }
    return B;
}

Matrix power(const Matrix &A, int n)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (A.size() != A[0].size()) throw invalid_argument("Matrix must be square");
    if (n < 0) throw invalid_argument("Exponent must be non-negative");

    Matrix C = A;
    Matrix B = identity(A.size());
    while (n > 0)
    {
        if (n % 2 == 1) B = multiply(B, C);
        C = multiply(C, C);
        n /= 2;
    }
    return B;
}

Matrix kronecker(const Matrix &A, const Matrix &B)
{
    if (isEmpty(A) || isEmpty(B)) throw invalid_argument("Matrix is empty");
    int r1 = A.size(), c1 = A[0].size();
    int r2 = B.size(), c2 = B[0].size();
    Matrix C(r1 * r2, vector<double>(c1 * c2));

    for (int i = 0; i < r1; i++)
    {
        for (int j = 0; j < c1; j++)
        {
            for (int k = 0; k < r2; k++)
            {
                for (int l = 0; l < c2; l++)
                {
                    C[i * r2 + k][j * c2 + l] = A[i][j] * B[k][l];
                }
            }
        }
    }

    return C;
}

Matrix subMatrix(const Matrix &A, int i1, int i2, int j1, int j2)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i1 < 0 || i2 >= A.size() || j1 < 0 || j2 >= A[0].size() || i1 > i2 || j1 > j2) throw invalid_argument("Invalid submatrix indices");

    Matrix B(i2 - i1 + 1, vector<double>(j2 - j1 + 1));
    for (int i = i1; i <= i2; i++)
    {
        for (int j = j1; j <= j2; j++)
        {
            B[i - i1][j - j1] = A[i][j];
        }
    }
    return B;
}

Matrix augment(const Matrix &A, const Matrix &B)
{
    if (isEmpty(A) || isEmpty(B)) throw invalid_argument("Matrix is empty");
    if (A.size() != B.size()) throw invalid_argument("Row count mismatch");

    Matrix C(A.size(), vector<double>(A[0].size() + B[0].size()));
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++) C[i][j] = A[i][j];
        for (int j = 0; j < B[0].size(); j++) C[i][j + A[0].size()] = B[i][j];
    }
    return C;
}

vector<double> getRow(const Matrix &A, int i)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size()) throw invalid_argument("Invalid row index");
    return A[i];
}

vector<double> getCol(const Matrix &A, int j)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (j < 0 || j >= A[0].size()) throw invalid_argument("Invalid column index");
    vector<double> col(A.size());
    for (int i = 0; i < A.size(); i++) col[i] = A[i][j];
    return col;
}

Matrix nullSpace(const Matrix &A)
{
    Matrix B = rref(A);
    int m = B.size();
    int n = B[0].size();
    vector<int> pivotCols;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (isZero(B[i][j] - 1))
            {
                pivotCols.push_back(j);
                break;
            }
        }
    }

    vector<int> freeCols;
    for (int j = 0; j < n; j++)
    {
        if (find(pivotCols.begin(), pivotCols.end(), j) == pivotCols.end())
        {
            freeCols.push_back(j);
        }
    }

    Matrix nullSpaceVectors;
    for (int freeCol : freeCols)
    {
        vector<double> vec(n, 0);
        vec[freeCol] = 1;
        for (int i = 0; i < m; i++)
        {
            if (!isZero(B[i][freeCol]))
            {
                vec[pivotCols[i]] = -B[i][freeCol];
            }
        }
        nullSpaceVectors.push_back(vec);
    }

    return nullSpaceVectors;
}

Matrix rowSpace(const Matrix &A)
{
    Matrix B = rref(A);
    Matrix rowSpaceVectors;
    for (int i = 0; i < B.size(); i++)
    {
        bool isZeroRow = true;
        for (int j = 0; j < B[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                isZeroRow = false;
                break;
            }
        }
        if (!isZeroRow) rowSpaceVectors.push_back(B[i]);
    }
    return rowSpaceVectors;
}

Matrix columnSpace(const Matrix &A)
{
    return rowSpace(transpose(A));
}

bool linearIndependence(const Matrix &A)
{
    return mrank(A) == A.size();
}

double trace(const Matrix &A)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (A.size() != A[0].size()) throw invalid_argument("Matrix must be square");

    double sum = 0;
    for (int i = 0; i < A.size(); i++)
    {
        sum += A[i][i];
    }
    return sum;
}

double determinant(const Matrix &A)
{   
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    else if (!isSquare(A)) throw invalid_argument("Matrix must be square");

    Matrix B = A;
    double detMult = 1;
    for (int i = 0; i < A.size(); i++)
    {
        int colIndex = 0;
        double pivotMult = 0;
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                pivotMult = B[i][j];
                colIndex = j;
                break;
            }
        }
        if (isZero(pivotMult)) return 0;
        
        for (int j = 0; j < A[0].size(); j++) B[i][j] /= pivotMult;
        detMult *= pivotMult;

        for (int k = 0; k < A.size(); k++)
        {
            if (k != i && !isZero(B[k][colIndex]))
            {
                double factor = B[k][colIndex];
                for (int l = 0; l < A[0].size(); l++)
                {
                    B[k][l] -= factor * B[i][l];
                }
            }
        }
    }


    vector<int> unsorted;

    for (int i = 0; i < A.size(); i++)
    {
        int pivotIndex = A[0].size();
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                pivotIndex = j;
                break;
            }
        }
        if (pivotIndex == A[0].size()) return 0;
        unsorted.push_back(pivotIndex);
    }

    for (int i = 0; i < unsorted.size(); i++)
    {
        while (unsorted[i] != i)
        {
            swap(unsorted[i], unsorted[unsorted[i]]);
            detMult *= -1;
        }
    }

    return detMult;
}

int mrank(const Matrix &A)
{
    Matrix B = rref(A);
    int r = 0;
    for (int i = 0; i < B.size(); i++)
    {
        bool isZeroRow = true;
        for (int j = 0; j < B[0].size(); j++)
        {
            if (!isZero(B[i][j]))
            {
                isZeroRow = false;
                break;
            }
        }
        if (!isZeroRow) r++;
    }
    return r;
}

double get(const Matrix &A, int i, int j)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size() || j < 0 || j >= A[0].size()) throw invalid_argument("Invalid indices");
    return A[i][j];
}

//helpers
int rows(const Matrix &A)
{
    return A.size();
}

int cols(const Matrix &A)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    return A[0].size();
}

//Matrix manipulations
void swapCols(Matrix &A, int i, int j)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A[0].size() || j < 0 || j >= A[0].size()) throw invalid_argument("Invalid column indices");
    for (int k = 0; k < A.size(); k++) swap(A[k][i], A[k][j]);
}

void swapRows(Matrix &A, int i, int j)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size() || j < 0 || j >= A.size()) throw invalid_argument("Invalid row indices");
    swap(A[i], A[j]);
}

void scaleCol(Matrix &A, int i, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A[0].size()) throw invalid_argument("Invalid column index");
    for (int j = 0; j < A.size(); j++) A[j][i] *= k;
}

void scaleRow(Matrix &A, int i, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size()) throw invalid_argument("Invalid row index");
    for (int j = 0; j < A[0].size(); j++) A[i][j] *= k;
}

void addCols(Matrix &A, int i, int j, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A[0].size() || j < 0 || j >= A[0].size()) throw invalid_argument("Invalid column indices");
    for (int l = 0; l < A.size(); l++) A[l][j] += k * A[l][i];
}

void addRows(Matrix &A, int i, int j, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size() || j < 0 || j >= A.size()) throw invalid_argument("Invalid row indices");
    for (int l = 0; l < A[0].size(); l++) A[j][l] += k * A[i][l];
}

void newRow(Matrix &A, int i, const vector<double> &B)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i > A.size()) throw invalid_argument("Invalid row index");
    if (B.size() != A[0].size()) throw invalid_argument("Row size mismatch");
    A.insert(A.begin() + i, B);
}

void newCol(Matrix &A, int j, const vector<double> &B)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (j < 0 || j > A[0].size()) throw invalid_argument("Invalid column index");
    if (B.size() != A.size()) throw invalid_argument("Column size mismatch");
    for (int i = 0; i < A.size(); i++) A[i].insert(A[i].begin() + j, B[i]);
}

void deleteRow(Matrix &A, int i)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size()) throw invalid_argument("Invalid row index");
    A.erase(A.begin() + i);
}

void deleteCol(Matrix &A, int j)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (j < 0 || j >= A[0].size()) throw invalid_argument("Invalid column index");
    for (int i = 0; i < A.size(); i++) A[i].erase(A[i].begin() + j);
}

void setRow(Matrix &A, int i, const vector<double> &B)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size()) throw invalid_argument("Invalid row index");
    if (B.size() != A[0].size()) throw invalid_argument("Row size mismatch");
    A[i] = B;
}

void setCol(Matrix &A, int j, const vector<double> &B)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (j < 0 || j >= A[0].size()) throw invalid_argument("Invalid column index");
    if (B.size() != A.size()) throw invalid_argument("Column size mismatch");
    for (int i = 0; i < A.size(); i++) A[i][j] = B[i];
}

void setVal(Matrix &A, int i, int j, double k)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    if (i < 0 || i >= A.size() || j < 0 || j >= A[0].size()) throw invalid_argument("Invalid indices");
    A[i][j] = k;
}

//Matrix Classifications
bool isSquare(const Matrix &A)
{
    if (isEmpty(A)) throw invalid_argument("Matrix is empty");
    return A.size() == A[0].size();
}

bool isIdentity(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if ((i == j && !isZero(A[i][j] - 1)) || (i != j && !isZero(A[i][j]))) return false;
        }
    }
    return true;
}

bool isSymmetric(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(A[i][j] - A[j][i])) return false;
        }
    }
    return true;
}

bool isSkewSymmetric(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (!isZero(A[i][j] + A[j][i])) return false;
        }
    }
    return true;
}

bool isDiagonal(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (i != j && !isZero(A[i][j])) return false;
        }
    }
    return true;
}

bool isUpperTriangular(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (i > j && !isZero(A[i][j])) return false;
        }
    }
    return true;
}

bool isLowerTriangular(const Matrix &A)
{
    if (!isSquare(A)) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (i < j && !isZero(A[i][j])) return false;
        }
    }
    return true;
}

bool isOrthogonal(const Matrix &A)
{
    if (!isSquare(A)) return false;
    Matrix At = transpose(A);
    Matrix I = multiply(At, A);
    return isIdentity(I);
}

bool isNormal(const Matrix &A)
{
    if (!isSquare(A)) return false;
    Matrix At = transpose(A);
    Matrix AAt = multiply(A, At);
    Matrix AtA = multiply(At, A);
    return isEqual(AAt, AtA);
}

bool isIdempotent(const Matrix &A)
{
    if (!isSquare(A)) return false;
    Matrix A2 = power(A, 2);
    return isEqual(A2, A);
}

bool isNilpotent(const Matrix &A)
{
    if (!isSquare(A)) return false;
    Matrix Ak = identity(A.size());
    for (int k = 1; k <= A.size(); k++)
    {
        Ak = multiply(Ak, A);
        if (isEqual(Ak, zero(A.size(), A[0].size()))) return true;
    }
    return false;
}

bool isInvolutory(const Matrix &A)
{
    if (!isSquare(A)) return false;
    Matrix A2 = power(A, 2);
    return isEqual(A2, identity(A.size()));
}

void printMatrix(const Matrix &A)
{
    cout << "\n\n";
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (isZero(A[i][j])) cout << 0 << " ";
            else cout << A[i][j] << " ";
        }
        cout << "\n";
    }
    cout << "\n\n";
}

bool isEmpty(const Matrix &A)
{
    return A.empty() || A[0].empty();
}

bool isEqual(const Matrix &A, const Matrix &B)
{
    if (isEmpty(A) || isEmpty(B)) throw invalid_argument("Matrix is empty");
    if (A.size() != B.size() || A[0].size() != B[0].size()) return false;
    for (int i = 0; i < A.size(); i++)
    {
        for (int j = 0; j < A[0].size(); j++)
        {
            if (abs(A[i][j] - B[i][j]) > EPS * max({1.0, abs(A[i][j]), abs(B[i][j])})) return false;
        }
    }
    return true;
}

bool isZero(double x)
{
    return abs(x) < EPS;
}
