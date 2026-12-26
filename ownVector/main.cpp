#include <iostream>
#include <string>
#include <iomanip>

class bankAccaunt {
private:
	std::string name;
	std::string surname;
	std::string accountNumber;
	long long balance;
	int size;
	int* arrData;
	int static count;

	void fillArr() {
		this->arrData = new int[this->size];
		for (int i = 0; i < this->size; i++) {
			this->arrData[i] = i;
		}
	}

public:
	bankAccaunt(std::string name, std::string surname, long long balance, int size) {
		count++;
		this->name = name;
		this->surname = surname;
		this->accountNumber = "UA" + std::to_string(count);
		this->balance = balance;
		this->size = size;
		fillArr();
	}

	bankAccaunt(const bankAccaunt& other) {
		count++;
		this->accountNumber = "UA" + std::to_string(count);
		this->balance = other.balance;
		this->name = other.name;
		this->surname = other.surname;
		this->size = other.size;
		this->arrData = new int[size];
		for (int i = 0; i < other.size; i++)
		{
			arrData[i] = other.arrData[i];
		}
	}

	bankAccaunt() {
		count++;
		this->name = "";
		this->surname = "";
		this->accountNumber = "UA" + std::to_string(count);
		this->balance = 0;
		this->size = 10;
		fillArr();
	}

	~bankAccaunt() {
		std::cout << "account session:" << accountNumber << " has expired" << std::endl;
		delete[] arrData;
	}

	bankAccaunt& operator=(const bankAccaunt& other) {
		if (this == &other) {
			return *this;
		}
		this->balance = other.balance;
		this->size = other.size;
		this->name = other.name;
		this->surname = other.surname;
		delete[] arrData;
		arrData = new int[other.size];
		for (int i = 0; i < other.size; i++)
		{
			arrData[i] = other.arrData[i];
		}
		return *this;
	}

	void getBalance() {
		std::cout << "your balance is: " << this->balance / 100 << ".";
		if (this->balance % 100 < 10) {
			std::cout << 0;
		}
		std::cout << this->balance % 100 << std::endl;
	}

	std::string getName() {
		return name;
	}
	std::string getSurname() {
		return surname;
	}
	void setName(std::string name) {
		this->name = name;
	}
	void setSurname(std::string surname) {
		this->surname = surname;
	}
	void setArrSize(int size) {
		if (size <= 0) {
			return;
		}
		delete[] arrData;
		this->size = size;
		fillArr();
	}

	void myInfo() {
		std::cout << "name:\t" << this->name << std::endl;
		std::cout << "surname:\t" << this->surname << std::endl;
		getBalance();
		std::cout << "account number:\t" << this->accountNumber << std::endl;
		std::cout << "data:\t";
		for (int i = 0; i < this->size; i++) {
			std::cout << std::setw(3) << this->arrData[i];
		}
		std::cout << std::endl;
	}

	bool deposit(long long value) {
		if (value <= 0) {
			return false;
		}
		this->balance += value;
		return true;
	}

	void withdraw(long long value) {
		if (value > this->balance || value <= 0) {
			std::cout << "no much maney" << std::endl;
			return;
		}
		this->balance -= value;
	}

	static int getCount() {
		return count;
	}
};

int bankAccaunt::count = 0;

bool REGmenu(bool& accCerated, bankAccaunt& acc) {

	bool REGcycle = true;
	int REGopportunity = 0;
	std::string name;
	std::string surname;
	int arrSizeAcc;

	while (REGcycle) {
		std::cout << "== BANK ACCAUNT REGISTRATION ==" << std::endl;
		std::cout << "Choose a command" << std::endl;
		std::cout << "1.Crate an account" << std::endl;
		std::cout << "2.Set name and surname" << std::endl;
		std::cout << "3.Set array size and create" << std::endl;
		std::cout << "4.Exit register menu" << std::endl;
		std::cout << "0.Expire session" << std::endl;
		std::cin >> REGopportunity;

		switch (REGopportunity) {
		case 1:
			if (!accCerated) {
				accCerated = true;
				std::cout << "Account has been registered!" << std::endl;
			}
			else {
				std::cout << "Account already exists!" << std::endl;
			}
			break;
		case 2:
			if (accCerated) {
				std::cout << "Enter name and surname: ";
				std::cin >> name >> surname;
				acc.setName(name);
				acc.setSurname(surname);
				std::cout << "Name and surname have been saved" << std::endl;
			}
			else {
				std::cout << "register an account" << std::endl;
			}
			break;
		case 3:
			if (accCerated) {
				std::cout << "Enter array size: ";
				if (!(std::cin >> arrSizeAcc)) {
					std::cin.clear();
					std::cin.ignore(10000, '\n');
					std::cout << "Enter a number!" << std::endl;
					break;
				}
				acc.setArrSize(arrSizeAcc);
			}
			else {
				std::cout << "register an account" << std::endl;
			}
			break;
		case 4:
			REGcycle = false;
			break;
		case 0:
			return true;
		}
	}
	return false;
}

bool COMMmenu(bool& accCerated, bankAccaunt& acc) {
	bool COMMcycle = true;
	int COMMopportunity = 0;
	long long dep;
	long long withdrow;

	if (accCerated) {
		while (COMMcycle) {
			std::cout << "== BANK ACCAUNT COMMANDS ==" << std::endl;
			std::cout << "Choose a command" << std::endl;
			std::cout << "1.My info" << std::endl;
			std::cout << "2.Deposit" << std::endl;
			std::cout << "3.Withdrow" << std::endl;
			std::cout << "4.Exit command menu" << std::endl;
			std::cout << "0.Expire session" << std::endl;
			std::cin >> COMMopportunity;
			switch (COMMopportunity) {
			case 1:
				acc.myInfo();
				break;
			case 2:
				std::cout << "Enter amount: ";
				if (!(std::cin >> dep)) {
					std::cin.clear();
					std::cin.ignore(10000, '\n');
					std::cout << "Enter a number!" << std::endl;
					break;
				}
				if (acc.deposit(dep)) {
					std::cout << "Deposit has succeeded" << std::endl;
				}
				else {
					std::cout << "Amount must be greater than zero" << std::endl;
				}
				break;
			case 3:
				std::cout << "Enter amount: ";
				if (!(std::cin >> withdrow)) {
					std::cin.clear();
					std::cin.ignore(10000, '\n');
					std::cout << "Enter a number!" << std::endl;
					break;
				}
				acc.withdraw(withdrow);
				break;
			case 4:
				COMMcycle = false;
				break;
			case 0:
				return true;
			}
		}
	}
	else {
		std::cout << "No registered account!" << std::endl;
	}
	return false;
}

int main() {

	bool MENUcycle = true;
	bool accCerated = false;
	int MENUopportunity = 0;
	bankAccaunt acc;

	while (MENUcycle) {
		std::cout << "== BANK ACCAUNT MENU ==" << std::endl;
		std::cout << "Choose a command" << std::endl;
		std::cout << "1.Register menu" << std::endl;
		std::cout << "2.Command menu" << std::endl;
		std::cout << "0.Expire session" << std::endl;
		std::cin >> MENUopportunity;

		switch (MENUopportunity) {
		case 1:
			if (REGmenu(accCerated, acc)) {
				return 0;
			}
			break;
		case 2:
			if (COMMmenu(accCerated, acc)) {
				return 0;
			}
			break;
		case 0:
			MENUcycle = false;
		}
		if (!MENUcycle) {
			return 0;
		}
	}
	return 0;
}