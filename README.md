# Linear Algebra Engine

This project is a linear algebra engine implemented in C++ using only STL
It has 54 callable functions which do various things related to matrices like:
=> initialisation
=> operations
=> modifications of the same matrix (manipulations)
=> classifying (eg. square matrix, symmetric)

## Features
Hassle free matrix operations like:
1. Adding two matrices
2. Multiplying two matrices
3. Transposing a matrix
4. Finding the trace, determinant, rank of a matrix
5. Finding the inverse of a matrix
6. Finding the Reduced Row Echelon Form of a matrix
7. Finding cofactor of a cell of a matrix
8. Finding the adjoint of a matrix
9. scaling all elements of matrix
10. raising a matrix to a power (non negative)
11. computing the Kronecker product of two matrices
12. extracting a submatrix from a matrix
13. augmenting two matrices
14. getting a row, column of a matrix as vector<double>
15. Finding the basis for the null space, row space, column space of a matrix
16. Finding linear dependence of the rows or columns of a matrix
17. accessing a cell value of the matrix

Modifying matrix by:
1. changing specific cell's values
2. changing a particular row or column
3. adding new / deleting row or column
4. swapping two rows or columns

Classifying matrices based on their properties:
1. no of rows = no cols
2. all elements are zero (null matrix)
3. all diagonal elements are 1 and all other elements are 0 (identity matrix)
4. matrix is symmetric (equal to its transpose)
5. matrix is skew-symmetric (equal to the negative of its transpose)
6. all non diagonal elements are 0 (diagonal matrix)
7. matrix is orthogonal (transpose is equal to inverse)
8. for cells i, j : a[i][j] = 0 for all : i < j (upper triangular matrix) i > j (lower triangular matrix)
9. other properties like Normal, Idempotent, Nilpotent, Involutory etc.

Initializing new matrices based on general properties like:
1. creating a zero matrix of a given size
2. creating an identity matrix of a given size
3. creating a diagonal matrix with specified diagonal elements


## Project structure
/include
-- matrix.hpp (contains the matrix class and its declaration of methods)

/source
-- matrix.cpp (contains the definition of the matrix class and its methods)

/main
--main.cpp (contains the main function and example usage where user can experiment with the library and understand its usage)

/tests
-- test_arithmetic.cpp (contains the test cases for arithmetic operations)
-- test_classifications.cpp (contains the test cases for classifying matrices)
-- test_elimination.cpp (contains the test cases for elimination operations)
-- test_manipulations.cpp (contains the test cases for manipulating matrices)
-- test_spaces.cpp (contains the test cases for row, column, and null space of matrices)
-- test_validation.cpp (contains the test cases for validating matrix operations like edge cases and invalid inputs exception handling etc.)

## Requirements
C++11 or later

## Getting started
I would recommend to start with /main/main.cpp and play around with all the functions
Then take some look at the code /source/matrix.cpp to understand the way of implementation
Then to look at the tests and proceed builing it.

to run main, paste this in terminal, project root directory:

g++ -std=c++17 -Iinclude main/main.cpp source/Matrix.cpp -o engine
./engine

to simulate the test, in terminal:
Run from the project root directory

mkdir -p build

(Compiling and running each test independently)

for file in tests/test_*.cpp; do
    name=$(basename "$file" .cpp)
    g++ -std=c++17 -Iinclude "$file" source/Matrix.cpp -o "build/$name" || exit 1
    "./build/$name" || exit 1
done

## Matrix conventions and numerical limitations
The matrix class follows standard mathematical conventions for matrix operations. It assumes that the input matrices are well-formed and that the operations are performed within the bounds of the matrix dimensions. 

Numerical limitations may arise due to floating-point precision issues in certain operations.
The major causes may be due to the lack of variable tolerance in comparisons.
eg. matrix: 1e-15     0
              0   1e-15
    is considered a scaled identity matrix whereas the engine considers it as a zero matrix.

implementing variable tolerance may seem necessary for perfect outputs and making sure the engine is not a couse for wrongs while implemented in another project, but doing so is beyond the scope of this project.

the cells of matrix cannot take very large values and is limited by type double (8 bytes in most systems).