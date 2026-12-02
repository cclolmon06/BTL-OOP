#include "Showtime.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// ==================== HÀM TIỆN ÍCH NỘI BỘ ====================

int Showtime::timeToMinutes(const std::string& timeStr) {
    int hh = 0, mm = 0;
    if (std::sscanf(timeStr.c_str(), "%d:%d", &hh, &mm) != 2) {
        throw std::invalid_argument("Định dạng giờ không hợp lệ (yêu cầu HH:MM): " + timeStr);
    }
    return hh * 60 + mm;
}

std::string Showtime::minutesToTime(int totalMinutes) {
    int normalized = totalMinutes % (24 * 60);
    int hh = normalized / 60;
    int mm = normalized % 60;
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hh << ":"
        << std::setfill('0') << std::setw(2) << mm;
    return oss.str();
}

int Showtime::dateToSortKey(const std::string& dateStr) {
    int d = 0, m = 0, y = 0;
    if (std::sscanf(dateStr.c_str(), "%d-%d-%d", &d, &m, &y) != 3) {
        return 0;
    }
    return y * 10000 + m * 100 + d;
}

bool Showtime::isValidDate(const std::string& dateStr) {
    if (dateStr.size() != 10 || dateStr[2] != '-' || dateStr[5] != '-') return false;
    for (size_t i = 0; i < dateStr.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (dateStr[i] < '0' || dateStr[i] > '9') return false;
    }
    int d = 0, m = 0, y = 0;
    if (std::sscanf(dateStr.c_str(), "%d-%d-%d", &d, &m, &y) != 3) return false;
    if (y < 2000 || m < 1 || m > 12 || d < 1) return false;
    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[m - 1];
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) {
        maxDay = 29;
    }
    return d <= maxDay;
}

bool Showtime::isValidTime(const std::string& timeStr) {
    if (timeStr.size() != 5 || timeStr[2] != ':') return false;
    int hh = 0, mm = 0;
    if (std::sscanf(timeStr.c_str(), "%d:%d", &hh, &mm) != 2) return false;
    return (hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59);
}

// ==================== CONSTRUCTORS ====================

Showtime::Showtime()
    : showtimeId(""),
      movie(nullptr),
      room(nullptr),
      date("01-01-2026"),
      startTime("00:00"),
      seatMap() {}

Showtime::Showtime(const std::string& showtimeId,
                   std::shared_ptr<Movie> moviePtr,
                   std::shared_ptr<Room> roomPtr,
                   const std::string& showDate,
                   const std::string& startTime)
    : showtimeId(""),
      movie(nullptr),
      room(nullptr),
      date("01-01-2026"),
      startTime("00:00"),
      seatMap() {
    setShowtimeId(showtimeId);
    setMovie(moviePtr);
    setDate(showDate);
    setStartTime(startTime);
    setRoom(roomPtr); // Sao chép danh sách ghế độc lập từ Room sang seatMap
}

// ==================== GETTERS & SETTERS ====================

std::string Showtime::getShowtimeId() const { return showtimeId; }
std::shared_ptr<Movie> Showtime::getMovie() const { return movie; }
std::shared_ptr<Room> Showtime::getRoom() const { return room; }
std::string Showtime::getDate() const { return date; }
std::string Showtime::getStartTime() const { return startTime; }

std::string Showtime::getEndTime() const {
    if (!movie) return startTime;
    int endMin = timeToMinutes(startTime) + movie->getDurationMinutes();
    return minutesToTime(endMin);
}

const std::vector<Seat>& Showtime::getSeatMap() const {
    return seatMap;
}

void Showtime::setShowtimeId(const std::string& id) {
    if (id.empty()) {
        throw std::invalid_argument("Mã suất chiếu (showtimeId) không được để trống.");
    }
    showtimeId = id;
}

void Showtime::setMovie(std::shared_ptr<Movie> moviePtr) {
    if (!moviePtr) {
        throw std::invalid_argument("Suất chiếu phải liên kết với một bộ phim hợp lệ.");
    }
    movie = moviePtr;
}

void Showtime::setRoom(std::shared_ptr<Room> roomPtr) {
    if (!roomPtr) {
        throw std::invalid_argument("Suất chiếu phải liên kết với một phòng chiếu hợp lệ.");
    }
    room = roomPtr;
    seatMap.clear();
    const auto& roomSeats2D = room->getSeats();
    for (const auto& rowSeats : roomSeats2D) {
        for (Seat seatCopy : rowSeats) {
            if (seatCopy.isBooked()) {
                seatCopy.cancelBooking();
            }
            seatMap.push_back(seatCopy);
        }
    }
}

