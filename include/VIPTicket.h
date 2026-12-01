#pragma once
#include "Ticket.h"

class VIPTicket : public Ticket {
private:
    bool includeCombo;
    static constexpr double comboFee = 65000.0;

public:
    VIPTicket(const std::string& id, const std::string& seat,
              double price, bool combo = false);
    VIPTicket(const std::string& id, std::shared_ptr<Showtime> st,
              const std::string& seat, double price, bool combo = false);

    bool hasCombo() const;
    bool getIncludeCombo() const;
    double getComboFee() const;
    double calculatePrice() const override;
    std::string getTicketType() const override;
    std::string serialize() const override;
    void print(std::ostream& os) const override;
};
