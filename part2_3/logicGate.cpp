#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

class LogicCircuit {
private:
    std::vector<std::vector<int>> andGateRequirements;

    void loadBehaviorFromFile(const std::string& filename) {
        // Reads the config file and populates andGateRequirements
        std::ifstream file(filename);
        std::string line;
        
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            std::istringstream iss(line);
            std::vector<int> gateRequirements;
            std::string token;
            
            for (int i = 0; i < 3; i++) {
                if (iss >> token) {
                    if (token == "1") gateRequirements.push_back(1);
                    else if (token == "0") gateRequirements.push_back(0);
                    else if (token == "x" || token == "X") gateRequirements.push_back(-1);
                }
            }
            
            if (gateRequirements.size() == 3) {
                andGateRequirements.push_back(gateRequirements);
            }
        }
        file.close();
    }

public:
    // constructor - loads circuit behavior from file
    LogicCircuit(const std::string& filename) {
        loadBehaviorFromFile(filename);
    }
    
    //evaluates circuit with given inputs
    bool evaluate(bool userA, bool userB, bool userC) {
        // DATA STRUCTURE 2: AND-to-OR mapping is handled here
        std::vector<bool> activatedANDGates;
        
        for (const auto& requirements : andGateRequirements) {
            bool gateActivates = true;
            
            // Check each requirement against user inputs
            if (requirements[0] != -1) {
                if ((requirements[0] == 1 && !userA) || 
                    (requirements[0] == 0 && userA)) {
                    gateActivates = false;
                }
            }
            
            if (gateActivates && requirements[1] != -1) {
                if ((requirements[1] == 1 && !userB) ||
                    (requirements[1] == 0 && userB)) {
                    gateActivates = false;
                }
            }
            
            if (gateActivates && requirements[2] != -1) {
                if ((requirements[2] == 1 && !userC) ||
                    (requirements[2] == 0 && userC)) {
                    gateActivates = false;
                }
            }
            
            activatedANDGates.push_back(gateActivates);
        }
        
        // OR gate logic: if ANY AND gate activates, output is true
        for (bool activated : activatedANDGates) {
            if (activated) return true;
        }
        return false;
    }
    
    // user changes inputs a b and c
    void runInteractive() {
        std::cout << "\n=== Circuit Simulator ===" << std::endl;
        std::cout << "Enter inputs to test the circuit!\n" << std::endl;
        
        while (true) {
            int a, b, c;
            std::cout << "Enter A B C (0 or 1): ";
            std::cin >> a >> b >> c;
            
            if (a < 0 || a > 1 || b < 0 || b > 1 || c < 0 || c > 1) {
                std::cout << "Invalid! Use 0 or 1.\n";
                continue;
            }
            
            bool result = evaluate(a == 1, b == 1, c == 1);
            std::cout << "A=" << a << ", B=" << b << ", C=" << c;
            std::cout << " : Output X = " << result << std::endl;
            
            std::cout << "Test again? (y/n): ";
            char choice;
            std::cin >> choice;
            if (choice == 'n' || choice == 'N') break;
        }
    }
    
    // Utility method
    int getGateCount() const {
        return andGateRequirements.size();
    }
};

int runLogicGate() {
    // Create circuit with behavior from file
    LogicCircuit circuit("exampleCircuit.txt");
    
    // Use the circuit
    circuit.runInteractive();
    
    return 0;
}