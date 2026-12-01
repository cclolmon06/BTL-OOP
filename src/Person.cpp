#include "Person.h"

#include "Customer.h"
#include "Staff.h"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>

Person::Person(const std::string& personId, const std::string& name,
               const std::string& personPhone, const std::string& personEmail)
    : id(), fullName(), phone(), email() {
    setId(personId);
    setFullName(name);
    setPhone(personPhone);
    setEmail(personEmail);
}

const std::string& Person::getId() const noexcept { return id; }
const std::string& Person::getFullName() const noexcept { return fullName; }
const std::string& Person::getPhone() const noexcept { return phone; }
const std::string& Person::getEmail() const noexcept { return email; }

void Person::validateDelimitedField(const std::string& value, const std::string& fieldName) {
    if (value.empty()) {
        throw std::invalid_argument(fieldName + " khong duoc de trong.");
    }
    if (value.find_first_of("|\r\n") != std::string::npos) {
        throw std::invalid_argument(fieldName + " khong duoc chua '|'/xuong dong.");
    }
}

void Person::setId(const std::string& value) {
    validateDelimitedField(value, "Ma nguoi dung");
    id = value;
}

void Person::setFullName(const std::string& value) {
    validateDelimitedField(value, "Ho ten");
    fullName = value;
}

void Person::setPhone(const std::string& value) {
    if (value.size() < 9 || value.size() > 11) {
        throw std::invalid_argument("So dien thoai phai co tu 9 den 11 chu so.");
    }
    for (unsigned char ch : value) {
        if (!std::isdigit(ch)) {
            throw std::invalid_argument("So dien thoai chi duoc chua chu so.");
        }
    }
    phone = value;
}

void Person::setEmail(const std::string& value) {
    validateDelimitedField(value, "Email");
    const std::size_t at = value.find('@');
    if (at == std::string::npos || at == 0 || at == value.size() - 1 ||
        value.find('@', at + 1) != std::string::npos) {
        throw std::invalid_argument("Email phai co mot ky tu '@' o giua dia chi.");
    }
    email = value;
}

std::ostream& operator<<(std::ostream& out, const Person& person) {
    out << '[' << person.getRole() << "] " << person.getId() << " | "
        << person.getFullName() << " | SDT: " << person.getPhone()
        << " | Email: " << person.getEmail();
    if (const auto* customer = dynamic_cast<const Customer*>(&person)) {
        out << " | Diem: " << customer->getLoyaltyPoints()
            << " | Hang: " << customer->getMembershipTier();
    } else if (const auto* staff = dynamic_cast<const Staff*>(&person)) {
        std::ostringstream salary;
        salary << std::fixed << std::setprecision(0) << staff->getBaseSalary();
        out << " | Chuc vu: " << staff->getPosition()
            << " | Luong co ban: " << salary.str() << " VND | Ca: " << staff->getShift();
    }
    out << '\n';
    return out;
}

Customer::Customer(const std::string& personId, const std::string& name,
                   const std::string& personPhone, const std::string& personEmail,
                   int points)
    : Person(personId, name, personPhone, personEmail), loyaltyPoints(0), membershipTier("Standard") {
    setLoyaltyPoints(points);
}

void Customer::updateMembershipTier() noexcept {
    if (loyaltyPoints >= 500) membershipTier = "Gold";
    else if (loyaltyPoints >= 200) membershipTier = "Silver";
    else membershipTier = "Standard";
}

int Customer::getLoyaltyPoints() const noexcept { return loyaltyPoints; }
const std::string& Customer::getMembershipTier() const noexcept { return membershipTier; }

double Customer::getDiscountRate() const noexcept {
    if (membershipTier == "Gold") return 0.10;
    if (membershipTier == "Silver") return 0.05;
    return 0.0;
}

void Customer::setLoyaltyPoints(int points) {
    if (points < 0) throw std::invalid_argument("Diem tich luy khong duoc am.");
    loyaltyPoints = points;
    updateMembershipTier();
}

Customer& Customer::operator+=(int points) {
    if (points < 0) throw std::invalid_argument("So diem cong them khong duoc am.");
    if (points > std::numeric_limits<int>::max() - loyaltyPoints) {
        throw std::overflow_error("Tong diem tich luy vuot qua gioi han.");
    }
    loyaltyPoints += points;
    updateMembershipTier();
    return *this;
}

std::string Customer::getRole() const { return "Customer"; }

void Customer::displayInfo() const {
    std::cout << "[Khach hang] " << id << " | " << fullName << " | SDT: " << phone
              << " | Email: " << email << " | Diem: " << loyaltyPoints
              << " | Hang: " << membershipTier << '\n';
}

std::string Customer::serialize() const {
    return "CUSTOMER|" + id + "|" + fullName + "|" + phone + "|" + email + "|" +
           std::to_string(loyaltyPoints);
}

Staff::Staff(const std::string& personId, const std::string& name,
             const std::string& personPhone, const std::string& personEmail,
             const std::string& staffPosition, double salary, const std::string& staffShift)
    : Person(personId, name, personPhone, personEmail), position(), baseSalary(0.0), shift() {
    setPosition(staffPosition);
    setBaseSalary(salary);
    setShift(staffShift);
}

const std::string& Staff::getPosition() const noexcept { return position; }
double Staff::getBaseSalary() const noexcept { return baseSalary; }
const std::string& Staff::getShift() const noexcept { return shift; }

void Staff::setPosition(const std::string& value) {
    validateDelimitedField(value, "Chuc vu");
    position = value;
}

void Staff::setBaseSalary(double value) {
    if (!std::isfinite(value) || value < 0.0) {
        throw std::invalid_argument("Luong co ban phai la so huu han va khong am.");
    }
    baseSalary = value;
}

void Staff::setShift(const std::string& value) {
    validateDelimitedField(value, "Ca lam viec");
    shift = value;
}

double Staff::calculateMonthlyIncome(int extraHours) const {
    if (extraHours < 0) throw std::invalid_argument("So gio lam them khong duoc am.");
    // Uoc tinh 26 ngay cong/thang, 8 gio/ngay; gio lam them tinh he so 1.5.
    const double hourlyRate = baseSalary / (26.0 * 8.0);
    return baseSalary + extraHours * hourlyRate * 1.5;
}

std::string Staff::getRole() const { return "Staff"; }

void Staff::displayInfo() const {
    std::cout << "[Nhan vien] " << id << " | " << fullName << " | SDT: " << phone
              << " | Email: " << email << " | Chuc vu: " << position
              << " | Luong co ban: " << std::fixed << std::setprecision(0) << baseSalary
              << " VND | Ca: " << shift << '\n';
}

std::string Staff::serialize() const {
    std::ostringstream out;
    out << "STAFF|" << id << '|' << fullName << '|' << phone << '|' << email << '|'
        << position << '|' << std::setprecision(std::numeric_limits<double>::max_digits10)
        << baseSalary << '|' << shift;
    return out.str();
}
