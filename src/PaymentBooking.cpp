#include "PaymentMethod.h"
#include "CashPayment.h"
#include "EWalletPayment.h"
#include "Booking.h"
#include "Customer.h"
#include "Ticket.h"
#include "CoupleTicket.h"
#include "Showtime.h"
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
    std::cout << "[" << getMethodName() << "] Mã GD: " << paymentId
              << " | Số tiền: " << std::fixed << std::setprecision(0) << amount
              << " VND | Trạng thái: " << status << "\n";
}

std::string PaymentMethod::getPaymentId() const { return paymentId; }
double PaymentMethod::getAmount() const { return amount; }
std::string PaymentMethod::getStatus() const { return status; }

void PaymentMethod::restoreState(double amt, const std::string& st) {
    amount = amt >= 0.0 ? amt : 0.0;
    status = st;
}

std::string PaymentMethod::serialize() const {
    return "NONE:" + paymentId;
}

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
        status = "Failed (Thiếu tiền)";
        changeAmount = 0.0;
        return false;
    }
    changeAmount = cashReceived - amount;
    status = "Paid";
    return true;
}

std::string CashPayment::getMethodName() const {
    return "Tiền mặt";
}

void CashPayment::displayInfo() const {
    std::cout << "[" << getMethodName() << "] Mã GD: " << paymentId
              << " | Cần thanh toán: " << std::fixed << std::setprecision(0) << amount
              << " | Tiền khách đưa: " << cashReceived
              << " | Tiền thừa: " << changeAmount
              << " | Trạng thái: " << status << "\n";
}

std::string CashPayment::serialize() const {
    std::ostringstream oss;
    oss << "CASH:" << paymentId << ":" << static_cast<long long>(cashReceived);
    return oss.str();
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
    return "Ví điện tử (" + walletProvider + ")";
}

void EWalletPayment::displayInfo() const {
    std::cout << "[" << getMethodName() << "] Mã GD: " << paymentId
              << " | Mã giảm giá: " << (voucherCode.empty() ? "Không" : voucherCode)
              << " (" << std::fixed << std::setprecision(0) << discountPercent << "%)"
              << " | Thanh toán: " << amount
              << " | Trạng thái: " << status << "\n";
}

std::string EWalletPayment::serialize() const {
    std::ostringstream oss;
    oss << "EWALLET:" << paymentId << ":" << walletProvider << ":"
        << voucherCode << ":" << discountPercent;
    return oss.str();
}

// ================= BOOKING =================

Booking::Booking(const std::string& id,
                 const std::string& custId,
                 std::shared_ptr<Customer> cust,
                 const std::string& timeStr)
    : bookingId(id),
      customerId(custId.empty() && cust ? cust->getId() : custId),
      customer(cust),
      payment(nullptr),
      bookingTime(timeStr),
      totalAmount(0.0),
      status("Pending") {}

Booking& Booking::operator+=(std::shared_ptr<Ticket> ticket) {
    if (ticket) {
        tickets.push_back(ticket);
    }
    return *this;
}

double Booking::calculateSubtotal() const {
    if (!tickets.empty()) {
        double sum = 0.0;
        for (const auto& t : tickets) {
            if (t) sum += t->calculatePrice(); // Lien ket dong (Dynamic Binding)
        }
        return sum;
    }
    return totalAmount > 0.0 ? totalAmount : 0.0;
}

double Booking::calculateFinalTotal() const {
    double subtotal = calculateSubtotal();
    double memberRate = customer ? customer->getDiscountRate() : 0.0;
    double afterMemberDiscount = subtotal * (1.0 - memberRate);
    if (payment) {
        return payment->getFinalAmount(afterMemberDiscount);
    }
    return afterMemberDiscount;
}

bool Booking::confirmBooking(std::shared_ptr<PaymentMethod> paymentMethod) {
    if (!paymentMethod || tickets.empty()) {
        return false;
    }
    double subtotal = calculateSubtotal();
    double memberRate = customer ? customer->getDiscountRate() : 0.0;
    double dueBeforeWallet = subtotal * (1.0 - memberRate);

    if (!paymentMethod->processPayment(dueBeforeWallet)) {
        status = "Pending";
        return false;
    }
    payment = paymentMethod;
    totalAmount = payment->getAmount();
    status = "Confirmed";

    if (customer) {
        int earnedPoints = static_cast<int>(totalAmount / 10000.0);
        if (earnedPoints > 0) {
            *customer += earnedPoints; // Dung toan tu += cua Customer
        }
    }
    return true;
}

void Booking::cancelBooking() {
    if (status == "Cancelled") {
        return;
    }
    for (const auto& t : tickets) {
        if (!t) continue;
        auto st = t->getShowtime();
        if (st) {
            st->releaseSeat(t->getSeatCode());
            if (auto couple = std::dynamic_pointer_cast<CoupleTicket>(t)) {
                st->releaseSeat(couple->getSecondSeatCode());
            }
        }
    }
    status = "Cancelled";
    if (payment) {
        payment->restoreState(totalAmount, "Refunded");
    }
}

