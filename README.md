# 🎬 Hệ Thống Quản Lý Đặt Vé Xem Phim (C++ OOP — Nhóm 6 Thành Viên)

> **Môn học:** Lập trình hướng đối tượng (OOP) — Chủ đề: *Vibe Coding với AI trong Lập trình hướng đối tượng*  
> **Ngôn ngữ:** C++17 (STL & File I/O)  
> **Trạng thái:** Đã hoàn thành toàn bộ mã nguồn của cả 6 thành viên, đồng bộ giao diện, kiểm thử unit tests & end-to-end thành công (0 lỗi, 0 cảnh báo).

---

## 📋 Mục lục
- [1. Tổng quan & Mục tiêu đề tài](#1-tổng-quan--mục-tiêu-đề-tài)
- [2. Đối chiếu 7 yêu cầu OOP bắt buộc](#2-đối-chiếu-7-yêu-cầu-oop-bắt-buộc)
- [3. Chi tiết Kiến thức OOP được học & Ứng dụng trong Dự án](#3-chi-tiết-kiến-thức-oop-được-học--ứng-dụng-trong-dự-án)
- [4. Sơ đồ kiến trúc lớp (UML Class Diagram)](#4-sơ-đồ-kiến-trúc-lớp-uml-class-diagram)
- [5. Cấu trúc thư mục dự án](#5-cấu-trúc-thư-mục-dự-án)
- [6. Phân công công việc Nhóm 6 thành viên](#6-phân-công-công-việc-nhóm-6-thành-viên)
- [7. Hướng dẫn biên dịch & chạy chương trình](#7-hướng-dẫn-biên-dịch--chạy-chương-trình)
- [8. Quy trình làm việc Git cho thành viên (TV2 – TV6)](#8-quy-trình-làm-việc-git-cho-thành-viên-tv2--tv6)

---

## 1. Tổng quan & Mục tiêu đề tài

Ứng dụng console quản lý đặt vé xem phim tại rạp được xây dựng bằng ngôn ngữ **C++17** theo chuẩn Lập trình hướng đối tượng, hỗ trợ hai nhóm người dùng:
- **Khách hàng:** Xem phim đang chiếu (sắp xếp theo đánh giá), tìm kiếm theo từ khóa/thể loại, xem lịch chiếu và sơ đồ ghế trực quan theo từng suất chiếu, đăng ký tài khoản tích điểm, đặt nhiều loại vé (`Standard`, `VIP`, `Couple`), thanh toán (`Tiền mặt`, `Ví điện tử`) và hủy vé hoàn ghế.
- **Nhân viên / Quản trị:** Thêm phim mới, tạo suất chiếu (có kiểm tra xung đột giờ & phòng), quản lý khách hàng/nhân viên, xem toàn bộ hóa đơn, thống kê doanh thu theo phim & loại vé, lưu/nạp dữ liệu từ tệp.

---

## 2. Đối chiếu 7 yêu cầu OOP bắt buộc

| STT | Yêu cầu từ đề bài | Hiện thực trong hệ thống |
| :-: | :--- | :--- |
| 1 | Tối thiểu **10 lớp**, tối thiểu **2 lớp trừu tượng** | **15 lớp**, trong đó có **3 lớp trừu tượng**: `Person`, `Ticket`, `PaymentMethod` |
| 2 | Áp dụng **Đóng gói** (`private`/`protected`, getter/setter hợp lệ) | Validate SĐT (9–11 chữ số), email (`@`), giá vé (`>= 0`), thời lượng (`> 0`), rating (`0..10`), trạng thái ghế |
| 3 | **Quá tải toán tử** (Operator Overloading) | `+=` (`Customer` cộng điểm & nâng hạng, `Booking` thêm vé); `==`, `<` (`Movie`, `Seat`, `Showtime`); `<<`, `>>` |
| 4 | **Kế thừa, Kết hợp, Hợp thành** | **Kế thừa:** `Customer`/`Staff` ← `Person`; `Standard`/`VIP`/`CoupleTicket` ← `Ticket`; `Cash`/`EWalletPayment` ← `PaymentMethod`. **Hợp thành:** `Room` sở hữu `Seat`; `Booking` sở hữu `Ticket` & `PaymentMethod`. **Kết hợp:** `Showtime` liên kết `Movie` & `Room` |
| 5 | **Đa hình & Liên kết động** | Dùng `virtual`/`override`, `virtual ~Destructor`, `std::vector<std::shared_ptr<Ticket>>`, `std::shared_ptr<PaymentMethod>`, `std::map<std::string, std::shared_ptr<Person>>` |
| 6 | Cấu trúc dữ liệu **C++ STL** | `std::vector`, `std::map`, `std::shared_ptr`, `std::sort`, `std::find_if`, `std::count_if` |
| 7 | **Đọc và ghi dữ liệu từ file** | Đọc/ghi tự động qua `<fstream>` với 5 tệp trong `data/`: `movies.txt`, `rooms.txt`, `showtimes.txt`, `users.txt`, `bookings.txt` |

---

## 3. Chi tiết Kiến thức OOP được học & Ứng dụng trong Dự án

Dự án áp dụng xuyên suốt kiến thức từ **Chương 1 đến Chương 6** của học phần Lập trình hướng đối tượng (C++):

### 3.1. Lớp, Đối tượng & Tính Đóng gói (*Classes, Objects & Encapsulation — Chương 1 & 2*)
- **Tách biệt giao diện và cài đặt:** Toàn bộ khai báo lớp đặt trong `include/*.h` (dùng `#pragma once`), phần cài đặt đặt trong `src/*.cpp`.
- **Che giấu thông tin (`private` / `protected`) & Validation:** Dữ liệu nội bộ không cho phép truy cập trực tiếp từ bên ngoài; mọi thay đổi đi qua constructor/setter có kiểm tra ràng buộc và ném ngoại lệ `std::invalid_argument` nếu sai:
  - `Person::setPhone()` kiểm tra SĐT gồm 9–11 chữ số; `Person::setEmail()` kiểm tra định dạng có `@` (`src/Person.cpp`).
  - `Movie::setDurationMinutes()`, `setBasePrice()`, `setRating()` đảm bảo thời lượng `> 0`, giá vé `>= 0`, rating `0..10` (`src/MovieRoom.cpp`).
  - `Room::getSeats()` trả về `const std::vector<Seat>&` để bên ngoài chỉ được đọc, không thể sửa trái phép danh sách ghế (`include/Room.h`).
- **`const`-correctness & Hàm hủy ảo (`virtual destructor`):** Mọi getter và hàm hiển thị (`displayInfo() const`, `calculatePrice() const`) đều gắn `const`; các lớp cha (`Person`, `Ticket`, `PaymentMethod`) khai báo `virtual ~ClassName() = default;` để tránh rò rỉ bộ nhớ khi giải phóng đối tượng lớp con.

### 3.2. Quá tải toán tử (*Operator Overloading — Chương 3*)
Giúp thao tác với các đối tượng nghiệp vụ tự nhiên như kiểu dữ liệu cơ bản:
- **`operator+=` (Thành viên lớp):**
  - `Customer::operator+=(int points)` cộng điểm tích lũy sau mỗi đơn đặt vé và tự động nâng hạng thành viên (`Standard` → `Silver` ≥ 200 → `Gold` ≥ 500).
  - `Booking::operator+=(std::shared_ptr<Ticket> ticket)` thêm vé mới vào hóa đơn (`*booking += ticket;`).
- **`operator==` và `operator<`:**
  - `Movie::operator==` / `Seat::operator==` / `Showtime::operator==` so sánh trùng mã định danh.
  - `Movie::operator<` (so sánh theo `rating`) và `Showtime::operator<` (so sánh theo ngày và giờ chiếu) để `std::sort` sắp xếp trực tiếp.
- **`operator<<` và `operator>>` (`friend` functions):**
  - Quá tải `<<` cho `Person`, `Movie`, `Seat`, `Showtime`, `Ticket`, `PaymentMethod` (kết hợp gọi phương thức ảo để in đúng định dạng từng lớp con) và `>>` cho `Movie`.

### 3.3. Kế thừa & Các mối quan hệ giữa các lớp (*Inheritance, Composition, Association — Chương 4*)
- **Kế thừa (`Is-A`):** Tái sử dụng thuộc tính/hành vi chung qua 3 cây kế thừa:
  - `Customer`, `Staff` kế thừa `Person`.
  - `StandardTicket`, `VIPTicket`, `CoupleTicket` kế thừa `Ticket`.
  - `CashPayment`, `EWalletPayment` kế thừa `PaymentMethod`.
- **Hợp thành (`Composition — Part-Of`):**
  - `Room` tạo và sở hữu toàn bộ danh sách `std::vector<Seat>` theo cấu hình hàng/cột (hàng giữa tự động thành ghế `VIP`, hàng cuối thành ghế `COUPLE`).
  - `Booking` sở hữu danh sách `std::vector<std::shared_ptr<Ticket>>` và đối tượng `std::shared_ptr<PaymentMethod>`.
- **Kết hợp (`Association — Has-A`):**
  - `Showtime` liên kết đến `std::shared_ptr<Movie>` và `std::shared_ptr<Room>`. Đặc biệt, mỗi `Showtime` giữ một bản sao `seatMap` độc lập, đảm bảo đặt ghế ở suất `18:30` không làm khóa ghế ở suất `20:00` trong cùng phòng chiếu.

### 3.4. Đa hình, Lớp trừu tượng & Liên kết động (*Polymorphism, Abstract Classes & Dynamic Binding — Chương 5*)
- **3 Lớp trừu tượng (Abstract Classes):** `Person`, `Ticket`, `PaymentMethod` chứa các hàm thuần ảo (`= 0`) như `calculatePrice()`, `processPayment()`, `displayInfo()`, buộc mọi lớp con phải cài đặt bằng từ khóa `override`.
- **Liên kết động (Dynamic Binding) & Phòng chống Object Slicing:**
  - Trong `Booking::calculateSubtotal()`, hệ thống lưu `std::vector<std::shared_ptr<Ticket>>` thay vì `std::vector<Ticket>` để tránh mất thông tin lớp con (**Object Slicing**). Khi duyệt `t->calculatePrice()`, bảng hàm ảo (`vtable`) tự động gọi đúng công thức của vé Thường, vé VIP (cộng phụ thu + combo) hoặc vé Đôi (giảm 10%).
- **Ép kiểu đa hình an toàn (`std::dynamic_pointer_cast`):** Dùng trong `Booking::cancelBooking()` để nhận diện `CoupleTicket` và giải phóng cả 2 ghế (`seatCode` + `secondSeatCode`), và trong `CinemaSystem::handleBookTickets()` để in tiền thối lại nếu thanh toán bằng `CashPayment`.

### 3.5. Khuôn mẫu (Templates), C++ STL & Đọc/Ghi File (*Templates, STL & File I/O — Chương 6*)
- **C++ STL Containers & Smart Pointers (Template Classes):**
  - `std::vector<std::shared_ptr<...>>` quản lý danh sách phim, phòng, suất chiếu, vé, hóa đơn.
  - `std::map<std::string, std::shared_ptr<Person>>` quản lý người dùng theo khóa `id` để tra cứu nhanh $O(\log n)$, và dùng `std::map` thống kê doanh thu theo từng phim & từng loại vé.
- **STL Algorithms & Lambda (Function Templates):**
  - `std::sort` sắp xếp phim theo rating giảm dần hoặc giá vé tăng dần; sắp xếp suất chiếu theo thời gian.
  - `std::find_if` tìm kiếm phim/phòng/suất chiếu/hóa đơn theo mã; `std::count_if` đếm số ghế trống theo suất chiếu.
- **Đọc/Ghi File (`<fstream>` + `<filesystem>`):**
  - Tách cấu trúc lưu trữ bằng ký tự phân cách `|` qua phương thức ảo `serialize()`, đọc/ghi tự động 5 tệp trong `data/` (`movies.txt`, `rooms.txt`, `showtimes.txt`, `users.txt`, `bookings.txt`), tránh lỗi gãy chuỗi khi tên phim/khách hàng có dấu cách.

---

## 4. Sơ đồ kiến trúc lớp (UML Class Diagram)

```mermaid
classDiagram
    class Person {
        <<abstract>>
        #string id
        #string fullName
        #string phone
        #string email
        +displayInfo()* void
        +getRole()* string
    }
    class Customer {
        -int loyaltyPoints
        -string membershipTier
        +operator+=(int points) Customer&
        +getDiscountRate() double
    }
    class Staff {
        -string position
        -double baseSalary
        -string shift
        +calculateMonthlyIncome(int extraHours) double
    }
    Person <|-- Customer
    Person <|-- Staff

    class Movie {
        -string movieId
        -string title
        -double basePrice
        -double rating
        +operator==(Movie) bool
        +operator<(Movie) bool
    }
    class Seat {
        -string seatCode
        -SeatType seatType
        -bool isBooked
        +bookSeat() bool
        +releaseSeat() void
    }
    class Room {
        -string roomId
        -string roomFormat
        -vector~Seat~ seats
        +displaySeatLayout() void
    }
    class Showtime {
        -string showtimeId
        -shared_ptr~Movie~ movie
        -shared_ptr~Room~ room
        -vector~Seat~ seatMap
        +bookSeat(string) bool
    }
    Room *-- Seat : Composition
    Showtime --> Movie : Association
    Showtime --> Room : Association

    class Ticket {
        <<abstract>>
        #string ticketId
        #shared_ptr~Showtime~ showtime
        #string seatCode
        #double basePrice
        +calculatePrice()* double
        +getTicketType()* string
    }
    class StandardTicket
    class VIPTicket {
        -bool includeCombo
        -double comboFee
    }
    class CoupleTicket {
        -string secondSeatCode
    }
    Ticket <|-- StandardTicket
    Ticket <|-- VIPTicket
    Ticket <|-- CoupleTicket

    class PaymentMethod {
        <<abstract>>
        #string paymentId
        #double amount
        #string status
        +processPayment(double)* bool
    }
    class CashPayment {
        -double cashReceived
        -double changeAmount
    }
    class EWalletPayment {
        -string walletProvider
        -double discountPercent
    }
    PaymentMethod <|-- CashPayment
    PaymentMethod <|-- EWalletPayment

    class Booking {
        -string bookingId
        -shared_ptr~Customer~ customer
        -vector~shared_ptr~Ticket~~ tickets
        -shared_ptr~PaymentMethod~ payment
        +operator+=(shared_ptr~Ticket~) Booking&
        +confirmBooking(shared_ptr~PaymentMethod~) bool
        +cancelBooking() void
    }
    Booking *-- Ticket : Composition
    Booking *-- PaymentMethod : Composition
    Booking --> Customer : Association

    class CinemaSystem {
        -vector~shared_ptr~Movie~~ movies
        -vector~shared_ptr~Room~~ rooms
        -vector~shared_ptr~Showtime~~ showtimes
        -map~string, shared_ptr~Person~~ users
        -vector~shared_ptr~Booking~~ bookings
        +loadAllData() bool
        +saveAllData() bool
        +runMainMenu() void
    }
    CinemaSystem o-- Movie
    CinemaSystem o-- Room
    CinemaSystem o-- Showtime
    CinemaSystem o-- Person
    CinemaSystem o-- Booking
```

---

## 5. Cấu trúc thư mục dự án

```text
BLT/
├── README.md
├── CMakeLists.txt
├── Makefile
├── .gitignore
├── data/
│   ├── movies.txt
│   ├── rooms.txt
│   ├── showtimes.txt
│   ├── users.txt
│   └── bookings.txt
├── include/
│   ├── Person.h, Customer.h, Staff.h
│   ├── Movie.h, Seat.h, Room.h
│   ├── Showtime.h
│   ├── Ticket.h, StandardTicket.h, VIPTicket.h, CoupleTicket.h
│   ├── PaymentMethod.h, CashPayment.h, EWalletPayment.h, Booking.h
│   └── CinemaSystem.h
├── src/
│   ├── Person.cpp
│   ├── MovieRoom.cpp
│   ├── Showtime.cpp
│   ├── Ticket.cpp
│   ├── PaymentBooking.cpp
│   ├── CinemaSystem.cpp
│   └── main.cpp
└── tests/
    ├── PersonTests.cpp
    ├── test_tv2.cpp
    └── ticket_test.cpp
```

---

## 6. Phân công công việc Nhóm 6 thành viên

| Thành viên | Họ tên & MSSV | Vai trò & Trách nhiệm chính | Các file phụ trách | Trạng thái |
| :--- | :--- | :--- | :--- | :---: |
| **TV1 (Nhóm trưởng)** | *(Nhóm trưởng)* | Kiến trúc UML, dựng khung repo & header contracts, cài đặt `CinemaSystem` (STL, File I/O, Menu, Thống kê), `main.cpp`, tích hợp toàn dự án | `include/CinemaSystem.h`, `src/CinemaSystem.cpp`, `src/main.cpp`, `README.md`, `CMakeLists.txt`, `Makefile` | ✅ Hoàn thành & tích hợp |
| **TV2** | **Dương Tống Linh**<br>MSSV: `054206005894` | Module Phim, Ghế & Phòng chiếu (`Movie`, `Seat`, `Room`): Composition `Room`–`Seat`, vẽ sơ đồ ghế, toán tử `==`, `<`, `<<`, `>>`, File I/O `movies.txt`, `rooms.txt` | `include/Movie.h`, `Seat.h`, `Room.h`, `src/MovieRoom.cpp`, `tests/test_tv2.cpp` | ✅ Hoàn thành & tích hợp |
| **TV3** | **Nguyễn Đình Trí**<br>MSSV: `051207014476` | Module Suất chiếu & Lịch chiếu (`Showtime`): Association `Movie` & `Room`, bản sao `seatMap` riêng từng suất, kiểm tra trùng lịch phòng, toán tử `<`, `==` | `include/Showtime.h`, `src/Showtime.cpp` | ✅ Hoàn thành & tích hợp |
| **TV4** | **Võ Thị Như Ý**<br>MSSV: `089306001989` | Module Vé xem phim (`Ticket`, `StandardTicket`, `VIPTicket`, `CoupleTicket`): Đa hình `calculatePrice()`, liên kết động, in vé | `include/Ticket.h`, `StandardTicket.h`, `VIPTicket.h`, `CoupleTicket.h`, `src/Ticket.cpp`, `tests/ticket_test.cpp` | ✅ Hoàn thành & tích hợp |
| **TV5** | **Trịnh Thế Đan**<br>MSSV: `089207012164` | Module Quản lý Người dùng & Khách hàng thân thiết (`Person`, `Customer`, `Staff`): Đóng gói validate SĐT/email, toán tử `+=` nâng hạng, File I/O `users.txt`, viết unit test | `include/Person.h`, `Customer.h`, `Staff.h`, `src/Person.cpp`, `tests/PersonTests.cpp` | ✅ Hoàn thành & tích hợp |
| **TV6** | **Nguyễn Anh Tuấn Duy**<br>MSSV: `077207005094` | Module Thanh toán, Hóa đơn & Thống kê (`PaymentMethod`, `CashPayment`, `EWalletPayment`, `Booking`): Đa hình thanh toán, toán tử `+=` thêm vé, hủy vé hoàn ghế, File I/O `bookings.txt` & thống kê doanh thu | `include/PaymentMethod.h`, `CashPayment.h`, `EWalletPayment.h`, `Booking.h`, `src/PaymentBooking.cpp` | ✅ Hoàn thành & tích hợp |

---

## 7. Hướng dẫn biên dịch & chạy chương trình

### Cách 1: Dùng `g++` trực tiếp (Khuyến nghị trên Windows MinGW)
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o cinema_app.exe
./cinema_app.exe
```

### Cách 2: Dùng `CMake`
```bash
cmake -S . -B build
cmake --build build
./build/cinema_app.exe
```

### Cách 3: Dùng `Makefile`
```bash
make
make run
```

---

## 8. Quy trình làm việc Git cho thành viên (TV2 – TV6)

1. **Clone repo về máy:**
   ```bash
   git clone https://github.com/cclolmon06/BTL-OOP.git
   cd BTL-OOP
   ```
2. **Tạo nhánh riêng cho module của bạn** (không push thẳng lên `main`):
   - TV2 (Dương Tống Linh): `git checkout -b feature/tv2-movie-room`
   - TV3 (Nguyễn Đình Trí): `git checkout -b feature/tv3-showtime`
   - TV4 (Võ Thị Như Ý): `git checkout -b feature/tv4-ticket`
   - TV5 (Trịnh Thế Đan): `git checkout -b feature/tv5-user`
   - TV6 (Nguyễn Anh Tuấn Duy): `git checkout -b feature/tv6-payment-booking`
3. **Chỉnh sửa mã nguồn và biên dịch kiểm tra 0 lỗi** bằng `g++` hoặc `CMake`.
4. **Quy tắc đặt tên Commit (BẮT BUỘC cho mọi thành viên khi commit & push):**
   Mỗi commit phải ghi rõ mã thành viên và công việc thực hiện theo cú pháp:
   ```text
   TV<số>: <nội dung job làm>
   ```
   Ví dụ:
   - `TV1: Khoi tao khung kien truc, CinemaSystem, main.cpp va README`
   - `TV2: Hoan thien Movie, Seat, Room va ve so do ghe console`
   - `TV3: Hoan thien Showtime va kiem tra trung lich chieu`
   - `TV4: Hoan thien Ticket va tinh gia da hinh cho Standard/VIP/Couple`
   - `TV5: Hoan thien Person, Customer, Staff va doc ghi users.txt`
   - `TV6: Hoan thien PaymentMethod, Booking va thong ke doanh thu`
5. **Commit & Push nhánh lên GitHub, tạo Pull Request vào `main`** để Nhóm trưởng (TV1) review và merge:
   ```bash
   git add .
   git commit -m "TV<số>: <nội dung job làm>"
   git push -u origin <tên-nhánh>
   ```
