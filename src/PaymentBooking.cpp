#include "PaymentMethod.h"
#include "CashPayment.h"
#include "EWalletPayment.h"
#include "Booking.h"
#include <fstream>
#include <iomanip>
#include <sstream>

// ================= PAYMENT METHOD =================

PaymentMethod::PaymentMethod(const std::string& id, double amt)
    : paymentId(id), amount(amt >= 0.0 ? amt : 0.0), status("Pending") {}

double PaymentMethod::getFinalAmount(double rawAmount) const {
    return rawAmount >= 0.0 ? rawAmount : 0.0;
}

void PaymentMethod::displayInfo() const {
    std::cout << "[" << getMethodName() << "] Ma GD: " << paymentId
              << " | So tien: " << std::fixed << std::setprecision(0) << amount
              << " | Trang thai: " << status << "\n";
}

std::string PaymentMethod::getPaymentId() const { return paymentId; }
double PaymentMethod::getAmount() const { return amount; }
std::string PaymentMethod::getStatus() const { return status; }

std::ostream& operator<<(std::ostream& os, const PaymentMethod& pm) {
    pm.displayInfo();
    return os;
}

// ================= CASH PAYMENT =================

CashPayment::CashPayment(const std::string& id, double received)
    : PaymentMethod(id, 0.0),
      cashReceived(received >= 0.0 ? received : 0.0),
      changeAmount(0.0) {}

void CashPayment::setCashReceived(double received) {
    cashReceived = (received >= 0.0) ? received : 0.0;
}

double CashPayment::getCashReceived() const { return cashReceived; }
double CashPayment::getChangeAmount() const { return changeAmount; }

bool CashPayment::processPayment(double totalAmount) {
    amount = getFinalAmount(totalAmount);
    if (cashReceived < amount) {
        status = "Failed (Thieu tien)";
        changeAmount = 0.0;
        return false;
    }
    changeAmount = cashReceived - amount;
    status = "Paid";
    return true;
}

std::string CashPayment::getMethodName() const {
    return "Tien mat";
}

void CashPayment::displayInfo() const {
    std::cout << "[" << getMethodName() << "] Ma GD: " << paymentId
              << " | Can thanh toan: " << std::fixed << std::setprecision(0) << amount
              << " | Tien khach dua: " << cashReceived
              << " | Tien thua: " << changeAmount
              << " | Trang thai: " << status << "\n";
}

// ================= E-WALLET PAYMENT =================

EWalletPayment::EWalletPayment(const std::string& id,
                               const std::string& provider,
                               const std::string& voucher,
                               double discountPct)
    : PaymentMethod(id, 0.0),
      walletProvider(provider.empty() ? "MoMo" : provider),
      voucherCode(voucher),
      discountPercent(0.0) {
    setVoucher(voucher, discountPct);
}

void EWalletPayment::setVoucher(const std::string& voucher, double discountPct) {
    voucherCode = voucher;
    if (discountPct < 0.0) {
        discountPercent = 0.0;
    } else if (discountPct > 50.0) {
        discountPercent = 50.0;
    } else {
        discountPercent = discountPct;
    }
}

std::string EWalletPayment::getWalletProvider() const { return walletProvider; }
std::string EWalletPayment::getVoucherCode() const { return voucherCode; }
double EWalletPayment::getDiscountPercent() const { return discountPercent; }

double EWalletPayment::getFinalAmount(double rawAmount) const {
    double base = rawAmount >= 0.0 ? rawAmount : 0.0;
    double discounted = base * (1.0 - discountPercent / 100.0);
    return discounted >= 0.0 ? discounted : 0.0;
}

static bool isValidAmount(double amount) { return amount >= 0.0; }

bool EWalletPayment::processPayment(double totalAmount) {
    amount = getFinalAmount(totalAmount);
    if (!isValidAmount(amount)) {
        status = "Failed";
        return false;
    }
    status = "Paid";
    return true;
}

std::string EWalletPayment::getMethodName() const {
    return "Vi dien tu (" + walletProvider + ")";
}

void EWalletPayment::displayInfo() const {
    std::cout << "[" << getMethodName() << "] Ma GD: " << paymentId
              << " | Ma giam gia: " << (voucherCode.empty() ? "Khong" : voucherCode)
              << " (" << std::fixed << std::setprecision(0) << discountPercent << "%)"
              << " | Thanh toan: " << amount
              << " | Trang thai: " << status << "\n";
}

// ================= BOOKING =================

Booking::Booking(const std::string& id,
                 const std::string& custId,
                 std::shared_ptr<Customer> cust)
    : bookingId(id),
      customerId(custId),
      customer(cust),
      payment(nullptr),
      totalAmount(0.0),
      status("Pending") {}

Booking& Booking::operator+=(std::shared_ptr<Ticket> ticket) {
    if (ticket) {
        tickets.push_back(ticket);
    }
    return *this;
}

double Booking::calculateSubtotal() const {
    return totalAmount > 0.0 ? totalAmount : 0.0;
}

double Booking::calculateFinalTotal() const {
    double subtotal = calculateSubtotal();
    if (payment) {
        return payment->getFinalAmount(subtotal);
    }
    return subtotal;
}

