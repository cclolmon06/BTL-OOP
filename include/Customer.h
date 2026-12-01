#pragma once

#include "Person.h"

class Customer : public Person {
private:
    int loyaltyPoints;
    std::string membershipTier;

    void updateMembershipTier() noexcept;

public:
    Customer(const std::string& id, const std::string& fullName,
             const std::string& phone, const std::string& email,
             int loyaltyPoints = 0);

    int getLoyaltyPoints() const noexcept;
    const std::string& getMembershipTier() const noexcept;
    double getDiscountRate() const noexcept;
    void setLoyaltyPoints(int points);
    Customer& operator+=(int points);

    std::string getRole() const override;
    void displayInfo() const override;
    std::string serialize() const override;
};
