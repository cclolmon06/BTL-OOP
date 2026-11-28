#include "Customer.h"
#include "Staff.h"

#include <cassert>
#include <sstream>
#include <stdexcept>
#include <string>

template <typename Function>
static void expectInvalidArgument(Function function) {
    bool threw = false;
    try {
        function();
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);
}

int main() {
    Customer customer("C100", "Nguyen Van An", "0901234567", "an@example.com", 199);
    assert(customer.getRole() == "Customer");
    assert(customer.getMembershipTier() == "Standard");
    customer += 1;
    assert(customer.getMembershipTier() == "Silver");
    assert(customer.getDiscountRate() == 0.05);
    customer += 300;
    assert(customer.getLoyaltyPoints() == 500);
    assert(customer.getMembershipTier() == "Gold");
    assert(customer.serialize() == "CUSTOMER|C100|Nguyen Van An|0901234567|an@example.com|500");

    expectInvalidArgument([&] { customer.setPhone("09012A4567"); });
    expectInvalidArgument([&] { customer.setPhone("12345678"); });
    expectInvalidArgument([&] { customer.setEmail("not-an-email"); });
    expectInvalidArgument([&] { customer += -1; });

    Staff staff("ST01", "Le Minh Quan", "0988777666", "quan@cinema.vn",
                "Quan ly", 12000000.0, "Toi");
    assert(staff.getRole() == "Staff");
    assert(staff.calculateMonthlyIncome(0) == 12000000.0);
    assert(staff.calculateMonthlyIncome(8) > staff.getBaseSalary());
    assert(staff.serialize().find("STAFF|ST01|Le Minh Quan|0988777666|quan@cinema.vn|Quan ly|") == 0);
    expectInvalidArgument([&] { staff.calculateMonthlyIncome(-1); });

    std::ostringstream output;
    output << static_cast<const Person&>(customer);
    assert(output.str().find("[Customer] C100 | Nguyen Van An") == 0);
    return 0;
}
