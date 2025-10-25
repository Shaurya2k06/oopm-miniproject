#ifndef WALLET_H
#define WALLET_H

#include "Token.h"
#include "Transaction.h"
#include <vector>
#include <string>
#include <memory>

class Wallet {
private:
    std::string ownerName;
    std::vector<std::unique_ptr<Token>> tokens;
    std::vector<Transaction> history;

public:
    Wallet(const std::string& owner);
    ~Wallet() = default;
    
    void addToken(std::unique_ptr<Token> token);
    void deposit(const std::string& tokenName, double amount);
    void send(const std::string& tokenName, Wallet& receiver, double amount);
    void showBalance() const;
    void showHistory() const;
    std::string getOwnerName() const;
    Token* findToken(const std::string& tokenName) const;
};

#endif // WALLET_H

