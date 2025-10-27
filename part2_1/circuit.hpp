#pragma once

#include "vector.hpp"
#include "matrix.hpp"
#include <string>
#include <vector>

// component types
enum CompType {
    resistor,
    voltage, 
    current
};

// circuit components class
class Component {
private:
    std::string name;  // for example, "R1", "V1"
    unsigned int n1;   // first connected node
    unsigned int n2;   // second connected node  
    double value;      // resistance, voltage, or current value
    CompType type;     // type of component
public:
    // Constructor 
    Component(const std::string& name, unsigned int n1, unsigned int n2, 
              double value, CompType type);
    
    // getters
    std::string getName() const;
    unsigned int getN1() const; 
    unsigned int getN2() const;
    double getValue() const;
    CompType getType() const;
};

// Represents the whole circuit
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
    Circuit();                             
    Circuit(const std::string& filename);   
    
    // Destructor 
    ~Circuit() = default;                   
    
    void analyse() const;
    
    void loadFromFile(const std::string& filename);
    
    // getters
    unsigned int getTotalComponents() const;
    unsigned int getResistorCount() const;
    unsigned int getVoltageSourceCount() const; 
    unsigned int getCurrentSourceCount() const;
    unsigned int getNodeCount() const;
    
    // Get component by index
    const Component& getComponent(unsigned int index) const;
};

// Helper function - solves matrix equations (used internally)
Vector solveLinearSystem(Matrix A, Vector b);