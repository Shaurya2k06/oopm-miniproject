#include "Transaction.h"
#include <iostream>

Transaction::Transaction(const std::string& senderName, const std::string& receiverName, 
                        double transferAmount, const std::string& token, const std::string& time)
    : sender(senderName), receiver(receiverName), amount(transferAmount), 
      tokenType(token), timestamp(time) {
}

void Transaction::displayTransaction() const {
    std::cout << "[" << timestamp << "] " << sender << " sent " << amount 
              << " " << tokenType << " to " << receiver << std::endl;
}

std::string Transaction::getSender() const {
    return sender;
}

std::string Transaction::getReceiver() const {
    return receiver;
}

double Transaction::getAmount() const {
    return amount;
}

std::string Transaction::getTokenType() const {
    return tokenType;
}

std::string Transaction::getTimestamp() const {
    return timestamp;
}

