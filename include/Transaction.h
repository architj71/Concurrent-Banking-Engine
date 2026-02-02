#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <vector>
#include <fstream>
#include<unordered_map>

struct TransactionData {
    int transactionId;
    std::string account;
    double amount;
    int typeFlag;   // 0 = deposit, 1 = withdraw
    int rollbackFlag; // 0 = normal, 1 = rollback
};

class Transaction {
private:
    std::queue<TransactionData> transactionQueue;
    std::queue<TransactionData> rollbackQueue;
    std::mutex queueMutex;
    std::mutex rollbackMutex;
    std::condition_variable rollbackCV;
    bool doneReading;

    std::queue<TransactionData> accountUpdateQueue;
    std::mutex accountUpdateMutex;
    std::condition_variable accountUpdateCV;


    std::ofstream rollbackFile;
    std::string csvFileName;

    std::mutex balanceMutex;
    std::unordered_map<std::string, std::tuple<std::string, std::string, double>> accountBalances;


    void processTransaction();
    void rollbackWriter();

public:
    Transaction(const std::string& fileName);
    ~Transaction();

    void readCSV();
    void startProcessing();
    void updateAccountThread();
    void loadAccountsCSV();
};

#endif
