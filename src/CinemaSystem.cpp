#include "CinemaSystem.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

namespace fs = std::filesystem;

namespace {
#if CINEMA_MODULES_READY
std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;
    while (std::getline(ss, item, delimiter)) {
        parts.push_back(item);
    }
    if (!line.empty() && line.back() == delimiter) {
        parts.emplace_back("");
    }
    return parts;
}

std::string toLowerStr(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

std::string currentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm* tmPtr = std::localtime(&now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", tmPtr);
    return std::string(buf);
}
#endif
} // namespace

CinemaSystem::CinemaSystem(const std::string& dataDir) : dataDir(dataDir) {}

std::string CinemaSystem::generateNextId(const std::string& prefix, size_t count) const {
    std::ostringstream oss;
    oss << prefix << std::setw(3) << std::setfill('0') << (count + 1);
    return oss.str();
}

int CinemaSystem::readInt(const std::string& prompt, int minVal, int maxVal) const {
    int val = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal && val <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "Giá trị không hợp lệ (" << minVal << ".." << maxVal << "). Vui lòng nhập lại!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double CinemaSystem::readDouble(const std::string& prompt, double minVal) const {
    double val = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "Giá trị phải >= " << minVal << ". Vui lòng nhập lại!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string CinemaSystem::readLine(const std::string& prompt) const {
    std::string s;
    std::cout << prompt;
    std::getline(std::cin, s);
    return s;
}

#if CINEMA_MODULES_READY

void CinemaSystem::seedDefaultData() {
    movies.push_back(std::make_shared<Movie>("M001", "Đào, Phở và Piano", "Lịch sử", 100, 13, 85000, 9.1));
    movies.push_back(std::make_shared<Movie>("M002", "Dune: Part Two", "Sci-Fi", 166, 13, 105000, 9.4));
    movies.push_back(std::make_shared<Movie>("M003", "Mai", "Tâm lý", 131, 18, 90000, 8.7));

    rooms.push_back(std::make_shared<Room>("R001", "Phòng 01", "2D", 5, 8));
    rooms.push_back(std::make_shared<Room>("R002", "Phòng IMAX", "IMAX", 5, 8));

    showtimes.push_back(std::make_shared<Showtime>("S001", movies[0], rooms[0], "2026-12-01", "18:30"));
    showtimes.push_back(std::make_shared<Showtime>("S002", movies[1], rooms[1], "2026-12-01", "20:00"));
    showtimes.push_back(std::make_shared<Showtime>("S003", movies[2], rooms[0], "2026-12-02", "19:15"));

    users["C001"] = std::make_shared<Customer>("C001", "Nguyễn Văn An", "0901234567", "an@gmail.com", 250);
    users["C002"] = std::make_shared<Customer>("C002", "Trần Thị Bình", "0912345678", "binh@gmail.com", 550);
    users["ST01"] = std::make_shared<Staff>("ST01", "Lê Minh Quân", "0988777666", "quan@cinema.vn", "Quản lý", 12000000, "Tối");
}

