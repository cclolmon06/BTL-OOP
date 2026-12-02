#include "Movie.h"
#include "Seat.h"
#include "Room.h"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

//::::::::::::::::::::: 1. CAI DAT LOP MOVIE :::::::::::::::::::::
// --- Khoi tao (Constructors) ---
Movie::Movie()
    : movieId(""), title(""), genre(""), durationMinutes(90), ageLimit(0), basePrice(0.0), rating(0.0) {}

Movie::Movie(const std::string& movieId, const std::string& title, const std::string& genre,
             int durationMinutes, int ageLimit, double basePrice, double rating)
    : movieId(movieId) {
    if (movieId.empty()) {
        throw std::invalid_argument("Mã phim không được để trống!");
    }
    setTitle(title);
    setGenre(genre);
    setDurationMinutes(durationMinutes);
    setAgeLimit(ageLimit);
    setBasePrice(basePrice);
    setRating(rating);
}

// --- Getters ---
std::string Movie::getMovieId() const { return movieId; }
std::string Movie::getId() const { return movieId; }
std::string Movie::getTitle() const { return title; }
std::string Movie::getGenre() const { return genre; }
int Movie::getDurationMinutes() const { return durationMinutes; }
int Movie::getAgeLimit() const { return ageLimit; }
double Movie::getBasePrice() const { return basePrice; }
double Movie::getRating() const { return rating; }

// --- Setters kèm kiểm tra dữ liệu ---
void Movie::setTitle(const std::string& title) {
    if (title.empty()) {
        throw std::invalid_argument("Tên phim không được để trống!");
    }
    this->title = title;
}

void Movie::setGenre(const std::string& genre) {
    if (genre.empty()) {
        throw std::invalid_argument("Thể loại phim không được để trống!");
    }
    this->genre = genre;
}

void Movie::setDurationMinutes(int durationMinutes) {
    if (durationMinutes <= 0) {
        throw std::invalid_argument("Thời lượng phim phải > 0 phút!");
    }
    this->durationMinutes = durationMinutes;
}

void Movie::setAgeLimit(int ageLimit) {
    if (ageLimit < 0 || ageLimit > 21) {
        throw std::invalid_argument("Giới hạn độ tuổi không hợp lệ (0..21)!");
    }
    this->ageLimit = ageLimit;
}

void Movie::setBasePrice(double basePrice) {
    if (basePrice < 0.0) {
        throw std::invalid_argument("Giá vé gốc phải >= 0!");
    }
    this->basePrice = basePrice;
}

void Movie::setRating(double rating) {
    if (rating < 0.0 || rating > 10.0) {
        throw std::invalid_argument("Điểm đánh giá (rating) phải từ 0.0 đến 10.0!");
    }
    this->rating = rating;
}

// --- File I/O & Serialize ---
std::string Movie::serialize() const {
    // Dinh dang chuan: M001|Ten phim|The loai|Thoi luong|Do tuoi|Gia ve|Rating
    std::ostringstream oss;
    oss << movieId << "|" << title << "|" << genre << "|"
        << durationMinutes << "|" << ageLimit << "|"
        << static_cast<long long>(basePrice) << "|"
        << std::fixed << std::setprecision(1) << rating;
    return oss.str();
}

bool Movie::saveMoviesToFile(const std::string& filename, const std::vector<Movie>& movies) {
    std::ofstream out(filename);
    if (!out.is_open()) return false;
    for (const auto& m : movies) {
        out << m.serialize() << "\n";
    }
    return true;
}

std::vector<Movie> Movie::loadMoviesFromFile(const std::string& filename) {
    std::vector<Movie> result;
    std::ifstream in(filename);
    if (!in.is_open()) return result;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id, t, g, durStr, ageStr, priceStr, rateStr;
        if (std::getline(ss, id, '|') && std::getline(ss, t, '|') &&
            std::getline(ss, g, '|') && std::getline(ss, durStr, '|') &&
            std::getline(ss, ageStr, '|') && std::getline(ss, priceStr, '|') &&
            std::getline(ss, rateStr)) {
            try {
                result.emplace_back(id, t, g, std::stoi(durStr), std::stoi(ageStr),
                                    std::stod(priceStr), std::stod(rateStr));
            } catch (...) {
            }
        }
    }
    return result;
}

// --- API tim kiem cung cap cho nhom ---
Movie* Movie::findMovieById(std::vector<Movie>& movies, const std::string& movieId) {
    for (auto& m : movies) {
        if (m.getMovieId() == movieId) {
            return &m;
        }
    }
    return nullptr;
}

