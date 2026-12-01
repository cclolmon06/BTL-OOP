#pragma once
#include "Ticket.h"

class CoupleTicket : public Ticket {
private:
    std::string secondSeatCode;

public:
    CoupleTicket(const std::string& id, const std::string& firstSeat,
                 const std::string& secondSeat, double price);
    CoupleTicket(const std::string& id, std::shared_ptr<Showtime> st,
                 const std::string& firstSeat, const std::string& secondSeat,
                 double price);

    const std::string& getSecondSeatCode() const;
    double calculatePrice() const override;
    std::string getTicketType() const override;
    std::string serialize() const override;
    void print(std::ostream& os) const override;
};
