#include "Matrix.h" // include the Matrix class definition
#include <fstream> // for std::ifstream
#include <iomanip> // for std::setw
#include <stdexcept> // for std::invalid_argument, std::out_of_range
#include <sstream> // for std::ostringstream
// Private member functions
void Matrix::allocate(int size) { // allocate memory
    n = size; // set size
    if (n > 0) { // allocate if size positive
        data = new int[n * n]; // allocate memory
    } else { // else set data to nullptr
        data = nullptr; // no data
    }
}
// Deallocate memory
void Matrix::deallocate() { // deallocate memory
    delete[] data; // free memory
    data = nullptr; // set pointer to nullptr
    n = 0; // reset size
}

Matrix::Matrix() : n(0), data(nullptr) {}// default constructor

Matrix::Matrix(int size) : n(0), data(nullptr) { // parameterized constructor
    if (size < 0) throw std::invalid_argument("Matrix size must be non-negative"); // validate size
    allocate(size); // allocate memory
    // initialize to 0
    for (int i = 0; i < n * n; ++i) data[i] = 0;
}

Matrix::Matrix(const Matrix &other) : n(0), data(nullptr) { // copy constructor
    allocate(other.n); // allocate memory
    for (int i = 0; i < n * n; ++i) data[i] = other.data[i]; // copy data
}

Matrix& Matrix::operator=(const Matrix &other) { // copy assignment
    if (this == &other) return *this; // self-assignment check
    deallocate(); // deallocate existing memory
    allocate(other.n); // allocate new memory   
    for (int i = 0; i < n * n; ++i) data[i] = other.data[i]; // copy data
    return *this; // return *this
}

Matrix::~Matrix() { // destructor
    deallocate();   // free memory
}

int Matrix::size() const { return n; } // get size

int Matrix::get(int r, int c) const { // get element
    if (r < 0 || r >= n || c < 0 || c >= n) throw std::out_of_range("Index out of range"); // validate indices
    return data[r * n + c]; // return element
}

void Matrix::set(int r, int c, int val) { // set element
    if (r < 0 || r >= n || c < 0 || c >= n) throw std::out_of_range("Index out of range"); // validate indices
    data[r * n + c] = val; // set element
}

int& Matrix::operator()(int r, int c) { // element access (lvalue)
    if (r < 0 || r >= n || c < 0 || c >= n) throw std::out_of_range("Index out of range"); // validate indices
    return data[r * n + c]; // return reference to element
}

int Matrix::operator()(int r, int c) const { // element access (rvalue)
    if (r < 0 || r >= n || c < 0 || c >= n) throw std::out_of_range("Index out of range"); // validate indices
    return data[r * n + c]; // return element
}


bool Matrix::readTwoMatricesFromFile(const std::string &filename, Matrix &A, Matrix &B) { // read two matrices
    std::ifstream ifs(filename); // open file
    if (!ifs) return false; // check file opened

    int N; // matrix size
    ifs >> N; // read size
    if (!ifs) return false; // check read success
    if (N <= 0) return false; // invalid size

    Matrix m1(N), m2(N); // temporary matrices

    for (int r = 0; r < N; ++r) { // read first matrix
        for (int c = 0; c < N; ++c) { // read element
            int val; // temporary value
            ifs >> val; // read value
            if (!ifs) return false; // check read success
            m1.set(r,c,val); // set element
        }
    }

    for (int r = 0; r < N; ++r) { // read second matrix
        for (int c = 0; c < N; ++c) { // read element
            int val; // temporary value
            ifs >> val; // read value
            if (!ifs) return false; // check read success
            m2.set(r,c,val); // set element
        }
    }

    A = m1; // assign to output parameters
    B = m2; // assign to output parameters
    return true; // success
}

void Matrix::print(std::ostream &os) const { // print matrix
    int width = 1; // determine width for formatting
    for (int i = 0; i < n*n; ++i) { // find max width
        std::ostringstream ss; // string stream
        ss << data[i]; // convert to string
        int len = (int)ss.str().length(); // get length
        if (len > width) width = len; // update width
    }
    width += 2; // add padding

    for (int r = 0; r < n; ++r) { // print rows
        for (int c = 0; c < n; ++c) { // print columns
            os << std::setw(width) << get(r,c); // print element with width
        }
        os << "\n"; // new line after row
    }
}


Matrix Matrix::operator+(const Matrix &other) const { // matrix addition
    if (n != other.n) throw std::invalid_argument("Matrix sizes must match for addition"); // validate sizes
    Matrix res(n); // result matrix
    for (int i = 0; i < n*n; ++i) res.data[i] = data[i] + other.data[i]; // add elements
    return res; // return result
}

Matrix Matrix::operator*(const Matrix &other) const { // matrix multiplication
    if (n != other.n) throw std::invalid_argument("Matrix sizes must match for multiplication"); // validate sizes
    Matrix res(n); // result matrix
    for (int r = 0; r < n; ++r) { // for each row
        for (int c = 0; c < n; ++c) { // for each column
            long long sum = 0; // use long long to prevent overflow
            for (int k = 0; k < n; ++k) { // dot product
                sum += (long long)get(r,k) * other.get(k,c); // accumulate product
            }
            res.set(r,c, static_cast<int>(sum)); // set result element
        }
    }
    return res; // return result
}

int Matrix::sumMainDiagonal() const { // sum of main diagonal
    int s = 0; // sum
    for (int i = 0; i < n; ++i) s += get(i,i); // accumulate diagonal elements
    return s; // return sum
}

int Matrix::sumSecondaryDiagonal() const { // sum of secondary diagonal
    int s = 0; // sum
    for (int i = 0; i < n; ++i) s += get(i, n - 1 - i); // accumulate diagonal elements
    return s; // return sum
}

Matrix Matrix::swappedRows(int r1, int r2) const { // returns a copy with swapped rows
    Matrix copy(*this); // copy
    if (r1 < 0 || r1 >= n || r2 < 0 || r2 >= n) return copy; // validate indices
    if (r1 == r2) return copy; // no swap needed
    for (int c = 0; c < n; ++c) { // swap elements in the rows
        std::swap(copy.data[r1*n + c], copy.data[r2*n + c]); // swap elements
    }
    return copy; // return modified copy
}

Matrix Matrix::swappedCols(int c1, int c2) const { // returns a copy with swapped columns
    Matrix copy(*this); // copy
    if (c1 < 0 || c1 >= n || c2 < 0 || c2 >= n) return copy; // validate indices
    if (c1 == c2) return copy; // no swap needed
    for (int r = 0; r < n; ++r) { // swap elements in the columns
        std::swap(copy.data[r*n + c1], copy.data[r*n + c2]); // swap elements
    }
    return copy; // return modified copy
}

Matrix Matrix::updatedElement(int r, int c, int val) const { // returns a copy with updated element
    Matrix copy(*this); // copy
    if (r < 0 || r >= n || c < 0 || c >= n) return copy; // validate indices
    copy.set(r,c,val); // update element
    return copy; // return modified copy
}
