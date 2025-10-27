#pragma once

#include "vector.hpp"
#include "matrix.hpp"
#include <string>
#include <vector>

// Types of components in our circuit
enum CompType {
    resistor,
    voltage, 
    current
};

// Represents ONE circuit component (resistor, voltage source, etc.)
class Component {
private:
    std::string name;  // e.g., "R1", "V1"
    unsigned int n1;   // First connected node
    unsigned int n2;   // Second connected node  
    double value;      // Resistance, voltage, or current value
    CompType type;     // What kind of component

public:
    // Constructor - creates a component with all its properties
    Component(const std::string& name, unsigned int n1, unsigned int n2, 
              double value, CompType type);
    
    // Getters - allow other code to read component properties
    std::string getName() const;
    unsigned int getN1() const; 
    unsigned int getN2() const;
    double getValue() const;
    CompType getType() const;
};

// Represents a WHOLE circuit with multiple components
class Circuit {
private:
    // Counters - track how many of each component type
    unsigned int nC;  // Total components
    unsigned int nR;  // Number of resistors
    unsigned int nV;  // Number of voltage sources
    unsigned int nI;  // Number of current sources  
    unsigned int nN;  // Number of nodes (connection points)
    
    std::vector<Component> comp;  // Vector storing all components (AUTO-MANAGES MEMORY!)

public:
    // Constructors
    Circuit();                              // Empty circuit
    Circuit(const std::string& filename);   // Circuit from file
    
    // Destructor - automatically cleans up memory (thanks to vector!)
    ~Circuit() = default;                   // Vector handles cleanup automatically
    
    // Main function - analyzes circuit and prints results
    void analyse() const;
    
    // Load circuit description from file
    void loadFromFile(const std::string& filename);
    
    // Getters - allow reading circuit statistics
    unsigned int getTotalComponents() const;
    unsigned int getResistorCount() const;
    unsigned int getVoltageSourceCount() const; 
    unsigned int getCurrentSourceCount() const;
    unsigned int getNodeCount() const;
    
    // Get component by index (useful for analysis)
    const Component& getComponent(unsigned int index) const;
};

// Helper function - solves matrix equations (used internally)
Vector solveLinearSystem(Matrix A, Vector b);