#include "Client.h"
#include <limits>
Client::Client(int id, const std::string &name, Money balance)
    : Person(id, name), balance_(balance) {
    require(balance >= 0, "Invalid opening balance");
}
void Client::deposit(Money amount) {
    require(amount > 0 && amount <= std::numeric_limits<Money>::max() - balance_,
            "Invalid deposit");
    balance_ += amount;
}
void Client::withdraw(Money amount) {
    require(amount > 0 && amount <= balance_, "Invalid amount or insufficient funds");
    balance_ -= amount;
}
void Client::transferTo(Client &recipient, Money amount) {
    require(id() != recipient.id(), "Choose another account");
    require(amount > 0 && amount < 150000 && amount <= balance_,
            "Check balance and transfer amount (0.01-1499.99)");
    recipient.deposit(amount);
    balance_ -= amount;
}
std::string Client::display() const { return Person::display() + " | Balance " + money(balance_); }
