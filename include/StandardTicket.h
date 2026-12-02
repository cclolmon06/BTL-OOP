#pragma once
#include "Ticket.h"
#include <stdexcept>

class StandardTicket : public Ticket {
private:
    std::string roomFormat;

    template <typename T>
    static std::string readRoomFormat(const std::shared_ptr<T>& st) {
        if (!st || !st->getRoom()) {
            throw std::invalid_argument("Suất chiếu hoặc phòng không hợp lệ!");
        }
        return st->getRoom()->getRoomFormat();
    }

public:
    StandardTicket(const std::string& id, const std::string& seat,
                   double price, const std::string& format = "2D");

    template <typename T>
    StandardTicket(const std::string& id, std::shared_ptr<T> st,
                   const std::string& seat, double price)
        : StandardTicket(id, seat, price, readRoomFormat(st)) {
        attachShowtime(st);
    }

    const std::string& getRoomFormat() const;
    double calculatePrice() const override;
    std::string getTicketType() const override;
    void print(std::ostream& os) const override;
};
