#include "Ticket.h"
#include "StandardTicket.h"
#include "VIPTicket.h"
#include "CoupleTicket.h"
#include <cctype>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>

namespace {
constexpr double surcharge3D = 20000.0;
constexpr double surchargeIMAX = 40000.0;
constexpr double vipRate = 0.30;
constexpr double coupleDiscount = 0.10;

std::string formatMoney(double amount) {
    std::ostringstream ss;
    ss.imbue(std::locale::classic());
    ss << std::fixed << std::setprecision(0) << amount << " VND";
    return ss.str();
}
}

Ticket::Ticket(const std::string& id, const std::string& seat, double price)
    : ticketId(id), seatCode(normalizeSeat(seat)), basePrice(price), showtime(nullptr) {
    validateCode(ticketId);
    if (!std::isfinite(price) || price < 0.0) {
        throw std::invalid_argument("Gia goc phai huu han va khong am!");
    }
    if (price > std::numeric_limits<double>::max() / 2.0) {
        throw std::invalid_argument("Gia goc qua lon!");
    }
}

void Ticket::validateCode(const std::string& code) {
    if (code.empty() || code.find_first_of("|:;\r\n \t") != std::string::npos) {
        throw std::invalid_argument("Ma ve/ghe khong hop le!");
    }
}

std::string Ticket::normalizeSeat(std::string seat) {
    validateCode(seat);
    for (char& ch : seat) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return seat;
}

void Ticket::attachShowtime(std::shared_ptr<Showtime> st) {
    if (!st) throw std::invalid_argument("Suat chieu khong hop le!");
    showtime = st;
}

const std::string& Ticket::getTicketId() const { return ticketId; }
const std::string& Ticket::getSeatCode() const { return seatCode; }
double Ticket::getBasePrice() const { return basePrice; }
std::shared_ptr<Showtime> Ticket::getShowtime() const { return showtime; }

std::string Ticket::serialize() const {
    std::ostringstream ss;
    ss.imbue(std::locale::classic());
    ss << getTicketType() << ':' << ticketId << ':' << seatCode << ':'
       << std::setprecision(std::numeric_limits<double>::max_digits10) << basePrice;
    return ss.str();
}

void Ticket::print(std::ostream& os) const {
    os << "Mã vé    : " << ticketId << '\n'
       << "Loại vé  : " << getTicketType() << '\n'
       << "Mã ghế   : " << seatCode << '\n'
       << "Giá gốc  : " << formatMoney(basePrice) << '\n';
}

std::ostream& operator<<(std::ostream& os, const Ticket& ticket) {
    os << "================================\n"
       << "           VÉ XEM PHIM\n"
       << "================================\n";
    ticket.print(os);
    os << "TỔNG TIỀN: " << formatMoney(ticket.calculatePrice()) << '\n'
       << "================================";
    return os;
}

StandardTicket::StandardTicket(const std::string& id, const std::string& seat,
                               double price, const std::string& format)
    : Ticket(id, seat, price), roomFormat(format) {
    if (format != "2D" && format != "3D" && format != "IMAX") {
        throw std::invalid_argument("Dinh dang phong phai la 2D, 3D hoac IMAX!");
    }
}

const std::string& StandardTicket::getRoomFormat() const { return roomFormat; }

double StandardTicket::calculatePrice() const {
    if (roomFormat == "3D") return getBasePrice() + surcharge3D;
    if (roomFormat == "IMAX") return getBasePrice() + surchargeIMAX;
    return getBasePrice();
}

std::string StandardTicket::getTicketType() const { return "STANDARD"; }

void StandardTicket::print(std::ostream& os) const {
    Ticket::print(os);
    os << "Định dạng: " << roomFormat << '\n'
       << "Phụ thu  : " << formatMoney(calculatePrice() - getBasePrice()) << '\n';
}

VIPTicket::VIPTicket(const std::string& id, const std::string& seat,
                     double price, bool combo)
    : Ticket(id, seat, price), includeCombo(combo) {}

VIPTicket::VIPTicket(const std::string& id, std::shared_ptr<Showtime> st,
                     const std::string& seat, double price, bool combo)
    : VIPTicket(id, seat, price, combo) {
    attachShowtime(st);
}

bool VIPTicket::hasCombo() const { return includeCombo; }
bool VIPTicket::getIncludeCombo() const { return includeCombo; }
double VIPTicket::getComboFee() const { return comboFee; }

double VIPTicket::calculatePrice() const {
    return getBasePrice() * (1.0 + vipRate) + (includeCombo ? comboFee : 0.0);
}

std::string VIPTicket::getTicketType() const { return "VIP"; }
std::string VIPTicket::serialize() const {
    return Ticket::serialize() + (includeCombo ? ":1" : ":0");
}

void VIPTicket::print(std::ostream& os) const {
    Ticket::print(os);
    os << "Phụ thu  : " << formatMoney(getBasePrice() * vipRate) << '\n'
       << "Combo    : " << (includeCombo ? "Có" : "Không") << '\n'
       << "Tiền combo: " << formatMoney(includeCombo ? comboFee : 0.0) << '\n';
}

CoupleTicket::CoupleTicket(const std::string& id, const std::string& firstSeat,
                           const std::string& secondSeat, double price)
    : Ticket(id, firstSeat, price), secondSeatCode(normalizeSeat(secondSeat)) {
    if (getSeatCode() == secondSeatCode) {
        throw std::invalid_argument("Ve doi phai co hai ghe khac nhau!");
    }
}

CoupleTicket::CoupleTicket(const std::string& id, std::shared_ptr<Showtime> st,
                           const std::string& firstSeat, const std::string& secondSeat,
                           double price)
    : CoupleTicket(id, firstSeat, secondSeat, price) {
    attachShowtime(st);
}

const std::string& CoupleTicket::getSecondSeatCode() const { return secondSeatCode; }

double CoupleTicket::calculatePrice() const {
    return getBasePrice() * 2.0 * (1.0 - coupleDiscount);
}

std::string CoupleTicket::getTicketType() const { return "COUPLE"; }
std::string CoupleTicket::serialize() const {
    return Ticket::serialize() + ':' + secondSeatCode;
}

void CoupleTicket::print(std::ostream& os) const {
    Ticket::print(os);
    os << "Ghế thứ 2: " << secondSeatCode << '\n'
       << "Giảm giá : " << static_cast<int>(coupleDiscount * 100) << "%\n";
}
