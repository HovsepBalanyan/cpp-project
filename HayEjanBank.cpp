#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
class BankAccount {
private:
	int accountNumber;
	string owner;
	string password;
	long long balance;
	vector<string> history;
public:
	BankAccount(int number, string name, string code) {
		accountNumber = number;
		owner = name;
		password = code;
		balance = 0;
		history.push_back("Hashiv@ steghtsvel e");
	}
	int getNumber() const
	{
		return accountNumber;
	}

	string getOwner() const
	{
		return owner;
	}

	long long getBalance() const
	{
		return balance;
	}

	bool checkPassword(string code) const
	{
		return password == code;
	}

	void deposit(long long amount)
	{
		if (amount <= 0)
		{
			cout << "Gumar@ petq e lini drakan!\n";
			return;
		}

		if (balance > numeric_limits<long long>::max() - amount)
		{
			cout << "Gumar@ shat mec e!\n";
			return;
		}

		balance += amount;
		history.push_back("Hamալrum: +" + to_string(amount) + " AMD");

		cout << "Hashiv@ hamalrvec: " << amount << " AMD\n";
		cout << "Nor mnacord: " << balance << " AMD\n";
	}

	bool withdraw(long long amount)
	{
		if (amount <= 0)
		{
			cout << "Gumar@ petq e lini drakan!\n";
			return false;
		}

		if (amount > balance)
		{
			cout << "Bavakan gumar chka!\n";
			return false;
		}

		balance -= amount;
		history.push_back("Elqagrum: -" + to_string(amount) + " AMD");

		cout << "Gumar@ elqagrvec: " << amount << " AMD\n";
		cout << "Nor mnacord: " << balance << " AMD\n";

		return true;
	}

	bool transferOut(long long amount, int receiver)
	{
		if (amount <= 0 || amount > balance)
		{
			cout << "Anvավեր gumar kam anբավարար mnacord!\n";
			return false;
		}

		balance -= amount;
		history.push_back(
		    "Poxancum depi hashiv #" +
		    to_string(receiver) + ": -" + to_string(amount) + " AMD"
		);

		return true;
	}

	void transferIn(long long amount, int sender)
	{
		balance += amount;
		history.push_back(
		    "Poxancum hashiv #" +
		    to_string(sender) + "-ic: +" + to_string(amount) + " AMD"
		);
	}

	void showHistory() const
	{
		cout << "\n--- Gorcarqneri patmutyun ---\n";

		for (const string& item : history)
		{
			cout << "- " << item << '\n';
		}
	}
};
class Bank {
private:
	vector<BankAccount> accounts;
	int nextNumber = 1001;
	int findAccount(int number) const
	{
		for (int i = 0; i < (int)accounts.size(); i++)
		{
			if (accounts[i].getNumber() == number)
				return i;
		}

		return -1;
	}

