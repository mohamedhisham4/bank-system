#pragma once
#include <cstdint>
#include <stdexcept>
#include <string>
using Money = std::int64_t;
inline void require(bool ok, const char *error) {
    if (!ok) {
        throw std::invalid_argument(error);
    }
}
std::string money(Money cents);
Money parseMoney(const std::string &input);
class Bank;
class Person {
    friend class Bank;
    int id_;
    std::string name_, salt_, hash_;
    void changePassword(const std::string &);
    bool matches(const std::string &) const;
    void rename(const std::string &);

  public:
    Person(int id, const std::string &name);
    virtual ~Person() = default;
    int id() const { return id_; }
    const std::string &name() const { return name_; }
    virtual std::string role() const = 0;
    virtual std::string display() const;
};
