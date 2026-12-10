#include "Person.h"
#include <algorithm>
#include <array>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <regex>
namespace {
std::string hex(const unsigned char *bytes, size_t count) {
    std::string result;
    constexpr auto digits = "0123456789abcdef";
    for (size_t i = 0; i < count; i++) {
        result += digits[bytes[i] >> 4];
        result += digits[bytes[i] & 15];
    }
    return result;
}
std::string derive(const std::string &password, const std::string &salt) {
    unsigned char out[32];
    if (PKCS5_PBKDF2_HMAC(password.data(), static_cast<int>(password.size()),
                          reinterpret_cast<const unsigned char *>(salt.data()),
                          static_cast<int>(salt.size()), 600000, EVP_sha256(), 32, out) != 1) {
        throw std::runtime_error("Password hashing failed");
    }
    return hex(out, 32);
}
} // namespace
void Person::changePassword(const std::string &password) {
    require(password.size() >= 8 && password.size() <= 20, "Password must be 8-20 bytes");
    unsigned char random[16];
    if (RAND_bytes(random, 16) != 1) {
        throw std::runtime_error("Salt generation failed");
    }
    auto salt = hex(random, 16);
    hash_ = derive(password, salt);
    salt_ = salt;
}
bool Person::matches(const std::string &password) const {
    if (password.size() > 20 || hash_.size() != 64) {
        return false;
    }
    return CRYPTO_memcmp(hash_.data(), derive(password, salt_).data(), 64) == 0;
}
void Person::rename(const std::string &name) {
    static const std::regex valid("[A-Za-z]+( [A-Za-z]+)*");
    require(name.size() >= 5 && name.size() <= 20 && std::regex_match(name, valid),
            "Use 5-20 letters and single spaces");
    name_ = name;
}
Person::Person(int id, const std::string &name) : id_(id) {
    require(id > 0, "Invalid ID");
    rename(name);
}
std::string Person::display() const { return role() + " #" + std::to_string(id_) + " | " + name_; }
std::string money(Money value) {
    return std::to_string(value / 100) + "." + (value % 100 < 10 ? "0" : "") +
           std::to_string(value % 100);
}
Money parseMoney(const std::string &s) {
    static const std::regex valid("[0-9]{1,12}([.][0-9]{1,2})?");
    require(s.size() <= 15 && std::regex_match(s, valid),
            "Enter a nonnegative amount with up to two decimal places");
    auto point = s.find('.');
    return std::stoll(s.substr(0, point)) * 100 +
           (point == s.npos ? 0 : std::stoll((s.substr(point + 1) + "0").substr(0, 2)));
}
