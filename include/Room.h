#pragma once

#include "Seat.h"
#include <iostream>
#include <string>
#include <vector>

class Room {
private:
    std::string roomId;
    std::string roomName;
    std::string roomFormat; // VD: 2D, 3D, IMAX
    int rows;
    int cols;
    std::vector<std::vector<Seat>> seats; // Quan he Composition: Room chua Seat

    void initializeSeats();

public:
    Room();
    Room(const std::string& roomId, const std::string& roomName,
         const std::string& roomFormat, int rows, int cols);

    // Getters
    const std::string& getRoomId() const;
    const std::string& getRoomName() const;
    const std::string& getRoomFormat() const;
    int getRows() const;
    int getCols() const;
    int getTotalSeats() const;
    int getAvailableSeatCount() const;
    const std::vector<std::vector<Seat>>& getSeats() const;

    // Setters kem validate
    void setRoomName(const std::string& roomName);
    void setRoomFormat(const std::string& roomFormat);

    // Nghiep vu quan ly ghe
    Seat* findSeat(const std::string& seatId);
    const Seat* findSeat(const std::string& seatId) const;
    bool isSeatAvailable(const std::string& seatId) const;
    bool bookSeat(const std::string& seatId);
    bool cancelSeat(const std::string& seatId);
    bool releaseSeat(const std::string& seatId); // Alias cho cancelSeat

    // Hien thi so do ghe truc quan [O] / [X]
    void displaySeatMap() const;

    // Chuan hoa chuoi luu file VD: (R001|Phong 01|2D|5|8)
    std::string serialize() const;

    // Doc/Ghi danh sach phong ra file .txt
    static bool saveRoomsToFile(const std::string& filename, const std::vector<Room>& rooms);
    static std::vector<Room> loadRoomsFromFile(const std::string& filename);

    // API tim kiem phong theo ID
    std::vector<Seat> getAvailableSeats() const;
    static Room* findRoomById(std::vector<Room>& rooms, const std::string& roomId);
    static const Room* findRoomById(const std::vector<Room>& rooms, const std::string& roomId);

    // Nap chong toan tu
    bool operator==(const Room& other) const;
    friend std::ostream& operator<<(std::ostream& os, const Room& room);
    friend std::istream& operator>>(std::istream& is, Room& room);
};

// Ham API toan cuc
Room* findRoomById(std::vector<Room>& rooms, const std::string& roomId);
const Room* findRoomById(const std::vector<Room>& rooms, const std::string& roomId);