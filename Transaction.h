#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <iostream>

class Transaction {
private:
    std::string sender;
    std::string receiver;
    double amount;
    std::string tokenType;
    std::string timestamp;

public:
    Transaction(const std::string& senderName, const std::string& receiverName, 
                double transferAmount, const std::string& token, const std::string& time);
    
    void displayTransaction() const;
    std::string getSender() const;
    std::string getReceiver() const;
    double getAmount() const;
    std::string getTokenType() const;
    std::string getTimestamp() const;
};

#endif // TRANSACTION_H

