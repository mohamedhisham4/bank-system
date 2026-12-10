#pragma once
#include <iostream>
using namespace std;
class person
{
protected:
	int id;
	string name;
	
	string password;
public:
	person() {
		this->id = 0;
		this->name = " ";
		this->password = " ";
	}
	person( int id ,string name, string password):id(id),name(name), password(password){  }
	
	void set_name(string name) {
		if (name.length() < 5 || name.length() > 20) {
			return;
		}
		for(int i=0;i<name.length();i++){
			if (!isalpha(name[i])) {
				cout << "NAME SHULDNOT CONTAIN NUMBERS " << endl;
				return;
		}
		}
		 this->name = name; 
		 cout << "name setted succesfully" << endl;
	}
	
	void set_password(string password) {
		if (password.length() < 8 && password.length() > 20) {
			cout << "enter password between 8 and 20 size\n" << endl;
			return;
		}
		else {
			this->password = password;
			cout << "password setted succesfully\n"<<endl;
		}
	}
	string get_name() {
		return name;
	}
	int get_id() {
		return id;
	}
	string get_password() {
		return password;
	}

	virtual void display() {
		cout << "names--> " << name << endl;
		cout << "your id--> " << id << endl;
	}












};