const Movie* Movie::findMovieById(const std::vector<Movie>& movies, const std::string& movieId) {
    for (const auto& m : movies) {
        if (m.getMovieId() == movieId) {
            return &m;
        }
    }
    return nullptr;
}

Movie* findMovieById(std::vector<Movie>& movies, const std::string& movieId) {
    return Movie::findMovieById(movies, movieId);
}

const Movie* findMovieById(const std::vector<Movie>& movies, const std::string& movieId) {
    return Movie::findMovieById(movies, movieId);
}

// --- Nap chong toan tu ---
bool Movie::operator==(const Movie& other) const {
    return this->movieId == other.movieId;
}

bool Movie::operator<(const Movie& other) const {
    if (this->rating != other.rating) {
        return this->rating < other.rating;
    }
    return this->title < other.title;
}

std::ostream& operator<<(std::ostream& os, const Movie& movie) {
    std::string ageTag = (movie.ageLimit == 0) ? "P" : ("T" + std::to_string(movie.ageLimit));
    os << "[" << movie.movieId << "] " << movie.title
       << " (" << ageTag << ") | Thể loại: " << movie.genre
       << " | Thời lượng: " << movie.durationMinutes << " phút"
       << " | Giá gốc: " << static_cast<long long>(movie.basePrice) << " VND"
       << " | Đánh giá: " << std::fixed << std::setprecision(1) << movie.rating << "/10";
    return os;
}

std::istream& operator>>(std::istream& is, Movie& movie) {
    std::string line;
    if (!std::getline(is, line) || line.empty()) return is;

    std::stringstream ss(line);
    std::string id, t, g, durStr, ageStr, priceStr, rateStr;
    if (std::getline(ss, id, '|') && std::getline(ss, t, '|') &&
        std::getline(ss, g, '|') && std::getline(ss, durStr, '|') &&
        std::getline(ss, ageStr, '|') && std::getline(ss, priceStr, '|') &&
        std::getline(ss, rateStr)) {
        movie = Movie(id, t, g, std::stoi(durStr), std::stoi(ageStr),
                      std::stod(priceStr), std::stod(rateStr));
    }
    return is;
}

//::::::::::::::::::::: 2. CAI DAT LOP SEAT :::::::::::::::::::::
// --- Khoi tao (Constructors) ---
Seat::Seat() : seatId(""), type(SeatType::Standard), booked(false) {}

Seat::Seat(const std::string& seatId, SeatType type, bool booked)
    : seatId(""), type(type), booked(booked) {
    setSeatId(seatId);
}

// --- Getters ---
const std::string& Seat::getSeatId() const { return seatId; }
SeatType Seat::getType() const { return type; }
std::string Seat::getTypeString() const { return typeToString(type); }
bool Seat::isBooked() const { return booked; }

// --- Setters & Nghiep vu dat/huy ghe ---
void Seat::setSeatId(const std::string& seatId) {
    if (seatId.empty()) {
        throw std::invalid_argument("Mã ghế (seatId) không được để trống.");
    }
    this->seatId = seatId;
}

void Seat::setType(SeatType type) {
    this->type = type;
}

bool Seat::book() {
    if (booked) {
        return false; // Da co nguoi dat
    }
    booked = true;
    return true;
}

bool Seat::cancelBooking() {
    if (!booked) {
        return false; // Ghe dang trong
    }
    booked = false;
    return true;
}

// --- Chuyen doi Enum <-> String ---
std::string Seat::typeToString(SeatType type) {
    switch (type) {
        case SeatType::VIP: return "VIP";
        case SeatType::Couple: return "Couple";
        case SeatType::Standard:
        default: return "Standard";
    }
}

SeatType Seat::stringToType(const std::string& str) {
    if (str == "VIP") return SeatType::VIP;
    if (str == "Couple") return SeatType::Couple;
    if (str == "Standard") return SeatType::Standard;
    throw std::invalid_argument("Loại ghế không hợp lệ: " + str);
}

// --- Hien thi ---
void Seat::display() const {
    std::cout << seatId << (booked ? "[X]" : "[O]");
}

// --- Nap chong toan tu ---
bool Seat::operator==(const Seat& other) const {
    return this->seatId == other.seatId;
}

bool Seat::operator<(const Seat& other) const {
    return this->seatId < other.seatId;
}

std::ostream& operator<<(std::ostream& os, const Seat& seat) {
    // Dinh dang luu file: A1|Standard|0
    os << seat.seatId << '|'
       << Seat::typeToString(seat.type) << '|'
       << (seat.booked ? 1 : 0);
    return os;
}