bool CinemaSystem::loadAllData() {
    movies.clear();
    rooms.clear();
    showtimes.clear();
    users.clear();
    bookings.clear();

    if (!fs::exists(dataDir)) {
        fs::create_directories(dataDir);
        seedDefaultData();
        saveAllData();
        return true;
    }

    if (std::ifstream fm(dataDir + "/movies.txt"); fm.is_open()) {
        std::string line;
        while (std::getline(fm, line)) {
            if (line.empty()) continue;
            auto p = split(line, '|');
            if (p.size() >= 7) {
                try {
                    movies.push_back(std::make_shared<Movie>(
                        p[0], p[1], p[2], std::stoi(p[3]), std::stoi(p[4]),
                        std::stod(p[5]), std::stod(p[6])));
                } catch (...) {}
            }
        }
    }

    if (std::ifstream fr(dataDir + "/rooms.txt"); fr.is_open()) {
        std::string line;
        while (std::getline(fr, line)) {
            if (line.empty()) continue;
            auto p = split(line, '|');
            if (p.size() >= 5) {
                try {
                    rooms.push_back(std::make_shared<Room>(
                        p[0], p[1], p[2], std::stoi(p[3]), std::stoi(p[4])));
                } catch (...) {}
            }
        }
    }

    if (std::ifstream fst(dataDir + "/showtimes.txt"); fst.is_open()) {
        std::string line;
        while (std::getline(fst, line)) {
            if (line.empty()) continue;
            auto p = split(line, '|');
            if (p.size() >= 5) {
                auto m = findMovieById(p[1]);
                auto r = findRoomById(p[2]);
                if (m && r) {
                    auto st = std::make_shared<Showtime>(p[0], m, r, p[3], p[4]);
                    if (p.size() >= 6 && !p[5].empty() && p[5] != "NONE") {
                        for (const auto& seatCode : split(p[5], ',')) {
                            if (!seatCode.empty() && seatCode != "NONE") st->bookSeat(seatCode);
                        }
                    }
                    showtimes.push_back(st);
                }
            }
        }
    }

    if (std::ifstream fu(dataDir + "/users.txt"); fu.is_open()) {
        std::string line;
        while (std::getline(fu, line)) {
            if (line.empty()) continue;
            auto p = split(line, '|');
            try {
                if (p.size() >= 6 && p[0] == "CUSTOMER") {
                    users[p[1]] = std::make_shared<Customer>(
                        p[1], p[2], p[3], p[4], std::stoi(p[5]));
                } else if (p.size() >= 8 && p[0] == "STAFF") {
                    users[p[1]] = std::make_shared<Staff>(
                        p[1], p[2], p[3], p[4], p[5], std::stod(p[6]), p[7]);
                }
            } catch (...) {}
        }
    }

    if (std::ifstream fb(dataDir + "/bookings.txt"); fb.is_open()) {
        std::string line;
        while (std::getline(fb, line)) {
            if (line.empty()) continue;
            auto p = split(line, '|');
            if (p.size() >= 8) {
                auto cust = findCustomerById(p[1]);
                auto st = findShowtimeById(p[2]);
                auto b = std::make_shared<Booking>(p[0], p[1], cust, p[3]);

                for (const auto& tStr : split(p[7], ';')) {
                    if (tStr.empty()) continue;
                    auto tp = split(tStr, ':');
                    if (tp.size() >= 4 && st) {
                        double bp = std::stod(tp[3]);
                        if (tp[0] == "VIP" && tp.size() >= 5) {
                            *b += std::make_shared<VIPTicket>(tp[1], st, tp[2], bp, tp[4] == "1");
                        } else if (tp[0] == "COUPLE" && tp.size() >= 5) {
                            *b += std::make_shared<CoupleTicket>(tp[1], st, tp[2], tp[4], bp);
                        } else {
                            *b += std::make_shared<StandardTicket>(tp[1], st, tp[2], bp);
                        }
                    }
                }

                std::shared_ptr<PaymentMethod> pm;
                auto pp = split(p[6], ':');
                if (pp.size() >= 3 && pp[0] == "CASH") {
                    pm = std::make_shared<CashPayment>(pp[1], std::stod(pp[2]));
                } else if (pp.size() >= 5 && pp[0] == "EWALLET") {
                    pm = std::make_shared<EWalletPayment>(pp[1], pp[2], pp[3], std::stod(pp[4]));
                }
                b->restoreFromFile(std::stod(p[4]), p[5], pm);
                bookings.push_back(b);
            }
        }
    }

    if (movies.empty() && rooms.empty()) {
        seedDefaultData();
        saveAllData();
    }
    return true;
}

