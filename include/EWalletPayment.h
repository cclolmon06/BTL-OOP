#pragma once
#include "PaymentMethod.h"

class EWalletPayment : public PaymentMethod {
private:
    std::string walletProvider;
    std::string voucherCode;
    double discountPercent;

public:
    EWalletPayment(const std::string& id = "",
                   const std::string& provider = "MoMo",
                   const std::string& voucher = "",
                   double discountPct = 0.0);

    void setVoucher(const std::string& voucher, double discountPct);
    std::string getWalletProvider() const;
    std::string getVoucherCode() const;
    double getDiscountPercent() const;

    double getFinalAmount(double rawAmount) const override;
    bool processPayment(double totalAmount) override;
    std::string getMethodName() const override;
    void displayInfo() const override;
    std::string serialize() const override;
};