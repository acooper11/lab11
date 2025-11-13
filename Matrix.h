#ifndef MATRIX_H // MATRIX_H
#define MATRIX_H // MATRIX_H

#include <iostream> // for std::ostream
#include <string> // for std::string
// Matrix class for square matrices of integers
class Matrix {// class Matrix
private: // private members
    int n;// size (n x n)
    int *data; // pointer to matrix data in row-major order

    void allocate(int size); // allocate memory
    void deallocate();// deallocate memory

public: // public members
    Matrix(); // default constructor              
    Matrix(int size); // parameterized constructor
    Matrix(const Matrix &other); // copy constructor
    Matrix& operator=(const Matrix &other); // copy assignment
    ~Matrix(); // destructor

    int size() const; // get size
    int get(int r, int c) const; // get element
    void set(int r, int c, int val); // set element

    int& operator()(int r, int c); // element access (lvalue)
    int operator()(int r, int c) const; // element access (rvalue)

    static bool readTwoMatricesFromFile(const std::string &filename, Matrix &A, Matrix &B); // read two matrices
    void print(std::ostream &os = std::cout) const; // print matrix

    Matrix operator+(const Matrix &other) const; // matrix addition
    Matrix operator*(const Matrix &other) const; // matrix multiplication

    int sumMainDiagonal() const; // sum of main diagonal
    int sumSecondaryDiagonal() const; // sum of secondary diagonal

    Matrix swappedRows(int r1 = 0, int r2 = 1) const; // returns a copy with swapped rows
    Matrix swappedCols(int c1 = 0, int c2 = 1) const; // returns a copy with swapped columns

    Matrix updatedElement(int r = 0, int c = 0, int val = 100) const; // returns a copy with updated element
};

#endif // MATRIX_H