bool CinemaSystem::saveAllData() const {
    if (!fs::exists(dataDir)) {
        fs::create_directories(dataDir);
    }
    {
        std::ofstream fm(dataDir + "/movies.txt");
        for (const auto& m : movies) fm << m->serialize() << "\n";
    }
    {
        std::ofstream fr(dataDir + "/rooms.txt");
        for (const auto& r : rooms) fr << r->serialize() << "\n";
    }
    {
        std::ofstream fst(dataDir + "/showtimes.txt");
        for (const auto& st : showtimes) fst << st->serialize() << "\n";
    }
    {
        std::ofstream fu(dataDir + "/users.txt");
        for (const auto& kv : users) fu << kv.second->serialize() << "\n";
    }
    {
        std::ofstream fb(dataDir + "/bookings.txt");
        for (const auto& b : bookings) fb << b->serialize() << "\n";
    }
    return true;
}

std::shared_ptr<Movie> CinemaSystem::findMovieById(const std::string& id) const {
    auto it = std::find_if(movies.begin(), movies.end(),
                           [&](const auto& m) { return m->getMovieId() == id; });
    return it != movies.end() ? *it : nullptr;
}

std::shared_ptr<Room> CinemaSystem::findRoomById(const std::string& id) const {
    auto it = std::find_if(rooms.begin(), rooms.end(),
                           [&](const auto& r) { return r->getRoomId() == id; });
    return it != rooms.end() ? *it : nullptr;
}

std::shared_ptr<Showtime> CinemaSystem::findShowtimeById(const std::string& id) const {
    auto it = std::find_if(showtimes.begin(), showtimes.end(),
                           [&](const auto& s) { return s->getShowtimeId() == id; });
    return it != showtimes.end() ? *it : nullptr;
}

std::shared_ptr<Customer> CinemaSystem::findCustomerById(const std::string& id) const {
    auto it = users.find(id);
    if (it != users.end()) {
        return std::dynamic_pointer_cast<Customer>(it->second);
    }
    return nullptr;
}

std::shared_ptr<Booking> CinemaSystem::findBookingById(const std::string& id) const {
    auto it = std::find_if(bookings.begin(), bookings.end(),
                           [&](const auto& b) { return b->getBookingId() == id; });
    return it != bookings.end() ? *it : nullptr;
}

void CinemaSystem::listMovies(int sortMode) const {
    auto view = movies;
    if (sortMode == 1) {
        std::sort(view.begin(), view.end(),
                  [](const auto& a, const auto& b) { return *b < *a; });
    } else if (sortMode == 2) {
        std::sort(view.begin(), view.end(),
                  [](const auto& a, const auto& b) { return a->getBasePrice() < b->getBasePrice(); });
    }
    std::cout << "\n--- DANH SÁCH PHIM ĐANG CHIẾU ---\n";
    for (const auto& m : view) {
        std::cout << *m << "\n";
    }
}

