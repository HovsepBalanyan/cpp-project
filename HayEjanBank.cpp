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
		history.push_back("Հաշիվը ստեղծվել է");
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
			cout << "Գումարը պետք է լինի դրական!\n";
			return;
		}

		if (balance > numeric_limits<long long>::max() - amount)
		{
			cout << "Գումարը շատ մեծ է!\n";
			return;
		}

		balance += amount;
		history.push_back("Համալրում: +" + to_string(amount) + " AMD");

		cout << "Հաշիվը համալրվեց: " << amount << " AMD\n";
		cout << "Նոր մնացորդ: " << balance << " AMD\n";
	}

	bool withdraw(long long amount)
	{
		if (amount <= 0)
		{
			cout << "Գումարը պետք է լինի դրական!\n";
			return false;
		}

		if (amount > balance)
		{
			cout << "Բավական գումար չկա!\n";
			return false;
		}

		balance -= amount;
		history.push_back("Ելքագրում: -" + to_string(amount) + " AMD");

		cout << "Գումարը ելքագրվեց: " << amount << " AMD\n";
		cout << "Նոր մնացորդ: " << balance << " AMD\n";

		return true;
	}

	bool transferOut(long long amount, int receiver)
	{
		if (amount <= 0 || amount > balance)
		{
			cout << "Անվավեր գումար կամ անբավարար մնացորդ!\n";
			return false;
		}

		balance -= amount;
		history.push_back(
		    "Փոխանցում դեպի հաշիվ #" +
		    to_string(receiver) + ": -" + to_string(amount) + " AMD"
		);

		return true;
	}

	void transferIn(long long amount, int sender)
	{
		balance += amount;
		history.push_back(
		    "Փոխանցում հաշիվ #" +
		    to_string(sender) + "-ic: +" + to_string(amount) + " AMD"
		);
	}

	void showHistory() const
	{
		cout << "\n--- Գործարքների պատմություն ---\n";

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
			cout << "Մուտքագրեք գումար (AMD): ";

			if (cin >> amount && amount > 0)
				return amount;

			cout << "Մուտքագրեք դրական ամբողջ թիվ!\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	void createAccount()
	{
		string name, code;

		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "Հաշվի սեփականատիրոջ անուն: ";
		getline(cin, name);

		if (name.empty())
		{
			cout << "Անունը չի կարող դատարկ լինել!\n";
			return;
		}

		cout << "Ստեղծեք 4-8 նիշով կոդ: ";
		getline(cin, code);

		if (code.length() < 4 || code.length() > 8)
		{
			cout << "Կոդը պետք է լինի 4-8 նիշ!\n";
			return;
		}

		accounts.emplace_back(nextNumber, name, code);

		cout << "\nՀաշիվը հաջողությամբ ստեղծվել է!\n";
		cout << "Հաշվի համար: " << nextNumber << '\n';
		cout << "Սեփականատեր: " << name << '\n';
		cout << "Սկզբնական մնացորդ: 0 AMD\n";

		nextNumber++;
	}

	void showAccounts() const
	{
		cout << "\n--- Բոլոր հաշիվները ---\n";

		if (accounts.empty())
		{
			cout << "Հաշիվներ դեռ չկան.\n";
			return;
		}

		for (const BankAccount& account : accounts)
		{
			cout << "Համար: " << account.getNumber()
			     << " | Անուն: " << account.getOwner()
			     << " | Մնացորդ: " << account.getBalance()
			     << " AMD\n";
		}
	}

	void transferMoney(int senderIndex)
	{
		int receiverNumber;


		cout << "Ստացողի հաշվի համար: ";
		cin >> receiverNumber;

		int receiverIndex = findAccount(receiverNumber);

		if (receiverIndex == -1)
		{
			cout << "Հաշիվը գոյություն չունի!\n";
			return;
		}

		if (receiverIndex == senderIndex)
		{
			cout << "Նույն հաշվին գումար փոխանցելը արգելվում է!\n";
			return;
		}

		long long amount = readAmount();

		if (amount > accounts[senderIndex].getBalance())
		{
			cout << "Բավական գումար չկա!\n";
			return;
		}

		if (accounts[receiverIndex].getBalance() >
		        numeric_limits<long long>::max() - amount)
		{
			cout << "Գումարը հատում է ստացողի հաշվի գուարային սահմանը!\n";
			return;
		}

		int senderNumber = accounts[senderIndex].getNumber();

		if (accounts[senderIndex].transferOut(
		            amount, receiverNumber))
		{
			accounts[receiverIndex].transferIn(
			    amount, senderNumber);

			cout << "Փոխանումը հաջողությամբ կատարվեց!\n";
		}
	}

	void accountMenu(int index)
	{
		int choice;

		while (true)
		{
			cout << "\n===== Հաշվի կառավարում =====\n";
			cout << "Հաշվի համար: "
			     << accounts[index].getNumber() << '\n';
			cout << "Սեփականատեր: "
			     << accounts[index].getOwner() << '\n';
			cout << "1. Տեսնել մնացորդը\n";
			cout << "2. Համալրել հաշիվը\n";
			cout << "3. Ելքագրել գումար\n";
			cout << "4. Փոխանցել գումար\n";
			cout << "5. Գործարքների պատմություն\n";
			cout << "0. Դուրս գալ հաշվից\n";
			cout << "Ընտրեք: ";

			if (!(cin >> choice))
			{
				cin.clear();
				cin.ignore(
				    numeric_limits<streamsize>::max(), '\n');
				cout << "Սխալ մուտք!\n";
				continue;
			}

			switch (choice)
			{
			case 1:
				cout << "Մնացորդ: "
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
				cout << "Գոյություն չունեցող գործողություն!\n";
			}
		}
	}

	void login()
	{
		int number;
		string code;

		cout << "Հաշվի համար: ";
		cin >> number;

		int index = findAccount(number);

		if (index == -1)
		{
			cout << "Հաշիվը չի գտնվել!\n";
			return;
		}

		cout << "Մուտքագրեք կոդը: ";
		cin >> code;

		if (!accounts[index].checkPassword(code))
		{
			cout << "Սխալ կոդ!\n";
			return;
		}

		cout << "Մուտքը հաջողվեց!\n";
		accountMenu(index);
	}
public:
	void run() {
		int choice;
		while (true)
		{
			cout << "\n";
			cout << "================================\n";
			cout << "       BANK SYSTEM\n";
			cout << "================================\n";
			cout << "1. Ստեղծել նոր հաշիվ\n";
			cout << "2. Մուտք գործել հաշիվ\n";
			cout << "3. Տեսնել բոլոր հաշիվները\n";
			cout << "0. Ավարտել ծրագիրը\n";
			cout << "Ընտրեք: ";

			if (!(cin >> choice))
			{
				cin.clear();
				cin.ignore(
				    numeric_limits<streamsize>::max(), '\n');
				cout << "Սխալ մուտք!\n";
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
				cout << "Հաջողություն!\n";
				return;

			default:
				cout << "Սխալ գործողություն!\n";
			}
		}
	}
};
int main() {
	Bank bank;
	bank.run();
	return 0;
}