bool Booking::confirmBooking(std::shared_ptr<PaymentMethod> paymentMethod) {
    if (!paymentMethod) {
        return false;
    }
    payment = paymentMethod;
    double finalAmt = calculateFinalTotal();
    if (!payment->processPayment(finalAmt)) {
        status = "Pending";
        return false;
    }
    totalAmount = payment->getAmount();
    status = "Confirmed";
    return true;
}

void Booking::cancelBooking() {
    if (status == "Cancelled") {
        return;
    }
    status = "Cancelled";
    tickets.clear();
}

void Booking::displayBooking() const {
    std::cout << "Hoa don: " << bookingId
              << " | Khach hang: " << (customerId.empty() ? "Khach le" : customerId)
              << " | So ve: " << tickets.size()
              << " | Tong tien: " << std::fixed << std::setprecision(0) << totalAmount
              << " | Trang thai: " << status << "\n";
    if (payment) {
        std::cout << "   -> ";
        payment->displayInfo();
    }
}

std::string Booking::serialize() const {
    std::ostringstream oss;
    std::string payType = "None";
    double discountPct = 0.0;
    if (payment) {
        payType = payment->getMethodName();
        if (auto* wallet = dynamic_cast<EWalletPayment*>(payment.get())) {
            discountPct = wallet->getDiscountPercent();
        }
    }
    oss << bookingId << "|"
        << customerId << "|"
        << tickets.size() << "|"
        << std::fixed << std::setprecision(0) << totalAmount << "|"
        << status << "|"
        << payType << "|"
        << discountPct;
    return oss.str();
}

std::shared_ptr<Booking> Booking::deserialize(const std::string& line) {
    if (line.empty()) return nullptr;
    std::stringstream ss(line);
    std::string id, custId, ticketCountStr, amtStr, st, payType, discStr;

    if (!std::getline(ss, id, '|')) return nullptr;
    std::getline(ss, custId, '|');
    std::getline(ss, ticketCountStr, '|');
    std::getline(ss, amtStr, '|');
    std::getline(ss, st, '|');
    std::getline(ss, payType, '|');
    std::getline(ss, discStr, '|');

    auto b = std::make_shared<Booking>(id, custId, nullptr);
    try {
        b->totalAmount = amtStr.empty() ? 0.0 : std::stod(amtStr);
    } catch (...) {
        b->totalAmount = 0.0;
    }
    b->status = st.empty() ? "Pending" : st;

    if (!payType.empty() && payType != "None") {
        double disc = 0.0;
        try {
            disc = discStr.empty() ? 0.0 : std::stod(discStr);
        } catch (...) {
            disc = 0.0;
        }
        if (payType.find("Vi dien tu") != std::string::npos) {
            b->payment = std::make_shared<EWalletPayment>(id + "_PAY", payType, "", disc);
        } else {
            b->payment = std::make_shared<CashPayment>(id + "_PAY", b->totalAmount);
        }
    }
    return b;
}

std::string Booking::getBookingId() const { return bookingId; }
std::string Booking::getCustomerId() const { return customerId; }
std::string Booking::getStatus() const { return status; }
double Booking::getTotalAmount() const { return totalAmount; }
const std::vector<std::shared_ptr<Ticket>>& Booking::getTickets() const { return tickets; }
std::shared_ptr<PaymentMethod> Booking::getPayment() const { return payment; }

double Booking::calculateTotalRevenue(const std::vector<std::shared_ptr<Booking>>& bookings) {
    double sum = 0.0;
    for (const auto& b : bookings) {
        if (b && b->getStatus() == "Confirmed") {
            sum += b->getTotalAmount();
        }
    }
    return sum;
}

std::map<std::string, double> Booking::revenueByStatus(const std::vector<std::shared_ptr<Booking>>& bookings) {
    std::map<std::string, double> stats;
    for (const auto& b : bookings) {
        if (b) {
            stats[b->getStatus()] += b->getTotalAmount();
        }
    }
    return stats;
}

void Booking::printRevenueSummary(const std::vector<std::shared_ptr<Booking>>& bookings) {
    auto byStatus = revenueByStatus(bookings);
    double totalRev = calculateTotalRevenue(bookings);
    std::cout << "=== THONG KE DOANH THU BOOKING ===\n";
    std::cout << "Tong so hoa don: " << bookings.size() << "\n";
    std::cout << "Doanh thu xac nhan (Confirmed): " << std::fixed << std::setprecision(0) << totalRev << "\n";
    for (const auto& kv : byStatus) {
        std::cout << " - Trang thai [" << kv.first << "]: "
                  << std::fixed << std::setprecision(0) << kv.second << "\n";
    }
}

bool Booking::saveBookingsToFile(const std::string& filePath,
                                 const std::vector<std::shared_ptr<Booking>>& bookings) {
    std::ofstream ofs(filePath);
    if (!ofs.is_open()) {
        return false;
    }
    for (const auto& b : bookings) {
        if (b) {
            ofs << b->serialize() << "\n";
        }
    }
    return true;
}

std::vector<std::shared_ptr<Booking>> Booking::loadBookingsFromFile(const std::string& filePath) {
    std::vector<std::shared_ptr<Booking>> result;
    std::ifstream ifs(filePath);
    if (!ifs.is_open()) {
        return result;
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty()) {
            auto b = deserialize(line);
            if (b) {
                result.push_back(b);
            }
        }
    }
    return result;
}

std::ostream& operator<<(std::ostream& os, const Booking& b) {
    b.displayBooking();
    return os;
}