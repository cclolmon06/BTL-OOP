#include "Movie.h"
#include "Room.h"
#include "Seat.h"

#include <cassert>
#include <cstdio>
#include <iostream>
#include <sstream>
#include <vector>

void testMovie() {
    std::cout << "=== 1. KIEM THU LOP MOVIE & API ===\n";
    Movie m1("M001", "Dao, Pho va Piano", "Lich su", 100, 13, 85000, 8.9);
    Movie m2("M002", "Mai", "Tam ly", 131, 18, 95000, 8.5);

    assert(m1.getMovieId() == "M001");
    assert(m1.getId() == "M001");
    assert(m1.getAgeLimit() == 13);
    assert(m2 < m1); // Rating 8.5 < 8.9

    // Test validate du lieu sai (rating > 10.0)
    bool caughtError = false;
    try {
        m1.setRating(12.0);
    } catch (const std::invalid_argument&) {
        caughtError = true;
    }
    assert(caughtError);

    // Test Doc/Ghi file tam
    std::vector<Movie> listOut = {m1, m2};
    assert(Movie::saveMoviesToFile("movies_test.txt", listOut));

    std::vector<Movie> listIn = Movie::loadMoviesFromFile("movies_test.txt");
    assert(listIn.size() == 2);
    assert(listIn[0] == m1);
    assert(listIn[1].getTitle() == "Mai");

    // Test API findMovieById (ca global lan static)
    assert(findMovieById(listIn, "M002") != nullptr);
    assert(findMovieById(listIn, "M002")->getTitle() == "Mai");
    assert(Movie::findMovieById(listIn, "M999") == nullptr);

    std::remove("movies_test.txt");

    std::cout << m1 << "\n" << m2 << "\n";
    std::cout << "-> PASS Movie!\n\n";
}

void testSeat() {
    std::cout << "=== 2. KIEM THU LOP SEAT ===\n";
    Seat s1("A1", SeatType::Standard, false);
    assert(!s1.isBooked());
    assert(s1.book() == true);          // Dat lan 1: thanh cong
    assert(s1.book() == false);         // Dat trung: that bai
    assert(s1.cancelBooking() == true); // Huy dat: thanh cong
    assert(!s1.isBooked());

    // Test toan tu << va >> voi dinh dang A1|VIP|1
    Seat s2("B3", SeatType::VIP, true);
    std::stringstream ss;
    ss << s2 << "\n";
    Seat s3;
    ss >> s3;
    assert(s3.getSeatId() == "B3");
    assert(s3.getType() == SeatType::VIP);
    assert(s3.isBooked() == true);

    std::cout << "-> PASS Seat!\n\n";
}

void testRoom() {
    std::cout << "=== 3. KIEM THU LOP ROOM, SO DO GHE & API ===\n";
    Room r1("R001", "Phong 01", "IMAX", 4, 6);
    assert(r1.getTotalSeats() == 24);
    assert(r1.getAvailableSeatCount() == 24);

    // Kiem tra phan loai ghe tu dong (A,B: Standard | C: VIP | D: Couple)
    assert(r1.findSeat("A1")->getType() == SeatType::Standard);
    assert(r1.findSeat("C2")->getType() == SeatType::VIP);
    assert(r1.findSeat("D6")->getType() == SeatType::Couple);

    // Dat thu ghe (test ca chu thuong "c3")
    assert(r1.bookSeat("A1") == true);
    assert(r1.bookSeat("c3") == true);
    assert(r1.bookSeat("D6") == true);
    assert(r1.bookSeat("A1") == false); // Da dat truoc do
    assert(r1.getAvailableSeatCount() == 21);

    // In so do ghe truc quan
    r1.displaySeatMap();

    // Huy ghe bang releaseSeat & kiem tra API getAvailableSeats
    assert(r1.releaseSeat("A1") == true);
    assert(r1.isSeatAvailable("A1") == true);
    assert(r1.getAvailableSeatCount() == 22);
    assert(r1.getAvailableSeats().size() == 22);

    // Test Doc/Ghi file tam & API findRoomById
    std::vector<Room> roomsOut = {r1, Room("R002", "Phong 02", "2D", 3, 5)};
    assert(Room::saveRoomsToFile("rooms_test.txt", roomsOut));

    std::vector<Room> roomsIn = Room::loadRoomsFromFile("rooms_test.txt");
    assert(roomsIn.size() == 2);
    assert(roomsIn[0] == r1);
    assert(findRoomById(roomsIn, "R002") != nullptr);
    assert(findRoomById(roomsIn, "R002")->getRoomFormat() == "2D");
    assert(Room::findRoomById(roomsIn, "R999") == nullptr);

    std::remove("rooms_test.txt");

    std::cout << "-> PASS Room!\n\n";
}

int main() {
    testMovie();
    testSeat();
    testRoom();
    return 0;
}