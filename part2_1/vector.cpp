#include "vector.hpp"
#include <iostream>
#include <fstream>

//creates a vector of a specified size

Vector::Vector(unsigned int nLength) : length(nLength) {
    element = new double[length]();  // Initialize to zeros
    std::cout << "Vector length constructor called (" << length << " elements)\n";
}

// file constructor definition
// creates vector from file data

Vector::Vector(const std::string& filename) :length(0), element(nullptr){
	loadFromFile(filename);
	std::cout << "Vector file constructor called (" << length << " elements from " << filename << ")\n";

}

//destructor

Vector::~Vector() {
	delete[] element;
	std::cout << "Vector destructor called (" << length << ") elements have been freed \n"; 
}

//getLength - public getter of private length variable

unsigned int Vector::getLength() const {
	return length;
}

//print - displays vector contents
void Vector::print() const {
	std::cout << "Vector contents (" << length << " elements):\n";
	for (unsigned int  i = 0; i < length; i++){
		std::cout << " [" << i << "] = " <<  element[i] << "\n";
	}
}

//load from file - reads the vector data from the file

void Vector::loadFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if(!file.is_open()) {
		std::cerr << "Error: something's wrong with file: " << filename << "\n";
		return;
	}

	//counts file elements
	double value;
	unsigned int count = 0;
	while (file >> value) {
		count++;
	}

	// reset the file 
	file.clear();
	file.seekg(0); //same as rewind();

	delete[] element; //frees existing memory
	length = count;
	element = new double[length];

	//read the elements
	for (unsigned int i = 0; i < length && file >> value; i++) {
		element[i] = value;
	}

	file.close();
}

double& Vector::operator[](unsigned int index) {
    if (index >= length) {
        throw std::out_of_range("Vector index out of range");
    }
    return element[index];
}

const double& Vector::operator[](unsigned int index) const {
    if (index >= length) {
        throw std::out_of_range("Vector index out of range");
    }
    return element[index];
}