	long long readAmount()
	{
		long long amount;

		while (true)
		{
			cout << "Mutqagreq gumar (AMD): ";

			if (cin >> amount && amount > 0)
				return amount;

			cout << "Mutqagreq drakan amboxj tiv!\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	void createAccount()
	{
		string name, code;

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "Hashvi sepakanateri anun: ";
		getline(cin, name);

		if (name.empty())
		{
			cout << "Anun@ chi karogh datark linel!\n";
			return;
		}

		cout << "Steghtseq 4-8 nishov kod: ";
		getline(cin, code);

		if (code.length() < 4 || code.length() > 8)
		{
			cout << "Kod@ petq e lini 4-8 nish!\n";
			return;
		}

		accounts.emplace_back(nextNumber, name, code);

		cout << "\nHashiv@ steghtsvel e hajoghutyamb!\n";
		cout << "Hashvi hamar: " << nextNumber << '\n';
		cout << "Sepakanater: " << name << '\n';
		cout << "Skzbnakan mnacord: 0 AMD\n";

		nextNumber++;
	}

	void showAccounts() const
	{
		cout << "\n--- Bolor hashivner@ ---\n";

		if (accounts.empty())
		{
			cout << "Hashivner der chkan.\n";
			return;
		}

		for (const BankAccount& account : accounts)
		{
			cout << "Hamar: " << account.getNumber()
			     << " | Anun: " << account.getOwner()
			     << " | Mnacord: " << account.getBalance()
			     << " AMD\n";
		}
	}

	void transferMoney(int senderIndex)
	{
		int receiverNumber;


		cout << "Stacoghi hashvi hamar: ";
		cin >> receiverNumber;

		int receiverIndex = findAccount(receiverNumber);

		if (receiverIndex == -1)
		{
			cout << "Ayd hashiv@ gumyutyan mej chka!\n";
			return;
		}

		if (receiverIndex == senderIndex)
		{
			cout << "Ches karogh poxancel gumar nuyn hashvin!\n";
			return;
		}

		long long amount = readAmount();

		if (amount > accounts[senderIndex].getBalance())
		{
			cout << "Bavakan gumar chka!\n";
			return;
		}

		if (accounts[receiverIndex].getBalance() >
		        numeric_limits<long long>::max() - amount)
		{
			cout << "Stacoghi hashvi gumarayin sahman@ kancni!\n";
			return;
		}

		int senderNumber = accounts[senderIndex].getNumber();

		if (accounts[senderIndex].transferOut(
		            amount, receiverNumber))
		{
			accounts[receiverIndex].transferIn(
			    amount, senderNumber);

			cout << "Poxancum@ hajoghutyamb katarvec!\n";
		}
	}

	void accountMenu(int index)
	{
		int choice;

		while (true)
		{
			cout << "\n===== HASHVI KARAՎARUM =====\n";
			cout << "Hashvi hamar: "
			     << accounts[index].getNumber() << '\n';
			cout << "Sepakanater: "
			     << accounts[index].getOwner() << '\n';
			cout << "1. Tesnel mnacord@\n";
			cout << "2. Hamalrel hashiv@\n";
			cout << "3. Elqagrel gumar\n";
			cout << "4. Poxancel gumar\n";
			cout << "5. Gorcarqneri patmutyun\n";
			cout << "0. Durs gal hashvic\n";
			cout << "Ynտրեք: ";

			if (!(cin >> choice))
			{
				cin.clear();
				cin.ignore(
				    numeric_limits<streamsize>::max(), '\n');
				cout << "Sxal mutq!\n";
				continue;
			}

			switch (choice)
			{
			case 1:
				cout << "Mnacord: "
				     << accounts[index].getBalance()
				     << " AMD\n";
				break;

			case 2:
				accounts[index].deposit(readAmount());
				break;

			case 3:
				accounts[index].withdraw(readAmount());
				break;

			case 4:
				transferMoney(index);
				break;

			case 5:
				accounts[index].showHistory();
				break;

			case 0:
				return;

			default:
				cout << "Goyutyun chunecogh gorcoxutyun!\n";
			}
		}
	}

	void login()
	{
		int number;
		string code;

		cout << "Hashvi hamar: ";
		cin >> number;

		int index = findAccount(number);

		if (index == -1)
		{
			cout << "Hashiv@ chi gtnvel!\n";
			return;
		}

		cout << "Mutqagreq kod@: ";
		cin >> code;

		if (!accounts[index].checkPassword(code))
		{
			cout << "Sxal kod!\n";
			return;
		}

		cout << "Mutq@ hajogh e!\n";
		accountMenu(index);
	}
public:
	void run() {
		int choice;
		while (true)
		{
			cout << "\n";
			cout << "================================\n";
			cout << "       MY C++ BANK SYSTEM\n";
			cout << "================================\n";
			cout << "1. Steghtsel nor hashiv\n";
			cout << "2. Mutq gorcel hashiv\n";
			cout << "3. Tesnel bolor hashivner@\n";
			cout << "0. Avartel cragir@\n";
			cout << "Ynտրեք: ";

			if (!(cin >> choice))
			{
				cin.clear();
				cin.ignore(
				    numeric_limits<streamsize>::max(), '\n');
				cout << "Sxal mutq!\n";
				continue;
			}

			switch (choice)
			{
			case 1:
				createAccount();
				break;

			case 2:
				login();
				break;

			case 3:
				showAccounts();
				break;

			case 0:
				cout << "Hajoxutyun!\n";
				return;

			default:
				cout << "Sxal gorcoxutyun!\n";
			}
		}
	}
};
int main() {
	Bank bank;
	bank.run();
	return 0;
}