void Booking::restoreFromFile(double savedTotal, const std::string& savedStatus,
                              std::shared_ptr<PaymentMethod> pm) {
    totalAmount = savedTotal >= 0.0 ? savedTotal : 0.0;
    status = savedStatus.empty() ? "Pending" : savedStatus;
    payment = std::move(pm);
    if (payment) {
        std::string payStatus = (status == "Cancelled" || status == "CANCELLED") ? "Refunded" : "Paid";
        payment->restoreState(totalAmount, payStatus);
    }
}

void Booking::displayBooking() const {
    std::cout << "\n================ HÓA ĐƠN ĐẶT VÉ [" << bookingId << "] ================\n";
    if (customer) {
        std::cout << "Khách hàng : " << customer->getFullName() << " [" << customer->getId()
                  << " - Hạng " << customer->getMembershipTier() << "]\n";
    } else {
        std::cout << "Khách hàng : " << (customerId.empty() ? "Khách lẻ" : customerId) << "\n";
    }
    if (!bookingTime.empty()) {
        std::cout << "Thời gian  : " << bookingTime << " | ";
    }
    std::cout << "Trạng thái: " << status << "\n";
    std::cout << "Danh sách vé (" << tickets.size() << "):\n";
    for (const auto& t : tickets) {
        if (t) {
            std::cout << *t << "\n";
        }
    }
    std::cout << "Tạm tính   : " << std::fixed << std::setprecision(0) << calculateSubtotal() << " VND\n";
    if (payment) {
        std::cout << "Thanh toán : " << *payment;
    }
    std::cout << "TỔNG CỘNG  : " << std::fixed << std::setprecision(0) << totalAmount << " VND\n";
    std::cout << "=========================================================\n";
}

std::string Booking::serialize() const {
    std::ostringstream oss;
    std::string stId = (!tickets.empty() && tickets[0] && tickets[0]->getShowtime())
                           ? tickets[0]->getShowtime()->getShowtimeId()
                           : "";
    oss << bookingId << "|"
        << (customer ? customer->getId() : customerId) << "|"
        << stId << "|"
        << bookingTime << "|"
        << std::fixed << std::setprecision(0) << totalAmount << "|"
        << status << "|"
        << (payment ? payment->serialize() : "NONE") << "|";
    for (size_t i = 0; i < tickets.size(); ++i) {
        if (i > 0) oss << ";";
        if (tickets[i]) oss << tickets[i]->serialize();
    }
    return oss.str();
}

std::shared_ptr<Booking> Booking::deserialize(const std::string& line) {
    if (line.empty()) return nullptr;
    std::stringstream ss(line);
    std::string id, custId, stId, timeStr, amtStr, st, payData;

    if (!std::getline(ss, id, '|')) return nullptr;
    std::getline(ss, custId, '|');
    std::getline(ss, stId, '|');
    std::getline(ss, timeStr, '|');
    std::getline(ss, amtStr, '|');
    std::getline(ss, st, '|');
    std::getline(ss, payData, '|');

    auto b = std::make_shared<Booking>(id, custId, nullptr, timeStr);
    double amt = 0.0;
    try {
        amt = amtStr.empty() ? 0.0 : std::stod(amtStr);
    } catch (...) {
        amt = 0.0;
    }

    std::shared_ptr<PaymentMethod> pm;
    if (!payData.empty() && payData != "NONE") {
        std::stringstream pss(payData);
        std::string kind, pId, p3, p4, p5;
        std::getline(pss, kind, ':');
        std::getline(pss, pId, ':');
        if (kind == "CASH") {
            std::getline(pss, p3, ':');
            double cash = p3.empty() ? amt : std::stod(p3);
            pm = std::make_shared<CashPayment>(pId, cash);
        } else if (kind == "EWALLET") {
            std::getline(pss, p3, ':');
            std::getline(pss, p4, ':');
            std::getline(pss, p5, ':');
            double disc = p5.empty() ? 0.0 : std::stod(p5);
            pm = std::make_shared<EWalletPayment>(pId, p3, p4, disc);
        }
    }
    b->restoreFromFile(amt, st, pm);
    return b;
}

std::string Booking::getBookingId() const { return bookingId; }
std::string Booking::getCustomerId() const { return customerId; }
std::shared_ptr<Customer> Booking::getCustomer() const { return customer; }
std::string Booking::getBookingTime() const { return bookingTime; }
void Booking::setBookingTime(const std::string& timeStr) { bookingTime = timeStr; }
std::string Booking::getStatus() const { return status; }
double Booking::getTotalAmount() const { return totalAmount; }
const std::vector<std::shared_ptr<Ticket>>& Booking::getTickets() const { return tickets; }
std::shared_ptr<PaymentMethod> Booking::getPayment() const { return payment; }

double Booking::calculateTotalRevenue(const std::vector<std::shared_ptr<Booking>>& bookings) {
    double sum = 0.0;
    for (const auto& b : bookings) {
        if (b && (b->getStatus() == "Confirmed" || b->getStatus() == "CONFIRMED")) {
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
    std::cout << "=== THỐNG KÊ DOANH THU BOOKING ===\n";
    std::cout << "Tổng số hóa đơn: " << bookings.size() << "\n";
    std::cout << "Doanh thu xác nhận (Confirmed): " << std::fixed << std::setprecision(0) << totalRev << " VND\n";
    for (const auto& kv : byStatus) {
        std::cout << " - Trạng thái [" << kv.first << "]: "
                  << std::fixed << std::setprecision(0) << kv.second << " VND\n";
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
