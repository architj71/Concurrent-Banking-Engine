#include "Rollback.h"
#include <fstream>
#include <sstream>
#include <iostream>

Rollback::Rollback(const std::string& fileName) : rollbackFileName(fileName) {}

void Rollback::loadAccountsCSV() {
    std::ifstream inFile("data/accounts.csv");
    if (!inFile.is_open()) throw std::runtime_error("Cannot open accounts.csv");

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
}

void Rollback::processRollback() {
    std::ifstream inFile(rollbackFileName);
    if (!inFile.is_open()) throw std::runtime_error("Cannot open rollback.csv");
    
    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        std::string token;
        int txId, typeFlag;
        double amount;
        std::string account;

        std::getline(ss, token, ',');
        txId = std::stoi(token);

        std::getline(ss, account, ',');

        std::getline(ss, token, ',');
        amount = std::stod(token);

        std::getline(ss, token, ',');
        typeFlag = std::stoi(token);

        std::lock_guard<std::mutex> lock(balanceMutex);

        if (typeFlag == 0){
            std::get<2>(accountBalances[account]) -= amount; 
        }
        else
            std::get<2>(accountBalances[account]) += amount;
    }

    std::ofstream outFile("data/accounts.csv", std::ios::trunc);
    for (const auto& pair : accountBalances) {
        outFile << pair.first << "," 
                << std::get<0>(pair.second) << "," 
                << std::get<1>(pair.second) << "," 
                << std::get<2>(pair.second) << "\n";
    }
}

void Rollback::startProcessing() {
    std::thread rbThread([this]() {
        std::this_thread::sleep_for(std::chrono::seconds(5)); 
        this->processRollback();
    });
    rbThread.join();
}

