# Concurrent Banking Engine

A concurrent banking transaction simulator written in **modern C++ (C++17)** that processes deposits, withdrawals, and rollbacks safely using **multi-threading**, **mutex synchronization**, and classic **design patterns**.

---

## Overview

This project simulates a real-world **banking transaction processing engine** where multiple threads operate on shared data concurrently.

It demonstrates:
- Safe concurrent access to shared resources
- Event-driven rollback handling
- CSV-based persistence
- Real-world backend system design concepts

All functionality is implemented using **pure C++ standard libraries**.

---

## Core Features

- Multi-threaded transaction processing
- Producer–Consumer pattern for transaction queues
- Observer pattern for rollback handling
- Thread-safe balance updates using `std::mutex`
- Condition-variable based synchronization
- CSV-based input/output for accounts, transactions, and rollbacks
- Modular design with header/source separation

---

## Architecture / Design Patterns

### Producer–Consumer Pattern
- A producer thread reads transactions from `transactions.csv`
- Multiple consumer threads process transactions concurrently
- Queues are protected using mutexes and condition variables

### Observer Pattern
- A rollback observer thread listens for rollback events
- On rollback, it safely reverses affected transactions
- Rollback activity is persisted to `rollback.csv`

---

## Input / Output Files

**Input**
- `accounts.csv` — initial account balances
- `transactions.csv` — list of transactions to process

**Output**
- `rollback.csv` — rollback transaction log
- Updated account balances (as implemented)

---

## Requirements

- **C++17 compatible compiler**
  - Recommended: **MSYS2 MinGW-w64 (GCC 8+)**
- Windows / Linux / macOS
- Multi-threading support

---

## How to Build and Run (Windows)

Using **PowerShell** or VS Code terminal:

```bat
g++ -std=gnu++17 src/*.cpp -I include -pthread -o main.exe
.\main.exe
```