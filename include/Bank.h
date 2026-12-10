#pragma once
#include "Client.h"
#include "Employee.h"
#include <filesystem>
#include <map>
#include <memory>
#include <vector>
class Bank {
    struct Event {
        long long time;
        int from, to;
        Money amount;
    };
    std::map<int, std::unique_ptr<Person>> people;
    std::vector<Event> events;
    std::filesystem::path file;
    int next = 1, session = 0;
    Person &lookup(int) const;
    std::string managedRole() const;
    void save() const;
    void load();
    int add(std::unique_ptr<Person>, const std::string &);

  public:
    explicit Bank(std::filesystem::path path);
    bool empty() const { return people.empty(); }
    int setup(const std::string &, const std::string &, Money);
    void login(int, const std::string &);
    void logout() { session = 0; }
    const Person &current() const { return lookup(session); }
    void password(const std::string &oldPassword, const std::string &replacement);
    int create(const std::string &, const std::string &, Money salary = 0);
    std::vector<std::string> list() const;
    const Person &find(int) const;
    void edit(int, const std::string &, Money salary = 0);
    void remove(int);
    void transact(const std::string &, Money, int recipient = 0);
    std::vector<std::string> history() const;
};
