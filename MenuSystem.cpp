#include "MenuSystem.h"
#include "Bitcoin.h"
#include "Ethereum.h"
#include <iostream>

MenuSystem::MenuSystem() : currentWalletIndex(-1) {
}

void MenuSystem::displayWelcome() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "           CRYPTO WALLET SIMULATOR" << std::endl;
    std::cout << "        Web3-Inspired OOP Demonstration" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << "\nWelcome to the Crypto Wallet Simulator!" << std::endl;
    std::cout << "This program demonstrates OOP principles:" << std::endl;
    std::cout << "• Encapsulation - Private data protection" << std::endl;
    std::cout << "• Inheritance - Token hierarchy" << std::endl;
    std::cout << "• Polymorphism - Dynamic method behavior" << std::endl;
    std::cout << "• Abstraction - Clean interfaces" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
}

void MenuSystem::run() {
    displayWelcome();
    
    while (true) {
        displayMainMenu();
        int choice = InputValidator::getMenuChoice(1, 7);
        
        switch (choice) {
            case 1:
                createWallet();
                break;
            case 2:
                selectWallet();
                break;
            case 3:
                showAllWallets();
                break;
            case 4:
                deleteWallet();
                break;
            case 5:
                if (getCurrentWallet()) {
                    displayWalletMenu();
                } else {
                    std::cout << "Please select a wallet first!" << std::endl;
                }
                break;
            case 6:
                std::cout << "\n=== OOP Concepts Demonstrated ===" << std::endl;
                std::cout << "1. ENCAPSULATION: Private data members are protected" << std::endl;
                std::cout << "2. INHERITANCE: Bitcoin and Ethereum inherit from Token" << std::endl;
                std::cout << "3. POLYMORPHISM: Different fee structures for different tokens" << std::endl;
                std::cout << "4. ABSTRACTION: Clean interfaces hide implementation details" << std::endl;
                break;
            case 7:
                std::cout << "Thank you for using Crypto Wallet Simulator!" << std::endl;
                return;
        }
        
        std::cout << "\nPress Enter to continue...";
        InputValidator::clearInputBuffer();
        std::cin.get();
    }
}

void MenuSystem::displayMainMenu() {
    std::cout << "\n" << std::string(40, '-') << std::endl;
    std::cout << "           MAIN MENU" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    std::cout << "1. Create New Wallet" << std::endl;
    std::cout << "2. Select Wallet" << std::endl;
    std::cout << "3. Show All Wallets" << std::endl;
    std::cout << "4. Delete Wallet" << std::endl;
    std::cout << "5. Wallet Operations" << std::endl;
    std::cout << "6. Show OOP Concepts" << std::endl;
    std::cout << "7. Exit" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
}

void MenuSystem::displayWalletMenu() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    while (true) {
        std::cout << "\n" << std::string(50, '-') << std::endl;
        std::cout << "    WALLET OPERATIONS - " << currentWallet->getOwnerName() << std::endl;
        std::cout << std::string(50, '-') << std::endl;
        std::cout << "1. Add Token to Wallet" << std::endl;
        std::cout << "2. Deposit to Wallet" << std::endl;
        std::cout << "3. Send to Another Wallet" << std::endl;
        std::cout << "4. Show Balance" << std::endl;
        std::cout << "5. Show Transaction History" << std::endl;
        std::cout << "6. Back to Main Menu" << std::endl;
        std::cout << std::string(50, '-') << std::endl;
        
        int choice = InputValidator::getMenuChoice(1, 6);
        
        switch (choice) {
            case 1:
                addTokenToWallet();
                break;
            case 2:
                depositToWallet();
                break;
            case 3:
                sendFromWallet();
                break;
            case 4:
                currentWallet->showBalance();
                break;
            case 5:
                currentWallet->showHistory();
                break;
            case 6:
                return;
        }
        
        std::cout << "\nPress Enter to continue...";
        InputValidator::clearInputBuffer();
        std::cin.get();
    }
}

void MenuSystem::createWallet() {
    std::string ownerName = InputValidator::getStringInput("Enter wallet owner name: ");
    
    // Check if wallet already exists
    if (findWalletByName(ownerName) != -1) {
        std::cout << "Wallet for " << ownerName << " already exists!" << std::endl;
        return;
    }
    
    wallets.push_back(std::make_unique<Wallet>(ownerName));
    currentWalletIndex = wallets.size() - 1;
    
    std::cout << "Wallet created successfully for " << ownerName << "!" << std::endl;
    std::cout << "Current wallet set to: " << ownerName << std::endl;
}

