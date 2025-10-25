#ifndef BITCOIN_H
#define BITCOIN_H

#include "Token.h"

class Bitcoin : public Token {
public:
    Bitcoin(double initialBalance = 0.0);
    
    // Override virtual methods - demonstrating polymorphism
    void transfer(double amount) override;
    double getFee() override;
};

#endif // BITCOIN_H

