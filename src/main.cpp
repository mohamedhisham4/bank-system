#include "Bank.h"
#include <charconv>
#include <iostream>
#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
namespace {
struct EndInput {};
std::string ask(const std::string &prompt) {
    std::cout << prompt << ": " << std::flush;
    std::string value;
    if (!std::getline(std::cin, value)) {
        throw EndInput{};
    }
    return value;
}
std::string secret(const std::string &prompt) {
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        std::cout << prompt << ": " << std::flush;
        std::string result;
        for (;;) {
            int key = _getch();
            if (key == 13) {
                break;
            }
            if (key == 3 || key == 26) {
                throw EndInput{};
            }
            if (key == 0 || key == 224) {
                _getch();
                continue;
            }
            if (key == 8) {
                if (!result.empty()) {
                    result.pop_back();
                }
            } else if (key >= 32) {
                result += static_cast<char>(key);
            }
        }
        std::cout << "\n";
        return result;
    }
#else
    termios old{};
    if (tcgetattr(STDIN_FILENO, &old) == 0) {
        auto hidden = old;
        hidden.c_lflag &= ~ECHO;
        if (tcsetattr(STDIN_FILENO, TCSANOW, &hidden) == 0) {
            struct Reset {
                termios settings;
                ~Reset() {
                    tcsetattr(STDIN_FILENO, TCSANOW, &settings);
                    std::cout << "\n";
                }
            } reset{old};
            return ask(prompt);
        }
    }
#endif
    return ask(prompt);
}
int readId(const std::string &prompt = "ID") {
    auto s = ask(prompt);
    int id = 0;
    auto end = s.data() + s.size();
    auto result = std::from_chars(s.data(), end, id);
    require(result.ec == std::errc{} && result.ptr == end && id > 0, "Enter a positive ID");
    return id;
}
void print(const std::vector<std::string> &lines) {
    if (lines.empty()) {
        std::cout << "No records.\n";
    }
    for (auto &line : lines) {
        std::cout << line << "\n";
    }
}
void staff(Bank &bank, const std::string &op, bool admin) {
    if (op == "list") {
        return print(bank.list());
    }
    if (op == "add") {
        auto name = ask("Full name");
        auto password = secret("Initial password");
        int id = bank.create(name, password, admin ? parseMoney(ask("Salary")) : 0);
        std::cout << "Created ID " << id << "\n";
        return;
    }
    require(op == "find" || op == "edit" || op == "delete", "Unknown command");
    int id = readId();
    std::cout << bank.find(id).display() << "\n";
    if (op == "edit") {
        auto name = ask("New name");
        bank.edit(id, name, admin ? parseMoney(ask("New salary")) : 0);
    }
    if (op == "delete" && ask("Type DELETE to confirm") == "DELETE") {
        bank.remove(id);
    }
}
void run(Bank &bank) {
    bool logged = false;
    std::cout << "BANK SYSTEM\n";
    for (;;) {
        try {
            if (bank.empty()) {
                std::cout << "Create the first administrator\n";
                auto name = ask("Full name");
                auto password = secret("Password (8-20 bytes)");
                int id = bank.setup(name, password, parseMoney(ask("Salary (>5000)")));
                std::cout << "Administrator ID " << id << "\n";
                continue;
            }
            if (!logged) {
                auto choice = ask("login | exit");
                if (choice == "exit") {
                    return;
                }
                require(choice == "login", "Type login or exit");
                int id = readId();
                bank.login(id, secret("Password"));
                logged = true;
            }
            auto role = bank.current().role();
            std::cout << "\n" << bank.current().display() << "\n";
            if (role == "Client") {
                std::cout << "balance | deposit | withdraw | transfer | history\n";
            } else {
                std::cout << (role == "Admin" ? "Employees" : "Clients")
                          << " > add | list | find | edit | delete\n";
            }
            auto op = ask("password | logout | exit\nCommand");
            if (op == "exit") {
                return;
            }
            if (op == "logout") {
                bank.logout();
                logged = false;
                continue;
            }
            if (op == "password") {
                auto old = secret("Current password");
                bank.password(old, secret("New password"));
                std::cout << "Password changed.\n";
            } else if (role != "Client") {
                staff(bank, op, role == "Admin");
            } else if (op == "history") {
                print(bank.history());
            } else if (op != "balance") {
                require(op == "deposit" || op == "withdraw" || op == "transfer", "Unknown command");
                int target = op == "transfer" ? readId("Recipient ID") : 0;
                bank.transact(op, parseMoney(ask("Amount")), target);
            }
        } catch (const std::invalid_argument &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}
} // namespace
int main() {
    try {
        Bank bank("data/bank.db");
        run(bank);
    } catch (EndInput &) {
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "Stopped: " << e.what() << "\n";
        return 1;
    }
}
