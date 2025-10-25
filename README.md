# Crypto Wallet Simulator

A C++ project simulating a simple crypto wallet system inspired by Web3. This project demonstrates all four major Object-Oriented Programming principles: Encapsulation, Inheritance, Polymorphism, and Abstraction.

## Features

- **Interactive Menu System** - User-friendly interface with input validation
- **Dynamic Type Safety** - Template-based input validation with type checking
- **Multiple Wallet Management** - Create, select, and manage multiple wallets
- **Token Operations** - Add, deposit, and transfer Bitcoin and Ethereum tokens
- **Transaction History** - Complete transaction tracking with timestamps
- **Error Handling** - Robust input validation and error management
- **OOP Demonstration** - Clear examples of all four OOP principles

## OOP Concepts Demonstrated

### 1. Encapsulation
- Private data members like `balance`, `ownerName`, and transaction details are hidden
- Access is only through public methods
- Data integrity is maintained through controlled access

### 2. Inheritance
- `Bitcoin` and `Ethereum` classes inherit from the base `Token` class
- Common structure and behavior are reused
- Code reusability is achieved through inheritance hierarchy

### 3. Polymorphism
- `transfer()` and `getFee()` methods behave differently for Bitcoin and Ethereum
- Virtual functions enable runtime polymorphism
- Same interface, different implementations

### 4. Abstraction
- `Token` base class defines abstract methods without implementation
- Complex implementation details are hidden from the user
- Clean interface for token operations

## Project Structure

```
├── Token.h/cpp              # Abstract base class for tokens
├── Bitcoin.h/cpp            # Bitcoin implementation
├── Ethereum.h/cpp           # Ethereum implementation
├── Transaction.h/cpp        # Transaction recording class
├── Wallet.h/cpp             # Wallet management class
├── MenuSystem.h/cpp         # Interactive menu system
├── InputValidator.h         # Type-safe input validation
├── main.cpp                 # Program entry point
├── Makefile                 # Build configuration
├── demo_script.txt          # Demo instructions
└── README.md                # This file
```

## Classes Overview

### Token (Abstract Base Class)
- **Attributes**: `name`, `balance`
- **Methods**: `transfer()`, `getFee()`, `deposit()`, `getBalance()`
- **Purpose**: Defines the interface for all cryptocurrency tokens

### Bitcoin
- **Inherits**: Token
- **Features**: Fixed transaction fee of 0.1 BTC
- **Purpose**: Bitcoin-specific implementation

### Ethereum
- **Inherits**: Token
- **Features**: Dynamic transaction fee of 0.01 ETH
- **Purpose**: Ethereum-specific implementation

### Transaction
- **Attributes**: `sender`, `receiver`, `amount`, `tokenType`, `timestamp`
- **Methods**: `displayTransaction()`
- **Purpose**: Records and displays transaction history

### Wallet
- **Attributes**: `ownerName`, `tokens`, `history`
- **Methods**: `addToken()`, `deposit()`, `send()`, `showBalance()`, `showHistory()`
- **Purpose**: Manages user's tokens and transaction history

### MenuSystem
- **Attributes**: `wallets`, `currentWalletIndex`
- **Methods**: `run()`, `createWallet()`, `selectWallet()`, `displayMainMenu()`
- **Purpose**: Interactive menu system for user operations

### InputValidator
- **Methods**: `getValidInput()`, `getStringInput()`, `getMenuChoice()`
- **Purpose**: Type-safe input validation with template functions

## How to Build and Run

### Prerequisites
- C++14 compatible compiler (g++, clang++, etc.)
- Make utility

### Build Instructions
```bash
# Build the project
make

# Build and run
make run

# Clean build files
make clean

# Build with debug symbols
make debug
```

### Manual Compilation
```bash
g++ -std=c++14 -Wall -Wextra -O2 -o crypto_wallet main.cpp Token.cpp Bitcoin.cpp Ethereum.cpp Transaction.cpp Wallet.cpp
```

## Menu System Features

### Main Menu Options
1. **Create New Wallet** - Add new users to the system
2. **Select Wallet** - Choose active wallet for operations
3. **Show All Wallets** - Display all created wallets
4. **Delete Wallet** - Remove wallets from the system
5. **Wallet Operations** - Access wallet-specific functions
6. **Show OOP Concepts** - Educational information
7. **Exit** - Close the application

### Wallet Operations Menu
1. **Add Token to Wallet** - Add Bitcoin or Ethereum tokens
2. **Deposit to Wallet** - Add funds to existing tokens
3. **Send to Another Wallet** - Transfer tokens between users
4. **Show Balance** - Display current token balances
5. **Show Transaction History** - View transfer history
6. **Back to Main Menu** - Return to main interface

## Example Usage

```
============================================================
           CRYPTO WALLET SIMULATOR
        Web3-Inspired OOP Demonstration
============================================================

Welcome to the Crypto Wallet Simulator!
This program demonstrates OOP principles:
• Encapsulation - Private data protection
• Inheritance - Token hierarchy
• Polymorphism - Dynamic method behavior
• Abstraction - Clean interfaces
============================================================

----------------------------------------
           MAIN MENU
----------------------------------------
1. Create New Wallet
2. Select Wallet
3. Show All Wallets
4. Delete Wallet
5. Wallet Operations
6. Show OOP Concepts
7. Exit
----------------------------------------
Enter your choice: 
```

## Key Features Demonstrated

1. **Wallet Creation**: Multiple users can have their own wallets
2. **Token Management**: Support for different cryptocurrency types
3. **Transaction Processing**: Secure transfers with fee calculation
4. **History Tracking**: Complete transaction history with timestamps
5. **Polymorphic Behavior**: Different fee structures for different tokens

## Educational Value

This project serves as an excellent example of:
- Real-world application of OOP principles
- Clean code architecture
- Modern C++ features (smart pointers, RAII)
- Web3/blockchain concepts in a simplified form
- Software design patterns in practice

Perfect for learning OOP concepts through a practical, engaging example!
