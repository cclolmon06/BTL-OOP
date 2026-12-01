#pragma once
#include <iostream>
#include <memory>
#include <string>

class Showtime;

class Ticket {
private:
    std::string ticketId;
    std::string seatCode;
    double basePrice;
    std::shared_ptr<Showtime> showtime;

protected:
    Ticket(const std::string& id, const std::string& seat, double price);
    static void validateCode(const std::string& code);
    static std::string normalizeSeat(std::string seat);
    void attachShowtime(std::shared_ptr<Showtime> st);

public:
    virtual ~Ticket() = default;

    const std::string& getTicketId() const;
    const std::string& getSeatCode() const;
    double getBasePrice() const;
    std::shared_ptr<Showtime> getShowtime() const;

    virtual double calculatePrice() const = 0;
    virtual std::string getTicketType() const = 0;

    virtual std::string serialize() const;
    virtual void print(std::ostream& os) const;
    friend std::ostream& operator<<(std::ostream& os, const Ticket& ticket);
};