std::istream& operator>>(std::istream& is, Seat& seat) {
    std::string line;
    if (!std::getline(is, line)) {
        return is;
    }
    if (line.empty()) {
        is.setstate(std::ios::failbit);
        return is;
    }

    std::stringstream ss(line);
    std::string id, typeStr, bookedStr;

    if (!std::getline(ss, id, '|') ||
        !std::getline(ss, typeStr, '|') ||
        !std::getline(ss, bookedStr)) {
        is.setstate(std::ios::failbit);
        return is;
    }

    try {
        seat.setSeatId(id);
        seat.setType(Seat::stringToType(typeStr));
        int status = std::stoi(bookedStr);
        if (status != 0 && status != 1) {
            throw std::invalid_argument("Trạng thái ghế phải là 0 hoặc 1.");
        }
        seat.booked = (status == 1);
    } catch (...) {
        is.setstate(std::ios::failbit);
    }

    return is;
}

// ::::::::::::::::::::: 3. CAI DAT LOP ROOM ::::::::::::::::::::
// --- Khoi tao & Sinh ma tran ghe (Composition) ---
Room::Room() : roomId(""), roomName(""), roomFormat("2D"), rows(0), cols(0) {}

Room::Room(const std::string& roomId, const std::string& roomName,
           const std::string& roomFormat, int rows, int cols)
    : roomId(roomId), rows(rows), cols(cols) {
    if (roomId.empty()) {
        throw std::invalid_argument("Mã phòng (roomId) không được để trống!");
    }
    if (rows <= 0 || rows > 26 || cols <= 0 || cols > 30) {
        throw std::invalid_argument("Kích thước phòng không hợp lệ (số hàng: 1..26, số cột: 1..30)!");
    }
    setRoomName(roomName);
    setRoomFormat(roomFormat);
    initializeSeats();
}

void Room::initializeSeats() {
    seats.clear();
    seats.resize(rows);

    for (int r = 0; r < rows; ++r) {
        char rowChar = static_cast<char>('A' + r);

        // Phan loai ghe tu dong:
        // Hang cuoi (neu >= 3 hang): Couple | 2 hang dau: Standard | Cac hang giua: VIP
        SeatType rowType = SeatType::Standard;
        if (rows >= 3 && r == rows - 1) {
            rowType = SeatType::Couple;
        } else if (r >= 2) {
            rowType = SeatType::VIP;
        }

        seats[r].reserve(cols);
        for (int c = 0; c < cols; ++c) {
            std::string code = std::string(1, rowChar) + std::to_string(c + 1);
            seats[r].emplace_back(code, rowType, false);
        }
    }
}

// --- Getters ---
const std::string& Room::getRoomId() const { return roomId; }
const std::string& Room::getRoomName() const { return roomName; }
const std::string& Room::getRoomFormat() const { return roomFormat; }
int Room::getRows() const { return rows; }
int Room::getCols() const { return cols; }
int Room::getTotalSeats() const { return rows * cols; }

int Room::getAvailableSeatCount() const {
    int count = 0;
    for (const auto& row : seats) {
        for (const auto& seat : row) {
            if (!seat.isBooked()) ++count;
        }
    }
    return count;
}

const std::vector<std::vector<Seat>>& Room::getSeats() const { return seats; }

// --- Setters ---
void Room::setRoomName(const std::string& roomName) {
    if (roomName.empty()) {
        throw std::invalid_argument("Tên phòng không được để trống!");
    }
    this->roomName = roomName;
}

void Room::setRoomFormat(const std::string& roomFormat) {
    if (roomFormat.empty()) {
        throw std::invalid_argument("Định dạng phòng (2D/3D/IMAX) không được để trống!");
    }
    this->roomFormat = roomFormat;
}

// --- Nghiep vu quan ly ghe ---
Seat* Room::findSeat(const std::string& seatId) {
    // Chuan hoa chu hoa de tim kiem khong phan biet hoa/thuong (vd: "a1" -> "A1")
    std::string target = seatId;
    for (char& ch : target) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    for (auto& row : seats) {
        for (auto& seat : row) {
            if (seat.getSeatId() == target) {
                return &seat;
            }
        }
    }
    return nullptr;
}

const Seat* Room::findSeat(const std::string& seatId) const {
    std::string target = seatId;
    for (char& ch : target) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    for (const auto& row : seats) {
        for (const auto& seat : row) {
            if (seat.getSeatId() == target) {
                return &seat;
            }
        }
    }
    return nullptr;
}

bool Room::isSeatAvailable(const std::string& seatId) const {
    const Seat* s = findSeat(seatId);
    return (s != nullptr && !s->isBooked());
}

