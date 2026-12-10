#pragma once
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\person.h>
class employee:public person{
protected:
	double salary;

public:
	employee() {
		this->salary = 0;
	}
	employee(int id, string name, string password, double salary) :person(id, name, password), salary(salary) {

		person::set_name(name);
		person::set_password(password);
		

	}

	void set_salary(double salary) {
		if (salary > 5000) {
			this->salary = salary;
			cout << "salary been setted  succesfully" << endl;
		}
		else {
			cout << "please set salary more than 5000" << endl;
		}
	}



	void display() override {
		person::display();
		cout << "SALARY---> " << salary << endl;
	}

	double get_salary() {
		return salary;
	}

};