void MenuSystem::selectWallet() {
    if (wallets.empty()) {
        std::cout << "No wallets available. Please create a wallet first." << std::endl;
        return;
    }
    
    displayWalletList();
    int choice = InputValidator::getMenuChoice(1, static_cast<int>(wallets.size()));
    currentWalletIndex = choice - 1;
    
    std::cout << "Selected wallet: " << getCurrentWallet()->getOwnerName() << std::endl;
}

void MenuSystem::showAllWallets() {
    if (wallets.empty()) {
        std::cout << "No wallets created yet." << std::endl;
        return;
    }
    
    std::cout << "\n=== ALL WALLETS ===" << std::endl;
    for (size_t i = 0; i < wallets.size(); ++i) {
        std::cout << (i + 1) << ". " << wallets[i]->getOwnerName();
        if (static_cast<int>(i) == currentWalletIndex) {
            std::cout << " (CURRENT)";
        }
        std::cout << std::endl;
    }
}

void MenuSystem::deleteWallet() {
    if (wallets.empty()) {
        std::cout << "No wallets to delete." << std::endl;
        return;
    }
    
    displayWalletList();
    int choice = InputValidator::getMenuChoice(1, static_cast<int>(wallets.size()));
    
    std::string walletName = wallets[choice - 1]->getOwnerName();
    wallets.erase(wallets.begin() + choice - 1);
    
    // Adjust current wallet index
    if (currentWalletIndex >= static_cast<int>(wallets.size())) {
        currentWalletIndex = wallets.empty() ? -1 : static_cast<int>(wallets.size()) - 1;
    }
    
    std::cout << "Wallet for " << walletName << " deleted successfully!" << std::endl;
}

void MenuSystem::addTokenToWallet() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    std::cout << "\n=== ADD TOKEN TO WALLET ===" << std::endl;
    std::cout << "1. Bitcoin (BTC)" << std::endl;
    std::cout << "2. Ethereum (ETH)" << std::endl;
    
    int tokenChoice = InputValidator::getMenuChoice(1, 2);
    double initialBalance = InputValidator::getPositiveAmount("Enter initial balance: ");
    
    if (tokenChoice == 1) {
        currentWallet->addToken(std::make_unique<Bitcoin>(initialBalance));
        std::cout << "Bitcoin token added with balance: " << initialBalance << " BTC" << std::endl;
    } else {
        currentWallet->addToken(std::make_unique<Ethereum>(initialBalance));
        std::cout << "Ethereum token added with balance: " << initialBalance << " ETH" << std::endl;
    }
}

void MenuSystem::depositToWallet() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    std::string tokenName = InputValidator::getStringInput("Enter token name (BTC/ETH): ");
    double amount = InputValidator::getPositiveAmount("Enter amount to deposit: ");
    
    currentWallet->deposit(tokenName, amount);
}

void MenuSystem::sendFromWallet() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    if (wallets.size() < 2) {
        std::cout << "Need at least 2 wallets to perform transfers!" << std::endl;
        return;
    }
    
    std::cout << "\n=== SEND TOKENS ===" << std::endl;
    std::string tokenName = InputValidator::getStringInput("Enter token name (BTC/ETH): ");
    double amount = InputValidator::getPositiveAmount("Enter amount to send: ");
    
    // Show available recipients
    std::cout << "\nAvailable recipients:" << std::endl;
    for (size_t i = 0; i < wallets.size(); ++i) {
        if (static_cast<int>(i) != currentWalletIndex) {
            std::cout << (i + 1) << ". " << wallets[i]->getOwnerName() << std::endl;
        }
    }
    
    int recipientChoice = InputValidator::getMenuChoice(1, static_cast<int>(wallets.size()));
    if (recipientChoice - 1 == currentWalletIndex) {
        std::cout << "Cannot send to yourself!" << std::endl;
        return;
    }
    
    Wallet* recipient = wallets[recipientChoice - 1].get();
    currentWallet->send(tokenName, *recipient, amount);
}

void MenuSystem::showWalletBalance() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    currentWallet->showBalance();
}

void MenuSystem::showWalletHistory() {
    Wallet* currentWallet = getCurrentWallet();
    if (!currentWallet) return;
    
    currentWallet->showHistory();
}

Wallet* MenuSystem::getCurrentWallet() {
    if (currentWalletIndex >= 0 && currentWalletIndex < static_cast<int>(wallets.size())) {
        return wallets[currentWalletIndex].get();
    }
    return nullptr;
}

void MenuSystem::displayWalletList() {
    std::cout << "\nAvailable wallets:" << std::endl;
    for (size_t i = 0; i < wallets.size(); ++i) {
        std::cout << (i + 1) << ". " << wallets[i]->getOwnerName() << std::endl;
    }
}

int MenuSystem::findWalletByName(const std::string& name) {
    for (size_t i = 0; i < wallets.size(); ++i) {
        if (wallets[i]->getOwnerName() == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
