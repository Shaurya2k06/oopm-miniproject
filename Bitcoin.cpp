#include "Bitcoin.h"
#include <iostream>

Bitcoin::Bitcoin(double initialBalance) : Token("BTC", initialBalance) {
}

void Bitcoin::transfer(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        std::cout << "Transferred " << amount << " BTC" << std::endl;
    } else {
        std::cout << "Invalid transfer amount or insufficient balance!" << std::endl;
    }
}

double Bitcoin::getFee() {
    // Bitcoin has a fixed fee of 0.1 BTC
    return 0.1;
}

