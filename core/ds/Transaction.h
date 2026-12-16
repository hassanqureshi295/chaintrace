
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

struct Transaction {
    std::string id;
    int timeStep;
    int riskScore;
    int label;

    Transaction()
        : timeStep(0), riskScore(0), label(-1) {}

    Transaction(const std::string& transactionID,
                int step,
                int score,
                int transactionLabel)
        : id(transactionID),
          timeStep(step),
          riskScore(score),
          label(transactionLabel) {}
};

#endif
