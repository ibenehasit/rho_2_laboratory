#pragma once
#include <string>

class Vector {

// Data Structure

private:
	unsigned int length;
	double *element;
	
// Interfaces
	
public:
	Vector(); //default constructor
	Vector(unsigned int nLength); //same as createVector
	Vector(const std::string& filename); // same as createVectorFromFile
	~Vector(); //Destructor & serves same functionality of destroyVector
	
	unsigned int getLength() const; //getter for the length
	void print() const; //Prints the vector contents
	void loadFromFile(const std::string& filename); //loads data from file	
	double& operator[](unsigned int index);
	const double& operator[](unsigned int index) const;
};