void CinemaSystem::searchMoviesByKeyword() const {
    std::string kw = toLowerStr(readLine("Nhập từ khóa tên phim hoặc thể loại: "));
    std::cout << "\n--- KẾT QUẢ TÌM KIẾM ---\n";
    bool found = false;
    for (const auto& m : movies) {
        if (toLowerStr(m->getTitle()).find(kw) != std::string::npos ||
            toLowerStr(m->getGenre()).find(kw) != std::string::npos) {
            std::cout << *m << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Không tìm thấy phim phù hợp.\n";
}

void CinemaSystem::listShowtimes(const std::string& movieIdFilter) const {
    auto view = showtimes;
    std::sort(view.begin(), view.end(),
              [](const auto& a, const auto& b) { return *a < *b; });
    std::cout << "\n--- LỊCH CHIẾU PHIM ---\n";
    for (const auto& st : view) {
        if (movieIdFilter.empty() ||
            (st->getMovie() && st->getMovie()->getMovieId() == movieIdFilter)) {
            std::cout << *st << "\n";
        }
    }
}

void CinemaSystem::listUsers() const {
    std::cout << "\n--- DANH SÁCH NGƯỜI DÙNG (STL MAP) ---\n";
    for (const auto& kv : users) {
        kv.second->displayInfo();
    }
}

void CinemaSystem::handleBookTickets() {
    listUsers();
    std::string custId = readLine("\nNhập mã khách hàng (vd: C001): ");
    auto customer = findCustomerById(custId);
    if (!customer) {
        std::cout << "Không tìm thấy khách hàng! Hãy đăng ký khách hàng trước.\n";
        return;
    }

    listShowtimes();
    std::string stId = readLine("\nNhập mã suất chiếu (vd: S001): ");
    auto showtime = findShowtimeById(stId);
    if (!showtime) {
        std::cout << "Suất chiếu không tồn tại!\n";
        return;
    }

    showtime->displaySeatMap();
    int numTickets = readInt("Bạn muốn đặt bao nhiêu vé? (1-5): ", 1, 5);

    std::string bId = generateNextId("B", bookings.size());
    auto booking = std::make_shared<Booking>(bId, customer->getId(), customer, currentTimestamp());
    double basePrice = showtime->getMovie()->getBasePrice();
    std::vector<std::string> reservedSeats;

    for (int i = 1; i <= numTickets; ++i) {
        std::cout << "\n--- Chọn vé thứ " << i << " ---\n";
        int typeChoice = readInt("Loại vé (1: Thường | 2: VIP | 3: Ghế Đôi): ", 1, 3);
        std::string s1 = readLine("Nhập mã ghế (vd: A1, C2, E1): ");
        for (char& ch : s1) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

        if (!showtime->isSeatAvailable(s1)) {
            std::cout << "Ghế " << s1 << " không tồn tại hoặc đã có người đặt!\n";
            --i;
            continue;
        }

        std::string tId = bId + "_T" + std::to_string(i);
        if (typeChoice == 1) {
            showtime->bookSeat(s1);
            reservedSeats.push_back(s1);
            *booking += std::make_shared<StandardTicket>(tId, showtime, s1, basePrice);
        } else if (typeChoice == 2) {
            int combo = readInt("Kèm combo bỏng nước (+65,000 VND)? (1: Có | 0: Không): ", 0, 1);
            showtime->bookSeat(s1);
            reservedSeats.push_back(s1);
            *booking += std::make_shared<VIPTicket>(tId, showtime, s1, basePrice, combo == 1);
        } else {
            std::string s2 = readLine("Nhập mã ghế thứ 2 cho vé đôi (vd: E2): ");
            for (char& ch : s2) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            if (s2 == s1 || !showtime->isSeatAvailable(s2)) {
                std::cout << "Ghế thứ 2 không hợp lệ hoặc đã được đặt!\n";
                --i;
                continue;
            }
            showtime->bookSeat(s1);
            showtime->bookSeat(s2);
            reservedSeats.push_back(s1);
            reservedSeats.push_back(s2);
            *booking += std::make_shared<CoupleTicket>(tId, showtime, s1, s2, basePrice);
        }
    }

    double due = booking->calculateFinalTotal();
    std::cout << "\nTạm tính: " << static_cast<long long>(booking->calculateSubtotal()) << " VND\n";
    std::cout << "Sau giảm giá hạng " << customer->getMembershipTier() << " ("
              << static_cast<int>(customer->getDiscountRate() * 100) << "%): "
              << static_cast<long long>(due) << " VND\n";

    int pmChoice = readInt("Chọn phương thức thanh toán (1: Tiền mặt | 2: Ví điện tử - giảm 5%): ", 1, 2);
    std::string pmId = "PM" + std::to_string(bookings.size() + 1);
    std::shared_ptr<PaymentMethod> pm;

    if (pmChoice == 1) {
        double cash = readDouble("Nhập số tiền khách đưa (VND): ", due);
        pm = std::make_shared<CashPayment>(pmId, cash);
    } else {
        std::string provider = readLine("Tên ví (MoMo / VNPay / ZaloPay): ");
        pm = std::make_shared<EWalletPayment>(pmId, provider, "EWALLET5", 5.0);
    }

    if (booking->confirmBooking(pm)) {
        bookings.push_back(booking);
        saveAllData();
        booking->displayBooking();
        if (auto cashPm = std::dynamic_pointer_cast<CashPayment>(pm)) {
            std::cout << "Tiền thối lại: " << static_cast<long long>(cashPm->getChangeAmount()) << " VND\n";
        }
        std::cout << "Đặt vé thành công! Điểm tích lũy hiện tại: " << customer->getLoyaltyPoints()
                  << " (" << customer->getMembershipTier() << ")\n";
    } else {
        for (const auto& sc : reservedSeats) showtime->releaseSeat(sc);
        std::cout << "Thanh toán thất bại. Đã hoàn lại ghế.\n";
    }
}

void CinemaSystem::handleCancelBooking() {
    std::string bId = readLine("Nhập mã hóa đơn cần hủy (vd: B001): ");
    auto b = findBookingById(bId);
    if (!b) {
        std::cout << "Không tìm thấy hóa đơn!\n";
        return;
    }
    if (b->getStatus() == "Cancelled" || b->getStatus() == "CANCELLED") {
        std::cout << "Hóa đơn này đã bị hủy trước đó.\n";
        return;
    }
    b->cancelBooking();
    saveAllData();
    std::cout << "Đã hủy hóa đơn [" << bId << "] và giải phóng ghế thành công!\n";
}

void CinemaSystem::handleAddMovie() {
    std::string id = generateNextId("M", movies.size());
    std::string title = readLine("Tên phim: ");
    std::string genre = readLine("Thể loại: ");
    int dur = readInt("Thời lượng (phút): ", 30, 360);
    int age = readInt("Giới hạn tuổi (0, 13, 16, 18): ", 0, 21);
    double price = readDouble("Giá vé gốc (VND): ", 0.0);
    double rate = readDouble("Điểm đánh giá (0-10): ", 0.0);
    if (rate > 10.0) rate = 10.0;

    try {
        movies.push_back(std::make_shared<Movie>(id, title, genre, dur, age, price, rate));
        saveAllData();
        std::cout << "Thêm phim [" << id << "] thành công!\n";
    } catch (const std::exception& e) {
        std::cout << "Lỗi: " << e.what() << "\n";
    }
}

void CinemaSystem::handleAddShowtime() {
    listMovies();
    std::string mId = readLine("Nhập mã phim: ");
    auto m = findMovieById(mId);
    if (!m) {
        std::cout << "Mã phim không tồn tại!\n";
        return;
    }

    std::cout << "\nDanh sách phòng chiếu:\n";
    for (const auto& r : rooms) {
        std::cout << "  [" << r->getRoomId() << "] " << r->getRoomName() << " (" << r->getRoomFormat() << ")\n";
    }
    std::string rId = readLine("Nhập mã phòng: ");
    auto r = findRoomById(rId);
    if (!r) {
        std::cout << "Mã phòng không tồn tại!\n";
        return;
    }

    std::string date = readLine("Ngày chiếu (YYYY-MM-DD): ");
    std::string time = readLine("Giờ bắt đầu (HH:MM): ");

    std::string stId = generateNextId("S", showtimes.size());
    try {
        auto candidate = std::make_shared<Showtime>(stId, m, r, date, time);
        if (Showtime::hasScheduleConflict(showtimes, *candidate)) {
            std::cout << "Xung đột lịch chiếu! Phòng đã có suất trùng khung giờ này.\n";
            return;
        }
        showtimes.push_back(candidate);
        saveAllData();
        std::cout << "Tạo suất chiếu [" << stId << "] thành công!\n";
    } catch (const std::exception& e) {
        std::cout << "Lỗi tạo suất chiếu: " << e.what() << "\n";
    }
}

void CinemaSystem::handleRegisterCustomer() {
    size_t custCount = 0;
    for (const auto& kv : users) {
        if (kv.second->getRole() == "Customer") ++custCount;
    }
    std::string id = generateNextId("C", custCount);
    std::string name = readLine("Họ và tên: ");
    std::string phone = readLine("Số điện thoại (9-11 số): ");
    std::string email = readLine("Email: ");

    try {
        users[id] = std::make_shared<Customer>(id, name, phone, email, 0);
        saveAllData();
        std::cout << "Đăng ký thành công! Mã khách hàng của bạn là: " << id << "\n";
    } catch (const std::exception& e) {
        std::cout << "Dữ liệu không hợp lệ: " << e.what() << "\n";
    }
}

void CinemaSystem::handleRevenueReport() const {
    double totalRevenue = 0.0;
    int confirmedCount = 0;
    std::map<std::string, double> revenueByMovie;
    std::map<std::string, int> countByTicketType;

    for (const auto& b : bookings) {
        if (b->getStatus() == "Confirmed" || b->getStatus() == "CONFIRMED") {
            ++confirmedCount;
            totalRevenue += b->getTotalAmount();
            for (const auto& t : b->getTickets()) {
                countByTicketType[t->getTicketType()]++;
                if (t->getShowtime() && t->getShowtime()->getMovie()) {
                    revenueByMovie[t->getShowtime()->getMovie()->getTitle()] += t->calculatePrice();
                }
            }
        }
    }

    std::cout << "\n================ BÁO CÁO THỐNG KÊ DOANH THU ================\n";
    std::cout << "Tổng số hóa đơn thành công : " << confirmedCount << "\n";
    std::cout << "Tổng doanh thu thực thu    : " << static_cast<long long>(totalRevenue) << " VND\n";
    std::cout << "\n--- Số vé theo loại ---\n";
    for (const auto& kv : countByTicketType) {
        std::cout << "  + " << std::setw(10) << std::left << kv.first << ": " << kv.second << " vé\n";
    }
    std::cout << "\n--- Doanh thu theo phim (trước giảm giá) ---\n";
    for (const auto& kv : revenueByMovie) {
        std::cout << "  + " << std::setw(28) << std::left << kv.first << ": "
                  << static_cast<long long>(kv.second) << " VND\n";
    }
    std::cout << "=============================================================\n";
}

#else

void CinemaSystem::seedDefaultData() {}
bool CinemaSystem::loadAllData() {
    std::cout << "[Thông báo TV1] Khung hệ thống CinemaSystem đã sẵn sàng.\n"
              << "Đang chờ TV2-TV6 hoàn thiện và push các module lớp con vào repo.\n";
    return true;
}
bool CinemaSystem::saveAllData() const { return true; }

std::shared_ptr<Movie> CinemaSystem::findMovieById(const std::string&) const { return nullptr; }
std::shared_ptr<Room> CinemaSystem::findRoomById(const std::string&) const { return nullptr; }
std::shared_ptr<Showtime> CinemaSystem::findShowtimeById(const std::string&) const { return nullptr; }
std::shared_ptr<Customer> CinemaSystem::findCustomerById(const std::string&) const { return nullptr; }
std::shared_ptr<Booking> CinemaSystem::findBookingById(const std::string&) const { return nullptr; }

void CinemaSystem::listMovies(int) const {
    std::cout << "[Chờ module TV2] Chưa có Movie.h / Room.h.\n";
}
void CinemaSystem::searchMoviesByKeyword() const {
    std::cout << "[Chờ module TV2] Chưa có Movie.h.\n";
}
void CinemaSystem::listShowtimes(const std::string&) const {
    std::cout << "[Chờ module TV3] Chưa có Showtime.h.\n";
}
void CinemaSystem::listUsers() const {
    std::cout << "[Chờ module TV5] Chưa có Person.h / Customer.h / Staff.h.\n";
}
void CinemaSystem::handleBookTickets() {
    std::cout << "[Chờ module TV2-TV6] Cần đủ Movie, Showtime, Ticket, PaymentMethod, Booking.\n";
}
void CinemaSystem::handleCancelBooking() {
    std::cout << "[Chờ module TV6] Chưa có Booking.h.\n";
}
void CinemaSystem::handleAddMovie() {
    std::cout << "[Chờ module TV2] Chưa có Movie.h.\n";
}
void CinemaSystem::handleAddShowtime() {
    std::cout << "[Chờ module TV3] Chưa có Showtime.h.\n";
}
void CinemaSystem::handleRegisterCustomer() {
    std::cout << "[Chờ module TV5] Chưa có Customer.h.\n";
}
void CinemaSystem::handleRevenueReport() const {
    std::cout << "[Chờ module TV6] Chưa có Booking.h.\n";
}

#endif

void CinemaSystem::runCustomerMenu() {
    while (true) {
        std::cout << "\n--- MENU KHÁCH HÀNG ---\n"
                  << "1. Xem danh sách phim (Sắp xếp theo Rating giảm dần)\n"
                  << "2. Tìm kiếm phim theo tên / thể loại\n"
                  << "3. Xem lịch chiếu & sơ đồ ghế\n"
                  << "4. Đăng ký tài khoản khách hàng mới\n"
                  << "5. Đặt vé xem phim\n"
                  << "6. Hủy hóa đơn đặt vé\n"
                  << "0. Quay lại Menu chính\n";
        int choice = readInt("Chọn chức năng: ", 0, 6);
        switch (choice) {
            case 1: listMovies(1); break;
            case 2: searchMoviesByKeyword(); break;
            case 3: {
                listShowtimes();
#if CINEMA_MODULES_READY
                std::string stId = readLine("Nhập mã suất chiếu để xem ghế (Enter để bỏ qua): ");
                if (!stId.empty()) {
                    if (auto st = findShowtimeById(stId)) st->displaySeatMap();
                    else std::cout << "Không tìm thấy suất chiếu!\n";
                }
#endif
                break;
            }
            case 4: handleRegisterCustomer(); break;
            case 5: handleBookTickets(); break;
            case 6: handleCancelBooking(); break;
            case 0: return;
        }
    }
}

void CinemaSystem::runStaffMenu() {
    while (true) {
        std::cout << "\n--- MENU QUẢN TRỊ / NHÂN VIÊN ---\n"
                  << "1. Xem danh sách phim (Sắp xếp giá tăng dần)\n"
                  << "2. Thêm phim mới\n"
                  << "3. Tạo suất chiếu mới\n"
                  << "4. Xem danh sách khách hàng & nhân viên\n"
                  << "5. Xem toàn bộ hóa đơn đặt vé\n"
                  << "6. Báo cáo thống kê doanh thu\n"
                  << "7. Lưu dữ liệu ra file\n"
                  << "0. Quay lại Menu chính\n";
        int choice = readInt("Chọn chức năng: ", 0, 7);
        switch (choice) {
            case 1: listMovies(2); break;
            case 2: handleAddMovie(); break;
            case 3: handleAddShowtime(); break;
            case 4: listUsers(); break;
            case 5:
#if CINEMA_MODULES_READY
                if (bookings.empty()) {
                    std::cout << "Chưa có hóa đơn nào.\n";
                } else {
                    for (const auto& b : bookings) b->displayBooking();
                }
#else
                std::cout << "[Chờ module TV6] Chưa có Booking.h.\n";
#endif
                break;
            case 6: handleRevenueReport(); break;
            case 7:
                saveAllData();
                std::cout << "Đã lưu toàn bộ dữ liệu vào thư mục '" << dataDir << "'!\n";
                break;
            case 0: return;
        }
    }
}

void CinemaSystem::runMainMenu() {
    while (true) {
        std::cout << "\n=========================================================\n"
                  << "   HỆ THỐNG QUẢN LÝ ĐẶT VÉ XEM PHIM (C++ OOP - NHÓM 6)\n"
                  << "=========================================================\n"
                  << "1. Giao diện Khách hàng (Xem phim, Đặt vé, Hủy vé)\n"
                  << "2. Giao diện Nhân viên / Quản lý (Phim, Lịch, Thống kê)\n"
                  << "0. Lưu dữ liệu & Thoát\n";
        int choice = readInt("Lựa chọn của bạn: ", 0, 2);
        switch (choice) {
            case 1: runCustomerMenu(); break;
            case 2: runStaffMenu(); break;
            case 0:
                saveAllData();
                std::cout << "Đã lưu dữ liệu. Cảm ơn bạn đã sử dụng hệ thống!\n";
                return;
        }
    }
}
