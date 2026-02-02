#include "Transaction.h"
#include "Rollback.h"
#include <iostream>

int main() {
    try {
        Transaction tx("data/transactions.csv"); 
        tx.readCSV();    
        tx.loadAccountsCSV();
        tx.startProcessing();


        Rollback rb("data/rollback.csv"); 
        rb.loadAccountsCSV();
        rb.startProcessing();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
