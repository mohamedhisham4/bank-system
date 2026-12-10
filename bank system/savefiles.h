#pragma once
#include <fstream>
#include <string> 
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\client.h> 
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\employee.h> 
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\admin.h> 

class savefiles
{
public:
	//write
	void creatclientfile(client &c) {
		ofstream myfile("Clients.txt", ios::app);
	if(myfile.is_open()){
		myfile << c.get_id() << "|" << c.get_name() << "|" << c.get_password() << "|" << c.get_balance();

	}
	myfile.close();
	
	}

	void creatEmployeefile(employee& e) {
		ofstream myfile("Clients.txt", ios::app);
		if (myfile.is_open()) {
			myfile << e.get_id() << "|" << e.get_name() << "|" << e.get_password() << "|" << e.get_salary();

		}
		myfile.close();

	}


	void creatadminfile(admin& a) {
		ofstream myfile("Clients.txt", ios::app);
		if (myfile.is_open()) {
			myfile << a.get_id() << "|" << a.get_name() << "|" << a.get_password() << "|" << a.get_salary();

		}
		myfile.close();

	}
};

