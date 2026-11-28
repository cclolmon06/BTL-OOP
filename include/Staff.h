#pragma once

#include "Person.h"

class Staff : public Person {
private:
    std::string position;
    double baseSalary;
    std::string shift;

public:
    Staff(const std::string& id, const std::string& fullName,
          const std::string& phone, const std::string& email,
          const std::string& position, double baseSalary, const std::string& shift);

    const std::string& getPosition() const noexcept;
    double getBaseSalary() const noexcept;
    const std::string& getShift() const noexcept;
    void setPosition(const std::string& position);
    void setBaseSalary(double baseSalary);
    void setShift(const std::string& shift);

    double calculateMonthlyIncome(int extraHours) const;
    std::string getRole() const override;
    void displayInfo() const override;
    std::string serialize() const override;
};
