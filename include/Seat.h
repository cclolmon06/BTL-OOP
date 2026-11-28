#pragma once

#include <iostream>
#include <string>

enum class SeatType {
    Standard,
    VIP,
    Couple
};

class Seat {
private:
    std::string seatId;   // VD: A1, B5, E2
    SeatType type;        // Standard, VIP, Couple
    bool booked;          // true: da dat, false: trong

public:
    Seat();
    Seat(const std::string& seatId, SeatType type = SeatType::Standard, bool booked = false);

    // Getters (co const)
    const std::string& getSeatId() const;
    SeatType getType() const;
    std::string getTypeString() const;
    bool isBooked() const;

    // Setters & Nghiep vu dat/huy ghe
    void setSeatId(const std::string& seatId);
    void setType(SeatType type);
    bool book();          // Tra ve false neu ghe da dat truoc do
    bool cancelBooking(); // Tra ve false neu ghe dang trong

    // Ham tien ich chuyen doi Enum <-> String
    static std::string typeToString(SeatType type);
    static SeatType stringToType(const std::string& str);

    // Hien thi trang thai [O] hoac [X]
    void display() const;

    // Nap chong toan tu
    bool operator==(const Seat& other) const;
    bool operator<(const Seat& other) const;

    // Doc/Ghi file phan cach bang dau '|' VD: A1|Standard|0
    friend std::ostream& operator<<(std::ostream& os, const Seat& seat);
    friend std::istream& operator>>(std::istream& is, Seat& seat);
};