bool Room::bookSeat(const std::string& seatId) {
    Seat* s = findSeat(seatId);
    if (!s) return false;
    return s->book();
}

bool Room::cancelSeat(const std::string& seatId) {
    Seat* s = findSeat(seatId);
    if (!s) return false;
    return s->cancelBooking();
}

bool Room::releaseSeat(const std::string& seatId) {
    return cancelSeat(seatId);
}

// --- Hien thi so do ghe ---
void Room::displaySeatMap() const {
    std::cout << "\n================ SƠ ĐỒ GHẾ: " << roomName
              << " (" << roomFormat << ") ================\n";
    std::cout << "                   [ MÀN HÌNH CHIẾU ]\n\n";

    for (int r = 0; r < rows; ++r) {
        std::string rowLabel = (r < rows && !seats[r].empty()) ? seats[r][0].getTypeString() : "";
        std::cout << "  ";
        for (int c = 0; c < cols; ++c) {
            seats[r][c].display();
            std::cout << " ";
        }
        std::cout << " | " << rowLabel << "\n";
    }

    std::cout << "\nChú thích: [O] Ghế trống | [X] Đã đặt"
              << " | Còn trống: " << getAvailableSeatCount() << "/" << getTotalSeats() << " ghế\n";
    std::cout << "==============================================================\n";
}

// --- File I/O ---
std::string Room::serialize() const {
    // Dinh dang VD: R001|Phong 01|2D|5|8
    std::ostringstream oss;
    oss << roomId << "|" << roomName << "|" << roomFormat << "|" << rows << "|" << cols;
    return oss.str();
}

bool Room::saveRoomsToFile(const std::string& filename, const std::vector<Room>& rooms) {
    std::ofstream out(filename);
    if (!out.is_open()) return false;
    for (const auto& r : rooms) {
        out << r.serialize() << "\n";
    }
    return true;
}

std::vector<Room> Room::loadRoomsFromFile(const std::string& filename) {
    std::vector<Room> result;
    std::ifstream in(filename);
    if (!in.is_open()) return result;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string id, name, fmt, rowsStr, colsStr;
        if (std::getline(ss, id, '|') && std::getline(ss, name, '|') &&
            std::getline(ss, fmt, '|') && std::getline(ss, rowsStr, '|') &&
            std::getline(ss, colsStr)) {
            try {
                result.emplace_back(id, name, fmt, std::stoi(rowsStr), std::stoi(colsStr));
            } catch (...) {
            }
        }
    }
    return result;
}

// --- API tim kiem ----
std::vector<Seat> Room::getAvailableSeats() const {
    std::vector<Seat> available;
    for (const auto& row : seats) {
        for (const auto& seat : row) {
            if (!seat.isBooked()) {
                available.push_back(seat);
            }
        }
    }
    return available;
}

Room* Room::findRoomById(std::vector<Room>& rooms, const std::string& roomId) {
    for (auto& r : rooms) {
        if (r.getRoomId() == roomId) {
            return &r;
        }
    }
    return nullptr;
}

const Room* Room::findRoomById(const std::vector<Room>& rooms, const std::string& roomId) {
    for (const auto& r : rooms) {
        if (r.getRoomId() == roomId) {
            return &r;
        }
    }
    return nullptr;
}

Room* findRoomById(std::vector<Room>& rooms, const std::string& roomId) {
    return Room::findRoomById(rooms, roomId);
}

const Room* findRoomById(const std::vector<Room>& rooms, const std::string& roomId) {
    return Room::findRoomById(rooms, roomId);
}

// --- Toan tu ---
bool Room::operator==(const Room& other) const {
    return this->roomId == other.roomId;
}

std::ostream& operator<<(std::ostream& os, const Room& room) {
    os << "[" << room.roomId << "] " << room.roomName
       << " (" << room.roomFormat << ") | Kích thước: "
       << room.rows << "x" << room.cols
       << " | Trống: " << room.getAvailableSeatCount() << "/" << room.getTotalSeats();
    return os;
}

std::istream& operator>>(std::istream& is, Room& room) {
    std::string line;
    if (!std::getline(is, line) || line.empty()) return is;

    std::stringstream ss(line);
    std::string id, name, fmt, rowsStr, colsStr;
    if (std::getline(ss, id, '|') && std::getline(ss, name, '|') &&
        std::getline(ss, fmt, '|') && std::getline(ss, rowsStr, '|') &&
        std::getline(ss, colsStr)) {
        room = Room(id, name, fmt, std::stoi(rowsStr), std::stoi(colsStr));
    }
    return is;
}