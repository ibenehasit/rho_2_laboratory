#include "circuit.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>

// === COMPONENT CLASS IMPLEMENTATION ===

// Constructor - sets up a component with all its properties
Component::Component(const std::string& compName, unsigned int node1, 
                   unsigned int node2, double compValue, CompType compType)
    : name(compName), n1(node1), n2(node2), value(compValue), type(compType) {
}

// Getters - simple functions that return component properties
std::string Component::getName() const { return name; }
unsigned int Component::getN1() const { return n1; }
unsigned int Component::getN2() const { return n2; } 
double Component::getValue() const { return value; }
CompType Component::getType() const { return type; }

// === CIRCUIT CLASS IMPLEMENTATION ===

// Default constructor - creates empty circuit
Circuit::Circuit() : nC(0), nR(0), nV(0), nI(0), nN(0) {
    // Vector is automatically initialized empty - nothing to do!
}

// File constructor - creates circuit from description file
Circuit::Circuit(const std::string& filename) : nC(0), nR(0), nV(0), nI(0), nN(0) {
    loadFromFile(filename);
}

// Destructor - NOT NEEDED! Vector automatically cleans itself up
// Circuit::~Circuit() is defaulted in the header

// Load circuit from file
void Circuit::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    
    // Clear existing data
    comp.clear();           // Empty the vector
    nR = nV = nI = nN = 0; // Reset all counters
    
    std::string name;
    unsigned int node1, node2;
    double value;
    
    // Single pass: read each component and add it to our vector
    while (file >> name >> node1 >> node2 >> value) {
        CompType type;
        
        // Determine component type from first letter of name
        switch(name[0]) {
            case 'R': 
                type = resistor; 
                nR++;
                break;
            case 'V': 
                type = voltage; 
                nV++;
                break;
            case 'I': 
                type = current; 
                nI++;
                break;
            default: 
                throw std::runtime_error("Unknown component type: " + name);
        }
        
        // Add component to vector - automatically constructs it with parameters
        comp.emplace_back(name, node1, node2, value, type);
        
        // Track the highest node number we've seen
        if (node1 > nN) nN = node1;
        if (node2 > nN) nN = node2;
    }
    
    nN++; // Convert from highest node number to total node count
    nC = comp.size(); // Total components = number of elements in vector
    file.close();
}

// Getters - return circuit statistics
unsigned int Circuit::getTotalComponents() const { return nC; }
unsigned int Circuit::getResistorCount() const { return nR; }
unsigned int Circuit::getVoltageSourceCount() const { return nV; }
unsigned int Circuit::getCurrentSourceCount() const { return nI; }
unsigned int Circuit::getNodeCount() const { return nN; }

// Get a specific component by index
const Component& Circuit::getComponent(unsigned int index) const {
    if (index >= comp.size()) {
        throw std::out_of_range("Component index out of range");
    }
    return comp[index];
}

// Analyse circuit - THIS IS WHERE THE MAGIC HAPPENS
void Circuit::analyse() const {
    unsigned int n1, n2, i, cV;
    double value, g;
    
    // Create matrices and vectors for the equation system: A * X = Z
    Matrix A(nN + nV, nN + nV);  // Conductance matrix
    Vector Z(nN + nV);           // Source vector
    Vector X(nN + nV);           // Solution vector (node voltages + currents)
    
    // Initialize matrices and vectors to zero
    for (i = 0; i < nN + nV; i++) {
        for (unsigned int j = 0; j < nN + nV; j++) {
            A[i][j] = 0.0;
        }
        Z[i] = 0.0;
    }
    
    // Build nodal analysis equations
    for (i = 0, cV = 0; i < nC; i++) {
        const Component& component = comp[i];
        n1 = component.getN1();
        n2 = component.getN2();
        value = component.getValue();
        
        switch (component.getType()) {
            case resistor: 
                g = 1.0 / value;  // Conductance = 1 / Resistance
                A[n1][n2] -= g;
                A[n2][n1] -= g;
                A[n1][n1] += g;
                A[n2][n2] += g;
                break;
                
            case voltage: 
                A[n1][cV + nN] = 1.0;
                A[cV + nN][n1] = 1.0;
                A[n2][cV + nN] = -1.0;
                A[cV + nN][n2] = -1.0;
                Z[cV + nN] = -value;
                cV++;
                break;
                
            case current: 
                Z[n1] -= value;
                Z[n2] += value;
                break;
        }
    }
    
    // Node 0 is ground and is treated differently (reference node)
    for (i = 0; i < nN + nV; i++) {
        A[0][i] = 0.0;
        A[i][0] = 0.0;
    }
    A[0][0] = 1.0;
    Z[0] = 0.0;
    
    // Solve the linear system: A * X = Z
    X = solveLinearSystem(A, Z);
    
    // Display results
    std::cout << "----------------------------" << std::endl;
    std::cout << " Voltage sources: " << nV << std::endl;
    std::cout << " Current sources: " << nI << std::endl;
    std::cout << "       Resistors: " << nR << std::endl;
    std::cout << "           Nodes: " << nN << std::endl;
    std::cout << "----------------------------" << std::endl;
    
    for (i = 0; i < nN; i++) {
        printf(" Node %3u = %10.6lf V\n", i, X[i]);
    }
    std::cout << "----------------------------" << std::endl;
    
    if (nV) {
        for (i = 0, cV = 0; i < nC; i++) {
            if (comp[i].getType() == voltage) {
                printf(" I(%s)    = %10.6lf A\n", comp[i].getName().c_str(), X[nN + cV++]);
            }
        }
        std::cout << "----------------------------" << std::endl;
    }
}

Vector solveLinearSystem(Matrix A, Vector b) {
    // Note: This function overwrites the contents of A and b
    unsigned int i, j, k;
    double mult, sum;
    Vector x(b.getLength());
    
    // Reduce to upper triangular form using Gaussian elimination
    for (i = 0; i < A.getRows() - 1; i++) {
        for (j = i + 1; j < A.getRows(); j++) {
            if (A[i][i] == 0.0) {
                throw std::runtime_error("Matrix is singular - cannot solve");
            }
            mult = -A[j][i] / A[i][i];
            for (k = i; k < A.getCols(); k++) {
                A[j][k] += mult * A[i][k];
            }
            b[j] += mult * b[i];
        }
    }
    
    // Back substitution to find solution vector x
    for (i = A.getRows() - 1; i != static_cast<unsigned int>(-1); i--) {
        for (j = i + 1, sum = 0.0; j < A.getCols(); j++) {
            sum += A[i][j] * x[j];
        }
        x[i] = (b[i] - sum) / A[i][i];
    }
    
    return x;
}