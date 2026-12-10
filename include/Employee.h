#pragma once
#include "Person.h"
class Employee : public Person {
    Money salary_;

  public:
    Employee(int id, const std::string &name, Money salary);
    void setSalary(Money);
    Money salary() const { return salary_; }
    std::string role() const override { return "Employee"; }
    std::string display() const override;
};
class Admin final : public Employee {
  public:
    using Employee::Employee;
    std::string role() const override { return "Admin"; }
};
