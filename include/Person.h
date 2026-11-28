#pragma once

#include <iosfwd>
#include <string>

/**
 * @brief Lop truu tuong dai dien cho mot nguoi dung trong he thong.
 * Phone phai gom 9-11 chu so; email phai co ky tu '@'.
 */
class Person {
protected:
    std::string id;
    std::string fullName;
    std::string phone;
    std::string email;

    static void validateDelimitedField(const std::string& value, const std::string& fieldName);

public:
    Person(const std::string& id, const std::string& fullName,
           const std::string& phone, const std::string& email);
    virtual ~Person() = default;

    const std::string& getId() const noexcept;
    const std::string& getFullName() const noexcept;
    const std::string& getPhone() const noexcept;
    const std::string& getEmail() const noexcept;

    void setId(const std::string& id);
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);
    void setEmail(const std::string& email);

    virtual std::string getRole() const = 0;
    virtual void displayInfo() const = 0;
    virtual std::string serialize() const = 0;

    friend std::ostream& operator<<(std::ostream& out, const Person& person);
};
