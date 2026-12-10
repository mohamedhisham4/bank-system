#pragma once
#include <C:\Users\mohamed hisham\source\repos\bank system\bank system\person.h>
class client:public person
{
private:
	double balance;

public:
	client() {
		this->balance = 0;
	}
	client(int id, string name, string password, double balance):person(id, "", ""), balance(balance) {
		person::set_name(name);
		person::set_password(password);
	
	
	}

	void deposit(double amount) {
		balance += amount;
		cout << "balance addedd sucessfully " << endl;

	}
	void withdraw(double amount) {
		if (balance > amount) {
			balance -= amount;
			cout << "withdraw performed sucessfully " << endl;
		}
		else {
			cout << "failsss withdraw";
		}

	}
	void transferto(double amount,client &recept ){
		if (amount > 0 && amount < 1500) {
			balance -= amount;

			recept.deposit(amount);
			cout << "succesfully transfered" << endl;
		}
		else { cout << "Error: Transfer failed! Insufficient balance or invalid amount" << endl; }
	}

	void checkbalance() {
		cout << "your balance is " << balance;
	}

	void display() override{
		person::display();
		cout << "your balance --> " << balance << endl;
	}

	double get_balance() {
		return balance;
	}
};

