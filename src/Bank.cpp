#include "Bank.h"
#include <ctime>
#include <limits>
Person &Bank::lookup(int id) const {
    auto i = people.find(id);
    require(i != people.end(), "Account unavailable");
    return *i->second;
}
int Bank::add(std::unique_ptr<Person> person, const std::string &password) {
    require(next < std::numeric_limits<int>::max(), "No IDs available");
    person->changePassword(password);
    int id = next++;
    people.emplace(id, std::move(person));
    save();
    return id;
}
int Bank::setup(const std::string &name, const std::string &password, Money salary) {
    require(empty(), "Already initialized");
    return add(std::make_unique<Admin>(next, name, salary), password);
}
void Bank::login(int id, const std::string &password) {
    logout();
    require(people.count(id) && lookup(id).matches(password), "Invalid ID or password");
    session = id;
}
void Bank::password(const std::string &oldPassword, const std::string &replacement) {
    auto &p = lookup(session);
    require(p.matches(oldPassword), "Incorrect current password");
    p.changePassword(replacement);
    save();
}
std::string Bank::managedRole() const {
    auto role = current().role();
    require(role != "Client", "Staff only");
    return role == "Admin" ? "Employee" : "Client";
}
int Bank::create(const std::string &name, const std::string &password, Money salary) {
    if (managedRole() == "Employee") {
        return add(std::make_unique<Employee>(next, name, salary), password);
    }
    require(salary == 0, "Clients start at zero");
    return add(std::make_unique<Client>(next, name), password);
}
std::vector<std::string> Bank::list() const {
    auto role = managedRole();
    std::vector<std::string> result;
    for (auto &item : people) {
        if (item.second->role() == role) {
            result.push_back(item.second->display());
        }
    }
    return result;
}
const Person &Bank::find(int id) const {
    auto role = managedRole();
    auto &p = lookup(id);
    require(p.role() == role, "Account unavailable");
    return p;
}
void Bank::edit(int id, const std::string &name, Money salary) {
    if (find(id).role() == "Employee") {
        Employee validated(id, name, salary);
        dynamic_cast<Employee &>(lookup(id)).setSalary(salary);
    }
    lookup(id).rename(name);
    save();
}
void Bank::remove(int id) {
    auto &p = find(id);
    if (auto c = dynamic_cast<const Client *>(&p)) {
        require(c->balance() == 0, "Withdraw remaining funds first");
    }
    people.erase(id);
    save();
}
void Bank::transact(const std::string &op, Money amount, int recipient) {
    require(current().role() == "Client", "Clients only");
    auto &c = dynamic_cast<Client &>(lookup(session));
    Event event{std::time(nullptr), session, 0, amount};
    if (op == "deposit") {
        c.deposit(amount);
        event.from = 0;
        event.to = session;
    } else if (op == "withdraw") {
        c.withdraw(amount);
    } else {
        require(op == "transfer" && lookup(recipient).role() == "Client", "Invalid transfer");
        c.transferTo(dynamic_cast<Client &>(lookup(recipient)), amount);
        event.to = recipient;
    }
    events.push_back(event);
    save();
}
std::vector<std::string> Bank::history() const {
    require(current().role() == "Client", "Clients only");
    std::vector<std::string> rows;
    for (auto &e : events) {
        if (e.from == session || e.to == session) {
            std::string label = e.from == 0         ? "Deposit"
                                : e.to == 0         ? "Withdrawal"
                                : e.from == session ? "Sent to #" + std::to_string(e.to)
                                                    : "Received from #" + std::to_string(e.from);
            std::time_t t = e.time;
            char date[32] = {};
            auto utc = std::gmtime(&t);
            if (utc) {
                std::strftime(date, sizeof date, "%Y-%m-%d %H:%M UTC", utc);
            }
            rows.push_back(std::string(date) + " | " + label + " | " + money(e.amount));
        }
    }
    return rows;
}
