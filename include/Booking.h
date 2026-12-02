#pragma once
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "PaymentMethod.h"

class Customer;
class Ticket;

class Booking {
private:
    std::string bookingId;
    std::string customerId;
    std::shared_ptr<Customer> customer;
    std::vector<std::shared_ptr<Ticket>> tickets;
    std::shared_ptr<PaymentMethod> payment;
    std::string bookingTime;
    double totalAmount;
    std::string status; // "Confirmed", "Cancelled", "Pending"

public:
    Booking(const std::string& id = "",
            const std::string& custId = "",
            std::shared_ptr<Customer> cust = nullptr,
            const std::string& timeStr = "");

    Booking& operator+=(std::shared_ptr<Ticket> ticket);

    double calculateSubtotal() const;
    double calculateFinalTotal() const;
    bool confirmBooking(std::shared_ptr<PaymentMethod> paymentMethod);
    void cancelBooking();
    void restoreFromFile(double savedTotal, const std::string& savedStatus,
                         std::shared_ptr<PaymentMethod> pm);
    void displayBooking() const;

    std::string serialize() const;
    static std::shared_ptr<Booking> deserialize(const std::string& line);

    std::string getBookingId() const;
    std::string getCustomerId() const;
    std::shared_ptr<Customer> getCustomer() const;
    std::string getBookingTime() const;
    void setBookingTime(const std::string& timeStr);
    std::string getStatus() const;
    double getTotalAmount() const;
    const std::vector<std::shared_ptr<Ticket>>& getTickets() const;
    std::shared_ptr<PaymentMethod> getPayment() const;

    // Thong ke doanh thu tu danh sach hoa don
    static double calculateTotalRevenue(const std::vector<std::shared_ptr<Booking>>& bookings);
    static std::map<std::string, double> revenueByStatus(const std::vector<std::shared_ptr<Booking>>& bookings);
    static void printRevenueSummary(const std::vector<std::shared_ptr<Booking>>& bookings);

    // Doc / Ghi file data/bookings.txt
    static bool saveBookingsToFile(const std::string& filePath,
                                   const std::vector<std::shared_ptr<Booking>>& bookings);
    static std::vector<std::shared_ptr<Booking>> loadBookingsFromFile(const std::string& filePath);

    friend std::ostream& operator<<(std::ostream& os, const Booking& b);
};