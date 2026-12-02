#include "StandardTicket.h"
#include "VIPTicket.h"
#include "CoupleTicket.h"
#include <cassert>
#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <vector>

void checkPrice(double actual, double expected) {
    assert(std::abs(actual - expected) < 0.000001);
}

void testStandardTicket() {
    StandardTicket a("T1", "A1", 100000, "2D");
    StandardTicket b("T2", "A2", 100000, "3D");
    StandardTicket c("T3", "A3", 100000, "IMAX");
    checkPrice(a.calculatePrice(), 100000);
    checkPrice(b.calculatePrice(), 120000);
    checkPrice(c.calculatePrice(), 140000);
    assert(a.getTicketType() == "STANDARD");
    assert(!a.getShowtime());
    std::cout << "-> PASS StandardTicket!\n";
}

void testVIPTicket() {
    VIPTicket a("T4", "C1", 100000);
    VIPTicket b("T5", "C2", 100000, true);
    checkPrice(a.calculatePrice(), 130000);
    checkPrice(b.calculatePrice(), 195000);
    assert(!a.hasCombo() && b.hasCombo());
    std::cout << "-> PASS VIPTicket!\n";
}

void testCoupleTicket() {
    CoupleTicket a("T6", "E1", "E2", 100000);
    checkPrice(a.calculatePrice(), 180000);
    assert(a.getSecondSeatCode() == "E2");
    std::cout << "-> PASS CoupleTicket!\n";
}

void testPolymorphism() {
    static_assert(std::is_abstract_v<Ticket>);
    static_assert(std::has_virtual_destructor_v<Ticket>);
    std::vector<std::shared_ptr<Ticket>> tickets;
    tickets.push_back(std::make_shared<StandardTicket>("T1", "A1", 100000));
    tickets.push_back(std::make_shared<VIPTicket>("T2", "C1", 100000, true));
    tickets.push_back(std::make_shared<CoupleTicket>("T3", "E1", "E2", 100000));
    double total = 0.0;
    for (const auto& ticket : tickets) {
        total += ticket->calculatePrice();
        std::cout << *ticket << "\n";
    }
    checkPrice(total, 475000);
    std::cout << "-> PASS Polymorphism! Tong = 475000 VND\n";
}

template <typename F>
void expectInvalid(F action) {
    bool caught = false;
    try { action(); }
    catch (const std::invalid_argument&) { caught = true; }
    assert(caught);
}

void testValidation() {
    expectInvalid([] { StandardTicket t("T1", "A1", -1); });
    expectInvalid([] { StandardTicket t("T1", "A1", std::numeric_limits<double>::infinity()); });
    expectInvalid([] { StandardTicket t("T1", "A1", std::numeric_limits<double>::quiet_NaN()); });
    expectInvalid([] { StandardTicket t("T1", "", 100000); });
    expectInvalid([] { StandardTicket t("", "A1", 100000); });
    expectInvalid([] { StandardTicket t("T:1", "A1", 100000); });
    expectInvalid([] { StandardTicket t("T1", "A1", 100000, "4D"); });
    expectInvalid([] { CoupleTicket t("T1", "E1", "e1", 100000); });
    expectInvalid([] { CoupleTicket t("T1", "E1", "", 100000); });
    StandardTicket freeTicket("FREE", "a1", 0);
    checkPrice(freeTicket.calculatePrice(), 0);
    assert(freeTicket.getSeatCode() == "A1");
    std::cout << "-> PASS Validation!\n";
}

void testOutputAndSerialization() {
    StandardTicket a("T1", "A1", 100000, "IMAX");
    VIPTicket b("T2", "C1", 100000, true);
    CoupleTicket c("T3", "E1", "E2", 100000);
    assert(a.serialize() == "STANDARD:T1:A1:100000");
    assert(b.serialize() == "VIP:T2:C1:100000:1");
    assert(c.serialize() == "COUPLE:T3:E1:100000:E2");
    std::ostringstream out;
    out << b;
    assert(out.str().find("195000 VND") != std::string::npos);
    assert(out.str().find("Combo    : Có") != std::string::npos);
    std::cout << "-> PASS Output & Serialization!\n";
}

int main() {
    testStandardTicket();
    testVIPTicket();
    testCoupleTicket();
    testPolymorphism();
    testValidation();
    testOutputAndSerialization();
    std::cout << "ALL TICKET TESTS PASSED\n";
    return 0;
}
