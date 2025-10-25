#ifndef INPUT_VALIDATOR_H
#define INPUT_VALIDATOR_H

#include <iostream>
#include <string>
#include <limits>
#include <type_traits>
#include <sstream>

class InputValidator {
public:
    // Template function for type-safe input validation
    template<typename T>
    static T getValidInput(const std::string& prompt, T minValue = std::numeric_limits<T>::lowest(), 
                          T maxValue = std::numeric_limits<T>::max()) {
        T value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                if (value >= minValue && value <= maxValue) {
                    return value;
                } else {
                    std::cout << "Input out of range. Please enter a value between " 
                              << minValue << " and " << maxValue << std::endl;
                }
            } else {
                std::cout << "Invalid input. Please enter a valid number." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
    
    // Specialized function for string input with validation
    static std::string getStringInput(const std::string& prompt, bool allowEmpty = false) {
        std::string input;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, input);
            
            if (!input.empty() || allowEmpty) {
                return input;
            } else {
                std::cout << "Input cannot be empty. Please try again." << std::endl;
            }
        }
    }
    
    // Clear input buffer
    static void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    // Validate menu choice
    static int getMenuChoice(int minChoice, int maxChoice) {
        return getValidInput<int>("Enter your choice: ", minChoice, maxChoice);
    }
    
    // Validate positive double for amounts
    static double getPositiveAmount(const std::string& prompt) {
        return getValidInput<double>(prompt, 0.0, std::numeric_limits<double>::max());
    }
};

#endif // INPUT_VALIDATOR_H

