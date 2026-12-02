#pragma once
#include "PaymentMethod.h"

class CashPayment : public PaymentMethod {
private:
    double cashReceived;
    double changeAmount;

public:
    CashPayment(const std::string& id = "", double received = 0.0);

    void setCashReceived(double received);
    double getCashReceived() const;
    double getChangeAmount() const;

    bool processPayment(double totalAmount) override;
    std::string getMethodName() const override;
    void displayInfo() const override;
    std::string serialize() const override;
};