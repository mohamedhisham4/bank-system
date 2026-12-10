#pragma once
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\employee.h>
class admin:public employee{


public:
	admin(int id, string name, string password) :employee(id, name, password, salary) {
		employee::set_name(name);
		employee::set_password(password);
		employee::set_salary(salary);

	}
	void display()override {

	}



};

