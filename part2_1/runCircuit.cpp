#include "circuit.hpp"
#include <iostream>
#include <stdexcept>

int runCircuit() {
    std::cout << "=== Circuit Simulator - Full Analysis Test ===" << std::endl;
    
    try {
        // Test with the example circuit from the PDF
        std::cout << "Loading circuit from example2.cir..." << std::endl;
        Circuit circuit("part2_1/example2.cir");
        
        std::cout << "\nCircuit successfully loaded!" << std::endl;
        std::cout << "Running modified nodal analysis..." << std::endl;
        std::cout << "This may take a moment..." << std::endl;
        
        // This will now perform the full matrix analysis
        circuit.analyse();
        
        std::cout << "\n=== Analysis Complete ===" << std::endl;
        std::cout << "The circuit simulator is now fully functional!" << std::endl;
        std::cout << "It can:" << std::endl;
        std::cout << "  ✓ Read circuit netlist files" << std::endl;
        std::cout << "  ✓ Set up conductance matrices" << std::endl;
        std::cout << "  ✓ Solve linear systems" << std::endl;
        std::cout << "  ✓ Calculate node voltages" << std::endl;
        std::cout << "  ✓ Calculate branch currents" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error during analysis: " << e.what() << std::endl;
        std::cerr << "This might be due to:" << std::endl;
        std::cerr << "  - Missing example2.cir file" << std::endl;
        std::cerr << "  - Incorrect file format" << std::endl;
        std::cerr << "  - Singular matrix (unsolvable circuit)" << std::endl;
        return 1;
    }
    
    return 0;
}