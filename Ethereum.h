#ifndef ETHEREUM_H
#define ETHEREUM_H

#include "Token.h"

class Ethereum : public Token {
public:
    Ethereum(double initialBalance = 0.0);
    
    // Override virtual methods - demonstrating polymorphism
    void transfer(double amount) override;
    double getFee() override;
};

#endif // ETHEREUM_H

