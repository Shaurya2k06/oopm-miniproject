#include "Wallet.h"
#include "Bitcoin.h"
#include "Ethereum.h"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

Wallet::Wallet(const std::string& owner) : ownerName(owner) {
    std::cout << "Wallet created for " << owner << std::endl;
}

void Wallet::addToken(std::unique_ptr<Token> token) {
    tokens.push_back(std::move(token));
}

void Wallet::deposit(const std::string& tokenName, double amount) {
    Token* token = findToken(tokenName);
    if (token) {
        token->deposit(amount);
    } else {
        std::cout << "Token " << tokenName << " not found in wallet!" << std::endl;
    }
}

void Wallet::send(const std::string& tokenName, Wallet& receiver, double amount) {
    Token* senderToken = findToken(tokenName);
    Token* receiverToken = receiver.findToken(tokenName);
    
    if (!senderToken) {
        std::cout << "Sender doesn't have " << tokenName << " in their wallet!" << std::endl;
        return;
    }
    
    if (senderToken->getBalance() < amount) {
        std::cout << "Insufficient balance for transfer!" << std::endl;
        return;
    }
    
    // Calculate fee
    double fee = senderToken->getFee();
    double totalCost = amount + fee;
    
    if (senderToken->getBalance() < totalCost) {
        std::cout << "Insufficient balance to cover transfer and fee!" << std::endl;
        return;
    }
    
    // Perform transfer
    senderToken->transfer(amount);
    senderToken->transfer(fee); // Deduct fee
    
    // Add to receiver's wallet
    if (receiverToken) {
        receiverToken->deposit(amount);
    } else {
        // Create new token for receiver if they don't have it
        if (tokenName == "BTC") {
            receiver.addToken(std::make_unique<Bitcoin>(amount));
        } else if (tokenName == "ETH") {
            receiver.addToken(std::make_unique<Ethereum>(amount));
        }
    }
    
    // Record transaction
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    
    Transaction transaction(ownerName, receiver.getOwnerName(), amount, tokenName, oss.str());
    history.push_back(transaction);
    receiver.history.push_back(transaction);
    
    std::cout << "Transaction successful: " << ownerName << " sent " << amount 
              << " " << tokenName << " to " << receiver.getOwnerName() 
              << " (Fee: " << fee << " " << tokenName << ")" << std::endl;
}

void Wallet::showBalance() const {
    std::cout << "\n=== " << ownerName << "'s Wallet Balance ===" << std::endl;
    if (tokens.empty()) {
        std::cout << "No tokens in wallet." << std::endl;
    } else {
        for (const auto& token : tokens) {
            std::cout << token->getName() << ": " << std::fixed << std::setprecision(2) 
                      << token->getBalance() << std::endl;
        }
    }
    std::cout << std::endl;
}

void Wallet::showHistory() const {
    std::cout << "\n=== " << ownerName << "'s Transaction History ===" << std::endl;
    if (history.empty()) {
        std::cout << "No transactions recorded." << std::endl;
    } else {
        for (const auto& transaction : history) {
            transaction.displayTransaction();
        }
    }
    std::cout << std::endl;
}

std::string Wallet::getOwnerName() const {
    return ownerName;
}

Token* Wallet::findToken(const std::string& tokenName) const {
    for (const auto& token : tokens) {
        if (token->getName() == tokenName) {
            return token.get();
        }
    }
    return nullptr;
}