void Showtime::setDate(const std::string& showDate) {
    if (!isValidDate(showDate)) {
        throw std::invalid_argument("Ngày chiếu không hợp lệ (yêu cầu DD-MM-YYYY): " + showDate);
    }
    date = showDate;
}

void Showtime::setStartTime(const std::string& start) {
    if (!isValidTime(start)) {
        throw std::invalid_argument("Giờ bắt đầu không hợp lệ (yêu cầu HH:MM): " + start);
    }
    startTime = start;
}

// ==================== QUẢN LÝ GHẾ RIÊNG TỪNG SUẤT ====================

bool Showtime::isSeatAvailable(const std::string& seatCode) const {
    auto it = std::find_if(seatMap.begin(), seatMap.end(),
        [&](const Seat& s) { return s.getSeatId() == seatCode; });
    return (it != seatMap.end()) && (!it->isBooked());
}

bool Showtime::bookSeat(const std::string& seatCode) {
    auto it = std::find_if(seatMap.begin(), seatMap.end(),
        [&](const Seat& s) { return s.getSeatId() == seatCode; });
    if (it == seatMap.end()) {
        return false;
    }
    return it->book();
}

bool Showtime::releaseSeat(const std::string& seatCode) {
    auto it = std::find_if(seatMap.begin(), seatMap.end(),
        [&](const Seat& s) { return s.getSeatId() == seatCode; });
    if (it == seatMap.end()) {
        return false;
    }
    return it->cancelBooking();
}

std::string Showtime::getSeatType(const std::string& seatCode) const {
    auto it = std::find_if(seatMap.begin(), seatMap.end(),
        [&](const Seat& s) { return s.getSeatId() == seatCode; });
    return (it != seatMap.end()) ? it->getTypeString() : "Unknown";
}

int Showtime::getAvailableSeatCount() const {
    return static_cast<int>(std::count_if(seatMap.begin(), seatMap.end(),
        [](const Seat& s) { return !s.isBooked(); }));
}

void Showtime::displaySeatMap(std::ostream& os) const {
    os << "\n--- SƠ ĐỒ GHẾ SUẤT CHIẾU [" << showtimeId << "] | "
       << (movie ? movie->getTitle() : "N/A")
       << " (" << date << " | " << startTime << " - " << getEndTime() << ") ---\n";
    os << "Chú thích: [O] Thường   [V] VIP   [C] Ghế đôi   [X] Đã đặt\n\n";

    char currentRow = '\0';
    for (const auto& seat : seatMap) {
        const std::string& code = seat.getSeatId();
        if (!code.empty() && code[0] != currentRow) {
            if (currentRow != '\0') os << "\n";
            currentRow = code[0];
        }
        char mark = 'O';
        if (seat.isBooked()) mark = 'X';
        else if (seat.getType() == SeatType::VIP) mark = 'V';
        else if (seat.getType() == SeatType::Couple) mark = 'C';
        os << code << "[" << mark << "]  ";
    }
    os << "\n\nSố ghế còn trống: " << getAvailableSeatCount() << "/" << seatMap.size() << "\n";
}

// ==================== KIỂM TRA XUNG ĐỘT LỊCH CHIẾU ====================

bool Showtime::isConflictWith(const Showtime& other) const {
    if (!room || !other.room || !movie || !other.movie) return false;

    // Khác phòng hoặc khác ngày thì không bao giờ trùng lịch
    if (room->getRoomId() != other.room->getRoomId()) return false;
    if (date != other.date) return false;

    int start1 = timeToMinutes(startTime);
    int end1   = start1 + movie->getDurationMinutes();

    int start2 = timeToMinutes(other.startTime);
    int end2   = start2 + other.movie->getDurationMinutes();

    // Hai đoạn thời gian [start1, end1) và [start2, end2) giao nhau khi:
    return (start1 < end2) && (start2 < end1);
}

bool Showtime::hasScheduleConflict(const std::vector<std::shared_ptr<Showtime>>& existingShowtimes,
                                   const Showtime& candidate) {
    return std::any_of(existingShowtimes.begin(), existingShowtimes.end(),
        [&](const std::shared_ptr<Showtime>& st) {
            return st && (st->getShowtimeId() != candidate.getShowtimeId()) &&
                   st->isConflictWith(candidate);
        });
}

