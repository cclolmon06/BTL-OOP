#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

#if __has_include("Movie.h") && __has_include("Room.h") && __has_include("Showtime.h") && \
    __has_include("Person.h") && __has_include("Customer.h") && __has_include("Staff.h") && \
    __has_include("Ticket.h") && __has_include("StandardTicket.h") && \
    __has_include("VIPTicket.h") && __has_include("CoupleTicket.h") && \
    __has_include("PaymentMethod.h") && __has_include("CashPayment.h") && \
    __has_include("EWalletPayment.h") && __has_include("Booking.h")
#define CINEMA_MODULES_READY 1
#include "Booking.h"
#include "CashPayment.h"
#include "CoupleTicket.h"
#include "Customer.h"
#include "EWalletPayment.h"
#include "Movie.h"
#include "Room.h"
#include "Showtime.h"
#include "Staff.h"
#include "StandardTicket.h"
#include "VIPTicket.h"
#else
#define CINEMA_MODULES_READY 0
// Forward declarations cho các module đang chờ TV2–TV6 cài đặt
class Movie;
class Room;
class Showtime;
class Person;
class Customer;
class Booking;
#endif

/**
 * @brief Lop CinemaSystem: Dieu phoi he thong, STL containers, File I/O, Menu Console
 * Phu trach: Nhom truong - Thanh vien 1 (TV1)
 */
class CinemaSystem {
private:
    std::vector<std::shared_ptr<Movie>> movies;
    std::vector<std::shared_ptr<Room>> rooms;
    std::vector<std::shared_ptr<Showtime>> showtimes;
    std::map<std::string, std::shared_ptr<Person>> users; // Key: ID nguoi dung
    std::vector<std::shared_ptr<Booking>> bookings;
    std::string dataDir;

    std::string generateNextId(const std::string& prefix, size_t count) const;
    void seedDefaultData();

    // Ham tien ich nhap lieu an toan
    int readInt(const std::string& prompt, int minVal, int maxVal) const;
    double readDouble(const std::string& prompt, double minVal) const;
    std::string readLine(const std::string& prompt) const;

public:
    explicit CinemaSystem(const std::string& dataDir = "data");

    // Doc & Ghi toan bo du lieu
    bool loadAllData();
    bool saveAllData() const;

    // Tim kiem bang STL
    std::shared_ptr<Movie> findMovieById(const std::string& id) const;
    std::shared_ptr<Room> findRoomById(const std::string& id) const;
    std::shared_ptr<Showtime> findShowtimeById(const std::string& id) const;
    std::shared_ptr<Customer> findCustomerById(const std::string& id) const;
    std::shared_ptr<Booking> findBookingById(const std::string& id) const;

    // Chuc nang nghiep vu
    void listMovies(int sortMode = 0) const; // 0: mac dinh, 1: rating giam dan, 2: gia tang dan
    void searchMoviesByKeyword() const;
    void listShowtimes(const std::string& movieIdFilter = "") const;
    void listUsers() const;

    void handleBookTickets();
    void handleCancelBooking();
    void handleAddMovie();
    void handleAddShowtime();
    void handleRegisterCustomer();
    void handleRevenueReport() const;

    // Giao dien Menu Console
    void runMainMenu();
    void runCustomerMenu();
    void runStaffMenu();
};
