#include "Ethereum.h"
#include <iostream>

Ethereum::Ethereum(double initialBalance) : Token("ETH", initialBalance) {
}

void Ethereum::transfer(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        std::cout << "Transferred " << amount << " ETH" << std::endl;
    } else {
        std::cout << "Invalid transfer amount or insufficient balance!" << std::endl;
    }
}

double Ethereum::getFee() {
    // Ethereum has a dynamic fee based on network congestion (simplified as 0.01 ETH)
    return 0.01;
}

