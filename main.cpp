#include "Matrix.h" // include the Matrix class definition
#include <iostream> // for std::cout, std::cin, std::cerr
#include <string> // for std::string

// Main program to demonstrate Matrix class functionality
int main(int argc, char *argv[]) { // command-line arguments
    std::string filename; // input filename
    if (argc >= 2) { // filename provided as command-line argument
        filename = argv[1];// get filename from command line
    } else { // else filename not provided
        std::cout << "Enter input filename: ";// prompt
        std::getline(std::cin, filename); // read filename
        if (filename.empty()) { // check for empty input
            std::cerr << "No filename provided.\n"; // error message
            return 1; // exit with error code
        }
    }
    // Read two matrices from the specified file
    Matrix A, B; // declare two Matrix objects
    if (!Matrix::readTwoMatricesFromFile(filename, A, B)) { // read matrices
        std::cerr << "Failed to read matrices from file: " << filename << "\n"; // error message
        return 2; // exit with error code
    }

    std::cout << "Matrix A:\n"; // print Matrix A
    A.print(); // default to std::cout
    std::cout << "\nMatrix B:\n"; // print Matrix B
    B.print(); // default to std::cout

    Matrix sum = A + B; // matrix addition
    std::cout << "\nA + B:\n"; // print sum
    sum.print(); // default to std::cout

    Matrix prod = A * B; // matrix multiplication
    std::cout << "\nA * B:\n"; // print product
    prod.print(); // default to std::cout


    std::cout << "\nMatrix A:\n"; // diagonal sums
    std::cout << "Main diagonal sum = " << A.sumMainDiagonal() << "\n"; // main diagonal sum
    std::cout << "Secondary diagonal sum = " << A.sumSecondaryDiagonal() << "\n"; // secondary diagonal sum

    std::cout << "\nrows 0 and 1 swapped:\n"; // swapped rows
    Matrix swappedRowsA = A.swappedRows(0,1); // swap rows 0 and 1
    swappedRowsA.print(); // print modified copy

    std::cout << "\ncolumns 0 and 1 swapped:\n"; // swapped columns
    Matrix swappedColsA = A.swappedCols(0,1); // swap columns 0 and 1
    swappedColsA.print(); // print modified copy

    std::cout << "\nelement (0,0) updated to 100:\n"; // updated element
    Matrix updatedA = A.updatedElement(); // update element (0,0) to 100
    updatedA.print(); // print modified copy

    
    return 0; // successful completion
}