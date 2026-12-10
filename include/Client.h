#pragma once
#include "Person.h"
class Client final : public Person {
    Money balance_;

  public:
    Client(int id, const std::string &name, Money balance = 0);
    Money balance() const { return balance_; }
    void deposit(Money);
    void withdraw(Money);
    void transferTo(Client &, Money);
    std::string role() const override { return "Client"; }
    std::string display() const override;
};
