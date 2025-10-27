#include "matrix.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

// Default constructor - creates empty matrix
Matrix::Matrix() : rows(0), cols(0), element(nullptr) {
    std::cout << "Matrix default constructor called" << std::endl;
}

// File constructor - creates matrix from file data
Matrix::Matrix(const std::string& filename) : rows(0), cols(0), element(nullptr) {
    loadFromFile(filename);
    std::cout << "Matrix file constructor called (" << rows << "x" << cols << " from " << filename << ")" << std::endl;
}

// Destructor - automatically cleans up memory
Matrix::~Matrix() {
    if (element) {
        for (unsigned int i = 0; i < rows; i++) {
            delete[] element[i];
        }
        delete[] element;
    }
    std::cout << "Matrix destructor called (" << rows << "x" << cols << " elements freed)" << std::endl;
}

// Get rows - public getter for private rows member
unsigned int Matrix::getRows() const {
    return rows;
}

// Get columns - public getter for private cols member
unsigned int Matrix::getCols() const {
    return cols;
}

// Print - displays matrix contents in proper rows and columns
void Matrix::print() const {
    std::cout << "Matrix (" << rows << "x" << cols << "):" << std::endl;
    for (unsigned int i = 0; i < rows; i++) {
        for (unsigned int j = 0; j < cols; j++) {
            std::cout << element[i][j] << "\t";
        }
        std::cout << std::endl;
    }
}

// Load from file - FIXED version that properly reads rows and columns
void Matrix::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << filename << std::endl;
        return;
    }
    
    // First pass: determine dimensions by reading line by line
    std::string line;
    unsigned int tempRows = 0;
    unsigned int tempCols = 0;
    
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty()) continue;
        
        std::istringstream iss(line);
        double value;
        unsigned int colCount = 0;
        
        // Count numbers in this line
        while (iss >> value) {
            colCount++;
        }
        
        // Set columns based on first non-empty line
        if (tempCols == 0 && colCount > 0) {
            tempCols = colCount;
        }
        
        // Check for consistent column count
        if (colCount > 0 && colCount != tempCols) {
            std::cerr << "Error: Inconsistent row lengths in matrix file" << std::endl;
            return;
        }
        
        if (colCount > 0) {
            tempRows++;
        }
    }
    
    // Set dimensions
    rows = tempRows;
    cols = tempCols;
    
    // Reset file
    file.clear();
    file.seekg(0);
    
    // Free existing memory
    if (element) {
        for (unsigned int i = 0; i < rows; i++) {
            delete[] element[i];
        }
        delete[] element;
    }
    
    // Allocate new memory if we have valid dimensions
    if (rows > 0 && cols > 0) {
        element = new double*[rows];
        for (unsigned int i = 0; i < rows; i++) {
            element[i] = new double[cols];
        }
        
        // Read the elements
        unsigned int currentRow = 0;
        while (std::getline(file, line) && currentRow < rows) {
            if (line.empty()) continue;
            
            std::istringstream iss(line);
            for (unsigned int j = 0; j < cols; j++) {
                if (!(iss >> element[currentRow][j])) {
                    std::cerr << "Error reading matrix element at row " << currentRow << ", col " << j << std::endl;
                    return;
                }
            }
            currentRow++;
        }
    }
    
    file.close();
}

double* Matrix::operator[](unsigned int row) {
    if (row >= rows) {
        throw std::out_of_range("Matrix row index out of range");
    }
    return element[row];
}

const double* Matrix::operator[](unsigned int row) const {
    if (row >= rows) {
        throw std::out_of_range("Matrix row index out of range");
    }
    return element[row];
}

// Parameterized constructor - creates matrix of specific dimensions
Matrix::Matrix(unsigned int nRows, unsigned int nCols) : rows(nRows), cols(nCols) {
    // Allocate memory for 2D array
    element = new double*[rows];
    for (unsigned int i = 0; i < rows; i++) {
        element[i] = new double[cols]();  // Initialize to zeros
    }
    std::cout << "Matrix dimension constructor called (" << rows << "x" << cols << ")" << std::endl;
}