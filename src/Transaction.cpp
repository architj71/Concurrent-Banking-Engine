#include "Transaction.h"
#include <iostream>
#include <sstream>
#include <fstream>
#include <unordered_map>
#include <filesystem>
namespace fs = std::filesystem;

Transaction::Transaction(const std::string& fileName) : csvFileName(fileName), doneReading(false) {
    rollbackFile.open("data/rollback.csv", std::ios::out);
    if (!rollbackFile.is_open()) {
        throw std::runtime_error("Unable to open rollback.csv");
    }
}

Transaction::~Transaction() {
    rollbackFile.close();
}

void Transaction::readCSV() {
    std::ifstream inFile(csvFileName);
    if (!inFile.is_open()) {
        throw std::runtime_error("Cannot open transactions.csv");
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        TransactionData tx;

        std::getline(ss, token, ',');
        tx.transactionId = std::stoi(token);

        std::getline(ss, tx.account, ',');

        std::getline(ss, token, ',');
        tx.amount = std::stod(token);

        std::getline(ss, token, ',');
        tx.typeFlag = std::stoi(token);

        std::getline(ss, token, ',');
        tx.rollbackFlag = std::stoi(token);

        std::lock_guard<std::mutex> lock(queueMutex);
        transactionQueue.push(tx);
    }

    doneReading = true;
}

void Transaction::processTransaction() {
    while (true) {
        TransactionData tx;

        {
            std::lock_guard<std::mutex> lock(queueMutex);
            if (transactionQueue.empty()) {
                if (doneReading) return;
                else continue;
            }
            tx = transactionQueue.front();
            transactionQueue.pop();
        }

        if (tx.rollbackFlag == 1) {
            {
                std::lock_guard<std::mutex> lock(rollbackMutex);
                rollbackQueue.push(tx);
            }
            rollbackCV.notify_one(); 
        } else {
            {
                std::lock_guard<std::mutex> lock(accountUpdateMutex);
                accountUpdateQueue.push(tx);
            }
            accountUpdateCV.notify_one();
        }
    }
}

void Transaction::rollbackWriter() {
    while (true) {
        std::unique_lock<std::mutex> lock(rollbackMutex);
        rollbackCV.wait(lock, [this] { return !rollbackQueue.empty() || doneReading; });

        while (!rollbackQueue.empty()) {
            TransactionData tx = rollbackQueue.front();
            rollbackQueue.pop();
            lock.unlock();

            rollbackFile << tx.transactionId << "," 
                         << tx.account << "," 
                         << tx.amount << "," 
                         << tx.typeFlag << "\n"; 

            lock.lock();
        }

        if (doneReading && rollbackQueue.empty()) return;
    }
}

void Transaction::startProcessing() {
    std::thread worker1(&Transaction::processTransaction, this);
    std::thread worker2(&Transaction::processTransaction, this);
    std::thread rollbackThread(&Transaction::rollbackWriter, this);
    std::thread updateThread(&Transaction::updateAccountThread, this);

    worker1.join();
    worker2.join();
    rollbackThread.join();
    updateThread.join();

    rollbackFile.flush();
    rollbackFile.close();
}

void Transaction::updateAccountThread() {
    while (true) {
        std::unique_lock<std::mutex> lock(accountUpdateMutex);
        accountUpdateCV.wait(lock, [this]{ return !accountUpdateQueue.empty() || doneReading; });

        while (!accountUpdateQueue.empty()) {
            TransactionData tx = accountUpdateQueue.front();
            accountUpdateQueue.pop();
            lock.unlock();

            {
                std::lock_guard<std::mutex> fileLock(balanceMutex);

                if (tx.typeFlag == 0)
                    std::get<2>(accountBalances[tx.account]) += tx.amount;
                else
                    std::get<2>(accountBalances[tx.account]) -= tx.amount;

                std::ofstream outFile("data/accounts.csv", std::ios::trunc);
                if (!outFile.is_open()) {
                    std::cerr << "Error opening accounts.csv for writing.\n";
                } else {
                    for (const auto& pair : accountBalances) {
                        outFile << pair.first << "," 
                                << std::get<0>(pair.second) << "," 
                                << std::get<1>(pair.second) << "," 
                                << std::get<2>(pair.second) << "\n";
                    }
                }
            }

            lock.lock();
        }

        if (doneReading && accountUpdateQueue.empty()) return;
    }
}

void Transaction::loadAccountsCSV() {
    std::ifstream inFile("data/accounts.csv");
    if (!inFile.is_open()) {
        throw std::runtime_error("Cannot open accounts.csv");
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string account, id, type;
        double balance;

        std::getline(ss, account, ',');
        std::getline(ss, id, ',');
        std::getline(ss, type, ',');
        ss >> balance;

        accountBalances[account] = std::make_tuple(id, type, balance);
    }
    inFile.close();
}
