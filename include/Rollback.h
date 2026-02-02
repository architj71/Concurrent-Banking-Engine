#ifndef ROLLBACK_H
#define ROLLBACK_H

#include <string>
#include <unordered_map>
#include <tuple>
#include <mutex>
#include <thread>

class Rollback {
private:
    std::string rollbackFileName;
    std::unordered_map<std::string, std::tuple<std::string, std::string, double>> accountBalances;
    std::mutex balanceMutex;

    void processRollback();

public:
    Rollback(const std::string& fileName);
    void loadAccountsCSV();
    void startProcessing();
};

#endif
