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
        throw std::invalid_argument(fieldName + " không được để trống.");
    }
    if (value.find_first_of("|\r\n") != std::string::npos) {
        throw std::invalid_argument(fieldName + " không được chứa '|'/xuống dòng.");
    }
}

void Person::setId(const std::string& value) {
    validateDelimitedField(value, "Mã người dùng");
    id = value;
}

void Person::setFullName(const std::string& value) {
    validateDelimitedField(value, "Họ tên");
    fullName = value;
}

void Person::setPhone(const std::string& value) {
    if (value.size() < 9 || value.size() > 11) {
        throw std::invalid_argument("Số điện thoại phải có từ 9 đến 11 chữ số.");
    }
    for (unsigned char ch : value) {
        if (!std::isdigit(ch)) {
            throw std::invalid_argument("Số điện thoại chỉ được chứa chữ số.");
        }
    }
    phone = value;
}

void Person::setEmail(const std::string& value) {
    validateDelimitedField(value, "Email");
    const std::size_t at = value.find('@');
    if (at == std::string::npos || at == 0 || at == value.size() - 1 ||
        value.find('@', at + 1) != std::string::npos) {
        throw std::invalid_argument("Email phải có một ký tự '@' ở giữa địa chỉ.");
    }
    email = value;
}

std::ostream& operator<<(std::ostream& out, const Person& person) {
    out << '[' << person.getRole() << "] " << person.getId() << " | "
        << person.getFullName() << " | SĐT: " << person.getPhone()
        << " | Email: " << person.getEmail();
    if (const auto* customer = dynamic_cast<const Customer*>(&person)) {
        out << " | Điểm: " << customer->getLoyaltyPoints()
            << " | Hạng: " << customer->getMembershipTier();
    } else if (const auto* staff = dynamic_cast<const Staff*>(&person)) {
        std::ostringstream salary;
        salary << std::fixed << std::setprecision(0) << staff->getBaseSalary();
        out << " | Chức vụ: " << staff->getPosition()
            << " | Lương cơ bản: " << salary.str() << " VND | Ca: " << staff->getShift();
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
    if (points < 0) throw std::invalid_argument("Điểm tích lũy không được âm.");
    loyaltyPoints = points;
    updateMembershipTier();
}

Customer& Customer::operator+=(int points) {
    if (points < 0) throw std::invalid_argument("Số điểm cộng thêm không được âm.");
    if (points > std::numeric_limits<int>::max() - loyaltyPoints) {
        throw std::overflow_error("Tổng điểm tích lũy vượt quá giới hạn.");
    }
    loyaltyPoints += points;
    updateMembershipTier();
    return *this;
}

std::string Customer::getRole() const { return "Customer"; }

void Customer::displayInfo() const {
    std::cout << "[Khách hàng] " << id << " | " << fullName << " | SĐT: " << phone
              << " | Email: " << email << " | Điểm: " << loyaltyPoints
              << " | Hạng: " << membershipTier << '\n';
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
    validateDelimitedField(value, "Chức vụ");
    position = value;
}

void Staff::setBaseSalary(double value) {
    if (!std::isfinite(value) || value < 0.0) {
        throw std::invalid_argument("Lương cơ bản phải là số hữu hạn và không âm.");
    }
    baseSalary = value;
}

void Staff::setShift(const std::string& value) {
    validateDelimitedField(value, "Ca làm việc");
    shift = value;
}

double Staff::calculateMonthlyIncome(int extraHours) const {
    if (extraHours < 0) throw std::invalid_argument("Số giờ làm thêm không được âm.");
    // Uoc tinh 26 ngay cong/thang, 8 gio/ngay; gio lam them tinh he so 1.5.
    const double hourlyRate = baseSalary / (26.0 * 8.0);
    return baseSalary + extraHours * hourlyRate * 1.5;
}

std::string Staff::getRole() const { return "Staff"; }

void Staff::displayInfo() const {
    std::cout << "[Nhân viên] " << id << " | " << fullName << " | SĐT: " << phone
              << " | Email: " << email << " | Chức vụ: " << position
              << " | Lương cơ bản: " << std::fixed << std::setprecision(0) << baseSalary
              << " VND | Ca: " << shift << '\n';
}

std::string Staff::serialize() const {
    std::ostringstream out;
    out << "STAFF|" << id << '|' << fullName << '|' << phone << '|' << email << '|'
        << position << '|' << std::setprecision(std::numeric_limits<double>::max_digits10)
        << baseSalary << '|' << shift;
    return out.str();
}
