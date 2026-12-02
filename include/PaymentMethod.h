#pragma once
#include <iostream>
#include <string>

class PaymentMethod {
protected:
    std::string paymentId;
    double amount;
    std::string status;

public:
    PaymentMethod(const std::string& id = "", double amt = 0.0);
    virtual ~PaymentMethod() = default;

    virtual bool processPayment(double totalAmount) = 0;
    virtual double getFinalAmount(double rawAmount) const;
    virtual std::string getMethodName() const = 0;
    virtual void displayInfo() const;

    std::string getPaymentId() const;
    double getAmount() const;
    std::string getStatus() const;
    void restoreState(double amt, const std::string& st);
    virtual std::string serialize() const;

    friend std::ostream& operator<<(std::ostream& os, const PaymentMethod& pm);
};