// ==================== QUÁ TẢI TOÁN TỬ ====================

bool Showtime::operator<(const Showtime& other) const {
    int key1 = dateToSortKey(date);
    int key2 = dateToSortKey(other.date);
    if (key1 != key2) {
        return key1 < key2;
    }
    if (startTime != other.startTime) {
        return startTime < other.startTime;
    }
    return showtimeId < other.showtimeId;
}

bool Showtime::operator==(const Showtime& other) const {
    if (showtimeId == other.showtimeId) return true;
    if (room && other.room) {
        return (room->getRoomId() == other.room->getRoomId()) &&
               (date == other.date) &&
               (startTime == other.startTime);
    }
    return false;
}

std::ostream& operator<<(std::ostream& os, const Showtime& st) {
    os << std::left
       << std::setw(8)  << st.showtimeId
       << std::setw(26) << (st.movie ? st.movie->getTitle() : "N/A")
       << std::setw(10) << (st.room ? st.room->getRoomId() : "N/A")
       << std::setw(13) << st.date
       << std::setw(15) << (st.startTime + "-" + st.getEndTime())
       << st.getAvailableSeatCount() << " ghế trống";
    return os;
}

// ==================== ĐỌC / GHI DỮ LIỆU FILE (data/showtimes.txt) ====================

std::string Showtime::serialize() const {
    std::vector<std::string> bookedCodes;
    for (const auto& seat : seatMap) {
        if (seat.isBooked()) {
            bookedCodes.push_back(seat.getSeatId());
        }
    }

    std::string bookedStr = "NONE";
    if (!bookedCodes.empty()) {
        std::ostringstream seatOss;
        for (size_t i = 0; i < bookedCodes.size(); ++i) {
            if (i > 0) seatOss << ",";
            seatOss << bookedCodes[i];
        }
        bookedStr = seatOss.str();
    }

    std::ostringstream oss;
    oss << showtimeId << "|"
        << (movie ? movie->getMovieId() : "UNKNOWN") << "|"
        << (room ? room->getRoomId() : "UNKNOWN") << "|"
        << date << "|"
        << startTime << "|"
        << bookedStr;
    return oss.str();
}

bool Showtime::saveAllToFile(const std::string& filename,
                             const std::vector<std::shared_ptr<Showtime>>& showtimes) {
    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        std::cerr << "[Lỗi] Không thể mở file để ghi: " << filename << "\n";
        return false;
    }

    for (const auto& st : showtimes) {
        if (st && st->getMovie() && st->getRoom()) {
            outFile << st->serialize() << "\n";
        }
    }

    outFile.close();
    return true;
}

std::vector<std::shared_ptr<Showtime>> Showtime::loadAllFromFile(
    const std::string& filename,
    const std::vector<std::shared_ptr<Movie>>& movies,
    const std::vector<std::shared_ptr<Room>>& rooms) {

    std::vector<std::shared_ptr<Showtime>> result;
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        std::cerr << "[Cảnh báo] Chưa tìm thấy file dữ liệu: " << filename << "\n";
        return result;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string id, movieId, roomId, showDate, start, bookedStr;

        if (!std::getline(ss, id, '|') ||
            !std::getline(ss, movieId, '|') ||
            !std::getline(ss, roomId, '|') ||
            !std::getline(ss, showDate, '|') ||
            !std::getline(ss, start, '|') ||
            !std::getline(ss, bookedStr)) {
            continue;
        }

        auto movieIt = std::find_if(movies.begin(), movies.end(),
            [&](const std::shared_ptr<Movie>& m) { return m && m->getMovieId() == movieId; });
        auto roomIt = std::find_if(rooms.begin(), rooms.end(),
            [&](const std::shared_ptr<Room>& r) { return r && r->getRoomId() == roomId; });

        if (movieIt != movies.end() && roomIt != rooms.end()) {
            try {
                auto st = std::make_shared<Showtime>(id, *movieIt, *roomIt, showDate, start);
                if (bookedStr != "NONE" && !bookedStr.empty()) {
                    std::stringstream seatStream(bookedStr);
                    std::string code;
                    while (std::getline(seatStream, code, ',')) {
                        if (!code.empty()) {
                            st->bookSeat(code);
                        }
                    }
                }
                result.push_back(st);
            } catch (const std::exception& e) {
                std::cerr << "[Lỗi đọc suất chiếu " << id << "]: " << e.what() << "\n";
            }
        }
    }

    inFile.close();
    return result;
}
