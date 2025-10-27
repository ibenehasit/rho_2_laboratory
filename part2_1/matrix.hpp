#pragma once 

#include <string>

class Matrix {
private:
    unsigned int rows;
    unsigned int cols;
    double** element;

public:
    // Constructors and Destructor
    Matrix();                                   // Default constructor
    Matrix(const std::string& filename);        // Create matrix from file
    ~Matrix();                                  // Destructor
    
    // Public Interface Methods
    unsigned int getRows() const;               // Getter for rows
    unsigned int getCols() const;               // Getter for columns
    void print() const;                         // Print matrix contents
    void loadFromFile(const std::string& filename); // Load data from file
    double* operator[](unsigned int row);
    const double* operator[](unsigned int row) const;
    Matrix(unsigned int nRows, unsigned int nCols); 
};

