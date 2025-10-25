#include "Token.h"
#include <iostream>

Token::Token(const std::string& tokenName, double initialBalance) 
    : name(tokenName), balance(initialBalance) {
}

void Token::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        std::cout << "Deposited " << amount << " " << name << std::endl;
    } else {
        std::cout << "Invalid deposit amount!" << std::endl;
    }
}

double Token::getBalance() const {
    return balance;
}

std::string Token::getName() const {
    return name;
}

