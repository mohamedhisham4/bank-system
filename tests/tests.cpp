#include "Bank.h"
#include <chrono>
#include <fstream>
#include <iostream>
namespace fs = std::filesystem;
int checks = 0;
void check(bool ok) {
    if (!ok) {
        throw std::runtime_error("Check failed: " + std::to_string(checks + 1));
    }
    ++checks;
}
template <typename F> void rejects(F f) {
    try {
        f();
    } catch (const std::invalid_argument &) {
        check(true);
        return;
    }
    check(false);
}
int main() {
    check(parseMoney("1.09") == 109);
    check(parseMoney("0.1") == 10);
    for (auto bad : {"-10", "1.555", "1e2", "nan", "4."}) {
        rejects([&] { parseMoney(bad); });
    }
    Client a(1, "Alice", 150000), b(2, "Bobby");
    rejects([&] { a.deposit(-1); });
    rejects([&] { a.withdraw(-1); });
    rejects([&] { a.transferTo(b, 150000); });
    a.transferTo(b, 149999);
    check(a.balance() == 1 && b.balance() == 149999);
    a.withdraw(1);
    check(a.balance() == 0);
    auto dir = fs::temp_directory_path() /
               ("bank-test-" +
                std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    check(fs::create_directory(dir));
    auto path = dir / "bank.db";
    Bank bank(path);
    std::string pass = "demo-only";
    rejects([&] { bank.setup("Admin", "short", 600000); });
    rejects([&] { bank.setup("Admin", pass, 500000); });
    check(bank.setup("Admin", pass, 600000) == 1);
    rejects([&] { bank.setup("Other", pass, 600000); });
    rejects([&] { bank.login(1, "incorrect"); });
    bank.login(1, pass);
    rejects([&] { bank.transact("deposit", 500); });
    check(bank.create("Staff Member", pass, 550000) == 2);
    bank.edit(2, "New Staff", 650000);
    check(bank.find(2).name() == "New Staff");
    bank.login(2, pass);
    rejects([&] { bank.remove(1); });
    check(bank.create("Alice", pass) == 3);
    check(bank.create("Bobby", pass) == 4);
    check(bank.list().size() == 2);
    bank.login(3, pass);
    rejects([&] { bank.list(); });
    rejects([&] { bank.create("Other", pass); });
    bank.transact("deposit", 1000);
    for (int id : {2, 3, 99}) {
        rejects([&] { bank.transact("transfer", 100, id); });
    }
    rejects([&] { bank.transact("transfer", 1100, 4); });
    bank.transact("transfer", 400, 4);
    check(bank.history().size() == 2);
    bank.password(pass, "changed-demo");
    bank.logout();
    rejects([&] { bank.history(); });
    Bank reopened(path);
    rejects([&] { reopened.login(3, pass); });
    reopened.login(3, "changed-demo");
    check(dynamic_cast<const Client &>(reopened.current()).balance() == 600);
    reopened.login(4, pass);
    check(reopened.history().size() == 1);
    check(dynamic_cast<const Client &>(reopened.current()).balance() == 400);
    reopened.login(2, pass);
    rejects([&] { reopened.remove(4); });
    reopened.login(4, pass);
    reopened.transact("withdraw", 400);
    reopened.login(2, pass);
    reopened.remove(4);
    check(reopened.create("Clara", pass) == 5);
    reopened.login(1, pass);
    reopened.remove(2);
    check(reopened.list().empty());
    std::ofstream(path) << "BANK1 5 2 1";
    rejects([&] { Bank damaged(path); });
    fs::remove_all(dir);
    std::cout << checks << " checks passed\n";
}
