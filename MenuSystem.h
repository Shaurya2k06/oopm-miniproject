#ifndef MENU_SYSTEM_H
#define MENU_SYSTEM_H

#include <vector>
#include <memory>
#include <string>
#include "Wallet.h"
#include "InputValidator.h"

class MenuSystem {
private:
    std::vector<std::unique_ptr<Wallet>> wallets;
    int currentWalletIndex;
    
    // Menu display functions
    void displayMainMenu();
    void displayWalletMenu();
    void displayTokenMenu();
    
    // Wallet operations
    void createWallet();
    void selectWallet();
    void showAllWallets();
    void deleteWallet();
    
    // Token operations
    void addTokenToWallet();
    void depositToWallet();
    void sendFromWallet();
    void showWalletBalance();
    void showWalletHistory();
    
    // Utility functions
    Wallet* getCurrentWallet();
    void displayWalletList();
    int findWalletByName(const std::string& name);
    
public:
    MenuSystem();
    ~MenuSystem() = default;
    
    void run();
    void displayWelcome();
};

#endif // MENU_SYSTEM_H

