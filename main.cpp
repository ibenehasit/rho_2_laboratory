#include <iostream>
#include "menu.hpp"

void displayMenu(){
    std::cout << "\n===Welcome to the Ultimate Circuit Simulator===\n";
    std::cout << "This is where the magic happens";
    std::cout << "1. Run the Resistor Circuit Simulator\n";
    std::cout << "2. Run the Fourier Series Simulator\n";
    std::cout << "3. Run the Logic Gate Simulator\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice (1-4); ";

}

int main(){
    int choice{0};

    while(true) {
        displayMenu();
        std::cin >> choice;

        switch(choice){
            case 1:
                std::cout << "\n--- Starting Resistor Circuit Simulator --- \n";
                runCircuit();
                break;
                
            case 2:
                std::cout << "\n--- Starting Fourier Series Simulator ---\n";
                runC2();
                break;

            case 3:
                std::cout << "\n--- Starting Logic Gate Simulator ---\n";
                runLogicGate();
                break;

            case 4:
               std::cout << "Never mind then. Bye Bye!\n";
               return 0;
               
            default:
                std::cout << "Please enter a number from 1-4\n";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                break;

        }
    }
}