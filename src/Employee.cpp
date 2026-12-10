#include "Employee.h"
Employee::Employee(int id, const std::string &name, Money salary) : Person(id, name) {
    setSalary(salary);
}
void Employee::setSalary(Money salary) {
    require(salary > 500000, "Salary must exceed 5000.00");
    salary_ = salary;
}
std::string Employee::display() const { return Person::display() + " | Salary " + money(salary_); }
