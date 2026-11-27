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
        std::cout << "Gia tri khong hop le (" << minVal << ".." << maxVal << "). Nhap lai!\n";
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
        std::cout << "Gia tri phai >= " << minVal << ". Nhap lai!\n";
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
    movies.push_back(std::make_shared<Movie>("M001", "Dao Pho va Piano", "Lich su", 100, 13, 85000, 9.1));
    movies.push_back(std::make_shared<Movie>("M002", "Dune: Part Two", "Sci-Fi", 166, 13, 105000, 9.4));
    movies.push_back(std::make_shared<Movie>("M003", "Mai", "Tam ly", 131, 18, 90000, 8.7));

    rooms.push_back(std::make_shared<Room>("R001", "Phong 01", "2D", 5, 8));
    rooms.push_back(std::make_shared<Room>("R002", "Phong IMAX", "IMAX", 5, 8));

    showtimes.push_back(std::make_shared<Showtime>("S001", movies[0], rooms[0], "2026-12-01", "18:30"));
    showtimes.push_back(std::make_shared<Showtime>("S002", movies[1], rooms[1], "2026-12-01", "20:00"));
    showtimes.push_back(std::make_shared<Showtime>("S003", movies[2], rooms[0], "2026-12-02", "19:15"));

    users["C001"] = std::make_shared<Customer>("C001", "Nguyen Van An", "0901234567", "an@gmail.com", 250);
    users["C002"] = std::make_shared<Customer>("C002", "Tran Thi Binh", "0912345678", "binh@gmail.com", 550);
    users["ST01"] = std::make_shared<Staff>("ST01", "Le Minh Quan", "0988777666", "quan@cinema.vn", "Quan ly", 12000000, "Toi");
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
                    if (p.size() >= 6 && !p[5].empty()) {
                        for (const auto& seatCode : split(p[5], ',')) {
                            if (!seatCode.empty()) st->bookSeat(seatCode);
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
                auto b = std::make_shared<Booking>(p[0], cust, p[3]);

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
    std::cout << "\n--- DANH SACH PHIM DANG CHIEU ---\n";
    for (const auto& m : view) {
        std::cout << *m << "\n";
    }
}

void CinemaSystem::searchMoviesByKeyword() const {
    std::string kw = toLowerStr(readLine("Nhap tu khoa ten phim hoac the loai: "));
    std::cout << "\n--- KET QUA TIM KIEM ---\n";
    bool found = false;
    for (const auto& m : movies) {
        if (toLowerStr(m->getTitle()).find(kw) != std::string::npos ||
            toLowerStr(m->getGenre()).find(kw) != std::string::npos) {
            std::cout << *m << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Khong tim thay phim phu hop.\n";
}

void CinemaSystem::listShowtimes(const std::string& movieIdFilter) const {
    auto view = showtimes;
    std::sort(view.begin(), view.end(),
              [](const auto& a, const auto& b) { return *a < *b; });
    std::cout << "\n--- LICH CHIEU PHIM ---\n";
    for (const auto& st : view) {
        if (movieIdFilter.empty() ||
            (st->getMovie() && st->getMovie()->getMovieId() == movieIdFilter)) {
            std::cout << *st << "\n";
        }
    }
}

void CinemaSystem::listUsers() const {
    std::cout << "\n--- DANH SACH NGUOI DUNG (STL MAP) ---\n";
    for (const auto& kv : users) {
        std::cout << *kv.second;
    }
}

void CinemaSystem::handleBookTickets() {
    listUsers();
    std::string custId = readLine("\nNhap ma khach hang (vd: C001): ");
    auto customer = findCustomerById(custId);
    if (!customer) {
        std::cout << "Khong tim thay khach hang! Hay dang ky khach hang truoc.\n";
        return;
    }

    listShowtimes();
    std::string stId = readLine("\nNhap ma suat chieu (vd: S001): ");
    auto showtime = findShowtimeById(stId);
    if (!showtime) {
        std::cout << "Suat chieu khong ton tai!\n";
        return;
    }

    showtime->displaySeatMap();
    int numTickets = readInt("Ban muon dat bao nhieu ve? (1-5): ", 1, 5);

    std::string bId = generateNextId("B", bookings.size());
    auto booking = std::make_shared<Booking>(bId, customer, currentTimestamp());
    double basePrice = showtime->getMovie()->getBasePrice();
    std::vector<std::string> reservedSeats;

    for (int i = 1; i <= numTickets; ++i) {
        std::cout << "\n--- Chon ve thu " << i << " ---\n";
        int typeChoice = readInt("Loai ve (1: Thuong | 2: VIP | 3: Ghe Doi): ", 1, 3);
        std::string s1 = readLine("Nhap ma ghe (vd: A1, C2, E1): ");
        for (char& ch : s1) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));

        if (!showtime->isSeatAvailable(s1)) {
            std::cout << "Ghe " << s1 << " khong ton tai hoac da co nguoi dat!\n";
            --i;
            continue;
        }

        std::string tId = bId + "_T" + std::to_string(i);
        if (typeChoice == 1) {
            showtime->bookSeat(s1);
            reservedSeats.push_back(s1);
            *booking += std::make_shared<StandardTicket>(tId, showtime, s1, basePrice);
        } else if (typeChoice == 2) {
            int combo = readInt("Kem combo bong nuoc (+65,000 VND)? (1: Co | 0: Khong): ", 0, 1);
            showtime->bookSeat(s1);
            reservedSeats.push_back(s1);
            *booking += std::make_shared<VIPTicket>(tId, showtime, s1, basePrice, combo == 1);
        } else {
            std::string s2 = readLine("Nhap ma ghe thu 2 cho ve doi (vd: E2): ");
            for (char& ch : s2) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            if (s2 == s1 || !showtime->isSeatAvailable(s2)) {
                std::cout << "Ghe thu 2 khong hop le hoac da duoc dat!\n";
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

    double due = booking->calculateFinalAmount();
    std::cout << "\nTam tinh: " << static_cast<long long>(booking->calculateSubtotal()) << " VND\n";
    std::cout << "Sau giam gia hang " << customer->getMembershipTier() << " ("
              << static_cast<int>(customer->getDiscountRate() * 100) << "%): "
              << static_cast<long long>(due) << " VND\n";

    int pmChoice = readInt("Chon phuong thuc thanh toan (1: Tien mat | 2: Vi dien tu - giam 5%): ", 1, 2);
    std::string pmId = "PM" + std::to_string(bookings.size() + 1);
    std::shared_ptr<PaymentMethod> pm;

    if (pmChoice == 1) {
        double cash = readDouble("Nhap so tien khach dua (VND): ", due);
        pm = std::make_shared<CashPayment>(pmId, cash);
    } else {
        std::string provider = readLine("Ten vi (MoMo / VNPay / ZaloPay): ");
        pm = std::make_shared<EWalletPayment>(pmId, provider, customer->getPhone(), 5.0);
    }

    if (booking->confirmBooking(pm)) {
        bookings.push_back(booking);
        saveAllData();
        booking->printInvoice();
        if (auto cashPm = std::dynamic_pointer_cast<CashPayment>(pm)) {
            std::cout << "Tien thoi lai: " << static_cast<long long>(cashPm->getChangeAmount()) << " VND\n";
        }
        std::cout << "Dat ve thanh cong! Diem tich luy hien tai: " << customer->getLoyaltyPoints()
                  << " (" << customer->getMembershipTier() << ")\n";
    } else {
        for (const auto& sc : reservedSeats) showtime->releaseSeat(sc);
        std::cout << "Thanh toan that bai. Da hoan lai ghe.\n";
    }
}

void CinemaSystem::handleCancelBooking() {
    std::string bId = readLine("Nhap ma hoa don can huy (vd: B001): ");
    auto b = findBookingById(bId);
    if (!b) {
        std::cout << "Khong tim thay hoa don!\n";
        return;
    }
    if (b->getStatus() == "CANCELLED") {
        std::cout << "Hoa don nay da bi huy truoc do.\n";
        return;
    }
    b->cancelBooking();
    saveAllData();
    std::cout << "Da huy hoa don [" << bId << "] va giai phong ghe thanh cong!\n";
}

void CinemaSystem::handleAddMovie() {
    std::string id = generateNextId("M", movies.size());
    std::string title = readLine("Ten phim: ");
    std::string genre = readLine("The loai: ");
    int dur = readInt("Thoi luong (phut): ", 30, 360);
    int age = readInt("Gioi han tuoi (0, 13, 16, 18): ", 0, 21);
    double price = readDouble("Gia ve goc (VND): ", 0.0);
    double rate = readDouble("Diem danh gia (0-10): ", 0.0);
    if (rate > 10.0) rate = 10.0;

    try {
        movies.push_back(std::make_shared<Movie>(id, title, genre, dur, age, price, rate));
        saveAllData();
        std::cout << "Them phim [" << id << "] thanh cong!\n";
    } catch (const std::exception& e) {
        std::cout << "Loi: " << e.what() << "\n";
    }
}

void CinemaSystem::handleAddShowtime() {
    listMovies();
    std::string mId = readLine("Nhap ma phim: ");
    auto m = findMovieById(mId);
    if (!m) {
        std::cout << "Ma phim khong ton tai!\n";
        return;
    }

    std::cout << "\nDanh sach phong chieu:\n";
    for (const auto& r : rooms) {
        std::cout << "  [" << r->getRoomId() << "] " << r->getRoomName() << " (" << r->getRoomFormat() << ")\n";
    }
    std::string rId = readLine("Nhap ma phong: ");
    auto r = findRoomById(rId);
    if (!r) {
        std::cout << "Ma phong khong ton tai!\n";
        return;
    }

    std::string date = readLine("Ngay chieu (YYYY-MM-DD): ");
    std::string time = readLine("Gio bat dau (HH:MM): ");

    for (const auto& st : showtimes) {
        if (st->getRoom()->getRoomId() == rId && st->getDate() == date && st->getStartTime() == time) {
            std::cout << "Xung dot lich chieu! Phong da co suat vao thoi diem nay.\n";
            return;
        }
    }

    std::string stId = generateNextId("S", showtimes.size());
    showtimes.push_back(std::make_shared<Showtime>(stId, m, r, date, time));
    saveAllData();
    std::cout << "Tao suat chieu [" << stId << "] thanh cong!\n";
}

void CinemaSystem::handleRegisterCustomer() {
    size_t custCount = 0;
    for (const auto& kv : users) {
        if (kv.second->getRole() == "Customer") ++custCount;
    }
    std::string id = generateNextId("C", custCount);
    std::string name = readLine("Ho va ten: ");
    std::string phone = readLine("So dien thoai (9-11 so): ");
    std::string email = readLine("Email: ");

    try {
        users[id] = std::make_shared<Customer>(id, name, phone, email, 0);
        saveAllData();
        std::cout << "Dang ky thanh cong! Ma khach hang cua ban la: " << id << "\n";
    } catch (const std::exception& e) {
        std::cout << "Du lieu khong hop le: " << e.what() << "\n";
    }
}

void CinemaSystem::handleRevenueReport() const {
    double totalRevenue = 0.0;
    int confirmedCount = 0;
    std::map<std::string, double> revenueByMovie;
    std::map<std::string, int> countByTicketType;

    for (const auto& b : bookings) {
        if (b->getStatus() == "CONFIRMED") {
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

    std::cout << "\n================ BAO CAO THONG KE DOANH THU ================\n";
    std::cout << "Tong so hoa don thanh cong : " << confirmedCount << "\n";
    std::cout << "Tong doanh thu thuc thu    : " << static_cast<long long>(totalRevenue) << " VND\n";
    std::cout << "\n--- So ve theo loai ---\n";
    for (const auto& kv : countByTicketType) {
        std::cout << "  + " << std::setw(10) << std::left << kv.first << ": " << kv.second << " ve\n";
    }
    std::cout << "\n--- Doanh thu theo phim (truoc giam gia) ---\n";
    for (const auto& kv : revenueByMovie) {
        std::cout << "  + " << std::setw(28) << std::left << kv.first << ": "
                  << static_cast<long long>(kv.second) << " VND\n";
    }
    std::cout << "=============================================================\n";
}

#else

void CinemaSystem::seedDefaultData() {}
bool CinemaSystem::loadAllData() {
    std::cout << "[Thong bao TV1] Khung he thong CinemaSystem da san sang.\n"
              << "Dang cho TV2-TV6 hoan thien va push cac module lop con vao repo.\n";
    return true;
}
bool CinemaSystem::saveAllData() const { return true; }

std::shared_ptr<Movie> CinemaSystem::findMovieById(const std::string&) const { return nullptr; }
std::shared_ptr<Room> CinemaSystem::findRoomById(const std::string&) const { return nullptr; }
std::shared_ptr<Showtime> CinemaSystem::findShowtimeById(const std::string&) const { return nullptr; }
std::shared_ptr<Customer> CinemaSystem::findCustomerById(const std::string&) const { return nullptr; }
std::shared_ptr<Booking> CinemaSystem::findBookingById(const std::string&) const { return nullptr; }

void CinemaSystem::listMovies(int) const {
    std::cout << "[Cho module TV2] Chua co Movie.h / Room.h.\n";
}
void CinemaSystem::searchMoviesByKeyword() const {
    std::cout << "[Cho module TV2] Chua co Movie.h.\n";
}
void CinemaSystem::listShowtimes(const std::string&) const {
    std::cout << "[Cho module TV3] Chua co Showtime.h.\n";
}
void CinemaSystem::listUsers() const {
    std::cout << "[Cho module Nguoi dung] Chua co Person.h / Customer.h / Staff.h.\n";
}
void CinemaSystem::handleBookTickets() {
    std::cout << "[Cho module TV2-TV6] Can du Movie, Showtime, Ticket, PaymentMethod, Booking.\n";
}
void CinemaSystem::handleCancelBooking() {
    std::cout << "[Cho module Thanh toan & Hoa don] Chua co Booking.h.\n";
}
void CinemaSystem::handleAddMovie() {
    std::cout << "[Cho module TV2] Chua co Movie.h.\n";
}
void CinemaSystem::handleAddShowtime() {
    std::cout << "[Cho module TV3] Chua co Showtime.h.\n";
}
void CinemaSystem::handleRegisterCustomer() {
    std::cout << "[Cho module Nguoi dung] Chua co Customer.h.\n";
}
void CinemaSystem::handleRevenueReport() const {
    std::cout << "[Cho module Thanh toan & Hoa don] Chua co Booking.h.\n";
}

#endif

void CinemaSystem::runCustomerMenu() {
    while (true) {
        std::cout << "\n--- MENU KHACH HANG ---\n"
                  << "1. Xem danh sach phim (Sap xep theo Rating giam dan)\n"
                  << "2. Tim kiem phim theo ten / the loai\n"
                  << "3. Xem lich chieu & so do ghe\n"
                  << "4. Dang ky tai khoan khach hang moi\n"
                  << "5. Dat ve xem phim\n"
                  << "6. Huy hoa don dat ve\n"
                  << "0. Quay lai Menu chinh\n";
        int choice = readInt("Chon chuc nang: ", 0, 6);
        switch (choice) {
            case 1: listMovies(1); break;
            case 2: searchMoviesByKeyword(); break;
            case 3: {
                listShowtimes();
#if CINEMA_MODULES_READY
                std::string stId = readLine("Nhap ma suat chieu de xem ghe (Enter de bo qua): ");
                if (!stId.empty()) {
                    if (auto st = findShowtimeById(stId)) st->displaySeatMap();
                    else std::cout << "Khong tim thay suat chieu!\n";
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
        std::cout << "\n--- MENU QUAN TRI / NHAN VIEN ---\n"
                  << "1. Xem danh sach phim (Sap xep gia tang dan)\n"
                  << "2. Them phim moi\n"
                  << "3. Tao suat chieu moi\n"
                  << "4. Xem danh sach khach hang & nhan vien\n"
                  << "5. Xem toan bo hoa don dat ve\n"
                  << "6. Bao cao thong ke doanh thu\n"
                  << "7. Luu du lieu ra file\n"
                  << "0. Quay lai Menu chinh\n";
        int choice = readInt("Chon chuc nang: ", 0, 7);
        switch (choice) {
            case 1: listMovies(2); break;
            case 2: handleAddMovie(); break;
            case 3: handleAddShowtime(); break;
            case 4: listUsers(); break;
            case 5:
#if CINEMA_MODULES_READY
                for (const auto& b : bookings) b->printInvoice();
#else
                std::cout << "[Cho module Thanh toan & Hoa don] Chua co Booking.h.\n";
#endif
                break;
            case 6: handleRevenueReport(); break;
            case 7:
                saveAllData();
                std::cout << "Da luu toan bo du lieu vao thu muc '" << dataDir << "'!\n";
                break;
            case 0: return;
        }
    }
}

void CinemaSystem::runMainMenu() {
    while (true) {
        std::cout << "\n=========================================================\n"
                  << "   HE THONG QUAN LY DAT VE XEM PHIM (C++ OOP - NHOM 6)\n"
                  << "=========================================================\n"
                  << "1. Giao dien Khach hang (Xem phim, Dat ve, Huy ve)\n"
                  << "2. Giao dien Nhan vien / Quan ly (Phim, Lich, Thong ke)\n"
                  << "0. Luu du lieu & Thoat\n";
        int choice = readInt("Lua chon cua ban: ", 0, 2);
        switch (choice) {
            case 1: runCustomerMenu(); break;
            case 2: runStaffMenu(); break;
            case 0:
                saveAllData();
                std::cout << "Da luu du lieu. Cam on ban da su dung he thong!\n";
                return;
        }
    }
}
