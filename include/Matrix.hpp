#pragma once
#include <vector>

using namespace std;
using Matrix = vector<vector<double>>;

Matrix readMatrix ();

//Matrix initialization
Matrix identity(int n);
Matrix zero(int r, int c);
Matrix diagonal(const vector<double> &v);

//Matrix operations
Matrix add(const Matrix &A, const Matrix &B);
Matrix multiply(const Matrix &A, const Matrix &B);
Matrix transpose(const Matrix &A);
Matrix rref(const Matrix &A);
Matrix adjoint(const Matrix &A);
Matrix inverse(const Matrix &A);
double cofactor(const Matrix &A, int row, int col);
Matrix scale(const Matrix &A, double k);
Matrix power(const Matrix &A, int n);
Matrix kronecker(const Matrix &A, const Matrix &B);
Matrix subMatrix(const Matrix &A, int i1, int i2, int j1, int j2);
Matrix augment(const Matrix &A, const Matrix &B);
vector<double> getRow(const Matrix &A, int i);
vector<double> getCol(const Matrix &A, int j);
Matrix nullSpace(const Matrix &A);
Matrix rowSpace(const Matrix &A);
Matrix columnSpace(const Matrix &A);
bool linearIndependence(const Matrix &A);
double trace(const Matrix&A);
double determinant(const Matrix&A);
int mrank(const Matrix &A);
double get(const Matrix &A, int i, int j);

//helpers
int rows(const Matrix &A);
int cols(const Matrix &A);

//Matrix manipulations
void swapCols(Matrix &A, int i, int j);
void swapRows(Matrix &A, int i, int j);
void scaleCol(Matrix &A, int i, double k);
void scaleRow(Matrix &A, int i, double k);
void addCols(Matrix &A, int i, int j, double k);
void addRows(Matrix &A, int i, int j, double k);
void newRow(Matrix &A, int i, const vector<double> &B);
void newCol(Matrix &A, int j, const vector<double> &B);
void deleteRow(Matrix &A, int i);
void deleteCol(Matrix &A, int j);
void setRow(Matrix &A, int i, const vector<double> &B);
void setCol(Matrix &A, int j, const vector<double> &B);
void setVal(Matrix &A, int i, int j, double k);

//Matrix Classifications
bool isSquare(const Matrix &A);
bool isIdentity(const Matrix &A);
bool isSymmetric(const Matrix &A);
bool isSkewSymmetric(const Matrix &A);
bool isDiagonal(const Matrix &A);
bool isUpperTriangular(const Matrix &A);
bool isLowerTriangular(const Matrix &A);
bool isOrthogonal(const Matrix &A);
bool isNormal(const Matrix &A);
bool isIdempotent(const Matrix &A);
bool isNilpotent(const Matrix &A);
bool isInvolutory(const Matrix &A);

//miscellaneous
void printMatrix(const Matrix &A);
bool isEmpty(const Matrix &A);
bool isEqual(const Matrix &A, const Matrix &B);
bool isZero(double x);

