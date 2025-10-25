#ifndef TOKEN_H
#define TOKEN_H

#include <string>

class Token {
protected:
    std::string name;
    double balance;

public:
    Token(const std::string& tokenName, double initialBalance = 0.0);
    virtual ~Token() = default;
    
    // Pure virtual methods - demonstrating abstraction
    virtual void transfer(double amount) = 0;
    virtual double getFee() = 0;
    
    // Concrete methods
    void deposit(double amount);
    double getBalance() const;
    std::string getName() const;
};

#endif // TOKEN_H

