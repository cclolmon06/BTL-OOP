#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include "Movie.h"
#include "Room.h"
#include "Seat.h"

class Showtime {
private:
    std::string showtimeId;
    std::shared_ptr<Movie> movie;    // Quan hệ Kết hợp (Association) với Movie
    std::shared_ptr<Room> room;      // Quan hệ Kết hợp (Association) với Room
    std::string date;                // Định dạng: DD-MM-YYYY
    std::string startTime;           // Định dạng: HH:MM (24h)
    std::vector<Seat> seatMap;       // Bản sao danh sách ghế độc lập cho từng suất chiếu

    // Các hàm tiện ích xử lý thời gian & kiểm tra định dạng
    static int timeToMinutes(const std::string& timeStr);
    static std::string minutesToTime(int totalMinutes);
    static int dateToSortKey(const std::string& dateStr);
    static bool isValidDate(const std::string& dateStr);
    static bool isValidTime(const std::string& timeStr);

public:
    // Constructors & Destructor
    Showtime();
    Showtime(const std::string& showtimeId,
             std::shared_ptr<Movie> moviePtr,
             std::shared_ptr<Room> roomPtr,
             const std::string& showDate,
             const std::string& startTime);
    ~Showtime() = default;

    // Getters (const-correctness)
    std::string getShowtimeId() const;
    std::shared_ptr<Movie> getMovie() const;
    std::shared_ptr<Room> getRoom() const;
    std::string getDate() const;
    std::string getStartTime() const;
    std::string getEndTime() const;
    const std::vector<Seat>& getSeatMap() const;

    // Setters có kiểm tra ràng buộc (Encapsulation)
    void setShowtimeId(const std::string& id);
    void setMovie(std::shared_ptr<Movie> moviePtr);
    void setRoom(std::shared_ptr<Room> roomPtr);
    void setDate(const std::string& showDate);
    void setStartTime(const std::string& start);

    // Nghiệp vụ quản lý ghế độc lập trên từng suất chiếu
    bool isSeatAvailable(const std::string& seatCode) const;
    bool bookSeat(const std::string& seatCode);
    bool releaseSeat(const std::string& seatCode);
    std::string getSeatType(const std::string& seatCode) const;
    int getAvailableSeatCount() const;
    void displaySeatMap(std::ostream& os = std::cout) const;

    // Nghiệp vụ kiểm tra xung đột lịch chiếu trong cùng phòng
    bool isConflictWith(const Showtime& other) const;
    static bool hasScheduleConflict(const std::vector<std::shared_ptr<Showtime>>& existingShowtimes,
                                    const Showtime& candidate);

    // Quá tải toán tử (Operator Overloading)
    bool operator<(const Showtime& other) const;   // Sắp xếp suất chiếu theo ngày & giờ
    bool operator==(const Showtime& other) const;  // So sánh trùng suất chiếu
    friend std::ostream& operator<<(std::ostream& os, const Showtime& st);

    // Đọc / Ghi dữ liệu file (data/showtimes.txt)
    std::string serialize() const;
    static bool saveAllToFile(const std::string& filename,
                              const std::vector<std::shared_ptr<Showtime>>& showtimes);
    static std::vector<std::shared_ptr<Showtime>> loadAllFromFile(
        const std::string& filename,
        const std::vector<std::shared_ptr<Movie>>& movies,
        const std::vector<std::shared_ptr<Room>>& rooms);
};
